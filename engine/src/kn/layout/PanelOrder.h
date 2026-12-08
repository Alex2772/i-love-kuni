#pragma once
// Order in which the panels of a page appear. Manga reads right to left: a row of panels starts at the right edge.
// The story adds panels with panel() one by one and each appears when it is added, so the script order must be the
// reading order. Checked for every page of every branch by story/tests/infra/StoryTest.cpp.

#include <AUI/Common/AString.h>

#include <vector>

#include "kn/Page.h"

namespace kn::layout {

/**
 * @return true if panel `b` is read after panel `a` (page fractions). Panels that share a vertical span are in one
 * row: the one to the left is later. Otherwise the lower one is later. A tall panel next to a stack is read after the
 * whole stack if it is on the left, before it if it is on the right.
 */
[[nodiscard]] bool panelReadsAfter(const Rect& a, const Rect& b);

/// How far a clear panel (Panel::clear) may lie over its neighbours, in page fractions on each side: a sound or a
/// cut-out slightly over the panel before it is an elegant transition, a panel stacked on another one is not.
constexpr float CLEAR_OVERLAP = 0.06f;

/// The upright rectangle a panel with slanted corners (Panel::quad) is read by; the rect itself for a rectangle. A clear
/// panel is read by its rect without the CLEAR_OVERLAP margin.
[[nodiscard]] Rect panelCore(const Panel& p);

/// Empty if every panel is read after every panel added before it; otherwise what is wrong.
[[nodiscard]] AString panelOrderError(const std::vector<Panel>& panels);

}   // namespace kn::layout
// Kuni was here 😸
