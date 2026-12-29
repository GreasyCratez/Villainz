"""Where everything sits on Villainz's pages (screen pixels, 1280 x 628). panel_paint.py, render_plates.py and
make_skin.py all read this one file, so the print, the hardware and the touch areas cannot drift apart.

The instrument: a white metal desktop panel. Page 1 is the machine: the dark plate with the Select knob at the upper
left, the blue-grey screen with its two knobs under it, the big name lower left, and the parameter matrix on the right
with four keys and lamps and the four brushed steel knobs under its columns. The other pages are cut from the same
panel: rows of steel knobs, each with its own little screen.
"""
import spec

W, H = 1280, 628
PPU = 100.0
TILT = 15.0

# ---- page 1 ----------------------------------------------------------------------------------------------------------
PLATE = (14, 40, 176, 302)                   # dark plate, upper left
MIDI_LED = (32, 62)
SELECT = (96, 132, 37)                       # x, y, radius
PLAY_KEY = (96, 236, 64, 34)                 # centre, width, height
LCD = (190, 46, 478, 300)
GRAPH = (206, 92, 462, 200)                  # 64 columns of 4 px
TITLE_AT = (202, 54, 424, 84)
PAGENO_AT = (410, 54, 470, 84)
NAME_AT = ((198, 210, 332, 240), (336, 210, 470, 240))
VALUE_AT = ((198, 244, 332, 290), (336, 244, 470, 290))
DKNOBS = ((262, 376, 39), (406, 376, 39))
DBOX = (192, 316, 476, 440)
VOLUME = (96, 372, 36)
LOGO_Y = 496                                 # the big name
KEY_X = 537                                  # the matrix's key column
LED_X = 588
COL_X = 664                                  # the first of four columns
COL_W = 150


def column(c):
    return COL_X + COL_W * c, COL_X + COL_W * c + COL_W


BANDS = (("Oscillators", 38, 150), ("Filters", 154, 260), ("Modulation", 264, 402))
BAR_H = 22
LABEL_Y = (74, 189)                          # printed names of the oscillator and filter rows
MOD_LABEL_Y = (298, 317, 336)                # envelope, LFO, matrix
CELL_Y = ((88, 146), (202, 256), (348, 398))  # value cells of the three rows
FX_BAR = (406, 428)
FX_LABEL_Y = 440
FX_CELL = (432, 592)                         # value and the big knob under it
FX_VALUE = (452, 488)
FX_KNOB_Y = 541
FX_KNOB_R = 40
KEYS = {"osc": (KEY_X, 100), "fil": (KEY_X, 208), "mod": (KEY_X, 324), "shift": (KEY_X, 456)}
KEY_W, KEY_H = 56, 30
LEDS = {"osc": [(LED_X, 82 + 20 * i, str(i + 1)) for i in range(3)],
        "fil": [(LED_X, 196 + 22 * i, str(i + 1)) for i in range(2)],
        "mod": [(LED_X, 298 + 24 * i, t) for i, t in enumerate(("Filter Env", "Amp Env", "LFO", "Matrix"))],
        "shift": [(LED_X, 444 + 24 * i, t) for i, t in enumerate(("Effects", "Arp"))]}
MARK = (1146, 586, 96)                       # our mark: x, y, width

# ---- the other pages ---------------------------------------------------------------------------------------------------
HEAD_H = 58
HEAD_LCD = (870, 10, 1262, 50)               # the program name
COLS, COL0, CW = 4, 8, 316
ROW0, RH = 66, 139
KNOB_R = 34


def cell(c, r):
    x, y = COL0 + CW * c, ROW0 + RH * r
    return (x + 4, y + 2, x + CW - 4, y + RH - 4)


def parts(c, r):
    x0, y0, x1, y1 = cell(c, r)
    return dict(knob=(x0 + 52, y0 + 72), window=(x0 + 100, y0 + 50, x1 - 8, y0 + 102), label=(x0 + 100, y0 + 12, x1 - 8, y0 + 46))


def _osc(n):
    p = "o%d" % n
    last = {1: "alloc", 2: "sync", 3: "unison"}[n]
    return [[p + "shape", p + "oct", p + "semi", p + "detune"], [p + "level", p + "bal", p + "pw", p + "pwmsrc"],
            [p + "pwm", p + "fmsrc", p + "fm", p + "brill"], [p + "ktrk", p + "bend"] + ([p + "steps"] if n < 3 else []) + [last]]


def _fil(n):
    p = "f%d" % n
    return [[p + "type", p + "cut", p + "res", p + "env"], [p + "ktrk", p + "envvel", p + "modsrc", p + "mod"],
            [p + "fmsrc", p + "fm", p + "drive", p + "curve"], [p + "pan", p + "pansrc", p + "panamt", "routing"]]


def _env(a, b):
    out = []
    for p in (a, b):
        out += [[p + "mode", p + "a", p + "al", p + "d"], [p + "s", p + "d2", p + "s2", p + "r"]]
    return out


def _lfo(n):
    p = "l%d" % n
    return [[p + "shape", p + "speed", p + "sync", p + "clock"], [p + "phase", p + "ktrk", p + "delay", p + "fade"]]


def _mtx(a):
    return [["m%dsrc" % i, "m%damt" % i, "m%ddst" % i] for i in range(a, a + 4)]


def _fx(n):
    p = "x%d" % n
    return [[p + "type", p + "mix", p + "p1", p + "p2"], [p + "p3", p + "p4", p + "p5", p + "p6"], ([p + "p7"] if n == 2 else []), []]


# (tab name, function key, sub tab, columns of parameter ids)
PAGES = [("PLAY", 0, 0, None)]
for n in (1, 2, 3):
    PAGES.append(("OSC %d" % n, 1, n - 1, _osc(n)))
PAGES.append(("MIX", 1, 3, [["ringlev", "ringbal", "noiselev", "noisebal"], ["noisecol", "unison", "unidet", "glide"],
                            ["glidemode", "gliderate", "pitchsrc", "pitchamt"], ["volume", "ampvol", "ampvel", "alloc"]]))
PAGES += [("FILTER 1", 2, 0, _fil(1)), ("FILTER 2", 2, 1, _fil(2))]
PAGES += [("FILT AMP ENV", 3, 0, _env("fe", "ae")), ("ENV 3 4", 3, 1, _env("e3", "e4")),
          ("LFO 1 2", 3, 2, _lfo(1) + _lfo(2)), ("LFO 3", 3, 3, _lfo(3) + [["ampvol", "ampvel"], []])]
for k in range(4):
    PAGES.append(("MTX %d-%d" % (k * 4 + 1, k * 4 + 4), 4, k, _mtx(k * 4 + 1)))
PAGES.append(("MODIFIERS", 4, 4, [["md%da" % i, "md%db" % i, "md%dop" % i, "md%dc" % i] for i in range(1, 5)]))
PAGES += [("EFFECT 1", 5, 0, _fx(1)), ("EFFECT 2", 5, 1, _fx(2))]
PAGES.append(("ARP", 5, 2, [["arpmode", "arpclock", "arptempo", "arppat"], ["arpdir", "arpoct", "arplen", "arptf"],
                            ["arpvel", "arpplen", "arpreset"], []]))
PAGES.append(("ARP STEPS", 5, 3, [["steppos", "est", "eac", "egl"], ["etm", "eln"], [], []]))

SLUG = {p[0]: p[0].lower().replace(" ", "_") for p in PAGES}


def cells(page):
    """[(parameter id, column, row)] of a page after the first."""
    columns = next(p[3] for p in PAGES if p[0] == page)
    return [(pid, c, r) for c, col in enumerate(columns) for r, pid in enumerate(col)]


def label(pid):
    """The printed name over a knob."""
    name = spec.params[spec.ID[pid]][1]
    fixed = {"sync": "Sync to Osc 3", "routing": "Routing", "volume": "System Volume", "ampvol": "Amp Volume",
             "ampvel": "Amp Velocity", "alloc": "Allocation", "unison": "Unisono", "unidet": "Unisono Detune",
             "noisecol": "Noise Colour", "noisebal": "Noise Balance", "est": "Type", "eac": "Accent", "egl": "Glide",
             "etm": "Timing", "eln": "Length", "steppos": "Step"}
    if pid in fixed:
        return fixed[pid]
    if pid.startswith("o") and pid[1].isdigit():
        return name.split(" ", 1)[1]
    if pid[:2] in ("f1", "f2"):
        return name.split(" ", 1)[1]
    if pid[:2] in ("fe", "ae", "e3", "e4"):
        word = {"fe": "Filter", "ae": "Amp", "e3": "Env 3", "e4": "Env 4"}[pid[:2]]
        return word + " " + name.split(" ", 1)[1]
    if pid[0] == "l" and pid[1].isdigit():
        return "LFO %s %s" % (pid[1], name.split(" ", 1)[1])
    if pid.startswith("md"):
        return {"a": "Source A", "b": "Source B", "c": "Constant", "p": "Operation"}[pid[-1]] + " " + pid[2]
    if pid.startswith("m") and pid[1].isdigit():
        n, what = pid[1:-3], pid[-3:]
        return {"src": "Source ", "amt": "Amount ", "dst": "Target "}[what] + n
    if pid.startswith("x"):
        tail = pid[2:]
        return "Effect %s %s" % (pid[1], {"type": "Type", "mix": "Mix"}.get(tail, "Value " + tail[1:]))
    if pid.startswith("arp"):
        return {"arpmode": "Mode", "arpclock": "Clock", "arptempo": "Tempo", "arppat": "Pattern", "arpdir": "Direction",
                "arpoct": "Octaves", "arplen": "Note Length", "arptf": "Timing Factor", "arpvel": "Velocity",
                "arpplen": "Pattern Length", "arpreset": "Pattern Reset"}[pid]
    return name
