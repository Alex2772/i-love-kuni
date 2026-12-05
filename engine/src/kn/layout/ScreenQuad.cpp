#include "kn/layout/ScreenQuad.h"

#include <cmath>

namespace kn::layout {

Corners turnedRect(glm::vec2 center, glm::vec2 size, float degrees) {
    const float a = glm::radians(degrees), co = std::cos(a), si = std::sin(a);
    const glm::vec2 h = size * 0.5f;
    Corners q;
    for (size_t i = 0; i < q.size(); ++i) {
        const glm::vec2 c((i == 0 || i == 3) ? -h.x : h.x, i < 2 ? -h.y : h.y);
        q[i] = center + glm::vec2(c.x * co - c.y * si, c.x * si + c.y * co);
    }
    return q;
}

glm::vec2 contentSize(const Corners& q) {
    return { (glm::distance(q[0], q[1]) + glm::distance(q[3], q[2])) * 0.5f,
             (glm::distance(q[0], q[3]) + glm::distance(q[1], q[2])) * 0.5f };
}

glm::mat4 rectToQuad(glm::vec2 size, const Corners& q) {
    // the unit square onto the quad (Heckbert, «Fundamentals of Texture Mapping», 2.2.3)
    const glm::vec2 d1 = q[1] - q[2], d2 = q[3] - q[2], d3 = q[0] - q[1] + q[2] - q[3];
    const float den = d1.x * d2.y - d2.x * d1.y;
    const float g = den == 0 ? 0 : (d3.x * d2.y - d2.x * d3.y) / den;
    const float h = den == 0 ? 0 : (d1.x * d3.y - d3.x * d1.y) / den;
    const glm::vec2 u = q[1] - q[0] + g * q[1];   // per unit of x
    const glm::vec2 v = q[3] - q[0] + h * q[3];   // per unit of y
    // (x, y) -> ((u x' + v y' + q0) / (g x' + h y' + 1)), x' = x / size.x, y' = y / size.y; glm is column-major
    glm::mat4 m(0.f);
    m[0] = glm::vec4(u / size.x, 0, g / size.x);
    m[1] = glm::vec4(v / size.y, 0, h / size.y);
    m[2] = glm::vec4(0, 0, 1, 0);
    m[3] = glm::vec4(q[0], 0, 1);
    return m;
}

glm::vec2 centerOf(const Corners& q) { return (q[0] + q[1] + q[2] + q[3]) * 0.25f; }

bool insideQuad(const Corners& q, glm::vec2 p) {
    bool neg = false, pos = false;
    for (size_t i = 0; i < q.size(); ++i) {
        const glm::vec2 a = q[i], b = q[(i + 1) % q.size()];
        const float cross = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
        neg = neg || cross < 0;
        pos = pos || cross > 0;
    }
    return !(neg && pos);
}

}   // namespace kn::layout
