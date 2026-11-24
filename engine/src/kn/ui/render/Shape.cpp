#include "Shape.h"

#include <AUI/Thread/AThreadPool.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>
#include <span>

namespace kn::draw {

namespace {

float cross2(glm::vec2 a, glm::vec2 b) { return a.x * b.y - a.y * b.x; }

/// Approximate signed distance to an ellipse (exact on the axes, error < 1px near the edge of bubble-sized shapes).
float sd(const SdEllipse& e, glm::vec2 p) {
    p -= e.center;
    float k0 = glm::length(p / e.radius);
    float k1 = glm::length(p / (e.radius * e.radius));
    if (k1 < 1e-6f) return -glm::min(e.radius.x, e.radius.y);
    return k0 * (k0 - 1.f) / k1;
}

/// Exact signed distance to a triangle (Inigo Quilez).
float sd(const SdTriangle& t, glm::vec2 p) {
    glm::vec2 e0 = t.b - t.a, e1 = t.c - t.b, e2 = t.a - t.c;
    glm::vec2 v0 = p - t.a, v1 = p - t.b, v2 = p - t.c;
    glm::vec2 pq0 = v0 - e0 * glm::clamp(glm::dot(v0, e0) / glm::dot(e0, e0), 0.f, 1.f);
    glm::vec2 pq1 = v1 - e1 * glm::clamp(glm::dot(v1, e1) / glm::dot(e1, e1), 0.f, 1.f);
    glm::vec2 pq2 = v2 - e2 * glm::clamp(glm::dot(v2, e2) / glm::dot(e2, e2), 0.f, 1.f);
    float s = cross2(e0, e2) < 0 ? -1.f : 1.f;
    glm::vec2 d = glm::min(glm::min(glm::vec2(glm::dot(pq0, pq0), s * cross2(v0, e0)),
                                    glm::vec2(glm::dot(pq1, pq1), s * cross2(v1, e1))),
                           glm::vec2(glm::dot(pq2, pq2), s * cross2(v2, e2)));
    return -std::sqrt(d.x) * (d.y < 0 ? -1.f : 1.f);
}

float sd(const SdCapsule& c, glm::vec2 p) {
    const glm::vec2 pa = p - c.a, ba = c.b - c.a;
    const float h = glm::clamp(glm::dot(pa, ba) / glm::max(glm::dot(ba, ba), 1e-6f), 0.f, 1.f);
    return glm::length(pa - ba * h) - c.radius;
}

void bounds(const SdPrimitive& prim, glm::vec2& lo, glm::vec2& hi) {
    std::visit(
        [&](const auto& s) {
            using S = std::decay_t<decltype(s)>;
            if constexpr (std::is_same_v<S, SdEllipse>) {
                lo = glm::min(lo, s.center - s.radius);
                hi = glm::max(hi, s.center + s.radius);
            } else if constexpr (std::is_same_v<S, SdCapsule>) {
                lo = glm::min(lo, glm::min(s.a, s.b) - s.radius);
                hi = glm::max(hi, glm::max(s.a, s.b) + s.radius);
            } else {
                for (auto v : { s.a, s.b, s.c }) {
                    lo = glm::min(lo, v);
                    hi = glm::max(hi, v);
                }
            }
        },
        prim);
}

/// Pixel coverage of the area where the distance is negative; the edge is smoothed over one texel.
float coverage(float d, float texel) { return glm::clamp(0.5f - d / texel, 0.f, 1.f); }

float sd(const SdPrimitive& prim, glm::vec2 p) {
    return std::visit([&](const auto& s) { return sd(s, p); }, prim);
}

/// Distance between two boxes (0 if they overlap).
float boxGap(glm::vec2 lo1, glm::vec2 hi1, glm::vec2 lo2, glm::vec2 hi2) {
    return glm::length(glm::max(glm::vec2(0), glm::max(lo1 - hi2, lo2 - hi1)));
}

/// What a shape is to a tile of the texture: away from all of it, deep inside one of its primitives, or anything else
/// (then only the primitives near the tile are asked).
enum class Reach { OUTSIDE, INSIDE, EDGE };

/// The edge of a dashed shape, walked once: the arc length at each angle around its center. A texel of the ring takes the
/// arc length of the edge point nearest to it, so a dash is the same across the line's width and its ends are square
/// to the edge. Measured by the texel's own angle and its distance to the center, the inner and the outer side of the
/// line were out of phase and the dashes broke into specks («выглядит как галлюцинации», the author).
struct Contour {
    static constexpr size_t STEPS = 1024;
    glm::vec2 center;
    std::array<float, STEPS + 1> length;   // arc length from the angle -pi to each step
    float period = 1, dash = 0;           // fitted so a whole number of dashes goes around

    static float angleOf(size_t i) { return -std::numbers::pi_v<float> + 2.f * std::numbers::pi_v<float> * float(i) / STEPS; }

    Contour(const SdShape& shape, glm::vec2 center, float reachOut, float dash, float gap, float texel) : center(center) {
        std::array<glm::vec2, STEPS> edge;
        for (size_t i = 0; i < STEPS; ++i) {
            const glm::vec2 u(std::cos(angleOf(i)), std::sin(angleOf(i)));
            // from outside inward to the first point inside, then halve the step: the outermost crossing
            float out = reachOut, in = reachOut;
            while (in > 0 && shape.distance(center + u * in) > 0) in -= 2.f * texel;
            in = glm::max(in, 0.f);
            out = in + 2.f * texel;
            for (int k = 0; k < 12; ++k) {
                const float mid = (in + out) * 0.5f;
                (shape.distance(center + u * mid) > 0 ? out : in) = mid;
            }
            edge[i] = center + u * ((in + out) * 0.5f);
        }
        length[0] = 0;
        for (size_t i = 1; i <= STEPS; ++i) length[i] = length[i - 1] + glm::length(edge[i % STEPS] - edge[i - 1]);
        const float total = length[STEPS];
        const float n = glm::max(1.f, std::round(total / (dash + gap)));
        period = total / n;
        this->dash = period * dash / (dash + gap);
    }

    /// Coverage of the dashes at a point of the edge.
    [[nodiscard]] float operator()(glm::vec2 q, float texel) const {
        const float f = (std::atan2(q.y - center.y, q.x - center.x) + std::numbers::pi_v<float>) /
                        (2.f * std::numbers::pi_v<float>) * STEPS;
        const size_t i = glm::min(size_t(f), STEPS - 1);
        const float s = glm::mix(length[i], length[i + 1], f - float(i));
        const float t = std::fmod(s, period);
        return glm::clamp(glm::min(t, dash - t) / texel + 0.5f, 0.f, 1.f);
    }
};

/// The paint of one texel: the layers composited over each other, given the distance to every distinct shape.
struct Painter {
    const std::vector<SdLayer>& layers;
    std::vector<size_t> shapeOf;                 // layer -> index of its shape in the distances
    std::vector<AOptional<Contour>> contourOf;   // layer -> its edge, for a dashed ring
    glm::vec3 base;                              // transparent texels keep a color so linear filtering doesn't fringe
    float texel;

    [[nodiscard]] glm::u8vec4 operator()(std::span<const float> dist, glm::vec2 p) const {
        glm::vec3 rgb = base;
        float alpha = 0;
        for (size_t i = 0; i < layers.size(); ++i) {
            const auto& layer = layers[i];
            const float d = dist[shapeOf[i]];
            float a;
            if (layer.ring > 0) {
                a = coverage(std::abs(d) - layer.ring * 0.5f, texel);
                if (const auto& contour = contourOf[i]; contour && a > 0) a *= (*contour)(nearestEdge(*layer.shape, p, d), texel);
            } else {
                a = coverage(d - layer.grow, texel);
            }
            a *= layer.color.a;
            if (a <= 0) continue;
            // straight-alpha "over"
            float outA = a + alpha * (1.f - a);
            rgb = (glm::vec3(layer.color) * a + rgb * alpha * (1.f - a)) / outA;
            alpha = outA;
        }
        return glm::u8vec4(glm::round(glm::clamp(glm::vec4(rgb, alpha), 0.f, 1.f) * 255.f));
    }

    /// The point of the edge nearest to `p`, `d` away from it: one step down the distance's gradient.
    [[nodiscard]] glm::vec2 nearestEdge(const SdShape& shape, glm::vec2 p, float d) const {
        const glm::vec2 h(texel * 0.5f, 0);
        const glm::vec2 g(shape.distance(p + h) - shape.distance(p - h),
                          shape.distance(p + glm::vec2(h.y, h.x)) - shape.distance(p - glm::vec2(h.y, h.x)));
        const float len = glm::length(g);
        return len > 1e-6f ? p - g / len * d : p;
    }
};

}   // namespace

float SdShape::distance(glm::vec2 p) const {
    float d = std::numeric_limits<float>::max();
    for (const auto& part : parts) d = glm::min(d, sd(part, p));
    return d;
}

ShapeImage paint(const std::vector<SdLayer>& layers, float scale) {
    glm::vec2 lo(std::numeric_limits<float>::max()), hi(std::numeric_limits<float>::lowest());
    for (const auto& layer : layers) {
        glm::vec2 l(std::numeric_limits<float>::max()), h(std::numeric_limits<float>::lowest());
        for (const auto& part : layer.shape->parts) bounds(part, l, h);
        float pad = glm::max(layer.grow, layer.ring * 0.5f) + 2.f;
        lo = glm::min(lo, l - pad);
        hi = glm::max(hi, h + pad);
    }
    if (!(lo.x < hi.x)) return { .image = AImage({ 1, 1 }, APixelFormat::RGBA_BYTE) };
    const float texel = 1.f / scale;
    glm::uvec2 size = glm::max(glm::uvec2(glm::ceil((hi - lo) * scale)), glm::uvec2(1));

    AImage image(size, APixelFormat::RGBA_BYTE);
    // the shapes repeat per layer; each texel needs the distance to every distinct shape once
    std::vector<const SdShape*> shapes;
    for (const auto& layer : layers) {
        if (std::find(shapes.begin(), shapes.end(), layer.shape) == shapes.end()) shapes.push_back(layer.shape);
    }
    Painter painter {
        .layers = layers,
        .base = layers.empty() ? glm::vec3(0) : glm::vec3(layers.front().color),
        .texel = texel,
    };
    for (const auto& layer : layers) {
        painter.shapeOf.push_back(std::find(shapes.begin(), shapes.end(), layer.shape) - shapes.begin());
        painter.contourOf.push_back(layer.ring > 0 && layer.dash > 0
                                      ? AOptional<Contour>(Contour(*layer.shape, (lo + hi) * 0.5f, glm::length(hi - lo) * 0.5f,
                                                                   layer.dash, layer.gap, texel))
                                      : std::nullopt);
    }

    // Farther than `reach` from the edge of a shape every layer has its final paint: fully on inside, nothing outside.
    // So a texel needs only the primitives within `reach` of it, and a tile deep inside a primitive is one color. A
    // cloud is dozens of primitives, a texel near its edge sees two or three of them (60 ms -> a few ms per balloon).
    float reach = texel;
    for (const auto& layer : layers) reach = glm::max(reach, glm::max(layer.grow, layer.ring * 0.5f) + texel);
    std::vector<std::vector<std::pair<glm::vec2, glm::vec2>>> boxes;   // per shape, per primitive: its bounds
    for (const auto* shape : shapes) {
        auto& b = boxes.emplace_back();
        for (const auto& part : shape->parts) {
            glm::vec2 l(std::numeric_limits<float>::max()), h(std::numeric_limits<float>::lowest());
            bounds(part, l, h);
            b.emplace_back(l, h);
        }
    }

    constexpr uint32_t TILE = 16;
    const glm::uvec2 tiles = (size + TILE - 1u) / TILE;
    uint8_t* const data = reinterpret_cast<uint8_t*>(image.modifiableBuffer().data());
    auto tileRows = [&](uint32_t ty0, uint32_t ty1) {
        std::vector<Reach> reaches(shapes.size());
        std::vector<std::vector<uint32_t>> nearParts(shapes.size());   // per shape: its primitives near the tile (not `near`: windef.h #defines it)
        std::vector<float> dist(shapes.size());
        for (uint32_t ty = ty0; ty < ty1; ++ty) {
            for (uint32_t tx = 0; tx < tiles.x; ++tx) {
                const glm::uvec2 from = glm::uvec2(tx, ty) * TILE;
                const glm::uvec2 to = glm::min(from + TILE, size);
                // the centers of the corner texels
                const glm::vec2 p0 = lo + (glm::vec2(from) + 0.5f) * texel;
                const glm::vec2 p1 = lo + (glm::vec2(to) - 0.5f) * texel;
                const std::array corners { p0, glm::vec2(p1.x, p0.y), glm::vec2(p0.x, p1.y), p1 };
                bool uniform = true;
                for (size_t i = 0; i < shapes.size(); ++i) {
                    const auto& parts = shapes[i]->parts;
                    nearParts[i].clear();
                    reaches[i] = Reach::OUTSIDE;
                    for (uint32_t k = 0; k < parts.size(); ++k) {
                        // primitives are convex: the corners deep inside it are the whole tile deep inside
                        // (one more texel: the ellipse distance is approximate)
                        if (std::all_of(corners.begin(), corners.end(),
                                        [&](glm::vec2 c) { return sd(parts[k], c) <= -reach - texel; })) {
                            reaches[i] = Reach::INSIDE;
                            break;
                        }
                        if (boxGap(boxes[i][k].first, boxes[i][k].second, p0, p1) < reach) nearParts[i].push_back(k);
                    }
                    if (reaches[i] == Reach::OUTSIDE && !nearParts[i].empty()) {
                        reaches[i] = Reach::EDGE;
                        uniform = false;
                    }
                }
                for (size_t i = 0; i < shapes.size(); ++i) {
                    if (reaches[i] == Reach::INSIDE) dist[i] = std::numeric_limits<float>::lowest();
                    if (reaches[i] == Reach::OUTSIDE) dist[i] = std::numeric_limits<float>::max();
                }
                const glm::u8vec4 flat = uniform ? painter(dist, p0) : glm::u8vec4 {};
                for (uint32_t y = from.y; y < to.y; ++y) {
                    auto* out = reinterpret_cast<glm::u8vec4*>(data) + size_t(y) * size.x + from.x;
                    for (uint32_t x = from.x; x < to.x; ++x) {
                        if (uniform) {
                            *out++ = flat;
                            continue;
                        }
                        const glm::vec2 p = lo + (glm::vec2(x, y) + 0.5f) * texel;
                        for (size_t i = 0; i < shapes.size(); ++i) {
                            if (reaches[i] != Reach::EDGE) continue;
                            float d = std::numeric_limits<float>::max();
                            for (uint32_t k : nearParts[i]) d = glm::min(d, sd(shapes[i]->parts[k], p));
                            dist[i] = d;
                        }
                        *out++ = painter(dist, p);
                    }
                }
            }
        }
    };
    if (size.x * size.y < 4000) {
        tileRows(0, tiles.y);
    } else {
        // tile rows over the pool's workers; the web build has none, there the waiting thread does it all
        AThreadPool::global().parallel(0u, tiles.y, tileRows).waitForAll();
    }

    return { .image = std::move(image), .origin = lo, .size = glm::vec2(size) * texel };
}

ShapeTexture rasterize(IRenderer& render, const std::vector<SdLayer>& layers, float scale) {
    auto painted = paint(layers, scale);
    if (painted.size == glm::vec2(0)) return {};
    ShapeTexture result { .texture = render.getNewTexture(), .origin = painted.origin, .size = painted.size };
    result.texture->setImage(painted.image);
    return result;
}

void drawShape(IRenderer& render, const ShapeTexture& shape) {
    if (!shape.texture) return;
    render.rectangle(ATexturedBrush { .texture = shape.texture, .imageRendering = ImageRendering::SMOOTH }, shape.origin,
                     shape.size);
}

}   // namespace kn::draw
// Kuni was here 😸
