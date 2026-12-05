// `--dump --choices`: the pages of one route come in the order the reader sees them. The dump keeps pages in a trie of
// their tokens, and the trie groups pages that start alike: in inv2 four scenes open with the same bed panel
// (story/01_meeting/03_list/PhoneBed.h), and the dump put Ege, CrushAnswer, Diary before CrushStory and Template — both readers of
// reports/reader-review/full-w1-B.md complained that time goes backwards.
#include <gtest/gtest.h>

#include "kn/Director.h"
#include "kn/ui/PageDump.h"

#include <cstring>

using namespace kn;

namespace {

void bedPanel() {   // one call site for every scene, like PhoneBed.h: the same first token
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
}

Scene<> nightStory() {
    bedPanel();
    co_await narrate("00:12. История.");

    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await narrate("Шаблон.");
    auto pick = co_await choice<int>({ { .text = "спросить", .pick = 1 }, { .text = "молчать", .pick = 2 } });

    bedPanel();
    co_await narrate("00:48. Дневник " + AString::number(pick));
}

const Image leverUp { "test/lever_up" };
const Image leverDown { "test/lever_down" };

Scene<> leverStory() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = leverUp });
    co_await narrate("Ну давай.");
    co_await interact(gesture::Drag { .zone = { 0.6f, 0.4f, 0.1f, 0.1f }, .along = { 0, 0.2f }, .frames = { leverDown } },
                      "потянуть рычаг");
    co_await narrate("Левая лампа: SAT.");
}

std::vector<AString> firstLines(const PageWalk& walk) {
    std::vector<AString> lines;
    for (const auto& p : walk.pages) {
        for (const auto& panel : p.page.panels) {
            if (!panel.bubbles.empty()) {
                lines.push_back(panel.bubbles.front().text);
                break;
            }
        }
    }
    return lines;
}

}   // namespace

TEST(PageDump, RouteKeepsTheOrderOfReading) {
    const auto walk = walkPages(nightStory, std::vector<size_t> { 1 });
    EXPECT_TRUE(walk.report.errors.empty());
    EXPECT_EQ(firstLines(walk), (std::vector<AString> { "00:12. История.", "Шаблон.", "00:48. Дневник 2" }));
    ASSERT_EQ(walk.route.size(), 1u);
}

TEST(PageDump, ExploreKeepsEveryPage) {
    const auto walk = walkPages(nightStory);
    EXPECT_EQ(walk.pages.size(), 4u);   // the shared start, the template and both diaries
}

/// One run of dump.sh mixed 618×927 and 497×746 pages: the compositor gave the dump window 1000×1560 on one monitor and
/// 810×1215 on another, and the readers misread the small text (reader wave 2: w2a, w2d, w2g). Whatever the window,
/// a manga page and a VN screen come out DUMP_PAGE_SIZE.
TEST(PageDump, EveryPageHasTheSameSize) {
    for (const glm::uvec2 rendered : { glm::uvec2 { 927, 1390 }, glm::uvec2 { 746, 1119 }, glm::uvec2 { 559, 839 },
                                       glm::uvec2 { 1119, 1679 }, glm::uvec2 { 786, 1191 } /* a VN screen */ }) {
        AImage page(rendered, APixelFormat::RGBA_BYTE);
        std::memset(page.modifiableBuffer().data(), 0xff, page.buffer().size());
        const auto dumped = toDumpPage(page);
        EXPECT_EQ(dumped.size(), DUMP_PAGE_SIZE) << rendered.x << "x" << rendered.y;
        // the picture is kept, not cropped: its middle is the page's white
        const auto* px = reinterpret_cast<const uint8_t*>(dumped.buffer().data());
        EXPECT_EQ(px[(size_t(DUMP_PAGE_SIZE.y / 2) * DUMP_PAGE_SIZE.x + DUMP_PAGE_SIZE.x / 2) * 4], 0xff);
    }
}

/// The page waiting for a gesture is not a page of its own: the gesture swaps the frame of its panel (the Oracle's lever,
/// inv1), so it was no prefix of the page after it, and both readers of full-w10 saw four half-empty Oracle pages twice.
TEST(PageDump, PageBeforeAGestureIsNotDumpedTwice) {
    const auto walk = walkPages(leverStory, std::vector<size_t> {});
    EXPECT_TRUE(walk.report.errors.empty());
    ASSERT_EQ(walk.pages.size(), 1u);
    EXPECT_EQ(walk.pages.front().page.panels.front().bubbles.size(), 2u);
}
