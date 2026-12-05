// «Не на два дня» (TASK_side_cast_expansion.md «Календарь», week 2), no number; only back from Moscow and nika ≥
// Thresholds::nikaMoveTalk (Start.cpp):
//   чт вечер — Ника: «приезжай ещё. только не на два дня», боссы, билет на субботу, он говорит Куне
// The talk, the bosses, the ticket and telling Kuni are MoscowRelocation.cpp. Barsuk learns it at the Friday, live
// (06_finale/01_friday/Farewell.cpp), not on the phone. To be written: +8 pages.
#include "story/05_beforeparty/01_invitation/Parts.h"

using namespace kn;

namespace story {

Scene<ch7::Move> chapterNotTwoDays(Ledger& L) {
    co_await chapter({ .title = "Не на два дня" });
    co_return co_await c7MoscowRelocation(L);
}

}   // namespace story

KN_SANDBOX(not_two_days) {
    story::Ledger L;
    L.bonds.papikBondToNika = story::Thresholds::nikaMoveTalk;
    co_await story::chapterNotTwoDays(L);
}
