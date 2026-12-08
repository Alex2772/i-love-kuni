// A drawn sound (a lettering picture, GameView::drawOnomatopoeia) gets a white rim under its black ink: black «ВЖЖЖ» on the
// dark build frame of the cabinet was unreadable (w23 e, the pessimist reader). The rim is the halo tone of the picture
// (kn::ImageCache::haloKey): white wherever the ink is, and a few pixels past it.
#include <gtest/gtest.h>

#include <kn/ImageCache.h>

namespace {

/// Alpha of the pixel `i` of an RGBA8 entry.
std::uint8_t alphaAt(const kn::ImageCache::Entry& e, size_t i) {
    return reinterpret_cast<const AFormattedImage<APixelFormat::RGBA_BYTE>&>(*e.image).begin()[i].a;
}

}   // namespace

TEST(Story, DrawnSoundsHaveAWhiteRimUnderTheInk) {
    for (const char* id : { "onomatopoeia/vzhzh_1", "onomatopoeia/bam_1" }) {
        const AString ink = kn::ImageCache::multiplyKey(id), halo = kn::ImageCache::haloKey(ink);
        kn::ImageCache cache;
        cache.preload({ ink, halo });
        const auto* i = cache.peek(ink);
        const auto* h = cache.peek(halo);
        ASSERT_TRUE(i && i->image && h && h->image) << id;
        ASSERT_EQ(i->image->size(), h->image->size()) << id;
        const size_t n = size_t(i->image->width()) * i->image->height();
        size_t inked = 0, rimmed = 0, uncovered = 0;
        for (size_t k = 0; k < n; ++k) {
            const auto a = alphaAt(*i, k), r = alphaAt(*h, k);
            if (a > 128) ++inked;
            if (r > 128) ++rimmed;
            if (a > 128 && r < 255) ++uncovered;
        }
        EXPECT_GT(inked, 0u) << id;
        EXPECT_EQ(uncovered, 0u) << id << ": ink without the white rim under it";
        EXPECT_GT(rimmed, inked + inked / 5) << id << ": the rim does not reach past the ink";
    }
}
