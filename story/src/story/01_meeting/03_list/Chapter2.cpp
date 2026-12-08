// Chapter 2 «Тринадцать пунктов» (docs/chapters/02-thirteen.md). POV Papik, the first week with Kuni: their game
// (jabs, the list, «мяу», the forbidden name). Chapter 3 «Правда или действие» is its second half (split 2026-11-23, the
// author: «2я глава уж слишком длинная»): the tarot, his world from outside (Barsuk and Varya), the deck. One result
// for both: Ch2Result.
#include "Scenes.h"
#include "story/tarot/Scenes.h"

using namespace kn;

namespace story {

Scene<Ch2Result> chapter2(Ledger& L, const Ch1Result& ch1, const Inv1Result& inv1) {
    co_await chapter({ .title = "Глава 2. Тринадцать пунктов", .subtitle = "первая неделя" });
    Ch2Result r;
    r.master = co_await ch2Morning(L, ch1, inv1);
    r.jabs = co_await ch2Jabs(L);
    co_await ch2Banter(L);   // her jab, his three answers: the flirt is held by the player (EDITS «Романтическая ветка»)
    r.list = co_await ch2List(L);
    co_await ch2Sister(L);   // Irina and her workshop before chapter 6 (author 2026-11-23)
    r.ear = co_await ch2Meow(L, ch1);
    auto [dare, note] = co_await chapterTruthOrDare(L, r.ear);
    r.dare = std::move(dare);
    r.note = std::move(note);
    co_return r;
}

Scene<ch2::TruthOrDare> chapterTruthOrDare(Ledger& L, const ch2::Ear& ear) {
    co_await chapter({ .title = "Глава 3. Правда или действие", .subtitle = "конец первой недели" });
    co_await tarotCh2({ .after = "tender" });   // 🎴 minigame: cannot be skipped the first time
    co_await ch2Friday(L);
    auto dare = co_await ch2Dare(L);
    co_return ch2::TruthOrDare { .dare = std::move(dare), .note = co_await ch2After(L, ear) };
}

}   // namespace story

KN_SANDBOX(ch2) {
    story::Ledger L;
    L.moments.add(story::Moment::KUNI_PURRED_ON_PAPIKS_LAP);   // Ch1Result {}: LapStay, the first purr
    co_await story::chapter2(L, story::Ch1Result {}, story::Inv1Result {});
}

/// Chapter 3 «Правда или действие» alone (the second half of chapter 2's result), after the ear scratch.
KN_SANDBOX(ch2_truth) {
    story::Ledger L;
    co_await story::chapterTruthOrDare(L, story::ch2::EarScratch {});
}
