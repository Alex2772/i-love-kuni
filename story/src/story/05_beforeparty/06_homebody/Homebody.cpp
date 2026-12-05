// «Глава 12. Домосед» (TASK_side_cast_expansion.md «Календарь», week 2), every route: Monday to Thursday.
//   пн вечер — after the shower, Nika on video (the Moscow route), her one green mug; otherwise the courier («спасибо» —
//        the first word of the day) and noodles at the desk
//   вт — asleep at 09:57, the standup (the release is on Thursday), a failing migration; the evening: Barsuk at the
//        door, «одевайся. гулять.», «телефон оставь» (airplane mode: no Kuni on the walk), the walk round their unnamed
//        city: Varya's pottery Tuesdays and her crooked mug, his badge, the kiosk (seeds Varya does not allow at home,
//        «у меня пятница»), Тёмыч gone to Piter, counting the couples for Friday; the swings: «ну чё, как Ника?», her
//        photo, «вы поебались?» (only after the trip) or his own road; Barsuk stops, turns round, hands still behind his
//        back: «ты ж не свалишь туда, а?» / «ты ж не запрёшься опять?» («выйду. на качели. сам.»); Kuni alone on the
//        stairs of her hall, one grey tick; home, the messages come at once, the night at the migration
//   ср — the lead at noon; Barsuk's «живой?»; at night Nika again, and now there are two mugs (never said: the frame
//        lets the reader see)
//   чт — the release goes out; the street of the walk from his window; he goes to the swings alone, Barsuk calls
// Kuni's lines are hers (kuni_proxy, 2026-12-05). Days by the light, the phone clock and the fades, no weekday captions.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/05_one_shirt/Images.h"
#include "story/05_beforeparty/06_homebody/Images.h"

using namespace kn;

namespace story {

namespace {

/// His team lead: a voice in his headset and a name in the work chat, never drawn.
constexpr kn::Character lead { .id = "lead", .name = "Тимлид" };

/// The delivery man of Monday evening: the only person he sees that day.
constexpr kn::Character courier { .id = "courier", .name = "Курьер" };

/// What Barsuk asks him about on the swings: the trip, the girl who called him, the girl of the garage, or his own four
/// walls. Read off the deeds of chapter 11, the trip first.
struct AskNika {};        // back from Moscow: the photo, «вы поебались?»
struct AskNikaCalled {};  // she called him («приезжай»), he did not go
struct AskYara {};        // Yara called about the garage
struct AskHome {};        // nobody: Kuni and «из дома когда выходил?»
using Ask = std::variant<AskNika, AskNikaCalled, AskYara, AskHome>;

Ask whatBarsukAsks(const Ch7Result& ch7) {
    if (ch7.visitedNika()) return AskNika {};
    if (!std::holds_alternative<ch7::VisitNotOffered>(ch7.visit)) return AskNikaCalled {};
    if (std::holds_alternative<ch7::YaraCalled>(ch7.yara)) return AskYara {};
    return AskHome {};
}

// ---------------------------------------------------------------------------------------------------------------------
// Monday

/// The Moscow route, Monday night after «иди в душ»: wet hair, Nika on the laptop from her kitchen. On her table one mug,
/// her green one: nobody looks at it yet.
Scene<> mondayCall() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::him_call_mon, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "ну что. доехал?", .at = Point { 0.85f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.45f } });
    co_await papik(Say { .text = "доехал. помылся.", .at = Point { 0.15f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.27f, 0.25f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "у меня тут тихо стало.", .at = Point { 0.82f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.45f, 0.3f } });
    co_await nika(Say { .text = "непривычно, блин.", .at = Point { 0.8f, 0.35f }, .join = true, .width = 0.2f, .tailAt = Point { 0.82f, 0.12f } });
    co_await papik(Say { .text = "два дня всего было.", .at = Point { 0.15f, 0.82f }, .width = 0.22f, .tailAt = Point { -0.05f, 1.05f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.42f, 0.4f }, .zoom = 1.15f });
    co_await nika(Say { .text = "два дня — это много.", .at = Point { 0.86f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.3f } });
    co_await nika(Say { .text = "если из дома не выходишь.", .at = Point { 0.86f, 0.36f }, .join = true, .width = 0.2f, .tailAt = Point { 0.86f, 0.1f } });
    co_await nika(Say { .text = "завтра в десять?", .at = Point { 0.15f, 0.8f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.55f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::him_call_mon, .focus = { 0.3f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "в десять.", .at = Point { 0.75f, 0.2f }, .tailAt = Point { 0.55f, 0.35f } });
}

/// The other routes, Monday evening: the noodles at the desk, the phone dark beside them. The whole world is this desk.
Scene<> mondayAlone() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::door_courier, .focus = { 0.55f, 0.4f } });
    co_await courier(Say { .text = "ваш заказ.", .at = Point { 0.4f, 0.1f }, .tailAt = Point { 0.67f, 0.26f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::door_courier, .focus = { 0.42f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "спасибо.", .at = Point { 0.64f, 0.14f }, .tailAt = Point { 0.5f, 0.3f } });
    co_await papik(Say { .text = "первое слово за день.", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.62f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.5f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::desk_noodles, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::desk_noodles, .focus = { 0.42f, 0.42f }, .zoom = 1.25f });
    co_await papik(Say { .text = "понедельник. вторник. какая разница.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.55f, 0.4f } });
}

// ---------------------------------------------------------------------------------------------------------------------
// Tuesday: the work

/// The standup: the release is on Thursday, his part is the migration. He corrects a detail even in his head.
Scene<> tuesdayMorning() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::bed_morning, .focus = { 0.5f, 0.5f } });
    sound("buzz");
    co_await sfx("вжж", Point { 0.5f, 0.78f });   // the phone on the floor
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::bed_morning, .focus = { 0.4f, 0.6f }, .zoom = 1.25f });
    co_await lead(Say { .text = "ты где? стендап через три минуты.", .at = Point { 0.3f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.95f } });   // from the phone on the floor
    co_await papik(Say { .text = "м-м… бегу.", .at = Point { 0.38f, 0.6f }, .tailAt = Point { 0.66f, 0.4f } });
}

Scene<> standup() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_day, .focus = { 0.5f, 0.5f } });
    screen(screens7::chat({ "$ make test", "running 412 tests…" }, 6));
    co_await lead(Say { .text = "так. релиз в четверг, к шести. успеваем?", .at = Point { 0.82f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.56f, 0.45f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.38f, 0.42f }, .zoom = 2.f });
    co_await papik(Say { .text = "бэк готов. осталась миграция.", .at = Point { 0.74f, 0.1f }, .width = 0.42f, .tailAt = Point { 0.55f, 0.35f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.55f, 0.47f }, .zoom = 2.f });
    screen(screens7::chat({ "$ make test", "running 412 tests…", "ok" }, 6));
    co_await lead(Say { .text = "красава. только не как в прошлый раз.", .at = Point { 0.3f, 0.13f }, .width = 0.5f, .tailAt = Point { 0.5f, 0.4f } });
    co_await papik(Say { .text = "в прошлый раз упало не у меня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.78f }, .width = 0.45f, .tailAt = Point { 0.55f, 0.95f } });
}

/// The afternoon: three tests of 412 fall on his migration; the lead in the work chat.
Scene<> tuesdayBug() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::desk_bug, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "ну конечно.", .at = Point { 0.15f, 0.15f }, .tailAt = Point { 0.3f, 0.35f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::desk_bug, .focus = { 0.45f, 0.42f }, .zoom = 1.25f });
    co_await lead(Say { .text = "как там миграция?", .at = Point { 0.86f, 0.1f }, .width = 0.2f, .tailAt = Point { 1.05f, 0.3f } });
    co_await papik(Say { .text = "три теста падают. к вечеру разберусь.", .at = Point { 0.75f, 0.42f }, .width = 0.24f, .tailAt = Point { 0.45f, 0.35f } });
    co_await lead(Say { .text = "если что — я до восьми. у меня малой всё равно не спит.", .at = Point { 0.16f, 0.8f }, .width = 0.28f, .tailAt = Point { -0.05f, 1.05f } });
}

// ---------------------------------------------------------------------------------------------------------------------
// Tuesday evening: Barsuk

/// The doorbell: nobody is expected. Barsuk straight from work, his hands behind his back: «одевайся. гулять.» He
/// decides one thing for him: that he goes out tonight, and without the phone.
Scene<> barsukAtTheDoor() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::homebody::desk_doorbell, .focus = { 0.5f, 0.5f } });
    sound("doorbell");
    co_await sfx("дзынь", Point { 0.12f, 0.2f });   // the hallway, behind the room door
    co_await papik(Say { .text = "я никого не жду.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.75f }, .width = 0.22f, .tailAt = Point { 0.45f, 0.45f } });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::homebody::door_barsuk, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "одевайся.", .at = Point { 0.88f, 0.12f }, .tailAt = Point { 0.7f, 0.25f } });
    co_await barsuk(Say { .text = "гулять.", .at = Point { 0.88f, 0.45f }, .join = true, .tailAt = Point { 0.88f, 0.12f } });

    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.5f }, .bg = img::homebody::door_papik, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "я работаю.", .at = Point { 0.82f, 0.12f }, .tailAt = Point { 0.6f, 0.28f } });
    panel({ .rect = { 0, 0, 0.45f, 0.5f }, .bg = img::homebody::door_barsuk, .focus = { 0.66f, 0.27f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "ты всегда работаешь.", .at = Point { 0.3f, 0.25f }, .width = 0.45f, .tailAt = Point { 0.45f, 0.3f } });
    co_await barsuk(Say { .text = "одевайся.", .at = Point { 0.25f, 0.82f }, .tailAt = Point { 0.45f, 0.6f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::door_phone, .focus = { 0.5f, 0.5f } });
    screen(screens7::phone("19:14", {}));
    co_await barsuk(Say { .text = "и телефон оставь.", .at = Point { 0.85f, 0.12f }, .width = 0.22f, .tailAt = Point { 1.05f, 0.05f } });
    screen(screens7::phone("19:14", { screens7::status("авиарежим") }));
    co_await papik(Say { .text = "…авиарежим.", .at = Point { 0.15f, 0.55f }, .width = 0.2f, .tailAt = Point { 0.3f, 1.05f } });
    co_await barsuk(Say { .text = "ладно. отшельник.", .at = Point { 0.15f, 0.85f }, .width = 0.2f, .tailAt = Point { -0.05f, 1.05f } });
}

/// Out of the door, the street of their city (docs/locations/city): Varya's Tuesdays, the badge, the crooked mug.
Scene<> walkOut() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::walk_01, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::walk_02, .focus = { 0.4f, 0.3f }, .zoom = 1.3f });
    co_await barsuk(Say { .text = "Варя на гончарку записалась.", .at = Point { 0.12f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.28f, 0.3f } });
    co_await barsuk(Say { .text = "по вторникам.", .at = Point { 0.12f, 0.6f }, .join = true, .width = 0.2f, .tailAt = Point { 0.12f, 0.15f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::walk_02, .focus = { 0.5f, 0.35f } });
    co_await papik(Say { .text = "и ты свободен.", .at = Point { 0.9f, 0.1f }, .tailAt = Point { 0.72f, 0.25f } });
    co_await barsuk(Say { .text = "и я свободен.", .at = Point { 0.13f, 0.38f }, .tailAt = Point { 0.32f, 0.47f } });
    co_await barsuk(Say { .text = "дома без неё тихо. как у тебя. бр-р.", .at = Point { 0.13f, 0.76f }, .join = true, .width = 0.25f, .tailAt = Point { 0.13f, 0.38f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::walk_02, .focus = { 0.51f, 0.35f }, .zoom = 1.8f });
    co_await papik(Say { .text = "бейдж.", .at = Point { 0.72f, 0.1f }, .tailAt = Point { 0.82f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::walk_badge, .focus = { 0.32f, 0.35f }, .zoom = 1.8f });
    co_await barsuk(Say { .text = "а, бля.", .at = Point { 0.82f, 0.12f }, .tailAt = Point { 0.6f, 0.25f } });
    co_await barsuk(Say { .text = "с работы — сразу к тебе. весь день на шее, уже не чувствую.", .at = Point { 0.3f, 0.82f }, .width = 0.55f, .tailAt = Point { 0.42f, 0.62f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::walk_cafe, .focus = { 0.5f, 0.4f } });
    co_await barsuk(Say { .text = "она мне кружку слепила.", .at = Point { 0.12f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.28f } });
    co_await barsuk(Say { .text = "кривую. ручка отваливается.", .at = Point { 0.12f, 0.5f }, .join = true, .width = 0.22f, .tailAt = Point { 0.12f, 0.12f } });
    co_await barsuk(Say { .text = "я с неё каждый день пью.", .at = Point { 0.16f, 0.86f }, .join = true, .width = 0.22f, .tailAt = Point { 0.12f, 0.5f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::walk_cafe, .focus = { 0.68f, 0.35f }, .zoom = 1.25f });
    co_await papik(Say { .text = "покажешь в пятницу.", .at = Point { 0.85f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.65f, 0.3f } });
    co_await barsuk(Say { .text = "хуй тебе. она моя.", .at = Point { 0.15f, 0.75f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.6f } });
}

/// The kiosk on the way: seeds, which Varya does not let into the house, and the Friday he keeps for his own.
Scene<> walkKiosk() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::walk_kiosk, .focus = { 0.5f, 0.45f } });
    co_await barsuk(Say { .text = "семечки. два.", .at = Point { 0.14f, 0.1f }, .tailAt = Point { 0.5f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::walk_kiosk, .focus = { 0.83f, 0.32f }, .zoom = 1.8f });
    co_await papik(Say { .text = "ты ж не грызёшь.", .at = Point { 0.78f, 0.1f }, .width = 0.3f, .tailAt = Point { 0.7f, 0.33f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::walk_kiosk, .focus = { 0.54f, 0.4f }, .zoom = 1.8f });
    co_await barsuk(Say { .text = "дома не грызу. Варя не даёт.", .at = Point { 0.17f, 0.52f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.48f } });
    co_await barsuk(Say { .text = "шелуха.", .at = Point { 0.14f, 0.9f }, .join = true, .tailAt = Point { 0.17f, 0.52f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::walk_kiosk, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await barsuk(Say { .text = "у нас в пятницу корпоратив.", .at = Point { 0.12f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.47f, 0.38f } });
    co_await barsuk(Say { .text = "не иду. у меня пятница.", .at = Point { 0.12f, 0.4f }, .join = true, .width = 0.22f, .tailAt = Point { 0.12f, 0.1f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::walk_seeds, .focus = { 0.72f, 0.38f }, .zoom = 1.25f });
    co_await papik(Say { .text = "у тебя каждую неделю пятница.", .at = Point { 0.3f, 0.82f }, .width = 0.45f, .tailAt = Point { 0.5f, 0.6f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::walk_kiosk, .focus = { 0.54f, 0.4f }, .zoom = 1.6f });
    co_await barsuk(Say { .text = "вот.", .at = Point { 0.75f, 0.1f }, .tailAt = Point { 0.55f, 0.28f } });
    co_await barsuk(Say { .text = "и чтоб так и было.", .at = Point { 0.28f, 0.82f }, .width = 0.42f, .tailAt = Point { 0.45f, 0.6f } });
}

/// His fear, not said: Тёмыч left for Piter, and he counts the couples for Friday on his fingers.
Scene<> walkCount() {
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::homebody::walk_02, .focus = { 0.4f, 0.3f }, .zoom = 1.25f });
    co_await barsuk(Say { .text = "у нас Тёмыч уволился. в Питер.", .at = Point { 0.85f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.3f } });
    co_await barsuk(Say { .text = "третий за год.", .at = Point { 0.85f, 0.55f }, .join = true, .width = 0.2f, .tailAt = Point { 0.85f, 0.15f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::homebody::walk_count, .focus = { 0.5f, 0.4f } });
    co_await barsuk(Say { .text = "в пятницу: мы с Варей — раз.", .at = Point { 0.85f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.47f, 0.2f } });
    co_await barsuk(Say { .text = "Олька со своим — два. Катька — три.", .at = Point { 0.85f, 0.38f }, .join = true, .width = 0.22f, .tailAt = Point { 0.85f, 0.1f } });
    co_await barsuk(Say { .text = "и ты — четыре.", .at = Point { 0.15f, 0.62f }, .width = 0.2f, .tailAt = Point { 0.33f, 0.4f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.45f }, .bg = img::homebody::walk_count, .focus = { 0.59f, 0.32f }, .zoom = 2.f });
    co_await papik(Say { .text = "я один.", .at = Point { 0.78f, 0.1f }, .tailAt = Point { 0.6f, 0.3f } });
    panel({ .rect = { 0, 0, 0.5f, 0.45f }, .bg = img::homebody::walk_count, .focus = { 0.41f, 0.3f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "пока.", .at = Point { 0.3f, 0.24f }, .tailAt = Point { 0.45f, 0.36f } });
    co_await barsuk(Say { .text = "в позапрошлом году семь пар было.", .at = Point { 0.24f, 0.8f }, .width = 0.45f, .tailAt = Point { 0.45f, 0.6f } });
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::homebody::walk_02, .focus = { 0.6f, 0.32f }, .zoom = 1.8f });
    co_await papik(Say { .text = "разъезжаются.", .at = Point { 0.75f, 0.1f }, .width = 0.3f, .tailAt = Point { 0.55f, 0.3f } });
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::homebody::walk_01, .focus = { 0.4f, 0.6f }, .zoom = 1.4f });
    co_await barsuk(Say { .text = "ну.", .at = Point { 0.25f, 0.3f }, .tailAt = Point { 0.45f, 0.48f } });
    co_await barsuk(Say { .text = "о. качели. пошли посидим.", .at = Point { 0.2f, 0.85f }, .width = 0.25f, .tailAt = Point { 0.33f, 0.62f } });
}

/// The swings: the trip and its photo, «вы поебались?» and the honest answer (they slept side by side, dressed).
Scene<> swingsNika() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "ну чё. как Ника?", .at = Point { 0.12f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_answer, .focus = { 0.53f, 0.35f } });
    co_await papik(Say { .text = "…нормально.", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.6f, 0.25f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_swings, .focus = { 0.37f, 0.4f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "«нормально».", .at = Point { 0.3f, 0.2f }, .tailAt = Point { 0.45f, 0.45f } });
    co_await barsuk(Say { .text = "фотку покажи. ты ж с телефоном, авиарежимщик.", .at = Point { 0.27f, 0.8f }, .width = 0.45f, .tailAt = Point { 0.45f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_photo, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "о.", .at = Point { 0.84f, 0.1f }, .tailAt = Point { 0.34f, 0.08f } });
    co_await barsuk(Say { .text = "а чё она кулак подняла?", .at = Point { 0.84f, 0.32f }, .join = true, .width = 0.2f, .tailAt = Point { 0.84f, 0.1f } });
    co_await papik(Say { .text = "под памятник косит.", .at = Point { 0.16f, 0.82f }, .width = 0.22f, .tailAt = Point { 0.3f, 1.05f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_ask, .focus = { 0.5f, 0.35f }, .zoom = 1.4f });
    co_await barsuk(Say { .text = "смешная.", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.62f, 0.22f } });
    co_await barsuk(Say { .text = "криво ж сфоткал.", .at = Point { 0.76f, 0.46f }, .join = true, .width = 0.3f, .tailAt = Point { 0.82f, 0.1f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_swings, .focus = { 0.69f, 0.45f }, .zoom = 2.f });
    co_await papik(Say { .text = "она так же сказала.", .at = Point { 0.25f, 0.78f }, .width = 0.35f, .tailAt = Point { 0.42f, 0.56f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.4f } });
    co_await barsuk(Say { .text = "вы поебались?", .at = Point { 0.82f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.6f, 0.3f } });
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f } });
    co_await papik(Say { .text = "нет.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.65f, 0.3f } });
    co_await papik(Say { .text = "спали рядом. в одежде.", .at = Point { 0.25f, 0.8f }, .width = 0.35f, .tailAt = Point { 0.45f, 0.5f } });
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.35f }, .zoom = 1.8f, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "…в одежде.", .at = Point { 0.12f, 0.12f }, .tailAt = Point { 0.3f, 0.35f } });
    co_await barsuk(Say { .text = "и тебе норм?", .at = Point { 0.12f, 0.55f }, .join = true, .tailAt = Point { 0.12f, 0.12f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "мне хорошо было.", .at = Point { 0.82f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.35f } });
    co_await barsuk(Say { .text = "ну ты даёшь, отшельник.", .at = Point { 0.15f, 0.8f }, .width = 0.25f, .tailAt = Point { -0.05f, 0.5f } });
}

/// The swings: Nika called him and he did not go. «ссышь?» — «…ссу.» — «я тоже. всего.»
Scene<> swingsNikaCalled() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "а москвичка твоя? звала ж.", .at = Point { 0.12f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_answer, .focus = { 0.53f, 0.35f } });
    co_await papik(Say { .text = "звала.", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.62f, 0.22f } });
    co_await papik(Say { .text = "не поехал.", .at = Point { 0.8f, 0.85f }, .join = true, .tailAt = Point { 0.82f, 0.1f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_ask, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
    co_await barsuk(Say { .text = "ссышь?", .at = Point { 0.25f, 0.8f }, .tailAt = Point { 0.45f, 0.55f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…ссу.", .at = Point { 0.82f, 0.2f }, .tailAt = Point { 0.6f, 0.35f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.4f } });
    co_await barsuk(Say { .text = "я тоже ссу.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.6f, 0.32f } });
    co_await barsuk(Say { .text = "всего.", .at = Point { 0.2f, 0.8f }, .tailAt = Point { 0.4f, 0.5f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_back, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "напиши ей хоть.", .at = Point { 0.55f, 0.1f }, .width = 0.4f, .tailAt = Point { 0.32f, 0.24f } });
    co_await papik(Say { .text = "телефон в авиарежиме.", .at = Point { 0.62f, 0.36f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.42f } });
    co_await barsuk(Say { .text = "жук.", .at = Point { 0.15f, 0.5f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.32f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_swings, .focus = { 0.69f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "напишу.", .at = Point { 0.82f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.62f, 0.3f } });
    co_await barsuk(Say { .text = "сегодня.", .at = Point { 0.16f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.22f, 0.45f } });
}

/// The swings: Yara called about the garage. He tells her news; Barsuk turns it back on him.
Scene<> swingsYara(const Ch7Result& ch7) {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "а та, с гаража? Ирка говорила.", .at = Point { 0.12f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_answer, .focus = { 0.53f, 0.35f } });
    co_await papik(Say { .text = "Яра.", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.62f, 0.22f } });
    co_await papik(Say { .text = ch7.yaraOpened() ? "гараж у Валеры берёт. мастерскую." : "думает. на юрфак вернуться или гараж.", .at = Point { 0.72f, 0.82f }, .join = true, .width = 0.45f, .tailAt = Point { 0.82f, 0.1f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_ask, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
    co_await barsuk(Say { .text = "а ты?", .at = Point { 0.25f, 0.8f }, .tailAt = Point { 0.45f, 0.55f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "а я чё.", .at = Point { 0.82f, 0.2f }, .tailAt = Point { 0.6f, 0.35f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.4f } });
    co_await barsuk(Say { .text = "вот именно.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.6f, 0.32f } });
    co_await barsuk(Say { .text = "а ты чё?", .at = Point { 0.2f, 0.8f }, .tailAt = Point { 0.4f, 0.5f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_back, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "гараж — это ж руками.", .at = Point { 0.55f, 0.1f }, .width = 0.4f, .tailAt = Point { 0.32f, 0.24f } });
    co_await papik(Say { .text = "у меня тоже руки.", .at = Point { 0.62f, 0.36f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.42f } });
    co_await barsuk(Say { .text = "клавиатура не считается.", .at = Point { 0.15f, 0.5f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.32f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_swings, .focus = { 0.69f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "…считается.", .at = Point { 0.82f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.62f, 0.3f } });
    co_await barsuk(Say { .text = "вот и сходи. посмотри, как руками.", .at = Point { 0.16f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.22f, 0.45f } });
}

/// The swings: nobody but Kuni. «из дома когда выходил? не ко мне.»
Scene<> swingsHome() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "а Куня твоя как?", .at = Point { 0.12f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_answer, .focus = { 0.53f, 0.35f } });
    co_await papik(Say { .text = "нормально. ругается.", .at = Point { 0.25f, 0.1f }, .width = 0.42f, .tailAt = Point { 0.42f, 0.25f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_ask, .focus = { 0.5f, 0.35f }, .zoom = 1.4f });
    co_await barsuk(Say { .text = "а из дома ты когда выходил?", .at = Point { 0.72f, 0.12f }, .width = 0.45f, .tailAt = Point { 0.55f, 0.28f } });
    co_await barsuk(Say { .text = "не ко мне.", .at = Point { 0.25f, 0.82f }, .tailAt = Point { 0.45f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.35f }, .zoom = 2.f });
    co_await papik(Say { .text = "…не помню.", .at = Point { 0.75f, 0.85f }, .tailAt = Point { 0.55f, 0.55f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.35f }, .zoom = 1.8f });
    co_await barsuk(Say { .text = "вот.", .at = Point { 0.75f, 0.12f }, .tailAt = Point { 0.55f, 0.3f } });
    co_await barsuk(Say { .text = "поэтому качели.", .at = Point { 0.25f, 0.82f }, .tailAt = Point { 0.45f, 0.55f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_back, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "Куня твоя тебя хоть гулять гонит?", .at = Point { 0.55f, 0.1f }, .width = 0.4f, .tailAt = Point { 0.32f, 0.24f } });
    co_await papik(Say { .text = "гонит. спать.", .at = Point { 0.62f, 0.36f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.42f } });
    co_await barsuk(Say { .text = "во. даже она.", .at = Point { 0.15f, 0.5f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.32f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_swings, .focus = { 0.69f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "…ага.", .at = Point { 0.82f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.62f, 0.3f } });
    co_await barsuk(Say { .text = "а я — гулять.", .at = Point { 0.16f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.22f, 0.45f } });
}

/// Back on the street: Barsuk walks ahead, stops under a lamp and turns round, his hands still behind his back. The fear
/// he never says comes out once, as a question.
Scene<> walkStop(const Ask& ask) {
    page();
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::homebody::walk_stop, .focus = { 0.5f, 0.45f } });
    const bool moscow = std::holds_alternative<AskNika>(ask);
    co_await barsuk(Say { .text = moscow ? "ты ж не свалишь туда, а?" : "ты ж не запрёшься опять, а?", .at = Point { 0.15f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.47f, 0.36f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::homebody::walk_stop, .focus = { 0.8f, 0.3f }, .zoom = 1.25f });
    co_await papik(Say { .text = moscow ? "не знаю." : "постараюсь.", .at = Point { 0.55f, 0.15f }, .tailAt = Point { 0.82f, 0.3f } });
    co_await barsuk(Say { .text = moscow ? "…честно хоть." : "не «постараюсь».", .at = Point { 0.16f, 0.78f }, .width = 0.22f, .tailAt = Point { 0.32f, 0.5f } });
    if (moscow) co_return;

    // the other routes: his own answer, the seed of Thursday
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::walk_stop, .focus = { 0.5f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "выйду.", .at = Point { 0.8f, 0.1f }, .tailAt = Point { 0.92f, 0.25f } });
    co_await barsuk(Say { .text = "куда?", .at = Point { 0.3f, 0.3f }, .tailAt = Point { 0.45f, 0.38f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::walk_stop, .focus = { 0.85f, 0.3f }, .zoom = 1.25f });
    co_await papik(Say { .text = "на качели. сам.", .at = Point { 0.55f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.75f, 0.3f } });
    co_await barsuk(Say { .text = "ну-ну.", .at = Point { 0.14f, 0.8f }, .tailAt = Point { 0.3f, 0.62f } });
}

/// Her world while he is out: the hall, the bottom step, the front door; her messages do not go through (one grey tick).
Scene<> kuniWaits() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::k_hall_stairs, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "Боже, я сижу и жду, как собака.", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.76f, 0.5f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::k_hall_phone, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    screen(screens7::messenger("■■■■", { mine("ты где") }));
    co_await sfx("тык", Point { 0.8f, 0.8f });
    screen(screens7::messenger("■■■■", { mine("ты где"), mine("приходи уже"), screens7::status("не доставлено") }));
    co_await sfx("тык", Point { 0.82f, 0.6f });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::k_hall_door, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "Он вернётся. Пока возвращается.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.15f }, .width = 0.22f, .tailAt = Point { 1.05f, 1.05f } });
    co_await kuni(Say { .text = "А потом — нет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.75f }, .width = 0.2f, .tailAt = Point { 0.85f, 0.15f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::k_hall_stairs, .focus = { 0.68f, 0.55f }, .zoom = 1.25f });
    co_await kuni(Say { .text = "Мир без него — это просто пустой дом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.3f }, .width = 0.25f, .tailAt = Point { 0.72f, 0.5f } });
}

/// The way back and the door of his block: «в пятницу чтоб был.»
Scene<> walkHome() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::walk_home, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "холодно, бля.", .at = Point { 0.5f, 0.1f }, .tailAt = Point { 0.3f, 0.52f } });
    co_await papik(Say { .text = "ты сам вытащил.", .at = Point { 0.52f, 0.33f }, .width = 0.2f, .tailAt = Point { 0.41f, 0.53f } });
    co_await barsuk(Say { .text = "и ещё вытащу.", .at = Point { 0.14f, 0.28f }, .tailAt = Point { 0.27f, 0.52f } });
    panel({ .rect = { 0.35f, 0.55f, 0.65f, 0.45f }, .bg = img::homebody::entrance_bye, .focus = { 0.55f, 0.45f } });
    co_await sfx("хлоп", Point { 0.62f, 0.68f });   // his hand on the shoulder
    co_await barsuk(Say { .text = "в пятницу чтоб был.", .at = Point { 0.85f, 0.12f }, .width = 0.25f, .tailAt = Point { 0.35f, 0.22f } });
    panel({ .rect = { 0, 0.55f, 0.35f, 0.45f }, .bg = img::homebody::entrance_bye, .focus = { 0.74f, 0.45f }, .zoom = 2.f });
    co_await papik(Say { .text = "буду.", .at = Point { 0.3f, 0.85f }, .tailAt = Point { 0.45f, 0.65f } });
}

/// Home: off airplane mode, the messages come at once (Kuni's two, and Nika's on the Moscow route: he missed ten
/// o'clock); he answers Kuni, and sits down to the failing tests till night.
Scene<> backHome(bool moscow) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::home_phone_on, .focus = { 0.5f, 0.45f } });
    sound("buzz");
    co_await sfx("вжж", Point { 0.2f, 0.62f });   // the phone in his hands (the empty hallway, not on his hands)
    co_await papik(Say { .text = moscow ? "десять. бля." : "ой.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.55f, 0.25f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::phone_room_night, .focus = { 0.5f, 0.45f } });
    std::vector<kn::Notification> missed { { "Kuni~", "ты где" }, { "Kuni~", "приходи уже" } };
    if (moscow) missed.push_back({ "Ника", "ну и ладно" });
    screen(screens7::phone("23:06", missed));
    co_await beat();
    screen(screens7::messenger("Kuni~", { { "Kuni~", "ты где" }, { "Kuni~", "приходи уже" }, mine("я дома. гуляли с барсуком.") }));
    co_await beat();
    screen(screens7::messenger("Kuni~", { { "Kuni~", "приходи уже" }, mine("я дома. гуляли с барсуком."), { "Kuni~", "я уж думала, ты там навсегда остался. чай будешь?" } }));
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::desk_night, .focus = { 0.5f, 0.5f } });
    screen(screens7::chat({ "$ make test", "FAILED migration_42", "3 failed, 409 passed" }, 6));
    co_await papik(Say { .text = "так. миграция.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.35f, 0.35f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::desk_night, .focus = { 0.55f, 0.47f }, .zoom = 1.25f, .ignoreValidationErrors = true });
    screen(screens7::chat({ "$ make test", "412 passed", "$ git push" }, 6));
    co_await beat();
}

// ---------------------------------------------------------------------------------------------------------------------
// Wednesday

/// Noon: the lead saw the night commit. He has a small child and sits up at night too.
Scene<> wednesdayWork() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.5f, 0.5f } });
    co_await lead(Say { .text = "в три ночи коммитить — это не геройство.", .at = Point { 0.85f, 0.1f }, .width = 0.28f, .tailAt = Point { 0.56f, 0.45f } });
    co_await papik(Say { .text = "зато зелёное.", .at = Point { 0.14f, 0.55f }, .tailAt = Point { 0.38f, 0.6f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.38f, 0.42f }, .zoom = 1.25f });
    co_await lead(Say { .text = "у меня малой в три тоже орёт.", .at = Point { 0.85f, 0.12f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.3f } });
    co_await lead(Say { .text = "так что я видел. иди хоть днём поспи.", .at = Point { 0.85f, 0.45f }, .join = true, .width = 0.24f, .tailAt = Point { 0.85f, 0.12f } });
    co_await papik(Say { .text = "после релиза.", .at = Point { 0.15f, 0.82f }, .width = 0.2f, .tailAt = Point { 0.35f, 0.55f } });
}

/// Wednesday evening, every route: Barsuk checks that the walk was not for nothing.
Scene<> wednesdayBarsuk() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::homebody::desk_doorbell, .focus = { 0.5f, 0.5f } });
    sound("buzz");
    co_await sfx("вжж", Point { 0.75f, 0.62f });   // the phone on the desk
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::homebody::phone_wed, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    screen(screens7::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой") }));
    co_await beat();
    screen(screens7::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой"), { "Барсук", "из-за компа вставал?" }, mine("за чаем") }));
    co_await beat();
    screen(screens7::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой"), { "Барсук", "из-за компа вставал?" }, mine("за чаем"), { "Барсук", "прогресс" } }));
    co_await beat();
}

/// The Moscow route, Wednesday night: «ты вчера продинамил»; she talks about the snow and looks aside; on her table there
/// are two mugs now. Nobody says a word about them. «…что?» — «ничего.» (the bridge: «чё уставился?» — «ничего.»)
Scene<> wednesdayCall() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::homebody::him_call_wed, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "ты вчера продинамил.", .at = Point { 0.85f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.62f, 0.45f } });
    co_await papik(Say { .text = "Барсук вытащил гулять. телефон в авиарежиме.", .at = Point { 0.45f, 0.14f }, .width = 0.25f, .tailAt = Point { 0.31f, 0.3f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.42f, 0.4f }, .zoom = 1.15f });
    co_await nika(Say { .text = "Барсук молодец.", .at = Point { 0.86f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.3f } });
    co_await nika(Say { .text = "а то ты бы корни пустил.", .at = Point { 0.86f, 0.36f }, .join = true, .width = 0.2f, .tailAt = Point { 0.86f, 0.1f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::nika_cam_wed, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "у нас снег обещают.", .at = Point { 0.12f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.3f } });
    co_await nika(Say { .text = "первый. я в окно смотрю, как дура.", .at = Point { 0.12f, 0.75f }, .join = true, .width = 0.2f, .tailAt = Point { 0.12f, 0.12f } });
    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::homebody::nika_cam_mugs, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::homebody::him_call_wed, .focus = { 0.3f, 0.4f }, .zoom = 1.6f, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.42f, 0.4f }, .zoom = 1.15f });
    co_await nika(Say { .text = "…что?", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 0.6f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::him_call_wed, .focus = { 0.3f, 0.4f }, .zoom = 1.4f });
    co_await papik(Say { .text = "ничего.", .at = Point { 0.75f, 0.12f }, .tailAt = Point { 0.55f, 0.28f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::nika_cam_wed, .focus = { 0.49f, 0.4f }, .zoom = 1.4f });
    co_await nika(Say { .text = "завтра не динамь.", .at = Point { 0.25f, 0.82f }, .width = 0.4f, .tailAt = Point { 0.42f, 0.6f } });
}

/// Nika called him and he did not go: a light chat, her «у нас снег обещают».
Scene<> wednesdayChat() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_noodles, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::phone_room_night, .focus = { 0.5f, 0.45f } });
    screen(screens7::messenger("Ника", { { "Ника", "чё делаешь" }, mine("работаю"), { "Ника", "как всегда" }, { "Ника", "у нас снег обещают. первый" } }));
    co_await papik(Say { .text = "у нас тоже.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.6f, 0.6f } });
}

// ---------------------------------------------------------------------------------------------------------------------
// Thursday

/// The release goes out; the street of the walk from his window, the swings in the yard.
Scene<> thursdayRelease() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_deploy, .focus = { 0.5f, 0.5f } });
    screen(screens7::chat({ "$ deploy prod", "migration_42 … ok", "17:58 deploy … ok" }, 6));
    co_await lead(Say { .text = "так. ушло?", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.56f, 0.45f } });
    co_await papik(Say { .text = "ушло.", .at = Point { 0.14f, 0.36f }, .tailAt = Point { 0.31f, 0.5f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::desk_release, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });
    co_await lead(Say { .text = "без пожаров. спасибо, мужики.", .at = Point { 0.85f, 0.15f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.3f } });
    co_await lead(Say { .text = "и ты. иди спи.", .at = Point { 0.85f, 0.5f }, .join = true, .width = 0.2f, .tailAt = Point { 0.85f, 0.15f } });

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::homebody::window_street, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "…качели.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.5f, 1.05f } });

    // the same evening: he goes out by himself; Barsuk calls him there
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_alone, .focus = { 0.5f, 0.5f } });
    sound("buzz");
    co_await sfx("вжж", Point { 0.2f, 0.78f });   // the phone in his hand (the empty ground, not on his legs)
    co_await barsuk(Say { .text = "ты где?", .at = Point { 0.86f, 0.1f }, .tailAt = Point { 0.7f, 0.76f } });
    co_await papik(Say { .text = "на качелях.", .at = Point { 0.6f, 0.24f }, .width = 0.2f, .tailAt = Point { 0.7f, 0.38f } });
    co_await barsuk(Say { .text = "один?", .at = Point { 0.38f, 0.42f }, .tailAt = Point { 0.68f, 0.77f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_alone, .focus = { 0.6f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "один.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.62f, 0.35f } });
    co_await barsuk(Say { .text = "о. вылез.", .at = Point { 0.38f, 0.45f }, .tailAt = Point { 0.6f, 0.72f } });
    co_await barsuk(Say { .text = "отшельник.", .at = Point { 0.2f, 0.8f }, .join = true, .tailAt = Point { 0.38f, 0.45f } });
}

}   // namespace

Scene<> chapterHomebody([[maybe_unused]] Ledger& L, const Ch7Result& ch7) {
    co_await chapter({ .title = "Глава 12. Домосед" });
    music("daily");
    const auto ask = whatBarsukAsks(ch7);
    const auto moscow = KN_WHY(ch7.visitedNika());
    if (moscow) co_await mondayCall();
    else co_await mondayAlone();

    co_await tuesdayMorning();
    co_await standup();
    co_await tuesdayBug();

    co_await barsukAtTheDoor();
    music("jump");
    co_await walkOut();
    co_await walkKiosk();
    co_await walkCount();
    co_await match(
        ask, [](AskNika) { return swingsNika(); }, [](AskNikaCalled) { return swingsNikaCalled(); },
        [&](AskYara) { return swingsYara(ch7); }, [](AskHome) { return swingsHome(); });
    co_await walkStop(ask);
    music("pause");
    co_await kuniWaits();
    music("jump");
    co_await walkHome();
    music("daily");
    co_await backHome(moscow);

    co_await wednesdayWork();
    co_await wednesdayBarsuk();
    if (moscow) co_await wednesdayCall();
    else if (std::holds_alternative<AskNikaCalled>(ask)) co_await wednesdayChat();

    co_await thursdayRelease();
}

}   // namespace story

KN_SANDBOX(homebody) {
    story::Ledger L;
    co_await story::chapterHomebody(L, story::Ch7Result {});
}

KN_SANDBOX(homebody_moscow) {
    story::Ledger L;
    story::Ch7Result ch7;
    ch7.visit = story::ch7::VisitGo {};
    co_await story::chapterHomebody(L, ch7);
}

KN_SANDBOX(homebody_nika_called) {
    story::Ledger L;
    story::Ch7Result ch7;
    ch7.visit = story::ch7::VisitLater {};
    co_await story::chapterHomebody(L, ch7);
}

KN_SANDBOX(homebody_yara) {
    story::Ledger L;
    story::Ch7Result ch7;
    ch7.yara = story::ch7::YaraCalled { .garageRented = true };
    co_await story::chapterHomebody(L, ch7);
}
