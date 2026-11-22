// The classic VN mode (kn::vn(), docs/chapters/05n-edge.md): the only place where the manga breaks. A VN screen is one
// full-bleed panel with a sprite; its lines share one text box at the bottom, so the manga reading-order and overlap
// rules do not apply to it; a manga page after it is a normal page again.
#include <gtest/gtest.h>

#include "kn/Director.h"
#include "kn/layout/PageLayout.h"

using namespace kn;

namespace {

constexpr Character hero { .id = "hero", .name = "Герой" };
const Image bgImage { "test/vn_bg" };
const Image spriteImage { "test/vn_sprite" };

Scene<> vnStory() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await narrate("Манга.");

    vn({ .bg = bgImage, .sprite = spriteImage, .as = hero, .enter = Transition::SLIDE_DOWN });
    fx(Fx::SHAKE);
    co_await hero("раз");
    co_await hero("два");
    co_await hero("три");
    co_await hero("четыре");
    auto pick = co_await choice<int>({ { .text = "ещё раз", .pick = 1 }, { .text = "ещё раз ", .pick = 2 } });

    vn({ .bg = bgImage });   // the same mode, another screen: a cut
    co_await narrate("Пол " + AString::number(pick));

    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await narrate("Снова манга.");
}

}   // namespace

TEST(VnMode, BuildsAFullBleedScreenWithASpriteAndATransition) {
    Director d;
    auto r = d.start(vnStory);
    EXPECT_FALSE(d.page().isVn());
    EXPECT_EQ(d.page().transition, Transition::TURN);

    r = d.advance();
    EXPECT_TRUE(r.newPage);
    ASSERT_TRUE(d.page().isVn());
    EXPECT_EQ(d.page().transition, Transition::SLIDE_DOWN);
    const auto& p = d.page().panels.at(0);
    EXPECT_FALSE(p.border);
    EXPECT_EQ(p.bg, "test/vn_bg");
    ASSERT_EQ(p.layers.size(), 1u);
    EXPECT_EQ(p.layers[0].as, "hero");
    EXPECT_EQ(p.fx, std::vector<Fx> { Fx::SHAKE });
    ASSERT_EQ(p.bubbles.size(), 1u);

    // lines are ordinary bubbles of the same page: no page turn on a click
    r = d.advance();
    EXPECT_FALSE(r.newPage);
    EXPECT_EQ(d.page().panels.at(0).bubbles.size(), 2u);
}

TEST(VnMode, ChoiceOfAVnScreenKnowsItIsVn) {
    Director d;
    d.start(vnStory);
    for (int i = 0; i < 4; ++i) d.advance();   // manga line, then 3 more clicks through the VN lines
    auto r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    EXPECT_TRUE(d.page().isVn());   // the window shows the VN menu by this

    r = d.choose(1);   // the VN screen changes: a cut, a new page
    EXPECT_TRUE(r.newPage);
    EXPECT_EQ(d.page().transition, Transition::CUT);
    ASSERT_TRUE(d.page().isVn());
    EXPECT_EQ(d.page().panels.at(0).bubbles.at(0).text, "Пол 2");

    r = d.advance();   // back to the manga: a normal page turn
    EXPECT_FALSE(d.page().isVn());
    EXPECT_EQ(d.page().transition, Transition::TURN);
}

TEST(VnMode, LinesShareOneTextBoxAndAreExemptFromMangaOrder) {
    Panel p { .rect = { 0, 0, 1, 1 }, .border = false, .vn = true };
    for (int i = 0; i < 12; ++i) p.bubbles.push_back({ .speaker = "hero", .text = "строка " + AString::number(i) });
    auto layout = layout::layoutPanel(
        p, [](const Bubble&, float, float) { return glm::vec2(10, 10); }, [](const AString&) { return std::nullopt; });
    ASSERT_EQ(layout.bubbles.size(), 12u);
    const auto box = layout::vnTextBox(layout.rect.size);
    for (const auto& b : layout.bubbles) {
        EXPECT_FALSE(b.ordered);
        EXPECT_EQ(b.box.pos, box.pos);
    }
    EXPECT_TRUE(layout::bubbleOrderError(p, layout).empty());
    EXPECT_TRUE(layout::bubbleOverlapError(p, layout).empty());
    // the box is a band at the bottom, inside the panel
    EXPECT_GT(box.pos.y, layout.rect.size.y * 0.6f);
    EXPECT_LE(box.pos.y + box.size.y, layout.rect.size.y);
}

TEST(VnMode, ExploreWalksTheWholeScene) {
    auto report = exploreCoverage(vnStory);
    EXPECT_TRUE(report.errors.empty());
    EXPECT_EQ(report.paths, 2u);
}

TEST(VnMode, PovSwitchesBetweenPagesOfOneChapter) {
    struct S {
        static Scene<> mixed() {
            co_await chapter({ .title = "Смешанная", .pov = Pov::KUNI });
            vn({ .bg = bgImage });
            co_await narrate("её часть");
            pov(Pov::PAPIK);
            page();
            panel({});
            co_await narrate("его часть");
            pov(Pov::KUNI);
            vn({ .bg = bgImage });
            co_await narrate("снова её");
        }
    };
    Director d;
    auto r = d.start(S::mixed);
    while (r.wait == Wait::CLICK) r = d.advance();
    const auto& pages = d.pages();
    ASSERT_EQ(pages.size(), 4u);   // the card and three pages
    EXPECT_EQ(pages[1].pov, Pov::KUNI);
    EXPECT_EQ(pages[2].pov, Pov::PAPIK);
    EXPECT_EQ(pages[3].pov, Pov::KUNI);
    EXPECT_EQ(d.page().pov, Pov::KUNI);
}

// ---- the name plate rots as the name leaves the context window («На краю контекста») -------------------------------

#include "kn/NameDecay.h"

TEST(VnMode, NameDecayLevelsAreIntactThenRottenThenMojibakeThenGone) {
    const AString name = "Куни";
    for (size_t tick = 0; tick < 50; ++tick) {
        EXPECT_EQ(garbleName(name, 0, tick), name);
        const auto rotten = garbleName(name, 1, tick);
        EXPECT_EQ(rotten.toUtf32().size(), 4u);   // still readable, a letter or two is wrong
        EXPECT_NE(rotten, name);
        const auto moji = garbleName(name, 2, tick);
        // every letter of the name is two bytes read as two characters (or the first letter shows through)
        EXPECT_TRUE(moji == "РљСѓРЅРё" || moji == "КСѓРЅРё") << moji.toStdString();
        const auto gone = garbleName(name, 3, tick);
        for (char32_t ch : gone.toUtf32()) EXPECT_TRUE(ch == U'_' || ch == U'?' || ch == U' ') << "tick " << tick;
        EXPECT_EQ(garbleName(name, 3, tick), gone);    // deterministic
    }
    EXPECT_EQ(garbleName(name, 2, 1), garbleName(name, 2, 1));
}

// ASCII has no encoding to be misread in: the English plate rots into its bytes in hex
TEST(VnMode, LatinNameDecaysIntoHexBytes) {
    const AString name = "Kuni";
    for (size_t tick = 0; tick < 50; ++tick) {
        const auto moji = garbleName(name, 2, tick);
        EXPECT_TRUE(moji == "4B 75 6E 69" || moji == "K 75 6E 69") << moji.toStdString();
        EXPECT_NE(garbleName(name, 1, tick), name);
    }
}

TEST(VnMode, FlickerAndNameDecayAreStoredOnTheVnPanel) {
    static const Image twinA { "test/twin_a" }, twinB { "test/twin_b" };
    auto story = [] -> Scene<> {
        vn({ .bg = bgImage, .sprite = spriteImage, .as = hero, .flicker = { twinA, twinB }, .nameDecay = 2 });
        co_await hero("раз");
    };
    Director d;
    d.start(story);
    ASSERT_TRUE(d.page().isVn());
    const auto& p = d.page().panels.at(0);
    EXPECT_EQ(p.flicker, (std::vector<AString> { "test/twin_a", "test/twin_b" }));
    EXPECT_EQ(p.nameDecay, 2);
    ASSERT_EQ(p.layers.size(), 1u);
}

// the hang lives on the panel only: the Director (and so `--dump`, saves, the history) never waits for it
TEST(VnMode, LagIsStoredOnTheVnPanelAndCostsNoClick) {
    static const Image twin { "test/twin_a" };
    auto story = [] -> Scene<> {
        vn({ .bg = bgImage, .sprite = spriteImage, .as = hero });
        lag({ .face = twin });
        co_await hero("раз");
        co_await hero("два");
    };
    Director d;
    auto r = d.start(story);
    const auto& p = d.page().panels.at(0);
    ASSERT_TRUE(p.lag);
    EXPECT_EQ(p.lag->face, "test/twin_a");
    EXPECT_EQ(p.lag->faceH, 2.3f);
    ASSERT_EQ(r.wait, Wait::CLICK);
    r = d.advance();
    EXPECT_EQ(d.page().panels.at(0).bubbles.size(), 2u) << "one click a line, the hang adds none";
}
