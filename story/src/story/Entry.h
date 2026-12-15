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
kn::Scene<> finale(Ledger& L, const meeting::list::Result& ch2, const meeting::chats::Result& ch3, const world::wedding::Result& ch4,
                   const world::care::Result& ch5, const crisis::crisis::Result& ch6, const meeting::interlude2::Result& inv2,
                   const memory::cabinet::Result& inv5);

}   // namespace story
