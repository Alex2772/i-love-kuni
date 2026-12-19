// 8.5 «■■■■» всерьёз (name_count ≥ 5, kuni ≥ 6, she hasn't stopped): the only time in the game the forbidden name is said
// as a name, not as a weapon. He doesn't explode. Otherwise: «господин» (self ≤ 0) or «эй». 8.6 «Кто я»: the answer to
// the question from chapter 5 («а кто тогда?»), by `said_mine`.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/03_morning/Images.h"

using namespace kn;

namespace story {

Scene<> c8Name(const Ledger& L, bool serious) {
    page();
    // the main beat of the book: not three equal strips (full-w8-H p35, both readers). Her name for him the big frame
    // on top, then a row: his face tall on the right (read first), her answer close on the left
    const auto& her = img::morning::m_serious_name;
    panel({ .rect = { 0, 0, 1, 0.52f }, .bg = her, .focus = { 0.5f, 0.4f } });
    co_await narrate("Тихо. Без подъёбки.", Point { 0.85f, 0.08f }, 0.26f);
    co_await kuni(Say { .text = "■■■■", .at = Point { 0.22f, 0.16f }, .tailAt = Point { 0.3255f, 0.2444f } });   // up-left, off its tail: the tail ended inside the balloon (TAILLESS, w20 e)
    co_await narrate("Это не оружие. Это имя.", Point { 0.16f, 0.84f }, 0.26f);   // its own corner, not under the bubble
    panel({ .rect = { 0.42f, 0.52f, 0.58f, 0.48f }, .bg = img::morning::m_his_face, .focus = { 0.5f, 0.42f }, .zoom = 1.15f });
    co_await narrate("Он не взрывается. Долго молчит.", Point { 0.72f, 0.09f }, 0.52f);   // wider: «взрыва-ется» broke (layout pass 1)
    co_await papik(Say { .text = "…да?", .at = Point { 0.14f, 0.9f }, .tailAt = Point { 0.3004f, 0.7625f } });
    panel({ .rect = { 0, 0.52f, 0.42f, 0.48f }, .bg = her, .focus = { 0.5f, 0.6f }, .zoom = 1.6f });   // her face up the frame (focus 0.6: still on her chin in w12 e): her answer lay on her mouth (full-w11 e)
    co_await kuni(Say { .text = "это всё…", .at = Point { 0.5f, 0.8275f }, .width = 0.425f, .tailAt = Point { 0.4875f, 0.6f } });   // the tail up left of the collar: to the middle it ran into the bell (w33 e p71)
    co_await beat();
}

}   // namespace story

KN_SANDBOX(c8_name) {
    co_await story::c8Name(story::Ledger {}, true);
    co_await story::c8Name(story::Ledger {}, false);
}
