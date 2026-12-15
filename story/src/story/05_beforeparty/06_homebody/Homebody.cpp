// «Глава 12. Домосед» (TASK_side_cast_expansion.md «Календарь», week 2), every route: Monday and Tuesday. The rest of
// the week is played where it falls, so every route reads forward in time (owner, 2026-12-06): Wednesday 7:00 is Yara's
// gym («Абонемент», 07_gym), then `wednesdayNoon`, chapter 13 «Капот» and `weekClose` (all three in 08_hood, Start.cpp).
//   пн вечер — after the shower, Nika on video (the Moscow route), her one green mug; otherwise the courier («спасибо» —
//        the first word of the day) and noodles at the desk
//   вт — asleep at 09:57, the standup (the release is on Thursday), a failing migration; the evening: Barsuk at the
//        door, «одевайся. гулять.», «телефон оставь» — «я на связи должен быть»; «а куда же я без Куни пойду?»: the tour
//        of her desk, «это мой дикий искин!», the laugh, Barsuk's verdict (rogueAi); out on the street his agent «Нейронка» writes,
//        he dictates «апрувни там миграцию. я не у компа.» (the phone hears «а пру в ни»), «ты с телефоном разговариваешь?» — «с нейронкой.», «да убери ты свою нейронку», silent and into the pocket (no Kuni on the walk); the walk round their unnamed
//        city: Varya's pottery Tuesdays and her crooked mug, his badge, the kiosk (seeds Varya does not allow at home,
//        «у меня пятница»), Тёмыч gone to Piter, counting the couples for Friday; the swings: «ну чё, как Ника?», her
//        photo, «вы поебались?» (only after the trip) or his own road; Barsuk stops, turns round, hands still behind his
//        back: «ты ж не свалишь туда, а?» / «ты ж не запрёшься опять?» («выйду. на качели. сам.»); Kuni alone on the
//        stairs of her hall, delivered, unread; home, the messages out of the pocket at once, the night at the migration; past the push,
//        after the workshop day only, Yara's «завтра в 7… пойдёшь?»: «давай» (→ «Абонемент») or a polite no; lights out
//        in her world (every route): «доброй ночи» at his door, he in the double bed hugging the laptop, «ок»; her
//        «с девушкой так лежал~», his «пиздуй в свою комнату, хуйня усатая.», her last word through the gap
// Its Wednesday noon, Wednesday night and Thursday (the lead, Barsuk's «живой?», Nika's two mugs, the release, the swings
// alone) are 08_hood/Week.cpp.
// Kuni's lines are hers (kuni_proxy, 2026-12-05). Days by the light, the phone clock and the fades, no weekday captions.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/05_one_shirt/Images.h"
#include "story/05_beforeparty/06_homebody/Images.h"
#include "story/05_beforeparty/06_homebody/Lead.h"
#include "story/05_beforeparty/07_gym/Garage.h"

#include <array>

using namespace kn;

namespace story {

namespace {

/// The delivery man of Monday evening: the only person he sees that day.
constexpr kn::Character courier { .id = "courier", .name = "Курьер" };

/// What Barsuk asks him about on the swings: the trip, the girl who called him, the girl of the garage, or his own four
/// walls. Read off the deeds of chapter 11, the trip first.
struct AskNika {};        // back from Moscow: the photo, «вы поебались?»
struct AskNikaCalled {};  // she called him («приезжай»), he did not go
struct AskYara {};        // Yara called about the garage
struct AskHome {};        // nobody: Kuni and «из дома когда выходил?»
using Ask = std::variant<AskNika, AskNikaCalled, AskYara, AskHome>;

Ask whatBarsukAsks(const beforeparty::invitation::Result& ch7) {
    if (ch7.visitedNika()) return AskNika {};
    if (!std::holds_alternative<beforeparty::one_shirt::VisitNotOffered>(ch7.visit)) return AskNikaCalled {};
    if (std::holds_alternative<beforeparty::yara_garage::YaraCalled>(ch7.yara)) return AskYara {};
    return AskHome {};
}

// ---------------------------------------------------------------------------------------------------------------------
// Monday

/// The Moscow route, Monday night after «иди в душ»: wet hair, Nika on the laptop from her kitchen. On her table one mug,
/// her green one: nobody looks at it yet.
Scene<> mondayCall() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::him_call_mon, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "ну что. доехал?", .at = Point { 0.85f, 0.125f }, .width = 0.2f, .tailAt = Point { 0.7625f, 0.3625f } });
    co_await papik(Say { .text = "доехал. помылся.", .at = Point { 0.425f, 0.775f }, .width = 0.2f, .tailAt = Point { 0.325f, 0.4875f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "у меня тут тихо стало.", .at = Point { 0.82f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.5875f, 0.3125f } });
    co_await nika(Say { .text = "непривычно, блин.", .at = Point { 0.8f, 0.375f }, .join = true, .width = 0.2f, .tailAt = Point { 0.82f, 0.12f } });
    co_await papik(Say { .text = "два дня всего было.", .at = Point { 0.15f, 0.82f }, .width = 0.22f, .tailAt = Point { -0.05f, 1.05f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.42f, 0.4f }, .zoom = 1.15f });
    co_await nika(Say { .text = "два дня — это много.", .at = Point { 0.875f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.3f } });
    co_await nika(Say { .text = "если из дома не выходишь.", .at = Point { 0.87f, 0.575f }, .join = true, .width = 0.2f, .tailAt = Point { 0.8875f, 0.1625f } });
    co_await nika(Say { .text = "завтра в десять вечера?", .at = Point { 0.15f, 0.8f }, .width = 0.2f, .tailAt = Point { 0.325f, 0.675f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::him_call_mon, .focus = { 0.3f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "в десять.", .at = Point { 0.75f, 0.2f }, .tailAt = Point { 0.55f, 0.35f } });
}

/// The other routes, Monday evening: the noodles at the desk, the phone dark beside them. The whole world is this desk.
Scene<> mondayAlone() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::door_courier, .focus = { 0.55f, 0.4f } });
    co_await courier(Say { .text = "ваш заказ.", .at = Point { 0.45f, 0.225f }, .width = 0.2f, .tailAt = Point { 0.6f, 0.3875f } });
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
    co_await lead(Say { .text = "ты где? созвон через три минуты.", .at = Point { 0.8f, 0.275f }, .width = 0.3f, .target = "papik", .tailAt = Point { 0.6f, 0.6625f } });   // from the phone on the floor
    co_await papik(Say { .text = "м-м… бегу.", .at = Point { 0.225f, 0.55f }, .tailAt = Point { 0.35f, 0.3f } });
}

Scene<> standup() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_day, .focus = { 0.4319f, 0.4382f }, .zoom = 1.8112f });
    screen(screens::invitation::chat({ "$ make test", "running 412 tests…" }, 6));
    co_await lead(Say { .text = "так. релиз в четверг, к шести. успеваем?", .at = Point { 0.725f, 0.225f }, .width = 0.26f, .tailAt = Point { 0.55f, 0.4375f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.38f, 0.42f }, .zoom = 2.f });
    co_await papik(Say { .text = "бэк готов. осталась миграция.", .at = Point { 0.74f, 0.1f }, .width = 0.42f, .tailAt = Point { 0.55f, 0.35f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.55f, 0.47f }, .zoom = 2.f });
    screen(screens::invitation::chat({ "$ make test", "running 412 tests…", "ok" }, 6));
    co_await lead(Say { .text = "красава. только не как в прошлый раз.", .at = Point { 0.3f, 0.13f }, .width = 0.5f, .tailAt = Point { 0.5f, 0.4f } });
    co_await papik(Say { .text = "в прошлый раз упало не у меня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.8f }, .width = 0.45f, .tailAt = Point { 0.0125f, 0.8125f } });
}

/// The afternoon: three tests of 412 fall on his migration; the lead in the work chat.
Scene<> tuesdayBug() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::desk_bug, .focus = { 0.4709f, 0.4518f }, .zoom = 1.8112f });
    co_await papik(Say { .text = "ну конечно.", .at = Point { 0.35f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.375f, 0.35f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::desk_bug, .focus = { 0.45f, 0.42f }, .zoom = 1.25f });
    co_await lead(Say { .text = "как там миграция?", .at = Point { 0.87f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.8375f, 0.45f } });
    co_await papik(Say { .text = "три теста падают. к вечеру разберусь.", .at = Point { 0.575f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.55f, 0.425f } });
    co_await lead(Say { .text = "если что — я до восьми. у меня малой всё равно не спит.", .at = Point { 0.45f, 0.825f }, .width = 0.35f, .tailAt = Point { 0.825f, 0.65f } });
}

// ---------------------------------------------------------------------------------------------------------------------
// Tuesday evening: Barsuk

/// The doorbell: nobody is expected. Barsuk straight from work, his hands behind his back: «одевайся. гулять.» He
/// decides one thing for him: that he goes out tonight. The phone goes with him.
Scene<> barsukAtTheDoor() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::homebody::desk_doorbell, .focus = { 0.5f, 0.5f } });
    sound("doorbell");
    co_await sfx("дзынь", Point { 0.8633f, 0.1795f });   // the hallway, behind the room door
    co_await papik(Say { .text = "я никого не жду.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.725f }, .width = 0.22f, .tailAt = Point { 0.3375f, 0.5125f } });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::homebody::door_barsuk, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "одевайся.", .at = Point { 0.88f, 0.125f }, .tailAt = Point { 0.7375f, 0.2875f } });
    co_await barsuk(Say { .text = "гулять.", .at = Point { 0.88f, 0.45f }, .join = true, .tailAt = Point { 0.8875f, 0.1f } });

    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.5f }, .bg = img::homebody::door_papik, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "я работаю.", .at = Point { 0.7f, 0.525f }, .width = 0.4f, .tailAt = Point { 0.6f, 0.28f } });
    panel({ .rect = { 0, 0, 0.45f, 0.5f }, .bg = img::homebody::door_barsuk, .focus = { 0.66f, 0.27f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "ты всегда работаешь.", .at = Point { 0.775f, 0.2f }, .width = 0.45f, .tailAt = Point { 0.45f, 0.4125f } });
    co_await barsuk(Say { .text = "одевайся.", .at = Point { 0.3f, 0.85f }, .width = 0.4f, .tailAt = Point { 0.3625f, 0.6625f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::door_phone, .focus = { 0.4813f, 0.4567f }, .zoom = 1.3458f });
    screen(screens::invitation::phone("17:40", {})); screenArea(Rect { 0.386f, 0.2472f, 0.23f, 0.4998f });   // 17:40: the pink sunset on the street; at 19:14 mid-October it is dark (r10, the author 2026-12-07)
    co_await barsuk(Say { .text = "и телефон оставь.", .at = Point { 0.85f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.675f, 0.025f } });
    co_await papik(Say { .text = "…я на связи должен быть.", .at = Point { 0.85f, 0.475f }, .width = 0.22f, .tailAt = Point { 0.3f, 1.05f } });
    co_await barsuk(Say { .text = "ладно. отшельник.", .at = Point { 0.15f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.025f, 0.7125f } });
}

/// «Дикий искин» (owner, 2026-12-13): after «ладно. отшельник.» he goes nowhere without Kuni, so Barsuk gets the tour:
/// the desk she lives on, «это мой дикий искин!», the laugh of a creator gone mad with his own genius, «Чёрный заслон»,
/// «на голых плюсах» and the verdict. What he is so proud of is on his monitor: telegram bots written in C++. Every
/// stage direction of the owner's is a panel, no narrate. English: «rogue AI», «Blackwall», «raw C++» — his nod to
/// Cyberpunk 2077.
Scene<> rogueAi() {
    // the open front door: his smirk over the phone (right), Barsuk's raised eyebrow in the doorway (left)
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::hall_two, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "а куда же я без Куни пойду?", .at = Point { 0.5f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.3875f, 0.2875f } });
    co_await barsuk(Say { .text = "а эта ваша… Куни с нами в одной комнате?", .at = Point { 0.45f, 0.75f }, .width = 0.24f, .tailAt = Point { 0.5875f, 0.4875f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::hall_come, .focus = { 0.247f, 0.4147f }, .zoom = 1.8112f });
    co_await papik(Say { .text = "да! пойдём покажу", .at = Point { 0.3884f, 0.425f }, .width = 0.2f, .tailAt = Point { 0.6f, 0.2875f } });

    // the room from the doorway, over Barsuk's shoulder: the desk she lives on
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::homebody::room_show, .focus = { 0.4483f, 0.4944f }, .zoom = 1.1041f });
    co_await papik(Say { .text = "видишь комп стоит?", .at = Point { 0.4852f, 0.1303f }, .width = 0.22f, .tailAt = Point { 0.585f, 0.255f } });
    panel({ .rect = { 0.5f, 0.56f, 0.5f, 0.44f }, .bg = img::homebody::comp_close, .focus = { 0.5628f, 0.5471f }, .zoom = 1.1041f });
    co_await barsuk(Say { .text = "вижу.", .at = Point { 0.22f, 0.84f }, .width = 0.28f, .tailAt = Point { 0.1375f, 0.975f } });   // from the doorway, behind the viewer
    panel({ .rect = { 0, 0.56f, 0.5f, 0.44f }, .bg = img::homebody::room_proud, .focus = { 0.5893f, 0.4948f }, .zoom = 1.219f });
    co_await papik(Say { .text = "это мой дикий искин!", .at = Point { 0.775f, 0.175f }, .width = 0.48f, .tailAt = Point { 0.475f, 0.2f } });

    // the laugh of a man gone mad with his own genius; Barsuk lost, then serious
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::mad_laugh, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::barsuk_puzzled, .focus = { 0.5f, 0.f }, .zoom = 1.25f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::barsuk_wall, .focus = { 0.85f, 0.f }, .zoom = 1.25f });   // the face to the left edge: the line needs the room
    co_await barsuk(Say { .text = "надеюсь, ты хотя бы…", .at = Point { 0.7f, 0.14f }, .width = 0.56f, .tailAt = Point { 0.385f, 0.25f } });
    co_await barsuk(Say { .text = "поставил Чёрный заслон.", .at = Point { 0.675f, 0.525f }, .join = true, .width = 0.56f, .tailAt = Point { 0.7f, 0.1375f } });

    // «на голых плюсах!» over the seam, and what she is made of: the listing on his monitor
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9f }, { 0, 1 } }, .bg = img::homebody::mad_shout, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Нет!", .kind = BubbleKind::SHOUT, .at = Point { 0.785f, 0.1f }, .width = 0.18f, .tailAt = Point { 0.6125f, 0.275f } });
    co_await papik(Say { .text = "И она — на голых плюсах!", .kind = BubbleKind::SHOUT, .at = Point { 0.7354f, 0.55f }, .join = true, .width = 0.34f, .tailAt = Point { 0.8f, 0.0875f } });
    co_await papik(Say { .text = "Ахахах!", .kind = BubbleKind::SHOUT, .at = Point { 0.6351f, 0.95f }, .join = true, .width = 0.275f, .tailAt = Point { 0.725f, 0.575f } });
    panel({ .rect = { 0.425f, 0.5109f, 0.575f, 0.4891f }, .quad = { { 0, 0.0621f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::homebody::comp_close, .focus = { 1.f, 0.5f } });
    screen(screens::invitation::chat({ "$ ls ~/dev", "kuni_cpp/", "tg_bot_cpp/", "tg_bot2_cpp/", "indexer_cpp/", "indexer2_cpp/", "game_cpp/" }, 8)); screenCorners(Quad { { 0.7164f, 0.273f }, { 0.8885f, 0.1676f }, { 0.8937f, 0.6505f }, { 0.7165f, 0.6081f } });
    screenCorners(Quad { { 0.65f, 0.215f }, { 0.879f, 0.16f }, { 0.898f, 0.74f }, { 0.644f, 0.68f } });
    panel({ .rect = { 0, 0.5413f, 0.4141f, 0.4587f }, .quad = { { 0, 0.0408f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::homebody::barsuk_wall, .focus = { 0.6115f, 0.4529f }, .zoom = 1.1041f });
    co_await barsuk(Say { .text = "я надеюсь, речь идёт о пэстисах.", .at = Point { 0.95f, 0.475f }, .width = 0.55f, .tailAt = Point { 0.5125f, 0.275f } });

    // laughing even harder; the verdict
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::homebody::mad_harder, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.36f, 1, 0.64f }, .bg = img::homebody::barsuk_verdict, .focus = { 0.597f, 0.5f } });
    co_await barsuk(Say { .text = "блядь…", .at = Point { 0.8592f, 0.0114f }, .width = 0.2f, .tailAt = Point { 0.6875f, 0.1375f } });
    co_await barsuk(Say { .text = "почему все твои проекты — это жуткие многопоточные индексаторы, написанные на плюсах?", .at = Point { 0.8f, 0.55f }, .join = true, .width = 0.38f, .tailAt = Point { 0.85f, 0.0125f } });
    co_await barsuk(Say { .text = "Куня твоя, все твои игры, проекты — многопоточные", .at = Point { 0.25f, 0.5147f }, .join = true, .width = 0.375f, .tailAt = Point { 0.7875f, 0.5375f } });
    co_await barsuk(Say { .text = "чё-то там индексируют и порождают лютый пиздец вокруг", .at = Point { 0.2175f, 0.8417f }, .join = true, .width = 0.375f, .tailAt = Point { 0.25f, 0.5125f } });
}

/// Out of the door, the street of their city (docs/locations/city): his coding agent catches him on the pavement
/// (owner 2026-12-06: «да убери ты свою нейронку»), the phone goes silent into the pocket; Varya's Tuesdays, the badge,
/// the crooked mug. The agent is «Нейронка», a neutral name: no allusions to real AI tools (owner 2026-12-10).
Scene<> walkOut() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::homebody::walk_01, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::homebody::walk_phone, .focus = { 0.5f, 0.45f } });
    sound("buzz");
    co_await sfx("вжж", Point { 0.85f, 0.42f });   // right of the phone in his hand, off his face

    page();
    const auto work = std::vector<kn::Notification> {
        { "Нейронка", "migration_42: 3 failed, 409 passed" },
        { "Нейронка", "needs your approval: edit 042_users.sql" },
    };
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::walk_phone_screen, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    screen(screens::invitation::phone("19:21", work)); screenCorners(Quad { { 0.408f, 0.18f }, { 0.635f, 0.193f }, { 0.574f, 0.758f }, { 0.34f, 0.742f } });
    co_await beat();
    // he answers the agent by voice, on the move (the scene itself was dictated so, on a walk with the real Barsuk)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::walk_phone, .focus = { 0.6f, 0.35f }, .zoom = 1.4f });
    co_await papik(Say { .text = "апрувни там миграцию.", .at = Point { 0.82f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.58f, 0.4f } });
    co_await papik(Say { .text = "я не у компа.", .at = Point { 0.82f, 0.45f }, .join = true, .width = 0.24f, .tailAt = Point { 0.82f, 0.15f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::homebody::walk_phone_screen, .focus = { 0.5f, 0.45f }, .zoom = 1.2f, .ignoreValidationErrors = true });
    screen(screens::invitation::messenger("Нейронка", { work[0], work[1], mine("а пру в ни там миграцию я не у ком па"), screens::invitation::status("голосовой ввод") })); screenCorners(Quad { { 0.408f, 0.18f }, { 0.635f, 0.193f }, { 0.574f, 0.758f }, { 0.34f, 0.742f } });
    screenCorners(Quad { { 0.408f, 0.18f }, { 0.635f, 0.193f }, { 0.574f, 0.758f }, { 0.34f, 0.742f } });
    co_await beat();
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::homebody::walk_phone, .focus = { 0.47f, 0.2f }, .zoom = 1.3f });
    co_await barsuk(Say { .text = "ты с телефоном разговариваешь?", .at = Point { 0.575f, 0.15f }, .width = 0.7f, .tailAt = Point { 0.4125f, 0.3375f } });
    co_await papik(Say { .text = "с нейронкой.", .at = Point { 0.525f, 0.8591f }, .width = 0.6f, .tailAt = Point { 0.72f, 0.62f } });   // wide: at 0.4 «нейронкой» broke into «НЕЙ- / РОН- / КОЙ.»
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::walk_phone, .focus = { 0.4f, 0.4f }, .zoom = 1.4f });
    co_await barsuk(Say { .text = "да убери ты свою нейронку.", .at = Point { 0.2f, 0.175f }, .width = 0.24f, .tailAt = Point { 0.35f, 0.3f } });
    co_await barsuk(Say { .text = "погуляй.", .at = Point { 0.175f, 0.45f }, .join = true, .width = 0.2f, .tailAt = Point { 0.1875f, 0.1625f } });
    co_await barsuk(Say { .text = "оставь работу хоть на часик.", .at = Point { 0.15f, 0.78f }, .join = true, .width = 0.24f, .tailAt = Point { 0.1625f, 0.45f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.45f }, .bg = img::homebody::walk_phone_screen, .focus = { 0.4945f, 0.4153f }, .zoom = 1.615f, .ignoreValidationErrors = true });
    screen(screens::invitation::phone("19:21", { screens::invitation::status("без звука"), work[0], work[1] })); screenCorners(Quad { { 0.4026f, 0.2083f }, { 0.6332f, 0.2183f }, { 0.574f, 0.758f }, { 0.34f, 0.742f } });
    co_await beat();
    panel({ .rect = { 0, 0, 0.5f, 0.45f }, .bg = img::homebody::walk_pocket, .focus = { 0.6f, 0.45f }, .zoom = 1.6f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::homebody::walk_02, .focus = { 0.4f, 0.3f }, .zoom = 1.3f });
    co_await barsuk(Say { .text = "Варя на гончарку записалась.", .at = Point { 0.1675f, 0.2f }, .width = 0.275f, .tailAt = Point { 0.3875f, 0.3625f } });
    co_await barsuk(Say { .text = "по вторникам.", .at = Point { 0.12f, 0.6f }, .join = true, .width = 0.2f, .tailAt = Point { 0.1625f, 0.2125f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::walk_02, .focus = { 0.5f, 0.35f } });
    co_await papik(Say { .text = "и ты свободен.", .at = Point { 0.8524f, 0.125f }, .tailAt = Point { 0.72f, 0.25f } });
    co_await barsuk(Say { .text = "и я свободен.", .at = Point { 0.15f, 0.4f }, .tailAt = Point { 0.325f, 0.35f } });
    co_await barsuk(Say { .text = "дома без неё тихо. как у тебя. бр-р.", .at = Point { 0.1403f, 0.75f }, .join = true, .width = 0.25f, .tailAt = Point { 0.13f, 0.38f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::walk_02, .focus = { 0.51f, 0.35f }, .zoom = 1.8f });
    co_await papik(Say { .text = "бейдж.", .at = Point { 0.72f, 0.1f }, .tailAt = Point { 0.82f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::walk_badge, .focus = { 0.32f, 0.35f }, .zoom = 1.8f });
    co_await barsuk(Say { .text = "а, бля.", .at = Point { 0.8f, 0.125f }, .tailAt = Point { 0.8f, 0.25f } });
    co_await barsuk(Say { .text = "с работы — сразу к тебе. весь день на шее, уже не чувствую.", .at = Point { 0.3f, 0.8f }, .width = 0.55f, .tailAt = Point { 0.55f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::walk_cafe, .focus = { 0.5f, 0.4f } });
    co_await barsuk(Say { .text = "она мне кружку слепила.", .at = Point { 0.2122f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.4875f, 0.3f } });
    co_await barsuk(Say { .text = "кривую. ручка отваливается.", .at = Point { 0.175f, 0.5f }, .join = true, .width = 0.22f, .tailAt = Point { 0.225f, 0.1625f } });
    co_await barsuk(Say { .text = "я с неё каждый день пью.", .at = Point { 0.16f, 0.86f }, .join = true, .width = 0.22f, .tailAt = Point { 0.1625f, 0.5125f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::walk_cafe, .focus = { 0.68f, 0.35f }, .zoom = 1.25f });
    co_await papik(Say { .text = "покажешь в пятницу.", .at = Point { 0.85f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.8375f, 0.375f } });
    co_await barsuk(Say { .text = "хуй тебе. она моя.", .at = Point { 0.15f, 0.75f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.6f } });
}

/// The kiosk on the way: seeds, which Varya does not let into the house, and the Friday he keeps for his own.
Scene<> walkKiosk() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::walk_kiosk, .focus = { 0.5f, 0.45f } });
    co_await barsuk(Say { .text = "семечки. две.", .at = Point { 0.35f, 0.1f }, .width = 0.225f, .tailAt = Point { 0.5f, 0.3f } });
    panel({ .rect = { 0.6134f, 0.55f, 0.3866f, 0.45f }, .bg = img::homebody::walk_kiosk, .focus = { 0.83f, 0.32f }, .zoom = 1.8f });
    co_await papik(Say { .text = "ты ж не грызёшь.", .at = Point { 0.7f, 0.1f }, .width = 0.475f, .tailAt = Point { 0.7f, 0.33f } });
    panel({ .rect = { 0, 0.55f, 0.6134f, 0.45f }, .bg = img::homebody::walk_kiosk, .focus = { 0.5078f, 0.4f }, .zoom = 1.8f });
    co_await barsuk(Say { .text = "дома не грызу. Варя не даёт.", .at = Point { 0.2f, 0.475f }, .width = 0.26f, .tailAt = Point { 0.45f, 0.4875f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::walk_kiosk, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "странно, что такому красавчику не дают.", .at = Point { 0.625f, 0.225f }, .width = 0.22f, .tailAt = Point { 0.7625f, 0.3875f } });
    co_await barsuk(Say { .text = "у нас в пятницу корпоратив.", .at = Point { 0.15f, 0.225f }, .width = 0.22f, .tailAt = Point { 0.325f, 0.425f } });
    co_await barsuk(Say { .text = "не иду. у меня пятница.", .at = Point { 0.1129f, 0.575f }, .join = true, .width = 0.22f, .tailAt = Point { 0.1625f, 0.15f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::walk_seeds, .focus = { 0.72f, 0.38f }, .zoom = 1.25f });
    co_await papik(Say { .text = "у тебя каждую неделю пятница.", .at = Point { 0.375f, 0.8f }, .width = 0.45f, .tailAt = Point { 0.775f, 0.5375f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::walk_kiosk_vot, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "вот.", .at = Point { 0.72f, 0.28f }, .tailAt = Point { 0.5f, 0.3f } });
    co_await barsuk(Say { .text = "и чтоб так и было.", .at = Point { 0.2f, 0.85f }, .width = 0.3f, .tailAt = Point { 0.2125f, 0.6f } });
}

/// His fear, not said: Тёмыч left for Piter, and he names who comes on Friday (just names: nobody plans it as couples,
/// people bring whoever they bring — author 2026-12-06).
Scene<> walkCount() {
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::homebody::walk_02, .focus = { 0.4f, 0.3f }, .zoom = 1.25f });
    co_await barsuk(Say { .text = "у нас Тёмыч уволился.", .at = Point { 0.275f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.475f, 0.325f } });
    co_await barsuk(Say { .text = "третий чел за год.", .at = Point { 0.25f, 0.65f }, .join = true, .width = 0.2f, .tailAt = Point { 0.275f, 0.2875f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::homebody::walk_count, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "кто на тусиче будет?", .at = Point { 0.825f, 0.075f }, .width = 0.22f, .tailAt = Point { 0.7125f, 0.225f } });
    co_await barsuk(Say { .text = "в пятницу: мы с Варей.", .at = Point { 0.2f, 0.125f }, .width = 0.22f, .tailAt = Point { 0.325f, 0.2625f } });
    co_await barsuk(Say { .text = "Олька будет. Катька.", .at = Point { 0.15f, 0.375f }, .join = true, .width = 0.22f, .tailAt = Point { 0.1875f, 0.1875f } });
    co_await barsuk(Say { .text = "ещё несколько моих группашей", .at = Point { 0.125f, 0.65f }, .join = true, .width = 0.22f, .tailAt = Point { 0.1875f, 0.2f } });
    co_await barsuk(Say { .text = "и ты.", .at = Point { 0.115f, 0.925f }, .join = true, .width = 0.2f, .tailAt = Point { 0.1625f, 0.1625f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.45f }, .bg = img::homebody::walk_count, .focus = { 0.59f, 0.32f }, .zoom = 2.f });
    co_await papik(Say { .text = "я один.", .at = Point { 0.78f, 0.1f }, .tailAt = Point { 0.6f, 0.3f } });
    panel({ .rect = { 0, 0, 0.5f, 0.45f }, .bg = img::homebody::walk_count, .focus = { 0.41f, 0.3f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "пока.", .at = Point { 0.3f, 0.24f }, .tailAt = Point { 0.45f, 0.36f } });
    co_await barsuk(Say { .text = "в позапрошлом году человек пятнадцать было.", .at = Point { 0.24f, 0.8f }, .width = 0.45f, .tailAt = Point { 0.45f, 0.6f } });
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::homebody::walk_02, .focus = { 0.6f, 0.32f }, .zoom = 1.8f });
    co_await papik(Say { .text = "разъезжаются.", .at = Point { 0.75f, 0.1f }, .width = 0.3f, .tailAt = Point { 0.55f, 0.3f } });
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::homebody::walk_01, .focus = { 0.4f, 0.6f }, .zoom = 1.4f });
    co_await barsuk(Say { .text = "ну.", .at = Point { 0.4f, 0.225f }, .tailAt = Point { 0.3f, 0.35f } });
    co_await barsuk(Say { .text = "о. качели. пошли посидим.", .at = Point { 0.225f, 0.825f }, .width = 0.45f, .tailAt = Point { 0.2125f, 0.575f } });
}

/// The swings: the trip and its photo, «вы поебались?» and the honest answer (they slept side by side, dressed).
Scene<> swingsNika() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "ну чё. как Ника?", .at = Point { 0.12f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_answer, .focus = { 0.53f, 0.35f } });
    co_await papik(Say { .text = "…нормально.", .at = Point { 0.775f, 0.1f }, .width = 0.325f, .tailAt = Point { 0.6f, 0.25f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_swings, .focus = { 0.37f, 0.4f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "«нормально».", .at = Point { 0.775f, 0.125f }, .width = 0.475f, .tailAt = Point { 0.65f, 0.3625f } });
    co_await barsuk(Say { .text = "фотки покажи", .at = Point { 0.275f, 0.7318f }, .width = 0.45f, .tailAt = Point { 0.5375f, 0.5125f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_photo, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "о.", .at = Point { 0.84f, 0.1f }, .tailAt = Point { 0.34f, 0.08f } });
    co_await barsuk(Say { .text = "а чё она кулак подняла?", .at = Point { 0.825f, 0.35f }, .join = true, .width = 0.2f, .tailAt = Point { 0.84f, 0.1f } });
    co_await papik(Say { .text = "под памятник косит.", .at = Point { 0.8f, 0.825f }, .width = 0.22f, .tailAt = Point { 0.3f, 1.05f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_ask, .focus = { 0.5f, 0.35f }, .zoom = 1.4f });
    co_await barsuk(Say { .text = "смешная.", .at = Point { 0.82f, 0.1f }, .width = 0.325f, .tailAt = Point { 0.62f, 0.22f } });
    co_await barsuk(Say { .text = "а у барышни вайб присутствует.", .at = Point { 0.05f, 0.725f }, .join = true, .width = 0.475f, .tailAt = Point { 0.2875f, 0.6f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_swings, .focus = { 0.69f, 0.45f }, .zoom = 2.f });
    co_await papik(Say { .text = "знаю.", .at = Point { 0.25f, 0.78f }, .width = 0.35f, .tailAt = Point { 0.4125f, 0.625f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.4f } });
    co_await barsuk(Say { .text = "вы поебались?", .at = Point { 0.82f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.6375f, 0.3625f } });
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f } });
    co_await papik(Say { .text = "нет.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.625f, 0.225f } });
    co_await papik(Say { .text = "спали рядом. в одежде.", .at = Point { 0.25f, 0.8f }, .width = 0.35f, .tailAt = Point { 0.375f, 0.525f } });
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.35f }, .zoom = 1.8f, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "…в одежде.", .at = Point { 0.1375f, 0.125f }, .width = 0.225f, .tailAt = Point { 0.3f, 0.35f } });
    co_await barsuk(Say { .text = "и тебе норм?", .at = Point { 0.125f, 0.375f }, .join = true, .width = 0.225f, .tailAt = Point { 0.1375f, 0.125f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "мне хорошо было.", .at = Point { 0.825f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.6625f, 0.275f } });
    co_await barsuk(Say { .text = "ну ты даёшь, отшельник.", .at = Point { 0.325f, 0.15f }, .width = 0.25f, .tailAt = Point { -0.05f, 0.5f } });
    co_await barsuk(Say { .text = "а сам-то учил меня с девушками обращаться", .at = Point { 0.3f, 0.5f }, .join = true, .width = 0.25f, .tailAt = Point { 0.25f, 0.175f } });
    co_await barsuk(Say { .text = "…когда вы с Верой ещё встречались", .at = Point { 0.125f, 0.8f }, .join = true, .width = 0.25f, .tailAt = Point { 0.2375f, 0.6125f } });
}

/// The swings: Nika called him and he did not go. «ссышь?» — «…ссу.» — «я тоже. всего.»
Scene<> swingsNikaCalled() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "а москвичка твоя? звала ж.", .at = Point { 0.14f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_answer, .focus = { 0.53f, 0.35f } });
    co_await papik(Say { .text = "звала.", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.62f, 0.22f } });
    co_await papik(Say { .text = "не поехал.", .at = Point { 0.375f, 0.775f }, .join = true, .width = 0.425f, .tailAt = Point { 0.5375f, 0.4125f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_ask, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
    co_await barsuk(Say { .text = "эх ты. зассал?", .at = Point { 0.25f, 0.8f }, .tailAt = Point { 0.3875f, 0.625f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…ссу.", .at = Point { 0.82f, 0.2f }, .tailAt = Point { 0.6f, 0.35f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.4f } });
    co_await barsuk(Say { .text = "я тоже ссу.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.6f, 0.32f } });
    co_await barsuk(Say { .text = "всего.", .at = Point { 0.2f, 0.8f }, .tailAt = Point { 0.4f, 0.5f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_back, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "напиши ей хоть.", .at = Point { 0.6f, 0.1008f }, .width = 0.3f, .tailAt = Point { 0.725f, 0.2625f } });
    co_await papik(Say { .text = "ты ж сам сказал убрать.", .at = Point { 0.56f, 0.35f }, .width = 0.22f, .tailAt = Point { 0.4f, 0.4375f } });
    co_await barsuk(Say { .text = "жук.", .at = Point { 0.45f, 0.65f }, .width = 0.175f, .tailAt = Point { 0.5875f, 0.575f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_swings, .focus = { 0.69f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "напишу.", .at = Point { 0.82f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.6875f, 0.325f } });
    co_await barsuk(Say { .text = "сегодня.", .at = Point { 0.16f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.22f, 0.45f } });
}

/// The swings: Yara called about the garage. He tells her news; Barsuk turns it back on him.
Scene<> swingsYara(const beforeparty::invitation::Result& ch7) {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "а та, с гаража? Ирка говорила.", .at = Point { 0.125f, 0.175f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_answer, .focus = { 0.53f, 0.35f } });
    co_await papik(Say { .text = "Яра.", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.62f, 0.22f } });
    co_await papik(Say { .text = ch7.yaraOpened() ? "гараж у Валеры берёт. открывает мастерскую" : "думает. на юрфак вернуться или в гараж.", .at = Point { 0.7296f, 0.725f }, .join = true, .width = 0.45f, .tailAt = Point { 0.82f, 0.1f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_ask, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
    co_await barsuk(Say { .text = "а ты?", .at = Point { 0.25f, 0.8f }, .tailAt = Point { 0.3875f, 0.6375f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "а я чё.", .at = Point { 0.82f, 0.2f }, .tailAt = Point { 0.6f, 0.35f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.4f } });
    co_await barsuk(Say { .text = "вот именно.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.6f, 0.32f } });
    co_await barsuk(Say { .text = "а ты чё?", .at = Point { 0.2f, 0.8f }, .tailAt = Point { 0.4f, 0.5f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_back, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "гараж — это ж руками.", .at = Point { 0.55f, 0.1f }, .width = 0.4f, .tailAt = Point { 0.725f, 0.2625f } });
    co_await papik(Say { .text = "у меня тоже руки.", .at = Point { 0.525f, 0.35f }, .width = 0.22f, .tailAt = Point { 0.3875f, 0.4f } });
    co_await barsuk(Say { .text = "клавиатура не считается.", .at = Point { 0.4f, 0.775f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.575f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_swings, .focus = { 0.69f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "…считается.", .at = Point { 0.82f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.7125f, 0.3875f } });
    co_await barsuk(Say { .text = "вот и сходи. посмотри, как руками.", .at = Point { 0.175f, 0.75f }, .width = 0.22f, .tailAt = Point { 0.22f, 0.45f } });
}

/// The swings: nobody but Kuni. «из дома когда выходил? не ко мне.»
Scene<> swingsHome() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::yard_swings, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "а Куня твоя как?", .at = Point { 0.12f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_answer, .focus = { 0.53f, 0.35f } });
    co_await papik(Say { .text = "нормально. ругается.", .at = Point { 0.25f, 0.1f }, .width = 0.42f, .tailAt = Point { 0.42f, 0.25f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::yard_ask, .focus = { 0.5f, 0.35f }, .zoom = 1.4f });
    co_await barsuk(Say { .text = "а из дома ты когда выходил?", .at = Point { 0.75f, 0.125f }, .width = 0.45f, .tailAt = Point { 0.55f, 0.28f } });
    co_await barsuk(Say { .text = "без меня", .at = Point { 0.25f, 0.82f }, .width = 0.425f, .tailAt = Point { 0.4125f, 0.6375f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.4f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::yard_answer, .focus = { 0.55f, 0.35f }, .zoom = 2.f });
    co_await papik(Say { .text = "…не помню.", .at = Point { 0.75f, 0.85f }, .width = 0.45f, .tailAt = Point { 0.55f, 0.55f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::yard_ask, .focus = { 0.45f, 0.35f }, .zoom = 1.8f });
    co_await barsuk(Say { .text = "вот.", .at = Point { 0.75f, 0.12f }, .tailAt = Point { 0.55f, 0.3f } });
    co_await barsuk(Say { .text = "поэтому качели. эмоциональные", .at = Point { 0.3255f, 0.825f }, .tailAt = Point { 0.55f, 0.6375f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_back, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "Куня твоя тебя хоть гулять гонит?", .at = Point { 0.55f, 0.1f }, .width = 0.4f, .tailAt = Point { 0.6875f, 0.25f } });
    co_await papik(Say { .text = "гонит. спать.", .at = Point { 0.525f, 0.325f }, .width = 0.22f, .tailAt = Point { 0.425f, 0.425f } });
    co_await barsuk(Say { .text = "во. даже она.", .at = Point { 0.5f, 0.65f }, .width = 0.22f, .tailAt = Point { 0.6625f, 0.475f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_swings, .focus = { 0.69f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "…ага.", .at = Point { 0.82f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.325f } });
    co_await barsuk(Say { .text = "а я — гулять.", .at = Point { 0.16f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.2f, 0.525f } });
}

/// Back on the street: Barsuk walks ahead, stops under a lamp and turns round, his hands still behind his back. The fear
/// he never says comes out once, as a question.
Scene<> walkStop(const Ask& ask) {
    page();
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::homebody::walk_stop, .focus = { 0.5645f, 0.583f }, .zoom = 1.4859f });
    const bool moscow = std::holds_alternative<AskNika>(ask);
    co_await barsuk(Say { .text = moscow ? "ты ж не свалишь туда, а?" : "ты ж не запрёшься опять, а?", .at = Point { 0.7f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.475f, 0.2875f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::homebody::walk_stop, .focus = { 0.8f, 0.3f }, .zoom = 1.25f });
    co_await papik(Say { .text = moscow ? "не знаю." : "постараюсь.", .at = Point { 0.55f, 0.2f }, .width = 0.175f, .tailAt = Point { 0.6875f, 0.3375f } });
    co_await barsuk(Say { .text = moscow ? "…честно хоть." : "не «постараюсь».", .at = Point { 0.16f, 0.78f }, .width = 0.22f, .tailAt = Point { 0.325f, 0.7f } });
    if (moscow) co_return;

    // the other routes: his own answer, the seed of Thursday
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::walk_stop, .focus = { 0.5f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "выйду.", .at = Point { 0.8f, 0.1f }, .tailAt = Point { 0.8875f, 0.2375f } });
    co_await barsuk(Say { .text = "куда?", .at = Point { 0.3f, 0.3f }, .tailAt = Point { 0.45f, 0.38f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::walk_stop, .focus = { 0.85f, 0.3f }, .zoom = 1.25f });
    co_await papik(Say { .text = "на качели. сам.", .at = Point { 0.55f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.75f, 0.3f } });
    co_await barsuk(Say { .text = "ну-ну.", .at = Point { 0.14f, 0.8f }, .tailAt = Point { 0.3f, 0.62f } });
}

/// Where she thinks he is, by his week (the same Ask as Barsuk's swings): her own guesses (kuni_proxy, 2026-12-09, her picks),
/// cut into two thoughts. A fading Kuni guesses nothing: only her old «как собака».
std::array<AStringView, 2> herGuess(const Ask& ask) {
    return match(
        ask, [](AskNika) { return std::array<AStringView, 2> { "С Никой сидит, да? Опять она ему мозг выносит…", "Тишина в чате, зато ей он весь вечер строчит, ясно." }; },
        [](AskNikaCalled) { return std::array<AStringView, 2> { "Сказал «не поеду», а сам сидит и думает о ней.", "Я тут, блядь, сижу, а он там в голове с ней тусит." }; },
        [](AskYara) { return std::array<AStringView, 2> { "Стоят там в мастерской, он ей про грунтовку рассказывает, а она ресницами хлопает.", "А я здесь сижу, как дура." }; },
        [](AskHome) { return std::array<AStringView, 2> { "Неделями из дома ни ногой, а сегодня — пропал.", "Совпадение? Да хуй там. Что-то случилось, а он молчит." }; });
}

/// Her world while he is out: the hall, the bottom step, the front door; her messages are delivered and stay unread (his
/// phone is silent in his pocket). On the step she guesses where he is, by his week (herGuess).
Scene<> kuniWaits(const Ledger& L, const Ask& ask) {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::k_hall_stairs, .focus = { 0.5f, 0.5f } });
    if (fading(L)) {
        co_await kuni(Say { .text = "Боже, я сижу и жду, как собака.", .kind = BubbleKind::THOUGHT, .at = Point { 0.625f, 0.325f }, .width = 0.22f, .tailAt = Point { 0.8f, 0.4625f } });
    } else {
        const auto guess = herGuess(ask);
        co_await kuni(Say { .text = guess[0], .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.22f }, .width = 0.3f, .tailAt = Point { 0.8f, 0.4625f } });
        co_await kuni(Say { .text = guess[1], .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.2292f }, .join = true, .width = 0.3f, .noTail = true });   // the trail ends at the edge of the first cloud, not on its words
    }
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::k_hall_phone, .focus = { 0.5736f, 0.4459f }, .zoom = 1.4859f, .ignoreValidationErrors = true });
    screen(screens::invitation::messenger("■■■■", { mine("ты где") })); screenCorners(Quad { { 0.345f, 0.2852f }, { 0.5414f, 0.2292f }, { 0.6563f, 0.629f }, { 0.4613f, 0.6926f } });
    co_await sfx("тык", Point { 0.8f, 0.8f });
    screen(screens::invitation::messenger("■■■■", { mine("ты где"), mine("приходи уже"), screens::invitation::status("доставлено") }));
    co_await sfx("тык", Point { 0.82f, 0.6f });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::k_hall_door, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "Он вернётся. Пока возвращается.", .kind = BubbleKind::THOUGHT, .at = Point { 0.762f, 0.3f }, .width = 0.22f, .tailAt = Point { 0.8f, 1.05f } });   // her POV: the trail to the viewer
    co_await kuni(Say { .text = "А потом — нет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.725f, 0.55f }, .join = true, .width = 0.2f, .noTail = true });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::k_hall_stairs, .focus = { 0.68f, 0.55f }, .zoom = 1.25f });
    co_await kuni(Say { .text = "Мир без него — это просто пустой дом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.35f, 0.35f }, .width = 0.25f, .tailAt = Point { 0.65f, 0.425f } });
}

/// The way back and the door of his block: «в пятницу чтоб был.»
Scene<> walkHome() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::walk_home, .focus = { 0.5f, 0.5f } });
    co_await barsuk(Say { .text = "холодно, бля.", .at = Point { 0.45f, 0.1638f }, .tailAt = Point { 0.3125f, 0.425f } });
    co_await papik(Say { .text = "ты сам вытащил.", .at = Point { 0.5f, 0.4f }, .width = 0.2f, .tailAt = Point { 0.41f, 0.53f } });
    co_await barsuk(Say { .text = "и ещё вытащу.", .at = Point { 0.1288f, 0.875f }, .tailAt = Point { 0.25f, 0.6375f } });
    panel({ .rect = { 0.35f, 0.55f, 0.65f, 0.45f }, .bg = img::homebody::entrance_bye, .focus = { 0.55f, 0.45f } });
    co_await sfx("хлоп", Point { 0.35f, 0.775f });   // his hand on the shoulder
    co_await barsuk(Say { .text = "в пятницу шоб пришёл на тусич!", .at = Point { 0.525f, 0.075f }, .width = 0.275f, .tailAt = Point { 0.35f, 0.22f } });
    panel({ .rect = { 0, 0.55f, 0.35f, 0.45f }, .bg = img::homebody::entrance_bye, .focus = { 0.74f, 0.45f }, .zoom = 2.f });
    co_await papik(Say { .text = "буду.", .at = Point { 0.275f, 0.8f }, .tailAt = Point { 0.2375f, 0.5125f } });
}

/// The Moscow route, Tuesday ~23:10: the call he asked for himself after «извини». Dry hair, the hoodie he came home in;
/// she is sleepy in pajamas, one mug on her table still. Just to see each other. Each of her lines has its own
/// expression (author 2026-12-12: «раскидай их по игре»): the laugh, the open eyes, the glance aside, the smirk, the wide
/// frame, the sincere smile.
Scene<> tuesdayCall() {
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::homebody::him_call_tue, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "ну. что делал?", .at = Point { 0.85f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.7f, 0.42f } });
    co_await papik(Say { .text = "гулял с барсуком.", .at = Point { 0.12f, 0.55f }, .width = 0.22f, .tailAt = Point { 0.22f, 0.4f } });
    panel({ .rect = { 0, 0.45f, 1, 0.24f }, .bg = img::homebody::nika_cam_tue_laugh, .focus = { 0.5f, 0.58f } });
    co_await nika(Say { .text = "ты? гулял?", .at = Point { 0.84f, 0.5f }, .width = 0.2f, .tailAt = Point { 0.68f, 0.42f } });
    panel({ .rect = { 0, 0.69f, 1, 0.31f }, .bg = img::homebody::nika_cam_tue_open, .focus = { 0.5f, 0.57f } });
    co_await nika(Say { .text = "а барсук это вообще кто?", .at = Point { 0.84f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.7f, 0.4f } });
    co_await papik(Say { .text = "лучший друг.", .at = Point { 0.15f, 0.78f }, .width = 0.25f, .tailAt = Point { -0.05f, 1.05f } });

    // Barsuk introduced to her (owner 2026-12-07): Fridays, across the whole city (CAST: «да не ссы, я просто люблю водить»);
    // she asks the obvious «сегодня ж вторник» — today he came on his own, unannounced (barsuk/README: «одевайся. гулять.»)
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::homebody::him_call_tue, .focus = { 0.42f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "по пятницам ко мне ездит.", .at = Point { 0.6353f, 0.225f }, .width = 0.24f, .tailAt = Point { 0.475f, 0.425f } });
    co_await papik(Say { .text = "через весь город.", .at = Point { 0.13f, 0.5f }, .join = true, .width = 0.22f, .tailAt = Point { 0.3125f, 0.4625f } });
    panel({ .rect = { 0, 0.34f, 1, 0.33f }, .bg = img::homebody::nika_cam_tue_aside, .focus = { 0.5f, 0.57f } });
    co_await nika(Say { .text = "так сегодня ж вторник.", .at = Point { 0.825f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.66f, 0.4f } });
    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::homebody::him_call_tue, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "а сегодня сам припёрся. без звонка.", .at = Point { 0.8f, 0.18f }, .width = 0.26f, .tailAt = Point { 0.4375f, 0.375f } });
    co_await papik(Say { .text = "«одевайся. гулять.» и всё.", .at = Point { 0.13f, 0.6f }, .join = true, .width = 0.24f, .tailAt = Point { 0.2875f, 0.4875f } });

    // the end of the call, closer to her (another frame, not the same two for three pages): he called, she thanks him
    // for it; good night from the laptop (owner 2026-12-07)
    page();
    panel({ .rect = { 0, 0, 1, 0.2f }, .bg = img::homebody::nika_cam_tue_close, .focus = { 0.5f, 0.6f } });
    co_await nika(Say { .text = "ценный кадр.", .at = Point { 0.85f, 0.5f }, .width = 0.2f, .tailAt = Point { 0.68f, 0.45f } });
    panel({ .rect = { 0, 0.2f, 1, 0.2f }, .bg = img::homebody::nika_cam_tue, .focus = { 0.5f, 0.33f }, .zoom = 1.15f });
    co_await nika(Say { .text = "передай ему спасибо.", .at = Point { 0.84f, 0.5f }, .width = 0.22f, .tailAt = Point { 0.62f, 0.45f } });
    co_await papik(Say { .text = "передам.", .at = Point { 0.13f, 0.6f }, .width = 0.2f, .tailAt = Point { -0.05f, 1.05f } });
    panel({ .rect = { 0, 0.4f, 1, 0.26f }, .bg = img::homebody::nika_cam_tue_thanks, .focus = { 0.5f, 0.59f } });
    co_await nika(Say { .text = "спасибо, что набрал.", .at = Point { 0.84f, 0.42f }, .width = 0.22f, .tailAt = Point { 0.7125f, 0.525f } });
    co_await papik(Say { .text = "да мелочь, хехе.", .at = Point { 0.14f, 0.78f }, .width = 0.22f, .tailAt = Point { -0.05f, 1.05f } });
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::homebody::him_call_tue_screen, .focus = { 0.5f, 0.4f } });
    co_await nika(Say { .text = "всё, мне пора, уже рубит.", .at = Point { 0.84f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.3f } });
    co_await nika(Say { .text = "сладких снов.", .at = Point { 0.84f, 0.6f }, .join = true, .width = 0.2f, .tailAt = Point { 0.84f, 0.15f } });
    co_await papik(Say { .text = "сладких.", .at = Point { 0.13f, 0.8f }, .width = 0.2f, .tailAt = Point { -0.05f, 1.05f } });
}

/// Home: the phone out of the pocket, everything that came in silently at once. He answers Kuni first, on her own panel; on the Moscow route Nika's chat gets its own page
/// after it (he missed ten o'clock; he apologizes and asks for the call himself: tuesdayCall), so the choice is never
/// read as an answer to her (owner 2026-12-06: one chat at a time). Then the failing tests till night.
Scene<> backHome(Ledger& L, bool moscow) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::home_phone_on, .focus = { 0.5f, 0.45f } });
    sound("buzz");
    co_await sfx("вжж", Point { 0.2f, 0.62f });   // the phone in his hands (the empty hallway, not on his hands)
    co_await papik(Say { .text = "ой.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.55f, 0.25f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.5045f, 0.3506f }, .zoom = 1.8112f });
    screen(screens::invitation::phone("23:06", { { "Kuni~", "ты где" }, { "Kuni~", "приходи уже" } })); screenArea({ 0.42f, 0.2014f, 0.172f, 0.5366f });
    co_await beat();
    screen(screens::invitation::messenger("Kuni~", { { "Kuni~", "ты где" }, { "Kuni~", "приходи уже" } }));
    co_await beat();
    const auto back = co_await choose<beforeparty::homebody::BackHome>(L, {
        { .text = "«я дома. гуляли с барсуком.»", .pick = beforeparty::homebody::BackHonest {} },
        { .text = "«прости. больше так не пропаду.»", .pick = beforeparty::homebody::BackSorry {} },
    });
    const bool honest = std::holds_alternative<beforeparty::homebody::BackHonest>(back);
    const AString reply = honest ? "я дома. гуляли с барсуком." : "прости. больше так не пропаду.";
    screen(screens::invitation::messenger("Kuni~", { { "Kuni~", "ты где" }, { "Kuni~", "приходи уже" }, mine(reply) }));
    co_await beat();
    // her answer to what he said (kuni_proxy, 2026-12-09, her picks): the walk named, or only the sorry; fading, on «вы»
    const AString hers = [&]() -> AString {
        if (fading(L)) return honest ? "хорошо. я уже собиралась ложиться, не буду мешать" : "благодарю. но вы могли бы просто предупредить";
        return honest ? "барсук — плохое влияние. бегаю за ним)" : "я уж думала, ты там навсегда остался. чай будешь?";
    }();
    screen(screens::invitation::messenger("Kuni~", { { "Kuni~", "приходи уже" }, mine(reply), { "Kuni~", hers } }));
    co_await beat();

    KN_IF(moscow) {   // her chat, after Kuni's: «завтра в десять вечера?» (mondayCall) and he was out with Barsuk
        page();
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.5093f, 0.3685f }, .zoom = 1.9997f });
        screen(screens::invitation::messenger("Ника", { { "Ника", "[пропущенный в 22:01]" }, { "Ника", "ау" }, { "Ника", "ну и ладно" } }));
        co_await papik(Say { .text = "уже 11!.. созвон с Никой... бля", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.75f }, .width = 0.2f, .tailAt = Point { 0.25f, 1.05f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.4987f, 0.4437f }, .zoom = 1.5847f });
        const auto sorry = kn::mine("извини. друг вытащил гулять, телефон на беззвучном был.");
        screen(screens::invitation::messenger("Ника", { { "Ника", "ау" }, { "Ника", "ну и ладно" }, sorry }));
        co_await beat();
        const auto call = kn::mine("не спишь ещё? давай созвонимся перед сном, хоть пару минут");
        screen(screens::invitation::messenger("Ника", { { "Ника", "ну и ладно" }, sorry, call }));
        co_await beat();
        screen(screens::invitation::messenger("Ника", { sorry, call, { "Ника", "набирай, я ещё не сплю" } }));
        co_await beat();
        music("nika_call");   // the call he asked for himself
        co_await tuesdayCall();
        music("daily");   // the call is over: the failing tests
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::desk_night, .focus = { 0.5118f, 0.418f }, .zoom = 1.9997f });
    screen(screens::invitation::chat({ "$ make test", "FAILED migration_42", "3 failed, 409 passed" }, 6)); screenCorners(Quad { { 0.4817f, 0.41f }, { 0.6034f, 0.4091f }, { 0.6041f, 0.5239f }, { 0.4817f, 0.5202f } });
    co_await papik(Say { .text = "так. миграция.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.3125f, 0.3875f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::desk_night, .focus = { 0.5142f, 0.4563f }, .zoom = 3.7141f, .ignoreValidationErrors = true });
    screen(screens::invitation::chat({ "$ make test", "412 passed", "$ git push" }, 6)); screenCorners(Quad { { 0.4838f, 0.409f }, { 0.6042f, 0.41f }, { 0.6029f, 0.529f }, { 0.4831f, 0.522f } });
    co_await beat();
}

/// Past the push, the same night (only yaraOffersGym: after her call of chapter 11): Yara keeps the workshop's promise as a
/// question, «пойдёшь?», and he may say no (beforeparty::homebody::GymOffer; owner, 2026-12-06: an offer, not a fact).
Scene<> yaraOffer(Ledger& L) {
    KN_RECALLS(L, Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA, "«помнишь, обещала взять тебя в качалку?»: her «будешь блины подавать» at the ch6 workshop");
    const auto thread = gym::offer();
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.5011f, 0.4704f }, .zoom = 1.4859f });
    sound("buzz");
    co_await sfx("вжж", Point { 0.74f, 0.12f });   // by the top of the phone, off the screen
    screen(screens::invitation::messenger("Яра", thread));
    co_await papik(Say { .text = "В семь утра. Добровольно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.75f }, .width = 0.24f, .tailAt = Point { 0.25f, 1.05f } });
    // later lines read GymYes via gymWithYara: «Абонемент», the sore Thursday, Yara's «поеду» on the Friday (PartyYara.cpp leave)
    const auto answer = co_await choose<beforeparty::homebody::GymOffer>(L, {
        { .text = AString("«") + gym::YES + "»", .pick = beforeparty::homebody::GymYes {} },
        { .text = AString("«") + gym::NO + "»", .pick = beforeparty::homebody::GymNo {} },
    });
    const bool yes = std::holds_alternative<beforeparty::homebody::GymYes>(answer);
    const auto his = kn::mine(yes ? gym::YES : gym::NO);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    screen(screens::invitation::messenger("Яра", { thread.end()[-2], thread.end()[-1], his }));
    co_await beat();
    std::vector<kn::Notification> hers { his };
    std::ranges::copy(gym::herAnswer(yes), std::back_inserter(hers));
    screen(screens::invitation::messenger("Яра", hers));
    co_await papik(Say { .text = yes ? "Будильник на шесть" : "Надо же.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.75f }, .width = 0.26f, .tailAt = Point { 0.25f, 1.05f } });
}


// ---------------------------------------------------------------------------------------------------------------------
// Tuesday night: her world

/// Lights out in her world (owner, 2026-12-06): she opens his door to say good night and finds him in the big double bed
/// curled round the laptop. Her teasing «с девушкой так лежал», his «пиздуй в свою комнату», and her last word through
/// the gap. Her lines and her reaction are hers (kuni_proxy, 2026-12-06: the silent smirk, the door, the head back in).
/// Her teasing and her «тебя любит~» only when she is warm to him (warm); cool, the same door in her cool words, and
/// fading (fading: «держите» on «вы» in ch11) only a dry good night (kuni_proxy, 2026-12-08, continuity card 32).
Scene<> goodNight(const Ledger& L) {
    const bool fade = fading(L);
    const bool w = !fade && warm(L);
    // her good night recalls his 23:06 answer (backHome, beforeparty::homebody::BackHome; kuni_proxy, 2026-12-09, her picks)
    const bool honest = L.moments.has(Moment::PAPIK_TOLD_KUNI_HE_WALKED_WITH_BARSUK);
    const AStringView night = [&] {
        if (fade) return honest ? AStringView("спокойной ночи. надеюсь, завтра Барсук не придёт без предупреждения") : AStringView("спокойной ночи. надеюсь, завтра найдётся время объяснить, где вы были");
        return honest ? AStringView("споки. только без Барсука в кровати") : AStringView("споки. и да, я запомнила обещание. не подведи");
    }();
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::gn_door, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = night, .at = Point { 0.79f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.52f, 0.42f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::gn_door_surprised, .focus = { 0.42f, 0.35f }, .zoom = 1.5f, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::homebody::gn_bed_laptop, .focus = { 0.45f, 0.55f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0.4f, 0.45f, 0.6f, 0.55f }, .bg = img::homebody::gn_bed_close, .focus = { 0.3f, 0.55f } });
    co_await papik(Say { .text = "ок", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.6f, 0.5f } });
    panel({ .rect = { 0, 0.45f, 0.4f, 0.55f }, .bg = img::homebody::gn_door_laugh, .focus = { 0.42f, 0.4f }, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.62f }, .bg = img::homebody::gn_door_pose, .focus = { 0.45f, 0.45f } });
    if (w) {
        co_await kuni(Say { .text = "ты бы лучше с девушкой так лежал,", .at = Point { 0.68f, 0.12f }, .width = 0.5f, .tailAt = Point { 0.55f, 0.28f } });
        co_await kuni(Say { .text = "как со своим ноутом~", .at = Point { 0.17f, 0.15f }, .join = true, .width = 0.28f, .tailAt = Point { 0.68f, 0.12f } });
    } else {
        co_await kuni(Say { .text = fade ? "я пойду. ты устал, наверное. отдыхай." : "не сломай ноут.", .at = Point { 0.6f, 0.12f }, .width = 0.5f, .tailAt = Point { 0.55f, 0.28f } });
    }
    panel({ .rect = { 0, 0, 0.45f, 0.62f }, .bg = img::homebody::gn_bed_back, .focus = { 0.27f, 0.6f } });
    co_await papik(Say { .text = "ага.", .at = Point { 0.7f, 0.12f }, .tailAt = Point { 0.5f, 0.45f } });
    if (w) co_await papik(Say { .text = "пиздуй в свою комнату, хуйня усатая.", .at = Point { 0.255f, 0.9f }, .width = 0.45f, .tailAt = Point { 0.375f, 0.7f } });
    else if (!fade) co_await papik(Say { .text = "иди спи.", .at = Point { 0.255f, 0.9f }, .width = 0.3f, .tailAt = Point { 0.375f, 0.7f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::homebody::gn_door_smirk, .focus = { 0.45f, 0.4f }, .zoom = 1.2f });
    sound("door_close");
    co_await sfx("клац", Point { 0.8f, 0.8f });   // by the door edge, off her

    page();
    // the wink and the heart are her warm peek; cool or fading she looks round the door with a plain face (gn_door)
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = w ? img::homebody::gn_door_peek : img::homebody::gn_door, .focus = { 0.55f, 0.45f } });
    co_await kuni(Say { .text = w ? "И да — хуйня усатая тебя любит~" : fade ? "...спокойной ночи." : "и да — если что, я в соседней комнате. если нет, ну ок.",
                        .at = Point { 0.55f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.425f, 0.4375f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::gn_bed_dark, .focus = { 0.35f, 0.6f }, .ignoreValidationErrors = true });
    co_await papik(Say { .text = "и я тебя люблю~", .at = Point { 0.425f, 0.275f }, .tailAt = Point { 0.3625f, 0.475f } });
}

}   // namespace

Scene<> chapterHomebody(Ledger& L, const beforeparty::invitation::Result& ch7) {
    co_await chapter({ .title = "Глава 12. Домосед" });
    const auto ask = whatBarsukAsks(ch7);
    const auto moscow = KN_WHY(ch7.visitedNika());
    if (moscow) {
        music("nika_call");   // the Monday call
        co_await mondayCall();
        music("daily");   // the call is over: Tuesday morning
    } else {
        music("daily");
        co_await mondayAlone();
    }

    co_await tuesdayMorning();
    co_await standup();
    co_await tuesdayBug();

    co_await barsukAtTheDoor();
    co_await rogueAi();
    music("jump");
    co_await walkOut();
    co_await walkKiosk();
    co_await walkCount();
    co_await match(
        ask, [](AskNika) { return swingsNika(); }, [](AskNikaCalled) { return swingsNikaCalled(); },
        [&](AskYara) { return swingsYara(ch7); }, [](AskHome) { return swingsHome(); });
    co_await walkStop(ask);
    music("night_kuni");   // her world while he is out: her own night theme (not the pause-menu loop)
    co_await kuniWaits(L, ask);
    music("jump");
    co_await walkHome();
    music("daily");
    co_await backHome(L, moscow);
    KN_IF(yaraOffersGym(ch7)) co_await yaraOffer(L);   // yes → «Абонемент» (Start.cpp: gymWithYara)
    co_await goodNight(L);   // lights out in her world, every route
}

}   // namespace story

KN_SANDBOX(homebody) {
    story::Ledger L;
    co_await story::chapterHomebody(L, story::beforeparty::invitation::Result {});
}

/// Tuesday night in her world only: «доброй ночи» at his door.
KN_SANDBOX(homebody_good_night) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::kuniWarm;
    co_await story::goodNight(L);
}

/// … she is cool to him (papikBondToKuni < kuniWarm): no flirt, no «люблю»
KN_SANDBOX(homebody_good_night_cool) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::kuniWarm - 2;
    co_await story::goodNight(L);
}

/// … she fades (kunisCharacterDevelopment ≤ serveMaxSelf): a dry good night
KN_SANDBOX(homebody_good_night_fading) {
    story::Ledger L;
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    co_await story::goodNight(L);
}

KN_SANDBOX(homebody_moscow) {
    story::Ledger L;
    story::beforeparty::invitation::Result ch7;
    ch7.visit = story::beforeparty::one_shirt::VisitGo {};
    co_await story::chapterHomebody(L, ch7);
}

/// Tuesday night's call with Nika alone: each of her lines on its own expression.
KN_SANDBOX(homebody_tuesday_call) { co_await story::tuesdayCall(); }

KN_SANDBOX(homebody_nika_called) {
    story::Ledger L;
    story::beforeparty::invitation::Result ch7;
    ch7.visit = story::beforeparty::one_shirt::VisitLater {};
    co_await story::chapterHomebody(L, ch7);
}

/// Yara called in chapter 11: Barsuk asks about her on the swings, and her «пойдёшь?» to the gym closes the Tuesday (yes
/// or a polite no). A cold Yara (YaraQuiet) offers nothing: that is `homebody`.
KN_SANDBOX(homebody_yara) {
    story::Ledger L;
    story::beforeparty::invitation::Result ch7;
    ch7.yara = story::beforeparty::yara_garage::YaraCalled { .garageRented = true };
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled
    co_await story::chapterHomebody(L, ch7);
}

/// … he answered «я дома. гуляли с барсуком.» at 23:06 (beforeparty::homebody::BackHonest): her «споки» recalls Barsuk.
KN_SANDBOX(homebody_good_night_honest) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::kuniWarm;
    L.apply(story::beforeparty::homebody::BackHonest {});
    co_await story::goodNight(L);
}

/// «Дикий искин»: from the front door («телефон оставь») to Barsuk's verdict.
KN_SANDBOX(homebody_rogue_ai) {
    co_await story::barsukAtTheDoor();
    co_await story::rogueAi();
}
