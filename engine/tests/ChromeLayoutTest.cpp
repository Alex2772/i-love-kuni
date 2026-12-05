// What the engine draws around the story: the title plaque of Kuni's interlude and the text screens in the art.
#include <gtest/gtest.h>

#include <AUI/Platform/AFontManager.h>

#include "kn/Paths.h"
#include "kn/layout/Plaque.h"
#include "kn/layout/ScreenFit.h"
#include "kn/ui/render/Draw.h"

using namespace kn;
using namespace kn::layout;

namespace {
_<AFont> mono() { return AFontManager::inst().getFont(AUrl::file(dataDir().file("fonts").file("AdwaitaMono-Regular.ttf"))); }
}   // namespace

/// Every frame of the plaque lies inside it: a mark astride the border reads as an editor's selection handle (the
/// «🌙 тепло» title had four of them, reader wave 1 D).
TEST(ChromeLayout, KuniPlaqueHasNothingAstrideItsBorder) {
    const Box plaque { { 40, 60 }, { 300, 120 } };
    for (const auto& f : kuniPlaqueFrames(plaque)) {
        EXPECT_GE(f.box.pos.x, plaque.pos.x);
        EXPECT_GE(f.box.pos.y, plaque.pos.y);
        EXPECT_LE(f.box.pos.x + f.box.size.x, plaque.pos.x + plaque.size.x);
        EXPECT_LE(f.box.pos.y + f.box.size.y, plaque.pos.y + plaque.size.y);
    }
}

/// A word longer than the line starts a new line split with a hyphen, not whole (the screen then clipped it).
TEST(ChromeLayout, WrapSplitsALongWordAfterABreak) {
    AFontStyle fs;
    fs.font = mono();
    fs.size = 20;
    const float width = float(fs.getWidth("голо-")) + 1.f;
    for (const auto& line : draw::wrap("моет голову", fs, width)) EXPECT_LE(float(fs.getWidth(line)), width) << line;
}

/// The notes screen of ch5 on a narrow phone: «моет голову лучше всех» was drawn as «моет / голо / лучш / всех». The
/// text shrinks until its longest word fits, so every word is seen whole and the check agrees.
TEST(ChromeLayout, EditorTextShrinksToItsLongestWord) {
    const Screen notes { .kind = ScreenKind::EDITOR, .title = "заметки", .lines = { "# гл. 5", "", "моет голову лучше всех" }, .rows = 7 };
    const glm::vec2 phone { 170, 420 };
    const auto m = textScreenMetrics(notes, phone, mono());
    EXPECT_LE(float(m.font.getWidth("голову")), m.width);
    EXPECT_TRUE(textScreenOverflowError(notes, phone, mono()).empty()) << textScreenOverflowError(notes, phone, mono());
    // a roomy screen keeps the size the rows give
    const auto wide = textScreenMetrics(notes, { 900, 420 }, mono());
    EXPECT_EQ(wide.font.size, unsigned(std::floor(420.f / 7.f * 0.62f)));
}

/// The notes screens of ch2 at every size a window gives them: «7. чистоплотная» and «НЕ размешивать» were drawn as
/// «чистоплотн-» / «размешива-» (214x432, 217x330 px) — the font was sized by a scaled 100 px probe of the word, and at
/// small sizes the glyphs are a pixel wider than the probe says. The drawing metrics never break a word.
TEST(ChromeLayout, EditorNeverBreaksAWordAtAnySize) {
    const Screen list { .kind = ScreenKind::EDITOR, .title = "заметки",
                        .lines = { "# список", "", "6. хорошо готовит", "7. чистоплотная", "10. не спрашивает, сколько я зарабатываю" }, .rows = 13 };
    const Screen tea { .kind = ScreenKind::EDITOR, .title = "заметки",
                       .lines = { "# про Куню · 2", "", "чай: две ложки, НЕ размешивать (она так делает себе)" }, .rows = 9 };
    for (const auto& s : { list, tea }) {
        for (float w = 120; w <= 520; w += 1) {
            for (float h : { 300.f, 330.f, 432.f, 600.f }) {
                const auto m = textScreenMetrics(s, { w, h }, mono());
                for (const auto& line : s.lines) {
                    for (const auto& part : draw::wrap(line, m.font, m.width)) {
                        EXPECT_FALSE(part.endsWith("-") && !line.contains(part)) << part << " of «" << line << "» at " << w << "x" << h;
                    }
                }
            }
        }
    }
}

/// A photo message (Notification::image, the 🪂 Nika selfie sent to mum): a 4:3 picture inside its bubble, the text
/// under it, and the next message below the whole card.
TEST(ChromeLayout, PhotoMessageHoldsItsPictureAndText) {
    const Screen s { .kind = ScreenKind::CHAT, .title = "Мама",
                     .notifications = { { .text = "смотри", .mine = true, .image = "99_endings/jump_nika/e_selfie_kiss" }, { "Мама", "Мы рады за тебя." } } };
    const auto l = layout::layoutPhone(s, { 300, 600 }, AFontManager::inst().getDefaultFont());
    ASSERT_EQ(l.cards.size(), 2u);
    const auto& photo = l.cards[0];
    EXPECT_EQ(photo.image, "99_endings/jump_nika/e_selfie_kiss");
    EXPECT_NEAR(photo.photo.size.x / photo.photo.size.y, layout::PHOTO_ASPECT, 0.01f);
    EXPECT_GE(photo.photo.pos.x, photo.box.pos.x);
    EXPECT_LE(photo.photo.pos.x + photo.photo.size.x, photo.box.pos.x + photo.box.size.x + 0.5f);
    EXPECT_GE(photo.photo.pos.y, photo.box.pos.y);
    // the text line under the picture still fits the card
    EXPECT_GE(photo.box.bottom() - photo.photo.bottom(), l.lineHeight * float(photo.lines.size()));
    EXPECT_GT(l.cards[1].box.pos.y, photo.box.bottom());
    EXPECT_EQ(layout::screenOverflowError(s, { 300, 600 }, AFontManager::inst().getDefaultFont()), "");
}

/// The name line of a message is not cut by its card: his reply «→ Irina» over the one word «later» was drawn on a card
/// as wide as «later», and the page cut it to «→ Irin» (ch2/Later, w24 b p. 79). The card is as wide as its name line.
TEST(ChromeLayout, MessageCardHoldsItsNameLine) {
    const auto font = AFontManager::inst().getDefaultFont();
    for (const ScreenKind kind : { ScreenKind::PHONE, ScreenKind::CHAT }) {
        for (const auto& [from, text] : { std::pair { "→ Irina", "later" }, std::pair { "→ Ира", "потом" }, std::pair { "→ Irina", "ok" } }) {
            const Screen s { .kind = kind, .title = "09:05", .notifications = { { .from = from, .text = text, .mine = true } } };
            const auto l = layoutPhone(s, { 300, 600 }, font);
            ASSERT_EQ(l.cards.size(), 1u);
            const auto& c = l.cards.front();
            EXPECT_LE(draw::textWidth(l.from, c.from), c.box.size.x - l.inner * 2.f + 0.5f) << c.from << " over «" << text << "»";
            EXPECT_LE(c.box.pos.x + c.box.size.x, 300.f) << c.from;
            EXPECT_EQ(screenOverflowError(s, { 300, 600 }, font), "") << c.from;
        }
    }
}

/// A video site (ch5 «ютуб на двоих»: the three channels to choose from): every thumbnail is 16:9 and inside the screen,
/// the title and the channel lie right of it and end inside its row, the rows go down in order. The English titles are
/// longer and must fit too.
TEST(ChromeLayout, VideoRowsHoldThumbnailTitleAndChannel) {
    const auto font = AFontManager::inst().getDefaultFont();
    const glm::vec2 size { 420, 470 };
    const Screen s { .kind = ScreenKind::VIDEOS, .title = "Tubby",
                     .notifications = { { .from = "FailNavy", .text = "TOP FAILS OF THE WEEK (bucket guy)", .image = "02_world/05_second_week/yt_fails" },
                                        { .from = "Steve1990MREInfo", .text = "eating food from a bunker", .image = "02_world/05_second_week/yt_bunker" },
                                        { .from = "Sparkiplier", .text = "NIGHT OWL | SASS: Animatronics - Part 1", .image = "02_world/05_second_week/yt_horror" } } };
    const auto l = layoutVideos(s, size, font);
    ASSERT_EQ(l.rows.size(), 3u);
    float previous = l.header;
    for (const auto& r : l.rows) {
        EXPECT_NEAR(r.thumb.size.x / r.thumb.size.y, 16.f / 9.f, 0.01f);
        EXPECT_GE(r.thumb.pos.y, previous);
        EXPECT_LE(r.thumb.pos.x + r.thumb.size.x, r.titlePos.x);
        EXPECT_LE(r.thumb.pos.y + r.thumb.size.y, size.y);
        EXPECT_LE(r.channelPos.y + float(l.channel.size), r.thumb.pos.y + l.rowH);
        for (const auto& line : r.title) EXPECT_LE(r.titlePos.x + draw::textWidth(l.title, line), size.x + 0.5f) << line;
        previous = r.thumb.pos.y + r.thumb.size.y;
    }
    EXPECT_EQ(screenOverflowError(s, size, font), "");
}
