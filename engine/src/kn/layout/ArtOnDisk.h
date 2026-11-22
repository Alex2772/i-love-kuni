#pragma once
// Art hints straight from data/img (no decoding): for checks of the whole story without a window.

#include "kn/layout/PageLayout.h"

namespace kn::layout {

/// Size of `data/img/<id>.webp` from its header (png/jpg are not used by the story), empty if missing or unreadable.
[[nodiscard]] AOptional<glm::uvec2> imageFileSize(const AString& id);

/// ArtLookup over data/img with a cache: the same hints the game gets from ImageCache after preload.
[[nodiscard]] ArtLookup artOnDisk();

}   // namespace kn::layout
