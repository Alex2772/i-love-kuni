// A screen() after the last text box of its page is never on screen: the next page() replaces the page at once
// (reports/reader-review/full-w1-B.md: inv2 «Шаблон» set «чё надо» on the phone after the last click, both readers
// asked «нажала ли она?»). Director::unseenScreens() lists such screens, story/tests/layout/PageFillTest.cpp checks the story.
#include <gtest/gtest.h>

#include "kn/Director.h"

using namespace kn;

namespace {

Screen chat(AStringView text) {
    return { .kind = ScreenKind::PHONE, .notifications = { { .from = "Куни", .text = AString(text) } } };
}

Scene<> lostReply() {
    page();
    panel({ .rect = { 0, 0, 1, 1 } });
    screen(chat("…"));
    co_await narrate("Палец замирает.");
    screen(chat("чё надо"));   // nobody clicks after it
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

TEST(UnseenScreen, AScreenChangedAfterTheLastClickIsReported) {
    const auto unseen = unseenAfterWalk(lostReply);
    ASSERT_EQ(unseen.size(), 1u);
    EXPECT_TRUE(unseen.front().contains("UnseenScreenTest.cpp")) << unseen.front();
}

TEST(UnseenScreen, AScreenWithATextBoxAfterItIsSeen) {
    EXPECT_TRUE(unseenAfterWalk(shownReply).empty());
}
