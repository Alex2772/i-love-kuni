// Everything about Barsuk's Friday in one place (TASK_game_ending_refactor.md «Пятница: один выбор, один тусич»): there is
// one party per playthrough at most, none after «не приду», and the 🪂 endings are reached only by their deeds. The move to
// Nika is decided the day after the party (owner, 2026-12-14: the bosses after it, Barsuk learns by messenger), so the move
// road does not need its party: he may have skipped it and still go. A scene only says what happened:
// `L.apply(finale_act::friday::PartyAttended {})` at the door of a party, the ticket, the skip and the night with Yara are
// events of their own (events/Ch7.h).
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
            // the ticket is his own deed of the Saturday after the party (events/Ch7.h not_two_days::Move); the 💀 exit (Kuni
            // deleted, epilogueSkull → epilogueNikaCore) buys its a week after a Friday he may have skipped
            if (!L.moments.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET)) return "🪂 Ника without the one-way ticket";
            return {};
        case EndingId::JUMP_YARA:
            if (!L.moments.has(Moment::PAPIK_AND_YARA_WENT_HOME)) return "🪂 Яра without the night: both did not say yes";
            if (L.parties != 1) return "🪂 Яра without the party she came to";
            return {};
        case EndingId::SKULL:
        case EndingId::DELTA:
        case EndingId::ONE_PERCENT:
        case EndingId::BABY:
        case EndingId::FAR:
        case EndingId::KAMORI:
        case EndingId::BAN:
            return {};
        case EndingId::PAW:
            // the one party is the one he took her to (the author, 2026-12-12: 🐾 is a deed too). That she was in his phone
            // there is beforeparty::invitation::Result::kuniAtParty(), which the ledger does not carry: resolveEnding and
            // Endings.PawNeedsTheParty hold it
            if (L.parties != 1) return "🐾 without the Friday he took her to";
            return {};
    }
    return {};
}
#pragma GCC diagnostic pop

}   // namespace

// at the door: the second party or a party after «не приду» is the old structure leaking back
KN_ON(finale_act::friday::PartyAttended) {
    if (L.parties > 1) kn::invariantBroken("a second party: there is one Friday per playthrough");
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
