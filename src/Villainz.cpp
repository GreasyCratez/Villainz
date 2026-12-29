// GreasyCratez Villainz: a white desktop wavetable / virtual analogue synth.
//
// Signal flow:
//   keys (MIDI) -> arpeggiator (src/vz_arp.h) -> 8 voices (src/vz_engine.h):
//     osc 1, 2 (pulse, saw, triangle, sine, 32 wavetables of src/vz_tables.h), osc 3 (classic), sync, FM, ring mod, noise
//     -> filter 1 / filter 2 (parallel or serial, drive, pan) -> amp envelope
//   -> effect 1 -> effect 2 (src/vz_fx.h) -> volume.
//
// The panel: the parameter matrix has 4 knobs ("proxies" k1..k12) whose targets follow the section keys, the LCD has two
// knobs (da, db) whose targets follow the screen page. The graph and the screen's texts are display parameters.
// The parameter list, order and ids live in tools/spec.py (writes src/vz_params.h). Never reorder them.
// Display parameters are reported at most eight a block, never in the 2 s after a load, and only when changed.
#include "vz_arp.h"
#include "vz_bank.h"
#include "gc_preset_report.h"
#include <cstdio>
#include <string>

using namespace vz;

class Villainz : public mpc::Plugin {
public:
    Engine engine;
    Arp arp;
    Effect fx[2];

    static constexpr int kProxies = 19;          // k1..k12, da, db, est, eac, egl, etm, eln
    static constexpr int kTexts = 5;

private:
    float buf[2][kTick] = {{0}};
    float dcX[2] = {0, 0}, dcY[2] = {0, 0}, dcR = 0.999f;
    int bufPos = kTick;
    float sr = 44100;
    std::atomic<bool> clearAll{true};

    // proxies: what each stands for, and what was last seen of both
    int tgt[kProxies];
    float seenProxy[kProxies], seenTarget[kProxies];
    bool proxyDirty[kProxies];                  // the screen has not been told
    bool targetDirty[kProxies];
    int lastSel[3] = {-1, -1, -1};               // oscsel, filsel, modsel
    int lastScreen = -1;
    bool resync = true;
    // display
    float shown[kCount - kDisplay];
    int quiet = 0, clockLeft = 0, cursor = 0;
    uint32_t textHash[kTexts] = {0};
    int textSerial[kTexts] = {0};

    static mpc::PluginInfo infoForHost() {
        mpc::PluginInfo i;
        i.name = "Villainz";
        i.vendor = "GreasyCratez";
        i.isInstrument = true;
        i.uniqueId = MPC_FOURCC('V', 'l', 'n', 'z');
        i.version = 1000;
        i.numInputs = 0;
        i.numOutputs = 2;
        i.tailSamples = 44100 * 8;
        return i;
    }

    void bank() {
        std::vector<float> seed(kSound);
        for (int j = 0; j < kCount; j++) { mpc::Param d = descriptor(j); addParam(d); if (j < kSound) seed[size_t(j)] = d.def; }
        for (const auto& program : factoryBank) {
            std::vector<float> p(seed);
            for (int j = 0; j < program.count; j++) p[size_t(program.values[j].id)] = program.values[j].value;
            addProgram(program.name, p);
        }
    }

    // ---- what the panel shows -------------------------------------------------------------------------------------
    int matrixTarget(int k) const {
        const int row = k / 4, col = k % 4;
        if (row == 0) {
            static const int f[4] = {o_shape, o_semi, o_detune, o_level};
            return k_o1shape + getInt(k_oscsel) * kOscStride + f[col];
        }
        if (row == 1) {
            static const int f[4] = {f_cut, f_res, f_type, f_env};
            return k_f1type + getInt(k_filsel) * kFilStride + f[col];
        }
        const int m = getInt(k_modsel);
        if (m < 2) { static const int f[4] = {e_a, e_d, e_s, e_r}; return k_femode + m * kEnvStride + f[col]; }
        if (m == 2) return (col < 2 ? k_l1shape : k_l2shape) + ((col & 1) ? l_speed : l_shape);
        const int slot = std::max(1, std::min(16, getInt(k_mslot))) - 1;
        if (col == 0) return k_mslot;
        static const int f[3] = {0, 1, 2};                              // source, amount, destination
        return k_m1src + slot * 3 + f[col - 1];
    }

public:
    // the two knobs under the screen: pages of each section, as the edit menus run
    int screenPages(int scr, int (*pair)[2]) const {
        int n = 0;
        auto add = [&](int a, int b) { if (pair && n < 16) { pair[n][0] = a; pair[n][1] = b; } n++; };
        if (scr == 0) { add(k_ampvol, k_unison); add(k_glide, k_gliderate); add(k_ampvel, k_routing); add(k_x1mix, k_x2mix); }
        else if (scr == 1) {
            const int o = k_o1shape + getInt(k_oscsel) * kOscStride;
            add(o + o_oct, o + o_bal);
            if (getInt(k_oscsel) == 1) add(k_sync, -1);
            add(o + o_pw, o + o_pwm); add(o + o_pwmsrc, o + o_pwm); add(o + o_brill, getInt(k_oscsel) < 2 ? o + o_steps : -1);   // Osc 3 has no wavetables
            add(o + o_fmsrc, o + o_fm); add(o + o_ktrk, o + o_bend);
            add(k_alloc, k_unison); add(k_unidet, k_glide); add(k_glidemode, k_gliderate); add(k_pitchsrc, k_pitchamt);
            add(k_ringlev, k_ringbal); add(k_noiselev, k_noisebal); add(k_noisecol, -1);
        } else if (scr == 2) {
            const int f = k_f1type + getInt(k_filsel) * kFilStride;
            add(f + f_ktrk, f + f_envvel); add(f + f_modsrc, f + f_mod); add(f + f_fmsrc, f + f_fm);
            add(f + f_drive, f + f_curve); add(f + f_pan, k_routing); add(f + f_pansrc, f + f_panamt);
        } else if (scr == 3) {
            const int m = getInt(k_modsel);
            if (m < 2) {
                const int e = k_femode + m * kEnvStride;
                add(e + e_mode, e + e_al); add(e + e_d2, e + e_s2);
                for (int x = 2; x < 4; x++) {
                    const int b = k_femode + x * kEnvStride;
                    add(b + e_mode, b + e_a); add(b + e_al, b + e_d); add(b + e_s, b + e_d2); add(b + e_s2, b + e_r);
                }
            } else if (m == 2) {
                for (int l = 0; l < 2; l++) {
                    const int b = k_l1shape + l * kLfoStride;
                    add(b + l_sync, b + l_clock); add(b + l_phase, b + l_ktrk); add(b + l_delay, b + l_fade);
                }
                add(k_l3shape, k_l3speed); add(k_l3sync, k_l3clock); add(k_l3phase, k_l3ktrk); add(k_l3delay, k_l3fade);
            } else {
                for (int x = 0; x < 4; x++) { add(k_md1a + x * 4, k_md1b + x * 4); add(k_md1op + x * 4, k_md1c + x * 4); }
            }
        } else if (scr == 4) {
            for (int f = 0; f < 2; f++) {
                const int b = f ? k_x2type : k_x1type, p = f ? k_x2p1 : k_x1p1;
                add(b, b + 1);
                for (int q = 0; q < 6; q += 2) add(p + q, p + q + 1);
                if (f) add(p + 6, -1);
            }
        } else {
            add(k_arpmode, k_arpclock); add(k_arptempo, k_arppat); add(k_arpdir, k_arpoct); add(k_arplen, k_arpvel);
            add(k_arptf, -1); add(k_arpplen, k_arpreset);
            const int st = k_s1st + (std::max(1, getInt(k_steppos)) - 1) * kStepStride;
            add(k_steppos, st); add(st + 1, st + 2); add(st + 3, st + 4);
        }
        return n;
    }
    int screenPage(int& pages) const {
        int pair[16][2];
        pages = std::min(16, screenPages(getInt(k_screen), pair));
        return std::max(1, std::min(pages, getInt(k_page))) - 1;
    }

private:
    int proxyParam(int k) const {
        if (k < 12) return k_k1 + k;
        if (k < 14) return k_da + (k - 12);
        return k_est + (k - 14);
    }
    int targetOf(int k) const {
        if (k < 12) return matrixTarget(k);
        if (k < 14) {
            int pair[16][2], pages;
            const int scr = getInt(k_screen);
            screenPages(scr, pair);
            const int page = screenPage(pages);
            return pair[page][k - 12];
        }
        return k_s1st + (std::max(1, std::min(16, getInt(k_steppos))) - 1) * kStepStride + (k - 14);
    }

    // Keeps every proxy and its target equal: whichever the host moved last wins.
    void follow(int& budget) {
        const int sel[3] = {getInt(k_oscsel), getInt(k_filsel), getInt(k_modsel)};
        const int scr = getInt(k_screen);
        if (!resync) {
            static const int section[3] = {1, 2, 3};
            for (int i = 0; i < 3; i++)
                if (sel[i] != lastSel[i]) {                              // a section key: the screen goes to that section
                    put(k_screen, float(section[i]), budget);
                    put(k_page, 1, budget);
                }
            if (getInt(k_screen) != lastScreen && getInt(k_screen) == scr) put(k_page, 1, budget);
        }
        for (int i = 0; i < 3; i++) lastSel[i] = sel[i];
        lastScreen = getInt(k_screen);
        for (int k = 0; k < kProxies; k++) {
            const int p = proxyParam(k), t = targetOf(k);
            const float pv = getNormalised(p), tv = t >= 0 ? getNormalised(t) : 0.0f;
            if (t != tgt[k] || resync) {                                 // a new target: show it
                tgt[k] = t; setNormalised(p, tv); seenProxy[k] = tv; seenTarget[k] = tv; proxyDirty[k] = true;
            } else if (std::fabs(pv - seenProxy[k]) > 1e-6f) {           // the knob was turned: write the target
                seenProxy[k] = pv;
                if (t >= 0) {
                    const float plain = param(t).toPlain(pv);
                    if (plain != get(t)) { set(t, plain); targetDirty[k] = true; }
                    seenTarget[k] = getNormalised(t);
                    proxyDirty[k] = false;
                }
            } else if (std::fabs(tv - seenTarget[k]) > 1e-6f) {          // the target moved elsewhere
                setNormalised(p, tv); seenProxy[k] = tv; seenTarget[k] = tv; proxyDirty[k] = true;
            }
        }
        resync = false;
        if (quiet > 0) return;
        for (int k = 0; k < kProxies && budget > 0; k++) {
            if (targetDirty[k]) { targetDirty[k] = false; if (tgt[k] >= 0) { notifyHostParameterChanged(tgt[k]); budget--; } }
            if (proxyDirty[k] && budget > 0) { proxyDirty[k] = false; notifyHostParameterChanged(proxyParam(k)); budget--; }
        }
    }
    void put(int i, float plain, int& budget) {
        if (get(i) == plain) return;
        set(i, plain);
        if (quiet <= 0 && budget > 0) { notifyHostParameterChanged(i); budget--; }
    }

    // ---- the graph on the screen: 64 columns, 0..32 a wave round the middle, 33..65 a level from the floor --------
    void graph(float* g) const {
        const int scr = getInt(k_screen);
        auto wave = [&](int c, float x) { g[c] = std::floor(clampf(x, -1, 1) * 16.0f + 16.0f + 0.5f); };
        auto level = [&](int c, float x) { g[c] = 33.0f + std::floor(clampf(x, 0, 1) * 32.0f + 0.5f); };
        if (scr <= 1) {
            const int n = scr == 0 ? 0 : getInt(k_oscsel), b = k_o1shape + n * kOscStride;
            const int shape = getInt(b + o_shape);
            const float pw = get(b + o_pw);
            const float duty = 0.005f + pw / 127.0f * 0.495f;
            const float pos = engine.anyActive() ? engine.showPos[n] : pw * (63.0f / 127.0f);
            for (int c = 0; c < kCols; c++) {
                const float p = std::fmod((c + 0.5f) * 2.0f / kCols, 1.0f);       // two cycles, as the original draws
                float x = 0;
                if (shape == 1) x = p < duty ? 0.8f : -0.8f;
                else if (shape == 2) x = 2 * p - 1;
                else if (shape == 3) x = p < 0.25f ? 4 * p : p < 0.75f ? 2 - 4 * p : 4 * p - 4;
                else if (shape == 4) x = std::sin(6.2831853f * p);
                else if (shape >= 5) {
                    const int table = std::min(shape - 5, kNumTables - 1), w = std::max(0, std::min(63, int(pos + 0.5f)));
                    x = engine.tables.wave(table, w, 0)[int(p * 256) & 255] / 32767.0f;
                }
                wave(c, x);
            }
        } else if (scr == 2) {
            const int b = k_f1type + getInt(k_filsel) * kFilStride;
            const int type = getInt(b + f_type);
            const float cut = get(b + f_cut), r = get(b + f_res) / 127.0f / 0.89f;
            const float fc = 440.0f * std::pow(2.0f, (cut - 64.0f) / 12.0f);
            for (int c = 0; c < kCols; c++) {
                const float f = 20.0f * std::pow(1000.0f, c / float(kCols - 1));
                const float w = f / fc;
                float mag = 1;
                if (type == 9 || type == 10) {
                    const float fb = std::min(0.95f, r * 0.95f) * (type == 9 ? 1.0f : -1.0f);
                    const float ph = 6.2831853f * 4.0f * (c + 0.5f) / kCols;   // four teeth, linear: the log axis would blur them
                    const float dre = 1 - fb * std::cos(ph), dim = fb * std::sin(ph);
                    const float dmag = std::sqrt(dre * dre + dim * dim) + 1e-6f;
                    const float s = type == 9 ? 1.0f : -1.0f;
                    const float nre = dre + s * std::cos(ph), nim = dim - s * std::sin(ph);
                    mag = 0.65f * std::sqrt(nre * nre + nim * nim) / dmag;
                } else if (type != 0) {
                    const float k = std::max(0.08f, 2.0f * (1.0f - r));
                    const float den = std::sqrt((1 - w * w) * (1 - w * w) + k * k * w * w);
                    const int mode = type == 11 ? 0 : (type - 1) / 2;
                    mag = mode == 0 ? 1 / den : mode == 1 ? k * w / den : mode == 2 ? w * w / den : std::fabs(1 - w * w) / den;
                    if (type == 1 || type == 3 || type == 5 || type == 7 || type == 11)
                        mag *= mode == 0 ? 1 / std::sqrt(1 + w * w * w * w) : mode == 2 ? w * w / std::sqrt(1 + w * w * w * w) : 1.0f;
                }
                level(c, (20.0f * std::log10(mag + 1e-5f) + 36.0f) / 56.0f);
            }
        } else if (scr == 3) {
            const int m = getInt(k_modsel);
            if (m < 2) {
                const int b = k_femode + m * kEnvStride;
                const int mode = getInt(b + e_mode);
                const float a = get(b + e_a), al = mode ? get(b + e_al) / 127.0f : 1.0f, d = get(b + e_d), s = get(b + e_s) / 127.0f,
                            d2 = get(b + e_d2), s2 = get(b + e_s2) / 127.0f, r = get(b + e_r);
                float x[8], y[8]; int n = 0;
                auto pt = [&](float w, float v) { x[n] = (n ? x[n - 1] : 0) + w; y[n] = v; n++; };
                pt(0, 0); pt(4 + a * 0.3f, al); pt(4 + d * 0.3f, s);
                if (mode == 1 || mode >= 3) pt(4 + d2 * 0.3f, s2);
                if (mode == 3) pt(4 + d * 0.3f, s);
                if (mode != 2 && mode != 4) pt(20, y[n - 1]);
                pt(4 + r * 0.3f, 0);
                for (int c = 0; c < kCols; c++) {
                    const float t = (c + 0.5f) / kCols * x[n - 1];
                    int k = 1;
                    while (k < n - 1 && t > x[k]) k++;
                    const float fr = (t - x[k - 1]) / std::max(1e-3f, x[k] - x[k - 1]);
                    level(c, y[k - 1] + (y[k] - y[k - 1]) * clampf(fr, 0, 1));
                }
            } else if (m == 2) {
                const int shape = getInt(k_l1shape);
                Lfo l; l.seed = 5; l.start(0);
                for (int c = 0; c < kCols; c++) { wave(c, l.value(shape) * 0.9f); l.advance(2.0 / kCols); }
            } else {
                for (int c = 0; c < kCols; c++) {                        // the sixteen slots' amounts
                    const int slot = c / 4;
                    const float amt = get(k_m1src + slot * 3) > 0 ? get(k_m1amt + slot * 3) / 64.0f : 0.0f;
                    wave(c, (c % 4) == 3 ? 0.0f : amt);
                }
            }
        } else if (scr == 4) {
            const int t = getInt(k_x2type) ? getInt(k_x2type) : getInt(k_x1type);
            const bool second = getInt(k_x2type) != 0;
            const float p1 = get(second ? k_x2p1 : k_x1p1), p3 = get(second ? k_x2p3 : k_x1p3), p6 = get(second ? k_x2p6 : k_x1p6);
            for (int c = 0; c < kCols; c++) {
                const float x = c / float(kCols - 1);
                if (t == 0) level(c, c == 0 ? 0.9f : 0.02f);
                else if (t <= 3) wave(c, std::sin(6.2831853f * x * (1.0f + p1 / 16.0f)) * 0.8f);
                else if (t <= 5) wave(c, clampf(std::sin(6.2831853f * x * 2) * (1 + p1 / 8.0f), -0.8f, 0.8f));
                else if (t <= 7) {
                    const int gap = std::max(3, int(3 + p1 / 127.0f * 17));
                    level(c, c % gap == 0 ? std::pow(std::min(0.95f, p3 / 127.0f), float(c / gap)) * 0.95f : 0.02f);
                } else level(c, std::exp(-x * 6.0f / (0.3f + p6 / 40.0f)) * (0.75f + 0.2f * Tables::hash(c, 3)));
            }
        } else {
            const int pat = getInt(k_arppat), plen = getInt(k_arpplen);
            for (int c = 0; c < kCols; c++) {
                const int st = c / 4;
                float h = st < plen ? 0.6f : 0.03f;
                if (st < plen && pat >= 2) { const char ch = kArpRhythm[pat - 2][st]; h = ch == 'x' ? 0.6f : ch == 'o' ? 0.95f : ch == 't' ? 0.3f : 0.03f; }
                if (st < plen && pat == 1) {
                    const int type = getInt(k_s1st + st * kStepStride), acc = getInt(k_s1ac + st * kStepStride);
                    h = type == 1 || acc == 0 ? 0.03f : 0.2f + acc * 0.11f;
                }
                level(c, (c % 4) == 3 ? 0.0f : h);
            }
        }
    }

    // ---- texts -----------------------------------------------------------------------------------------------------
    static const char* effectLabel(int type, int q) {
        static const char* const names[9][7] = {
            {"", "", "", "", "", "", ""},
            {"Speed", "Depth", "Cutoff", "", "", "", ""},
            {"Speed", "Depth", "Feedback", "Polarity", "", "", ""},
            {"Speed", "Depth", "Center", "Spacing", "Feedback", "Polarity", ""},
            {"Drive", "Curve", "Post Gain", "Cutoff", "", "", ""},
            {"Drive", "Curve", "S & H", "Cho Mix", "Speed", "Depth", ""},
            {"Length", "Spread", "Feedback", "Polarity", "Cutoff", "", ""},
            {"Length", "Spread", "Feedback", "Polarity", "Cutoff", "", ""},
            {"Low Cut", "High Cut", "Diffusion", "Size", "Shape", "Decay", "Damping"}};
        return names[std::max(0, std::min(8, type))][std::max(0, std::min(6, q))];
    }
    std::string fxValue(int f, int q, int v) const {
        const int type = getInt(f ? k_x2type : k_x1type);
        const char* n = effectLabel(type, q);
        char b[24];
        if (!*n) return "-";
        if (!std::strcmp(n, "Polarity")) return v > 63 ? "negative" : "positive";
        if (!std::strcmp(n, "Curve")) return param(k_f1curve).display(float(std::min(11, v * 12 / 128)));
        if (!std::strcmp(n, "Length")) {
            if (type == 7) return clockName(int(v * (kClocks - 1) / 127.0f + 0.5f));
            std::snprintf(b, sizeof b, "%d ms", int(delayMs(float(v)) + 0.5f)); return b;
        }
        if (!std::strcmp(n, "Spread")) { std::snprintf(b, sizeof b, v > 64 ? "+%d" : "%d", v - 64); return b; }
        std::snprintf(b, sizeof b, "%d", v);
        return b;
    }
    // the name of a parameter as the screen and the cells print it
    std::string label(int t) const {
        if (t < 0) return "";
        for (int f = 0; f < 2; f++) {
            const int p = f ? k_x2p1 : k_x1p1;
            if (t >= p && t < p + 7) { const char* n = effectLabel(getInt(f ? k_x2type : k_x1type), t - p); return *n ? n : "-"; }
        }
        const std::string n = param(t).name;
        const size_t sp = n.find(' ');
        if (t == k_sync) return "Sync to O3";
        if (t == k_mslot) return "Select";
        if (t >= k_md1a && t < k_md1a + 16) { static const char* m[4] = {"Source A", "Source B", "Operation", "Constant"}; return std::string(m[(t - k_md1a) % 4]) + " " + char('1' + (t - k_md1a) / 4); }
        if (t >= k_femode + 2 * kEnvStride && t < k_femode + 4 * kEnvStride) return (t < k_femode + 3 * kEnvStride ? "E3 " : "E4 ") + n.substr(sp + 1);
        if (t >= k_l3shape && t < k_l3shape + kLfoStride) return "L3 " + n.substr(sp + 1);
        if (t >= k_ringlev && t <= k_noisecol) return n;
        if (t >= k_alloc) {
            if ((t >= k_o1shape && t <= k_o3steps) || (t >= k_f1type && t <= k_f2panamt) || (t >= k_femode && t <= k_l3fade) ||
                (t >= k_s1st && t < k_s1st + 16 * kStepStride)) return sp == std::string::npos ? n : n.substr(sp + 1);
            if (t >= k_x1type && t <= k_x2p7) return n;
            if (t >= k_arpmode && t <= k_arpreset) return n.substr(4);
        }
        return n;
    }
    std::string text(int which) const {
        const int scr = getInt(k_screen);
        char b[48];
        int pages;
        const int page = screenPage(pages);
        if (which == 0) {
            switch (scr) {
            case 0: return std::string(programName(currentProgram()));
            case 1: std::snprintf(b, sizeof b, "Oscillator %d", getInt(k_oscsel) + 1); return b;
            case 2: std::snprintf(b, sizeof b, "Filter %d", getInt(k_filsel) + 1); return b;
            case 3: { static const char* m[4] = {"Filter Envelope", "Amp Envelope", "LFO", "Mod Matrix"}; return m[getInt(k_modsel)]; }
            case 4: return "Effects";
            default: return "Arpeggiator";
            }
        }
        if (which == 1) { std::snprintf(b, sizeof b, "%d/%d", page + 1, pages); return b; }
        if (which == 2) return label(tgt[12]);
        if (which == 3) return label(tgt[13]);
        std::snprintf(b, sizeof b, "%03d  %s", currentProgram() + 1, programName(currentProgram()));
        return b;
    }

    void show(int frames, int& budget) {
        if (quiet > 0) { quiet -= frames; return; }
        if ((clockLeft -= frames) > 0) return;
        clockLeft = int(sr / 30);
        float want[kCount - kDisplay];
        graph(want);
        for (int t = 0; t < kTexts; t++) {
            uint32_t h = 2166136261u;
            for (char c : text(t)) h = (h ^ uint8_t(c)) * 16777619u;
            if (h != textHash[t]) { textHash[t] = h; textSerial[t] = (textSerial[t] + 1) & 16383; }
            want[kCols + t] = float(textSerial[t]);
        }
        const int total = kCount - kDisplay;
        auto send = [&](int j) {
            const int i = kDisplay + j;
            const float norm = param(i).toNormalised(want[j]);
            if (std::fabs(norm - shown[j]) < 1e-6f) return;
            shown[j] = norm;
            setNormalised(i, norm);
            notifyHostParameterChanged(i);
            budget--;
        };
        for (int t = 0; t < kTexts && budget > 0; t++) send(kCols + t);
        for (int n = 0; n < total - kTexts && budget > 0; n++) {
            const int j = (cursor + n) % (total - kTexts);
            send(j);
            if (budget <= 0) cursor = (j + 1) % (total - kTexts);
        }
    }

    // ---- MIDI ------------------------------------------------------------------------------------------------------
    void noteOn(int n, int velocity) {
        const float vel = float(velocity) / 127.0f;
        if (getInt(k_arpmode)) arp.press(n, vel, getInt(k_arpmode) == 3 || pedal);
        else engine.noteOn(n, vel, 0);
    }
    void noteOff(int n, int velocity) {
        arp.lift(n, getInt(k_arpmode) == 3 || pedal);
        const bool wasSounding = engine.monoMode();
        int top = -1;
        engine.noteOff(n, 0, float(velocity) / 127.0f);
        if (wasSounding) {                                            // mono: go back to the key still held
            for (int i = 0; i < heldN; i++) if (held[i] != n) top = held[i];
            bool playing = false;
            for (const auto& v : engine.voice) if (v.used && v.tag == 0 && (v.held || v.sustained)) playing = true;
            if (top >= 0 && !playing && !getInt(k_arpmode)) engine.noteOn(top, heldVel[top], 0);
        }
    }
    int held[128], heldN = 0;
    float heldVel[128] = {0};
    bool pedal = false;

    void midi(const mpc::MidiEvent& e) {
        if (e.isNoteOn()) {
            const int n = e.note() & 127;
            forget(n); held[heldN++] = n; heldVel[n] = float(e.velocity()) / 127.0f;
            noteOn(n, e.velocity()); return;
        }
        if (e.isNoteOff()) { const int n = e.note() & 127; noteOff(n, e.data[2]); forget(n); return; }
        if (e.isPitchBend()) engine.bend = float(e.pitchBend()) / 8192.0f;
        const int status = e.data[0] & 0xF0;
        if (status == 0xD0) engine.press = float(e.data[1]) / 127.0f;
        if (status == 0xA0) engine.polyPres[e.data[1] & 127] = float(e.data[2]) / 127.0f;
        if (!e.isController()) return;
        const int cc = e.controller();
        const float x = float(e.controllerValue()) / 127.0f;
        if (cc == 1) engine.wheel = x;
        if (cc == 2) engine.breath = x;
        if (cc == 4) engine.foot = x;
        if (cc >= 16 && cc <= 19) engine.ctl[cc - 16] = x;            // Control W X Y Z
        if (cc == 64) {
            engine.sustain = x;
            const bool on = x >= 0.5f;
            if (!on && pedal) { engine.dropSustain(); if (getInt(k_arpmode) && getInt(k_arpmode) != 3 && arp.keys == 0) arp.n = 0; }
            pedal = on;
        }
        if (cc == 121) { engine.wheel = engine.press = engine.bend = engine.breath = engine.foot = 0; pedal = false; }
        if (cc == 123 || cc == 120) {
            arp.clear(); heldN = 0; engine.allOff();
            if (cc == 120) { engine.reset(sr); fx[0].clear(); fx[1].clear(); }
        }
    }
    void forget(int n) {
        for (int i = 0; i < heldN; i++)
            if (held[i] == n) { for (int j = i; j + 1 < heldN; j++) held[j] = held[j + 1]; heldN--; return; }
    }
    int arpWas = 0;

    void derive() {
        for (int i = 0; i < kPanel; i++) engine.s.v[i] = get(i);
    }

public:
    Villainz() : mpc::Plugin(infoForHost()) {
        bank();
        setProgram(0);                                                // what the preset menu shows is what sounds
        for (int i = 0; i < kProxies; i++) { tgt[i] = -2; seenProxy[i] = seenTarget[i] = 0; proxyDirty[i] = targetDirty[i] = false; }
        int budget = 0;
        quiet = 1;
        follow(budget);
        float g[kCols];
        graph(g);
        for (int c = 0; c < kCols; c++) set(k_g0 + c, g[c]);
        for (int i = 0; i < kCount - kDisplay; i++) shown[i] = getNormalised(kDisplay + i);
        resync = true;
        derive();
    }

    bool presetReportSkips(int i) const { return i >= kDisplay; }

    bool formatValue(int index, float value, std::string& out) override {
        char b[48];
        const int v = int(std::floor(value + 0.5f));
        if (index >= kDisplay) {
            if (index >= k_t_title) out = text(index - k_t_title);
            else out.clear();
            return true;
        }
        if (index >= kProxy && index < k_est) {                       // a proxy reads as what it stands for
            const int k = index - kProxy;
            const int t = targetOf(k);
            if (t < 0) { out = "-"; return true; }
            out = param(t).display(get(t));
            std::string other;
            if (formatValue(t, get(t), other)) out = other;
            for (int f = 0; f < 2; f++) {                              // the screen prints the name itself
                const int q = t - (f ? k_x2p1 : k_x1p1);
                if (q >= 0 && q < 7) out = fxValue(f, q, getInt(t));
            }
            return true;
        }
        if (index >= k_o1shape && index < k_sync) {
            const int f = (index - k_o1shape) % kOscStride;
            if (f == o_bal) { balance(v, out); return true; }
            if (f == o_ktrk) { std::snprintf(b, sizeof b, "%+d%%", v * 2); out = b; return true; }
        }
        if (index == k_ringbal || index == k_noisebal) { balance(v, out); return true; }
        if (index >= k_f1type && index < k_routing) {
            const int f = (index - k_f1type) % kFilStride;
            if (f == f_ktrk) { std::snprintf(b, sizeof b, "%+d%%", v * 2); out = b; return true; }
            if (f == f_pan) { if (v == 0) out = "center"; else { std::snprintf(b, sizeof b, v < 0 ? "left %d" : "right %d", std::abs(v)); out = b; } return true; }
        }
        if (index >= k_l1shape && index < k_m1src) {
            const int l = (index - k_l1shape) / kLfoStride, f = (index - k_l1shape) % kLfoStride;
            if (f == l_speed && getInt(k_l1clock + l * kLfoStride)) {
                const float bars = lfoBars(value);
                if (bars >= 1) std::snprintf(b, sizeof b, "%g bars", double(bars)); else std::snprintf(b, sizeof b, "1/%g", std::floor(1.0 / bars * 10 + 0.5) / 10);
                out = b; return true;
            }
            if (f == l_phase) { if (v == 0) out = "free"; else { std::snprintf(b, sizeof b, "%d deg", (v - 1) * 10); out = b; } return true; }
            if (f == l_ktrk) { std::snprintf(b, sizeof b, "%+d%%", v * 2); out = b; return true; }
        }
        for (int f = 0; f < 2; f++) {                                  // an effect's value says what it is
            const int q = index - (f ? k_x2p1 : k_x1p1);
            if (q < 0 || q >= 7) continue;
            const char* n = effectLabel(getInt(f ? k_x2type : k_x1type), q);
            out = *n ? std::string(n) + " " + fxValue(f, q, v) : "-";
            return true;
        }
        if (index == k_arptempo) { if (v <= 39) out = "MPC"; else { std::snprintf(b, sizeof b, "%d", v); out = b; } return true; }
        if (index == k_steppos || index == k_mslot || index == k_page) { std::snprintf(b, sizeof b, "%d", v); out = b; return true; }
        return false;
    }
    static void balance(int v, std::string& out) {
        char b[24];
        if (v == 0) out = "middle";
        else { std::snprintf(b, sizeof b, v < 0 ? "F1 %d" : "F2 %d", std::abs(v)); out = b; }
    }

    void prepare(double rate, int) override {
        sr = float(rate >= 16000 && rate <= 192000 ? rate : 44100);
        clearAll.store(true);
    }
    void reset() override { clearAll.store(true); }

    void process(mpc::ProcessContext& ctx) override {
        if (ctx.numOutputs < 1) return;
        const float rate = ctx.sampleRate >= 16000 && ctx.sampleRate <= 192000 ? float(ctx.sampleRate) : 44100;
        if (clearAll.exchange(false) || sr != rate) {
            sr = rate;
            engine.reset(sr);
            arp.clear(); heldN = 0; pedal = false;
            for (auto& f : fx) { f.sr = sr; f.clear(); f.type = 0; }
            bufPos = kTick;
            dcX[0] = dcX[1] = dcY[0] = dcY[1] = 0;
            dcR = 1.0f - 44.0f / sr;
            quiet = int(2 * sr);
            resync = true;
            for (int i = 0; i < kCount - kDisplay; i++) shown[i] = -1;
            for (int t = 0; t < kTexts; t++) textHash[t] = 0;
        }
        int budget = 8;                                               // reports to the host this block
        follow(budget);
        derive();

        double bpm = ctx.transport.bpm;
        if (!ctx.transport.tempoValid || !(bpm >= 20 && bpm <= 400)) bpm = 120;
        const bool own = getInt(k_arptempo) > 39;
        if (own) bpm = getInt(k_arptempo);
        const bool song = ctx.transport.playing && ctx.transport.ppqValid && !own;
        engine.bpm = bpm;
        engine.songRuns = song;
        if (song) engine.ppq = ctx.transport.ppqPos - double(kTick - bufPos) * 0;

        const int am = getInt(k_arpmode);
        if ((am == 0) != (arpWas == 0)) { arp.silence(engine); arp.clear(); if (am) engine.allOff(); }
        else if (arpWas == 3 && am != 3 && arp.keys == 0) { arp.silence(engine); arp.clear(); }
        arpWas = am;

        const float vol = get(k_volume) / 100.0f;
        const float gain = vol * vol * 1.25f;
        int event = 0, done = 0;
        while (done < ctx.numFrames) {
            if (bufPos >= kTick) {
                while (event < ctx.numMidiEvents && ctx.midi[event].sampleOffset <= done) midi(ctx.midi[event++]);
                const double beat = ctx.transport.ppqPos + done * bpm / (60.0 * sr);
                if (song) engine.ppq = beat;
                arp.tick(engine, beat, song, kTick * bpm / (60.0 * sr));
                engine.tick(buf[0], buf[1]);
                fx[0].run(getInt(k_x1type), get(k_x1mix), &engine.s.v[k_x1p1], bpm, buf[0], buf[1], kTick);
                fx[1].run(getInt(k_x2type), get(k_x2mix), &engine.s.v[k_x2p1], bpm, buf[0], buf[1], kTick);
                for (int c = 0; c < 2; c++)
                    for (int i = 0; i < kTick; i++) {
                        // a synced or lopsided wave sits off the centre line: a 7 Hz blocker takes that out
                        const float in = buf[c][i];
                        dcY[c] = in - dcX[c] + dcR * dcY[c];
                        dcX[c] = in;
                        if (std::fabs(dcY[c]) < 1e-12f) dcY[c] = 0;
                        float x = dcY[c] * gain;
                        if (!(std::fabs(x) < 16.0f)) x = 0;
                        if (std::fabs(x) > 0.7f) x = (x > 0 ? 1.0f : -1.0f) * (0.7f + 0.28f * tanhf_((std::fabs(x) - 0.7f) / 0.28f));
                        if (std::fabs(x) < 1e-12f) x = 0;
                        buf[c][i] = x;
                    }
                bufPos = 0;
            }
            const int n = std::min(kTick - bufPos, ctx.numFrames - done);
            for (int i = 0; i < n; i++) {
                ctx.outputs[0][done + i] = buf[0][bufPos + i];
                if (ctx.numOutputs > 1) ctx.outputs[1][done + i] = buf[1][bufPos + i];
            }
            bufPos += n; done += n;
        }
        while (event < ctx.numMidiEvents) midi(ctx.midi[event++]);
        show(ctx.numFrames, budget);
    }
};
GC_PLUGIN_ENTRY(Villainz)
