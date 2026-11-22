// Days pass through the black (kn::page(Transition::FADE), docs/STORY_API.md «Затемнение»): the page says how it comes
// in, the window fades it (GameView) and `--dump` puts a black page before it (PageDump), so it has to survive the
// Director as it was asked for: on a manga page and on a VN screen, and not leak to the page after.
#include <gtest/gtest.h>

#include "kn/Director.h"

using namespace kn;

namespace {

const Image bgImage { "test/fade_bg" };

Scene<> fadeStory() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await narrate("Вечер.");
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await narrate("Пятница. Домофон.");
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await narrate("Тот же день.");
    vn({ .bg = bgImage, .enter = Transition::FADE });
    co_await narrate("Два дня спустя.");
}

}   // namespace

TEST(Fade, APageAndAVnScreenComeOutOfTheBlackAndOnlyThey) {
    Director d;
    d.start(fadeStory);
    EXPECT_EQ(d.page().transition, Transition::TURN);
    auto r = d.advance();
    EXPECT_TRUE(r.newPage);
    EXPECT_EQ(d.page().transition, Transition::FADE);
    r = d.advance();
    EXPECT_EQ(d.page().transition, Transition::TURN);   // the next page turns again
    r = d.advance();
    ASSERT_TRUE(d.page().isVn());
    EXPECT_EQ(d.page().transition, Transition::FADE);
}
