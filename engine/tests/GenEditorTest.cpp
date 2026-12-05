// The `gen` of the redraw window (kn/ui/GenEditor.h) is shown as buttons and fields and written back into the doc on
// «Заменить». What it reads it must write with the same meaning (a closeup piece not rounded, `cutout` not lost), or an
// accepted redraw would change the gen of its entry; the line itself comes back as the doc wrote it while nothing in it
// changed (GenEditor::text gives back the doc's «0.2850»), which needs a running window and is checked by hand.
#include <gtest/gtest.h>

#include <AUI/IO/APath.h>

#include "kn/Paths.h"
#include "kn/ui/GenEditor.h"

using namespace kn::ui;

TEST(GenEditor, ReadsEveryKindOfGen) {
    const auto ref = std::get<gen::Ref>(gen::parse("ref cutout, 896x864"));
    EXPECT_EQ(ref.width, 896);
    EXPECT_EQ(ref.height, 864);
    EXPECT_TRUE(ref.cutout);
    const auto edit = std::get<gen::Edit>(gen::parse("edit 00_prologue/room"));
    EXPECT_EQ(edit.source, "00_prologue/room");
    EXPECT_FALSE(edit.cutout);
    const auto closeup = std::get<gen::Closeup>(gen::parse("closeup nika_room_noodles 0.5 0.06 0.4 0.6"));
    EXPECT_EQ(closeup.source, "nika_room_noodles");
    EXPECT_FLOAT_EQ(closeup.piece.h, 0.6f);
    EXPECT_TRUE(std::holds_alternative<gen::Other>(gen::parse("sdxl, 1216x832, seed 3471")));
    EXPECT_TRUE(std::holds_alternative<gen::Other>(gen::parse("closeup broken")));
}

TEST(GenEditor, WritesBackEveryGenOfTheDocsAsItWas) {
    const auto docs = kn::dataDir().parent() / "docs/art";
    size_t lines = 0;
    for (const auto& md : docs.listDir(AFileListFlags::REGULAR_FILES | AFileListFlags::RECURSIVE)) {
        if (!md.endsWith(".md") || md.filename() == "README.md") continue;   // README shows the format, it draws nothing
        const auto text = kn::readTextFile(md);   // the lines are views into it
        for (const auto& line : text.split('\n')) {
            if (!line.startsWith("- gen: ")) continue;
            const AString gen = AStringView(line).substr(7).trim();   // trim() gives a view: of `line`, which lives
            // the same line, or the same numbers: «0.2850» is written back as «0.285»
            const auto written = gen::format(gen::parse(gen));
            EXPECT_EQ(gen::format(gen::parse(written)), written) << md.filename();
            const auto words = [](AStringView l) {
                AVector<AString> out;
                for (const auto& w : AString(l).split(' ')) out << (w.toFloat() ? AString::number(*w.toFloat()) : w);
                return out;
            };
            EXPECT_EQ(words(written), words(gen)) << md.filename() << ": " << gen;
            ++lines;
        }
    }
    EXPECT_GT(lines, 500u);
}
