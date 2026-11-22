#pragma once
// The title plaque of Kuni's interlude cover (GameView::drawChapter): its frames without a renderer, so a test can see
// what is drawn on the plaque's edge.

#include <array>

#include "kn/layout/BubblePlacer.h"

namespace kn::layout {

/// One stroked rectangle of the plaque.
struct PlaqueFrame {
    Box box;
    float width = 1;    // px of the stroke
    float alpha = 1;    // of the silver
};

/// The outer frame and the thin inner one. Nothing sits astride the plaque's corners: the four little squares that
/// used to be there («corner studs») read as the selection handles of an editor (reader wave 1 D, «🌙 тепло»).
[[nodiscard]] constexpr std::array<PlaqueFrame, 2> kuniPlaqueFrames(Box plaque) {
    return { {
        { .box = plaque, .width = 2.f },
        { .box = { plaque.pos + glm::vec2(6.f), plaque.size - glm::vec2(12.f) }, .width = 1.f, .alpha = 0.55f },
    } };
}

}   // namespace kn::layout
