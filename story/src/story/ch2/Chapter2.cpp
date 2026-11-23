// Chapter 2 «Тринадцать пунктов» (docs/chapters/02-thirteen.md). POV Papik, the first week with Kuni: their game
// (jabs, «мяу», the forbidden name), his world from outside (Barsuk and Varya), the deck «Правда или действие».
#include "Scenes.h"
#include "story/tarot/Scenes.h"

using namespace kn;

namespace story {

Scene<Ch2Result> chapter2(Ledger& L, const Ch1Result& ch1, const Inv1Result& inv1) {
    co_await chapter({ .title = "Глава 2. Тринадцать пунктов", .subtitle = "первая неделя" });
    Ch2Result r;
    r.master = co_await ch2Morning(L, ch1, inv1);
    r.jabs = co_await ch2Jabs(L);
    r.list = co_await ch2List(L);
    co_await ch2Sister();   // Irina and her workshop before chapter 5 (author 2026-11-23)
    r.ear = co_await ch2Meow(L, ch1);
    co_await tarotCh2({ .after = "tender" });   // 🎴 minigame: cannot be skipped the first time
    co_await ch2Friday(L);
    r.dare = co_await ch2Dare(L);
    r.note = co_await ch2After(L, r.ear);
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch2) {
    story::Ledger L;
    co_await story::chapter2(L, story::Ch1Result {}, story::Inv1Result {});
}
