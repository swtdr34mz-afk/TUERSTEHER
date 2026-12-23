#include "fxtest.h"
static double clicks(const Buf &b, size_t from = 4800) { fx::Biquad h1, h2; h1.hp(6000, 0.7, 48000); h2.hp(6000, 0.7, 48000); double m = 0; for (size_t i = 0; i < b.size(); i++) { const float y = h2(h1(b[i])); if (i > from) m = std::max(m, (double)std::fabs(y)); } return m; }
enum { THRESHOLD, ATTACK, HOLD, RELEASE, FLOOR, SWING, RATE, MIX, S1 };
void pluginTests()
{
    auto v = values(); v[HOLD] = 1; v[ATTACK] = 1; v[RELEASE] = 5; auto o = run(v, sine(48000, 4, 440, -6), 48000); int bad = 0;
    for (int s = 16; s < 32; s++) { const size_t a = (size_t)(s * 6000); const double l = rms(o.L, a + 2000, a + 5500); bad += (l > -12) != (v[(size_t)(S1 + s % 16)] > 0.5f); } std::printf("  sixteen steps at 120 bpm: %d wrong\n", bad); CHECK(bad == 0, "the steps are not where they should be");
    std::printf("  clicks: %.4f\n", clicks(o.L)); CHECK(clicks(o.L) < 0.02, "clicks");
    v[THRESHOLD] = -20; auto q = run(v, sine(48000, 2, 440, -30), 48000); CHECK(rms(q.L, 48000) < -90, "lets somebody in who is not on the list");
    v = values(); v[SWING] = 1; for (int i = 0; i < 16; i++) v[(size_t)(S1 + i)] = (float)(i % 2 == 0); v[HOLD] = 1; o = run(v, sine(48000, 2, 440, -6), 48000); CHECK(rms(o.L, 48000 + 6500, 48000 + 8500) > -12, "SWING does not lengthen the first of two steps");
    for (int pr = 0; pr < 4; pr++) restCheck(values(pr), fxSpec().presets[(size_t)pr].name);
}
