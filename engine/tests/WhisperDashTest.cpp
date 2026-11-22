// A whisper balloon is outlined with dashes (kn::draw::SdLayer::dash). Measured by the texel's angle times its distance
// to the center, the inner and the outer side of the line were out of phase and the dashes broke into specks: «не
// выглядит как пунктир, выглядит как галлюцинации» (the author, after rr3). A dash must be one across the line's width,
// and all dashes about one length around the balloon, its tail included.
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <numbers>

#include "kn/ui/render/Shape.h"

using namespace kn::draw;

namespace {

constexpr float STROKE = 2.2f;   // the stroke of a whisper at the dump page size (Bubbles.cpp)

struct Sampled {
    ShapeImage painted;
    glm::uvec2 size;

    /// Ink at a point: dark and opaque is 1, white or transparent is 0.
    [[nodiscard]] float ink(glm::vec2 p) {
        const glm::ivec2 t = glm::ivec2(glm::floor(p - painted.origin));
        if (t.x < 0 || t.y < 0 || t.x >= int(size.x) || t.y >= int(size.y)) return 0;
        const auto* px = reinterpret_cast<const glm::u8vec4*>(painted.image.modifiableBuffer().data()) + t.y * size.x + t.x;
        const glm::vec4 c = glm::vec4(*px) / 255.f;
        return c.a * (1.f - (c.r + c.g + c.b) / 3.f);
    }
};

/// The outermost edge point of `shape` on the ray from the origin along `u`.
float edgeAlong(const SdShape& shape, glm::vec2 u) {
    float in = 200;
    while (in > 0 && shape.distance(u * in) > 0) in -= 1.f;
    float out = in + 1.f;
    for (int k = 0; k < 16; ++k) {
        const float mid = (in + out) * 0.5f;
        (shape.distance(u * mid) > 0 ? out : in) = mid;
    }
    return (in + out) * 0.5f;
}

}   // namespace

TEST(WhisperDash, ADashIsOneAcrossTheLineAndAllDashesAreAlike) {
    SdShape body { .parts = { SdEllipse { .center = { 0, 0 }, .radius = { 110, 55 } },
                              SdTriangle { .a = { 30, 40 }, .b = { 60, 30 }, .c = { 95, 95 } } } };
    const float ring = STROKE * 1.3f;
    std::vector<SdLayer> layers = { { .shape = &body, .color = AColor::WHITE },
                                    { .shape = &body, .color = AColor::BLACK, .ring = ring, .dash = STROKE * 4.f, .gap = STROKE * 2.5f } };
    Sampled s { .painted = paint(layers) };
    s.size = glm::uvec2(glm::round(s.painted.size));

    // walk the edge from the center outward at fine angles; at each edge point compare the two sides of the line
    int agree = 0, total = 0;
    std::vector<float> runs;   // lengths of the dashes along the edge
    float run = 0;
    bool firstGap = false;
    glm::vec2 prev {};
    constexpr int STEPS = 4000;
    for (int i = 0; i <= STEPS; ++i) {
        const float a = -std::numbers::pi_v<float> + 2.f * std::numbers::pi_v<float> * float(i) / STEPS;
        const glm::vec2 u(std::cos(a), std::sin(a));
        const glm::vec2 q = u * edgeAlong(body, u);
        // the normal of the edge from the distance's gradient
        const float h = 0.25f;
        glm::vec2 n(body.distance(q + glm::vec2(h, 0)) - body.distance(q - glm::vec2(h, 0)),
                    body.distance(q + glm::vec2(0, h)) - body.distance(q - glm::vec2(0, h)));
        n = glm::normalize(n);
        const bool inner = s.ink(q - n * ring * 0.3f) > 0.5f, outer = s.ink(q + n * ring * 0.3f) > 0.5f;
        const bool mid = s.ink(q) > 0.5f;
        total += 1;
        agree += inner == outer;
        if (i > 0) {
            const float step = glm::length(q - prev);
            if (mid) run += step;
            if (!mid && run > 0) {
                if (firstGap) runs.push_back(run);   // the first dash may start before the walk
                run = 0;
            }
            if (!mid) firstGap = true;
        }
        prev = q;
    }
    EXPECT_GE(float(agree) / float(total), 0.9f) << "the inner and the outer side of the line are out of phase: specks, not dashes";
    ASSERT_GE(runs.size(), 30u) << "too few dashes around the balloon";
    // the corners where the tail meets the oval cut a dash short; the rest are one length
    std::sort(runs.begin(), runs.end());
    const auto inner = std::span(runs).subspan(runs.size() / 10, runs.size() * 8 / 10);
    EXPECT_LT(inner.back() / inner.front(), 1.6f) << "dashes of very different lengths: " << inner.front() << " .. " << inner.back();
}
