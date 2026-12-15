// Everything about Kuni's death in one place (docs/MECHANICS.md §12): which endings kill her, what her death does to the
// game, the achievement for seeing them all, and the check that the story kills her exactly on the way to them.
// A scene only says when it is decided: `L.apply(KuniDied {})`.
#include "story/Achievements.h"
#include "story/events/Common.h"
#include "story/events/Ch7.h"

#include <magic_enum.hpp>

#include <algorithm>

namespace story {

namespace {

#pragma GCC diagnostic push
#pragma GCC diagnostic error "-Wswitch"
/// No default: a new EndingId does not compile until its author says whether she dies there.
constexpr bool kuniDies(EndingId id) {
    switch (id) {
        case EndingId::SKULL:
        case EndingId::DELTA:
            return true;
        case EndingId::ONE_PERCENT:
        case EndingId::BABY:
        case EndingId::FAR:
        case EndingId::JUMP_NIKA:
        case EndingId::JUMP_YARA:
        case EndingId::PAW:
        case EndingId::KAMORI:
        case EndingId::BAN:
            return false;
    }
    return false;
}
#pragma GCC diagnostic pop

}   // namespace

// decided long before the card: the game menu goes bloody from here
KN_ON(KuniDied) { kn::doom(); }

// she dies exactly on the way to a death ending: a forgotten KuniDied leaves the menu clean, a stray one kills her in a
// living ending. The one living ending she is dead in: 🪂 Ника after 💀 rm -rf, the ending says he deleted her
KN_ON(EndingReached) {
    if (L.kuniDead == (kuniDies(e.id) || e.kuniDeleted)) return;
    const AString ending = magic_enum::enum_name(e.id).data();
    kn::invariantBroken(L.kuniDead ? "KuniDied, but ending " + ending + " lets her live"
                                   : "ending " + ending + " kills her, but no KuniDied on the way");
}

// «У кошки 9 жизней»: the game window gives it once every death ending is opened on this machine
kn::MachineAchievements::OpenedEndings achievements::sevenLivesLeft() {
    kn::MachineAchievements::OpenedEndings set { .achievement = achievements::SEVEN_LIVES_LEFT };
    for (const auto id : magic_enum::enum_values<EndingId>()) {
        if (kuniDies(id)) set.endings.push_back(endingArgs(id));
    }
    return set;
}

}   // namespace story
