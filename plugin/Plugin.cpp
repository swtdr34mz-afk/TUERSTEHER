/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (TUERSTEHER) */
/* TUERSTEHER: a gate with a guest list. Sixteen steps in time with the song say when the door is open; THRESHOLD says who
 * is loud enough to get in at all. */
#include "FxCore.h"
using namespace fx;

enum { THRESHOLD, ATTACK, HOLD, RELEASE, FLOOR, SWING, RATE, MIX, S1 };
static const char *const kRate[] = {"1/4", "1/8", "1/16", "1/32"};
static const char *const kOn[] = {"OFF", "ON"};
#define STEP(n, on) {"s" #n, "Step " #n, 0, 1, on, Unit::Choice, 0, kOn}
#define ROW(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p) {S1, a}, {S1 + 1, b}, {S1 + 2, c}, {S1 + 3, d}, {S1 + 4, e}, {S1 + 5, f}, {S1 + 6, g}, {S1 + 7, h}, {S1 + 8, i}, {S1 + 9, j}, {S1 + 10, k}, {S1 + 11, l}, {S1 + 12, m}, {S1 + 13, n}, {S1 + 14, o}, {S1 + 15, p}
const Spec &fxSpec()
{
    static const Spec s{
        "T\xC3\x9CRSTEHER", "TUERSTEHER", "tuersteher", "RHYTHM GATE", 0xffff3fb4u, 1, Lay::L5,
        {{"threshold", "Threshold", -80, 0, -80, Unit::Db, 0, nullptr, "OFF"}, {"attack", "Attack", 0.1f, 100, 2, Unit::Ms, 8}, {"hold", "Hold", 0, 1, 0.7f}, {"release", "Release", 2, 1000, 45, Unit::Ms, 80},
         {"floor", "Floor", -80, 0, -80, Unit::Db, 0, nullptr, "SILENCE"}, {"swing", "Swing", 0, 1, 0}, {"rate", "Rate", 0, 3, 2, Unit::Choice, 0, kRate}, {"mix", "Mix", 0, 1, 1},
         STEP(1, 1), STEP(2, 0), STEP(3, 0), STEP(4, 1), STEP(5, 1), STEP(6, 0), STEP(7, 1), STEP(8, 0), STEP(9, 1), STEP(10, 0), STEP(11, 0), STEP(12, 1), STEP(13, 1), STEP(14, 0), STEP(15, 1), STEP(16, 0)},
        -1, "", {THRESHOLD, ATTACK, RELEASE, SWING}, {THRESHOLD, ATTACK, HOLD, RELEASE, FLOOR, SWING, RATE, MIX},
        {{"INIT", {}},
         {"TRANCE LICENCE", {{ATTACK, 1}, {HOLD, 0.55f}, {RELEASE, 35}, ROW(1, 0, 1, 1, 0, 1, 1, 0, 1, 1, 0, 1, 1, 0, 1, 1)}},
         {"SLOW NIGHT", {{ATTACK, 40}, {HOLD, 0.9f}, {RELEASE, 320}, {FLOOR, -24}, {RATE, 1}, ROW(1, 1, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 1, 0)}},
         {"NOT TONIGHT", {{ATTACK, 0.5f}, {HOLD, 0.3f}, {RELEASE, 15}, {SWING, 0.35f}, ROW(1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0)}}},
        S1};
    return s;
}
namespace
{
struct Door : Engine {
    double sr = 48000; float g = 0, g1 = 0, env = 0; Smooth sMix, sFl; int last = -1; bool guest = false;
    void prepare(double r, int) override { sr = r; sMix.prepare(sr); sFl.prepare(sr); reset(); }
    void reset() override { g = g1 = env = 0; sMix.first = sFl.first = true; last = -1; guest = false; }
    void process(float *L, float *R, int n, const float *p, const Host &h) override
    {
        static const double len[] = {1, 0.5, 0.25, 0.125}; const double q = len[(int)(p[RATE] + 0.5f)], per = h.beats(sr), sw = 0.5 * p[SWING];
        const float kA = coef(std::max(1.1f, p[ATTACK] * 0.32f), sr), kR = coef(std::max(1.6f, p[RELEASE] * 0.32f), sr), kE = coef(30, sr); float gm = 0, in = 0; int step = 0;
        for (int i = 0; i < n; i++) {
            /* pairs of steps: the first one longer with SWING */
            const double t = (h.ppq + i * per) / (2 * q), pair = std::floor(t), f = 2 * (t - pair); const bool second = f >= 1 + sw; const double pos = second ? (f - 1 - sw) / (1 - sw) : f / (1 + sw);
            step = (int)(((long long)pair * 2 + (second ? 1 : 0)) & 15);
            const float a = std::max(std::fabs(L[i]), std::fabs(R[i])); env = std::max(a, env * kE); in = std::max(in, a);
            /* (three dB between coming in and being thrown out: no chatter) */
            const float thr = p[THRESHOLD] <= -79.9f ? 0 : db2lin(p[THRESHOLD]); guest = guest ? env >= thr * 0.7f : env >= thr;
            const bool open = p[S1 + step] > 0.5f && pos < 0.08 + 0.92 * p[HOLD] && guest;
            const float want = open ? 1.0f : 0.0f; { const float ks = open ? kA : kR; g1 = want + ks * (g1 - want); g = g1 + ks * (g - g1); } /* (two soft steps: the door never slams) */ gm = std::max(gm, g);
            const float fl = sFl(p[FLOOR] <= -79.9f ? 0 : db2lin(p[FLOOR])), y = fl + (1 - fl) * g, w = sMix(p[MIX]), k = 1 + w * (y - 1); L[i] *= k; R[i] *= k;
        }
        m[0] = gm; m[1] = in; m[2] = guest; m[127] = (float)(step + 1);
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Door>(); }
