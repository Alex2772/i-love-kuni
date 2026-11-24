#pragma once

#include <kn/layout/PageLayout.h>

#include <algorithm>

namespace kn::test {

/**
 * The tail drawn from bubble `i` was placed by hand: by its own `tailAt` or, in a `.join` chain, by the `tailAt` of the
 * balloon it came from (the engine draws the chain's one tail from the balloon nearest its end: ch1/Morning «Я знаю /
 * Хочу», ch7/Balcony «она там, да? / ты в экран…»). It ends where the author put it, on a face too (author 2026-11-24:
 * «хвост тянется ровно до ручки - корректное поведение»), so the checks of automatic tails leave it alone.
 */
[[nodiscard]] inline bool tailByHand(const kn::Panel& p, size_t i) {
    if (i >= p.bubbles.size()) return false;
    if (kn::layout::tailByHand(p.bubbles[i])) return true;
    const auto chain = kn::layout::joinChain(p, i);
    return std::ranges::any_of(chain, [&](size_t j) { return j < p.bubbles.size() && kn::layout::tailByHand(p.bubbles[j]); });
}

}   // namespace kn::test
