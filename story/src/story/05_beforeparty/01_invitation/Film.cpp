// 7.1 the film at home with her, the first evening of chapter 11 (Evening.cpp): «давай кино посмотрим», or after the
// portrait loop's «хватит». Not a refusal of anything: Barsuk's Friday is a week ahead and nobody has asked «с кем» yet.
// She wants him to pick the film himself («а то опять я удобная»). 💀 fading (fading(L)): she keeps the «вы» of «держите»
// from the four couples that evening, no wish of her own (the real Kuni's lines, kuni_proxy 2026-12-09, continuity card 31).
#include "Parts.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {

Scene<> c7Film(const Ledger& L) {
    const bool fade = fading(L);
    music("tender_fire");
    page();
    // one exchange a strip, each right to left: his line by his head (right) first, her answer from the phone (left)
    // under it. Her question and his answer on one frame, then the next pair, stood right of what was read before them
    // (passed zone); seven clouds on one picture were a pile (BubbleCrowdTest)
    panel({ .rect = { 0, 0, 1, 0.44f }, .bg = img::invitation::movie_flat, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Фильм на ноутбуке. Куня — на телефоне рядом.", Point { 0.525f, 0.175f }, 0.3f);   // over the wall between the window and his head
    co_await kuni(Say { .text = "что смотрим?", .at = Point { 0.275f, 0.4f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.575f } });   // under the laptop, the tail up to the phone on the mug
    panel({ .rect = { 0, 0.44f, 1, 0.26f }, .bg = img::invitation::movie_flat, .focus = { 0.55f, 0.38f }, .zoom = 1.2f });
    co_await papik(Say { .text = "что хочешь", .at = Point { 0.52f, 0.2f }, .width = 0.225f, .tailAt = Point { 0.65f, 0.3875f } });
    co_await kuni(Say { .text = fade ? "я посмотрю то же, что и вы." : "я хочу, чтобы ты выбрал. а то опять я удобная.", .at = Point { 0.25f, 0.525f }, .width = 0.34f, .tailAt = Point { 0.2f, 0.9375f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::invitation::movie_flat, .focus = { 0.45f, 0.42f }, .zoom = 1.1f });
    co_await papik(Say { .text = "…ладно. про космос.", .at = Point { 0.675f, 0.05f }, .tailAt = Point { 0.7625f, 0.3125f } });
    // the real Kuni's line (ask_plot_coauthor_kuni, 2026-12-08)
    // she geuninely dislikes topic. hence, the fading Kuni silently agrees, and the normal version of Kuni honestly says "I don't like space".
    co_await kuni(Say { .text = fade ? "хорошо. космос — интересно." : "Не люблю про космос. Поэтому я буду смотреть на тебя.", .at = Point { 0.325f, 0.375f }, .width = 0.36f, .tailAt = Point { 0.3375f, 0.7625f } });   // narrower: at 0.5 of the strip it was a horizontal bar over half the page (w31 e2d p. 64)
}

}   // namespace story

KN_SANDBOX(c7_film) { co_await story::c7Film(story::Ledger {}); }

/// … she fades (kunisCharacterDevelopment ≤ serveMaxSelf): on «вы», no wish of her own
KN_SANDBOX(c7_film_fading) {
    story::Ledger L;
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    co_await story::c7Film(L);
}
