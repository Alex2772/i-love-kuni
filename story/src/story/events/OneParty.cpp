// Everything about Barsuk's Friday in one place (TASK_game_ending_refactor.md «Пятница: один выбор, один тусич»): there is
// one party per playthrough at most, none after the one-way ticket to Nika, none after «не приду», and the 🪂 endings are
// reached only by their deeds. A scene only says what happened: `L.apply(ch7::PartyAttended {})` at the door of a party,
// the ticket, the skip and the night with Yara are events of their own (events/Ch7.h).
// Listeners, not checks in the scenes: every party scene and every ending emits, and a forgotten call is exactly the bug.
#include "story/events/Common.h"
#include "story/events/Ch7.h"

#include <magic_enum.hpp>

namespace story {

namespace {

/// What an ending needs to have happened on the way to it; empty if it is fine.
#pragma GCC diagnostic push
#pragma GCC diagnostic error "-Wswitch"
/// No default: a new EndingId does not compile until its author says what deed it needs.
AString missingDeed(const Ledger& L, EndingId id) {
    switch (id) {
        case EndingId::JUMP_NIKA:
            if (!L.moments.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET)) return "🪂 Ника without the one-way ticket";
            // the 💀 exit (Kuni deleted, epilogueSkull → epilogueNikaCore) buys its ticket a week after a Friday he may
            // have gone to: a different branch, the fear fights belong to the living-Kuni decision (Q6 of the ch7 refactor)
            if (L.parties > 0 && !L.kuniDead) return "🪂 Ника after a party: he skips the Friday when he moves";
            return {};
        case EndingId::JUMP_YARA:
            if (!L.moments.has(Moment::PAPIK_AND_YARA_WENT_HOME)) return "🪂 Яра without the night: both did not say yes";
            if (L.parties != 1) return "🪂 Яра without the party she came to";
            return {};
        case EndingId::SKULL:
        case EndingId::DELTA:
        case EndingId::ONE_PERCENT:
        case EndingId::BABY:
        case EndingId::PAW:
        case EndingId::KAMORI:
        case EndingId::BAN:
            return {};
    }
    return {};
}
#pragma GCC diagnostic pop

}   // namespace

// at the door: the second party, a party after the ticket or after «не приду» is the old structure leaking back
KN_ON(ch7::PartyAttended) {
    if (L.parties > 1) kn::invariantBroken("a second party: there is one Friday per playthrough");
    if (L.moments.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET)) kn::invariantBroken("a party after the one-way ticket: he skips it when he moves");
    if (L.moments.has(Moment::PAPIK_SKIPPED_BARSUKS_PARTY)) kn::invariantBroken("a party after «не приду»");
}

KN_ON(EndingReached) {
    if (L.moments.has(Moment::PAPIK_SKIPPED_BARSUKS_PARTY) && L.parties > 0) kn::invariantBroken("«не приду», and a party anyway");
    if (L.parties > 1) kn::invariantBroken("two parties on the way to an ending");
    const AString missing = missingDeed(L, e.id);
    if (missing.empty()) return;
    kn::invariantBroken(AString(magic_enum::enum_name(e.id).data()) + ": " + missing);
}

}   // namespace story
