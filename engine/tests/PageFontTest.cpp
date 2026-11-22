// The letters of a page are a fixed part of the page in any window: a desktop window, a phone held upright or sideways.
// A phone held sideways set them for the height of the view while the page was laid out wider (iPhone, 2026-11-14):
// the text boxes and their letters came out small on a big page, and bigger again when the phone was turned upright.
#include <gtest/gtest.h>

#include "kn/Paths.h"
#include "kn/ui/GameView.h"

using namespace kn;

namespace {

Page pageOf(Rect panel) {
    Page page;
    page.panels.push_back({ .rect = panel, .bubbles = { { .text = "Она ему возражает. В комментариях, при всех." } } });
    return page;
}

}   // namespace

TEST(PageFont, LettersAreTheSamePartOfThePageInEveryWindow) {
    GameView view(layout::DEFAULT_BUBBLE_FONT, layout::SHOUT_BUBBLE_FONT);
    const auto chapter = [] {
        Page page;
        page.chapterTitle = "Глава 1";
        return page;
    }();
    const std::array pages {
        std::pair { "a short wide panel", pageOf({ 0, 0, 1, 0.3f }) },   // a landscape page fills the width
        std::pair { "a whole-page panel", pageOf({ 0, 0, 1, 1 }) },     // a landscape page zooms out to fit it
        std::pair { "a chapter card", chapter },
    };
    const std::array windows {
        std::pair { "desktop, upright", glm::ivec2 { 1000, 1560 } },
        std::pair { "desktop, wide", glm::ivec2 { 1920, 1080 } },
        std::pair { "iPhone, upright", glm::ivec2 { 1179, 2556 } },
        std::pair { "iPhone, sideways", glm::ivec2 { 2556, 1179 } },
    };
    for (const auto& [pageName, page] : pages) {
        for (const auto& [windowName, size] : windows) {
            view.setSizeForced(size);
            view.showPage(page, true);
            EXPECT_FLOAT_EQ(view.fontPageWidth(), view.pageRect().size.x) << pageName << " in " << windowName;
        }
    }
}
