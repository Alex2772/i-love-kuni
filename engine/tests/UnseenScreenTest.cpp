// In the «Шаблон» reader review, the page turned before the reader saw the new message («чё надо»).
#include <gtest/gtest.h>

#include "kn/Director.h"

using namespace kn;

namespace {

Screen chat(AStringView text) {
    return { .kind = ScreenKind::PHONE, .notifications = { { .from = "Куни", .text = AString(text) } } };
}

Scene<> replyBeforePageTurn() {
    page();
    panel({ .rect = { 0, 0, 1, 1 } });
    screen(chat("…"));
    co_await narrate("Палец замирает.");
    screen(chat("чё надо"));
    page();
    panel({ .rect = { 0, 0, 1, 1 } });
    co_await narrate("Утро.");
}

Scene<> shownReply() {
    page();
    panel({ .rect = { 0, 0, 1, 1 } });
    screen(chat("…"));
    co_await narrate("Палец замирает.");
    screen(chat("чё надо"));
    co_await narrate("Пишет сама.");
    page();
    panel({ .rect = { 0, 0, 1, 1 } });
    co_await narrate("Утро.");
}

std::vector<AString> unseenAfterWalk(const Director::Entry& entry) {
    Director d;
    auto r = d.start(entry);
    while (r.wait == Wait::CLICK) r = d.advance();
    return d.unseenScreens();
}

}   // namespace

TEST(UnseenScreen, AScreenChangedAfterTheLastClickIsShownBeforeThePageTurn) {
    Director d;
    ASSERT_EQ(d.start(replyBeforePageTurn).wait, Wait::CLICK);

    auto result = d.advance();
    ASSERT_EQ(result.wait, Wait::CLICK);
    EXPECT_FALSE(result.newPage);
    ASSERT_TRUE(d.page().panels.back().screen);
    EXPECT_EQ(d.page().panels.back().screen->notifications.at(0).text, "чё надо");

    result = d.advance();
    EXPECT_EQ(result.wait, Wait::CLICK);
    EXPECT_TRUE(result.newPage);
    EXPECT_TRUE(d.unseenScreens().empty());
}

TEST(UnseenScreen, AScreenWithATextBoxAfterItIsSeen) {
    EXPECT_TRUE(unseenAfterWalk(shownReply).empty());
}
