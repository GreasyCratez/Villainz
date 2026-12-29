"""The parameter contract of Villainz: order and ids are permanent once released. Writes src/vz_params.h and plugin.json.
The probe and the skin read the same file, so nothing can drift.

    python tools/spec.py
"""
import json
import pathlib

VERSION = "0.1.0"
UID = "Vlnz"
DESCRIPTION = ("Desktop wavetable and virtual-analogue synth with a white panel and a live blue display: three oscillators "
               "with wavetables of its own, sync, FM and ring modulation, two multimode filters with comb filters in series "
               "or parallel, four envelopes, three LFOs, a 16 slot modulation matrix, an arpeggiator and two effects. "
               "8 voices, 64 programs.")
root = pathlib.Path(__file__).resolve().parents[1]

params = []   # (id, name, kind, default, lo, hi, choices, automatable)


def add(id, name, val, lo=0, hi=127, auto=True):
    params.append((id, name, "int", val, lo, hi, None, auto))
    return len(params) - 1


def choice(id, name, opts, index=0, auto=True):
    params.append((id, name, "choice", index, 0, len(opts) - 1, list(opts), auto))
    return len(params) - 1


def flt(id, name, auto=False):
    params.append((id, name, "float", 0.0, 0.0, 1.0, None, auto))
    return len(params) - 1


OFFON = ["Off", "On"]
TABLES = ["Glass Bell", "Vowel Arc", "Sync Sweep", "PWM Fold", "Organ Stops", "Reed", "Hollow Pipe", "Saw Bloom",
          "Square Melt", "Formant Low", "Formant High", "Robot Talk", "Tine", "Mallet", "Choir Haze", "Brass Edge",
          "Resonant Peak", "Comb Teeth", "Odd Stack", "Octave Ladder", "Fifths", "Metal Plate", "Noise Grit", "Bit Stairs",
          "Phase Bend", "Window Sync", "Pluck Decay", "Thin Wire", "Deep Sub", "Spectral Walk", "Double Peak", "Crystal"]
CLASSIC = ["Off", "Pulse", "Saw", "Triangle", "Sine"]
OCTAVES = ["128'", "64'", "32'", "16'", "8'", "4'", "2'", "1'", "1/2'"]
MODSRC = ["off", "LFO1", "LFO1*MW", "LFO2", "LFO2*Prs", "LFO3", "FilterEnv", "AmpEnv", "Env3", "Env4", "Keytrack",
          "Velocity", "Rel Velo", "Pressure", "Poly Prs", "Pitchbend", "Modwheel", "Sustain", "Foot Ctr", "BreathCtr",
          "Control W", "Control X", "Control Y", "Control Z", "Unisono V", "Modifier 1", "Modifier 2", "Modifier 3",
          "Modifier 4", "minimum", "MAXIMUM"]
FMSRC = ["off", "Osc 1", "Osc 2", "Osc 3", "Noise", "LFO 1", "LFO 2", "LFO 3", "FilterEnv", "AmpEnv", "Env 3", "Env 4"]
DESTS = ["Pitch", "O1 Pitch", "O1 FM", "O1 PW", "O2 Pitch", "O2 FM", "O2 PW", "O3 Pitch", "O3 FM", "O3 PW",
         "O1 Level", "O1 Bal", "O2 Level", "O2 Bal", "O3 Level", "O3 Bal", "Ring Level", "Ring Bal", "Noise Level",
         "Noise Bal", "F1 Cutoff", "F1 Reson", "F1 FM", "F1 Drive", "F1 Pan", "F2 Cutoff", "F2 Reson", "F2 FM",
         "F2 Drive", "F2 Pan", "Volume", "LFO1 Speed", "LFO2 Speed", "LFO3 Speed", "FE Attack", "FE Decay", "FE Sust",
         "FE Release", "AE Attack", "AE Decay", "AE Sust", "AE Release", "E3 Attack", "E3 Decay", "E3 Sust",
         "E3 Release", "E4 Attack", "E4 Decay", "E4 Sust", "E4 Release", "M1 Amount", "M2 Amount", "M3 Amount", "M4 Amount"]
FTYPES = ["Bypass", "LP 24dB", "LP 12dB", "BP 24dB", "BP 12dB", "HP 24dB", "HP 12dB", "Notch 24", "Notch 12",
          "Comb +", "Comb -", "Wave LP"]
CURVES = ["Clipping", "Tube", "Hard", "Medium", "Soft", "Pickup 1", "Pickup 2", "Rectifier", "Square", "Binary",
          "Overflow", "Sine Shape", "Osc 1 Mod"]
EMODES = ["ADSR", "ADS1DS2R", "One Shot", "Loop S1S2", "Loop All"]
LSHAPES = ["Sine", "Triangle", "Square", "Saw", "Random", "S&H"]
OPS = ["+", "-", "*", "XOR", "OR", "AND", "min", "MAX"]
FX1 = ["Bypass", "Chorus", "Flanger", "Phaser", "Overdrive", "Triple FX"]
FX2 = FX1 + ["Delay", "Clk Delay", "Reverb"]
ARPMODE = ["off", "on", "One Shot", "Hold"]
CLOCKS = ["1/96", "1/48", "1/32", "1/16T", "1/32.", "1/16", "1/8T", "1/16.", "1/8", "1/4T", "1/8.", "1/4",
          "1/2T", "1/4.", "1/2", "1/1T", "1/2.", "1/1"]
ARPLEN = CLOCKS + ["legato"]
ARPVEL = ["Each Note", "First Note", "Last Note", "fix 32", "fix 64", "fix 100", "fix 127"]
ARPDIR = ["Up", "Down", "Alt Up", "Alt Down"]
STEPS = ["normal", "pause", "previous", "first", "last", "first+last", "chord", "random"]
ACCENT = ["silent", "-3", "-2", "-1", "0", "+1", "+2", "+3"]
TIMING = ["random", "-3", "-2", "-1", "0", "+1", "+2", "+3"]
STEPLEN = ["legato", "-3", "-2", "-1", "0", "+1", "+2", "+3"]

# ---- sound ------------------------------------------------------------------------------------------------------------
add("volume", "Volume", 100)                                  # parameter 0: the MPC nudges it on every load
OSC_FIELDS = ["shape", "oct", "semi", "detune", "level", "bal", "pw", "pwmsrc", "pwm", "fmsrc", "fm", "ktrk", "bend",
              "brill", "steps"]
for o in (1, 2, 3):
    p, n = "o%d" % o, "Osc%d " % o
    choice(p + "shape", n + "Shape", CLASSIC + TABLES if o < 3 else CLASSIC, 2 if o == 1 else 0)
    choice(p + "oct", n + "Octave", OCTAVES, 4)
    add(p + "semi", n + "Semi", 0, -12, 12)
    add(p + "detune", n + "Detune", 0, -64, 63)
    add(p + "level", n + "Level", 127 if o == 1 else 0)
    add(p + "bal", n + "Balance", -64, -64, 63)
    add(p + "pw", n + "PulseWidth", 127 if o == 1 else 64)
    choice(p + "pwmsrc", n + "PWM Src", MODSRC, 1)
    add(p + "pwm", n + "PWM Amt", 0, -64, 63)
    choice(p + "fmsrc", n + "FM Src", FMSRC, 0)
    add(p + "fm", n + "FM Amt", 0)
    add(p + "ktrk", n + "Keytrack", 50, -100, 98)             # shown as percent: value * 2
    add(p + "bend", n + "Bend", 2, -24, 24)
    add(p + "brill", n + "Brilliance", 64)
    choice(p + "steps", n + "WT Steps", ["Smooth", "Stepped"], 0)
choice("sync", "Osc2 Sync", OFFON, 0)
add("ringlev", "Ring Level", 0)
add("ringbal", "Ring Balance", -64, -64, 63)
add("noiselev", "Noise Level", 0)
add("noisebal", "Noise Bal", -64, -64, 63)
add("noisecol", "Noise Colour", 0, -64, 63)
choice("alloc", "Allocation", ["Poly", "Mono"], 0)
choice("unison", "Unisono", ["off", "dual", "3", "4", "5", "6"], 0)
add("unidet", "Uni Detune", 20)
choice("glide", "Glide", OFFON, 0)
choice("glidemode", "Glide Mode", ["Portamento", "fingered P", "Glissando", "fingered G"], 0)
add("gliderate", "Glide Rate", 40)
choice("pitchsrc", "Pitch Src", MODSRC, 2)
add("pitchamt", "Pitch Amt", 0, -64, 63)

FIL_FIELDS = ["type", "cut", "res", "env", "ktrk", "envvel", "modsrc", "mod", "fmsrc", "fm", "drive", "curve", "pan",
              "pansrc", "panamt"]
for f in (1, 2):
    p, n = "f%d" % f, "F%d " % f
    choice(p + "type", n + "Type", FTYPES, 1 if f == 1 else 0)
    add(p + "cut", n + "Cutoff", 90 if f == 1 else 127)
    add(p + "res", n + "Resonance", 20)
    add(p + "env", n + "Env Amt", 20 if f == 1 else 0, -64, 63)
    add(p + "ktrk", n + "Keytrack", 25, -100, 98)
    add(p + "envvel", n + "Env Velo", 0, -64, 63)
    choice(p + "modsrc", n + "Mod Src", MODSRC, 1)
    add(p + "mod", n + "Mod Amt", 0, -64, 63)
    choice(p + "fmsrc", n + "FM Src", FMSRC, 0)
    add(p + "fm", n + "FM Amt", 0)
    add(p + "drive", n + "Drive", 0)
    choice(p + "curve", n + "Curve", CURVES, 1)
    add(p + "pan", n + "Pan", 0, -64, 63)
    choice(p + "pansrc", n + "Pan Src", MODSRC, 1)
    add(p + "panamt", n + "Pan Amt", 0, -64, 63)
choice("routing", "Routing", ["parallel", "serial"], 0)
add("ampvol", "Amp Volume", 100)
add("ampvel", "Amp Velocity", 24, -64, 63)

ENV_FIELDS = ["mode", "a", "al", "d", "s", "d2", "s2", "r"]
for e, (pre, n) in enumerate((("fe", "FiltEnv "), ("ae", "AmpEnv "), ("e3", "Env3 "), ("e4", "Env4 "))):
    choice(pre + "mode", n + "Mode", EMODES, 0)
    add(pre + "a", n + "Attack", 0)
    add(pre + "al", n + "A Level", 127)
    add(pre + "d", n + "Decay", 64)
    add(pre + "s", n + "Sustain", 127 if pre == "ae" else 64)
    add(pre + "d2", n + "Decay 2", 64)
    add(pre + "s2", n + "Sustain 2", 64)
    add(pre + "r", n + "Release", 20)

LFO_FIELDS = ["shape", "speed", "sync", "clock", "phase", "ktrk", "delay", "fade"]
for l in (1, 2, 3):
    p, n = "l%d" % l, "LFO%d " % l
    choice(p + "shape", n + "Shape", LSHAPES, 1 if l == 1 else 0)
    add(p + "speed", n + "Speed", [70, 40, 55][l - 1])
    choice(p + "sync", n + "Sync", OFFON, 0)
    choice(p + "clock", n + "Clocked", OFFON, 0)
    add(p + "phase", n + "Phase", 0, 0, 36)                    # 0 = free, k = (k-1)*10 degrees ... 36 = 350
    add(p + "ktrk", n + "Keytrack", 0, -100, 98)
    add(p + "delay", n + "Delay", 0)
    add(p + "fade", n + "Fade", 0, -64, 63)

for i in range(1, 17):
    choice("m%dsrc" % i, "Mtx%d Source" % i, MODSRC, 0)
    add("m%damt" % i, "Mtx%d Amount" % i, 0, -64, 63)
    choice("m%ddst" % i, "Mtx%d Dest" % i, DESTS, 0)
for i in range(1, 5):
    choice("md%da" % i, "Modif%d A" % i, MODSRC, 0)
    choice("md%db" % i, "Modif%d B" % i, ["const"] + MODSRC[1:], 0)
    choice("md%dop" % i, "Modif%d Op" % i, OPS, 0)
    add("md%dc" % i, "Modif%d Const" % i, 0)

for f in (1, 2):
    p, n = "x%d" % f, "FX%d " % f
    choice(p + "type", n + "Type", FX1 if f == 1 else FX2, 0)
    add(p + "mix", n + "Mix", 64)
    for k, d in enumerate((40, 64, 64, 64, 64, 64, 40), 1):
        add("%sp%d" % (p, k), "%sP%d" % (n, k), d)

choice("arpmode", "Arp Mode", ARPMODE, 0)
choice("arpclock", "Arp Clock", CLOCKS, 5)
add("arptempo", "Arp Tempo", 39, 39, 300)                      # 39 = the MPC's tempo
choice("arppat", "Arp Pattern", ["off", "User"] + [str(i) for i in range(1, 16)], 0)
choice("arpdir", "Arp Direction", ARPDIR, 0)
add("arpoct", "Arp Octaves", 1, 1, 10)
choice("arplen", "Arp Length", ARPLEN, 5)
add("arptf", "Arp Timing", 0)
choice("arpvel", "Arp Velocity", ARPVEL, 0)
add("arpplen", "Arp PatLen", 16, 1, 16)
choice("arpreset", "Arp PatReset", OFFON, 0)
STEP_FIELDS = [("st", "Type", STEPS, 0), ("ac", "Accent", ACCENT, 4), ("gl", "Glide", OFFON, 0),
               ("tm", "Timing", TIMING, 4), ("ln", "Length", STEPLEN, 4)]
for s in range(1, 17):
    for pre, label, opts, dflt in STEP_FIELDS:
        choice("s%d%s" % (s, pre), "Step%d %s" % (s, label), opts, dflt, auto=False)
SOUND = len(params)                                            # programs set the parameters up to here

# ---- the panel: which rows the matrix shows, what the display shows --------------------------------------------------
choice("oscsel", "Osc Select", ["1", "2", "3"], 0, auto=False)
choice("filsel", "Filter Sel", ["1", "2"], 0, auto=False)
choice("modsel", "Mod Row", ["Filter Env", "Amp Env", "LFO", "Matrix"], 0, auto=False)
add("mslot", "Matrix Slot", 1, 1, 16, auto=False)
choice("screen", "Screen", ["Play", "Osc", "Filter", "Mod", "Effects", "Arp"], 0, auto=False)
add("page", "Select", 1, 1, 16, auto=False)
add("steppos", "Step Position", 1, 1, 16)
PANEL = len(params)
PROXY = len(params)
for i in range(12):
    flt("k%d" % (i + 1), "Matrix %d %s" % (i // 4 + 1, "ABCD"[i % 4]), auto=True)
flt("da", "Display A", auto=False)
flt("db", "Display B", auto=False)
for pre, label, opts, dflt in STEP_FIELDS:
    choice("e" + pre, "Edit " + label, opts, dflt)
DISPLAY = len(params)
NCOL = 64
for c in range(NCOL):
    add("g%d" % c, "Graph %d" % c, 0, 0, 65, auto=False)
for t in ("title", "pageno", "namea", "nameb", "playname"):
    add("t_" + t, "Text " + t, 0, 0, 16383, auto=False)

ID = {p[0]: i for i, p in enumerate(params)}
assert len({p[1] for p in params}) == len(params), "two parameters share a name"


def generate():
    path = root / "plugin.json"
    p = json.loads(path.read_text())
    p.update(version=VERSION, uid=UID, manufacturer="GreasyCratez", category="Synth", author="GreasyCratez",
             url="https://greasy.wtf/cratez", description=DESCRIPTION, license="MIT")
    path.write_text(json.dumps(p, indent=2) + "\n")
    out = ["// Written by tools/spec.py: do not edit. The order and the ids are permanent.", "#pragma once",
           '#include "mpc_plugin.h"', "namespace vz {",
           "enum Param { " + ", ".join("k_" + a[0] for a in params) + ", kCount };",
           "constexpr int kSound = %d, kPanel = %d, kProxy = %d, kDisplay = %d, kCols = %d;" % (SOUND, PANEL, PROXY, DISPLAY, NCOL),
           "constexpr int kOscStride = %d, kFilStride = %d, kEnvStride = %d, kLfoStride = %d, kStepStride = %d;" %
           (len(OSC_FIELDS), len(FIL_FIELDS), len(ENV_FIELDS), len(LFO_FIELDS), len(STEP_FIELDS)),
           "enum OscF { " + ", ".join("o_" + f for f in OSC_FIELDS) + " };",
           "enum FilF { f_" + ", f_".join(FIL_FIELDS) + " };",
           "enum EnvF { e_" + ", e_".join(ENV_FIELDS) + " };",
           "enum LfoF { l_" + ", l_".join(LFO_FIELDS) + " };",
           "constexpr int kTables = %d, kDests = %d, kSources = %d;" % (len(TABLES), len(DESTS), len(MODSRC)),
           "enum Dest { " + ", ".join("D_" + d.replace(" ", "_") for d in DESTS) + " };",
           "inline mpc::Param descriptor(int i) {", "    switch (i) {"]
    for i, (id, name, kind, v, lo, hi, c, auto) in enumerate(params):
        if kind == "choice":
            a = 'mpc::choiceParam("%s","%s",{%s},%d)' % (id, name, ",".join(json.dumps(t) for t in c), v)
        elif kind == "float":
            a = 'mpc::floatParam("%s","%s",0.0f,1.0f,0.0f,"",3)' % (id, name)
        else:
            a = 'mpc::intParam("%s","%s",%d,%d,%d)' % (id, name, lo, hi, v)
        out.append('    case %d: { mpc::Param p = %s; p.automatable = %s; return p; }' % (i, a, "true" if auto else "false"))
    (root / "src/vz_params.h").write_text("\n".join(out + ["    default: return {};", "    }", "}", "}"]) + "\n", newline="\n")
    print("spec: %d parameters (%d sound)" % (len(params), SOUND))


if __name__ == "__main__":
    generate()
