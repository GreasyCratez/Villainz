#!/usr/bin/env python3
"""Turns every Q-Linked parameter of the real library while keys are played (the shared qlink_check plays no notes).
Run after tools/build_all.py:  python tools/qlink_notes.py [parameter name or index ...]"""
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(HERE.parents[1] / "tools"))
sys.path.insert(0, str(HERE / "tools"))
import build as sdk_build  # noqa: E402
import spec  # noqa: E402

exe = HERE / "build" / "qlink_notes.exe"
subprocess.run(sdk_build.find_zig(None) + ["c++", "-O2", "-std=c++17", "-I", str(HERE.parents[1] / "framework"),
               str(HERE / "tools" / "qlink_notes.cpp"), "-o", str(exe)], check=True)
used = {v for page in json.loads((HERE / "skins" / "Q-Links.json").read_text(encoding="utf8"))["Screen Mode Q-Links"]["map"]
        for v in page["Q-Links"].values() if v >= 0}

# the reason a control may not move the sound at every step (matched against the parameter's id)
ALLOW = [
    (r"k9|k1[012]", "the modulation row follows the envelope chosen; checked as the envelope parameters"),
    (r"steppos", "only picks which step the four editors show"),
    (r"x[12]p4|x[12]p6", "a polarity or a two-way choice: one change over the whole turn"),
    (r"(fe|ae|e3|e4)(a|al|d|s|d2|s2|r)", "envelope times and levels: steps beyond the 2 s render or under its floor sound alike"),
    (r"o[123]pwmsrc|pitchsrc|f[12](modsrc|pansrc)|m\d+(src|dst)|md\d[ab]",
     "a few neighbouring choices are sources or targets at rest in the render, so they sound alike"),
    (r"arpoct|arpplen", "the render's few arp steps do not reach every setting"),
    (r"arplen", "a length longer than the step ends at the next step"),
    (r"est|eac", "some step types and the top accents sound alike with the keys held here"),
    (r"arpmode", "On and One Shot are the same until the pattern ends"),
    (r"l[123](delay|fade)", "delays past the 2 s render sound the same"),
    (r"arptempo", "below the MPC's tempo the knob reads MPC at one step"),
    (r"o[123]brill|o[123]ktrk", "small steps near the middle are under the render's difference floor"),
]


def norm(pid, v):
    i = spec.ID[pid]
    row = spec.params[i]
    lo, hi = row[4], row[5]
    if isinstance(v, str):
        v = row[6].index(v)
    return "%d=%.5f" % (i, (v - lo) / float(hi - lo))


def around(pid):
    """What has to be set before this parameter can be heard."""
    w = {}
    m = re.match(r"o([123])(.+)", pid)
    if m:
        n, what = m.group(1), m.group(2)
        p = "o" + n
        if n != "1" and what != "shape":
            w.update({p + "shape": "Saw" if what not in ("pw", "pwm", "pwmsrc") else "Pulse"})
        if n != "1" and what != "level":
            w[p + "level"] = 127
        if n == "1" and what in ("pw", "pwm", "pwmsrc"):
            w["o1shape"] = "Pulse"
        if what == "steps":
            w.update({p + "shape": "Sync Sweep" if n != "3" else "Saw", p + "pw": 20, p + "pwm": 40})
        if what == "pwm":
            w.update({p + "pw": 64, "l1speed": 80})
        if what == "pwmsrc":
            w.update({p + "pw": 64, p + "pwm": 50, "l1speed": 80})
        if what in ("fm", "fmsrc"):
            w.update({"o2shape": "Sine", p + "fmsrc": "Osc 2" if n != "2" else "Osc 1", p + "fm": 90})
            if n != "1":
                w[p + "shape"] = "Sine"
        if what == "bal":
            w.update({"f2type": "HP 12dB", "f2cut": 90})
    if pid == "sync":
        w.update({"o2shape": "Saw", "o2level": 127, "o2semi": 7, "o3shape": "Saw"})
    if pid in ("ringlev", "ringbal"):
        w.update({"o2shape": "Sine", "o2semi": 7, "ringlev": 127, "f2type": "HP 12dB", "f2cut": 90})
    if pid.startswith("noise"):
        w.update({"noiselev": 100, "f2type": "HP 12dB", "f2cut": 90})
    if pid == "unidet":
        w["unison"] = "3"
    if pid.startswith("glide"):
        w.update({"glide": "On", "gliderate": 80, "alloc": "Mono", "glidemode": "Portamento"})
    if pid == "pitchsrc":
        w["pitchamt"] = 40
    if pid == "pitchamt":
        w["pitchsrc"] = "Modwheel"
    m = re.match(r"f([12])(.+)", pid)
    if m:
        n, what = m.group(1), m.group(2)
        p = "f" + n
        if n == "2":
            w.update({"o1bal": 0, "f2type": "LP 24dB"})
        w.setdefault(p + "type", "LP 24dB")
        w[p + "cut"] = 60
        if what in ("mod", "modsrc"):
            w.update({p + "mod": 40, p + "modsrc": "LFO1", "l1speed": 80})
        if what in ("fm", "fmsrc"):
            w.update({p + "fm": 80, p + "fmsrc": "Osc 1"})
        if what in ("curve",):
            w[p + "drive"] = 100
        if what in ("pansrc", "panamt"):
            w.update({p + "panamt": 50, p + "pansrc": "LFO1", "l1speed": 80})
        if what == "pan" and n == "1":
            w.update({"f1pan": 0})
        if what in ("env", "envvel"):
            w.update({p + "cut": 50, "fed": 90, "fes": 40})
        w.pop(pid, None)
    if pid == "routing":
        w.update({"f2type": "HP 12dB", "f2cut": 80, "f1type": "LP 12dB", "f1cut": 60})
    m = re.match(r"(fe|ae|e3|e4)(.+)", pid)
    if m:
        e, what = m.group(1), m.group(2)
        w.update({e + "a": 30, e + "d": 60, e + "s": 50, e + "d2": 60, e + "s2": 90, e + "r": 60, e + "al": 127})
        if what in ("al", "d2", "s2", "mode"):
            w[e + "mode"] = "ADS1DS2R"
        if e == "fe":
            w.update({"f1cut": 40, "f1env": 40})
        if e in ("e3", "e4"):
            w.update({"m1src": "Env3" if e == "e3" else "Env4", "m1amt": 40, "m1dst": 0 if e == "e3" else 20, "f1cut": 50})
    m = re.match(r"l([123])(.+)", pid)
    if m:
        n, what = m.group(1), m.group(2)
        p = "l" + n
        w.update({"m1src": "LFO" + n, "m1amt": 20, "m1dst": 0, p + "speed": 85})
        if what in ("fade", "delay"):
            w[p + "delay"] = 40
        if what == "sync":
            w[p + "phase"] = 10
        if what == "phase":
            w[p + "speed"] = 60
        if what == "clock":
            w[p + "speed"] = 110
    m = re.match(r"m(\d+)(src|amt|dst)$", pid)
    if m:
        p = "m" + m.group(1)
        w.update({p + "src": "Modwheel", p + "amt": 30, p + "dst": 20, "f1cut": 50})
    m = re.match(r"md(\d)(a|b|op|c)$", pid)
    if m:
        n = m.group(1)
        w.update({"m1src": "Modifier " + n, "m1amt": 20, "m1dst": 0, "md%sa" % n: "off" if m.group(2) == "c" else "Velocity",
                  "md%sb" % n: "const", "md%sc" % n: 20, "md%sop" % n: "+"})
    m = re.match(r"x([12])(.+)", pid)
    if m:
        n, what = m.group(1), m.group(2)
        kind = "Phaser" if n == "1" else "Reverb"
        w.update({"x%stype" % n: kind, "x%smix" % n: 100})
    if pid.startswith("arp") or pid in ("est", "eac", "egl", "etm", "eln"):
        w.update({"arpmode": "on", "arpoct": 3})
        w["arpclock"] = "1/8" if pid == "arplen" else "1/64" if "1/64" in spec.CLOCKS else "1/48"
        if pid == "arpmode":
            w["arpplen"] = 3
        if pid == "arpreset":
            w["arpplen"] = 5
        if pid in ("arptf", "arpplen", "arpreset"):
            w["arppat"] = "3"
        if pid in ("est", "eac", "egl", "etm", "eln"):
            w.update({"arppat": "User", "steppos": 2, "arpclock": "1/16", "arptf": 127, "arplen": "1/32"})
    m = re.match(r"k(\d+)$", pid)
    if m:
        k = int(m.group(1)) - 1
        if k // 4 == 1:
            w.update({"f1cut": 60, "fed": 90, "fes": 40})
    if pid == "ampvel":
        w["aes"] = 127
    w.pop(pid, None)
    return w


def job(i):
    pid = spec.params[i][0]
    r = subprocess.run([str(exe), str(HERE / "build" / "native" / "villainz.dll"), str(i)] +
                       [norm(k, v) for k, v in around(pid).items()], capture_output=True, text=True)
    return pid, r.returncode, r.stdout.strip() or "LOOK  %s: no answer (exit %d)" % (pid, r.returncode)


todo = [i for i in sorted(used) if len(sys.argv) < 2 or spec.params[i][1] in sys.argv[1:] or str(i) in sys.argv[1:]]
look = allowed = 0
with ThreadPoolExecutor(2) as pool:
    for pid, code, text in pool.map(job, todo):
        why = next((w for pat, w in ALLOW if re.fullmatch(pat, pid)), "")
        print(text + (" (allowed: %s)" % why if code and why else ""), flush=True)
        look += code != 0 and not why
        allowed += code != 0 and bool(why)
print("qlink_notes: %d of %d to look at, %d allowed with a reason" % (look, len(todo), allowed))
sys.exit(1 if look else 0)
