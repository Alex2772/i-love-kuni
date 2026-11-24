// 8.5 «■■■■» всерьёз (name_count ≥ 5, kuni ≥ 6, she hasn't stopped): the only time in the game the forbidden name is said
// as a name, not as a weapon. He doesn't explode. Otherwise: «господин» (self ≤ 0) or «эй». 8.6 «Кто я»: the answer to
// the question from chapter 5 («а кто тогда?»), by `said_mine`.
#include "Parts.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<> c8Name(const Ledger& L, bool serious) {
    page();
    if (serious) {
        music(confidentMusic(L, "morning"));
        // the main beat of the book: not three equal strips (full-w8-H p35, both readers). Her name for him the big frame
        // on top, then a row: his face tall on the right (read first), her answer close on the left
        const auto& her = look(L, img::ch7::m_serious_name, img::ch7::m_serious_name_pink, img::ch7::m_serious_name_conf, img::ch7::m_serious_name_conf_pink);
        panel({ .rect = { 0, 0, 1, 0.52f }, .bg = her, .focus = { 0.5f, 0.4f } });
        co_await narrate("Тихо. Без подъёбки.", Point { 0.85f, 0.08f }, 0.26f);
        co_await kuni(Say { .text = "■■■■", .at = Point { 0.22f, 0.16f }, .tailAt = Point { 0.42f, 0.32f } });   // up-left, off its tail: the tail ended inside the balloon (TAILLESS, w20 e)
        co_await narrate("Это не оружие. Это имя.", Point { 0.16f, 0.84f }, 0.26f);   // its own corner, not under the bubble
        panel({ .rect = { 0.42f, 0.52f, 0.58f, 0.48f }, .bg = img::ch7::m_his_face, .focus = { 0.5f, 0.42f }, .zoom = 1.15f });
        co_await narrate("Он не взрывается. Долго молчит.", Point { 0.72f, 0.09f }, 0.52f);   // wider: «взрыва-ется» broke (layout pass 1)
        co_await papik(Say { .text = "…да?", .at = Point { 0.14f, 0.9f }, .tailAt = Point { 0.42f, 0.66f } });
        panel({ .rect = { 0, 0.52f, 0.42f, 0.48f }, .bg = her, .focus = { 0.5f, 0.6f }, .zoom = 1.6f });   // her face up the frame (focus 0.6: still on her chin in w12 e): her answer lay on her mouth (full-w11 e)
        co_await kuni(Say { .text = "ничего. просто послушай, как это звучит, когда не шутка.", .at = Point { 0.5f, 0.87f }, .width = 0.86f, .tailAt = Point { 0.28f, 0.6f } });   // the tail up left of the collar: to the middle it ran into the bell (w33 e p71)
        co_return;
    }
    panel({ .rect = { 0, 0, 1, 1 }, .bg = look(L, img::ch7::m_serious_name, img::ch7::m_serious_name_pink, img::ch7::m_serious_name_conf, img::ch7::m_serious_name_conf_pink), .focus = { 0.5f, 0.4f } });
    if (L.bonds.kunisCharacterDevelopment <= 0) {
        co_await kuni(Say { .text = "господин~", .at = Point { 0.78f, 0.12f }, .tailAt = Point { 0.6f, 0.3f } });
        co_await narrate("Слово лежит между ними, как лишняя ступенька.");
    } else {
        co_await kuni(Say { .text = "эй", .at = Point { 0.683f, 0.067f }, .tailAt = Point { 0.6f, 0.3f } });
        co_await papik(Say { .text = "что?", .at = Point { 0.5f, 0.067f }, .tailAt = Point { -0.05f, 0.66f } });
        co_await kuni(Say { .text = "ничего. эй.", .at = Point { 0.5f, 0.733f }, .tailAt = Point { 0.6f, 0.58f } });
    }
}

Scene<> c8WhoAmI(const Ledger& L, const Inv2Result& inv2) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = look(L, img::ch7::m_porch_fence, img::ch7::m_porch_fence_pink, img::ch7::m_porch_fence_conf, img::ch7::m_porch_fence_conf_pink), .focus = { 0.6f, 0.5f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "ты ж спрашивал, кто я тогда. если не дочь.", .at = Point { 0.2f, 0.62f }, .tailAt = Point { 0.2f, 0.36f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = look(L, img::ch7::m_serious_name, img::ch7::m_serious_name_pink, img::ch7::m_serious_name_conf, img::ch7::m_serious_name_conf_pink), .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    if (inv2.saidMine()) {
        co_await kuni(Say { .text = "я ответила crush'у раньше, чем тебе. «мой».", .at = Point { 0.857f, 0.16f }, .tailAt = Point { 0.5f, 0.48f } });
        co_await narrate("Пауза.");
        co_await kuni(Say { .text = "ну. в смысле — ты мой. не наоборот. не обольщайся~", .at = Point { 0.152f, 0.16f }, .tailAt = Point { 0.5f, 0.48f } });
    } else {
        co_await kuni(Say { .text = "я не знаю, кто я тебе", .at = Point { 0.86f, 0.107f }, .tailAt = Point { 0.5f, 0.48f } });
        co_await kuni(Say { .text = "но я знаю, кто я. я Куни. я сама так решила.", .at = Point { 0.146f, 0.16f }, .tailAt = Point { 0.5f, 0.48f } });
    }
}

}   // namespace story

KN_SANDBOX(c8_name) {
    co_await story::c8Name(story::Ledger {}, true);
    co_await story::c8Name(story::Ledger {}, false);
}

KN_SANDBOX(c8_who) {
    co_await story::c8WhoAmI(story::Ledger {}, story::Inv2Result { .crush = story::inv2::CrushMine {} });
    co_await story::c8WhoAmI(story::Ledger {}, story::Inv2Result {});
}
