#pragma once

/// Antialiased vector shapes rasterized on the CPU. The renderer has no polygon fill and its rounded rects have hard
/// edges, so bubbles are drawn as signed distance fields into a texture once per bubble.

#include <AUI/Image/AImage.h>
#include <AUI/Render/IRenderer.h>

#include <variant>
#include <vector>

namespace kn::draw {

struct SdEllipse {
    glm::vec2 center, radius;
};
struct SdTriangle {
    glm::vec2 a, b, c;
};
/// A stroke of a pen: the segment a–b with round ends, `radius` wide on each side (the pencil of the tic-tac-toe paper).
struct SdCapsule {
    glm::vec2 a, b;
    float radius;
};
using SdPrimitive = std::variant<SdEllipse, SdTriangle, SdCapsule>;

/// Union of primitives (one silhouette: an ellipse with its tail, a burst with its spikes, ...).
struct SdShape {
    std::vector<SdPrimitive> parts;
    float distance(glm::vec2 p) const;
};

/// One coat of paint, layers are composited in order.
struct SdLayer {
    const SdShape* shape;
    AColor color;
    float grow = 0;              // > 0: the silhouette inflated by `grow` px (an outline under the fill)
    float ring = 0;              // > 0: only a line of this width along the silhouette edge
    float dash = 0, gap = 0;     // dashed ring (lengths along the edge, px; fitted to a whole number of dashes)
};

/// The layers painted into an image, before it goes to the GPU (the tests look at it).
struct ShapeImage {
    AImage image;
    glm::vec2 origin {}, size {};   // where to draw it, in the shapes' coordinates
};

struct ShapeTexture {
    _<ITexture> texture;
    glm::vec2 origin {}, size {};   // where to draw it, in the shapes' coordinates
};

/// Paints `layers` at `scale` texels per unit.
[[nodiscard]] ShapeImage paint(const std::vector<SdLayer>& layers, float scale = 1.f);

/// Rasterizes `layers` at `scale` texels per unit and uploads the result.
ShapeTexture rasterize(IRenderer& render, const std::vector<SdLayer>& layers, float scale = 1.f);

/// Draws a texture made by `rasterize`.
void drawShape(IRenderer& render, const ShapeTexture& shape);

}   // namespace kn::draw
