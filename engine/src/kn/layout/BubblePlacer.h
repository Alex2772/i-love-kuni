#pragma once
// Where the next text box of a panel goes. Pure geometry (panel px, origin at the panel's top-left), no rendering,
// so the manga rules are unit-tested: engine/tests/BubblePlacerTest.cpp.

#include <AUI/Common/AOptional.h>
#include <glm/glm.hpp>

#include <limits>
#include <vector>

#include "kn/Page.h"

namespace kn::layout {

struct Box {
    glm::vec2 pos {}, size {};
    [[nodiscard]] constexpr glm::vec2 center() const { return pos + size * 0.5f; }
    [[nodiscard]] constexpr float top() const { return pos.y; }
    [[nodiscard]] constexpr float bottom() const { return pos.y + size.y; }
};

[[nodiscard]] float overlap(const Box& a, const Box& b);

/**
 * Two boxes are "level" (one row) when their tops differ by less than this part of the shorter one's height. A level
 * pair is read right to left; otherwise the higher box is read first, even if it is on the left: the eye goes to the
 * highest balloon (MediBang: «if you want people to read right to left, the left balloon must not be higher than the
 * right one»). See docs/STORY_API.md «Пузыри» for the rules and their sources.
 */
inline constexpr float LEVEL = 0.5f;

/**
 * How a manga reader goes through the text boxes of one panel: take the highest remaining box; of the boxes level with
 * it, the rightmost one is read next. Repeat. This is the reversed Z: a row right to left, then the next row from
 * the right again.
 * @param level the LEVEL tolerance (the placer also checks a stricter and a laxer reader to stay out of ambiguity)
 * @return indices of `boxes` in reading order.
 */
[[nodiscard]] std::vector<size_t> readingOrder(const std::vector<Box>& boxes, float level = LEVEL);

/**
 * How far (a part of the panel width) a later box may stick out past the right edge of an earlier one. More is a
 * staircase to the right and down even with the middle on the left: ch2 «Помнишь или записано?» → «…Не знаю. Помню.»
 * and «А Варя хорошая» → «Хорошая» passed the middle-only check and were found by letterers two runs in a row. A few
 * percent is a ragged column the eye does not see; 7% is about two letters of the bubble font (6% until 2026-11-23: the
 * author let ch2 «Тишина. Даже камин тише.», 6.9% out under «да» and wholly below it, pass). The balloons of one
 * `.join` chain are one cloud and may stick out of each other (passedEdge(…, joined = true)).
 */
inline constexpr float PASSED_EDGE = 0.07f;

/// The `rightSlack` of inPassedZone for a pair of boxes in a panel `panelWidth` wide.
[[nodiscard]] constexpr float passedEdge(float panelWidth, bool joined = false) {
    return joined ? std::numeric_limits<float>::infinity() : panelWidth * PASSED_EDGE;
}

/**
 * Japanese order, the strict form: once a box is read, the eye goes left and down, and everything to its right and
 * above it is behind. A box shown after `earlier` whose middle stands right of `earlier` or above its top, or whose
 * right edge sticks out past the right edge of `earlier` by more than `rightSlack` (passedEdge), is read against the
 * order even when readingOrder lets it through as «lower» (ch1 «Не знаю. Ждала, наверное.» → «Кого?» low on the
 * right: the author's «грубая ошибка», 2026-11-18).
 */
[[nodiscard]] constexpr bool inPassedZone(const Box& earlier, const Box& later, float rightSlack) {
    const float right = earlier.pos.x + earlier.size.x;
    return later.center().x > right || later.pos.x + later.size.x > right + rightSlack || later.center().y < earlier.top();
}

/// readingOrder of two boxes: true if `b` is read after `a`.
[[nodiscard]] bool readsAfter(const Box& a, const Box& b);

/// True if readingOrder(boxes) is 0, 1, 2, ...
[[nodiscard]] bool readsInScriptOrder(const std::vector<Box>& boxes, float level = LEVEL);

struct PanelSpace {
    glm::vec2 size {};
    float margin = 0;            // keep this far from the panel border (and pad between bubbles)
    std::vector<Box> avoid;      // faces, screen text, important things of the art
};

struct Placed {
    Box box;
    BubbleKind kind = BubbleKind::SPEECH;
    bool ordered = true;   // takes part in the reading order (false for SFX: big letters are part of the art)
};

struct Request {
    glm::vec2 size {};
    BubbleKind kind = BubbleKind::SPEECH;
    AOptional<glm::vec2> head;   // speaker's head: speech stays close, the tail points there
    AOptional<glm::vec2> at;     // explicit center, overrides placement (still read in order: the author checks it)
    Spot spot = Spot::AUTO;      // preferred third of the panel
};

/// Region of a Spot in panel fractions (x, y, w, h); the whole panel for AUTO.
[[nodiscard]] glm::vec4 spotRegion(Spot spot);

/**
 * Top-left of the next bubble. `placed` are the bubbles already on this panel, in script order; they never move.
 * Guarantee: if any grid position is read after every placed bubble (SFX don't take part in the order), the result
 * is one of them. Among those, covering `avoid` or other bubbles is expensive, a requested `spot` is kept, higher is
 * better (leaves room for the next bubbles), speech keeps near the head, narration hugs the panel edge, SFX goes to
 * the middle. Deterministic: the same input gives the same position.
 */
[[nodiscard]] glm::vec2 place(const PanelSpace& panel, const std::vector<Placed>& placed, const Request& r);

/// The ordered boxes (no SFX) are in reading order.
[[nodiscard]] bool inReadingOrder(const std::vector<Placed>& placed);

/**
 * What the game does when a line appears: the bubble is placed once, after the ones on screen, and never moves again
 * (a bubble jumping under the reader's eyes breaks the reading; the layout is not allowed to "make room" for a new
 * line). If no room is left in reading order, the bubble still lands in the least bad spot and
 * story/tests/layout/BubbleOrderTest.cpp fails: the fix is the story's (fewer lines, another Spot, split the panel).
 */
void append(const PanelSpace& panel, std::vector<Placed>& placed, const Request& r);

}   // namespace kn::layout
