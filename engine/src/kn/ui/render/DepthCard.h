#pragma once

#include <AUI/GL/Program.h>
#include <AUI/GL/Texture2D.h>
#include <AUI/GL/Vao.h>
#include <AUI/Render/IRenderer.h>
#include <array>
#include "kn/ImageCache.h"

namespace kn::ui {

/// A glossy card with a depth-mapped illustration.
class DepthCard {
public:
    DepthCard();

    static bool isPage(const Page& page) { return !page.panels.empty() && page.panels.front().depthCard.hasValue(); }
    static constexpr size_t TEXTURE_COUNT = 3;
    using Images = std::array<_<AImage>, TEXTURE_COUNT>;
    static std::array<AString, TEXTURE_COUNT> keys(AStringView stem);
    static AString fallbackKey(const DepthCardArt& art) { return ImageCache::resourceKey(art.fallback); }

    void draw(IRenderer& render, glm::vec2 center, glm::vec2 size, glm::vec2 tilt,
              bool fixedFrame, const Images& images);

private:
    struct UniformLocations {
        int32_t transform, center, size, rotation, frameRotation, tilt, eye, hasDepth, hasNormal;
    };
    gl::Program mProgram;
    UniformLocations mUniforms {};
    gl::Vao mQuad;
    enum TextureSlot { COLOR, DEPTH, NORMAL };
    std::array<gl::Texture2D, TEXTURE_COUNT> mTextures;
    Images mUploaded;
};

} // namespace kn::ui
