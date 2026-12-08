// Every ogg in data/music and data/sound must be 44100 Hz stereo, like the synthesized ones. A hand-recorded mono 48 kHz
// kuni_purr_loop.ogg played at double speed and a higher pitch (EDITS.md): the engine does not resample or upmix.
#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <algorithm>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "repo root not found above " << fs::current_path();
    return {};
}

}   // namespace

TEST(Audio, AllOggAre44100Stereo) {
    const auto root = repoRoot();
    int checked = 0;
    for (const char* dir : { "data/music", "data/sound" }) {
        for (const auto& e : fs::directory_iterator(root / dir)) {
            if (e.path().extension() != ".ogg") continue;
            std::ifstream f(e.path(), std::ios::binary);
            std::vector<unsigned char> head(512);
            f.read(reinterpret_cast<char*>(head.data()), head.size());
            head.resize(f.gcount());
            const std::string needle = "\x01vorbis";
            auto it = std::search(head.begin(), head.end(), needle.begin(), needle.end());
            ASSERT_NE(it, head.end()) << e.path() << ": no vorbis header";
            const unsigned char* h = &*it + 7;   // version u32, channels u8, rate u32
            const unsigned channels = h[4];
            const uint32_t rate = h[5] | (h[6] << 8) | (h[7] << 16) | (uint32_t(h[8]) << 24);
            EXPECT_EQ(channels, 2u) << e.path().filename() << ": must be stereo (mono plays at double speed)";
            EXPECT_EQ(rate, 44100u) << e.path().filename() << ": must be 44100 Hz";
            ++checked;
        }
    }
    EXPECT_GT(checked, 20);
}
