// 1.3 «Мрамор» 🔥 📚 (from the story «падал, думал, куда опереться, чтобы не обидеть»). The clock says 03:47, the
// pendulum hangs still. She slips on the stairs; three panels of slow motion, his thoughts on top. The tail teaches
// the player the rule: tail up = pleased, wrapped around = trust. No choice.
#include "Scenes.h"
#include "story/01_meeting/01_rain/Images.h"
#include "story/01_meeting/01_rain/Lines.h"

using namespace kn;

namespace story {

Scene<> ch1Marble() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::hall_clock, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    music("mystery");
    sound("door");
    co_await narrate("В холле тепло. Пахнет воском.", Point { 0.8606f, 0.1427f });
    // co_await narrate("Напольные часы: 03:47. Маятник стоит неподвижно.", Point { 0.1509f, 0.1743f });
    co_await papik(Say { .text = "Стоят. Надо бы починить. Потом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.8f }, .tailAt = Point { -0.05f, 0.84f } });   // he looks at the clock from off the frame: by the page edge, not down into her panel; the trail inside the frame (w5a)

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::stairs_slip, .focus = { 0.5f, 0.3f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    // co_await narrate("Рубашка ей едва до бёдер, рукава болтаются ниже пальцев.", Point { 0.875f, 0.14f });   // inside her panel, below his thought (w5a: read before it)
    // co_await narrate("Мокрые босые ноги. Мокрый мрамор.", Point { 0.8706f, 0.8f });

    page();
    // two panels (the author, w22 a): a close-up strip of her face with the shout right by her mouth, then the whole fall
    // with the raised hands free; on one full-page panel the shout either hid an arm or sat far from the mouth
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::rain::stairs_slip, .focus = { 0.6f, 0.2f }, .zoom = 1.4f });   // not closer: at 1.8 her face filled the strip and the shout had no room by the mouth (w22 a)
    sound("bell_collar");
    co_await kuni(Say { .text = "Ой бля!!", .kind = BubbleKind::SHOUT, .at = Point { 0.84f, 0.66f }, .tailAt = Point { 0.6f, 0.6f } });   // over her right sleeve under the raised hand, the tail to beside her mouth (w22 a)
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::rain::stairs_slip, .focus = { 0.5f, 0.36f } });   // the fall from the raised hands down to his (w22 a)
    co_await sfx("шурх", Point { 0.25f, 0.5f });   // on the flying hair and shirt (w22 a)
    // co_await papik.think("За плечо — вывихну.", Point { 0.2648f, 0.5336f });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::rain::stairs_catch_calm, .focus = { 0.5f, 0.35f } });
    music("tender");   // the clock and the slip are the house's magic, the catch is theirs
    // he does not blush here: he is busy catching her (EDITS «Романтическая ветка», step 1: only she blushes, once, at «красивое имя»)
    co_await narrate("Поймал. Сам не понял, как.", Point { 0.8776f, 0.1331f });
    co_await sfx("хвать!", Point { 0.2f, 0.6f });   // off his hand on her side (w3a, item 1); the caption names no place: his hands are on her shoulder and arm (w7a p45)
    // co_await papik.think("Не смотреть. Не смотреть. Не смотреть.", Point { 0.1792f, 0.1484f });
    // by her face in the catch: in the tail close-up she is off the frame and the tail up read as nobody's (w6a)
    co_await kuni(Say { .text = "Ты горячий", .at = Point { 0.82f, 0.42f }, .width = 0.175f, .tailAt = Point { 0.62f, 0.22f } });

    // One full-width panel (was two side by side: readers took the left «Ты горячий» before the tail): the order is top to bottom.
    panel({ .rect = { 0, 0.45f, 1, 0.3f }, .bg = img::rain::tail, .focus = { 0.4106f, 0.5898f }, .zoom = 1.f });
    sound("bell_collar");
    // co_await narrate("Из-под подола — хвост. Трубой. Обвивает ему запястье.", Point { 0.85f, 0.15f });
    co_await papik(Say { .text = "Это ты ледяная", .at = Point { 0.2f, 0.5f }, .tailAt = Point { 0.525f, 0.3f } });   // to his hand with the watch

    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::rain::stairs_catch, .focus = { 0.4356f, 0.2022f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "Нет. Ты горячий~", .at = Point { 0.9f, 0.3f }, .width = 0.17f, .tailAt = Point { 0.74f, 0.45f } });
    // co_await narrate("Он молча ставит её на ступеньку.", Point { 0.2f, 0.2f });
    co_await papik(Say { .text = PAPIK_RECORDED_HER_TAIL, .kind = BubbleKind::THOUGHT, .at = Point { 0.19f, 0.5f }, .width = 0.29f, .tailAt = Point { 0.45f, 0.45f } });   // left of him; narrow enough that the English one is a column too
}

}   // namespace story

KN_SANDBOX(ch1_marble) { co_await story::ch1Marble(); }
