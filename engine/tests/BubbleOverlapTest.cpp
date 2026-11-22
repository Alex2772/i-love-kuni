// Text boxes on top of each other: the engine's placement must never do it, the author's hand may (a deliberate
// overlap of two hand-placed boxes, or two clouds merged into one with `join`).
#include <gtest/gtest.h>

#include "kn/layout/PageLayout.h"

using namespace kn;
using namespace kn::layout;

namespace {

struct Two {
    Panel panel;
    PanelLayout layout;
};

/// Two 200x100 boxes in a 900x600 panel, the second one shifted by `dx, dy` from the first.
Two two(float dx, float dy, bool firstByHand, bool secondByHand, bool join = false) {
    Two t;
    t.layout.rect = { {}, { 900, 600 } };
    Bubble a { .text = "a" }, b { .text = "b", .join = join };
    if (firstByHand) a.at = Point { 0.5f, 0.5f };
    if (secondByHand) b.at = Point { 0.5f, 0.5f };
    t.panel.bubbles = { a, b };
    t.layout.bubbles = { { .box = { { 300, 200 }, { 200, 100 } } },
                         { .box = { { 300 + dx, 200 + dy }, { 200, 100 } } } };
    return t;
}

}   // namespace

TEST(BubbleOverlap, SeparatedBoxesAreFine) {
    auto t = two(250, 0, false, false);
    EXPECT_TRUE(bubbleOverlapError(t.panel, t.layout).empty());
}

TEST(BubbleOverlap, AutoPlacedBoxesOnTopOfEachOtherAreAnError) {
    auto t = two(40, 30, false, false);
    EXPECT_FALSE(bubbleOverlapError(t.panel, t.layout).empty());
}

TEST(BubbleOverlap, OneBoxByHandIsStillCheckedAgainstTheAutoOne) {
    auto t = two(40, 30, true, false);
    EXPECT_FALSE(bubbleOverlapError(t.panel, t.layout).empty());
}

TEST(BubbleOverlap, TwoBoxesByHandMayOverlap) {
    auto t = two(40, 30, true, true);
    EXPECT_TRUE(bubbleOverlapError(t.panel, t.layout).empty()) << "the author placed both: their composition";
}

TEST(BubbleOverlap, MergedCloudsMayOverlap) {
    auto t = two(40, 30, false, false, true);
    EXPECT_TRUE(bubbleOverlapError(t.panel, t.layout).empty());
}

TEST(BubbleOverlap, AutoBoxOutsideThePanelIsAnError) {
    auto t = two(250, 0, false, false);
    t.layout.bubbles[1].box.pos = { 800, 200 };   // sticks out to the right
    EXPECT_FALSE(bubbleOverlapError(t.panel, t.layout).empty());
}

TEST(BubbleOverlap, SfxMayCoverAnything) {
    auto t = two(40, 30, false, false);
    t.layout.bubbles[1].ordered = false;
    EXPECT_TRUE(bubbleOverlapError(t.panel, t.layout).empty());
}
