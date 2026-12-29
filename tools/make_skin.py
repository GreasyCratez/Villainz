"""Villainz skin: the live parts on top of the rendered panel.

    python tools/make_skin.py build/params.json skins --preview docs/skin-preview

The pages are 3D plates baked once with Blender (tools/panel_paint.py, then tools/render_plates.py -> tools/chassis/,
checked in). This script needs only Pillow + NumPy and writes skins/ (TUI.json, Q-Links.json, PNGs):

  screens   flat blue-grey glass laid over the rendered frames, with live texts and a 64 column graph
  knobs     the plate holds the steel encoder; one film strip holds a small dark mark that turns on its top
  matrix    value text and a thin bar; lamps and the highlighted row follow the section keys

build/show.tsv (tests/probe.cpp "show") gives the previews the values the plugin really shows.
"""
import argparse
import json
import os
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter

here = Path(__file__).resolve().parent
sdk = Path(os.getenv("MPC_SDK", here.parents[2]))
sys.path.insert(0, str(sdk / "tools"))
sys.path.insert(0, str(here))
from gen_ui import Obj, obj, entry, component_definition as comp, action, button_data, knob_filmstrip_data, \
    overlay_component, knob_overlay_data, dump_json
import spec
import panel_geom as G
from knob_indent_line import indent_line_strip
from panel_paint import font

ap = argparse.ArgumentParser()
ap.add_argument("params", type=Path)
ap.add_argument("out", type=Path)
ap.add_argument("--preview", type=Path, required=True)
args = ap.parse_args()
for path in (args.out, args.preview):
    path.mkdir(parents=True, exist_ok=True)
P = json.loads(args.params.read_text(encoding="utf8"))["params"]
assert len(P) == len(spec.params) and all(p["name"] == q[1] for p, q in zip(P, spec.params)), "spec.py and the build disagree"
ID = spec.ID
CHASSIS = here / "chassis"
PTR = json.loads((CHASSIS / "pointer.json").read_text())
SHOW, TEXT = {}, {}
show = args.params.parent / "show.tsv"
if show.exists():
    for row in show.read_text(encoding="utf8").splitlines():
        i, v, t = (row.split("\t") + [""])[:3]
        SHOW[int(i)], TEXT[int(i)] = float(v), t

LCD = (160, 188, 202)
INK = (16, 27, 66)                    # the screen's pixels
INKLIGHT = (214, 231, 240)
VALUE = (20, 30, 62)                  # value text on the white panel
LAMP = (255, 58, 46)
FRAMES, SWEEP = 101, 270


def handle(i):
    return "Parameter %d" % i


def rect(*v):
    return " ".join(str(int(round(x))) for x in v)


def argb(c):
    return "ff%02x%02x%02x" % tuple(c[:3])


def norm(i):
    lo, hi = spec.params[i][4], spec.params[i][5]
    if i in SHOW:
        return SHOW[i]
    return 0.0 if hi == lo else min(1.0, max(0.0, (spec.params[i][3] - lo) / float(hi - lo)))


def shown(i):
    return TEXT.get(i, P[i]["display"])


assets = {}
defs = {"knob overlay": overlay_component("KnobOverlay", knob_overlay_data(False), "ff1c222e"),
        "bipolar overlay": overlay_component("KnobOverlay", knob_overlay_data(True), "ff1c222e")}
tabs, links, touch = [], [], []


def asset(name, make):
    if name not in assets:
        assets[name] = make()
    return name


def frame_of(name, frames, v):
    im = assets[name]
    h = im.height // frames
    f = min(frames - 1, max(0, int(round(v * (frames - 1)))))
    return im.crop((0, f * h, im.width, (f + 1) * h))


def acts(over):
    return [action("Mouse Down", "Q-Link", "Data", ""), action("Double Click", "Show Overlay", "Data", over),
            action("Enter Pressed", "Show Overlay", "Data", over)]


def overlay_of(i):
    return "bipolar overlay" if spec.params[i][4] < 0 else "knob overlay"


def value_label(size, col, just="horizontallyCentred"):
    return obj(("version", 1), ("textStyle", obj(("version", 1), ("font", obj(("version", 1), ("name", "Titillium Web"),
               ("style", "SemiBold"), ("height", float(size)))), ("colour", argb(col)),
               ("justification", just + " verticallyCentred"), ("case", "Original"))), ("type", "Value"), ("handleName", "Data"))


def focus(w, h):
    return entry("focus", "Focus", obj(("version", 1), ("backgroundColour", "10203060"), ("outlineColour", "ff2f62c8"),
                 ("backgroundInset", 1.), ("outlineThickness", 2.)), rect(0, 0, w, h), "No", "Show", "WhenFocussed")


def film(file, frames):
    return Obj([("version", 2), ("imageType", "FilmStrip"), ("colour", "0"), ("image", file), ("numFrames", frames), ("handleName", "Data")])


def place(name, key, i, x, y, w, h, accepts="No", invalid="Show"):
    kids.append(entry(name, key, obj(("version", 1), ("handleName", "Data")), rect(x, y, w, h), accepts, invalid, "Always",
                      remap=[("Data", handle(i))]))


def draw_text(x, y, w, h, s, size, col, just="horizontallyCentred"):
    """Preview only: roughly what the MPC's own value label will show."""
    d = ImageDraw.Draw(fg)
    f = font(size * .70 / 2, "bold")
    centred = just == "horizontallyCentred"
    d.text((x + w / 2.0 if centred else x, y + h / 2), s, font=f, fill=col, anchor="mm" if centred else "lm")


def live(name, i, x, y, w, h, size, col=INK, just="horizontallyCentred"):
    """A parameter's value as text (no touch)."""
    key = "live %d %d %d %s %02x" % (w, h, size, just, col[0])
    if key not in defs:
        defs[key] = comp([], [entry("value", "Label", value_label(size, col, just), rect(0, 0, w, h), "No", "Show", "Always")],
                         "00000000", ignore_mouse=True)
    place(name, key, i, x, y, w, h)
    draw_text(x, y, w, h, shown(i), size, col, just)


def picture(name, file, frames, i, x, y, cond=None):
    """A film strip that shows a parameter (no touch)."""
    im = assets[file]
    w, h = im.width, im.height // frames
    kids.append(entry(name, "Image", film(file, frames), rect(x, y, w, h), "No", "Show", "Always", remap=[("Data", handle(i))]))
    fg.alpha_composite(frame_of(file, frames, norm(i)), (int(x), int(y)))


# ---- the marks on the knobs --------------------------------------------------------------------------------------------
def mark(r):
    p = PTR[str(r)]
    box = int(2 * r + 8)
    file = asset("mark_%d.png" % r, lambda: indent_line_strip(box, FRAMES, (box / 2.0, box / 2.0 + p["dy"]), (p["rx"], 0), (0, -p["ry"]),
                                                             sweep=SWEEP, rho=(0.42, 0.86), width=0.16, depth=1.0, paint=(34, 38, 50)))
    return file, box


def knob_component(i, x, y, w, h, kx, ky, r, value=None, name=None, hit=True, size=24):
    """A touch control: the whole cell turns the parameter; the mark turns on the rendered steel knob.
    value = (x, y, w, h) of the text, or None."""
    file, box = mark(r)
    name = name or P[i]["name"]
    over = overlay_of(i)
    key = "knob %d %d %d %d %d %s %s %d" % (w, h, kx - x, ky - y, r, "none" if value is None else rect(value[0] - x, value[1] - y, value[2], value[3]),
                                          over[:2], size)
    if key not in defs:
        kids_ = [focus(w, h), entry("knob", "Knob", knob_filmstrip_data(file, FRAMES), rect(kx - x - box / 2, ky - y - box / 2, box, box),
                                    "No", "Show", "Always")]
        if value:
            kids_.append(entry("value", "Label", value_label(size, VALUE if not value_on_glass[0] else INK),
                               rect(value[0] - x, value[1] - y, value[2], value[3]), "No", "Show", "Always"))
        defs[key] = comp(acts(over), kids_, "00000000")
    place(name, key, i, x, y, w, h, "Yes", "Hide")
    touch.append((len(tabs), name, x, y, w, h))
    fg.alpha_composite(frame_of(file, FRAMES, norm(i)), (int(kx - box / 2), int(ky - box / 2)))
    if value:
        draw_text(value[0], value[1], value[2], value[3], shown(i), size, VALUE if not value_on_glass[0] else INK)


value_on_glass = [False]


def bar_strip(w, h):
    """51 frames of a slim level bar at the foot of a matrix cell."""
    n = 51
    strip = Image.new("RGBA", (w, h * n))
    d = ImageDraw.Draw(strip)
    x0, x1 = 14, w - 14
    for f in range(n):
        y = f * h + h - 7
        d.rounded_rectangle((x0, y, x1, y + 4), 2, fill=(60, 66, 80, 70))
        d.rounded_rectangle((x0, y, x0 + 4 + (x1 - x0 - 4) * f / (n - 1), y + 4), 2, fill=(40, 74, 160, 255))
    return strip


def matrix_cell(i, x, y, w, h, name):
    file = asset("bar_%d_%d.png" % (w, h), lambda: bar_strip(w, h))
    key = "matrix %d %d" % (w, h)
    if key not in defs:
        defs[key] = comp(acts("knob overlay"), [focus(w, h),
                         entry("bar", "Knob", knob_filmstrip_data(file, 51), rect(0, 0, w, h), "No", "Show", "Always"),
                         entry("value", "Label", value_label(25, VALUE), rect(0, 0, w, h - 8), "No", "Show", "Always")], "00000000")
    place(name, key, i, x, y, w, h, "Yes", "Hide")
    touch.append((len(tabs), name, x, y, w, h))
    fg.alpha_composite(frame_of(file, 51, norm(i)), (x, y))
    draw_text(x, y, w, h - 8, shown(i), 25, VALUE)


# ---- keys and lamps ----------------------------------------------------------------------------------------------------
def pressed(w, h):
    s = 3
    im = Image.new("RGBA", (w * s, h * s))
    d = ImageDraw.Draw(im)
    d.ellipse(((w - G.KEY_W) / 2 * s, (h - G.KEY_H) / 2 * s - 6, (w + G.KEY_W) / 2 * s, (h + G.KEY_H) / 2 * s - 6), outline=(90, 150, 255, 220), width=3 * s)
    return im.resize((w, h), Image.LANCZOS)


def key(name, i, cx, cy, value, group, visible=None, w=60, h=52):
    """A key that sets parameter i to choice `value`. visible = (handle id, step or (lo, hi), steps)."""
    x, y = cx - w // 2, cy - h // 2
    on = asset("key_on_%d_%d.png" % (w, h), lambda: pressed(w, h))
    off = asset("hit_area.png", lambda: Image.new("RGBA", (8, 8)))
    inval, invalid = None, "Show"
    if visible:
        v, step, n = visible
        inval = ["RangedEnabling/%d/%d/%d/%s" % (step[0], step[1], n, handle(v)) if isinstance(step, tuple)
                 else "IndexedEnabling/%d/%d/%s" % (step, n, handle(v))]
        invalid = "Hide"
    kids.append(entry(name, "Button", button_data(on, off, value, group), rect(x, y, w, h), "No", invalid, "Always",
                      remap=[("Data", handle(i))], invalidating=inval))


def cycle_key(name, pid, at):
    i = ID[pid]
    n = len(spec.params[i][6])
    for k in range(n):
        key("%s %d" % (name, k + 1), i, at[0], at[1], (k + 1) % n, n, visible=(i, k, n))
    touch.append((len(tabs), name, at[0] - 30, at[1] - 26, 60, 52))


def lamp_dot(d, cx, cy, s):
    d.ellipse(((cx - 4) * s, (cy - 4) * s, (cx + 4) * s, (cy + 4) * s), fill=LAMP + (255,))


def lamps(name, pid, spots, lit_for):
    """spots = [(x, y)]; lit_for(frame) -> index of the lit spot or None."""
    i = ID[pid]
    n = len(spec.params[i][6])
    x0, y0 = min(x for x, _ in spots) - 10, min(y for _, y in spots) - 10
    w, h = max(x for x, _ in spots) + 10 - x0, max(y for _, y in spots) + 10 - y0

    def make():
        s = 3
        strip = Image.new("RGBA", (w, h * n))
        for f in range(n):
            k = lit_for(f)
            im = Image.new("RGBA", (w * s, h * s))
            if k is not None:
                glow = Image.new("RGBA", im.size)
                lamp_dot(ImageDraw.Draw(glow), spots[k][0] - x0, spots[k][1] - y0, s)
                im.alpha_composite(glow.filter(ImageFilter.GaussianBlur(3 * s)))
                lamp_dot(ImageDraw.Draw(im), spots[k][0] - x0, spots[k][1] - y0, s)
                ImageDraw.Draw(im).ellipse(((spots[k][0] - x0 - 2) * s, (spots[k][1] - y0 - 3) * s, (spots[k][0] - x0 + 1) * s,
                                            (spots[k][1] - y0) * s), fill=(255, 190, 170, 255))
            strip.paste(im.resize((w, h), Image.LANCZOS), (0, f * h))
        return strip
    file = asset("lamps_%s.png" % name, make)
    picture("lamps " + name, file, n, i, x0, y0)


def row_mark():
    """4 frames of the Mod Row parameter: a soft box round the printed names that the knobs now mean."""
    w, h = G.COL_W - 16, 112 - 52
    top = G.MOD_LABEL_Y[0] - 10

    def make():
        strip = Image.new("RGBA", (w, h * 4))
        d = ImageDraw.Draw(strip)
        for f, row in enumerate((0, 0, 1, 2)):
            y = f * h + G.MOD_LABEL_Y[row] - 10 - top
            d.rounded_rectangle((4, y, w - 5, y + 19), 4, fill=(70, 120, 220, 55), outline=(40, 80, 180, 210))
        return strip
    file = asset("row.png", make)
    for c in range(4):
        picture("mod row %d" % (c + 1), file, 4, ID["modsel"], G.COL_X + G.COL_W * c + 8, top)


# ---- the screen ---------------------------------------------------------------------------------------------------------
def glass(bg, q):
    """A flat blue-grey screen laid into its rendered frame."""
    x0, y0, x1, y1 = q
    d = ImageDraw.Draw(bg)
    d.rectangle((x0, y0, x1 - 1, y1 - 1), fill=LCD + (255,))
    shade = Image.new("RGBA", bg.size)
    ImageDraw.Draw(shade).rectangle((x0, y0, x1, y0 + 3), fill=(0, 0, 20, 90))
    bg.alpha_composite(shade.filter(ImageFilter.GaussianBlur(2)))


def graph_strip(w, h):
    """66 frames of one column: 0..32 a wave round the middle, 33..65 a level from the floor."""
    strip = Image.new("RGBA", (w, h * 66))
    d = ImageDraw.Draw(strip)
    mid = (h - 1) / 2.0
    for f in range(66):
        top = f * h
        if f <= 32:
            y = mid - (f - 16) / 16.0 * (mid - 3)
            a, b = sorted((y, mid))
            d.rectangle((0, top + a, w - 1, top + b), fill=INK + (64,))
            d.rectangle((0, top + y - 2, w - 1, top + y + 2), fill=INK + (255,))
            d.rectangle((0, top + mid, w - 1, top + mid), fill=INK + (150,))
        else:
            y = h - 3 - (f - 33) / 32.0 * (h - 6)
            d.rectangle((0, top + y, w - 1, top + h - 1), fill=INK + (64,))
            d.rectangle((0, top + y - 1, w - 1, top + y + 2), fill=INK + (255,))
    return strip


def screen():
    x0, y0, x1, y1 = G.GRAPH
    w, h = (x1 - x0) // spec.NCOL, y1 - y0
    file = asset("graph.png", lambda: graph_strip(w, h))
    for c in range(spec.NCOL):
        picture("graph %d" % (c + 1), file, 66, ID["g%d" % c], x0 + c * w, y0)
    a, b, c_, e = G.TITLE_AT
    live("screen title", ID["t_title"], a, b, c_ - a, e - b, 29, INK, "left")
    a, b, c_, e = G.PAGENO_AT
    live("screen page", ID["t_pageno"], a, b, c_ - a, e - b, 27)
    for q, pid in zip(G.NAME_AT, ("t_namea", "t_nameb")):
        live("screen name " + pid[-1], ID[pid], q[0], q[1], q[2] - q[0], q[3] - q[1], 25, INKLIGHT)
    for q, pid in zip(G.VALUE_AT, ("da", "db")):
        live("screen value " + pid[-1], ID[pid], q[0], q[1], q[2] - q[0], q[3] - q[1], 31)


def play_back(bg):
    glass(bg, G.LCD)
    d = ImageDraw.Draw(bg)
    d.line((G.LCD[0] + 8, 86, G.LCD[2] - 8, 86), fill=INK + (255,), width=2)
    x0, y0, x1, y1 = G.GRAPH
    d.line((x0, y1 + 2, x1, y1 + 2), fill=INK + (120,), width=1)
    for q in G.NAME_AT:
        d.rectangle((q[0], q[1], q[2] - 1, q[3] - 1), fill=INK + (255,))


def qmap(groups):
    q = {13 + c - 4 * r: v for c, col in enumerate(groups) for r, v in enumerate(col)}
    return Obj(("Q-Link %d" % n, q.get(n, -1)) for n in range(1, 17))


first_page = None
for num, (name, fnkey, sub, columns) in enumerate(G.PAGES):
    bg = Image.open(CHASSIS / ("plate_%s.png" % G.SLUG[name])).convert("RGBA")
    assert bg.size == (G.W, G.H)
    if name == "PLAY":
        play_back(bg)
    else:
        glass(bg, G.HEAD_LCD)
        for pid, c, r in G.cells(name):
            glass(bg, G.parts(c, r)["window"])
    fg = Image.new("RGBA", bg.size)
    kids = []
    groups, boxes = [], []
    if name == "PLAY":
        value_on_glass[0] = False
        screen()
        row_mark()
        lamps("osc", "oscsel", [(x, y) for x, y, _ in G.LEDS["osc"]], lambda f: f)
        lamps("fil", "filsel", [(x, y) for x, y, _ in G.LEDS["fil"]], lambda f: f)
        lamps("mod", "modsel", [(x, y) for x, y, _ in G.LEDS["mod"]], lambda f: f)
        lamps("shift", "screen", [(x, y) for x, y, _ in G.LEDS["shift"]], lambda f: {4: 0, 5: 1}.get(f))
        # the left side knobs
        sx, sy, sr = G.SELECT
        knob_component(ID["page"], sx - 44, sy - 46, 88, 92, sx, sy, sr, name="Select")
        for pid, (kx, ky, r), nm in zip(("da", "db"), G.DKNOBS, ("Display knob left", "Display knob right")):
            knob_component(ID[pid], kx - 56, ky - 52, 112, 104, kx, ky, r, name=nm)
        vx, vy, vr = G.VOLUME
        knob_component(ID["volume"], vx - 48, vy - 46, 96, 92, vx, vy, vr, name="System Volume")
        # the keys
        play = ID["screen"]
        key("Play", play, G.PLAY_KEY[0], G.PLAY_KEY[1], 0, len(spec.params[play][6]), w=76, h=52)
        touch.append((0, "Play", G.PLAY_KEY[0] - 38, G.PLAY_KEY[1] - 26, 76, 52))
        cycle_key("Osc key", "oscsel", G.KEYS["osc"])
        cycle_key("Filter key", "filsel", G.KEYS["fil"])
        cycle_key("Mod key", "modsel", G.KEYS["mod"])
        sc = ID["screen"]
        sx_, sy_ = G.KEYS["shift"]
        key("Shift to effects", sc, sx_, sy_, 4, 6, visible=(sc, (0, 3), 6))
        key("Shift to arp", sc, sx_, sy_, 5, 6, visible=(sc, 4, 6))
        key("Shift back", sc, sx_, sy_, 4, 6, visible=(sc, 5, 6))
        touch.append((0, "Shift", sx_ - 30, sy_ - 26, 60, 52))
        # the matrix and the four big knobs
        fx = ("x1mix", "x2mix", "arpmode", "arpclock")
        for c in range(4):
            x0, x1 = G.column(c)
            col = []
            for row in range(3):
                i = ID["k%d" % (row * 4 + c + 1)]
                y0, y1 = G.CELL_Y[row]
                matrix_cell(i, x0 + 4, y0, G.COL_W - 8, y1 - y0, P[i]["name"])
                col.append(i)
            i = ID[fx[c]]
            y0, y1 = G.FX_CELL
            cx = (x0 + x1) // 2
            knob_component(i, x0 + 4, y0 + 18, G.COL_W - 8, y1 - y0 - 18, cx, G.FX_KNOB_Y, G.FX_KNOB_R,
                           value=(x0 + 4, G.FX_VALUE[0], G.COL_W - 8, G.FX_VALUE[1] - G.FX_VALUE[0]), size=28)
            col.append(i)
            groups.append(col)
            boxes.append(rect(x0 + 2, G.CELL_Y[0][0] - 2, G.COL_W - 4, G.FX_CELL[1] - G.CELL_Y[0][0] + 4))
    else:
        value_on_glass[0] = True
        a, b, c_, e = G.HEAD_LCD
        live("program name", ID["t_playname"], a + 10, b, c_ - a - 20, e - b, 30, INK, "left")
        cells = G.cells(name)
        for c in range(len(columns)):
            col = []
            for pid, cc, r in cells:
                if cc != c:
                    continue
                p = G.parts(cc, r)
                x0, y0, x1, y1 = G.cell(cc, r)
                wx0, wy0, wx1, wy1 = p["window"]
                knob_component(ID[pid], x0, y0, x1 - x0, y1 - y0, p["knob"][0], p["knob"][1], G.KNOB_R,
                               value=(wx0 + 2, wy0, wx1 - wx0 - 4, wy1 - wy0), size=30)
                col.append(ID[pid])
            groups.append(col)
            if col:
                fx0, fx1 = G.cell(c, 0)[0], G.cell(c, 0)[2]
                boxes.append(rect(fx0 - 2, G.cell(c, 0)[1] - 1, fx1 - fx0 + 4, G.cell(c, len(col) - 1)[3] - G.cell(c, 0)[1] + 2))
    file = "page_%d.png" % num
    assets[file] = bg.convert("RGB")
    tabs.append(obj(("version", 1), ("tabName", name), ("fnKeyIndex", fnkey), ("fnKeySubIndex", sub),
                    ("componentDefinition", comp([], kids, "ffd8d9d6", bg_image=file)), ("qlinkBoundsData", boxes)))
    links.append(obj(("Tab", fnkey + 1), ("SubTab", sub + 1), ("Bank Direction", "Column"), ("Q-Links", qmap(groups))))
    first_page = first_page or groups
    im = bg.copy()
    im.alpha_composite(fg)
    im.convert("RGB").save(args.preview / ("%02d-%s.png" % (num + 1, name)))
    if num == 0:
        im.convert("RGB").save(args.params.parent / "page1.png")
    d = ImageDraw.Draw(im)
    for b in boxes:
        x, y, w, h = map(int, b.split())
        d.rounded_rectangle((x, y, x + w, y + h), 6, outline=(30, 170, 80), width=2)
    im.convert("RGB").save(args.preview / ("%02d-%s (Q-Link frames).png" % (num + 1, name)))

# ---- checks ----------------------------------------------------------------------------------------------------------
for a in range(len(touch)):
    for b in range(a + 1, len(touch)):
        ta, na, ax, ay, aw, ah = touch[a]
        tb, nb, bx, by, bw, bh = touch[b]
        if ta == tb and ax < bx + bw and bx < ax + aw and ay < by + bh and by < ay + ah:
            sys.exit("touch areas overlap on page %d: %s / %s" % (ta + 1, na, nb))
    assert touch[a][4] >= 48 and touch[a][5] >= 48, ("small touch control", touch[a])
placed = set()
for _, _, _, columns in G.PAGES[1:]:
    placed |= {pid for col in columns for pid in col}
DEAD = {"o3steps", "x1p7"}   # the oscillator and effect layouts are alike; Osc 3 has no wavetables, no FX1 effect has a 7th value
missing = [p[0] for p in spec.params[:spec.SOUND] if p[0] not in placed and p[0] not in DEAD and not (p[0][0] == "s" and p[0][1].isdigit())]
assert not missing, "not on any page: %s" % missing

total = 0
for name, im in assets.items():
    im.save(args.out / name, optimize=True)
    if not name.startswith("page_"):
        total += im.width * im.height * 4
print("skin: %d images, film strips and pictures unpack to %.1f MB (pages %.1f MB)" %
      (len(assets), total / 1e6, len(tabs) * 1280 * 628 * 4 / 1e6))
strings = [obj(("key", handle(i)), ("value", q[6])) for i, q in enumerate(spec.params) if q[2] == "choice"]
info = obj(("version", 1), ("type", "CompleteDescription"))
tui = obj(("version", 1), ("componentDefinitions", obj(("version", 2), ("importFiles", []), ("localComponentDefinitions",
          [obj(("key", k), ("value", v)) for k, v in defs.items()]))), ("replacementStrings", strings), ("info", info), ("tabs", tabs))
q = obj(("version", 4), ("info", info), ("Screen Mode Q-Links", obj(("version", 4), ("map", links))),
        ("Program Mode Q-Links", qmap(first_page)))
for fn, data in (("TUI", obj(("pageData", tui))), ("Q-Links", q)):
    (args.out / (fn + ".json")).write_text(dump_json(data) + "\n", encoding="utf8")

# the Sounds tile's background: the screen's blue with a wave, and two of the steel encoders
page1 = Image.open(args.params.parent / "page1.png").convert("RGBA")
tile = Image.new("RGBA", (540, 220))
d = ImageDraw.Draw(tile)
for y in range(220):
    k = y / 219.0
    d.line((0, y, 540, y), fill=(int(28 + 60 * k), int(62 + 100 * k), int(150 + 60 * k), 255))
pts = [(x, 110 - 64 * ((((x / 135.0) % 1.0) * 2 - 1) if (x // 135) % 4 < 2 else (1 if (x % 135) < 60 else -1))) for x in range(0, 541, 3)]
d.line(pts, fill=(186, 232, 255, 255), width=7)
sx, sy, sr = G.DKNOBS[0]
cut = page1.crop((sx - 46, sy - 52, sx + 46, sy + 44))
round_ = Image.new("L", cut.size, 0)
ImageDraw.Draw(round_).ellipse((4, 6, 88, 92), fill=255)
cut.putalpha(round_.filter(ImageFilter.GaussianBlur(1)))
for x in (14, 434):
    tile.alpha_composite(cut.resize((92, 96), Image.LANCZOS), (x, 108))
tile.convert("RGB").save(args.params.parent / "tile_art.png")
