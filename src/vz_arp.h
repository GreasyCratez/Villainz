// Villainz arpeggiator. Steps sit on the MPC's song position while the transport runs, so a bar always gives the
// same notes (also after a jump or a loop); with the transport stopped it runs on its own clock at the same tempo.
// The 15 ready-made rhythms are our own (x = play, o = accent, . = rest, t = tie).
#pragma once
#include "vz_engine.h"
#include "vz_fx.h"

namespace vz {

static const char* const kArpRhythm[15] = {
    "xxxxxxxxxxxxxxxx", "oxxxoxxxoxxxoxxx", "x.x.x.x.x.x.x.x.", "xx.xxx.xxx.xxx.x", "o..x..x.o..x..x.",
    "x.xx.x.xx.x.xx.x", "o.x.ox.xo.x.ox.x", "xxx.xxx.xxx.xxx.", "o..o..o...o.o...", "x..xx..xx..x.xx.",
    "oxxoxxoxoxxoxxox", "x...x...x.x.x...", "ttx.ttx.ttx.xxxx", "o.xxo.xxo.xxoxox", "x.t.x.xtx.t.xx.x"};

struct Arp {
    int note[16], n = 0;                 // the note list in the order it was played
    float vel[16] = {0};
    bool down[128] = {false};          // keys under the fingers
    int keys = 0;
    long long lastStep = -1;
    double freeBeat = 0, anchor = 0;    // anchor: the step a one shot began on
    int index = 0, lastIndex = 0;
    bool stopped = false;                // one shot: finished
    float firstVel = 0.8f, lastVel = 0.8f;
    int sounding[16], soundN = 0;
    double offBeat = -1;
    uint32_t seed = 7;
    long long stepsFired = 0;

    void clear() {
        n = 0; keys = 0; lastStep = -1; index = 0; soundN = 0; offBeat = -1; stopped = false; freeBeat = 0; anchor = 0;
        std::fill(down, down + 128, false);
    }
    void silence(Engine& e) {
        for (int k = 0; k < soundN; k++) e.noteOff(sounding[k], 1, 0);
        soundN = 0; offBeat = -1;
    }
    void press(int key, float v, bool hold) {
        if (hold && keys == 0) { n = 0; }                // Hold: a new chord replaces the kept one
        if (n == 0) { index = 0; lastStep = -1; freeBeat = 0; stopped = false; firstVel = v; }
        lastVel = v;
        if (!down[key]) { down[key] = true; keys++; }
        if (n < 16) { note[n] = key; vel[n] = v; n++; }
    }
    void lift(int key, bool hold) {
        if (!down[key]) return;
        down[key] = false; keys--;
        if (hold) return;
        int m = 0;
        for (int i = 0; i < n; i++) if (note[i] != key) { note[m] = note[i]; vel[m] = vel[i]; m++; }
        n = m;
    }

    // the whole walk: notes x octaves, up, down or both ways. i counts the notes played so far.
    void pick(int i, int octaves, int dir, int& key, float& v) const {
        const int len = std::max(1, n * octaves);
        int k;
        if (dir <= 1) { k = i % len; if (dir == 1) k = len - 1 - k; }
        else {
            const int period = std::max(1, 2 * len - 2);
            k = i % period; if (k >= len) k = period - k;
            if (dir == 3) k = len - 1 - k;
        }
        const int o = k / std::max(1, n), j = k % std::max(1, n);
        key = std::min(127, note[j] + 12 * o); v = vel[j];
    }

    void play(Engine& e, int key, float v, bool glide) {
        const int was = e.s.i(k_glide);
        if (glide) e.s.v[k_glide] = 1;
        e.noteOn(key, clampf(v, 0.05f, 1.0f), 1);
        e.s.v[k_glide] = float(was);
        if (soundN < 16) sounding[soundN++] = key;
    }

    // Called once a tick. beat = song position of the tick (quarter notes); song = the transport runs.
    void tick(Engine& e, double beat, bool song, double beatsPerTick) {
        const Settings& s = e.s;
        const int mode = s.i(k_arpmode);
        if (mode == 0) return;
        if (offBeat >= 0) {                              // this step's notes end
            const double now = song ? beat : freeBeat;
            if (now >= offBeat) silence(e);
        }
        if (n == 0) { if (soundN) silence(e); lastStep = -1; return; }
        const double step = double(clockBeats(s.i(k_arpclock)));
        double pos = song ? beat : freeBeat;
        freeBeat += beatsPerTick;
        const int plen = std::max(1, s.i(k_arpplen));
        const int pat = s.i(k_arppat);                   // 0 off, 1 user, 2..16 ready-made
        long long now = (long long)std::floor(pos / step + 1e-6);
        int ps = int(((now % plen) + plen) % plen);
        // timing: a step may be moved by up to half a step
        const float tf = s.v[k_arptf] / 127.0f;
        float shift = 0;
        auto field = [&](int stepNo, int f) { return s.i(k_s1st + (stepNo % 16) * kStepStride + f); };
        if (tf > 0) {
            int t = 4;
            if (pat == 1) t = field(ps, 3);
            else if (pat >= 2) t = (ps & 1) ? 6 : 4;
            if (t == 0) { seed = seed * 1664525u + 1013904223u; t = 1 + int((seed >> 24) % 7u); }
            shift = float(t - 4) / 3.0f * 0.5f * tf;
        }
        if (pos / step - double(now) < shift) return;
        if (shift < 0 && pos / step - double(now) >= 1.0 + shift) { now++; ps = int(((now % plen) + plen) % plen); }
        if (now == lastStep) return;
        const bool jumped = lastStep >= 0 && now != lastStep + 1;
        const bool first = lastStep < 0;
        lastStep = now;
        if (jumped) silence(e);

        if (mode == 2) {                                 // one shot: one pass of the pattern from the first step
            if (first) { anchor = double(now); stopped = false; }
            if (stopped || double(now) - anchor >= plen) { stopped = true; silence(e); return; }
        }

        // what the pattern says
        char c = 'x';
        int type = 0, accent = 4, glide = 0, lenOff = 4;
        if (pat >= 2) c = kArpRhythm[pat - 2][ps];
        if (pat == 1) { type = field(ps, 0); accent = field(ps, 1); glide = field(ps, 2); lenOff = field(ps, 4); }
        if (pat >= 2) { accent = c == 'o' ? 6 : 4; if (c == '.') type = 1; if (c == 't') type = -1; }
        if (s.i(k_arpreset) && ps == 0) index = 0;
        int count = index;
        if (song) {
            // notes used before this step = number of sounding steps since the song start
            int inPat = 0, before = 0;
            for (int k = 0; k < plen; k++) {
                bool used = true;
                if (pat >= 2) used = kArpRhythm[pat - 2][k] != '.' && kArpRhythm[pat - 2][k] != 't';
                if (pat == 1) { const int t = field(k, 0); used = t != 1 && t != 2 && field(k, 1) != 0; }
                inPat += used; if (k < ps) before += used;
            }
            const long long bar = (now - ps) / plen;
            count = s.i(k_arpreset) ? before : int(((bar * inPat + before) % 65520 + 65520) % 65520);
        }
        const double next = (double(now) + 1.0) * step;
        const int lenSel = s.i(k_arplen);
        const bool legato = lenSel >= kClocks || lenOff == 0;
        double len = legato ? step : double(clockBeats(lenSel));
        if (lenOff > 0 && lenOff != 4) len *= 1.0 + (lenOff - 4) * 0.25;
        const double off = legato ? next + beatsPerTick * 2 : pos + len;

        if (type == -1 || (pat == 1 && type == 1 && legato)) { if (soundN) offBeat = off; return; }   // tie
        if (type == 1 || accent == 0) { if (!legato) silence(e); return; }                            // rest
        const int octaves = s.i(k_arpoct), dir = s.i(k_arpdir);
        const int velSel = s.i(k_arpvel);
        int key; float v;
        int use = count;
        if (type == 2) use = lastIndex;
        if (type == 7) { seed = seed * 1664525u + 1013904223u; use = int((seed >> 16) % uint32_t(std::max(1, n * octaves))); }
        int keys2[16]; float v2[16]; int m = 0;
        if (type == 3 || type == 5) { keys2[m] = note[0]; v2[m++] = vel[0]; }
        if (type == 4 || type == 5) { keys2[m] = note[n - 1]; v2[m++] = vel[n - 1]; }
        if (type == 6) for (int k = 0; k < n && k < 6; k++) { keys2[m] = note[k]; v2[m++] = vel[k]; }
        if (m == 0) { pick(use, octaves, dir, key, v); keys2[0] = key; v2[0] = v; m = 1; }
        // the old notes end first, unless this one glides from them
        if (soundN) silence(e);
        for (int k = 0; k < m; k++) {
            float vv = v2[k];
            if (velSel == 1) vv = firstVel; else if (velSel == 2) vv = lastVel;
            else if (velSel >= 3) { static const int fix[4] = {32, 64, 100, 127}; vv = fix[velSel - 3] / 127.0f; }
            vv *= 1.0f + (accent - 4) * 0.2f;
            play(e, keys2[k], vv, glide != 0);
        }
        offBeat = off;
        stepsFired++;
        if (type != 2) { lastIndex = count; index = count + 1; }
    }
};

}  // namespace vz
