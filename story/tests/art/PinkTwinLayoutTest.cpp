// A `_pink` twin (Moment::KUNI_KEPT_PINK_HAIR) is the same picture with pink hair ends, shown instead of its source
// after the cabinet. Its layout is its own data/img/<id>_pink.json: when its entry in docs/art missed the source's
// `- screen:`, the phone of the pink route showed no screen at all (05_beforeparty/05_one_shirt/k_alone_send_pink, author 2026-12-04: «на этой
// панели куда-то уехал экран»), and six twins lost the source's `- avoid:` (bubbles free to land on faces). Since then
// tools/art/generate.py (inherit_twin_layout) gives a twin every layout field its entry does not set; this test holds
// the json files to it.
#include <gtest/gtest.h>

#include <AUI/Json/AJson.h>

#include "kn/Paths.h"

namespace {

AJson layoutOf(const APath& file) {
    const auto text = kn::readTextFile(file);
    return AJson::fromBuffer(AByteBufferView(text.data(), text.size()));
}

/// A field of the layout as text; empty when it is missing or empty.
AString fieldOf(const AJson& layout, AStringView key) {
    if (!layout.contains(AString(key))) return {};
    const auto text = AJson::toString(layout[AString(key)]);
    return text == "[]" || text == "{}" ? AString {} : text;
}

}   // namespace

TEST(PinkTwin, KeepsTheLayoutOfItsSource) {
    const auto img = kn::dataDir() / "img";
    size_t twins = 0;
    for (const auto& file : img.listDir(AFileListFlags::REGULAR_FILES | AFileListFlags::RECURSIVE)) {
        const AString name = file.filename();
        if (!name.endsWith("_pink.json")) continue;
        const auto source = file.parent() / (name.substr(0, name.length() - std::string_view("_pink.json").size()) + ".json");
        if (!source.isRegularFileExists()) continue;
        ++twins;
        const auto from = layoutOf(source), twin = layoutOf(file);
        for (AStringView key : { "screen", "avoid", "anchors", "censor" }) {
            if (fieldOf(from, key).empty()) continue;
            EXPECT_FALSE(fieldOf(twin, key).empty())
                << file.relativelyTo(img) << " is the pink twin of " << source.relativelyTo(img) << " but has no `" << key
                << "`: run tools/art/generate.py --adopt on the twin (it inherits the layout of its source)";
        }
        // the screen is where the phone or the monitor is: the same picture, the same place
        if (!fieldOf(from, "screen").empty()) EXPECT_EQ(fieldOf(twin, "screen"), fieldOf(from, "screen")) << file.relativelyTo(img);
    }
    EXPECT_GT(twins, 10u);
}
