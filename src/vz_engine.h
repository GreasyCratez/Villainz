// Villainz voice engine.
//
//   osc 1, 2 (pulse / saw / triangle / sine / wavetable), osc 3 (classic), osc 2 synced to osc 3, FM from any source
//   + ring mod (1 x 2) + noise -> each balanced between filter 1 and filter 2 -> drive -> filter -> pan
//   (serial: filter 1 feeds filter 2) -> amp envelope.
//
// Everything slow (envelopes, LFOs, matrix, cutoffs) moves once per tick of 32 samples; oscillators and filters run
// per sample. Settings are plain numbers as the parameters show them.
#pragma once
#include "mpc_plugin.h"
#include "vz_params.h"
#include "vz_tables.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace vz {

constexpr int kTick = 32, kVoices = 8, kCombLen = 8192;

inline float clampf(float x, float a, float b) { return x > a ? (x < b ? x : b) : a; }     // NaN -> a
inline float exp2f_(float x) {                                                             // fast 2^x
    x = clampf(x, -60.0f, 60.0f);
    const float fl = std::floor(x); const float f = x - fl;
    union { float f; int32_t i; } u; u.i = int32_t(int(fl) + 127) << 23;
    return u.f * (1.0f + f * (0.6951786f + f * (0.2262699f + f * 0.0785515f)));
}
inline float tanhf_(float x) { x = clampf(x, -3.0f, 3.0f); return x * (27.0f + x * x) / (27.0f + 9.0f * x * x); }

struct SinTab {
    float t[1025];
    SinTab() { for (int i = 0; i <= 1024; i++) t[i] = std::sin(6.2831853f * i / 1024.0f); }
    float operator()(float phase) const {                                                  // phase in cycles
        float p = (phase - std::floor(phase)) * 1024.0f;
        const int i = int(p) & 1023; const float f = p - std::floor(p);
        return t[i] + (t[i + 1] - t[i]) * f;
    }
};
inline const SinTab& sine() { static const SinTab s; return s; }

// ---- settings: the raw parameter values ------------------------------------------------------------------------------
struct Settings {
    float v[kPanel] = {0};                       // plain values of every sound and panel parameter
    int i(int k) const { return int(std::floor(v[k] + 0.5f)); }
};

// ---- envelopes -------------------------------------------------------------------------------------------------------
inline float envSeconds(float v) { return 0.001f * exp2f_(clampf(v, 0, 127) * (13.2877f / 127.0f)); }   // 1 ms .. 10 s

struct Env {
    enum Stage { Idle, Attack, Decay, Decay2, Hold, Release };
    float x = 0;
    int stage = Idle;
    bool down = false;
    void gate(bool on) {
        down = on;
        if (on) { stage = Attack; }
        else if (stage != Idle) stage = Release;
    }
    void off() { x = 0; stage = Idle; down = false; }
    // one tick; mode 0 ADSR, 1 ADS1DS2R, 2 one shot, 3 loop S1S2, 4 loop all
    float tick(int mode, float a, float al, float d, float s, float d2, float s2, float r, float dt) {
        const float peak = mode == 0 ? 1.0f : al;
        switch (stage) {
        case Attack: {
            x += dt / envSeconds(a) * std::max(peak, 0.05f);
            if (x >= peak) { x = peak; stage = Decay; }
            break; }
        case Decay:
            x = s + (x - s) * exp2f_(-dt * 5.77f / envSeconds(d));          // within 2 % after the time shown
            if (std::fabs(x - s) < 0.02f) {
                if (mode == 0) stage = Hold;
                else if (mode == 2) stage = Release;
                else stage = Decay2;
            }
            break;
        case Decay2:
            x = s2 + (x - s2) * exp2f_(-dt * 5.77f / envSeconds(d2));
            if (std::fabs(x - s2) < 0.02f) {
                if (mode == 3) stage = Decay;
                else if (mode == 4) stage = Release;
                else stage = Hold;
            }
            break;
        case Hold:
            x += ((mode == 0 ? s : s2) - x) * 0.2f;                          // follows the knob
            break;
        case Release:
            x *= exp2f_(-dt * 9.97f / envSeconds(r));                        // -60 dB after the time shown
            if (x < 0.0005f) { x = 0; stage = mode == 4 && down ? Attack : Idle; }
            break;
        default: break;
        }
        return x;
    }
};

// ---- LFO -------------------------------------------------------------------------------------------------------------
inline float lfoHz(float speed) {                       // 0..127; from 64 up in semitones, 122 = an 8' tone
    return speed >= 64 ? 329.63f * exp2f_((speed - 122.0f) / 12.0f) : 11.56f * exp2f_((speed - 64.0f) / 6.4f);
}
constexpr int kLfoDivs = 45;
inline float lfoBars(float speed) {
    static const float bars[kLfoDivs] = {1280, 960, 768, 640, 512, 384, 320, 256, 192, 160, 128, 96, 80, 64, 48, 40, 32, 24, 20, 16, 12,
        10, 8, 6, 5, 4, 3, 2.5f, 2, 1.5f, 1.25f, 1, 0.75f, 0.5f, 0.375f, 1.0f / 3, 0.25f, 0.1875f, 1.0f / 6, 0.125f, 1.0f / 12,
        0.0625f, 1.0f / 24, 1.0f / 32, 1.0f / 48};
    return bars[std::max(0, std::min(kLfoDivs - 1, int(speed * (kLfoDivs - 1) / 127.0f + 0.5f)))];
}
struct Lfo {
    double phase = 0;
    float a = 0, b = 0;
    uint32_t seed = 1;
    float rnd() { seed = seed * 1664525u + 1013904223u; return float(seed >> 8) / 8388608.0f - 1.0f; }
    void start(double p) { phase = p; a = rnd(); b = rnd(); }
    float value(int shape) const {
        const float p = float(phase);
        switch (shape) {
        case 0: return sine()(p);
        case 1: return p < 0.25f ? 4 * p : p < 0.75f ? 2 - 4 * p : 4 * p - 4;
        case 2: return p < 0.5f ? 1.0f : -1.0f;
        case 3: return 2 * p - 1;
        case 4: return a + (b - a) * p;
        default: return a;
        }
    }
    void advance(double cycles) {
        phase += cycles;
        if (phase >= 1) { phase -= std::floor(phase); a = b; b = rnd(); }
    }
};

// ---- filter ----------------------------------------------------------------------------------------------------------
struct Filter {
    float s1 = 0, s2 = 0, s3 = 0, s4 = 0;       // two state variable stages, or the four poles of the ladder
    float* comb = nullptr;
    int w = 0;
    float dc = 0, dcx = 0, lastD = 0;
    void clear() { s1 = s2 = s3 = s4 = 0; w = 0; dc = dcx = lastD = 0; if (comb) std::memset(comb, 0, sizeof(float) * kCombLen); }
};

inline float svfG(float hz, float sr) {                           // tan(pi f / sr)
    const float x = 3.14159265f * clampf(hz / sr, 0.0002f, 0.45f);
    const float x2 = x * x;
    return x * (945.0f - 105.0f * x2 + x2 * x2) / (945.0f - 420.0f * x2 + 15.0f * x2 * x2);
}

inline float driveShape(int curve, float x, float o1, float d) {
    switch (curve) {
    case 0: return clampf(x, -1, 1);
    case 1: return x > 0 ? tanhf_(x) : 0.75f * tanhf_(x * 1.33f) + 0.04f * tanhf_(x) * tanhf_(x);
    case 2: { const float c = clampf(x, -1, 1); return c * (1.875f - 1.25f * c * c + 0.375f * c * c * c * c); }
    case 3: return tanhf_(x);
    case 4: return x / (1.0f + std::fabs(x));
    case 5: return x > 0 ? x / (1.0f + 0.3f * x) : x / (1.0f - 1.4f * x);
    case 6: { const float c = clampf(x, -1, 1); return c > 0 ? c * (2 - c) : c * (1 + 0.6f * c); }
    case 7: return clampf(std::fabs(x), 0, 1.5f);
    case 8: return clampf(x * 6.0f, -1, 1);
    case 9: return x > 0.001f ? 0.8f : x < -0.001f ? -0.8f : 0.0f;
    case 10: { const float y = x * 0.5f + 0.5f; return (y - std::floor(y)) * 2.0f - 1.0f; }
    case 11: return sine()(x * 0.25f);
    default: return tanhf_(x * (1.0f + d * 2.0f * o1));
    }
}

// ---- one voice -------------------------------------------------------------------------------------------------------
struct Voice {
    bool used = false, held = false, sustained = false;
    int note = 60, tag = 0;                  // tag 0 keys, 1 arpeggiator
    float vel = 0, relVel = 0, pres = 0;
    uint32_t age = 0;
    float pitch = 60, target = 60;
    float uni = 0;                           // -1..1 among the unison voices
    bool gliding = false;
    float ph[3] = {0, 0, 0}, last[3] = {0, 0, 0}, eff[3] = {0, 0, 0};
    float z2[3] = {0, 0, 0}, z1[3] = {0, 0, 0}, carry[3] = {0, 0, 0};   // two samples of delay for the edge smoothing
    float wasPos[3] = {-1, -1, -1};
    float pos[3] = {0, 0, 0};                // wavetable position (waves)
    Env env[4];
    Lfo lfo[3];
    float lfoAge = 0;
    float amp = 0;
    float nz = 0, nzlp = 0;
    uint32_t seed = 12345;
    Filter fil[2];
    float tilt1 = 0, tilt2 = 0;
    float envMod[4][4] = {{0}};
};

struct Engine {
    const Tables& tables = sharedTables();
    Voice voice[kVoices];
    std::vector<float> combMem;
    Settings s;
    float sr = 44100;
    // controllers
    float bend = 0, wheel = 0, press = 0, sustain = 0, foot = 0, breath = 0, ctl[4] = {0, 0, 0, 0};
    float polyPres[128] = {0};
    Lfo glfo[3];                              // the free running LFOs (start phase "free", or Sync on)
    uint32_t clock = 0;
    double bpm = 120, ppq = 0;
    bool songRuns = false;
    // for the display: what the newest voice does
    float showPos[3] = {0, 0, 0};
    float dcL = 0, dcR = 0, dxL = 0, dxR = 0;

    Engine() {
        combMem.assign(size_t(kVoices) * 2 * kCombLen, 0.0f);
        for (int k = 0; k < kVoices; k++) {
            for (int f = 0; f < 2; f++) voice[k].fil[f].comb = combMem.data() + size_t(k * 2 + f) * kCombLen;
            voice[k].seed = 9973u * uint32_t(k + 1);
        }
        sine();
    }
    void reset(float rate) {
        sr = rate;
        for (auto& v : voice) {
            v.used = v.held = v.sustained = false;
            for (auto& e : v.env) e.off();
            for (auto& f : v.fil) f.clear();
            for (int o = 0; o < 3; o++) clearOsc(v, o);
            v.amp = v.nz = v.nzlp = v.tilt1 = v.tilt2 = 0;
            std::memset(v.envMod, 0, sizeof v.envMod);
        }
        bend = wheel = press = sustain = foot = breath = 0;
        for (auto& c : ctl) c = 0;
        std::fill(polyPres, polyPres + 128, 0.0f);
        for (int l = 0; l < 3; l++) { glfo[l].seed = 77u + uint32_t(l); glfo[l].start(0); }
        dcL = dcR = dxL = dxR = 0;
        clock = 0;
    }

    static void clearOsc(Voice& v, int o) { v.ph[o] = v.last[o] = v.eff[o] = v.z2[o] = v.z1[o] = v.carry[o] = 0; v.wasPos[o] = -1; }

    int unisonCount() const { const int u = s.i(k_unison); return u == 0 ? 1 : u + 1; }
    bool anyHeld(int tag) const { for (const auto& v : voice) if (v.used && v.held && v.tag == tag) return true; return false; }
    bool anyActive() const { for (const auto& v : voice) if (v.used) return true; return false; }

    Voice* grab() {
        for (auto& v : voice) if (!v.used) return &v;
        Voice* best = nullptr;
        for (auto& v : voice) if (!v.held && (!best || v.age < best->age)) best = &v;
        if (!best) for (auto& v : voice) if (!best || v.age < best->age) best = &v;
        return best;
    }

    void start(Voice& v, int note, float vel, int tag, float from, bool retrig, bool glideOn) {
        const bool fresh = !v.used;
        v.used = true; v.held = true; v.sustained = false;
        v.note = note; v.tag = tag; v.vel = vel; v.age = ++clock; v.pres = 0; v.relVel = 0;
        v.target = float(note);
        v.gliding = glideOn;
        v.pitch = glideOn ? from : float(note);
        if (fresh) {
            v.amp = 0;
            for (auto& f : v.fil) f.clear();
            for (int o = 0; o < 3; o++) clearOsc(v, o);
            for (auto& e : v.env) e.off();
        }
        if (retrig || fresh) {
            for (auto& e : v.env) { e.x = fresh ? 0 : e.x; e.gate(true); }
            v.lfoAge = 0;
            for (int l = 0; l < 3; l++) {
                const int ph = s.i(k_l1phase + l * kLfoStride);
                v.lfo[l].seed = v.seed + clock * 31u + uint32_t(l);
                v.lfo[l].start(ph == 0 ? glfo[l].phase : (ph - 1) * 10.0 / 360.0);
            }
        }
    }

    float lastPitch = 60;
    bool monoMode() const { return s.i(k_alloc) == 1; }

    void noteOn(int note, float vel, int tag) {
        const int n = unisonCount();
        const bool glide = s.i(k_glide) != 0;
        const int gm = s.i(k_glidemode);
        const bool legato = anyHeld(tag);
        const bool g = glide && (gm == 0 || gm == 2 || legato);
        const float from = lastPitch;
        if (monoMode()) {
            // mono: the voices in use are taken over; legato notes keep the envelopes running
            int k = 0;
            for (auto& v : voice) {
                if (v.used && v.tag == tag) {
                    if (k < n) {
                        const bool wasHeld = v.held;
                        start(v, note, vel, tag, v.pitch, !wasHeld, g);
                        v.uni = n > 1 ? 2.0f * k / (n - 1) - 1.0f : 0.0f;
                        k++;
                    } else { v.held = false; for (auto& e : v.env) e.gate(false); }
                }
            }
            for (; k < n; k++) {
                Voice* v = grab();
                start(*v, note, vel, tag, from, true, g);
                v->uni = n > 1 ? 2.0f * k / (n - 1) - 1.0f : 0.0f;
            }
        } else {
            for (int k = 0; k < n; k++) {
                Voice* v = grab();
                start(*v, note, vel, tag, from, true, g);
                v->uni = n > 1 ? 2.0f * k / (n - 1) - 1.0f : 0.0f;
            }
        }
        lastPitch = float(note);
    }
    void release(Voice& v, float relVel) {
        v.held = false; v.relVel = relVel;
        for (int e = 0; e < 4; e++) {
            const int mode = s.i(k_femode + e * kEnvStride);
            if (mode != 2) v.env[e].gate(false);
        }
    }
    void noteOff(int note, int tag, float relVel) {
        for (auto& v : voice)
            if (v.used && v.held && v.tag == tag && v.note == note) {
                if (tag == 0 && sustain >= 0.5f) { v.held = false; v.sustained = true; }
                else release(v, relVel);
            }
    }
    void dropSustain() { for (auto& v : voice) if (v.used && v.sustained) { v.sustained = false; release(v, 0); } }
    void allOff() { for (auto& v : voice) if (v.used) { v.sustained = false; release(v, 0); } }

    // Free running LFO rate in cycles per tick.
    double lfoCycles(int l, float speedMod, float note) const {
        const int b = k_l1shape + l * kLfoStride;
        const float speed = clampf(s.v[b + l_speed] + speedMod, 0, 127);
        double hz;
        if (s.i(b + l_clock)) hz = (bpm / 60.0) / (double(lfoBars(speed)) * 4.0);
        else hz = lfoHz(speed);
        const float kt = s.v[b + l_ktrk] * 0.02f;
        if (kt != 0) hz *= exp2f_((note - 64.0f) / 12.0f * kt);
        return std::min(hz * kTick / double(sr), 0.45);
    }

    struct OscT {
        int shape, fmsrc, mip, table, len;
        float inc, pw, fm, lev, bal, interp, hp, pos0, pos1, wsc;
    };

    // one oscillator, samples i0..i1 of the tick. Steps in the wave are smoothed with a cubic B-spline residual.
    template <int SHAPE>
    void oscRun(Voice& v, int n, const OscT& c, int i0, int i1, const float* fmIn, bool self, float fmConst, const float* syncIn,
                float* syncOut, float* out, float* raw) {
        const SinTab& sn = sine();
        float ph = v.ph[n], eff = v.eff[n], last = v.last[n], z2 = v.z2[n], z1 = v.z1[n], carry = v.carry[n];
        const float posStep = (c.pos1 - c.pos0) / float(kTick);
        const float pw = c.pw, dc = 2.0f * pw - 1.0f;
        for (int i = i0; i < i1; i++) {
            float next = ph + c.inc, add = carry;
            carry = 0;
            if (next >= 1.0f) { next -= 1.0f; if (syncOut) syncOut[i] = next / c.inc; }
            auto edge = [&](float d, float j) {                       // a step of height j, d samples ago
                const float d2 = d * d, e = 1.0f - d, e2 = e * e;
                const float back = d - 1.0f, here = -d;
                z2 += j * d2 * d2 * (1.0f / 24.0f);
                z1 += j * (0.5f + back * (0.6666667f - back * back * (0.3333333f + 0.125f * back)));
                add -= j * (0.5f + here * (0.6666667f - here * here * (0.3333333f + 0.125f * here)));
                carry -= j * e2 * e2 * (1.0f / 24.0f);
            };
            bool reset = false;
            if (syncIn && syncIn[i] >= 0) {
                const float since = syncIn[i];
                float before = next - since * c.inc; before -= std::floor(before);
                if (SHAPE == 2) edge(since, -2.0f * before);
                if (SHAPE == 1) edge(since, 1.0f - (before < pw ? 1.0f : -1.0f));
                next = since * c.inc; reset = true;
            }
            ph = next;
            float p = ph;
            if (c.fm > 0) {
                p += self ? last * c.fm : fmIn ? fmIn[i] * c.fm : fmConst;
                p -= std::floor(p);
            }
            float x;
            if (SHAPE == 1 || SHAPE == 2) {
                if (!reset) {
                    float d = p - eff; d -= std::floor(d);
                    if (d > 0 && d < 0.5f) {
                        if (p < d) edge(p / d, SHAPE == 1 ? 2.0f : -2.0f);
                        if (SHAPE == 1) { const float since = p - pw; if (since >= 0 && since < d) edge(since / d, -2.0f); }
                    }
                }
                x = SHAPE == 1 ? (p < pw ? 1.0f : -1.0f) - dc : 2.0f * p - 1.0f;
            } else if (SHAPE == 3) x = p < 0.25f ? 4 * p : p < 0.75f ? 2 - 4 * p : 4 * p - 4;
            else if (SHAPE == 4) x = sn(p);
            else {
                const float pos = c.pos0 + posStep * float(i + 1);
                const int w0 = std::min(int(pos), kWaves - 1), w1 = std::min(w0 + 1, kWaves - 1);
                const int16_t* t0 = tables.wave(c.table, w0, c.mip);
                const int16_t* t1 = tables.wave(c.table, w1, c.mip);
                const float wf = pos - float(w0);
                const float at = p * float(c.len);
                const int k = int(at) & (c.len - 1), k1 = (k + 1) & (c.len - 1);
                const float fr = (at - float(int(at))) * c.interp;
                const float a = t0[k] + (t0[k1] - t0[k]) * fr, b = t1[k] + (t1[k1] - t1[k]) * fr;
                x = (a + (b - a) * wf) * c.wsc;
            }
            eff = p;
            out[i] = z2;                                              // two samples late
            z2 = z1;
            z1 = x + add;
            last = x;
            raw[i] = x;
        }
        v.ph[n] = ph; v.eff[n] = eff; v.last[n] = last; v.z2[n] = z2; v.z1[n] = z1; v.carry[n] = carry;
    }

    // ---- one tick of one voice, added into l / r -----------------------------------------------------------------
    void render(Voice& v, float* outL, float* outR) {
        const float dt = float(kTick) / sr;
        float dest[kDests];
        std::memset(dest, 0, sizeof dest);

        // --- envelopes (with last tick's modulation of their times) and LFOs
        float envOut[4];
        {
            for (int e = 0; e < 4; e++) {
                const int b = k_femode + e * kEnvStride;
                const float* p = &s.v[b];
                const float ma = v.envMod[e][0], md = v.envMod[e][1], ms = v.envMod[e][2], mr = v.envMod[e][3];
                envOut[e] = v.env[e].tick(s.i(b + e_mode), p[e_a] + ma, p[e_al] / 127.0f, p[e_d] + md,
                                          clampf((p[e_s] + ms) / 127.0f, 0, 1), p[e_d2] + md,
                                          clampf((p[e_s2] + ms) / 127.0f, 0, 1), p[e_r] + mr, dt);
            }
        }
        float lfoOut[3];
        for (int l = 0; l < 3; l++) {
            const int b = k_l1shape + l * kLfoStride;
            const bool common = s.i(b + l_sync) != 0;
            const Lfo& src = common ? glfo[l] : v.lfo[l];
            float x = src.value(s.i(b + l_shape));
            const float delay = s.v[b + l_delay], fade = s.v[b + l_fade];
            if (delay > 0 || fade != 0) {
                const float td = delay > 0 ? envSeconds(delay) : 0.0f, tf = std::fabs(fade) / 64.0f * 4.0f + 0.001f;
                float g = clampf((v.lfoAge - td) / tf, 0, 1);
                if (fade < 0) g = 1.0f - g;
                x *= g;
            }
            lfoOut[l] = x;
        }
        v.lfoAge += dt;

        // --- modulation sources
        float src[kSources];
        src[0] = 0; src[1] = lfoOut[0]; src[2] = lfoOut[0] * wheel; src[3] = lfoOut[1]; src[4] = lfoOut[1] * std::max(press, polyPres[v.note]);
        src[5] = lfoOut[2]; src[6] = envOut[0]; src[7] = envOut[1]; src[8] = envOut[2]; src[9] = envOut[3];
        src[10] = clampf((v.pitch - 64.0f) / 64.0f, -1, 1); src[11] = v.vel; src[12] = v.relVel; src[13] = press;
        src[14] = polyPres[v.note]; src[15] = bend; src[16] = wheel; src[17] = sustain; src[18] = foot; src[19] = breath;
        for (int k = 0; k < 4; k++) src[20 + k] = ctl[k];
        src[24] = v.uni; src[25] = src[26] = src[27] = src[28] = 0; src[29] = 0.0f; src[30] = 1.0f;
        for (int m = 0; m < 4; m++) {
            const int b = k_md1a + m * 4;
            const float a = src[s.i(b)];
            const int bi = s.i(b + 1);
            const float bb = bi == 0 ? s.v[b + 3] / 127.0f : src[bi];
            float r = 0;
            const int ia = int(std::floor(a * 127.0f + 0.5f)), ib = int(std::floor(bb * 127.0f + 0.5f));
            switch (s.i(b + 2)) {
            case 0: r = a + bb; break;
            case 1: r = a - bb; break;
            case 2: r = a * bb; break;
            case 3: r = float(ia ^ ib) / 127.0f; break;
            case 4: r = float(ia | ib) / 127.0f; break;
            case 5: r = float(ia & ib) / 127.0f; break;
            case 6: r = std::min(a, bb); break;
            default: r = std::max(a, bb); break;
            }
            src[25 + m] = clampf(r, -1, 1);
        }

        // --- the matrix: slots that move other slots' amounts first
        float amt[16];
        for (int m = 0; m < 16; m++) amt[m] = s.v[k_m1amt + m * 3] / 64.0f;
        for (int m = 0; m < 16; m++) {
            const int d = s.i(k_m1dst + m * 3), so = s.i(k_m1src + m * 3);
            if (so && d >= D_M1_Amount) amt[d - D_M1_Amount] += src[so] * s.v[k_m1amt + m * 3] / 64.0f;
        }
        for (int m = 0; m < 16; m++) {
            const int d = s.i(k_m1dst + m * 3), so = s.i(k_m1src + m * 3);
            if (so && d < D_M1_Amount) dest[d] += src[so] * clampf(amt[m], -2, 2);
        }
        for (int e = 0; e < 4; e++) for (int k = 0; k < 4; k++) v.envMod[e][k] = dest[D_FE_Attack + e * 4 + k] * 64.0f;

        // --- pitch
        const float rate = s.v[k_gliderate];
        if (v.gliding && v.pitch != v.target) {
            const float step = dt / std::max(envSeconds(rate), 0.001f);
            const int gm = s.i(k_glidemode);
            glidePos(v, step, gm >= 2);
        } else v.pitch = v.target;
        const float played = v.gliding && s.i(k_glidemode) >= 2 ? std::floor(v.pitch + 0.5f) : v.pitch;
        const float common = src[s.i(k_pitchsrc)] * s.v[k_pitchamt] / 64.0f * 24.0f + dest[D_Pitch] * 24.0f +
                             v.uni * s.v[k_unidet] / 127.0f * 0.5f;

        // --- oscillators
        OscT o[3];
        for (int n = 0; n < 3; n++) {
            const int b = k_o1shape + n * kOscStride;
            const float* p = &s.v[b];
            static const int D_pitch[3] = {D_O1_Pitch, D_O2_Pitch, D_O3_Pitch}, D_fm[3] = {D_O1_FM, D_O2_FM, D_O3_FM},
                             D_pw[3] = {D_O1_PW, D_O2_PW, D_O3_PW}, D_lv[3] = {D_O1_Level, D_O2_Level, D_O3_Level},
                             D_bl[3] = {D_O1_Bal, D_O2_Bal, D_O3_Bal};
            o[n].shape = s.i(b + o_shape);
            const float kt = p[o_ktrk] * 0.02f;
            const float pitch = 64.0f + (played - 64.0f) * kt + (s.i(b + o_oct) - 4) * 12.0f + p[o_semi] + p[o_detune] / 128.0f +
                                bend * p[o_bend] + common + dest[D_pitch[n]] * 24.0f;
            float hz = 440.0f * exp2f_((pitch - 69.0f) / 12.0f);
            hz = clampf(hz, 0.01f, sr * 0.45f);
            o[n].inc = hz / sr;
            o[n].lev = clampf((p[o_level] + dest[D_lv[n]] * 127.0f) / 127.0f, 0, 1.0f);
            o[n].bal = clampf((p[o_bal] + dest[D_bl[n]] * 127.0f + 64.0f) / 127.0f, 0, 1);
            o[n].fmsrc = s.i(b + o_fmsrc);
            const float fm = clampf((p[o_fm] + dest[D_fm[n]] * 127.0f) / 127.0f, 0, 1);
            o[n].fm = o[n].fmsrc ? fm * fm * 2.0f : 0.0f;                        // phase swing in cycles
            const float pwmod = src[s.i(b + o_pwmsrc)] * p[o_pwm] / 64.0f * 127.0f + dest[D_pw[n]] * 127.0f;
            const float pw = clampf(p[o_pw] + pwmod, 0, 127);
            const float bri = p[o_brill];
            // Pulse: 0 = under 1 %, 127 = 50 %. Wavetable: the same knob picks the wave.
            o[n].pw = 0.005f + pw / 127.0f * 0.495f;
            o[n].hp = bri > 64 ? (bri - 64.0f) / 63.0f * 0.6f : (bri - 64.0f) / 64.0f * 0.85f;
            if (o[n].shape >= 5) {
                const int table = std::min(o[n].shape - 5, kNumTables - 1);
                float pos = pw * (63.0f / 127.0f);
                if (s.i(b + o_steps)) pos = std::floor(pos + 0.5f);
                v.pos[n] = pos;
                // under 64 the table gets duller (fewer harmonics), above it the reading gets rawer
                float hmax = 0.5f / o[n].inc * 1.02f;
                if (bri < 64) hmax = std::min(hmax, 2.0f + bri * bri / 66.0f);
                int mip = 0;
                while (mip < kMips - 1 && kMipHarm[mip] > hmax) mip++;
                o[n].table = table; o[n].mip = mip; o[n].len = kMipLen[mip]; o[n].wsc = tables.scale[table];
                // smooth tables glide to the new position over the tick, stepped ones jump
                o[n].pos1 = pos;
                o[n].pos0 = s.i(b + o_steps) || v.wasPos[n] < 0 ? pos : v.wasPos[n];
                v.wasPos[n] = pos;
                o[n].interp = bri > 64 ? 1.0f - (bri - 64.0f) / 63.0f : 1.0f;
            }
        }

        const float ringLev = clampf((s.v[k_ringlev] + dest[D_Ring_Level] * 127.0f) / 127.0f, 0, 1);
        const float ringBal = clampf((s.v[k_ringbal] + dest[D_Ring_Bal] * 127.0f + 64.0f) / 127.0f, 0, 1);
        const float nzLev = clampf((s.v[k_noiselev] + dest[D_Noise_Level] * 127.0f) / 127.0f, 0, 1);
        const float nzBal = clampf((s.v[k_noisebal] + dest[D_Noise_Bal] * 127.0f + 64.0f) / 127.0f, 0, 1);
        const float col = s.v[k_noisecol] / 64.0f;
        const float nzc = col > 0 ? col * 0.93f : 1.0f - std::min(1.0f, -col) * 0.95f;
        const bool sync = s.i(k_sync) != 0;
        const float modsig[12] = {0, 0, 0, 0, 0, lfoOut[0], lfoOut[1], lfoOut[2], envOut[0], envOut[1], envOut[2], envOut[3]};

        float ob[3][kTick], raw[3][kTick], nb[kTick], in1[kTick], in2[kTick], syncAt[kTick];
        for (int i = 0; i < kTick; i++) {
            v.seed = v.seed * 1664525u + 1013904223u;
            const float white = float(int32_t(v.seed)) * (1.0f / 2147483648.0f);
            v.nzlp += (white - v.nzlp) * (col > 0 ? nzc * 0.5f : nzc);
            nb[i] = col > 0 ? (white - v.nzlp * col * 1.6f) : (col < 0 ? v.nzlp * (1.0f - col * 1.2f) : white);
            syncAt[i] = -1;
        }
        // Oscillators, a tick at a time: the FM and sync sources first. If two oscillators need each other, they
        // run sample by sample instead.
        auto needs = [&](int n, int m) {          // n needs m's output of the same sample
            return n != m && o[n].shape && o[m].shape && ((o[n].fm > 0 && o[n].fmsrc == m + 1) || (sync && n == 1 && m == 2));
        };
        int order[3], placed = 0; bool done[3] = {false, false, false};
        for (int pass = 0; pass < 3; pass++)
            for (int n : {2, 0, 1}) {
                if (done[n]) continue;
                bool ready = true;
                for (int m = 0; m < 3; m++) if (needs(n, m) && !done[m]) ready = false;
                if (ready) { order[placed++] = n; done[n] = true; }
            }
        const bool loop = placed < 3;
        if (loop) { order[0] = 2; order[1] = 0; order[2] = 1; }
        const int chunk = loop ? 1 : kTick;
        for (int n = 0; n < 3; n++) if (!o[n].shape) { std::memset(ob[n], 0, sizeof ob[n]); std::memset(raw[n], 0, sizeof raw[n]); v.last[n] = 0; }
        for (int i0 = 0; i0 < kTick; i0 += chunk)
            for (int q = 0; q < 3; q++) {
                const int n = order[q];
                if (!o[n].shape) continue;
                const float* fmIn = nullptr;
                bool self = false;
                if (o[n].fm > 0) {
                    const int f = o[n].fmsrc;
                    if (f == n + 1) self = true;
                    else if (f <= 3) fmIn = raw[f - 1];
                    else if (f == 4) fmIn = nb;
                }
                const float fmConst = o[n].fm > 0 && o[n].fmsrc > 4 ? modsig[o[n].fmsrc] * o[n].fm : 0.0f;
                const float* syncIn = n == 1 && sync && o[2].shape ? syncAt : nullptr;
                float* syncOut = n == 2 ? syncAt : nullptr;
                const int i1 = i0 + chunk;
                switch (std::min(o[n].shape, 5)) {
                case 1: oscRun<1>(v, n, o[n], i0, i1, fmIn, self, fmConst, syncIn, syncOut, ob[n], raw[n]); break;
                case 2: oscRun<2>(v, n, o[n], i0, i1, fmIn, self, fmConst, syncIn, syncOut, ob[n], raw[n]); break;
                case 3: oscRun<3>(v, n, o[n], i0, i1, fmIn, self, fmConst, syncIn, syncOut, ob[n], raw[n]); break;
                case 4: oscRun<4>(v, n, o[n], i0, i1, fmIn, self, fmConst, syncIn, syncOut, ob[n], raw[n]); break;
                default: oscRun<5>(v, n, o[n], i0, i1, fmIn, self, fmConst, syncIn, syncOut, ob[n], raw[n]); break;
                }
            }
        for (int i = 0; i < kTick; i++) {
            const float ring = ob[0][i] * ob[1][i];
            const float a = ob[0][i] * o[0].lev, b = ob[1][i] * o[1].lev, cc = ob[2][i] * o[2].lev;
            const float r = ring * ringLev, z = nb[i] * nzLev;
            in1[i] = a * (1 - o[0].bal) + b * (1 - o[1].bal) + cc * (1 - o[2].bal) + r * (1 - ringBal) + z * (1 - nzBal);
            in2[i] = a * o[0].bal + b * o[1].bal + cc * o[2].bal + r * ringBal + z * nzBal;
        }
        // Brilliance on saw and pulse (and a little on tables): tilt of the treble, applied to the mix it feeds
        {
            float tilt = 0, w = 0;
            for (int n = 0; n < 3; n++) if (o[n].shape) { tilt += o[n].hp * o[n].lev; w += o[n].lev; }
            tilt = w > 0 ? tilt / w : 0;
            if (tilt != 0) {
                float* in[2] = {in1, in2};
                for (int f = 0; f < 2; f++)
                    for (int i = 0; i < kTick; i++) {
                        float& z = f ? v.tilt2 : v.tilt1;
                        const float x = in[f][i];
                        z += (x - z) * 0.35f;
                        in[f][i] = x + (x - z) * tilt;
                    }
            }
        }

        // --- filters
        static const int Dc[2] = {D_F1_Cutoff, D_F2_Cutoff}, Dr[2] = {D_F1_Reson, D_F2_Reson}, Dfm[2] = {D_F1_FM, D_F2_FM},
                         Dd[2] = {D_F1_Drive, D_F2_Drive}, Dp[2] = {D_F1_Pan, D_F2_Pan};
        const bool serial = s.i(k_routing) != 0;
        float y[2][kTick];
        float panL[2], panR[2];
        for (int f = 0; f < 2; f++) {
            const int b = k_f1type + f * kFilStride;
            const float* p = &s.v[b];
            const float modS = src[s.i(b + f_modsrc)] * p[f_mod] / 64.0f;
            const float cut = p[f_cut] + envOut[0] * (p[f_env] / 64.0f * 96.0f + p[f_envvel] / 64.0f * 96.0f * v.vel) +
                              (v.pitch - 64.0f) * p[f_ktrk] * 0.02f + modS * 96.0f + dest[Dc[f]] * 96.0f;
            const float res = clampf((p[f_res] + dest[Dr[f]] * 127.0f) / 127.0f, 0, 1);
            const float fmsrcN = float(s.i(b + f_fmsrc));
            float fma = fmsrcN > 0 ? clampf((p[f_fm] + dest[Dfm[f]] * 127.0f) / 127.0f, 0, 1) : 0;
            fma = fma * fma * 60.0f;                                             // semitones of swing
            const float drive = clampf((p[f_drive] + dest[Dd[f]] * 127.0f) / 127.0f, 0, 1);
            const float pan = clampf((p[f_pan] + src[s.i(b + f_pansrc)] * p[f_panamt] + dest[Dp[f]] * 64.0f) / 64.0f, -1, 1);
            panL[f] = std::sqrt(0.5f * (1 - pan)); panR[f] = std::sqrt(0.5f * (1 + pan));
            float* in = f ? in2 : in1;
            if (f == 1 && serial) for (int i = 0; i < kTick; i++) in[i] += y[0][i];
            filter(v.fil[f], s.i(b + f_type), in, y[f], cut, res, drive, s.i(b + f_curve), fma,
                   int(fmsrcN), ob, nb, modsig);
        }

        // --- amp
        const float velA = s.v[k_ampvel] / 64.0f;
        const float velg = velA >= 0 ? 1.0f + velA * (v.vel - 1.0f) : 1.0f + velA * v.vel;
        const float target = envOut[1] * (s.v[k_ampvol] * s.v[k_ampvol] / (127.0f * 127.0f)) * clampf(velg, 0, 1.2f) * clampf(1.0f + dest[D_Volume], 0, 2) * 0.56f *
                             (unisonCount() > 2 ? 0.7f : 1.0f);
        const float inc = (target - v.amp) / kTick;
        for (int i = 0; i < kTick; i++) {
            v.amp += inc;
            if (serial) {
                outL[i] += y[1][i] * v.amp * panL[1] * 1.414f;
                outR[i] += y[1][i] * v.amp * panR[1] * 1.414f;
            } else {
                outL[i] += (y[0][i] * panL[0] + y[1][i] * panL[1]) * v.amp * 1.414f;
                outR[i] += (y[0][i] * panR[0] + y[1][i] * panR[1]) * v.amp * 1.414f;
            }
        }
        for (int l = 0; l < 3; l++) v.lfo[l].advance(lfoCycles(l, dest[D_LFO1_Speed + l] * 64.0f, v.pitch));
        if (v.env[1].stage == Env::Idle && v.amp < 1e-5f) { v.used = false; v.held = v.sustained = false; }
        if (v.age == clock) for (int n = 0; n < 3; n++) showPos[n] = v.pos[n];
    }

    void glidePos(Voice& v, float step, bool gliss) {
        (void)gliss;
        const float diff = v.target - v.pitch;
        const float move = std::max(std::fabs(diff) * std::min(1.0f, step * 4.0f), step * 0.5f);
        if (std::fabs(diff) <= std::max(move, 0.02f)) v.pitch = v.target;
        else v.pitch += diff > 0 ? move : -move;
    }

    void filter(Filter& z, int type, const float* in, float* out, float cut, float res, float drive, int curve, float fma,
                int fmsrc, const float ob[3][kTick], const float* nb, const float* modsig) {
        float x[kTick];
        if (drive > 0.001f) {
            const float g = 1.0f + drive * 15.0f, comp = 1.0f / std::sqrt(1.0f + drive * 3.0f);
            const float wet = std::min(1.0f, drive * 8.0f);
            for (int i = 0; i < kTick; i++) {
                const float d = driveShape(curve, in[i] * g, ob[0][i], drive) * comp;
                float y = in[i] + (d - in[i]) * wet;
                z.dc = y - z.dcx + 0.9985f * z.dc; z.dcx = y;                 // the lopsided curves leave DC
                x[i] = z.dc;
            }
        } else std::memcpy(x, in, sizeof x);
        if (type == 0) { std::memcpy(out, x, sizeof x); return; }

        const bool fm = fma > 0.01f;
        auto mod = [&](int i) { return fmsrc <= 3 ? ob[fmsrc - 1][i] : fmsrc == 4 ? nb[i] : modsig[fmsrc]; };
        auto hzOf = [&](float c) { return 440.0f * exp2f_((clampf(c, -20.0f, 140.0f) - 64.0f) / 12.0f); };
        const float r = res / 0.89f;                                        // 1.0 = where it starts to sing

        if (type == 9 || type == 10) {                                      // comb + / comb -
            const float sign = type == 9 ? 1.0f : -1.0f;
            const float fb = sign * std::min(1.015f, r * 0.99f + (r > 1.0f ? (r - 1.0f) * 0.2f : 0.0f));
            const float up = 440.0f * exp2f_((clampf(cut, -20.0f, 140.0f) - 52.0f) / 12.0f);
            const float base = clampf(sr / up, 2.0f, float(kCombLen - 4));
            const float from = z.lastD > 0 ? z.lastD : base;
            for (int i = 0; i < kTick; i++) {
                float D = from + (base - from) * float(i + 1) / kTick;
                if (fm) D = clampf(D * exp2f_(-mod(i) * fma / 12.0f), 2.0f, float(kCombLen - 4));
                const float rp = float(z.w) - D + float(kCombLen);
                const int k = int(rp);
                const float t = rp - float(k);
                const float xm = z.comb[(k - 1) & (kCombLen - 1)], x0 = z.comb[k & (kCombLen - 1)],
                            x1 = z.comb[(k + 1) & (kCombLen - 1)], x2 = z.comb[(k + 2) & (kCombLen - 1)];
                const float c1 = 0.5f * (x1 - xm), c2 = xm - 2.5f * x0 + 2 * x1 - 0.5f * x2, c3 = 0.5f * (x2 - xm) + 1.5f * (x0 - x1);
                const float d = ((c3 * t + c2) * t + c1) * t + x0;
                float wr = x[i] + fb * d;
                if (std::fabs(wr) > 1.0f) wr = (wr > 0 ? 1.0f : -1.0f) * (1.0f + 0.5f * tanhf_((std::fabs(wr) - 1.0f) * 2.0f));
                if (std::fabs(wr) < 1e-18f) wr = 0;
                z.comb[z.w] = wr;
                z.w = (z.w + 1) & (kCombLen - 1);
                out[i] = 0.65f * (x[i] + sign * d);
            }
            z.lastD = base;
            return;
        }

        float g = svfG(hzOf(cut), sr);
        const float g0 = z.lastD > 0 ? z.lastD : g;
        z.lastD = g;
        const float gStep = (g - g0) / kTick;
        float gn = g0;

        if (type == 11) {                                                   // four pole ladder with a saturating loop
            const float k = std::min(4.6f, r * 4.05f);
            const float makeup = 1.0f + k * 0.35f;
            for (int i = 0; i < kTick; i++) {
                gn += gStep;
                const float gg = fm ? svfG(hzOf(cut + mod(i) * fma), sr) : gn;
                const float G = gg / (1 + gg), G2 = G * G;
                const float S = (G2 * G * z.s1 + G2 * z.s2 + G * z.s3 + z.s4) / (1 + gg);
                float u = (x[i] * makeup - k * S) / (1 + k * G2 * G2);
                u = tanhf_(u * 0.6f) * 1.6667f;
                float a = (u - z.s1) * G; float y1 = a + z.s1; z.s1 = y1 + a;
                a = (y1 - z.s2) * G; const float y2 = a + z.s2; z.s2 = y2 + a;
                a = (y2 - z.s3) * G; const float y3 = a + z.s3; z.s3 = y3 + a;
                a = (y3 - z.s4) * G; const float y4 = a + z.s4; z.s4 = y4 + a;
                out[i] = y4;
            }
        } else {
            const bool steep = type == 1 || type == 3 || type == 5 || type == 7;
            const float k = r < 1.0f ? std::max(0.02f, 2.0f * (1.0f - r)) : -std::min(0.12f, (r - 1.0f) * 1.2f);
            const float kk = steep ? std::max(0.0f, k) * 0.45f + 0.95f : 0;
            const int mode = (type - 1) / 2;                                // 0 LP, 1 BP, 2 HP, 3 notch
            const float bpg = std::sqrt(std::max(k, 0.06f));               // the band pass peak grows with resonance
            for (int i = 0; i < kTick; i++) {
                gn += gStep;
                const float gg = fm ? svfG(hzOf(cut + mod(i) * fma), sr) : gn;
                const float a1 = 1.0f / (1.0f + gg * (gg + k)), a2 = gg * a1, a3 = gg * a2;
                const float v3 = x[i] - z.s2;
                const float v1 = a1 * z.s1 + a2 * v3, v2 = z.s2 + a2 * z.s1 + a3 * v3;
                z.s1 = 2 * v1 - z.s1; z.s2 = 2 * v2 - z.s2;
                if (k <= 0.03f) {                                           // singing: the loop is held by its own clipping
                    z.s1 = 1.5f * tanhf_(z.s1 / 1.5f); z.s2 = 1.5f * tanhf_(z.s2 / 1.5f);
                    if (std::fabs(z.s1) + std::fabs(z.s2) < 1e-4f) z.s1 += 1e-4f;
                }
                float y = mode == 0 ? v2 : mode == 1 ? v1 * bpg : mode == 2 ? x[i] - k * v1 - v2 : x[i] - k * v1;
                if (steep) {
                    const float b1 = 1.0f / (1.0f + gg * (gg + kk)), b2 = gg * b1, b3 = gg * b2;
                    const float w3 = y - z.s4;
                    const float w1 = b1 * z.s3 + b2 * w3, w2 = z.s4 + b2 * z.s3 + b3 * w3;
                    z.s3 = 2 * w1 - z.s3; z.s4 = 2 * w2 - z.s4;
                    y = mode == 0 ? w2 : mode == 1 ? w1 * kk : mode == 2 ? y - kk * w1 - w2 : y - kk * w1;
                }
                out[i] = y;
            }
        }
        for (float* q : {&z.s1, &z.s2, &z.s3, &z.s4}) if (!(std::fabs(*q) > 1e-15f && std::fabs(*q) < 1e6f)) *q = 0;
    }

    // ---- one tick of everything ----------------------------------------------------------------------------------
    void tick(float* outL, float* outR) {
        std::memset(outL, 0, sizeof(float) * kTick);
        std::memset(outR, 0, sizeof(float) * kTick);
        for (auto& v : voice) if (v.used) render(v, outL, outR);
        for (int l = 0; l < 3; l++) {
            const int b = k_l1shape + l * kLfoStride;
            if (songRuns && s.i(b + l_clock) && s.i(b + l_phase) == 0) {
                const double cyc = ppq / (double(lfoBars(s.v[b + l_speed])) * 4.0);
                const double ph = cyc - std::floor(cyc);
                if (ph < glfo[l].phase - 0.5) { glfo[l].a = glfo[l].b; glfo[l].b = glfo[l].rnd(); }
                glfo[l].phase = ph;
            } else glfo[l].advance(lfoCycles(l, 0, 64));
        }
        ppq += bpm / 60.0 * kTick / sr;
    }
};

}  // namespace vz
