// Turns every Q-Linked parameter of the REAL library while keys are played: does the sound follow, and the value text?
//   qlink_notes <plugin.dll> <param> [<other param>=<0..1> ...]     (the others are set first: a source needs an amount)
// Eleven positions, a fresh instance each, 2 s: a note, then a chord of eight, wheel, pressure and bend. Tried on the load
// defaults, then on the first programs until the sound follows. Host code is ours. SPDX-License-Identifier: MIT
#include "mpc_vst2_abi.h"
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <utility>
#include <vector>
typedef AEffect* (*EntryFn)(audioMasterCallback);
static const double SR = 48000.0; static const int BLOCK = 128; static double gPos = 0; static VstTimeInfo gTime;
static VstIntPtr host(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void* ptr, float)
{
    switch (op) {
        case audioMasterVersion: return 2400;
        case audioMasterGetSampleRate: return (VstIntPtr)SR;
        case audioMasterGetBlockSize: return BLOCK;
        case audioMasterGetVendorString: case audioMasterGetProductString: if (ptr) std::strcpy((char*)ptr, "MPC 3"); return 1;
        case audioMasterGetTime:
            std::memset(&gTime, 0, sizeof gTime); gTime.sampleRate = SR; gTime.samplePos = gPos; gTime.tempo = 120.0; gTime.ppqPos = gPos / SR * 2.0;
            gTime.timeSigNumerator = 4; gTime.timeSigDenominator = 4;
            gTime.flags = kVstTempoValid | kVstPpqPosValid | kVstTimeSigValid | kVstTransportPlaying; return (VstIntPtr)&gTime;
        case audioMasterUpdateDisplay: case audioMasterIOChanged: return 1;
        default: return 0; }
}
static const int N = 96000 / BLOCK * BLOCK;
static std::vector<std::pair<int, float>> gWith;
struct Shot { std::vector<float> out; std::string text, name; };
static void send(AEffect* e, int status, int d1, int d2)
{
    VstMidiEvent m; std::memset(&m, 0, sizeof m); m.type = kVstMidiType; m.byteSize = sizeof m;
    m.midiData[0] = (char)status; m.midiData[1] = (char)d1; m.midiData[2] = (char)d2;
    VstEvents ev; std::memset(&ev, 0, sizeof ev); ev.numEvents = 1; ev.events[0] = (VstEvent*)&m;
    e->dispatcher(e, effProcessEvents, 0, 0, &ev, 0);
}
static bool render(EntryFn entry, int program, int p, float v, Shot& s)
{
    gPos = 0; AEffect* e = entry(host); if (!e) return false;
    auto d = [&](VstInt32 op, VstInt32 idx = 0, VstIntPtr val = 0, void* q = nullptr, float o = 0.0f) { return e->dispatcher(e, op, idx, val, q, o); };
    d(effOpen); d(effSetSampleRate, 0, 0, nullptr, (float)SR); d(effSetBlockSize, 0, BLOCK);
    if (program >= 0) d(effSetProgram, 0, program);
    d(effMainsChanged, 0, 1); d(effStartProcess);
    for (auto& w : gWith) e->setParameter(e, w.first, w.second);
    { float z[2][BLOCK] = {}; float* in[2] = { z[0], z[1] }; e->processReplacing(e, in, in, BLOCK); }   // the panel's knobs settle on their targets first
    if (p >= 0) e->setParameter(e, p, v);
    s.out.assign((size_t)N * 2, 0.0f); float ol[BLOCK], orr[BLOCK];
    for (int i = 0; i < N; i += BLOCK) {
        const int b0 = i / BLOCK, at = (int)(SR / BLOCK);
        if (b0 == 0) { send(e, 0xB0, 1, 90); send(e, 0xD0, 40, 0); send(e, 0xE0, 0, 100); send(e, 0x90, 48, 100); }
        static const int chord[8] = { 40, 52, 59, 60, 64, 67, 71, 76 };
        if (b0 == at / 2) { send(e, 0x80, 48, 0); for (int k = 0; k < 8; ++k) send(e, 0x90, chord[k], 60 + 7 * k); }
        if (b0 == at * 6 / 5) for (int k : chord) send(e, 0x80, k, 0);
        float none[2][BLOCK] = {}; float* in[2] = { none[0], none[1] }; float* o[2] = { ol, orr };
        e->processReplacing(e, in, o, BLOCK); gPos += BLOCK;
        for (int k = 0; k < BLOCK; ++k) { s.out[(size_t)(i + k) * 2] = ol[k]; s.out[(size_t)(i + k) * 2 + 1] = orr[k]; }
    }
    char b[256] = { 0 };
    if (p >= 0) { d(effGetParamDisplay, p, 0, b); s.text = b; std::memset(b, 0, sizeof b); d(effGetParamName, p, 0, b); s.name = b; }
    d(effStopProcess); d(effMainsChanged, 0, 0); d(effClose); return true;
}
static double diffDb(const std::vector<float>& a, const std::vector<float>& b)   // difference against the louder one, second half and first half together
{
    double n = 0, x = 1e-12; for (size_t i = 0; i < a.size(); ++i) { const double d = a[i] - b[i]; n += d * d; x += std::max(a[i] * a[i], b[i] * b[i]); }
    return 10 * std::log10(n / x + 1e-15);
}
int main(int argc, char** argv)
{
    if (argc < 3) return 1;
    HMODULE h = LoadLibraryA(argv[1]); if (!h) { std::printf("cannot load\n"); return 1; }
    EntryFn entry = (EntryFn)GetProcAddress(h, "VSTPluginMain"); if (!entry) return 1;
    const int p = std::atoi(argv[2]);
    for (int i = 3; i < argc; ++i) if (const char* q = std::strchr(argv[i], '=')) gWith.push_back({ std::atoi(argv[i]), (float)std::atof(q + 1) });
    AEffect* keep = entry(host); if (!keep) return 1;                        // stays open, so the shared wave tables are built once
    keep->dispatcher(keep, effOpen, 0, 0, nullptr, 0);
    const int programs = std::min(24, (int)keep->numPrograms);
    Shot a, b; render(entry, -1, -1, 0, a); render(entry, -1, -1, 0, b);
    const double floorDb = diffDb(a.out, b.out), limit = std::max(-70.0, floorDb + 12.0);
    int best = 0, where = -2, texts = 0; std::string name;
    for (int prog = -1; prog < programs; ++prog) {
        std::vector<Shot> s(11); std::set<std::string> t; int moved = 0;
        render(entry, prog, p, 0.0f, s[0]); render(entry, prog, p, 1.0f, s[10]); render(entry, prog, p, 0.5f, s[5]);   // a quick look first
        name = s[0].name;
        if (prog >= 0 && diffDb(s[0].out, s[10].out) < limit && diffDb(s[0].out, s[5].out) < limit) continue;
        for (int i = 1; i < 10; ++i) if (i != 5) render(entry, prog, p, i / 10.0f, s[i]);
        for (int i = 0; i < 11; ++i) { t.insert(s[i].text); if (i && diffDb(s[i].out, s[i - 1].out) > limit) ++moved; }
        texts = std::max(texts, (int)t.size());
        if (moved > best) { best = moved; where = prog; }
        if (best >= std::min(9, (int)t.size() - 1)) break;
    }
    const int need = std::max(1, std::min(9, texts - 1)); const bool good = texts >= 2 && best >= need;
    std::printf("%s  param %3d  %-22s sound follows %2d of %2d steps, %2d value texts, repeat %.0f dB, %s\n", good ? "ok  " : "LOOK", p, name.c_str(), best,
                std::min(10, std::max(1, texts - 1)), texts, floorDb, where == -1 ? "at the defaults" : where == -2 ? "NOWHERE" : ("in program " + std::to_string(where)).c_str());
    keep->dispatcher(keep, effClose, 0, 0, nullptr, 0);
    return good ? 0 : 2;
}
