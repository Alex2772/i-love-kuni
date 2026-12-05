// STUB. «Абонемент» (TASK_side_cast_expansion.md «Календарь», week 2), no number, 18–24 pages; only with Yara
// (`gymWithYara`: PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH and PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA):
//   вт / чт утро — Яра: зал, абонемент на полгода
// Yara is a fitness girl (docs/characters/yara); the half-year membership paid in advance later stands in the way of the
// move. His lie «у меня дома качалка» (02_world/01_wedding) pays off with ONE line of Kuni's when he first goes to a real
// gym. A page from Yara's side (1–2 thoughts, no captions).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/03_memory/04_edge/Images.h"
#include "story/05_beforeparty/07_gym/Images.h"

using namespace kn;

namespace story {

Scene<> chapterGym([[maybe_unused]] Ledger& L, [[maybe_unused]] const Ch7Result& ch7) {
    co_await chapter({ .title = "Абонемент" });
    // placeholder page: Yara's garage row (no gym art yet, docs/locations/gym), until the chapter is written
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::edge::garage_wide, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    co_await beat();
}

}   // namespace story

KN_SANDBOX(gym) {
    story::Ledger L;
    co_await story::chapterGym(L, story::Ch7Result {});
}
