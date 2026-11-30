// 7.9 «Обе» (nika ≥ 5 and yara ≥ 5 at once): a video call, Irina doesn't look at the camera: «ты Яре то же самое говорил?».
// Nika's story (from the bridge if he went to Moscow; otherwise a screenshot of their night call), Yara saw it. Yara doesn't make a scene — she just stops answering. A consequence, not
// a choice: no toast. The numbers are cut by chapter7().
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<> c7Clash(bool moscow) {
    music("tension");
    page(Transition::FADE);   // time passes (w15: другой день)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::irina_call_day, .focus = { 0.6f, 0.45f } });   // her face, not a black phone; by day: her phone says 14:02
    co_await narrate("Видеозвонок. Ирина не смотрит в камеру.", Point { 0.85f, 0.55f }, 0.26f);   // right of her line, on its level: auto-placed it hid under his bubble and was read after it (layout pass 1); lower and wider: the English column stood above the page top (layout pass 3)
    co_await irina(Say { .text = "ты Яре то же самое говорил?", .at = Point { 0.567f, 0.45f }, .tailAt = Point { 0.4692f, 0.277f } });
    co_await papik(Say { .text = "что «то же самое»?", .at = Point { 0.583f, 0.733f }, .tailAt = Point { 0.8221f, 0.3592f } });   // to the inset under his face

    panel({ .rect = { 0.4f, 0.4f, 0.6f, 0.3f }, .bg = img::ch7::phone_hand_day, .focus = { 0.7f, 0.45f }, .zoom = 1.3f });   // the phone left of centre, the box right of it; 14:02: by day (PhoneClockTest)
    // the bridge exists only after Moscow (ClosedHoles.ClashStoryNeedsMoscow)
    if (moscow) {
        screen(screens7::phone("14:02", { { "Ника", "(история) мост. вечер. кто-то на фоне" } }));
        co_await narrate("Ирина показывает телефон. Ника выложила сторис с моста. На фоне — он. Смеётся.", Point { 0.74f, 0.4f }, 0.48f);   // wider: the column ran into «Яра видела» (layout pass 1)
    } else {
        screen(screens7::phone("14:02", { { "Ника", "(история) скрин созвона, 03:12. «мой ночной сосед»" } }));
        co_await narrate("Ирина показывает телефон. Ника выложила сторис: скрин их ночного созвона. В окошке — он. Смеётся.", Point { 0.74f, 0.4f }, 0.48f);   // right of the phone, like the Moscow one
    }
    co_await irina(Say { .text = "Яра видела.", .at = Point { 0.25f, 0.867f }, .tailAt = Point { 0.25f, 1.05f } });   // her hand holds the phone up: she is below the frame

    panel({ .rect = { 0, 0.4f, 0.4f, 0.3f }, .bg = img::ch7::phone_hand_day, .focus = { 0.5f, 0.45f }, .zoom = 1.6f });
    screen(screens7::phone("14:10", { { "Яра", "был(а) в сети 3 дня назад" } }));
    co_await narrate("Яра не скандалит. Она просто перестаёт отвечать.");

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch7::phone_hand, .focus = { 0.5f, 0.45f } });
    screen(screens7::phone("22:48", { { "Ника", "ты чё не пишешь?" }, { "Ника", "эй" } }));
    sound("buzz");
    co_await narrate("Вечером — Ника: «ты чё не пишешь?»");
    co_await papik(Say { .text = "Я не знаю, что ответить. Ни одной. Ни другой.", .kind = BubbleKind::THOUGHT, .at = Point { 0.244f, 0.269f }, .tailAt = Point { 0.25f, 1.05f } });   // the phone in his own hand
}

}   // namespace story

KN_SANDBOX(c7_clash) { co_await story::c7Clash(true); }
KN_SANDBOX(c7_clash_home) { co_await story::c7Clash(false); }
