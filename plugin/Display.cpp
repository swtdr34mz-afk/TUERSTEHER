/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (TÜRSTEHER) */
/* The door of a club: it opens with the gate, light and people inside; the bouncer looks at who comes. Below, the sixteen steps. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    struct Man { float x, h; bool arm; float ph; }; std::vector<Man> men; float bricks[176]; float door = 0, in = 0, beat = 0, shown = -1; int step = -1, still = 0; unsigned pat = 0; bool guest = true;
    Pic() { juce::Random r(3); for (auto &b : bricks) b = 0.7f + 0.55f * r.nextFloat(); for (int i = 0; i < 11; i++) men.push_back({r.nextFloat(), 17 + 7 * r.nextFloat(), r.nextFloat() < 0.5f, r.nextFloat() * 6}); }
    bool advance(const fx::View &v) override
    {
        const float g = v.meter(0); door += (g - door) * (g > door ? 0.65f : 0.35f); in += (juce::jmin(1.0f, v.meter(1) * 1.4f) - in) * 0.3f; guest = v.meter(2) > 0.5f; step = (int)v.meter(127) - 1; pat = 0; for (int i = 0; i < 16; i++) pat |= (v.value(8 + i) > 0.5f ? 1u : 0u) << i; beat += v.dt * 9 * in;
        const float s = door * 30 + in * 10 + (float)step * 0.7f + (float)(pat % 9973) * 0.1f + beat; still = std::abs(s - shown) < 0.01f ? still + 1 : 0; shown = s; return still < 3;
    }
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        const auto ex = [](fx::Canvas &c) { return std::array<float, 2>{c.A * 0.30f, c.A * 0.70f}; }; const float y0 = 20, y1 = 82;
        layer([&](fx::Canvas &c) { for (int j = 0; j < 16; j++) for (int i = 0; i < 11; i++) c.rect((float)(i - 1) * 10 + (j % 2 ? 5.0f : 0.0f) + 0.3f, (float)j * 5.2f + 0.3f, 9.4f, 4.6f, c.a.withMultipliedBrightness(0.13f * bricks[j * 11 + i] * (0.75f + 0.5f * door))); c.rect(0, 82, c.A, 18, Colour(0xff09060a)); }, 0);
        layer([&](fx::Canvas &c) { const auto x = ex(c); juce::Path p; p.startNewSubPath(x[0] + 4, 82); p.lineTo(x[1], 82); p.lineTo(x[1] + 22, 101); p.lineTo(x[0] - 20, 101); p.closeSubPath(); c.g.setGradientFill({c.a.withAlpha(0.75f * door), 0, 82, c.a.withAlpha(0.03f), 0, 100, false}); c.g.fillPath(p); }, 0);
        layer([&](fx::Canvas &c) { const auto x = ex(c); juce::ColourGradient g(c.a.interpolatedWith(juce::Colours::white, 0.45f), 0, y0, c.a.withMultipliedBrightness(0.6f), 0, y1, false); g.addColour(0.5, c.a); c.g.setGradientFill(g); const float w = (x[1] - x[0]) * juce::jlimit(0.0f, 1.0f, door * 1.05f); c.g.fillRect(juce::Rectangle<float>(x[1] - w, y0, w, y1 - y0)); }, 0.25f + 0.75f * door);
        layer([&](fx::Canvas &c) { const auto x = ex(c); const float w = x[1] - x[0]; c.g.saveState(); c.g.reduceClipRegion(juce::Rectangle<float>(x[1] - w * door, y0, w * door, y1 - y0).getSmallestIntegerContainer());
            for (auto &m : men) { const float X = x[0] + 4 + (w - 7) * m.x, h = m.h + 1.6f * in * std::abs(std::sin(beat + m.ph)); const Colour k(0xe0210012); c.dot(X, 82 - h, 2.1f, k); c.g.setColour(k); c.g.fillRoundedRectangle(X - 3, 82 - h + 2.3f, 6, h, 2.5f); if (m.arm) c.line(X + 2, 82 - h + 5, X + 4, 82 - h - 6, 1.3f, k); } c.g.restoreState(); }, 0);
        layer([&](fx::Canvas &c) {      /* the door leaf, turning on its left hinge */
            const auto x = ex(c); const float a = door * 1.18f, w = (x[1] - x[0]) * std::cos(a), d = 9 * std::sin(a); juce::Path p; p.startNewSubPath(x[0], y0); p.lineTo(x[0] + w, y0 + d * 0.5f); p.lineTo(x[0] + w, y1 + d * 0.6f); p.lineTo(x[0], y1); p.closeSubPath();
            c.g.setGradientFill({Colour(0xff070408), x[0], 0, Colour(0xff1d121b).interpolatedWith(c.a, 0.10f * door), x[0] + w, 0, false}); c.g.fillPath(p); c.stroke(p, 0.4f, c.a.withAlpha(0.25f + 0.4f * door)); c.dot(x[0] + w * 0.88f, 53 + d * 0.5f, 0.9f, c.a.withAlpha(0.8f)); }, 0);
        layer([&](fx::Canvas &c) {
            const float x = c.A * 0.80f, n = guest && in > 0.02f ? 0.0f : 0.8f; const Colour k(0xff020103); juce::Path p; c.dot(x - n, 35, 5.2f, k); c.rect(x - 3.4f, 37, 6.8f, 7, k); p.startNewSubPath(x - 9.5f, 96); p.lineTo(x - 9.5f, 66); p.cubicTo(x - 13, 62, x - 17, 60, x - 16.5f, 52); p.cubicTo(x - 16, 44.5f, x - 11, 42.5f, x - 5, 41.5f); p.lineTo(x + 5, 41.5f); p.cubicTo(x + 11, 42.5f, x + 16, 44.5f, x + 16.5f, 52); p.cubicTo(x + 17, 60, x + 13, 62, x + 9.5f, 66); p.lineTo(x + 10, 96); p.lineTo(x + 1.6f, 96); p.lineTo(x, 72); p.lineTo(x - 1.6f, 96); p.closeSubPath(); c.fill(p, k);
        }, 0);
        layer([&](fx::Canvas &c) { const float x = c.A * 0.80f; const auto e = c.a.withAlpha(0.18f + 0.65f * door); juce::Path p; p.startNewSubPath(x - 14.6f, 59); p.quadraticTo(x - 17.2f, 52, x - 14.6f, 46); p.lineTo(x - 10, 43.2f); c.stroke(p, 0.6f, e); c.line(x - 9.7f, 67, x - 9.7f, 95, 0.6f, e); c.line(x - 4.9f, 33, x - 5.4f, 37, 0.7f, e); juce::Path q; q.startNewSubPath(x - 13, 55); q.lineTo(x - 3, 58); q.lineTo(x + 7, 54.5f); q.startNewSubPath(x + 13, 55); q.lineTo(x + 4, 59); q.lineTo(x - 6, 60); c.stroke(q, 0.45f, c.a.withAlpha(0.35f)); }, 0.45f);
        layer([&](fx::Canvas &c) { const bool o = door > 0.4f; c.text(o ? "OPEN" : "CLOSED", c.A / 2, 14, 12.5f, o ? c.hi : c.a.withAlpha(0.45f), 0.5f, true); }, 0.3f + 1.0f * door);
        layer([&](fx::Canvas &c) { const float w = (c.A - 14) / 16; for (int i = 0; i < 16; i++) { const bool on = (pat >> i) & 1; c.g.setColour(i == step ? juce::Colours::white.withAlpha(on ? 1.0f : 0.45f) : c.a.withAlpha(on ? 0.95f : 0.16f)); c.g.fillRoundedRectangle(9 + (float)i * w, 92.5f, w - 0.9f, 3.4f, 0.6f); } }, 0.6f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
