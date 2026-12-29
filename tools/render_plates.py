"""Art bake (Blender 5.x), after python tools/panel_paint.py:

    blender -b -P tools/render_plates.py -- [--page PLAY] [--draft]      (no --page: every page)

Writes tools/chassis/plate_<page>.png (checked in; the normal MPC build never runs Blender) and chassis/pointer.json.
A white powder-coated panel, a dark slate plate, brushed steel encoders, black oval keys, lamp bezels. Positions from
panel_geom.py; orthographic camera tilted G.TILT degrees, so the skin needs no anchors. All geometry original.
"""
import json
import math
import sys
from pathlib import Path

import bmesh
import bpy
from mathutils import Vector

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
import panel_geom as G  # noqa: E402

ARGS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
DRAFT = "--draft" in ARGS
ONLY = ARGS[ARGS.index("--page") + 1] if "--page" in ARGS else None
OUT = TOOLS / "chassis"
T = math.radians(G.TILT)
ST, CT = math.sin(T), math.cos(T)
Z = 0.30


def wx(px):
    return (px - G.W / 2.0) / G.PPU


def wy(py, z):
    return ((G.H / 2.0 - py) / G.PPU - z * ST) / CT


def srgb(c):
    return tuple(((v / 255.0) / 12.92) if v / 255.0 <= 0.04045 else (((v / 255.0) + 0.055) / 1.055) ** 2.4 for v in c)


def setup():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    scene.cycles.samples = 32 if DRAFT else 160
    scene.cycles.use_denoising = True
    prefs = bpy.context.preferences.addons["cycles"].preferences
    for backend in ("OPTIX", "CUDA", "HIP", "METAL"):
        try:
            prefs.compute_device_type = backend
            prefs.refresh_devices()
            if any(dev.type == backend for dev in prefs.devices):
                for dev in prefs.devices:
                    dev.use = dev.type == backend
                scene.cycles.device = "GPU"
                break
        except (TypeError, RuntimeError):
            continue
    scene.render.resolution_x, scene.render.resolution_y = G.W, G.H
    scene.render.resolution_percentage = 100
    scene.render.image_settings.color_mode = "RGB"
    # a studio: dark floor, bright horizon band, soft sky, so the brushed steel has something to mirror
    w = bpy.data.worlds.new("Studio")
    scene.world = w
    w.use_nodes = True
    nt = w.node_tree
    bg = nt.nodes["Background"]
    tc = nt.nodes.new("ShaderNodeTexCoord")
    sep = nt.nodes.new("ShaderNodeSeparateXYZ")
    mr = nt.nodes.new("ShaderNodeMapRange")
    mr.inputs["From Min"].default_value, mr.inputs["From Max"].default_value = -1.0, 1.0
    ramp = nt.nodes.new("ShaderNodeValToRGB")
    els = ramp.color_ramp.elements
    els[0].position, els[0].color = 0.0, (0.05, 0.05, 0.06, 1)
    els[1].position, els[1].color = 1.0, (0.55, 0.57, 0.60, 1)
    for pos, col in ((0.50, (0.10, 0.10, 0.11, 1)), (0.58, (0.95, 0.94, 0.90, 1)), (0.68, (0.20, 0.21, 0.23, 1))):
        e = els.new(pos)
        e.color = col
    nt.links.new(tc.outputs["Generated"], sep.inputs["Vector"])
    nt.links.new(sep.outputs["Z"], mr.inputs["Value"])
    nt.links.new(mr.outputs["Result"], ramp.inputs["Fac"])
    nt.links.new(ramp.outputs["Color"], bg.inputs["Color"])
    bg.inputs["Strength"].default_value = 0.78
    scene.view_settings.view_transform = "Standard"
    scene.view_settings.look = "None"
    scene.view_settings.exposure = 0.22
    return scene


def material(name, color, metal=0.0, rough=0.4, coat=0.0, spec=None):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    p = m.node_tree.nodes["Principled BSDF"]
    p.inputs["Base Color"].default_value = (*color, 1)
    p.inputs["Metallic"].default_value = metal
    p.inputs["Roughness"].default_value = rough
    if coat:
        p.inputs["Coat Weight"].default_value = coat
        p.inputs["Coat Roughness"].default_value = 0.10
    if spec is not None:
        p.inputs["Specular IOR Level"].default_value = spec
    return m


def bumped(m, scale, strength, stretch=(1, 1, 1), radial=False):
    """Fine grain: powder coat, or brushing (stretched noise; radial = rings round the knob's axis)."""
    nt = m.node_tree
    noise = nt.nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value = scale
    geo = nt.nodes.new("ShaderNodeTexCoord")
    mp = nt.nodes.new("ShaderNodeMapping")
    mp.inputs["Scale"].default_value = stretch
    if radial:
        length = nt.nodes.new("ShaderNodeVectorMath")
        length.operation = "LENGTH"
        flat = nt.nodes.new("ShaderNodeVectorMath")
        flat.operation = "MULTIPLY"
        flat.inputs[1].default_value = (1, 1, 0)
        comb = nt.nodes.new("ShaderNodeCombineXYZ")
        nt.links.new(geo.outputs["Object"], flat.inputs[0])
        nt.links.new(flat.outputs[0], length.inputs[0])
        nt.links.new(length.outputs["Value"], comb.inputs["X"])
        nt.links.new(comb.outputs[0], mp.inputs["Vector"])
    else:
        nt.links.new(geo.outputs["Object"], mp.inputs["Vector"])
    nt.links.new(mp.outputs["Vector"], noise.inputs["Vector"])
    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = strength
    bump.inputs["Distance"].default_value = 0.006
    nt.links.new(noise.outputs["Fac"], bump.inputs["Height"])
    nt.links.new(bump.outputs["Normal"], nt.nodes["Principled BSDF"].inputs["Normal"])
    return m


def projected(m, picture, z, top_only):
    """Project the page's print straight down onto a top face at height z; the walls stay the plain colour."""
    nt = m.node_tree
    bsdf = nt.nodes["Principled BSDF"]
    geo = nt.nodes.new("ShaderNodeNewGeometry")
    mp = nt.nodes.new("ShaderNodeMapping")
    mp.inputs["Scale"].default_value = (G.PPU / G.W, G.PPU * CT / G.H, 1)
    mp.inputs["Location"].default_value = (0.5, 0.5 + z * ST * G.PPU / G.H, 0)
    tex = nt.nodes.new("ShaderNodeTexImage")
    tex.image = bpy.data.images.load(str(OUT / picture))
    tex.extension = "EXTEND"
    tex.interpolation = "Cubic"
    nt.links.new(geo.outputs["Position"], mp.inputs["Vector"])
    nt.links.new(mp.outputs["Vector"], tex.inputs["Vector"])
    sep = nt.nodes.new("ShaderNodeSeparateXYZ")
    top = nt.nodes.new("ShaderNodeMapRange")
    top.inputs["From Min"].default_value, top.inputs["From Max"].default_value = 0.55, 0.90
    mix = nt.nodes.new("ShaderNodeMix")
    mix.data_type = "RGBA"
    mix.inputs["A"].default_value = (*top_only, 1)
    nt.links.new(geo.outputs["Normal"], sep.inputs["Vector"])
    nt.links.new(sep.outputs["Z"], top.inputs["Value"])
    nt.links.new(top.outputs["Result"], mix.inputs["Factor"])
    nt.links.new(tex.outputs["Color"], mix.inputs["B"])
    nt.links.new(mix.outputs["Result"], bsdf.inputs["Base Color"])
    return m


def finish(o, name, mat, bevel=0.0, segments=4):
    o.name = name
    o.data.materials.append(mat)
    if bevel:
        mod = o.modifiers.new("Rolled edge", "BEVEL")
        mod.width, mod.segments = bevel, segments
        normal = o.modifiers.new("Machined normals", "WEIGHTED_NORMAL")
        normal.keep_sharp = True
    return o


def box(name, loc, dims, mat, bevel=0.03, segments=4):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc)
    o = bpy.context.object
    o.dimensions = dims
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    return finish(o, name, mat, bevel, segments)


def slab(name, x0, y0, x1, y1, z1, h, mat, bevel=0.03, segments=4):
    """A box whose TOP face covers the screen rectangle x0 y0 x1 y1 when its top is at height z1."""
    ya, yb = wy(y0, z1), wy(y1, z1)
    return box(name, (wx((x0 + x1) / 2.0), (ya + yb) / 2.0, z1 - h / 2.0), ((x1 - x0) / G.PPU, ya - yb, h), mat, bevel, segments)


def lathe(scene, name, x, y, z0, profile, mat, seg=128, sx=1.0):
    """A turned part from (z, r) rings; sx stretches it into an oval."""
    bm = bmesh.new()
    loops = []
    for zf, rf in profile:
        loops.append([bm.verts.new((rf * math.cos(i * math.tau / seg) * sx, rf * math.sin(i * math.tau / seg), zf)) for i in range(seg)])
    for la, lb in zip(loops, loops[1:]):
        for i in range(seg):
            j = (i + 1) % seg
            bm.faces.new((la[i], la[j], lb[j], lb[i]))
    bm.faces.new(loops[-1])
    bm.faces.new(list(reversed(loops[0])))
    me = bpy.data.meshes.new(name)
    bm.to_mesh(me)
    bm.free()
    for f in me.polygons:
        f.use_smooth = len(f.vertices) == 4
    o = bpy.data.objects.new(name, me)
    o.location = (x, y, z0)
    scene.collection.objects.link(o)
    me.materials.append(mat)
    return o


def knob_height(r):
    return r / G.PPU * 0.95


def area(name, loc, power, color, size, height, aim=(0, 0, 0.3)):
    bpy.ops.object.light_add(type="AREA", location=loc)
    o = bpy.context.object
    o.name = name
    o.rotation_euler = (Vector(aim) - o.location).to_track_quat("-Z", "Y").to_euler()
    o.data.energy, o.data.color = power, color
    o.data.shape = "RECTANGLE"
    o.data.size, o.data.size_y = size, height


def render(page):
    scene = setup()
    name = G.SLUG[page]
    pr = "print_%s.png" % name
    white = bumped(projected(material("Panel", srgb((219, 220, 217)), 0.0, 0.55, 0.0, 0.25), pr, Z, srgb((219, 220, 217))), 70.0, 0.10)
    steel = bumped(material("Steel side", (0.60, 0.60, 0.59), 1.0, 0.30), 9.0, 0.35, (14, 14, 0.4))
    steeltop = bumped(material("Steel top", (0.55, 0.55, 0.535), 1.0, 0.34), 48.0, 1.0, (1, 1, 1), radial=True)
    tan = steeltop.node_tree.nodes.new("ShaderNodeTangent")
    tan.direction_type, tan.axis = "RADIAL", "Z"
    bs = steeltop.node_tree.nodes["Principled BSDF"]
    bs.inputs["Anisotropic"].default_value = 0.85
    steeltop.node_tree.links.new(tan.outputs["Tangent"], bs.inputs["Tangent"])
    black = material("Key black", (0.010, 0.010, 0.012), 0.0, 0.18, 0.5)
    bezel = material("Bezel", (0.22, 0.23, 0.25), 0.8, 0.35)
    lamp = material("Lamp off", srgb((96, 30, 28)), 0.0, 0.2, 0.6)
    gap = material("Shadow gap", (0.02, 0.02, 0.022), 0.0, 0.6)
    frame = material("Screen frame", (0.045, 0.050, 0.060), 0.0, 0.30, 0.3)

    slab("Panel", -60, -60, G.W + 60, G.H + 90, Z, 0.30, white, 0.0)

    def knob(px, py, r):
        x, y, rr_, h = wx(px), wy(py, Z), r / G.PPU, knob_height(r)
        lathe(scene, "Hole", x, y, Z, [(0, rr_ * 1.13), (0.012, rr_ * 1.12), (0.012, rr_ * 0.2)], gap)
        lathe(scene, "Knob side", x, y, Z, [(0.012, rr_ * 0.98), (0.04, rr_), (h * 0.94, rr_), (h * 0.985, rr_ * 0.975)], steel)
        lathe(scene, "Knob top", x, y, Z, [(h * 0.982, rr_ * 0.976), (h, rr_ * 0.93), (h, rr_ * 0.05)], steeltop)

    def lcd_frame(q, w=6):
        x0, y0, x1, y1 = q
        for a in ((x0 - w, y0 - w, x1 + w, y0), (x0 - w, y1, x1 + w, y1 + w), (x0 - w, y0, x0, y1), (x1, y0, x1 + w, y1)):
            slab("Frame", *a, Z + 0.045, 0.055, frame, 0.012, 3)

    if page == "PLAY":
        slate = projected(material("Slate", srgb((66, 74, 88)), 0.0, 0.42, 0.0, 0.3), pr, Z + 0.035, srgb((66, 74, 88)))
        x0, y0, x1, y1 = G.PLATE
        slab("Plate", x0, y0, x1, y1, Z + 0.035, 0.045, slate, 0.014, 3)
        lcd_frame(G.LCD, 8)
        sx, sy, sr = G.SELECT
        x, y = wx(sx), wy(sy, Z)
        for px, py, r in G.DKNOBS + (G.VOLUME,):
            knob(px, py, r)
        # the select knob stands on the raised plate
        h, rr_ = knob_height(sr), sr / G.PPU
        yy = wy(sy, Z + 0.035)
        lathe(scene, "Hole", x, yy, Z + 0.035, [(0, rr_ * 1.13), (0.012, rr_ * 1.12), (0.012, rr_ * 0.2)], gap)
        lathe(scene, "Knob side", x, yy, Z + 0.035, [(0.012, rr_ * 0.98), (0.04, rr_), (h * 0.94, rr_), (h * 0.985, rr_ * 0.975)], steel)
        lathe(scene, "Knob top", x, yy, Z + 0.035, [(h * 0.982, rr_ * 0.976), (h, rr_ * 0.93), (h, rr_ * 0.05)], steeltop)

        def key(cx, cy, z):
            ky = wy(cy, z)
            r = G.KEY_H / G.PPU / 2.0
            lathe(scene, "Key well", wx(cx), ky, z, [(0, r * 1.18), (0.008, r * 1.16), (0.008, r * 0.2)], gap, sx=G.KEY_W / float(G.KEY_H))
            lathe(scene, "Key", wx(cx), ky, z, [(0.0, r), (0.07, r), (0.10, r * 0.88), (0.115, r * 0.55), (0.12, r * 0.05)],
                  black, sx=G.KEY_W / float(G.KEY_H))

        key(G.PLAY_KEY[0], G.PLAY_KEY[1], Z + 0.035)
        for k in G.KEYS.values():
            key(k[0], k[1], Z)

        def led(cx, cy, z):
            ly = wy(cy, z)
            lathe(scene, "Bezel", wx(cx), ly, z, [(0, 0.070), (0.022, 0.066), (0.024, 0.046), (0.006, 0.044)], bezel, 48)
            lathe(scene, "Lamp", wx(cx), ly, z, [(0, 0.045), (0.020, 0.040), (0.034, 0.022), (0.038, 0.002)], lamp, 48)

        led(G.MIDI_LED[0], G.MIDI_LED[1], Z + 0.035)
        for leds in G.LEDS.values():
            for x_, y_, _ in leds:
                led(x_, y_, Z)
    else:
        lcd_frame(G.HEAD_LCD, 4)
        for pid, c, r in G.cells(page):
            p = G.parts(c, r)
            knob(p["knob"][0], p["knob"][1], G.KNOB_R)
            lcd_frame(p["window"], 4)

    if page == "PLAY":
        for c in range(4):
            knob(sum(G.column(c)) / 2.0, G.FX_KNOB_Y, G.FX_KNOB_R)

    area("Key softbox", (-6, 5, 9), 420, (1.0, 0.98, 0.95), 7, 4)
    area("Front fill", (3, -9, 8), 170, (1.0, 0.99, 0.97), 14, 4)
    area("Right edge", (11, 1, 4), 110, (0.82, 0.90, 1.0), 2.5, 7)
    area("Back strip", (0, 8, 5), 90, (1.0, 0.95, 0.88), 13, 1.0)

    bpy.ops.object.camera_add(location=(0, -ST * 40, CT * 40), rotation=(T, 0, 0))
    cam = bpy.context.object
    cam.data.type = "ORTHO"
    cam.data.ortho_scale = G.W / G.PPU
    cam.data.clip_end = 500
    scene.camera = cam
    scene.render.filepath = str(OUT / (("draft_%s.png" if DRAFT else "plate_%s.png") % name))
    bpy.ops.render.render(write_still=True)


# where the skin puts each knob size's indent mark: centre offset and ellipse of the knob's top
radii = sorted({G.SELECT[2], G.DKNOBS[0][2], G.VOLUME[2], G.FX_KNOB_R, G.KNOB_R})
(OUT / "pointer.json").write_text(json.dumps({str(r): dict(dy=round(-(knob_height(r) * G.PPU) * ST, 2), rx=round(r * 0.90, 2),
                                                          ry=round(r * 0.90 * CT, 2)) for r in radii}, indent=1) + "\n")
for p in G.PAGES:
    if ONLY is None or p[0] == ONLY:
        render(p[0])
