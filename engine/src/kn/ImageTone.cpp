// The tones a picture is drawn in (kn/ImageCache.h): pixel loops over a whole picture, built with optimization in a
// Debug build too (engine/CMakeLists.txt). Nothing in them is stepped through, and at -O0 every std::max and
// glm::clamp is a call: the white rim of a sound lettering took half a second, and the page waited for it.
#include "ImageTone.h"

#include <algorithm>
#include <cstdint>
#include <span>
#include <vector>

namespace kn {

namespace {

using Pixels = AFormattedImage<APixelFormat::RGBA_BYTE>;
using Color = Pixels::Color;

/// Everything lighter than this is the paper a lettering was drawn on (239..252 at its corners), not ink.
constexpr float PAPER = 225.f;

/// `out` is `in` grown by `radius` values on both sides, cut at its ends: the greatest of `in` in `[x - radius, x + radius]`
/// at every `x`, in time linear in the length (the greatest value of every window costs `radius`: 17 at the width of a
/// lettering picture). `fromStart` and `toEnd` are scratch as long as `in`.
void grow(std::span<const std::uint8_t> in, int radius, std::span<std::uint8_t> out, std::span<std::uint8_t> fromStart,
          std::span<std::uint8_t> toEnd) {
    const int length = int(in.size());
    const int window = 2 * radius + 1;
    // van Herk / Gil / Werman: the greatest value from the start of every block of `window` values down to each value,
    // and from each value to the end of its block; a whole window lies in two neighbouring blocks and is the greater of
    // the two halves that cover it
    for (int begin = 0; begin < length; begin += window) {
        const int end = std::min(begin + window, length);
        std::uint8_t run = 0;
        for (int x = begin; x < end; ++x) fromStart[size_t(x)] = run = std::max(run, in[size_t(x)]);
        run = 0;
        for (int x = end - 1; x >= begin; --x) toEnd[size_t(x)] = run = std::max(run, in[size_t(x)]);
    }
    for (int x = 0; x < length; ++x) {
        const int first = std::max(0, x - radius), last = std::min(length - 1, x + radius);
        // a window cut by an end of the row may lie inside one block: there the two halves do not cover exactly it
        out[size_t(x)] = last - first + 1 == window ? std::max(toEnd[size_t(first)], fromStart[size_t(last)])
                                                    : *std::max_element(in.begin() + first, in.begin() + last + 1);
    }
}

/// The white rim under the ink of a lettering (`@halo`, ImageCache::haloKey): white wherever the ink is, a few pixels
/// past it too, so a sound drawn over dark art reads (w23 e, the pessimist reader: black «ВЖЖЖ» on the dark build frame).
void halo(Pixels& picture) {
    const int w = int(picture.width()), h = int(picture.height());
    if (w == 0 || h == 0) return;
    const int r = std::max(2, w / 70);
    std::vector<std::uint8_t> ink(size_t(w) * h), wide(size_t(w) * h), tall(size_t(w) * h), scratch(2 * size_t(std::max(w, h)));
    const auto fromStart = std::span(scratch).first(size_t(std::max(w, h))), toEnd = std::span(scratch).last(size_t(std::max(w, h)));
    {
        size_t i = 0;
        for (const auto& p : picture) {
            const float l = 0.299f * p.r + 0.587f * p.g + 0.114f * p.b;
            ink[i++] = std::uint8_t(glm::clamp((PAPER - l) / PAPER, 0.f, 1.f) * 255.f);
        }
    }
    for (int y = 0; y < h; ++y) {   // the rows
        const auto row = std::span(ink).subspan(size_t(y) * size_t(w), size_t(w));
        grow(row, r, std::span(wide).subspan(size_t(y) * size_t(w), size_t(w)), fromStart, toEnd);
    }
    // the columns: each read into a scratch row, so that every pass goes through memory in order
    std::vector<std::uint8_t> column(size_t(h), 0);
    for (int x = 0; x < w; ++x) {
        for (int y = 0; y < h; ++y) column[size_t(y)] = wide[size_t(y) * size_t(w) + size_t(x)];
        grow(column, r, std::span(tall).subspan(size_t(x) * size_t(h), size_t(h)), fromStart, toEnd);
    }
    size_t i = 0;
    for (auto& p : picture) {
        p.r = p.g = p.b = 255;
        p.a = std::uint8_t(std::min(255, tall[size_t(i % size_t(w)) * size_t(h) + i / size_t(w)] * 2));   // a solid rim even around the soft edge of the brush
        ++i;
    }
}

}   // namespace

_<AImage> tone(_<AImage> image, AStringView tone) {
    if (!image) return nullptr;
    if (tone.empty()) return image;
    if (image->format() != APixelFormat::RGBA_BYTE) {
        // normalize to RGBA8 so we can process pixels
        auto out = _new<AImage>(image->size(), APixelFormat::RGBA_BYTE);
        image->convert<APixelFormat::RGBA_BYTE>([&](const auto& view) {
            std::copy(view.begin(), view.end(), reinterpret_cast<Pixels&>(*out).begin());
        });
        image = std::move(out);
    }
    auto& f = reinterpret_cast<Pixels&>(*image);
    if (tone == "halo") {
        halo(f);
        return image;
    }
    if (tone == "multiply") {
        // lettering on white paper as black ink whose alpha is its darkness: drawn over the art with normal blending it
        // is MULTIPLY for black-and-white ink (white paper changes nothing, black ink darkens what lies under it)
        // The paper of the generated lettering is not pure white (239..252 at the corners): as ink it was a grey
        // patch around the word (letterer: «CLICK», «БАМ» on the white room). Everything this light is paper (PAPER)
        for (auto& p : f) {
            const float l = 0.299f * p.r + 0.587f * p.g + 0.114f * p.b;
            p.a = std::uint8_t(glm::clamp((PAPER - l) / PAPER, 0.f, 1.f) * 255.f);
            p.r = p.g = p.b = 0;
        }
        return image;
    }
    for (auto& p : f) {
        float l = (0.299f * p.r + 0.587f * p.g + 0.114f * p.b) / 255.f;
        if (tone == "mono") {
            // manga-like: slight contrast boost
            l = glm::clamp((l - 0.5f) * 1.15f + 0.5f, 0.f, 1.f);
            p.r = p.g = p.b = std::uint8_t(l * 255);
        } else if (tone == "sepia") {
            p.r = std::uint8_t(glm::clamp(l * 1.07f, 0.f, 1.f) * 255.f);
            p.g = std::uint8_t(glm::clamp(l * 0.93f, 0.f, 1.f) * 255.f);
            p.b = std::uint8_t(glm::clamp(l * 0.74f, 0.f, 1.f) * 255.f);
        }
    }
    return image;
}

}   // namespace kn
// Kuni was here 😸
