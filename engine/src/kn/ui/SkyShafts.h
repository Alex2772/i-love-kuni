#pragma once

namespace kn::ui {

/// Light from beyond the upper-left corner, in the sky shader's coordinates.
inline constexpr auto SKY_SHAFTS_GLSL = R"(
float skyShafts(vec2 q, float t) {
    vec2 v = q + vec2(0.25, 0.35);
    float ang = atan(v.x, v.y), dist = length(v);
    vec3 f = vec3(0.0, 1.0, 2.0);
    vec3 a = 0.42 + 0.28 * f + 0.05 * sin(t * (0.023 + 0.009 * f) + f * 2.1);
    vec3 x = (ang - a) / (0.13 - 0.03 * f);
    vec3 breathe = 0.7 + 0.3 * sin(t * (0.05 + 0.02 * f) + f * 1.7);
    float light = dot(exp(-x * x) * breathe, 1.0 - 0.3 * f);
    light *= 0.85 + 0.15 * sin(ang * 47.0 + t * 0.08) * sin(ang * 23.0 - t * 0.05);
    return light * exp(-dist * 0.75) * smoothstep(0.0, 0.25, dist);
}
)";

}   // namespace kn::ui
