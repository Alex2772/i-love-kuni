// kn::oggLength: how long a Vorbis file plays, by its header and its last page (kn::credits times the roll by it).
#include <gtest/gtest.h>

#include "kn/Audio.h"

#include <string>

namespace {

/// An Ogg page header: "OggS", version, type, the granule position (little-endian), then the rest of the 27 bytes.
std::string page(uint64_t granule) {
    std::string p = "OggS";
    p += '\0';
    p += '\0';
    for (int i = 0; i < 8; ++i) p += char((granule >> (8 * i)) & 0xFF);
    p.resize(27, '\0');
    return p;
}

/// The identification header of Vorbis: "\x01vorbis", version (4), channels (1), the sample rate (4).
std::string vorbis(uint32_t rate) {
    std::string h = "\x01vorbis";
    h += std::string(4, '\0');
    h += char(2);
    for (int i = 0; i < 4; ++i) h += char((rate >> (8 * i)) & 0xFF);
    return h;
}

AOptional<std::chrono::milliseconds> length(const std::string& file) {
    return kn::oggLength(std::as_bytes(std::span(file.data(), file.size())));
}

}   // namespace

TEST(OggLength, IsTheLastGranuleOverTheRate) {
    const std::string file = page(0) + vorbis(44100) + std::string(100, 'x') + page(44100 * 3) + "data" +
                             page(44100 * 60 + 22050) + "tail";
    EXPECT_EQ(length(file), std::chrono::milliseconds(60'500));
}

TEST(OggLength, NothingWithoutVorbisOrPages) {
    EXPECT_FALSE(length("not an ogg file at all"));
    EXPECT_FALSE(length(page(0) + "OpusHead" + page(48000)));
    EXPECT_FALSE(length(vorbis(0) + page(100)));
}
