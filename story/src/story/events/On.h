#pragma once

/**
 * @file
 * @brief The story's facts and who listens to them (docs/STORY_API.md «События»).
 * @details
 * A scene states what happened, the listeners (deaths, achievements, analytics) decide what it means; neither knows the
 * other. Everything about one thing lives in one file of `events/` (`events/KuniDies.cpp`: which endings kill her, what
 * her death does, the check that the story kills her exactly there).
 *
 * Every event `Ledger::apply` applies is told to its listeners on its own, after it is applied (`choose()` does it for
 * every pick). A fact that is no choice is told with `L.apply(Fact {})` too, so the ledger stays the one way in.
 * ```cpp
 * KN_ON(KuniDied) { kn::doom(); }
 * KN_ON(EndingReached) {
 *     if (L.kuniDead == kuniDies(e.id)) return;
 *     kn::invariantBroken("…");
 * }
 * ```
 * Listeners of one event are independent: their order is unspecified, none may rely on another having run.
 * They run on every replay of a save too, like the scene code around them: only deterministic effects (kn::doom,
 * kn::achievement, kn::unlock, kn::invariantBroken).
 */

#include <AUI/Common/AVector.h>

namespace story {

struct Ledger;

namespace detail {

template <typename E>
using Listener = void (*)(const Ledger&, const E&);

template <typename E>
AVector<Listener<E>>& listeners() {
    static AVector<Listener<E>> all;
    return all;
}

template <typename E>
bool listen(Listener<E> listener) {
    listeners<E>().push_back(listener);
    return true;
}

}   // namespace detail

/// Tells every KN_ON(E) that `e` happened; `L` is the ledger after it. Ledger::apply calls it for every event it applies.
/// Not `emit`: that is a macro of AUI.
template <typename E>
void tell(const Ledger& L, const E& e) {
    for (auto listener : detail::listeners<E>()) listener(L, e);
}

}   // namespace story

#define KN_CAT_(a, b) a##b
#define KN_CAT(a, b) KN_CAT_(a, b)

/// `KN_ON(beforeparty::mei::MeiInvest) { kn::achievement(achievements::HODL); }`: `L` is the ledger after the event, `e` the event.
#define KN_ON(Event) KN_ON_(Event, KN_CAT(kn_on_, __COUNTER__))
#define KN_ON_(Event, fn)                                                                                              \
    static void fn(const ::story::Ledger&, const Event&);                                                              \
    [[maybe_unused]] static const bool KN_CAT(fn, _registered) = ::story::detail::listen<Event>(&fn);                  \
    static void fn([[maybe_unused]] const ::story::Ledger& L, [[maybe_unused]] const Event& e)
