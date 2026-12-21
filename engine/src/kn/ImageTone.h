#pragma once

#include <AUI/Common/AStringView.h>
#include <AUI/Image/AImage.h>

namespace kn {

/// The pixels of `image` with the tone of its cache key applied (`@mono`, `@sepia`, `@multiply`, `@halo` of
/// kn/ImageCache.h). An empty tone leaves the picture as it is, nullptr stays nullptr.
_<AImage> tone(_<AImage> image, AStringView tone);

}   // namespace kn
// Kuni was here 😸
