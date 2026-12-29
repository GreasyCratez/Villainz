// Villainz engine probe: the real plugin class with no host.   build/probe core | programs K N [--wav] | speed | show
// Prints a measured number for every claim in docs/ACCURACY.md and fails when a check does not hold.
#define _USE_MATH_DEFINES
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <complex>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <set>
#include <string>
#include <vector>
#define GC_PLUGIN_ENTRY(X)
#define private public
#include "../src/Villainz.cpp"
#undef private
using E = mpc::MidiEvent;

static int fails = 0;
static void check(bool ok, const char* label) { if (!ok) { std::printf("FAIL %s\n", label); fails++; } }
#define CHECK(cond, ...) do { if (!(cond)) { std::printf("FAIL "); std::printf(__VA_ARGS__); std::printf("\n"); fails++; } } while (0)

#ifdef _WIN32
#include <windows.h>
static double cycleNow() { ULONG64 c = 0; QueryThreadCycleTime(GetCurrentThread(), &c); return double(c); }
static double cpuSeconds() {
    static const double hz = [] {
        double best = 0;
        for (int r = 0; r < 200; r++) {
            const auto t = std::chrono::steady_clock::now(); const double c = cycleNow(); double s = 0;
            while ((s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count()) < 0.001) {}
            best = std::max(best, (cycleNow() - c) / s);
        }
        return best;
    }();
    return cycleNow() / hz;
}
#else
static double cpuSeconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
#endif

// ---- a host ------------------------------------------------------------------------------------------------------
static int reports = 0, reportsMax = 0, reportsBlock = 0;
static VstIntPtr host(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void*, float) {
    if (op == audioMasterAutomate) { reports++; reportsBlock++; }
    return 0;
}
static AEffect fakeEffect;
static std::unique_ptr<Villainz> K;
static float Lb[512], Rb[512], *outp[] = {Lb, Rb};
static double rate = 44100, spent = 0, bpm = 120, ppq = 0;
static bool playing = false, record = false;
static std::vector<float> tape, tapeR;

static void block(int n, std::initializer_list<E> events = {}) {
    mpc::ProcessContext c;
    c.outputs = outp; c.numOutputs = 2; c.numFrames = n;
    c.midi = events.begin(); c.numMidiEvents = int(events.size());
    c.sampleRate = rate;
    c.transport.valid = true; c.transport.tempoValid = true; c.transport.bpm = bpm;
    c.transport.playing = playing; c.transport.ppqValid = playing; c.transport.ppqPos = ppq;
    reportsBlock = 0;
    const double t0 = cpuSeconds();
    { mpc::ScopedDenormalsOff off; K->process(c); }
    spent += cpuSeconds() - t0;
    reportsMax = std::max(reportsMax, reportsBlock);
    if (playing) ppq += n * bpm / (60.0 * rate);
    for (int j = 0; j < n; j++) {
        if (!(std::isfinite(Lb[j]) && std::isfinite(Rb[j]))) { check(false, "finite"); std::exit(1); }
        if (record) { tape.push_back(Lb[j]); tapeR.push_back(Rb[j]); }
    }
}
static void run(double seconds, int bs = 256) { for (long left = long(seconds * rate); left > 0; left -= bs) block(int(std::min<long>(bs, left))); }
static void setp(int id, float v) { K->set(id, v); }
static void on(int n, int v = 100) { block(32, {E::noteOn(0, n, v)}); }
static void off(int n) { block(32, {E::noteOff(0, n)}); }
static void fresh() {
    K.reset(new Villainz());
    K->host_ = host; K->effect_ = &fakeEffect;
    K->prepare(rate, 512);
    playing = false; ppq = 0; bpm = 120; record = false; tape.clear(); tapeR.clear();
    for (int j = 0; j < kSound; j++) K->set(j, descriptor(j).def);
}
// a plain patch: one sine oscillator into an open path, instant envelope
static void plain(int shape = 4) {
    fresh();
    setp(k_volume, 80); setp(k_o1shape, float(shape)); setp(k_o1level, 127); setp(k_o1bal, -64); setp(k_o2shape, 0); setp(k_o3shape, 0);
    setp(k_f1type, 0); setp(k_f2type, 0); setp(k_ampvel, 0);
    setp(k_aea, 0); setp(k_aed, 0); setp(k_aeal, 127); setp(k_aes, 127); setp(k_aer, 0);
    for (int m = 0; m < 16; m++) setp(k_m1src + m * 3, 0);
}
static void hold(std::initializer_list<int> notes, double secs, double settle = 0.2) {
    for (int n : notes) on(n);
    run(settle);
    record = true; tape.clear(); tapeR.clear(); run(secs); record = false;
}

// ---- measuring ---------------------------------------------------------------------------------------------------
static double rms(const std::vector<float>& v, size_t a = 0, size_t n = size_t(-1)) {
    double s = 0; size_t c = 0; for (size_t i = a; i < v.size() && c < n; i++, c++) s += double(v[i]) * v[i]; return std::sqrt(s / std::max<size_t>(1, c));
}
static void fft(std::vector<std::complex<double>>& a) {
    const size_t n = a.size();
    for (size_t i = 1, j = 0; i < n; i++) { size_t bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) std::swap(a[i], a[j]); }
    for (size_t len = 2; len <= n; len <<= 1) {
        const std::complex<double> w = std::polar(1.0, -2 * M_PI / double(len));
        for (size_t i = 0; i < n; i += len) { std::complex<double> u = 1; for (size_t k = 0; k < len / 2; k++) { auto x = a[i + k], y = a[i + k + len / 2] * u; a[i + k] = x + y; a[i + k + len / 2] = x - y; u *= w; } }
    }
}
static std::vector<double> spectrum(const std::vector<float>& v, size_t at = 0, size_t n = 32768) {
    std::vector<std::complex<double>> a(n);
    for (size_t i = 0; i < n && at + i < v.size(); i++) {
        const double p = 2 * M_PI * i / double(n);                                  // Blackman-Harris
        a[i] = v[at + i] * (0.35875 - 0.48829 * std::cos(p) + 0.14128 * std::cos(2 * p) - 0.01168 * std::cos(3 * p));
    }
    fft(a);
    std::vector<double> m(n / 2);
    for (size_t i = 0; i < n / 2; i++) m[i] = std::abs(a[i]);
    return m;
}
static double amplitude(const std::vector<float>& v, double f) {
    double re = 0, im = 0, w = 0; const size_t n = v.size();
    for (size_t i = 0; i < n; i++) { const double h = 0.5 - 0.5 * std::cos(2 * M_PI * i / (n - 1)); w += h; const double p = 2 * M_PI * f * i / rate; re += h * v[i] * std::cos(p); im += h * v[i] * std::sin(p); }
    return 2 * std::sqrt(re * re + im * im) / w;
}
// pitch by autocorrelation near an expected frequency
static double pitchNear(const std::vector<float>& v, double expect) {
    // best lag near one period, then near 4, 16, 64 ... periods, each refined by a parabola
    const double P = rate / expect;
    auto ac = [&](int lag) { double s = 0; for (size_t i = 0; i < 8000 && i + lag < v.size(); i++) s += double(v[i]) * v[i + lag]; return s; };
    double period = P;
    int k = 1;
    for (;;) {
        const int lo = std::max(2, int(k * period - (k == 1 ? 0.07 * P : period * 0.3))), hi = int(k * period + (k == 1 ? 0.07 * P : period * 0.3)) + 1;
        int best = lo; double bv = -1e30;
        for (int l = lo; l <= hi; l++) { const double s = ac(l); if (s > bv) { bv = s; best = l; } }
        const double y0 = ac(best - 1), y1 = ac(best), y2 = ac(best + 1), den = y0 - 2 * y1 + y2;
        period = (best + (den < 0 ? 0.5 * (y0 - y2) / den : 0.0)) / k;
        if (k * period * 4 > 6000 || k >= 64) break;
        k *= 4;
    }
    return rate / period;
}
static double cents(double f, double want) { return 1200 * std::log2(f / want); }
static void wavFile(const std::string& path) {
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return;
    const uint32_t n = uint32_t(tape.size()), bytes = n * 4, sr = uint32_t(rate);
    auto u32 = [&](uint32_t x) { std::fwrite(&x, 4, 1, f); }; auto u16 = [&](uint16_t x) { std::fwrite(&x, 2, 1, f); };
    std::fwrite("RIFF", 1, 4, f); u32(36 + bytes); std::fwrite("WAVEfmt ", 1, 8, f); u32(16); u16(1); u16(2); u32(sr); u32(sr * 4); u16(4); u16(16);
    std::fwrite("data", 1, 4, f); u32(bytes);
    for (uint32_t i = 0; i < n; i++) { u16(uint16_t(int16_t(clampf(tape[i], -1, 1) * 32767))); u16(uint16_t(int16_t(clampf(tapeR[i], -1, 1) * 32767))); }
    std::fclose(f);
}

// ---- parts -------------------------------------------------------------------------------------------------------
static void pitches() {
    plain(); hold({69}, 0.5);
    const double f = pitchNear(tape, 440);
    std::printf("pitch: note 69 at 8' = %.3f Hz (%.2f cent)\n", f, cents(f, 440));
    CHECK(std::fabs(cents(f, 440)) < 1, "A3 = 440");
    for (int oct : {0, 2, 6}) { plain(); setp(k_o1oct, float(oct)); hold({69}, 0.5); const double w = 440.0 * std::pow(2.0, oct - 4); const double g = pitchNear(tape, w);
        CHECK(std::fabs(cents(g, w)) < 2, "octave %d: %.2f", oct, g); }
    plain(); setp(k_o1detune, 63); hold({69}, 1.0);
    const double d = cents(pitchNear(tape, 442), 440);
    std::printf("detune +63 = %.1f cent (63/128 semitone = 49.2)\n", d); CHECK(std::fabs(d - 49.2) < 1.5, "detune");
    plain(); setp(k_o1ktrk, 0); hold({69}, 0.5);
    std::printf("keytrack 0%%: note 69 sounds %.1f Hz (note 64 = 329.6)\n", pitchNear(tape, 329.6)); CHECK(std::fabs(cents(pitchNear(tape, 329.6), 329.63)) < 2, "ktrk 0");
}

static void aliasing() {
    // energy outside the harmonics of the note, at C7 (2093 Hz), relative to all of it
    auto ratio = [&](void) {
        const double f0 = 440.0 * std::pow(2.0, (96 - 69) / 12.0);
        const auto m = spectrum(tape, 0, 32768);
        double all = 0, bad = 0;
        for (size_t i = 4; i < m.size(); i++) {
            const double f = i * rate / 32768.0; const double k = std::floor(f / f0 + 0.5);
            const double e = m[i] * m[i]; all += e;
            if (k < 1 || std::fabs(f - k * f0) > 7 * rate / 32768.0) bad += e;
        }
        return 10 * std::log10(bad / (all + 1e-30) + 1e-20);
    };
    double worst = -200; int wt = 0, wp = 0;
    for (int t = 0; t < kTables; t++)
        for (int pw : {0, 64, 127}) {
            plain(5 + t); setp(k_o1pw, float(pw)); setp(k_o1pwm, 0); hold({96}, 0.8, 0.05);
            if (rms(tape) < 0.005) continue;
            const double r = ratio(); if (r > worst) { worst = r; wt = t; wp = pw; }
        }
    std::printf("aliasing at C7, 32 tables x 3 positions: worst %.1f dB (table %d '%s', position knob %d)\n", worst, wt, K->param(k_o1shape).display(float(5 + wt)).c_str(), wp);
    CHECK(worst < -40, "table aliasing %.1f", worst);
    const char* names[3] = {"pulse", "saw", "triangle"};
    for (int s = 1; s <= 3; s++) {
        plain(s); setp(k_o1pw, 127); setp(k_o1pwm, 0); hold({96}, 0.8, 0.05);
        const double r = ratio(); std::printf("aliasing at C7, %s: %.1f dB\n", names[s - 1], r); CHECK(r < -28, "%s aliasing", names[s - 1]);
    }
}

static void positionSmooth() {
    // the biggest sample step while the position sweeps must not beat the biggest step of the still waves
    double worst = 0; int wt = 0;
    for (int t = 0; t < kTables; t++) {
        double still = 0, sweep = 0;
        plain(5 + t); setp(k_o1pwm, 0); on(48);
        for (int pw = 0; pw <= 128; pw += 2) {      // every one of the 64 waves
            setp(k_o1pw, float(std::min(pw, 127))); record = false; run(0.02); record = true; tape.clear(); run(0.03); record = false;
            for (size_t i = 1; i < tape.size(); i++) still = std::max(still, double(std::fabs(tape[i] - tape[i - 1])));
        }
        plain(5 + t); setp(k_o1pw, 0); setp(k_o1pwm, 0); on(48); run(0.02); record = true; tape.clear();
        for (int s = 0; s <= 127 * 4; s++) { setp(k_o1pw, std::floor(s / 4.0f)); block(64); }
        for (size_t i = 1; i < tape.size(); i++) sweep = std::max(sweep, double(std::fabs(tape[i] - tape[i - 1])));
        const double q = sweep / still; if (q > worst) { worst = q; wt = t; }
    }
    std::printf("position sweep: biggest sample step %.3f x the still waves' (table %d)\n", worst, wt);
    CHECK(worst < 1.25, "position sweep clicks");
}

// magnitude of a filter at f, from its impulse response
static double filterGain(int type, float cut, float res, double f) {
    static Engine e; e.sr = float(rate);
    Filter z; std::vector<float> comb(kCombLen, 0.0f); z.comb = comb.data();
    float ob[3][kTick] = {{0}}, nb[kTick] = {0}, mods[12] = {0};
    std::complex<double> h = 0; const int ticks = 1500;
    for (int k = 0; k < ticks; k++) {
        float in[kTick] = {0}, out[kTick];
        if (k == 1) in[0] = 0.01f;
        e.filter(z, type, in, out, cut, res, 0, 0, 0, 0, ob, nb, mods);
        for (int i = 0; i < kTick; i++) h += double(out[i]) * std::polar(1.0, -2 * M_PI * f * (k * kTick + i) / rate);
    }
    return std::abs(h) / 0.01;
}
static void filters() {
    const float cut = 76; const double fc = 880;
    auto db = [](double x) { return 20 * std::log10(x + 1e-12); };
    const char* n[12] = {"Bypass", "LP 24", "LP 12", "BP 24", "BP 12", "HP 24", "HP 12", "Notch 24", "Notch 12", "Comb +", "Comb -", "Wave LP"};
    for (int t : {1, 2, 5, 6, 3, 4, 11}) {
        const bool hp = t == 5 || t == 6;
        const double a = hp ? fc / 4 : fc * 4, b = hp ? fc / 8 : fc * 8;
        const double slope = db(filterGain(t, cut, 0, b)) - db(filterGain(t, cut, 0, a));
        const double pass = db(filterGain(t, cut, 0, t == 3 || t == 4 ? fc : hp ? fc * 8 : fc / 8));
        const double peak = db(filterGain(t, cut, 100.0f / 127, fc)) - db(filterGain(t, cut, 0, t == 3 || t == 4 ? fc : hp ? fc * 8 : fc / 8));
        std::printf("filter %-8s slope %.1f dB/oct, pass %.1f dB, peak at resonance 100: %+.1f dB\n", n[t], slope, pass, peak);
        const double want = t == 1 || t == 5 || t == 11 ? -24 : t == 3 ? -12 : t == 4 ? -6 : -12;
        CHECK(std::fabs(slope - want) < 3.5, "%s slope %.1f", n[t], slope);
        if (t != 3) CHECK(peak > 6, "%s resonance %.1f", n[t], peak);
    }
    for (int t : {7, 8}) { const double dip = db(filterGain(t, cut, 0, fc)), lo = db(filterGain(t, cut, 0, fc / 8));
        std::printf("filter %-8s dip at cutoff %.1f dB (pass %.1f)\n", n[t], dip, lo); CHECK(dip < -30, "notch"); }
    // self oscillation: at cutoff 64 the filter sings 440 Hz
    for (int t : {2, 1, 11}) {
        plain(); setp(k_o1level, 0); setp(k_noiselev, 2); setp(k_f1type, float(t)); setp(k_f1cut, 64); setp(k_f1res, 127); setp(k_f1ktrk, 0); setp(k_f1env, 0);
        hold({60}, 0.8, 1.5);
        const double f = pitchNear(tape, 440);
        std::printf("self oscillation %s, cutoff 64: %.1f Hz, rms %.3f\n", n[t], f, rms(tape));
        CHECK(rms(tape) > 0.02 && std::fabs(cents(f, 440)) < 40, "self osc %s", n[t]);
    }
}

static void combPitch() {
    for (int type : {9, 10}) {
        double worst = 0;
        for (int note : {40, 52, 64, 76, 88, 100}) {
            const float cut = (type == 9 ? 47.0f : 59.0f) + float(note - 64);
            static Engine e; e.sr = float(rate);
            Filter z; std::vector<float> comb(kCombLen, 0.0f); z.comb = comb.data();
            float ob[3][kTick] = {{0}}, nb[kTick] = {0}, mods[12] = {0};
            std::vector<float> y; uint32_t seed = 3;
            for (int k = 0; k < 1500; k++) {
                float in[kTick] = {0}, out[kTick];
                if (k == 1) for (int i = 0; i < kTick; i++) { seed = seed * 1664525u + 1013904223u; in[i] = float(int32_t(seed)) * 1e-10f; }
                e.filter(z, type, in, out, cut, 110.0f / 127, 0, 0, 0, 0, ob, nb, mods);
                if (k > 2) y.insert(y.end(), out, out + kTick);
            }
            const double want = 440 * std::pow(2.0, (note - 69) / 12.0);
            const double c = cents(pitchNear(y, want), want);
            worst = std::max(worst, std::fabs(c));
        }
        std::printf("comb %c: cutoff %d follows the key at 100%%; worst pitch error %.1f cent over notes 40..100\n", type == 9 ? '+' : '-', type == 9 ? 47 : 59, worst);
        CHECK(worst < 8, "comb pitch");
    }
}

static void oscExtras() {
    // FM: sine carrier 440, sine modulator a fifth up
    plain(); setp(k_o2shape, 4); setp(k_o2level, 0); setp(k_o2semi, 7); hold({69}, 0.6);
    const double mod = 440 * std::pow(2.0, 7 / 12.0);
    const double s0 = amplitude(tape, 440 + mod), c0 = amplitude(tape, 440);
    setp(k_o1fmsrc, 2); setp(k_o1fm, 60); run(0.1); record = true; tape.clear(); run(0.6); record = false;
    const double s1 = amplitude(tape, 440 + mod);
    std::printf("FM from osc 2: sideband f+fm %.4f off -> %.4f on (carrier %.4f)\n", s0, s1, c0);
    CHECK(s1 > 0.1 * c0 && s0 < 0.01 * c0, "FM");
    // sync: osc 2 a fifth above osc 3, the period follows osc 3
    plain(); setp(k_o1level, 0); setp(k_o1shape, 0); setp(k_o2shape, 2); setp(k_o2level, 127); setp(k_o2semi, 7); setp(k_o2bal, -64); setp(k_o3shape, 2); setp(k_o3level, 0);
    hold({57}, 0.6);
    const double a0 = amplitude(tape, 220), h0 = amplitude(tape, 220 * std::pow(2.0, 7 / 12.0));
    setp(k_sync, 1); run(0.1); record = true; tape.clear(); run(0.6); record = false;
    const double a1 = amplitude(tape, 220);
    std::printf("sync osc 2 -> 3: at osc 3's 220 Hz %.4f off -> %.4f on (osc 2 alone %.4f); pitch now %.2f Hz\n", a0, a1, h0, pitchNear(tape, 220));
    CHECK(a1 > 0.05 && a0 < 0.005 && std::fabs(cents(pitchNear(tape, 220), 220)) < 3, "sync");
    // ring and noise
    plain(); setp(k_o1level, 0); setp(k_o2shape, 4); setp(k_o2level, 0); setp(k_o2semi, 7); setp(k_ringlev, 127); setp(k_ringbal, -64); hold({69}, 0.6);
    std::printf("ring mod 440 x %.0f: sum %.3f difference %.3f, carrier %.5f\n", mod, amplitude(tape, 440 + mod), amplitude(tape, mod - 440), amplitude(tape, 440));
    CHECK(amplitude(tape, mod - 440) > 0.05 && amplitude(tape, 440) < 0.003, "ring");
}

static void envelopes() {
    const float dt = 32.0f / 44100.0f;
    const float a = 64, d = 64, r = 64;
    const double T = envSeconds(64);
    auto timeTo = [&](Env& e, int mode, auto stop) { int k = 0; while (k < 100000 && !stop(e)) { e.tick(mode, a, 0.9f, d, 0.4f, d, 0.7f, r, dt); k++; } return k * double(dt); };
    Env e; e.gate(true);
    const double ta = timeTo(e, 0, [](Env& x) { return x.stage != Env::Attack; });
    const double td = timeTo(e, 0, [](Env& x) { return x.stage == Env::Hold; });
    e.gate(false); const double tr = timeTo(e, 0, [](Env& x) { return x.x < 0.0004f * 1.1f || x.stage == Env::Idle; });
    std::printf("envelope knob 64 = %.0f ms: attack %.0f, decay to 2%% %.0f, release to silence %.0f ms; knob 0 = %.1f ms, 127 = %.1f s\n",
                T * 1000, ta * 1000, td * 1000, tr * 1000, envSeconds(0) * 1000, envSeconds(127));
    CHECK(std::fabs(ta / T - 1) < 0.1 && td / T > 0.5 && td / T < 1.2, "envelope times");
    { Env x; x.gate(true); for (int k = 0; k < 4000; k++) x.tick(1, 20, 1.0f, 20, 0.3f, 20, 0.7f, 20, dt); std::printf("ADS1DS2R holds at S2: %.3f (S1 0.3, S2 0.7)\n", x.x); CHECK(std::fabs(x.x - 0.7f) < 0.01f, "ADS1DS2R"); }
    { Env x; x.gate(true); for (int k = 0; k < 6000; k++) x.tick(2, 20, 1.0f, 40, 0.3f, 0, 0, 40, dt); std::printf("one shot ends by itself: stage %d, level %.4f\n", x.stage, x.x); CHECK(x.stage == Env::Idle, "one shot"); }
    for (int mode : {3, 4}) {
        Env x; x.gate(true); int turns = 0; float prev = 0; bool up = true;
        for (int k = 0; k < 20000; k++) { const float v = x.tick(mode, 30, 1.0f, 30, 0.3f, 30, 0.7f, 30, dt); if (up && v < prev - 1e-4f) { turns++; up = false; } else if (!up && v > prev + 1e-4f) up = true; prev = v; }
        std::printf("%s: %d peaks in %.1f s held\n", mode == 3 ? "Loop S1S2" : "Loop All", turns, 20000 * dt);
        CHECK(turns > 3, "loop mode %d", mode);
    }
}

static void routing() {
    auto level = [&](int routing) {
        plain(2); setp(k_f1type, 2); setp(k_f1cut, 40); setp(k_f1res, 0); setp(k_f1env, 0); setp(k_f1ktrk, 0);
        setp(k_f2type, 6); setp(k_f2cut, 100); setp(k_f2res, 0); setp(k_f2env, 0); setp(k_routing, float(routing));
        hold({45}, 0.5); return rms(tape);
    };
    const double par = level(0), ser = level(1);
    std::printf("saw, all into filter 1 (LP 40), filter 2 HP 100: parallel rms %.4f, serial %.4f (%.1f dB)\n", par, ser, 20 * std::log10(ser / par));
    CHECK(ser < par * 0.2, "serial feeds filter 2");
    plain(2); setp(k_o1bal, 63); setp(k_f2type, 2); setp(k_f2cut, 40); hold({45}, 0.3); const double b = rms(tape);
    plain(2); setp(k_o1bal, 63); hold({45}, 0.3); const double c = rms(tape);
    CHECK(b < c * 0.8, "balance sends the oscillator to filter 2");
}

static void arpTiming() {
    plain(2); setp(k_arpmode, 1); setp(k_arpclock, 5); setp(k_arplen, 3); playing = true; ppq = 0;
    block(32, {E::noteOn(0, 60, 100), E::noteOn(0, 64, 100), E::noteOn(0, 67, 100)});
    std::vector<double> at; long long seen = 0;
    auto sweep = [&](double secs, std::vector<int>* notes) {
        for (long k = 0; k < long(secs * rate / 32); k++) {
            const double before = ppq; block(32);
            if (K->arp.stepsFired != seen) { seen = K->arp.stepsFired; at.push_back(before); if (notes && K->arp.soundN) notes->push_back(K->arp.sounding[0]); }
        }
    };
    std::vector<int> first;
    sweep(2.0, &first);
    double worst = 0; for (size_t i = 1; i < at.size(); i++) worst = std::max(worst, std::fabs(at[i] / 0.25 - std::floor(at[i] / 0.25 + 0.5)) * 0.25);
    std::printf("arp 1/16 on the song: %zu steps in 2 s at 120 bpm, worst distance from the grid %.2f ms\n", at.size(), worst * 500);
    CHECK(at.size() >= 15 && worst * 500 < 2.0, "arp grid");
    CHECK(first.size() > 6 && first[1] == 64 && first[2] == 67 && first[3] == 60, "arp up order");
    std::vector<int> a, b; ppq = 16.0; sweep(1.0, &a); ppq = 16.0; sweep(1.0, &b);
    CHECK(a == b, "the same bar gives the same notes");
    std::printf("arp: bar at beat 16 played twice gives %s notes\n", a == b ? "the same" : "different");
    block(32, {E::noteOff(0, 60), E::noteOff(0, 64), E::noteOff(0, 67)}); run(1.0);
    CHECK(!K->engine.anyActive(), "no stuck arp notes");
    // transport stopped: own clock
    playing = false; seen = K->arp.stepsFired; const long long s0 = seen; on(60); run(2.0);
    std::printf("arp with the transport stopped: %lld steps in 2 s\n", K->arp.stepsFired - s0); CHECK(K->arp.stepsFired - s0 >= 15, "free arp");
    off(60); run(0.5); CHECK(!K->engine.anyActive(), "free arp stops");
    // hold keeps playing, All Notes Off ends it
    setp(k_arpmode, 3); on(60); off(60); run(0.5); CHECK(K->engine.anyActive() || K->arp.n == 1, "hold");
    block(32, {E::cc(0, 123, 0)}); run(0.5); CHECK(!K->engine.anyActive(), "all notes off");
    // one shot: one pass
    plain(2); setp(k_arpmode, 2); setp(k_arpclock, 5); setp(k_arpplen, 8); const long long s1 = K->arp.stepsFired; on(60); run(3.0);
    std::printf("arp one shot, pattern length 8: %lld steps\n", K->arp.stepsFired - s1); CHECK(K->arp.stepsFired - s1 == 8, "one shot");
    // every ready-made rhythm and the user steps make notes
    for (int p = 1; p <= 16; p++) { plain(2); setp(k_arpmode, 1); setp(k_arppat, float(p)); const long long s2 = K->arp.stepsFired; on(60); run(2.0); CHECK(K->arp.stepsFired - s2 >= 3, "pattern %d", p); }
}

static void voicesAndMidi() {
    plain(2); setp(k_aer, 30);
    for (int n = 0; n < 12; n++) on(40 + n);
    int used = 0; for (auto& v : K->engine.voice) used += v.used;
    CHECK(used == 8, "8 voices");
    for (int n = 0; n < 12; n++) off(40 + n);
    run(1.0); CHECK(!K->engine.anyActive(), "all released");
    for (int u = 1; u <= 5; u++) { plain(2); setp(k_unison, float(u)); setp(k_unidet, 40); on(60); used = 0; for (auto& v : K->engine.voice) used += v.used; CHECK(used == u + 1, "unison %d: %d", u + 1, used); }
    plain(2); setp(k_alloc, 1); on(60); on(67); used = 0; for (auto& v : K->engine.voice) used += v.used; CHECK(used == 1 && K->engine.voice[0].note == 67, "mono");
    off(67); CHECK(K->engine.voice[0].note == 60 && K->engine.voice[0].held, "mono returns to the held key");
    off(60); run(1.0); CHECK(!K->engine.anyActive(), "mono released");
    plain(2); block(32, {E::cc(0, 64, 127)}); on(60); off(60); run(0.3); CHECK(K->engine.anyActive(), "sustain holds"); block(32, {E::cc(0, 64, 0)}); run(1.0); CHECK(!K->engine.anyActive(), "sustain lets go");
    // glide
    plain(); setp(k_glide, 1); setp(k_gliderate, 70); setp(k_alloc, 1); on(57); run(0.2); off(57); run(0.2); on(69); run(0.01);
    const float p0 = K->engine.voice[0].pitch; run(1.5);
    std::printf("glide: 10 ms after the new key the pitch is %.1f, later %.1f (57 -> 69)\n", p0, K->engine.voice[0].pitch);
    CHECK(p0 < 66 && std::fabs(K->engine.voice[0].pitch - 69) < 0.05, "glide");
}

static void matrixAndLfo() {
    plain(); setp(k_m1src, 16); setp(k_m1amt, 32); setp(k_m1dst, D_Pitch); block(32, {E::cc(0, 1, 127)}); hold({57}, 0.5);
    const double c = cents(pitchNear(tape, 220 * std::pow(2.0, 1.0)), 220);
    std::printf("matrix: mod wheel full, amount +32, to Pitch = %+.0f cent (half of 24 semitones = 1200)\n", c);
    CHECK(std::fabs(c - 1200) < 5, "matrix pitch");
    std::printf("LFO: speed 122 = %.1f Hz, 0 = %.3f Hz; clocked 0 = %g bars, 127 = 1/%g\n", lfoHz(122), lfoHz(0), lfoBars(0), 1.0 / lfoBars(127));
    plain(); setp(k_m1src, 1); setp(k_m1amt, 8); setp(k_m1dst, D_Pitch); setp(k_l1speed, 80); setp(k_l1shape, 2); hold({57}, 0.5); CHECK(rms(tape) > 0.01, "lfo");
    // modifiers
    plain(); setp(k_md1a, 16); setp(k_md1b, 0); setp(k_md1c, 127); setp(k_md1op, 2); setp(k_m1src, 25); setp(k_m1amt, 32); setp(k_m1dst, D_Pitch); block(32, {E::cc(0, 1, 127)}); hold({57}, 0.5);
    CHECK(std::fabs(cents(pitchNear(tape, 440), 220) - 1200) < 5, "modifier: wheel x constant");
    // velocity
    plain(); setp(k_ampvel, 64); on(60, 127); run(0.2); record = true; run(0.2); record = false; const double loud = rms(tape);
    plain(); setp(k_ampvel, 64); on(60, 32); run(0.2); record = true; run(0.2); record = false;
    CHECK(rms(tape) < loud * 0.4, "velocity");
}

static void effects() {
    const char* n[9] = {"off", "Chorus", "Flanger", "Phaser", "Overdrive", "Triple FX", "Delay", "Clk Delay", "Reverb"};
    plain(2); on(60); run(0.05); off(60); run(1.0);
    for (int t = 1; t <= 8; t++) {
        const int slot = t > 5 ? 1 : 0;
        plain(2); setp(k_f1type, 2); setp(k_f1cut, 90); hold({60}, 0.6); const auto dry = tape;
        plain(2); setp(k_f1type, 2); setp(k_f1cut, 90); setp(slot ? k_x2type : k_x1type, float(t)); setp(slot ? k_x2mix : k_x1mix, 90); hold({60}, 0.6);
        double diff = 0; for (size_t i = 0; i < tape.size(); i++) diff += std::pow(double(tape[i] - dry[i]), 2);
        diff = std::sqrt(diff / tape.size()) / rms(dry);
        double pk = 0; for (float x : tape) pk = std::max(pk, double(std::fabs(x)));
        std::printf("effect %-10s changes the sound by %.2f (of the dry level), peak %.2f\n", n[t], diff, pk);
        CHECK(diff > 0.1 && pk < 0.99, "effect %d", t);
        off(60); run(30.0, 512); record = true; tape.clear(); run(0.2); record = false; CHECK(rms(tape) < 1e-3, "effect %d dies away: %g", t, rms(tape));
    }
    // delay time
    plain(2); setp(k_aer, 0); setp(k_x2type, 7); setp(k_x2mix, 64); setp(k_x2p1, 8.0f * 127 / 17); setp(k_x2p3, 0); setp(k_x2p5, 127); setp(k_x2p2, 64);
    run(1.0); record = true; tape.clear(); on(60); run(0.01); off(60); run(0.6); record = false;
    size_t first = 0; while (first < tape.size() && std::fabs(tape[first]) < 0.01f) first++;
    size_t echo = first + size_t(0.1 * rate); while (echo < tape.size() && std::fabs(tape[echo]) < 0.01f) echo++;
    std::printf("clocked delay 1/8 at 120 bpm: echo after %.1f ms (want 250)\n", (echo - first) * 1000.0 / rate);
    CHECK(std::fabs((echo - first) / rate - 0.25) < 0.01, "delay time");
}

static void rates() {
    double r[3], f[3]; const double rs[3] = {44100, 48000, 96000};
    for (int i = 0; i < 3; i++) {
        rate = rs[i]; plain(2); setp(k_f1type, 1); setp(k_f1cut, 80); setp(k_f1res, 60); hold({57}, 1.0);
        r[i] = rms(tape); f[i] = pitchNear(tape, 220);
    }
    rate = 44100;
    std::printf("44.1 / 48 / 96 kHz: rms %.4f %.4f %.4f, pitch %.2f %.2f %.2f Hz\n", r[0], r[1], r[2], f[0], f[1], f[2]);
    for (int i = 1; i < 3; i++) CHECK(std::fabs(20 * std::log10(r[i] / r[0])) < 1 && std::fabs(cents(f[i], f[0])) < 2, "rate %d", i);
}

static void blocksAndSilence() {
    auto take = [&](int bs) {
        plain(5); setp(k_o1pwmsrc, 1); setp(k_o1pwm, 40); setp(k_f1type, 1); setp(k_f1cut, 70); setp(k_x1type, 1); setp(k_x2type, 8); setp(k_noiselev, 20);
        record = true; block(1, {E::noteOn(0, 50, 100)});
        for (long left = 44100 - 1; left > 0; left -= bs) block(int(std::min<long>(bs, left)));
        record = false; return tape;
    };
    const auto a = take(1);
    for (int bs : {32, 100, 512}) { const auto b = take(bs); double d = 0; for (size_t i = 0; i < a.size(); i++) d = std::max(d, double(std::fabs(a[i] - b[i]))); std::printf("block size 1 vs %d: biggest difference %g\n", bs, d); CHECK(d < 1e-6, "block size %d", bs); }
    fresh(); K->setProgram(20); record = true; run(2.0); record = false;
    double pk = 0; for (float x : tape) pk = std::max(pk, double(std::fabs(x)));
    std::printf("silence in: peak %g\n", pk); CHECK(pk == 0, "silence");
}

static void panel() {
    fresh(); reports = 0; reportsMax = 0;
    run(1.9); CHECK(reports == 0, "quiet after a load: %d reports", reports);
    run(3.0); const int settled = reports; reports = 0; run(1.0);
    std::printf("display reports: %d in the first 5 s, %d a second at rest, at most %d in a block\n", settled, reports, reportsMax);
    CHECK(reports == 0, "still when nothing changes"); CHECK(reportsMax <= 8, "at most 8 a block");
    // a matrix knob writes its target; the target shows on the knob
    K->setNormalised(k_k1 + 4, 0.25f); block(256);
    CHECK(std::fabs(K->get(k_f1cut) - 32) <= 1, "knob 'Cutoff' writes filter 1 cutoff: %g", K->get(k_f1cut));
    setp(k_f1cut, 100); block(256); CHECK(std::fabs(K->getNormalised(k_k1 + 4) - 100.0f / 127) < 0.001, "the knob follows the target");
    setp(k_filsel, 1); block(256); CHECK(std::fabs(K->getNormalised(k_k1 + 4) - K->getNormalised(k_f2cut)) < 1e-5 && K->getInt(k_screen) == 2, "filter 2 and its screen");
    const float before = K->get(k_f1cut); K->setNormalised(k_k1 + 4, 0.5f); block(256); CHECK(K->get(k_f1cut) == before && std::fabs(K->get(k_f2cut) - 64) <= 1, "now it writes filter 2");
    setp(k_oscsel, 2); block(256); CHECK(std::fabs(K->getNormalised(k_k1) - K->getNormalised(k_o3shape)) < 1e-5, "oscillator 3 on the knobs");
    setp(k_modsel, 3); block(256); setp(k_mslot, 5); block(256); K->setNormalised(k_k1 + 10, 0.75f); block(256);
    CHECK(K->getNormalised(k_m5amt) > 0.7f, "matrix slot 5 amount from the knob");
    // knobs turned step by step move a choice (no snapping back under the hand)
    setp(k_oscsel, 0); setp(k_o1shape, 2); block(256);
    for (int s = 0; s < 40; s++) { K->setNormalised(k_k1, std::min(1.0f, K->getNormalised(k_k1) + 0.01f)); block(256); }
    CHECK(K->getInt(k_o1shape) > 10, "small turns add up: %d", K->getInt(k_o1shape));
    // the display knobs
    setp(k_screen, 2); setp(k_filsel, 0); block(256); setp(k_page, 4); block(256);
    CHECK(K->tgt[12] == k_f1drive && K->tgt[13] == k_f1curve, "screen page 4 of filter 1 is drive and curve (%d %d)", K->tgt[12], K->tgt[13]);
    std::printf("screen: '%s' %s, knobs '%s' '%s'\n", K->text(0).c_str(), K->text(1).c_str(), K->text(2).c_str(), K->text(3).c_str());
    // every parameter has a text
    for (int i = 0; i < kCount; i++) { std::string s; if (!K->formatValue(i, K->get(i), s)) s = K->param(i).display(K->get(i)); }
}

static void stress() {
    fresh(); uint32_t seed = 11; auto rnd = [&] { seed = seed * 1664525u + 1013904223u; return float(seed >> 8) / 16777216.0f; };
    double pk = 0;
    for (int it = 0; it < 400; it++) {
        for (int i = 0; i < kSound; i++) if (i != k_volume) K->setNormalised(i, rnd() < 0.04f ? (rnd() < 0.5f ? 0.0f : 1.0f) : rnd());
        playing = rnd() < 0.5f;
        const int n = 30 + int(rnd() * 60);
        record = true; tape.clear(); tapeR.clear();
        block(256, {E::noteOn(0, n, 1 + int(rnd() * 126)), E::noteOn(0, n + 7, 100), E::cc(0, 1, int(rnd() * 127))});
        K->engine.bend = rnd() * 2 - 1;
        run(0.1, 1 + int(rnd() * 511));
        block(64, {E::noteOff(0, n), E::noteOff(0, n + 7)});
        record = false;
        for (float x : tape) pk = std::max(pk, double(std::fabs(x)));
    }
    std::printf("random settings, 400 rounds: finite, peak %.3f\n", pk);
    CHECK(pk <= 0.981, "peak");
    fresh(); for (int i = 0; i < kSound; i++) K->setNormalised(i, 0.0f); K->setNormalised(k_volume, 1); on(60); run(0.5);
    for (int i = 0; i < kSound; i++) K->setNormalised(i, 1.0f); on(62); run(0.5);
}

// ---- programs, speed, show ---------------------------------------------------------------------------------------
static void programs(int part, int parts, bool wav) {
    FILE* out = std::fopen(("build/levels_" + std::to_string(part) + ".txt").c_str(), "w");
    fresh();
    const int total = K->numPrograms();
    for (int i = part; i < total; i += parts) {
        fresh(); K->setProgram(i); K->reset(); run(0.05);
        const std::string name = K->programName(i);
        const bool low = K->getInt(k_alloc) == 1 && K->getInt(k_o1oct) <= 3;
        const int root = low ? 36 : 52;
        record = true;
        if (K->getInt(k_arpmode)) playing = true;
        block(64, {E::noteOn(0, root, 100), E::noteOn(0, root + 7, 100), E::noteOn(0, root + 12, 100), E::noteOn(0, root + 16, 100)});
        run(3.0);
        const size_t onN = tape.size();
        block(64, {E::noteOff(0, root), E::noteOff(0, root + 7), E::noteOff(0, root + 12), E::noteOff(0, root + 16), E::cc(0, 123, 0)});
        run(17.0);
        double loud = 0, peak = 0; const size_t w = size_t(rate * 0.4);
        for (size_t a = 0; a + w <= onN; a += w / 4) loud = std::max(loud, rms(tape, a, w) * 0.5 + rms(tapeR, a, w) * 0.5);
        for (size_t j = 0; j < tape.size(); j++) peak = std::max(peak, double(std::max(std::fabs(tape[j]), std::fabs(tapeR[j]))));
        const double tail = rms(tape, tape.size() - size_t(rate), size_t(rate));
        const double db = 20 * std::log10(loud + 1e-9);
        std::fprintf(out, "%d %.2f %.3f %.6f %s\n", i, db, peak, tail, name.c_str());
        CHECK(loud > 0.003, "silent program %s", name.c_str());
        CHECK(tail < 0.004, "program %s still sounds 16 s after release (%.4f)", name.c_str(), tail);
        if (wav) {
            const char* demo = i == 1 ? "1_bass" : i == 11 ? "2_sync_lead" : i == 19 ? "3_pad" : i == 41 ? "4_bell" : i == 56 ? "5_arpeggio" : nullptr;
            if (demo) { tape.resize(size_t(6 * rate)); tapeR.resize(size_t(6 * rate)); wavFile(std::string("build/demos/") + demo + ".wav"); }
        }
        record = false;
    }
    std::fclose(out);
}
static void speed() {
    fresh();
    double worst = 0; std::string who;
    for (int i = 0; i < K->numPrograms(); i++) {
        double pc = 1e9;
        for (int r = 0; r < 2; r++) {
            fresh(); K->setProgram(i); K->reset(); spent = 0;
            for (int n = 0; n < 8; n++) block(32, {E::noteOn(0, 40 + n * 5, 100)});
            spent = 0; run(1.0); pc = std::min(pc, spent * 100.0);
        }
        if (pc > worst) { worst = pc; who = K->programName(i); }
    }
    std::printf("CPU, 8 voices held, one PC core: worst program '%s' %.2f %%\n", who.c_str(), worst);
    CHECK(worst < 3.0, "CPU");
}
static void show(int argc, char** argv) {                      // "show id=value ..." sets parameters first (for previews)
    K.reset(new Villainz()); K->host_ = host; K->effect_ = &fakeEffect; K->prepare(rate, 512); run(4.0);
    for (int a = 2; a < argc; a++) {
        const std::string s = argv[a]; const size_t eq = s.find('=');
        for (int i = 0; i < kCount; i++) if (s.substr(0, eq) == K->param(i).id) { setp(i, float(std::atof(s.c_str() + eq + 1))); run(0.2); }
    }
    run(2.0);
    for (int i = 0; i < kCount; i++) {
        std::string s; if (!K->formatValue(i, K->get(i), s)) s = K->param(i).display(K->get(i));
        std::printf("%d\t%.6f\t%s\n", i, K->getNormalised(i), s.c_str());
    }
}

int main(int argc, char** argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    const std::string mode = argc > 1 ? argv[1] : "core";
    bool wav = false; for (int i = 1; i < argc; i++) wav = wav || std::string(argv[i]) == "--wav";
    if (mode == "show") { show(argc, argv); std::printf("ok\n"); return 0; }
    if (mode == "core") { pitches(); aliasing(); positionSmooth(); filters(); combPitch(); oscExtras(); envelopes(); routing(); matrixAndLfo(); arpTiming(); voicesAndMidi(); effects(); rates(); blocksAndSilence(); panel(); stress(); }
    else if (mode == "programs") programs(std::atoi(argv[2]), std::atoi(argv[3]), wav);
    else speed();
    std::printf(fails ? "%d checks FAILED\n" : "ok\n", fails);
    return fails ? 1 : 0;
}
