#pragma once
// A screen of the art (text on a monitor, a phone) set by its four corners (`screenCorners`, `--edit`): the author drags
// them onto the screen as the art draws it in perspective (2026-12-04). The engine lays the screen out in a plain
// rectangle and draws it through the projective map of that rectangle onto the four corners.

#include <glm/glm.hpp>

#include <array>

namespace kn::layout {

/// The corners of a screen: top-left, top-right, bottom-right, bottom-left (as kn::Quad).
using Corners = std::array<glm::vec2, 4>;

/// The four corners of a rectangle with `center` and `size`, turned by `degrees` clockwise around its center.
[[nodiscard]] Corners turnedRect(glm::vec2 center, glm::vec2 size, float degrees);

/// The size of the plain rectangle a screen is laid out in: the mean width of its top and bottom edges, the mean
/// height of its sides.
[[nodiscard]] glm::vec2 contentSize(const Corners& q);

/// The projective map of the rectangle (0, 0)..`size` onto `q`: (0, 0) goes to q[0], (size.x, 0) to q[1], `size` to
/// q[2], (0, size.y) to q[3]. As a renderer transform: a point (x, y, 0, 1) comes out with w != 1, the GPU divides.
[[nodiscard]] glm::mat4 rectToQuad(glm::vec2 size, const Corners& q);

/// The mean of the corners.
[[nodiscard]] glm::vec2 centerOf(const Corners& q);

/// True when `p` lies inside the convex quad `q` (either winding).
[[nodiscard]] bool insideQuad(const Corners& q, glm::vec2 p);

}   // namespace kn::layout
