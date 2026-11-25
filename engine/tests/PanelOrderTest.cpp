// Panels appear in the order the story adds them, so that order must be the manga reading order: rows top to
// bottom, inside a row right to left.
#include <gtest/gtest.h>

#include "kn/layout/PanelOrder.h"

using namespace kn;
using namespace kn::layout;

namespace {
std::vector<Panel> panels(std::initializer_list<Rect> rects) {
    std::vector<Panel> r;
    for (const auto& rect : rects) r.push_back({ .rect = rect });
    return r;
}
}   // namespace

TEST(PanelOrder, RowIsReadRightToLeft) {
    // right half first, then the left half
    EXPECT_TRUE(panelOrderError(panels({ { 0.5f, 0, 0.5f, 0.5f }, { 0, 0, 0.5f, 0.5f } })).empty());
    EXPECT_FALSE(panelOrderError(panels({ { 0, 0, 0.5f, 0.5f }, { 0.5f, 0, 0.5f, 0.5f } })).empty())
        << "left-to-right is the western order, not manga";
}

TEST(PanelOrder, ThreeInARow) {
    EXPECT_TRUE(panelOrderError(panels({ { 0.66f, 0, 0.34f, 0.3f }, { 0.33f, 0, 0.33f, 0.3f }, { 0, 0, 0.33f, 0.3f } }))
                    .empty());
    EXPECT_FALSE(panelOrderError(panels({ { 0.66f, 0, 0.34f, 0.3f }, { 0, 0, 0.33f, 0.3f }, { 0.33f, 0, 0.33f, 0.3f } }))
                     .empty());
}

TEST(PanelOrder, RowsTopToBottom) {
    EXPECT_TRUE(panelOrderError(panels({ { 0, 0, 1, 0.5f }, { 0.5f, 0.5f, 0.5f, 0.5f }, { 0, 0.5f, 0.5f, 0.5f } })).empty());
    EXPECT_FALSE(panelOrderError(panels({ { 0, 0.5f, 1, 0.5f }, { 0, 0, 1, 0.5f } })).empty());
}

TEST(PanelOrder, TallPanelOnTheRightComesFirst) {
    // | B | A |   A is tall on the right, B1 and B2 stacked on the left
    // | C |   |
    EXPECT_TRUE(panelOrderError(panels({ { 0.5f, 0, 0.5f, 1 }, { 0, 0, 0.5f, 0.5f }, { 0, 0.5f, 0.5f, 0.5f } })).empty());
    EXPECT_FALSE(panelOrderError(panels({ { 0, 0, 0.5f, 0.5f }, { 0.5f, 0, 0.5f, 1 }, { 0, 0.5f, 0.5f, 0.5f } })).empty());
}

TEST(PanelOrder, TallPanelOnTheLeftComesAfterTheStack) {
    // | C | A |
    // |   | B |
    EXPECT_TRUE(panelOrderError(panels({ { 0.5f, 0, 0.5f, 0.5f }, { 0.5f, 0.5f, 0.5f, 0.5f }, { 0, 0, 0.5f, 1 } })).empty());
    EXPECT_FALSE(panelOrderError(panels({ { 0.5f, 0, 0.5f, 0.5f }, { 0, 0, 0.5f, 1 }, { 0.5f, 0.5f, 0.5f, 0.5f } })).empty());
}

TEST(PanelOrder, SinglePanelPages) {
    EXPECT_TRUE(panelOrderError({}).empty());
    EXPECT_TRUE(panelOrderError(panels({ { 0, 0, 1, 1 } })).empty());
}

TEST(PanelOrder, SlantedGutterIsNotAnOverlap) {
    // the gutter between two stacked panels runs aslant: their boxes overlap, the panels don't
    Panel a { .rect = { 0.5f, 0.3f, 0.5f, 0.325f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9231f }, { 0, 1 } } };
    Panel b { .rect = { 0, 0.6f, 1, 0.4f }, .quad = { { 0, 0.125f }, { 1, 0 }, { 1, 1 }, { 0, 1 } } };
    EXPECT_EQ(kn::layout::panelOrderError({ a, b }), "");
    EXPECT_NE(kn::layout::panelOrderError({ b, a }), "");
}

TEST(PanelOrder, ClearPanelMayLieALittleOverThePanelBefore) {
    // a transparent «BZZZ» panel under a wide one, its top edge a bit over it: an elegant transition
    std::vector<Panel> p { { .rect = { 0, 0, 1, 0.5f } }, { .rect = { 0.6f, 0.45f, 0.4f, 0.2f }, .clear = true } };
    EXPECT_TRUE(panelOrderError(p).empty()) << panelOrderError(p);
    // half of it over the panel before: no longer «a little»
    p[1].rect = { 0.6f, 0.3f, 0.4f, 0.4f };
    EXPECT_FALSE(panelOrderError(p).empty());
    // an ordinary panel may not overlap at all
    p[1] = { .rect = { 0.6f, 0.45f, 0.4f, 0.2f } };
    EXPECT_FALSE(panelOrderError(p).empty());
}
