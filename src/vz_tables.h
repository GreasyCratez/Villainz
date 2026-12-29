// Villainz wavetables: 32 tables of 64 waves, all made by this code (no samples, no copied waves).
// Each wave is first turned into 64 harmonics, then written out band-limited for 7 pitch ranges
// (64, 32, 16, 8, 4, 2 and 1 harmonics). Built once, in the constructor. About 4.7 MB of int16.
#pragma once
#include <cmath>
#include <cstdint>
#include <vector>

namespace vz {

constexpr int kNumTables = 32, kWaves = 64, kHarm = 64, kMips = 7;
constexpr int kMipLen[kMips] = {256, 256, 128, 128, 128, 128, 128};
constexpr int kMipHarm[kMips] = {64, 32, 16, 8, 4, 2, 1};

struct Tables {
    std::vector<int16_t> data;
    int mipAt[kMips];
    int waveSize = 0;
    float scale[kNumTables];

    const int16_t* wave(int table, int w, int mip) const {
        return data.data() + size_t(table * kWaves + w) * size_t(waveSize) + mipAt[mip];
    }

    static float frac(float x) { return x - std::floor(x); }
    static float hash(int a, int b) {
        uint32_t x = uint32_t(a) * 374761393u + uint32_t(b) * 668265263u;
        x = (x ^ (x >> 13)) * 1274126177u;
        return float((x ^ (x >> 16)) & 0xffffff) / float(0xffffff);
    }
    static float bump(float h, float centre, float width) { const float d = (h - centre) / width; return std::exp(-d * d); }

    // Time-domain tables (p = phase 0..1, t = position 0..1). Returns false for the spectral ones.
    static bool shape(int table, float t, float p, float& y) {
        const float tau = 6.2831853f;
        switch (table) {
        case 2: {                                                    // Sync Sweep: a saw restarted inside the cycle
            const float r = 1.0f + 5.0f * t; y = 2.0f * frac(p * r) - 1.0f; return true; }
        case 3: {                                                    // PWM Fold: a pulse that narrows while it folds
            const float w = 0.5f - 0.46f * t; const float s = p < w ? 1.0f : -w / (1.0f - w);
            y = s + 0.35f * t * std::sin(tau * p * 3.0f); return true; }
        case 8: {                                                    // Square Melt: square into a soft rounded tooth
            const float s = p < 0.5f ? 1.0f : -1.0f; y = (1 - t) * s + t * std::sin(tau * p + 1.6f * std::sin(tau * p)); return true; }
        case 23: {                                                   // Bit Stairs: a sine in ever fewer steps
            const float n = 24.0f - 22.0f * t; y = std::floor(std::sin(tau * p) * n * 0.5f + 0.5f) / (n * 0.5f); return true; }
        case 24: {                                                   // Phase Bend: a sine read with a bent phase
            const float k = 0.5f - 0.47f * t; const float q = p < k ? 0.5f * p / k : 0.5f + 0.5f * (p - k) / (1 - k);
            y = -std::cos(tau * q); return true; }
        case 25: {                                                   // Window Sync: a fast sine inside one window
            const float r = 1.0f + 9.0f * t; y = std::sin(tau * p * r) * (1.0f - p); return true; }
        default: return false;
        }
    }

    // Spectral tables: amplitude of harmonic h (1..64) at position t; sign gives the phase.
    static float spec(int table, int hi, float t) {
        const float h = float(hi);
        const float saw = 1.0f / h;
        const float odd = (hi & 1) ? 1.0f : 0.0f;
        switch (table) {
        case 0: {                                                    // Glass Bell: a few bright partials that climb
            float a = hi == 1 ? 0.8f : 0.0f;
            static const int base[5] = {3, 5, 9, 14, 21};
            for (int k = 0; k < 5; k++) a += bump(h, base[k] * (1.0f + 1.6f * t), 0.55f) * (0.75f - 0.1f * k);
            return a; }
        case 1: return saw * (0.15f + 1.6f * bump(h, 3 + 5 * t, 1.6f) + 1.2f * bump(h, 20 - 12 * t, 2.2f));   // Vowel Arc
        case 4: {                                                    // Organ Stops: drawbars pulled in turn
            static const int bar[9] = {1, 2, 3, 4, 6, 8, 10, 12, 16};
            float a = 0;
            for (int k = 0; k < 9; k++) if (bar[k] == hi) a = k == 0 ? 1.0f : std::fmax(0.0f, 1.0f - std::fabs(t * 8.0f - float(k)) * 0.45f);
            return a; }
        case 5: return saw * (odd + (1 - odd) * t) * (0.4f + bump(h, 6 + 8 * t, 4.0f) * 1.4f);               // Reed
        case 6: return odd * saw * saw * (1.0f + 8.0f * bump(h, 3 + 16 * t, 1.4f));                          // Hollow Pipe
        case 7: return saw * (h <= 1 + 63 * t * t ? 1.0f : 0.02f);                                           // Saw Bloom
        case 9: return saw * (bump(h, 2 + 4 * t, 1.0f) * 2 + bump(h, 7 + 3 * t, 1.5f) * 1.5f + 0.05f);       // Formant Low
        case 10: return saw * (bump(h, 8 + 12 * t, 1.8f) * 2 + bump(h, 24 + 14 * t, 3.0f) * 2.5f + 0.08f);   // Formant High
        case 11: return saw * (0.1f + 2.2f * bump(h, 2 + 9 * hash(11, int(t * 9)), 1.0f) + 2.0f * bump(h, 11 + 25 * hash(12, int(t * 9)), 2.0f));  // Robot Talk
        case 12: return (hi == 1 ? 1.0f : 0.0f) + bump(h, 4 + 3 * t, 0.7f) * 0.5f * (1 - t * 0.5f) + bump(h, 13 + 10 * t, 1.0f) * 0.35f;          // Tine
        case 13: return (hi == 1 ? 1.0f : hi == 4 ? 0.7f - 0.6f * t : hi == 10 ? 0.5f * (1 - t) : hi == 3 ? 0.6f * t : hi == 9 ? 0.4f * t : 0.0f);  // Mallet
        case 14: return saw * (0.5f + hash(hi, 14)) * (hi < 4 ? 1.0f : bump(h, 6 + 20 * t, 6.0f) + 0.1f) * (hash(hi, 15) < 0.5f ? -1.0f : 1.0f);    // Choir Haze
        case 15: return saw * (1.0f / (1.0f + std::pow(h / (3.0f + 30.0f * t), 4.0f))) * (1.0f + 0.8f * bump(h, 3 + 18 * t, 2.0f));                  // Brass Edge
        case 16: return saw * 0.5f + 0.9f * bump(h, 1 + 30 * t, 0.9f);                                       // Resonant Peak
        case 17: { const float n = 2 + 12 * t; return saw * std::fabs(std::cos(3.14159265f * h / n)); }      // Comb Teeth
        case 18: return odd * std::pow(h, -1.0f + 0.5f * t) * (0.3f + 0.7f * std::fabs(std::sin(h * (0.2f + 0.8f * t))));  // Odd Stack
        case 19: { float a = 0; for (int k = 0, m = 1; k < 7; k++, m *= 2) if (m == hi) a = std::fmax(0.05f, 1.0f - std::fabs(t * 6.0f - float(k)) * 0.5f); return a; }  // Octave Ladder
        case 20: { float a = 0; if (hi == 2 || hi == 3) a = 1; else if (hi % 3 == 0 || hi % 2 == 0) a = 2.5f * saw * (h < 3 + 45 * t ? 1.0f : 0.05f); return a; }     // Fifths
        case 21: return (hash(hi, 21) > 0.72f ? 1.0f : 0.02f) * bump(h, 4 + 34 * t, 9.0f) + (hi == 1 ? 0.5f : 0.0f);                                  // Metal Plate
        case 22: return (hash(hi, 22 + int(t * 15)) - 0.5f) * 2.0f * std::pow(h, -0.55f + 0.3f * t);          // Noise Grit
        case 26: return saw * (hi == 1 ? 1.0f : std::fmax(0.0f, 1.0f - (h - 1) / (60.0f * (1 - t) + 2.0f)));   // Pluck Decay (bright to dull)
        case 27: return (hi > 2 ? std::pow(h, -0.3f) * bump(h, 14 + 30 * t, 8.0f) : 0.15f);                    // Thin Wire
        case 28: return hi == 1 ? 1.0f : hi == 2 ? 0.5f * t : hi == 3 ? 0.3f * t * t : hi < 9 ? 0.12f * t * saw * 3 : 0.0f;   // Deep Sub
        case 29: return saw * (0.08f + std::pow(std::fabs(std::sin(h * 0.37f + 7.0f * t)), 8.0f) * 2.0f);      // Spectral Walk
        case 30: return saw * 0.25f + bump(h, 2 + 14 * t, 0.8f) * 0.7f + bump(h, 40 - 24 * t, 1.2f) * 0.5f;    // Double Peak
        case 31: { const bool prime = hi == 1 || hi == 2 || hi == 3 || hi == 5 || hi == 7 || hi == 11 || hi == 13 || hi == 17 || hi == 19 || hi == 23 ||
                                      hi == 29 || hi == 31 || hi == 37 || hi == 41 || hi == 43 || hi == 47 || hi == 53 || hi == 59 || hi == 61;
                   return prime ? std::pow(h, -0.9f + 0.6f * t) : 0.0f; }                                      // Crystal
        default: return saw;
        }
    }

    void build() {
        waveSize = 0;
        for (int m = 0; m < kMips; m++) { mipAt[m] = waveSize; waveSize += kMipLen[m]; }
        data.assign(size_t(kNumTables) * kWaves * size_t(waveSize), 0);
        std::vector<float> sine(256);
        for (int i = 0; i < 256; i++) sine[size_t(i)] = std::sin(6.2831853f * i / 256.0f);
        std::vector<float> tmp(size_t(kWaves) * size_t(waveSize));
        for (int tb = 0; tb < kNumTables; tb++) {
            float peak = 1e-6f;
            for (int w = 0; w < kWaves; w++) {
                const float t = float(w) / float(kWaves - 1);
                float a[kHarm + 1] = {0}, b[kHarm + 1] = {0};         // sine and cosine parts
                float y;
                if (shape(tb, t, 0.0f, y)) {
                    float cyc[1024];
                    for (int i = 0; i < 1024; i++) shape(tb, t, (i + 0.5f) / 1024.0f, cyc[i]);
                    for (int h = 1; h <= kHarm; h++) {
                        float s = 0, c = 0;
                        const float step = 6.2831853f * h / 1024.0f;
                        const float cr = std::cos(step), sr = std::sin(step);
                        float cv = std::cos(step * 0.5f), sv = std::sin(step * 0.5f);
                        for (int i = 0; i < 1024; i++) {
                            s += cyc[i] * sv; c += cyc[i] * cv;
                            const float n = cv * cr - sv * sr; sv = sv * cr + cv * sr; cv = n;
                        }
                        a[h] = s / 512.0f; b[h] = c / 512.0f;
                    }
                } else {
                    for (int h = 1; h <= kHarm; h++) a[h] = spec(tb, h, t);
                }
                float power = 0;
                for (int h = 1; h <= kHarm; h++) power += a[h] * a[h] + b[h] * b[h];
                const float norm = 0.5f / std::sqrt(power * 0.5f + 1e-9f);       // every wave at the same RMS
                float* out = tmp.data() + size_t(w) * size_t(waveSize);
                // harmonics are added once, lowest first; each band limited copy is a snapshot on the way up
                float v[256] = {0};
                int h = 1;
                for (int m = kMips - 1; m >= 0; m--) {
                    for (; h <= kMipHarm[m]; h++) {
                        const float ah = a[h] * norm, bh = b[h] * norm;
                        if (ah == 0.0f && bh == 0.0f) continue;
                        for (int i = 0; i < 256; i++) {
                            const int ph = (h * i) & 255;
                            v[i] += ah * sine[size_t(ph)] + bh * sine[size_t((ph + 64) & 255)];
                        }
                    }
                    const int len = kMipLen[m], mul = 256 / len;
                    for (int i = 0; i < len; i++) {
                        out[mipAt[m] + i] = v[i * mul];
                        peak = std::fmax(peak, std::fabs(v[i * mul]));
                    }
                }
            }
            scale[tb] = peak / 32767.0f;
            const float q = 32767.0f / peak;
            int16_t* dst = data.data() + size_t(tb) * kWaves * size_t(waveSize);
            for (size_t i = 0; i < tmp.size(); i++) dst[i] = int16_t(std::lround(tmp[i] * q));
        }
    }
};

// built once per process: every instance reads the same waves
inline const Tables& sharedTables() {
    static const Tables t = [] { Tables x; x.build(); return x; }();
    return t;
}

}  // namespace vz
