// The city, the room, him, the cat, the cold plate.
#include "Scenes.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prNight() {
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::prologue::city });
    fx(Fx::DARK);
    co_await narrate("Ночь. Тот самый час, когда спят даже курьеры.", Point { 0.8661f, 0.193f });
    co_await narrate("В доме напротив горит одно окно. Потом гаснет и оно.", Point { 0.175f, 0.725f });

    panel({ .rect = { 0.55f, 0.38f, 0.45f, 0.62f }, .bg = img::prologue::window_lit, .focus = { 0.5f, 0.45f } });
    co_await narrate("Остаётся одно. Его.", Point { 0.6f, 0.06f });   // one box: two fragments read as two sentences in the wrong order

    panel({ .rect = { 0, 0.38f, 0.55f, 0.62f }, .bg = img::prologue::room, .focus = { 0.45f, 0.5f } });
    fx(Fx::VIGNETTE);
    co_await narrate("Комната. Стол. Монитор. Пахнет пылью и нагретым пластиком.", Point { 0.2636f, 0.19f });   // lower: its top was above «Остаётся одно. Его.» read before it (w16 a)
    co_await narrate("На втором экране бубнит Изя. Бесит. Зато хоть кто-то говорит.", Point { 0.2768f, 0.6535f });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9065f }, { 0, 1 } }, .bg = img::prologue::face, .focus = { 0.5f, 0.4f } });
    co_await narrate("Мешки под глазами — не от одной ночи. От всех сразу.", Point { 0.2427f, 0.2163f });
    co_await narrate("Сколько он так сидит, он и сам не скажет.", Point { 0.2391f, 0.6f });

    panel({ .rect = { 0.5f, 0.375f, 0.5f, 0.375f }, .quad = { { 0, 0.0667f }, { 1, 0 }, { 1, 1 }, { 0, 0.92f } }, .bg = img::prologue::cat });


    panel({ .rect = { 0, 0.4f, 0.5f, 0.32f }, .quad = { { 0.0147f, 0.0781f }, { 1, 0 }, { 1, 1 }, { 0, 0.893f } }, .bg = img::prologue::hands, .focus = { 0.5f, 0.6f } });
    sound("keys");
    co_await sfx("тык. тык-тык.", Point { 0.56f, 0.3075f });   // a step right: the three Russian lines ran off the page left (layout pass 3)
    co_await he(Say { .text = "Так", .kind = BubbleKind::THOUGHT, .at = Point { 0.9f, 0.14f }, .tailAt = Point { 0.9f, -0.1f } });   // up in the dark above the keys, off both hands: he is off the frame up (w38 a)

    panel({ .rect = { 0.2f, 0.7113f, 0.8f, 0.2887f }, .quad = { { 0, 0 }, { 1, 0.1732f }, { 1, 1 }, { 0, 1 } }, .bg = img::prologue::desk, .focus = { 0.45f, 0.6f } });

    co_await he(Say { .text = "Потом", .kind = BubbleKind::THOUGHT, .at = Point { -0.1266f, 0.725f }, .tailAt = Point { 0.05f, 1.05f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::prologue::room, .focus = { 0.6f, 0.4f }, .zoom = 1.3f });
    co_await narrate("В квартире тихо. Только кулеры гудят.", Point { 0.8562f, 0.1331f });
    co_await narrate("Он не помнит, когда последний раз говорил с кем-то вслух.", Point { 0.8525f, 0.625f });

    panel({ .rect = { 0.55f, 0.45f, 0.45f, 0.55f }, .bg = img::prologue::cat, .focus = { 0.58f, 0.35f }, .zoom = 1.3f });
    co_await narrate("Кот не считается.", Point { 0.7523f, 0.0746f });
    co_await cat(Say { .text = "Мяу", .at = Point { 0.175f, 0.6f }, .tailAt = Point { 0.4125f, 0.4875f } });

    panel({ .rect = { 0, 0.45f, 0.55f, 0.55f }, .bg = img::prologue::face, .focus = { 0.6f, 0.45f }, .zoom = 1.2f });   // his face in the crop: his lines have their tails
    co_await he(Say { .text = "…ладно. Считается.", .at = Point { 0.7726f, 0.0889f }, .tailAt = Point { 0.7625f, 0.275f } });
    co_await he(Say { .text = "Спи давай. Тебе завтра никуда не надо.", .at = Point { 0.2f, 0.35f }, .width = 0.37f, .tailAt = Point { 0.4875f, 0.4625f } });   // narrower and left: the English one lay on his temple (w32 a p. 3)   // on his hair, top left: at the top right it lay on his eye (FaceZoneTest); lower: its top was level with «…ладно. Считается.» read before it (w16 a); lower still: its corner touched that one's, two outlines that almost merged (w17 a)
    co_await he(Say { .text = "Мне тоже. Но я же не сплю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.86f }, .width = 0.37f, .tailAt = Point { 0.5f, 0.7f } });   // under «Спи давай…», same column: further right it was a staircase right and down (author, 2026-11-23)   // a column, as in English: two long lines lay as a strip (w22 a)
}

}   // namespace story

KN_SANDBOX(pr_night) { co_await story::prNight(); }
