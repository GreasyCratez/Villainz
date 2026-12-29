// Villainz effects: two slots in series. Slot 1: chorus, flanger, phaser, overdrive, triple. Slot 2 adds delay,
// clocked delay and reverb. All memory is taken in the constructor (sized for 96 kHz).
#pragma once
#include "vz_engine.h"

namespace vz {

struct Line {
    std::vector<float> b;
    int w = 0, mask = 0;
    void size(int n) { int c = 1; while (c < n) c <<= 1; b.assign(size_t(c), 0.0f); mask = c - 1; w = 0; }
    void clear() { std::fill(b.begin(), b.end(), 0.0f); w = 0; }
    void put(float x) { b[size_t(w)] = x; w = (w + 1) & mask; }
    float read(float d) const {                                   // d samples behind the next write, d >= 1
        const float rp = float(w) - d + float(mask + 1);
        const int k = int(rp); const float t = rp - float(k);
        const float a = b[size_t(k & mask)];
        return a + (b[size_t((k + 1) & mask)] - a) * t;
    }
};

// delay time of a clocked division, in quarter notes (the list of spec.py)
constexpr int kClocks = 18;
inline float clockBeats(int i) {
    static const float b[kClocks] = {1.0f / 24, 1.0f / 12, 0.125f, 1.0f / 6, 0.1875f, 0.25f, 1.0f / 3, 0.375f, 0.5f, 2.0f / 3, 0.75f, 1.0f,
                                     4.0f / 3, 1.5f, 2.0f, 8.0f / 3, 3.0f, 4.0f};
    return b[std::max(0, std::min(kClocks - 1, i))];
}
inline const char* clockName(int i) {
    static const char* n[kClocks] = {"1/96", "1/48", "1/32", "1/16T", "1/32.", "1/16", "1/8T", "1/16.", "1/8", "1/4T", "1/8.", "1/4",
                                     "1/2T", "1/4.", "1/2", "1/1T", "1/2.", "1/1"};
    return n[std::max(0, std::min(kClocks - 1, i))];
}
inline float delayMs(float p) { return 1.0f + 556.0f * p / 127.0f; }         // up to 557 ms

struct Effect {
    Line a, b;                          // modulated lines (chorus, flanger) and the delay
    Line comb[8], ap[4];
    float lp[8] = {0}, hpz[2] = {0}, lpz[2] = {0}, apz[2][6] = {{0}}, fbz[2] = {0};
    float lfo = 0, held[2] = {0}, holdPhase = 0, smooth = 0, dcz[2] = {0}, dcx[2] = {0};
    int type = 0;
    float sr = 44100;

    Effect() {
        a.size(96000 * 3 + 16); b.size(96000 * 3 + 16);
        for (auto& c : comb) c.size(96000 / 6);
        for (auto& p : ap) p.size(96000 / 40);
    }
    void clear() {
        a.clear(); b.clear();
        for (auto& c : comb) c.clear();
        for (auto& p : ap) p.clear();
        std::memset(lp, 0, sizeof lp); std::memset(hpz, 0, sizeof hpz); std::memset(lpz, 0, sizeof lpz);
        std::memset(apz, 0, sizeof apz); std::memset(fbz, 0, sizeof fbz); std::memset(dcz, 0, sizeof dcz); std::memset(dcx, 0, sizeof dcx);
        held[0] = held[1] = 0; holdPhase = 0; smooth = 0; lfo = 0;
    }

    static float coef(float hz, float rate) { return 1.0f - exp2f_(-9.0647f * clampf(hz, 1.0f, rate * 0.45f) / rate); }
    static float hzOf(float p) { return 40.0f * exp2f_(p / 127.0f * 8.9f); }       // 40 Hz .. 19 kHz

    void overdrive(float* l, float* r, int n, float drive, int curve, float gain, float cut) {
        const float g = 1.0f + drive / 127.0f * 24.0f;
        const float comp = gain / std::sqrt(1.0f + drive / 127.0f * 6.0f);
        const float c = cut >= 127 ? 1.0f : coef(hzOf(cut), sr);
        float* ch[2] = {l, r};
        for (int k = 0; k < 2; k++)
            for (int i = 0; i < n; i++) {
                const float y = driveShape(curve, ch[k][i] * g, 0, 0) * comp;
                dcz[k] = y - dcx[k] + 0.998f * dcz[k]; dcx[k] = y;
                lpz[k] += (dcz[k] - lpz[k]) * c;
                ch[k][i] = lpz[k];
            }
    }
    void chorus(float* l, float* r, int n, float speed, float depth, float cut, float mix) {
        const float inc = (0.05f + speed / 127.0f * speed / 127.0f * 6.0f) / sr;
        const float dep = depth / 127.0f * 0.006f * sr, base = 0.012f * sr;
        const float c = cut >= 127 ? 1.0f : coef(hzOf(cut), sr);
        for (int i = 0; i < n; i++) {
            a.put(l[i]); b.put(r[i]);
            lfo += inc; lfo -= std::floor(lfo);
            const float wl = a.read(base + dep * sine()(lfo) + 1), wr = b.read(base * 1.13f + dep * sine()(lfo + 0.25f) + 1);
            hpz[0] += (wl - hpz[0]) * c; hpz[1] += (wr - hpz[1]) * c;
            l[i] += (hpz[0] - l[i]) * mix; r[i] += (hpz[1] - r[i]) * mix;
        }
    }

    // l/r in place. p = the seven parameter values, mix 0..127
    void run(int t, float mix, const float* p, double bpm, float* l, float* r, int n) {
        if (t != type) { clear(); type = t; }
        if (t == 0) return;
        const float m = mix / 127.0f;
        switch (t) {
        case 1: chorus(l, r, n, p[0], p[1], p[2], m); break;
        case 2: {                                                        // flanger
            const float inc = (0.02f + p[0] / 127.0f * p[0] / 127.0f * 4.0f) / sr;
            const float dep = p[1] / 127.0f * 0.0045f * sr, base = 0.0006f * sr + 1;
            const float fb = p[2] / 127.0f * 0.93f * (p[3] > 63 ? -1.0f : 1.0f);
            for (int i = 0; i < n; i++) {
                lfo += inc; lfo -= std::floor(lfo);
                const float wl = a.read(base + dep * (1 + sine()(lfo))), wr = b.read(base + dep * (1 + sine()(lfo + 0.25f)));
                a.put(l[i] + wl * fb); b.put(r[i] + wr * fb);
                l[i] += (wl - l[i]) * m; r[i] += (wr - r[i]) * m;
            }
            break; }
        case 3: {                                                        // phaser: six all-pass stages
            const float inc = (0.02f + p[0] / 127.0f * p[0] / 127.0f * 4.0f) / sr;
            const float dep = p[1] / 127.0f * 2.0f, centre = 200.0f * exp2f_((127.0f - p[2]) / 127.0f * 4.0f);
            const float spread = p[3] / 127.0f * 0.5f, fb = p[4] / 127.0f * 0.9f * (p[5] > 63 ? -1.0f : 1.0f);
            float* ch[2] = {l, r};
            float g[2][6];
            for (int i = 0; i < n; i++) {
                lfo += inc; lfo -= std::floor(lfo);
                if ((i & 7) == 0)
                    for (int k = 0; k < 2; k++) {
                        const float mod = exp2f_(dep * sine()(lfo + k * 0.25f));
                        for (int s = 0; s < 6; s++) {
                            const float tg = svfG(centre * mod * exp2f_(spread * s), sr);
                            g[k][s] = (tg - 1) / (tg + 1);
                        }
                    }
                for (int k = 0; k < 2; k++) {
                    float x = ch[k][i] + fbz[k] * fb;
                    for (int s = 0; s < 6; s++) { const float y = g[k][s] * x + apz[k][s]; apz[k][s] = x - g[k][s] * y; x = y; }
                    fbz[k] = x;
                    ch[k][i] += (x - ch[k][i]) * m;
                }
            }
            break; }
        case 4: {                                                        // overdrive: mix is only its volume
            float dl[kTick], dr[kTick];
            std::memcpy(dl, l, sizeof(float) * size_t(n)); std::memcpy(dr, r, sizeof(float) * size_t(n));
            overdrive(dl, dr, n, p[0], std::min(11, int(p[1] * 12.0f / 128.0f)), p[2] / 64.0f, p[3]);
            for (int i = 0; i < n; i++) { l[i] = dl[i] * m * 1.3f; r[i] = dr[i] * m * 1.3f; }
            break; }
        case 5: {                                                        // triple: sample and hold, overdrive, chorus
            float dl[kTick], dr[kTick];
            const float rate = p[2] <= 0 ? sr : sr * exp2f_(-p[2] / 127.0f * 5.5f);    // p3 0 = untouched
            for (int i = 0; i < n; i++) {
                holdPhase += rate / sr;
                if (holdPhase >= 1) { holdPhase -= 1; held[0] = l[i]; held[1] = r[i]; }
                dl[i] = held[0]; dr[i] = held[1];
            }
            if (p[0] > 0) overdrive(dl, dr, n, p[0], std::min(11, int(p[1] * 12.0f / 128.0f)), 1.0f, 127);
            chorus(dl, dr, n, p[4], p[5], 127, p[3] / 127.0f);
            for (int i = 0; i < n; i++) { l[i] += (dl[i] - l[i]) * m; r[i] += (dr[i] - r[i]) * m; }
            break; }
        case 6: case 7: {                                                // delay, clocked delay
            float sec = delayMs(p[0]) * 0.001f;
            if (t == 7) sec = clockBeats(int(p[0] * (kClocks - 1) / 127.0f + 0.5f)) * 60.0f / float(bpm);
            const float want = clampf(sec * sr, 2.0f, 96000.0f * 3.0f);
            if (smooth <= 0) smooth = want;
            const float spread = (p[1] - 64.0f) / 64.0f;
            const float fb = p[2] / 127.0f * 0.95f * (p[3] > 63 ? -1.0f : 1.0f);
            const float c = p[4] >= 127 ? 1.0f : coef(hzOf(p[4]), sr);
            const float off = 1.0f - 0.5f * std::fabs(spread);
            for (int i = 0; i < n; i++) {
                smooth += (want - smooth) * 0.0006f;                     // length changes glide, no clicks
                const float wl = a.read(smooth * (spread < 0 ? off : 1.0f)), wr = b.read(smooth * (spread > 0 ? off : 1.0f));
                lpz[0] += (wl - lpz[0]) * c; lpz[1] += (wr - lpz[1]) * c;
                const float x = std::fabs(spread);                      // ping pong: the echoes cross over
                a.put(l[i] + (lpz[0] * (1 - x) + lpz[1] * x) * fb + 1e-20f);
                b.put(r[i] + (lpz[1] * (1 - x) + lpz[0] * x) * fb + 1e-20f);
                l[i] += (wl - l[i]) * m; r[i] += (wr - r[i]) * m;
            }
            break; }
        default: {                                                       // reverb: diffusers into eight fed back lines
            static const float len[8] = {0.0297f, 0.0371f, 0.0411f, 0.0437f, 0.0533f, 0.0617f, 0.0673f, 0.0797f};
            static const float aplen[4] = {0.0047f, 0.0036f, 0.0127f, 0.0093f};
            const float hp = coef(20.0f * exp2f_(p[0] / 127.0f * 7.0f), sr), lpc = coef(hzOf(p[1]), sr);
            const float diff = p[2] / 127.0f * 0.72f, size = 0.35f + p[3] / 127.0f * 1.6f, shape = p[4] / 127.0f;
            const float t60 = 0.2f * exp2f_(p[5] / 127.0f * 6.0f);       // 0.2 .. 12.8 s
            const float damp = 1.0f - p[6] / 127.0f * 0.85f;
            float d[8], g[8];
            for (int k = 0; k < 8; k++) {
                d[k] = std::min(len[k] * size * sr, float(comb[k].mask - 2));
                g[k] = exp2f_(-9.97f * d[k] / (t60 * sr));
            }
            for (int i = 0; i < n; i++) {
                float x = (l[i] + r[i]) * 0.5f;
                hpz[0] += (x - hpz[0]) * hp; x -= hpz[0];
                for (int k = 0; k < 4; k++) {
                    const float dd = aplen[k] * (1.0f + shape * 0.7f * k) * sr;
                    const float z = ap[k].read(std::min(dd, float(ap[k].mask - 2)));
                    const float y = z - diff * x; ap[k].put(x + diff * y); x = y;
                }
                float s[8], sum = 0;
                for (int k = 0; k < 8; k++) { s[k] = comb[k].read(d[k]); lp[k] += (s[k] - lp[k]) * damp; s[k] = lp[k]; sum += s[k]; }
                sum *= 0.25f;
                for (int k = 0; k < 8; k++) comb[k].put(x * 0.35f + (s[k] - sum) * g[k] + 1e-20f);
                float wl = (s[0] - s[1] + s[2] - s[3] + s[4] - s[5] + s[6] - s[7]) * 0.55f;
                float wr = (s[0] + s[1] - s[2] - s[3] + s[4] + s[5] - s[6] - s[7]) * 0.55f;
                lpz[0] += (wl - lpz[0]) * lpc; lpz[1] += (wr - lpz[1]) * lpc;
                l[i] += (lpz[0] - l[i]) * m; r[i] += (lpz[1] - r[i]) * m;
            }
            break; }
        }
    }
};

}  // namespace vz
