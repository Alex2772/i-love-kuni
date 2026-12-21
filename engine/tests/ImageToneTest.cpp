// The white rim under a sound lettering (the "halo" tone, kn/ImageTone.cpp) is the ink grown by a few pixels in every
// direction. The rim is found in time linear in the picture: unoptimised and looking at every pixel of every window it
// took half a second, and the page waited for it before it turned. That fast search must give exactly what the slow
// one does, at the ends of the rows and of the columns too.
#include <gtest/gtest.h>

#include "kn/ImageTone.h"

#include <algorithm>
#include <cstdint>

using namespace kn;

namespace {

using Pixels = AFormattedImage<APixelFormat::RGBA_BYTE>;
using Color = Pixels::Color;

/// A lettering of white paper with black ink where `inked(x, y)` says.
_<AImage> lettering(int w, int h, bool (*inked)(int, int)) {
    auto image = _new<AImage>(glm::uvec2(w, h), APixelFormat::RGBA_BYTE);
    auto& pixels = reinterpret_cast<Pixels&>(*image);
    size_t i = 0;
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            pixels.begin()[i++] = inked(x, y) ? Color { 0, 0, 0, 255 } : Color { 255, 255, 255, 255 };
        }
    }
    return image;
}

/// Ink here and there (a pattern that depends on both coordinates), with strokes along the four ends of the picture,
/// where the windows of the search are cut.
bool scattered(int x, int y) {
    return (x * 7 + y * 13 + x * y) % 11 == 0 || x == 0 || y == 0 || (x * 3 + y) % 37 == 0;
}

bool everywhere(int, int) { return true; }
bool nowhere(int, int) { return false; }

}   // namespace

// the radius kn::tone takes is w / 70 (at least 2), its window 2r + 1 wide: widths around the multiples of the window
// and heights from a line to a strip
TEST(ImageTone, HaloIsTheInkGrownByTheRadius) {
    for (const int w : { 1, 2, 70, 99, 140, 141, 209, 210, 211, 350 }) {
        const int r = std::max(2, w / 70);
        for (const int h : { 1, 2, 5, 17, 40 }) {
            for (const auto inked : { scattered, everywhere, nowhere }) {
                const auto image = lettering(w, h, inked);
                const auto rimmed = tone(_new<AImage>(*image), "halo");
                ASSERT_NE(rimmed, nullptr);
                const auto& pixels = reinterpret_cast<Pixels&>(*rimmed);
                size_t i = 0;
                for (int y = 0; y < h; ++y) {
                    for (int x = 0; x < w; ++x, ++i) {
                        bool near = false;   // ink within r pixels of (x, y): the slow search
                        for (int dy = -r; dy <= r && !near; ++dy) {
                            for (int dx = -r; dx <= r; ++dx) {
                                const int sx = x + dx, sy = y + dy;
                                if (sx >= 0 && sx < w && sy >= 0 && sy < h && inked(sx, sy)) {
                                    near = true;
                                    break;
                                }
                            }
                        }
                        const auto& p = pixels.begin()[i];
                        EXPECT_EQ(p.a, near ? 255 : 0) << w << "x" << h << " at " << x << ", " << y;
                        EXPECT_TRUE(p.r == 255 && p.g == 255 && p.b == 255) << "the rim is white";
                    }
                }
            }
        }
    }
}

TEST(ImageTone, AnEmptyToneAndNoToneChangeNothing) {
    const auto image = lettering(70, 40, scattered);
    EXPECT_EQ(tone(image, ""), image);
    EXPECT_EQ(tone(nullptr, "halo"), nullptr);
    EXPECT_EQ(tone(image, "sepia")->size(), image->size());
}
