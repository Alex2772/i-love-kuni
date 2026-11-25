// The packs of the game's files (kn/Resources.h): a ZIP gives back exactly what was put into it, stored or deflated,
// whole or its head; bin/data-*.zip of the build are data/; the nudity is in extras/ only (tools/art/split_extras.py).
#include <gtest/gtest.h>

#include <AUI/IO/AFileInputStream.h>
#include <AUI/IO/AFileOutputStream.h>
#include <AUI/IO/AIOException.h>
#include <AUI/Json/AJson.h>
#include <AUI/Platform/AProcess.h>
#include <AUI/Util/Archive.h>

#include <cstdint>
#include <random>

#include "kn/Paths.h"
#include "kn/Resources.h"

using namespace kn;

namespace {

APath scratch(AStringView name) {
    auto dir = APath::getDefaultPath(APath::TEMP).file("kn-resources-test");
    dir.makeDirs();
    return dir.file(AString(name));
}

/// Bytes a deflate can't shrink, longer than one chunk of the reader.
AByteBuffer noise(size_t size) {
    std::mt19937 random(2772);
    AByteBuffer out;
    out.resize(size);
    for (size_t i = 0; i < size; ++i) out.data()[i] = char(random());
    return out;
}

AByteBuffer text(std::string_view s) { return AByteBuffer(s.data(), s.size()); }

/// The author's work files a pack leaves out (cmake/PackSkip.cmake, KN_PACK_SKIP): backups of retouched art (*~), Krita
/// autosaves (*-autosave.kra) and dotfiles. `path` is relative to the packed folder.
bool packSkips(const AString& path) {
    if (path.endsWith("~") || path.endsWith("-autosave.kra")) return true;
    return path.startsWith(".") || path.contains("/.");
}

bool same(const AByteBuffer& a, const AByteBuffer& b) {
    return a.size() == b.size() && std::equal(a.data(), a.data() + a.size(), b.data());
}

/// A ZIP of stored entries, as a packer without compression writes it (the CRC is not checked by the reader).
void writeStoredZip(const APath& file, const std::vector<std::pair<std::string, AByteBuffer>>& entries) {
    AByteBuffer zip, directory;
    auto le = [](AByteBuffer& to, std::uint32_t v, size_t bytes) {
        for (size_t i = 0; i < bytes; ++i) to << char(v >> (8 * i));
    };
    for (const auto& [name, data] : entries) {
        const auto at = std::uint32_t(zip.size());
        le(zip, 0x04034b50, 4);
        le(zip, 20, 2), le(zip, 0, 2), le(zip, 0, 2), le(zip, 0, 4), le(zip, 0, 4);
        le(zip, std::uint32_t(data.size()), 4), le(zip, std::uint32_t(data.size()), 4);
        le(zip, std::uint32_t(name.size()), 2), le(zip, 0, 2);
        zip.write(name.data(), name.size());
        zip.write(data.data(), data.size());

        le(directory, 0x02014b50, 4);
        le(directory, 20, 2), le(directory, 20, 2), le(directory, 0, 2), le(directory, 0, 2), le(directory, 0, 4);
        le(directory, 0, 4), le(directory, std::uint32_t(data.size()), 4), le(directory, std::uint32_t(data.size()), 4);
        le(directory, std::uint32_t(name.size()), 2), le(directory, 0, 2), le(directory, 0, 2);
        le(directory, 0, 2), le(directory, 0, 2), le(directory, 0, 4), le(directory, at, 4);
        directory.write(name.data(), name.size());
    }
    const auto directoryAt = std::uint32_t(zip.size());
    zip.write(directory.data(), directory.size());
    le(zip, 0x06054b50, 4);
    le(zip, 0, 2), le(zip, 0, 2), le(zip, std::uint32_t(entries.size()), 2), le(zip, std::uint32_t(entries.size()), 2);
    le(zip, std::uint32_t(directory.size()), 4), le(zip, directoryAt, 4), le(zip, 0, 2);
    AFileOutputStream(file).write(zip.data(), zip.size());
}

void expectEntries(const res::Pack& pack, const AByteBuffer& big) {
    EXPECT_TRUE(pack.contains("lang/en.txt"));
    EXPECT_TRUE(pack.contains("img/ch1/big.bin"));
    EXPECT_FALSE(pack.contains("img/ch1"));   // a folder is not a file
    EXPECT_FALSE(pack.contains("img/none.webp"));
    EXPECT_TRUE(same(pack.read("lang/en.txt"), text("Папик = Daddy\n")));
    EXPECT_TRUE(same(pack.read("img/ch1/big.bin"), big));
    const auto head = pack.read("img/ch1/big.bin", 30);
    EXPECT_TRUE(same(head, AByteBuffer(big.data(), 30)));
    EXPECT_EQ(pack.read("lang/en.txt", 1000).size(), text("Папик = Daddy\n").size());   // a head longer than the file
    EXPECT_THROW((void) pack.read("img/none.webp"), AIOException);
}

}   // namespace

TEST(Resources, DeflatedZip) {
    const auto big = noise(700 * 1024);
    const auto file = scratch("deflated.zip");
    {
        aui::archive::zip::Writer zip(std::make_unique<AFileOutputStream>(file));
        zip.openFileInZip("lang/en.txt", [](IOutputStream& o) { o << text("Папик = Daddy\n"); });
        zip.openFileInZip("img/ch1/big.bin", [&](IOutputStream& o) { o.write(big.data(), big.size()); });
    }
    expectEntries(*res::Pack::zip(file), big);
}

TEST(Resources, StoredZip) {
    const auto big = noise(300 * 1024);
    const auto file = scratch("stored.zip");
    writeStoredZip(file, { { "img/ch1/", {} }, { "./lang/en.txt", text("Папик = Daddy\n") }, { "img/ch1/big.bin", big } });
    expectEntries(*res::Pack::zip(file), big);
}

TEST(Resources, NotAZip) {
    const auto file = scratch("not.zip");
    AFileOutputStream(file) << text("Kuni was here");
    EXPECT_THROW((void) res::Pack::zip(file), AIOException);
}

TEST(Resources, GameFilesAreThere) {
    EXPECT_TRUE(res::exists("fonts/Heroika-Regular.otf"));
    EXPECT_TRUE(res::exists("lang/en.txt"));
    EXPECT_FALSE(res::exists("img/kuni_was_here.webp"));
    EXPECT_THROW((void) res::read("img/kuni_was_here.webp"), AIOException);
    const auto bytes = AByteBuffer::fromStream(res::url("lang/en.txt").open());
    EXPECT_TRUE(same(bytes, AByteBuffer::fromStream(AFileInputStream(dataDir().file("lang/en.txt")))));
}

/// The packs of data/ next to the test (cmake/Pack.cmake: a Release build has them, a Debug one after `-t kn_packs`).
static AVector<_unique<res::Pack>> openDataZips() {
    AVector<_unique<res::Pack>> zips;
    for (const auto& file : res::dataZips()) zips << res::Pack::zip(file);
    return zips;
}

/// bin/data-*.zip have every file of data/, byte for byte, under its path in data/, each in one pack only.
TEST(Resources, DataZipsAreDataFolder) {
    const auto zips = openDataZips();
    if (zips.empty()) GTEST_SKIP() << "no data-*.zip next to the test";
    const auto folder = res::Pack::folder(dataDir());
    size_t files = 0;
    for (const auto& f : dataDir().listDir(AFileListFlags::REGULAR_FILES | AFileListFlags::RECURSIVE)) {
        const auto path = f.relativelyTo(dataDir());
        if (packSkips(path)) continue;   // the author's Krita autosave in data/img broke it (w17 d)
        const auto in = std::count_if(zips.begin(), zips.end(), [&](const auto& z) { return z->contains(path); });
        ASSERT_EQ(in, 1) << path << " is in " << in << " packs: rebuild them (-t kn_packs)";
        const auto& zip = *std::find_if(zips.begin(), zips.end(), [&](const auto& z) { return z->contains(path); });
        EXPECT_TRUE(same(zip->read(path), folder->read(path))) << path << " differs in " << zip->describe() << ": rebuild it";
        ++files;
    }
    EXPECT_GT(files, 100u);
}

/// Every picture of data/ is a still WebP: the engine's decoder does not read an animated one, and the picture is just
/// not there in the game. An editor saves a retouch so even with one frame (ch4/clicker_papik_punch, 2026-11-25): the
/// VP8X chunk then has its animation flag and an ANIM chunk follows.
TEST(Resources, PicturesAreStillWebp) {
    size_t pictures = 0;
    for (const auto& f : dataDir().listDir(AFileListFlags::REGULAR_FILES | AFileListFlags::RECURSIVE)) {
        const auto path = f.relativelyTo(dataDir());
        if (packSkips(path) || !path.endsWith(".webp")) continue;
        const auto bytes = AByteBuffer::fromStream(AFileInputStream(f));
        const std::string_view head(bytes.data(), std::min<size_t>(bytes.size(), 21));
        ASSERT_TRUE(head.size() == 21 && head.starts_with("RIFF") && head.substr(8, 4) == "WEBP") << path << " is not a WebP";
        constexpr char ANIMATION = 0x02;   // of the VP8X flags
        EXPECT_FALSE(head.substr(12, 4) == "VP8X" && (head[20] & ANIMATION))
            << path << " is an animated WebP, the game does not load it; save it still: python3 -c \"from PIL import Image; "
            << "p='data/" << path << "'; Image.open(p).convert('RGBA').save(p, quality=92, alpha_quality=100)\"";
        ++pictures;
    }
    EXPECT_GT(pictures, 100u);
}

/// The author's work files in data/ are not the game's: no pack has them and DataZipsAreDataFolder does not ask for
/// them (a Krita autosave in data/img/ch5 failed it, w17 d).
TEST(Resources, PackSkipsTheAuthorsWorkFiles) {
    EXPECT_TRUE(packSkips("img/ch5/.kitchen_shirt_tail.webp-autosave.kra"));
    EXPECT_TRUE(packSkips("img/ch5/kitchen_shirt_tail.webp~"));
    EXPECT_TRUE(packSkips(".hidden"));
    EXPECT_FALSE(packSkips("img/ch5/kitchen_shirt_tail.webp"));
    EXPECT_FALSE(packSkips("lang/en.txt"));
    const auto zips = openDataZips();
    if (zips.empty()) GTEST_SKIP() << "no data-*.zip next to the test";
    for (const auto& f : dataDir().listDir(AFileListFlags::REGULAR_FILES | AFileListFlags::RECURSIVE)) {
        const auto path = f.relativelyTo(dataDir());
        if (!packSkips(path)) continue;
        for (const auto& zip : zips) {
            EXPECT_FALSE(zip->contains(path)) << path << " is a work file, cmake/PackSkip.cmake leaves it out of " << zip->describe();
        }
    }
}
