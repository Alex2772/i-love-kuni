// STUB. «Глава 13. Капот» (TASK_side_cast_expansion.md «Календарь», week 2), every route, 20–24 pages:
//   ср — Ирина: капот (ушла с работы — днём: «у меня теперь каждый день суббота»; не ушла — вечером после её работы).
//        Без мастерской — обед у родителей
// With the workshop (`ch4.workshop()`) the hood closes their Saturdays with a deed («капот сам себя не покрасит», his
// «потом»), `ch7.irinaQuit` picks day or evening. Without it: lunch at his parents' (also the seed of mum in Nika's
// epilogue).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/02_world/02_workshop/Images.h"
#include "story/05_beforeparty/08_hood/Images.h"

using namespace kn;

namespace story {

Scene<> chapterHood([[maybe_unused]] Ledger& L, [[maybe_unused]] const Ch4Result& ch4, [[maybe_unused]] const Ch7Result& ch7) {
    co_await chapter({ .title = "Глава 13. Капот" });
    // placeholder page: Irina's workshop, until the chapter is written
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::workshop::clicker_workshop, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    co_await beat();
}

}   // namespace story

KN_SANDBOX(hood) {
    story::Ledger L;
    co_await story::chapterHood(L, story::Ch4Result {}, story::Ch7Result {});
}
