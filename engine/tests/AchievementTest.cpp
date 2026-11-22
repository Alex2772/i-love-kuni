#include <gtest/gtest.h>

#include "kn/Director.h"
#include "kn/Save.h"

using namespace kn;

namespace {

constexpr Achievement TEST_ITEM { .id = "test_item", .title = "Test", .description = "Get it" };

Scene<> twoPages() {
    page();
    panel({ .rect = { 0, 0, 1, 1 } });
    co_await narrate("one");
    achievement(TEST_ITEM);
    co_await narrate("two");
    co_await ending({ .title = "ok" });
}

}   // namespace

/// The step that got it reports it to the window (which shows the card and stores the id).
TEST(Achievement, ReportedByItsStep) {
    Director d;
    auto step = d.start(twoPages);
    EXPECT_TRUE(step.achievements.empty());
    step = d.advance();
    ASSERT_EQ(step.achievements.size(), 1u);
    EXPECT_EQ(step.achievements.front().id, "test_item");
    EXPECT_TRUE(d.advance().achievements.empty());
}

/// Loading a save after it was got replays past it without showing the card again.
TEST(Achievement, NotShownAgainOnLoad) {
    Director d;
    d.start(twoPages);
    d.advance();
    auto pos = d.position();
    Director again;
    EXPECT_TRUE(again.start(twoPages, &pos).achievements.empty());
}

/// It can be called anywhere, explore() included.
TEST(Achievement, ExploreIgnoresIt) {
    auto r = explore(twoPages);
    EXPECT_TRUE(r.errors.empty());
    EXPECT_EQ(r.endings.size(), 1u);
}

/// The machine remembers what it got: the card is shown once in any playthrough.
TEST(Achievement, PersistRemembersIt) {
    Persist p;
    p.achievements.insert("test_item");
    EXPECT_EQ(Persist::parse(Persist::serialize(p)).achievements, std::set<AString> { "test_item" });
}
