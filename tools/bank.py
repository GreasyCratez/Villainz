"""The 64 programs of Villainz (all our own). Writes src/vz_bank.h.

    python tools/bank.py            write the header (with the level trims of tools/bank_levels.json)
    python tools/bank.py --level    after the probe: read build/levels.txt, set each program's trim, write again

A program is a list of changes from the defaults. Choices are given by their names. The loudness trim is the
program's Amp Volume.
"""
import json
import math
import sys
from pathlib import Path

import spec

root = Path(__file__).resolve().parents[1]
ID, P = spec.ID, spec.params
LEVELS = root / "tools" / "bank_levels.json"


def osc(n, shape=None, octv=None, **k):
    d = {}
    if shape is not None:
        d["o%dshape" % n] = shape
        d.setdefault("o%dlevel" % n, 127)
    if octv is not None:
        d["o%doct" % n] = octv
    for a, v in k.items():
        d["o%d%s" % (n, a)] = v
    return d


def flt(n, type=None, **k):
    d = {}
    if type is not None:
        d["f%dtype" % n] = type
    for a, v in k.items():
        d["f%d%s" % (n, a)] = v
    return d


def env(pre, a=None, d=None, s=None, r=None, **k):
    out = {}
    for key, v in (("a", a), ("d", d), ("s", s), ("r", r)):
        if v is not None:
            out[pre + key] = v
    for key, v in k.items():
        out[pre + key] = v
    return out


def lfo(n, **k):
    return {"l%d%s" % (n, a): v for a, v in k.items()}


def mtx(n, src, amt, dst):
    return {"m%dsrc" % n: src, "m%damt" % n: amt, "m%ddst" % n: dst}


def fx(n, type, mix=None, *p):
    d = {"x%dtype" % n: type}
    if mix is not None:
        d["x%dmix" % n] = mix
    for k, v in enumerate(p, 1):
        if v is not None:
            d["x%dp%d" % (n, k)] = v
    return d


def m(*parts):
    d = {}
    for p in parts:
        d.update(p)
    return d


chorus = lambda mix=60: fx(1, "Chorus", mix, 40, 70, 127)
delay = lambda div=62, mix=34, fb=55: fx(2, "Clk Delay", mix, div, 100, fb, 0, 90)
hall = lambda mix=38, dec=75, size=70: fx(2, "Reverb", mix, 30, 100, 90, size, 40, dec, 50)
room = lambda mix=24: fx(2, "Reverb", mix, 40, 90, 70, 30, 30, 40, 70)
PAD = m(env("ae", a=72, d=80, s=115, r=82), env("fe", a=80, d=90, s=70, r=80))
PLUCK = m(env("ae", a=0, d=82, s=0, r=62), env("fe", a=0, d=64, s=0, r=55))
STAB = m(env("ae", a=0, d=68, s=60, r=40), env("fe", a=0, d=52, s=20, r=40))
BASS = m(env("ae", a=0, d=70, s=90, r=28), env("fe", a=0, d=55, s=20, r=30), {"alloc": "Mono"})

PROGRAMS = [
    ("Init", {}),
    # ---- basses
    ("Low Boss", m(BASS, osc(1, "Saw", "16'"), osc(2, "Pulse", "16'", detune=8, pw=127), flt(1, "LP 24dB", cut=52, res=38, env=34, drive=30), {})),
    ("Rubber Glove", m(BASS, osc(1, "Pulse", "16'", pw=50), osc(3, "Sine", "32'", level=90), flt(1, "Wave LP", cut=48, res=70, env=40))),
    ("Henchman Sub", m(BASS, osc(1, "Sine", "16'"), osc(2, "Triangle", "8'", level=50), flt(1, "LP 12dB", cut=60, drive=45, curve="Tube"))),
    ("Trap Door", m(BASS, osc(1, "Saw", "16'"), osc(3, "Saw", "16'", level=120), {"sync": "On"}, osc(2, "Saw", "8'", level=80, semi=7),
                    flt(1, "LP 24dB", cut=44, res=50, env=50), mtx(1, "FilterEnv", 20, "O2 Pitch"))),
    ("Metal Jaw", m(BASS, osc(1, "Comb Teeth", "16'", pw=20, pwmsrc="FilterEnv", pwm=40), osc(2, "Pulse", "16'", level=80, pw=127),
                    flt(1, "LP 24dB", cut=66, res=30, env=24, drive=50, curve="Hard"))),
    ("Wire Cutter", m(BASS, osc(1, "Phase Bend", "16'", pw=10, pwmsrc="FilterEnv", pwm=50), flt(1, "LP 24dB", cut=62, res=60, env=26))),
    ("FM Knuckle", m(BASS, osc(1, "Sine", "16'", fmsrc="Osc 2", fm=48), osc(2, "Sine", "8'", level=0), {"o2shape": "Sine"},
                     mtx(1, "FilterEnv", 24, "O1 FM"), flt(1, "LP 12dB", cut=90))),
    ("Acid Spy", m(BASS, osc(1, "Saw", "16'"), flt(1, "Wave LP", cut=36, res=104, env=44, envvel=20, drive=40), {"glide": "On", "gliderate": 45, "glidemode": "fingered P"})),
    ("Two Filters", m(BASS, osc(1, "Saw", "16'"), osc(2, "Pulse", "16'", bal=63, pw=90), flt(1, "LP 24dB", cut=45, res=40, env=40, pan=-20),
                      flt(2, "BP 12dB", cut=70, res=60, env=24, pan=20))),
    ("Cellar Door", m(BASS, osc(1, "Deep Sub", "16'", pw=40, pwmsrc="Velocity", pwm=40), flt(1, "LP 24dB", cut=58, res=44, env=36, envvel=16))),
    # ---- leads
    ("Sync Threat", m(osc(2, "Saw", "8'", semi=7), {"o3shape": "Saw", "o3level": 0, "sync": "On", "o1level": 40}, mtx(1, "FilterEnv", 34, "O2 Pitch"),
                      env("fe", a=10, d=88, s=30, r=60), flt(1, "LP 12dB", cut=100, res=20), delay(), {"alloc": "Mono"})),
    ("White Cat", m(osc(1, "Pulse", "8'", pw=70, pwmsrc="LFO1", pwm=30), osc(2, "Saw", "8'", detune=12), lfo(1, speed=55),
                    flt(1, "LP 24dB", cut=82, res=30, env=20), {"alloc": "Mono", "glide": "On", "gliderate": 40}, mtx(1, "LFO2*Prs", 2, "Pitch"),
                    mtx(2, "Modwheel", 2, "Pitch"), chorus(50), delay())),
    ("Laser Desk", m(osc(1, "Window Sync", "8'", pw=30, pwmsrc="LFO2", pwm=30), lfo(2, speed=40), flt(1, "LP 24dB", cut=104, res=20, drive=20), delay())),
    ("Unison Plot", m(osc(1, "Saw", "8'"), {"unison": "5", "unidet": 34, "alloc": "Mono"}, flt(1, "LP 12dB", cut=96, res=24, env=16),
                      env("ae", a=0, d=70, s=115, r=45), chorus(45), delay(62, 28))),
    ("Ring Tyrant", m(osc(1, "Triangle", "8'", level=60), osc(2, "Sine", "4'", semi=5, level=0), {"ringlev": 105, "o2shape": "Sine"},
                      flt(1, "LP 24dB", cut=88, res=45), env("ae", a=2, d=72, s=90, r=45), delay())),
    ("Screamer", m(osc(1, "Saw", "8'"), osc(2, "Pulse", "8'", pw=60, detune=-10), flt(1, "LP 24dB", cut=62, res=100, env=30, ktrk=50, drive=55, curve="Pickup 1"),
                   {"alloc": "Mono"}, mtx(1, "Modwheel", 40, "F1 Cutoff"), delay(68, 30))),
    ("Glass Cane", m(osc(1, "Crystal", "8'", pw=40, pwmsrc="Velocity", pwm=30), osc(2, "Sine", "4'", level=50), flt(1, "LP 12dB", cut=115),
                     env("ae", a=4, d=80, s=80, r=62), hall(34))),
    ("Talk Back", m(osc(1, "Robot Talk", "8'", pw=0, pwmsrc="LFO1", pwm=63), lfo(1, shape="Saw", speed=44), flt(1, "LP 24dB", cut=100, res=30), {"alloc": "Mono"},
                    delay())),
    # ---- pads
    ("Slow Poison", m(PAD, osc(1, "Saw", "8'", detune=-9), osc(2, "Saw", "8'", detune=9), flt(1, "LP 24dB", cut=72, res=20, env=22), chorus(), hall())),
    ("Island Lair", m(PAD, osc(1, "Choir Haze", "8'", pw=10, pwmsrc="LFO1", pwm=40), osc(2, "Choir Haze", "8'", pw=80, detune=7, pwmsrc="LFO2", pwm=-30),
                      lfo(1, speed=28), lfo(2, speed=22), flt(1, "LP 12dB", cut=96), hall(48, 88, 90))),
    ("Glass Volcano", m(PAD, osc(1, "Glass Bell", "8'", pwmsrc="LFO1", pwm=55, pw=40), osc(2, "Spectral Walk", "16'", level=80, pwmsrc="LFO2", pwm=30, pw=60),
                        lfo(1, speed=20), lfo(2, speed=26), flt(1, "LP 24dB", cut=104, res=10), hall(45, 80))),
    ("Vow of Arcs", m(PAD, osc(1, "Vowel Arc", "8'", pw=0, pwmsrc="FilterEnv", pwm=63), osc(2, "Vowel Arc", "8'", pw=127, pwmsrc="FilterEnv", pwm=-50, detune=11),
                      env("fe", a=100, d=100, s=90, r=80), flt(1, "LP 12dB", cut=105), chorus(40), hall())),
    ("Two Worlds", m(PAD, osc(1, "Saw Bloom", "8'", pw=30, pwmsrc="LFO1", pwm=40, bal=-64), osc(2, "Hollow Pipe", "4'", pw=50, bal=63, level=90),
                     lfo(1, speed=18), flt(1, "LP 24dB", cut=80, res=40, pan=-40), flt(2, "HP 12dB", cut=60, res=20, pan=40), hall())),
    ("Comb Cloud", m(PAD, osc(1, "Saw", "8'", detune=6), osc(2, "Saw", "16'", detune=-6, level=90), flt(1, "Comb +", cut=54, res=80, ktrk=50, mod=12, modsrc="LFO1"),
                     flt(2, "LP 12dB", cut=92), {"routing": "serial"}, lfo(1, speed=26), hall(40))),
    ("Pipe Dream", m(PAD, {"noiselev": 20, "noisecol": -30}, osc(1, "Organ Stops", "8'", pw=20, pwmsrc="LFO1", pwm=45), lfo(1, speed=24),
                     flt(1, "BP 12dB", cut=82, res=50, env=20), flt(2, "LP 12dB", cut=100), hall(50, 85))),
    ("Cold Room", m(PAD, osc(1, "PWM Fold", "8'", pw=0, pwmsrc="LFO1", pwm=50), osc(2, "Thin Wire", "4'", level=50, pwmsrc="LFO2", pwm=40),
                    lfo(1, speed=32), lfo(2, speed=14), flt(1, "Notch 24", cut=78, res=40, modsrc="LFO3", mod=30), lfo(3, speed=20), chorus(55), hall(42))),
    ("Phase Cape", m(PAD, osc(1, "Saw", "8'", detune=-7), osc(2, "Pulse", "8'", detune=7, pw=110, pwmsrc="LFO1", pwm=20), lfo(1, speed=38),
                     flt(1, "LP 12dB", cut=88), fx(1, "Phaser", 80, 30, 90, 60, 20, 80, 0), hall(30))),
    ("Drift Mass", m(PAD, osc(1, "Double Peak", "16'", pw=0, pwmsrc="LFO1", pwm=63), osc(2, "Saw", "8'", level=70, detune=14), osc(3, "Sine", "32'", level=60),
                     lfo(1, shape="Random", speed=30), flt(1, "LP 24dB", cut=84, res=34, mod=14, modsrc="LFO2"), lfo(2, speed=12), hall(44, 90))),
    # ---- keys
    ("Tine Vault", m(osc(1, "Tine", "8'", pw=30, pwmsrc="Velocity", pwm=40), osc(2, "Sine", "8'", level=60, detune=5), env("ae", a=0, d=92, s=0, r=50),
                     flt(1, "LP 12dB", cut=112), {"ampvel": 40}, chorus(46), room())),
    ("Organ Grind", m(osc(1, "Organ Stops", "8'", pw=50), osc(2, "Sine", "4'", level=60), env("ae", a=0, d=60, s=127, r=18),
                      flt(1, "LP 12dB", cut=115, drive=25, curve="Tube"), fx(1, "Chorus", 66, 75, 50, 127), room())),
    ("Clav Trap", m(osc(1, "Pulse", "8'", pw=18), env("ae", a=0, d=66, s=0, r=30), env("fe", a=0, d=50, s=0, r=30),
                    flt(1, "HP 12dB", cut=50, res=30), flt(2, "LP 12dB", cut=80, res=30, env=30, drive=45, curve="Tube"), {"routing": "serial"}, room(18))),
    ("Reed Agent", m(osc(1, "Reed", "8'", pw=40, pwmsrc="LFO1", pwm=8), env("ae", a=20, d=70, s=110, r=35), flt(1, "LP 24dB", cut=92, res=16, env=14),
                     mtx(1, "Modwheel", 6, "Volume"), room())),
    ("Brass Ring", m(osc(1, "Saw", "8'", detune=-5), osc(2, "Saw", "8'", detune=5), env("ae", a=34, d=70, s=112, r=40), env("fe", a=40, d=76, s=70, r=40),
                     flt(1, "LP 24dB", cut=62, res=16, env=34, envvel=18), room())),
    ("Edge Brass", m(osc(1, "Brass Edge", "8'", pw=20, pwmsrc="FilterEnv", pwm=56), osc(2, "Brass Edge", "16'", level=60, pw=40),
                     env("ae", a=28, d=72, s=105, r=42), env("fe", a=38, d=72, s=60, r=40), flt(1, "LP 12dB", cut=104), room())),
    ("String Unit", m(osc(1, "Saw", "8'", detune=-10), osc(2, "Saw", "4'", detune=10, level=90), env("ae", a=60, d=80, s=115, r=62),
                      flt(1, "LP 12dB", cut=94), fx(1, "Chorus", 80, 48, 90, 127), hall(30, 60))),
    ("Sweet Reeds", m(osc(1, "Square Melt", "8'", pw=60, pwmsrc="LFO1", pwm=20), lfo(1, speed=20), env("ae", a=10, d=80, s=100, r=45),
                      flt(1, "LP 12dB", cut=100), chorus(), room())),
    # ---- bells and mallets
    ("Doom Bell", m(osc(1, "Metal Plate", "8'", pw=50, pwmsrc="AmpEnv", pwm=-30), osc(2, "Sine", "4'", semi=7, level=0), {"o2shape": "Sine", "ringlev": 45},
                    env("ae", a=0, d=100, s=0, r=90), flt(1, "LP 12dB", cut=118), hall(46, 82))),
    ("Wine Glass", m(osc(1, "Glass Bell", "4'", pw=20), env("ae", a=30, d=100, s=40, r=84), flt(1, "LP 12dB", cut=120), hall(48, 80))),
    ("Mallet Man", m(osc(1, "Mallet", "8'", pw=0, pwmsrc="FilterEnv", pwm=63), PLUCK, flt(1, "LP 12dB", cut=118), {"ampvel": 40}, room(30))),
    ("FM Chime", m(osc(1, "Sine", "8'", fmsrc="Osc 2", fm=40), osc(2, "Sine", "4'", semi=5, level=0), {"o2shape": "Sine"}, env("ae", a=0, d=94, s=0, r=80),
                   env("fe", a=0, d=72, s=0, r=60), mtx(1, "FilterEnv", 22, "O1 FM"), flt(1, "LP 12dB", cut=122), hall(40))),
    ("Octave Toll", m(osc(1, "Octave Ladder", "8'", pw=0, pwmsrc="AmpEnv", pwm=50), env("ae", a=0, d=96, s=0, r=78), flt(1, "LP 24dB", cut=110), delay(56, 36))),
    ("Fifth Column", m(osc(1, "Fifths", "8'", pw=40), osc(2, "Fifths", "8'", pw=70, detune=8), STAB, flt(1, "LP 24dB", cut=66, res=36, env=40), delay())),
    # ---- plucks
    ("Pin Drop", m(PLUCK, osc(1, "Pluck Decay", "8'", pw=0, pwmsrc="FilterEnv", pwm=-30), flt(1, "LP 12dB", cut=100), delay(62, 40, 70))),
    ("Quick Exit", m(PLUCK, osc(1, "Saw", "8'"), osc(2, "Pulse", "8'", detune=9, pw=90), flt(1, "LP 24dB", cut=56, res=38, env=50, envvel=20, drive=30), delay())),
    ("Koto Shade", m(PLUCK, {"noiselev": 90}, env("ae", a=0, d=84, s=0, r=70), osc(1, "Saw", "8'", level=0), {"o1shape": "Off"},
                     flt(1, "Comb +", cut=47, res=118, ktrk=50), flt(2, "LP 12dB", cut=94), {"routing": "serial", "noisecol": -10},
                     env("e3", a=0, d=30, s=0, r=10), mtx(1, "Env3", 63, "Noise Level"), {"noiselev": 0}, hall(28, 55))),
    ("Tube Stalk", m(env("ae", a=0, d=86, s=0, r=70), {"noisecol": -20}, {"o1shape": "Off"}, flt(1, "Comb -", cut=59, res=118, ktrk=50),
                     env("e3", a=0, d=36, s=0, r=10), mtx(1, "Env3", 63, "Noise Level"), hall(30, 50))),
    ("Raw Pluck", m(PLUCK, osc(1, "Bit Stairs", "8'", pw=20, pwmsrc="FilterEnv", pwm=50, brill=110, steps="Stepped"), flt(1, "LP 24dB", cut=80, res=30, env=30), delay())),
    ("Soft Step", m(PLUCK, osc(1, "Triangle", "8'"), osc(2, "Hollow Pipe", "4'", level=60, pw=30), flt(1, "LP 12dB", cut=96, env=20), room(30))),
    # ---- wave sweeps
    ("Table Turner", m(osc(1, "Resonant Peak", "8'", pw=0, pwmsrc="LFO1", pwm=63), lfo(1, speed=36), env("ae", a=8, d=80, s=115, r=55),
                       flt(1, "LP 24dB", cut=110, res=10), delay())),
    ("Stair Master", m(osc(1, "Sync Sweep", "8'", pw=0, pwmsrc="Env3", pwm=63, steps="Stepped", brill=100), env("e3", a=100, d=90, s=100, r=60),
                       env("ae", a=4, d=80, s=115, r=50), flt(1, "LP 12dB", cut=108), delay())),
    ("Robot Choir", m(PAD, osc(1, "Robot Talk", "8'", pw=0, pwmsrc="LFO1", pwm=63), osc(2, "Formant Low", "8'", pw=30, detune=8, pwmsrc="LFO2", pwm=40),
                      lfo(1, shape="S&H", speed=50), lfo(2, speed=24), flt(1, "LP 24dB", cut=100), hall())),
    ("Formant Sir", m(osc(1, "Formant High", "16'", pw=0, pwmsrc="Modwheel", pwm=63), osc(2, "Formant Low", "8'", pw=50, level=90, pwmsrc="LFO1", pwm=30),
                      lfo(1, speed=34), env("ae", a=20, d=80, s=115, r=55), flt(1, "LP 12dB", cut=108), chorus(), room())),
    ("Grit Wave", m(osc(1, "Noise Grit", "16'", pw=0, pwmsrc="LFO1", pwm=63, brill=120), lfo(1, shape="Saw", speed=30, clock="Off"),
                    env("ae", a=4, d=80, s=110, r=40), flt(1, "LP 24dB", cut=76, res=60, env=20, drive=40, curve="Sine Shape"), delay())),
    ("Odd One Out", m(osc(1, "Odd Stack", "8'", pw=20, pwmsrc="LFO1", pwm=60), osc(2, "Deep Sub", "16'", pw=90), lfo(1, speed=42),
                      env("ae", a=12, d=80, s=110, r=50), flt(1, "Wave LP", cut=86, res=70, env=18), delay())),
    # ---- arpeggios
    ("Countdown", m({"arpmode": "on", "arpclock": "1/16", "arppat": "2", "arpoct": 2, "arplen": "1/16"}, PLUCK, osc(1, "Saw", "8'"),
                    osc(2, "Pulse", "16'", level=80, pw=127), flt(1, "LP 24dB", cut=58, res=60, env=40), delay(58, 36))),
    ("Master Plan", m({"arpmode": "on", "arpclock": "1/16", "arppat": "7", "arpoct": 3, "arpdir": "Alt Up", "arplen": "1/32"}, PLUCK,
                      osc(1, "Tine", "8'", pw=50), flt(1, "LP 12dB", cut=104), delay(62, 44, 72))),
    ("Ticking Desk", m({"arpmode": "Hold", "arpclock": "1/8", "arppat": "9", "arpoct": 2}, STAB, osc(1, "Glass Bell", "8'", pw=30),
                       flt(1, "LP 24dB", cut=100), hall(36))),
    ("Chase Scene", m({"arpmode": "on", "arpclock": "1/16", "arppat": "off", "arpoct": 4, "arpdir": "Up", "arplen": "legato"},
                      osc(1, "Pulse", "8'", pw=40), env("ae", a=0, d=70, s=90, r=40), flt(1, "Wave LP", cut=56, res=90, env=30), env("fe", a=0, d=48, s=0, r=30), delay())),
    # ---- effects and noise
    ("Bubble Trap", m(osc(1, "Sine", "8'"), lfo(1, shape="S&H", speed=58), mtx(1, "LFO1", 40, "Pitch"), env("ae", a=0, d=70, s=110, r=50),
                      flt(1, "LP 12dB", cut=110), delay(56, 45, 70))),
    ("Gale Force", m({"o1shape": "Off", "noiselev": 100}, PAD, flt(1, "BP 24dB", cut=70, res=88, mod=30, modsrc="LFO1", ktrk=50),
                     lfo(1, shape="Random", speed=34), hall(40))),
    ("Self Destruct", m(osc(1, "Saw", "8'", level=30), flt(1, "LP 24dB", cut=40, res=127, mod=40, modsrc="LFO1", drive=30, ktrk=50),
                        lfo(1, shape="Saw", speed=26), env("ae", a=0, d=80, s=120, r=70), delay(68, 40))),
    ("Alarm Panel", m(osc(1, "Pulse", "4'", pw=127), lfo(1, shape="Square", speed=42), mtx(1, "LFO1", 14, "Pitch"), env("ae", a=0, d=60, s=127, r=20),
                      fx(1, "Triple FX", 90, 0, 20, 40, 40, 30, 60), flt(1, "LP 24dB", cut=90, res=30))),
    ("Shark Tank", m(osc(1, "Saw", "32'"), osc(2, "Saw", "32'", detune=16), {"md1a": "LFO1", "md1b": "LFO2", "md1op": "*"},
                     lfo(1, speed=20), lfo(2, speed=51), mtx(1, "Modifier 1", 40, "F1 Cutoff"), env("ae", a=60, d=80, s=127, r=85),
                     flt(1, "LP 24dB", cut=54, res=70, drive=50, curve="Tube"), hall(44, 90))),
]
assert len(PROGRAMS) == 64, len(PROGRAMS)


def value(pid, v):
    row = P[ID[pid]]
    if isinstance(v, str):
        assert v in row[6], (pid, v, row[6])
        return row[6].index(v)
    assert row[4] <= v <= row[5], (pid, v, row[4], row[5])
    return v


def write(trims):
    out = ["// Written by tools/bank.py: do not edit.", "#pragma once", '#include "vz_params.h"', "namespace vz {",
           "struct BankValue { int id; float value; };", "struct BankProgram { const char* name; const BankValue* values; int count; };"]
    rows = []
    for k, (name, d) in enumerate(PROGRAMS):
        d = dict(d)
        d["ampvol"] = trims.get(name, 88)
        vals = [(ID[i], value(i, v)) for i, v in d.items()]
        assert all(i < spec.SOUND for i, _ in vals), name
        out.append("static const BankValue bank%d[] = {%s};" % (k, ", ".join("{%d, %gf}" % (i, v) if "." in "%g" % v else "{%d, %g}" % (i, v)
                                                                             for i, v in sorted(vals))))
        rows.append('    {"%s", bank%d, %d},' % (name, k, len(vals)))
    out += ["static const BankProgram factoryBank[] = {"] + rows + ["};", "}"]
    (root / "src/vz_bank.h").write_text("\n".join(out) + "\n", newline="\n")
    print("bank: %d programs" % len(PROGRAMS))


def main():
    assert len({n for n, _ in PROGRAMS}) == 64
    trims = json.loads(LEVELS.read_text()) if LEVELS.exists() else {}
    if "--level" in sys.argv:
        # build/levels.txt: program index, loudness in dB (A-weighted, loudest 400 ms), peak of four notes
        for line in (root / "build/levels.txt").read_text().splitlines():
            k, loud, peak = line.split()[:3]
            name = PROGRAMS[int(k)][0]
            loud, peak = float(loud), float(peak)
            now = trims.get(name, 88)
            gain = -20.0 - loud
            gain = min(gain, 20 * math.log10(0.82 / max(peak, 1e-4)))
            trims[name] = max(4, min(127, int(round(now * 10 ** (gain / 40.0)))))
        LEVELS.write_text(json.dumps(trims, indent=1) + "\n")
    write(trims)


if __name__ == "__main__":
    main()
