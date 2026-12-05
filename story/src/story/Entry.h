#pragma once

#include "story/events/Ch7.h"

namespace story {

/// The whole game, from the prologue to an ending (Start.cpp, graph: docs/STORY_ARCH.md).
kn::Scene<> start();

/**
 * @brief The game from chapter 11 to an ending: the two weeks between Barsuk's invitation and his Friday (acts
 * 05_beforeparty, 06_finale), then 💸 / 💀 (self) / chapter 15 «Утро» → 🐾 🍼 🪂. `start()` ends with it; the route sandboxes
 * (99_endings/Routes.cpp) run it with preset ledgers to prove every ending is reachable.
 */
kn::Scene<> finale(Ledger& L, const Ch2Result& ch2, const Ch3Result& ch3, const Ch4Result& ch4, const Ch5Result& ch5,
                   const Ch6Result& ch6, const Inv2Result& inv2, const Inv5Result& inv5);

}   // namespace story
