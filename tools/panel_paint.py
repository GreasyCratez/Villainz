"""The print on Villainz's panel, one picture per page, drawn from code (2x screen pixels).

    python tools/panel_paint.py          writes tools/chassis/print_<page>.png

A white powder-coated panel, a dark slate plate, slate lettering, grey title bars. All lettering original; our own
name and mark only. The screens are flat colour and are laid over the rendered plate by make_skin.py.
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gc_mark  # noqa: E402
import panel_geom as G  # noqa: E402

S = 2
WHITE = (219, 220, 217)          # the panel
INK = (38, 44, 55)               # lettering
SOFT = (52, 58, 70)
RULE = (150, 153, 156)
BAR = (90, 96, 108)
BARTEXT = (238, 238, 234)
SLATE = (66, 74, 88)
SLATETEXT = (232, 233, 230)
OUT = os.path.join(HERE, "chassis")


def font(size, kind="semi"):
    name = {"semi": "BarlowSemiCondensed-SemiBold.ttf", "medium": "BarlowSemiCondensed-Medium.ttf",
            "black": "TitilliumWeb-Black.ttf", "bold": "TitilliumWeb-Bold.ttf"}[kind]
    return ImageFont.truetype(os.path.join(HERE, "fonts", name), int(round(size * S)))


def text(d, x, y, s, size, fill=INK, anchor="mm", kind="semi", fit=None):
    f = font(size, kind)
    w = f.getlength(s)
    if fit and w > fit * S:
        k = fit * S / w
        assert k >= 0.72, (s, w / S, fit)
        asc, desc = f.getmetrics()
        m = Image.new("L", (int(w) + 8, asc + desc + 8), 0)
        ImageDraw.Draw(m).text((4, 4), s, font=f, fill=255)
        m = m.resize((max(1, int(round(m.width * k))), m.height), Image.LANCZOS)
        left = x * S - (m.width / 2 if anchor[0] == "m" else m.width - 4 * k if anchor[0] == "r" else 4 * k)
        d._image.paste(Image.new("RGB", m.size, fill), (int(round(left)), int(round(y * S - (asc + desc) / 2 - 4))), m)
        return fit
    d.text((x * S, y * S), s, font=f, fill=fill, anchor=anchor)
    return w / S


def rr(d, box, r, fill=None, outline=None, width=1):
    d.rounded_rectangle([v * S for v in box], radius=r * S, fill=fill, outline=outline, width=int(width * S))


def line(d, p, fill=RULE, w=1.0):
    d.line([(a * S, b * S) for a, b in p], fill=fill, width=max(1, int(w * S)))


def bar(d, x0, x1, y, s):
    rr(d, (x0, y, x1, y + G.BAR_H), 2, BAR)
    text(d, (x0 + x1) / 2, y + G.BAR_H / 2, s, 18, BARTEXT)


def page_play(img, d):
    # the sockets named along the back edge
    x = 16
    for s in ("POWER", "DC 12V", "MIDI IN", "USB", "LEFT / STEREO OUT", "RIGHT", "PHONES"):
        w = text(d, x + 8, 19, s, 17, SOFT, "lm")
        rr(d, (x, 8, x + w + 16, 30), 3, outline=RULE)
        x += w + 30
    # the dark plate
    rr(d, G.PLATE, 8, SLATE)
    text(d, G.MIDI_LED[0] + 16, G.MIDI_LED[1], "MIDI", 18, SLATETEXT, "lm")
    text(d, G.SELECT[0], G.SELECT[1] + G.SELECT[2] + 18, "Select", 20, SLATETEXT)
    text(d, G.PLAY_KEY[0], G.PLAY_KEY[1] + 32, "Play", 22, SLATETEXT)
    # the knobs under the screen, in their outline
    rr(d, G.DBOX, 6, outline=SOFT, width=1.5)
    text(d, G.VOLUME[0], G.VOLUME[1] + G.VOLUME[2] + 20, "System Volume", 19, INK, fit=150)
    # the name
    f = 96
    while font(f, "black").getlength("VILLAINZ") > 448 * S:
        f -= 1
    text(d, 24, G.LOGO_Y + 36, "VILLAINZ", f, INK, "lm", "black")
    x, spread = 262, "SYNTHESIZER"
    total = sum(font(19, "medium").getlength(c) for c in spread) / S
    gap = (472 - 262 - total) / (len(spread) - 1)
    for c in spread:
        x += text(d, x, G.LOGO_Y + 104, c, 19, INK, "lm", "medium") + gap
    gc_mark.stamp(img, G.MARK[0] * S, G.MARK[1] * S, G.MARK[2] * S, INK)
    # the matrix
    left, right = G.KEY_X - 36, G.COL_X + 4 * G.COL_W
    for name, y0, y1 in G.BANDS:
        bar(d, G.COL_X + 4, right - 4, y0, name)
        line(d, [(left, y1 + 1), (right, y1 + 1)])
    bar(d, G.COL_X + 4, G.COL_X + 2 * G.COL_W - 6, G.FX_BAR[0], "Effects")
    bar(d, G.COL_X + 2 * G.COL_W + 6, right - 4, G.FX_BAR[0], "Arpeggiator")
    for c in range(1, 4):
        x = G.column(c)[0]
        for _, y0, y1 in G.BANDS:
            line(d, [(x, y0 + 28), (x, y1 - 8)])
        line(d, [(x, G.FX_CELL[0] + 4), (x, G.FX_CELL[1] - 8)])
    rows = (("Shape", "Semitone", "Detune", "Level"), ("Cutoff", "Resonance", "Type", "Env Amount"))
    for y, names in zip(G.LABEL_Y, rows):
        for c, s in enumerate(names):
            text(d, sum(G.column(c)) / 2, y, s, 20)
    for y, names in zip(G.MOD_LABEL_Y, (("Attack", "Decay", "Sustain", "Release"), ("Shape 1", "Speed 1", "Shape 2", "Speed 2"),
                                         ("Select", "Source", "Amount", "Destination"))):
        for c, s in enumerate(names):
            text(d, sum(G.column(c)) / 2, y, s, 18)
    for c, s in enumerate(("Mix 1", "Mix 2", "Mode", "Clock")):
        text(d, sum(G.column(c)) / 2, G.FX_LABEL_Y, s, 20)
    for k, leds in G.LEDS.items():
        for x, y, s in leds:
            text(d, x + 11, y, s, 17, INK, "lm", fit=G.COL_X - x - 14)
    for k, (s, dy) in {"osc": ("Osc", 0), "fil": ("Filter", 0), "mod": ("Mod", 0), "shift": ("Shift", 0)}.items():
        x, y = G.KEYS[k]
        text(d, x, y + 30, s, 18, SOFT)


TITLES = {"OSC 1": "Oscillator 1", "OSC 2": "Oscillator 2", "OSC 3": "Oscillator 3", "MIX": "Mixer, Unisono and Amp",
          "FILTER 1": "Filter 1", "FILTER 2": "Filter 2", "FILT AMP ENV": "Filter and Amp Envelopes",
          "ENV 3 4": "Envelopes 3 and 4", "LFO 1 2": "LFO 1 and 2", "LFO 3": "LFO 3 and Amp",
          "MTX 1-4": "Modulation Matrix 1 - 4", "MTX 5-8": "Modulation Matrix 5 - 8", "MTX 9-12": "Modulation Matrix 9 - 12",
          "MTX 13-16": "Modulation Matrix 13 - 16", "MODIFIERS": "Modifiers", "EFFECT 1": "Effect 1", "EFFECT 2": "Effect 2",
          "ARP": "Arpeggiator", "ARP STEPS": "Arpeggiator Steps (Pattern: User)"}


def page_other(img, d, name):
    text(d, 20, 31, "VILLAINZ", 34, INK, "lm", "black")
    text(d, 236, 33, TITLES[name], 27, INK, "lm", "bold", fit=470)
    gc_mark.stamp(img, 740 * S, 12 * S, 104 * S, INK)
    line(d, [(8, G.HEAD_H + 2), (1272, G.HEAD_H + 2)], RULE, 2)
    cells = G.cells(name)
    for c in range(1, 4):
        if name == "ARP STEPS" and c >= 2:
            continue
        x = G.COL0 + G.CW * c
        line(d, [(x, G.ROW0 + 8), (x, 620)])
    for pid, c, r in cells:
        p = G.parts(c, r)
        x0, y0, x1, y1 = p["label"]
        s = G.label(pid)
        if name.startswith("EFFECT") and pid[2] == "p":
            s = "Value " + pid[3:]
        text(d, x0 + 4, (y0 + y1) / 2 + 4, s, 21, INK, "lm", fit=x1 - x0 - 6)
    if name == "ARP STEPS":
        for i, t in enumerate(("These sixteen steps play when the Pattern on the ARP page is User.",
                               "Step: which of the sixteen you are editing.",
                               "Type: normal, pause, tie to the previous note, first, last, chord, random.",
                               "Accent: silent, softer or louder.   Glide: slide into the step.",
                               "Timing: early or late.   Length: shorter or longer (Timing Factor scales it).")):
            text(d, 660, 200 + i * 40, t, 20, SOFT, "lm", fit=600)
    if name.startswith("EFFECT"):
        text(d, 1000, 560, "Each value names itself.", 20, SOFT)


def main():
    os.makedirs(OUT, exist_ok=True)
    for name, *_ in G.PAGES:
        img = Image.new("RGB", (G.W * S, G.H * S), WHITE)
        d = ImageDraw.Draw(img)
        d._image = img
        if name == "PLAY":
            page_play(img, d)
        else:
            page_other(img, d, name)
        img.save(os.path.join(OUT, "print_%s.png" % G.SLUG[name]))
    print("print: %d pages" % len(G.PAGES))


if __name__ == "__main__":
    main()
