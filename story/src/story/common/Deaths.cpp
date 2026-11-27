#include "Deaths.h"
#include "story/Achievements.h"

#include <algorithm>

namespace story {

namespace {

AStringView unlockId(Death d) {
    switch (d) {
        case Death::PERFECT: return "death_perfect";
        case Death::WRONG: return "death_wrong";
        case Death::FORGET: return "death_forget";
        case Death::SELF_LOW: return "death_self_low";
    }
    return {};
}

}   // namespace

void died(Death d) {
    // asked before this one is stored: it counts as seen already
    const bool all = std::ranges::all_of(DEATHS, [d](Death other) { return other == d || kn::unlocked(unlockId(other)); });
    kn::unlock(unlockId(d));
    kn::doom();
    if (all) kn::achievement(achievements::FIVE_LIVES_LEFT);
}

}   // namespace story
