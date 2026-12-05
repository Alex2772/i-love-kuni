// STUB. «Глава 12. Домосед» (TASK_side_cast_expansion.md «Календарь», week 2), every route, 30–36 pages:
//   пн–чт вечера — работа; видеосвязь с Никой (две чашки)
//   вт вечер — Барсук вытаскивает гулять, «вы поебались?»
// Plus one Kuni interlude at most (her fear that he will leave her world). Days as in chapters 6–8: a morning (with Kuni
// or without), the day's event, the evening at work, no weekday captions. Nika only if she is in his life (`ch7.visit`),
// «вы поебались?» only after the trip (`ch7.visitedNika()`), after he shows Barsuk her photo.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/06_homebody/Images.h"

using namespace kn;

namespace story {

Scene<> chapterHomebody([[maybe_unused]] Ledger& L, [[maybe_unused]] const Ch7Result& ch7) {
    co_await chapter({ .title = "Глава 12. Домосед" });
    // placeholder page: his flat, until the chapter is written
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::invitation::movie_flat, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    co_await beat();
}

}   // namespace story

KN_SANDBOX(homebody) {
    story::Ledger L;
    co_await story::chapterHomebody(L, story::Ch7Result {});
}
