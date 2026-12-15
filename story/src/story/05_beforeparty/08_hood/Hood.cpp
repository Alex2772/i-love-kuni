// «Глава 13. Капот» (TASK_side_cast_expansion.md «Календарь», week 2 Wednesday from midday). Before it: the noon at his
// desk (wednesdayNoon, Week.cpp); after it, with no card: Wednesday night and Thursday (weekClose, 10_not_two_days).
// - The workshop route (`ch4.workshop()`): Irina and he finally paint the hood of his old American car in her workshop,
//   in Kuni's world as in chapter 6 (docs/locations/workshop; the author, 2026-12-05). Never «гараж» in the lines: that
//   word is Yara's (Valera's garage). Her «капот сам себя не покрасит» and
//   his «потом» (01_meeting/05_chats/Later.cpp, 02_world/01_wedding/Sister.cpp, 05_beforeparty/02_irina/Irina.cpp) end
//   in a deed. She quit (`ch7.irinaQuit`): he comes by day, her first order on the bench, «у меня теперь каждый день
//   суббота», and they paint after dark; she stayed: the evening after her work, the coveralls over the blouse, the work
//   phone switched off. What he promised on her call (`ch7.hood`): she writes first («давай докрасим» kept), or he does
//   («ещё месяц» broken by him). The painting in steps (sanding, tape, the paint, the coats, the reveal), the big-sister
//   talk in the break («я прыгнула, а ты?»), Kuni's one message, the handprint, «в субботу?» — on the move route that
//   Saturday is his train, and nobody names the farewell.
// - No workshop: no «Капот» at all — «Глава 13. Отцы и дети» (09_parents/ParentMeet.cpp), the real world with the IRL Papik.
// Kuni: one line per route, by the real Kuni (ask_plot_coauthor_kuni, 2026-12-05, her picks of three).
#include "kn/Page.h"
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/05_beforeparty/08_hood/Images.h"

using namespace kn;

namespace story {

namespace {

namespace sc = screens::invitation;

// ---------------------------------------------------------------------------------------------------------------------
// The workshop route: Irina's workshop

/// Wednesday after the noon at his desk (wednesdayNoon, Week.cpp): the hood promised on her call. «давай докрасим» — she holds him to it; «ещё месяц» — he breaks it first.
Scene<> garageMessage(const beforeparty::invitation::Result& ch7) {
    const bool heFirst = ch7.hood && std::holds_alternative<beforeparty::irina::HoodMonth>(*ch7.hood);
    const AString when = ch7.irinaQuit ? "к двум. я там с утра" : "в 19:30. я с работы прямо";
    page();
    const auto& phone = img::chats::phone;
    if (heFirst) {
        // his message alone first: the reader sees who wrote
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = phone, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
        screen(sc::messenger("Ира", { mine("ир. давай докрасим капот. сегодня") }));
        co_await papik(Say { .text = "Ещё месяц, говорил. Неделя прошла.", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.34f, 0.7f } });
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = phone, .focus = { 0.5f, 0.42f }, .zoom = 1.6f });
        screen(sc::messenger("Ира", { mine("ир. давай докрасим капот. сегодня"), { "Ира", "ты кто и куда дел моего брата :D" },
                                      { "Ира", "«ещё месяц» же" }, mine("похуй. сегодня"), { "Ира", when } }));
        sound("buzz");
        co_await sfx("вжжж", Point { 0.88f, 0.9f });
        co_return;
    }
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = phone, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    screen(sc::messenger("Ира", { { "Ира", "сегодня +8 и сухо. в субботу сыро было, грунт бы не лёг" }, { "Ира", "капот сам себя не покрасит :D" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    // his reflex word, cut off: the answer he gave her for three months (01_meeting/05_chats/Later.cpp)
    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.45f, 0.62f }, .zoom = 2.2f });
    co_await papik(Say { .text = "По—", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.75f }, .tailAt = Point { 0.1625f, 0.9f } });
    panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.5f, 0.42f }, .zoom = 1.9f });
    screen(sc::messenger("Ира", { { "Ира", "капот сам себя не покрасит :D" }, mine("ок, подкачусь. ко скольки?"), { "Ира", when } }));
    co_await papik(Say { .text = "Не потом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.88f }, .tailAt = Point { 0.4f, 1.05f } });
}

/// He gets ready at the hour Irina named: by day if she quit, after dark if she stayed. In Kuni's world (the author,
/// 2026-12-08): the mansion hall, she at the foot of the stairs, «опять уходишь?» (the author's line); his answer from the
/// door, «докрашивать капот» (the author's line too).
Scene<> garageLeave(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    const bool day = ch7.irinaQuit;
    page(Transition::FADE);   // from the noon message to the hour she named
    panel({ .rect = { 0.45f, 0, 0.55f, 0.32f }, .bg = day ? img::hood::leave_zip_day : img::hood::leave_zip_evening, .focus = { 0.58f, 0.5f }, .zoom = 1.4f, .ignoreValidationErrors = true });
    co_await sfx("вжж", Point { 0.28f, 0.8f });   // by the zipper
    panel({ .rect = { 0, 0, 0.45f, 0.32f }, .bg = day ? img::hood::leave_keys_day : img::hood::leave_keys_evening, .focus = { 0.55f, 0.5f }, .zoom = 1.2f, .ignoreValidationErrors = true });
    co_await sfx("клац", Point { 0.25f, 0.25f });   // above the swinging keys
    panel({ .rect = { 0, 0.32f, 1, 0.38f }, .bg = day ? img::hood::leave_kuni_day : img::hood::leave_kuni_evening, .focus = { 0.5f, 0.45f } });
    KN_RECALLS(L, Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE, "«опять уходишь?»: he has left her home before (the edge day on every route). Else branch the line: «опять уходишь?»/«уходишь?»");
    co_await kuni(Say { .text = "опять уходишь?", .at = Point { 0.62f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.42f, 0.3f } });
    // his answer from the door across the empty hall
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = day ? img::hood::leave_door_day : img::hood::leave_door_evening, .focus = { 0.52f, 0.55f }, .zoom = 2.1f });
    co_await papik(Say { .text = "докрашивать капот", .at = Point { 0.82f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.35f } });
}

/// She quit: the workshop by day, the shutter up, her first order on the bench; her life after the jump in daylight.
Scene<> garageDay(const beforeparty::invitation::Result& ch7) {
    page(Transition::FADE);
    music("workshop");   // he arrives at the workshop
    panel({ .rect = { 0.475f, 0, 0.525f, 0.5f }, .bg = img::hood::coop_day, .focus = { 0.4325f, 0.5f } });
    co_await irina(Say { .text = "о! живой!", .kind = BubbleKind::SHOUT, .at = Point { 0.725f, 0.7f }, .width = 0.45f, .tailAt = Point { 0.6625f, 0.4f } });
    co_await irina(Say { .text = "заходи. только на бак не дыши.", .at = Point { 0.275f, 0.775f }, .join = true, .width = 0.375f, .tailAt = Point { 0.7125f, 0.675f } });
    panel({ .rect = { 0, 0, 0.475f, 0.5f }, .bg = img::hood::tank_intro, .focus = { 0.3496f, 0.4577f }, .zoom = 1.219f });
    co_await beat();
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::tank_day, .focus = { 0.5f, 0.45f } });
    sound("airbrush");
    co_await sfx("пшш", Point { 0.45f, 0.2f });
    // the question top right over his head, her answer far lower left: nobody reads it first
    co_await papik(Say { .text = "это чьё?", .at = Point { 0.9f, 0.08f }, .tailAt = Point { 0.83f, 0.25f } });
    co_await irina(Say { .text = "дяди Коли с соседнего ряда.", .at = Point { 0.3121f, 0.775f }, .width = 0.24f, .tailAt = Point { 0.2625f, 0.4625f } });
    co_await irina(Say { .text = "мой первый заказ.", .at = Point { 0.1132f, 0.9f }, .join = true, .width = 0.22f, .tailAt = Point { 0.2375f, 0.7875f } });

    page();
    panel({ .rect = { 0.3f, 0, 0.7f, 0.3f }, .bg = img::hood::tank_close, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "он мне за него деньги даст. живые…", .at = Point { 0.75f, 0.475f }, .width = 0.32f, .tailAt = Point { 0.8875f, 0.075f } });
    co_await irina(Say { .text = "…только за краску", .at = Point { 0.375f, 0.8f }, .join = true, .width = 0.32f, .tailAt = Point { 0.7875f, 0.5125f } });
    // the tank again, silent: the lightness of a first order
    panel({ .rect = { 0, 0, 0.3f, 0.3f }, .bg = img::hood::tank_day, .focus = { 0.22f, 0.6f }, .zoom = 2.2f, .ignoreValidationErrors = true });
    // his question one row lower than her words, the answer lower still
    panel({ .rect = { 0, 0.3f, 1, 0.3f }, .bg = img::hood::tank_day, .focus = { 0.6f, 0.42f }, .zoom = 1.5f });
    co_await papik(Say { .text = "а работа?", .at = Point { 0.475f, 0.5f }, .width = 0.225f, .tailAt = Point { 0.65f, 0.4375f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::hood::talk_day, .focus = { 0.5f, 0.45f } });
    co_await irina(Say { .text = "нету. у меня теперь каждый день суббота.", .at = Point { 0.5f, 0.14f }, .width = 0.3f, .tailAt = Point { 0.35f, 0.3f } });

    // «и как?» — «страшно до усрачки.», then her hands and the hood say the rest of the silence
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::irina_day_close, .focus = { 0.62f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "и как?", .at = Point { 0.88f, 0.1f }, .tailAt = Point { 1.05f, 0.2f } });
    co_await irina(Say { .text = "страшно до усрачки.", .at = Point { 0.8528f, 0.4f }, .width = 0.24f, .tailAt = Point { 0.675f, 0.5125f } });
    // the author, 2026-12-09: a small silent beat first, she looks at the hood (not at him), then her hands
    panel({ .rect = { 0.6f, 0.5f, 0.4f, 0.18f }, .bg = img::hood::talk_day_peek_at_hood, .focus = { 0.2936f, 0.245f }, .zoom = 3.4991f, .ignoreValidationErrors = true });
    panel({ .rect = { 0.6f, 0.68f, 0.4f, 0.32f }, .bg = img::hood::talk_day, .focus = { 0.537f, 0.446f }, .zoom = 1.8f, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.5f, 0.6f, 0.5f }, .bg = img::hood::talk_day_peek_at_hood, .focus = { 0.2686f, 0.3017f }, .zoom = 1.7833f, .ignoreValidationErrors = true });
    co_await irina(Say { .text = "…ёбаный капот.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.55f, 0.475f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::hood::talk_day, .focus = { 0.5f, 0.45f } });
    co_await irina(Say { .text = "ипотека никуда не делась.", .at = Point { 0.5268f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.38f, 0.34f } });
    co_await irina(Say { .text = "в понедельник в семь глаза открыла, по будильнику. лежу и не знаю, куда себя деть.", .at = Point { 0.475f, 0.6998f }, .join = true, .width = 0.34f, .tailAt = Point { 0.55f, 0.14f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::hood::talk_day, .focus = { 0.3f, 0.4f }, .zoom = 1.6f });
    co_await irina(Say { .text = "а к обеду покрасила бак. и не заметила, как стемнело.", .at = Point { 0.82f, 0.175f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.4f } });
    if (ch7.yaraOpened()) {
        co_await irina(Say { .text = "Яра, кстати, гараж у Валеры взяла. две дуры без начальства.", .at = Point { 0.75f, 0.75f }, .join = true, .width = 0.3f, .tailAt = Point { 0.8375f, 0.15f } });
    }
    // the owner, 2026-12-08 (was the thought «А я её в «норм» записал.»: her «норм» is only on the IrinaFine road of ch6,
    // and on this day branch he may have told her «так уйди оттуда» himself)
    co_await papik(Say { .text = "спасибо, очень интересно", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.85f }, .width = 0.24f, .tailAt = Point { 0.3f, 1.05f } });

    // dusk by the clock on the bench, then the hood (its frames are the evening ones of both branches)
    page(Transition::FADE);
}

/// She stayed: the evening after her work, the office clothes, the shutter's padlock, the coveralls over the blouse, «Работа» off.
Scene<> garageEvening() {
    page(Transition::FADE);
    music("workshop");   // he arrives at the workshop
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::hood::coop_evening, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "не смотри так. я с работы.", .at = Point { 0.55f, 0.275f }, .width = 0.24f, .tailAt = Point { 0.775f, 0.3875f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::hood::arrive_evening, .focus = { 0.5f, 0.45f } });
    sound("key_turn");
    co_await sfx("клац", Point { 0.1963f, 0.325f });
    co_await irina(Say { .text = "десять минут — и я человек.", .at = Point { 0.15f, 0.775f }, .width = 0.24f, .tailAt = Point { 0.3875f, 0.55f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::coveralls_evening, .focus = { 0.4f, 0.45f } });
    screen(sc::phone("19:41", { { "Работа", "Входящий вызов" } })); screenCorners(Quad { { 0.2204f, 0.8438f }, { 0.2747f, 0.8594f }, { 0.213f, 0.9363f }, { 0.1447f, 0.9123f } });
    screenCorners({ { 0.2204f, 0.8438f }, { 0.2747f, 0.8594f }, { 0.2130f, 0.9363f }, { 0.1447f, 0.9123f } });   // her phone lies in perspective
    sound("buzz");
    co_await sfx("вжжж", Point { 0.6f, 0.8f });
    co_await irina(Say { .text = "ага. щас.", .at = Point { 0.575f, 0.2f }, .tailAt = Point { 0.4125f, 0.3125f } });
    panel({ .rect = { 0.5f, 0.56f, 0.5f, 0.44f }, .bg = img::hood::phone_off, .focus = { 0.5465f, 0.3783f }, .zoom = 1.8112f });
    screen(sc::phone("19:41", { { "Работа", "Входящий вызов" } })); screenCorners(Quad { { 0.4567f, 0.1907f }, { 0.6282f, 0.2279f }, { 0.5543f, 0.7601f }, { 0.3818f, 0.7088f } });
    co_await sfx("щёлк", Point { 0.4f, 0.75f });
    panel({ .rect = { 0, 0.56f, 0.5f, 0.44f }, .bg = img::hood::coveralls_evening, .focus = { 0.25f, 0.3f }, .zoom = 2.f });
    co_await papik(Say { .text = "опять работа чпокает в очко?", .at = Point { 0.7075f, 0.225f }, .width = 0.525f, .noTail = true });
    co_await irina(Say { .text = "ага", .at = Point { 0.25f, 0.697f }, .width = 0.4f, .tailAt = Point { 0.5375f, 0.75f } });
}

/// The hood itself, the evening of both branches: sanding, tape, the paint. Three pages, every line on a panel with its
/// speaker (the author, 2026-12-09: on the hands-only `hood_sanding` «ніхуя непонятно, кто говорит», the next page
/// «перегружена»): her lines on `hood_irina_point` / her crops, his on his crops or past the edge toward him.
Scene<> hoodPrep(const beforeparty::invitation::Result& ch7) {
    const bool kept = ch7.hood && std::holds_alternative<beforeparty::irina::HoodPaint>(*ch7.hood);
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::hood_evening, .focus = { 0.5f, 0.45f } });
    if (ch7.irinaQuit) {
        co_await irina(Say { .text = "о. стемнело уже. бак высох — давай капот.", .at = Point { 0.675f, 0.175f }, .width = 0.26f, .tailAt = Point { 0.375f, 0.4125f } });
    }
    co_await irina(Say { .text = "ну. здравствуй, позор.", .at = Point { 0.45f, 0.275f }, .join = true, .width = 0.2f, .tailAt = Point { 0.3625f, 0.425f } });
    if (kept) {
        co_await irina(Say { .text = "«давай докрасим», сказал. я запомнила.", .at = Point { 0.125f, 0.775f }, .width = 0.24f, .tailAt = Point { 0.25f, 0.55f } });
    } else {
        co_await irina(Say { .text = "месяц, между прочим, не прошёл.", .at = Point { 0.13f, 0.85f }, .width = 0.24f, .tailAt = Point { 0.25f, 0.55f } });
    }
    // she at the hood, pointing: the order; his hands sand; her face for the answer
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::hood::hood_irina_point, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "шкуришь, обезжириваешь. потом скотч.", .at = Point { 0.75f, 0.1f }, .width = 0.475f, .tailAt = Point { 0.57f, 0.29f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.25f }, .bg = img::hood::hood_sanding, .focus = { 0.6f, 0.45f }, .zoom = 1.1f });
    co_await papik(Say { .text = "ты сказала «потом».", .at = Point { 0.225f, 0.275f }, .width = 0.46f, .tailAt = Point { 0.475f, 0.0125f } });   // past the top edge to his head
    panel({ .rect = { 0, 0.75f, 0.5f, 0.25f }, .bg = img::hood::hood_irina_point, .focus = { 0.3273f, 0.3144f }, .zoom = 2.5f });
    co_await irina(Say { .text = "по делу можно", .at = Point { 0.225f, 0.25f }, .width = 0.38f, .tailAt = Point { 0.5125f, 0.5375f } });
    co_await irina(Say { .text = "чё доебался?", .at = Point { 0.2f, 0.7f }, .join = true, .width = 0.38f, .tailAt = Point { 0.225f, 0.3625f } });

    // the tape: her order, his hands with Yara's words, her doubt, his answer
    page();
    panel({ .rect = { 0.575f, 0, 0.425f, 0.4f }, .bg = img::hood::hood_irina_point, .focus = { 0.55f, 0.42f }, .zoom = 1.4f });
    co_await irina(Say { .text = "скотч по краю. тяни и прижимай сразу.", .at = Point { 0.65f, 0.7f }, .width = 0.55f, .tailAt = Point { 0.4f, 0.4625f } });
    panel({ .rect = { 0, 0, 0.575f, 0.4f }, .bg = img::hood::hood_masking, .focus = { 0.62f, 0.45f }, .zoom = 1.3f });
    co_await papik(Say { .text = "«потом поправлю» — потом не поправишь.", .at = Point { 0.55f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.775f, 0.425f } });   // past the top edge: his arms come from there
    // Yara's words from the paint shop (02_world/04_care/YaraShop.cpp); without the talk at the workshop he never went
    // there with her, and the line is his own (story/tests/story/SideCastDropTest.cpp)
    const bool yaraTaught = ch7.yaraMet();
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.6f }, .bg = img::hood::hood_evening, .focus = { 0.37f, 0.5f }, .zoom = 2.f });
    co_await irina(Say { .text = yaraTaught ? "…это тебя Яра так учит?" : "…сам дошёл? не верю.", .at = Point { 0.72f, 0.1f }, .width = 0.44f, .tailAt = Point { 0.5f, 0.24f } });
    panel({ .rect = { 0, 0.4f, 0.5f, 0.6f }, .bg = img::hood::hood_evening, .focus = { 0.76f, 0.45f }, .zoom = 2.f });
    co_await papik(Say { .text = yaraTaught ? "Яра." : "сам.", .at = Point { 0.2f, 0.55f }, .tailAt = Point { 0.325f, 0.4375f } });

    // the paint: her tin, his question from his crop, her answer close
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::paint_pour, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "три месяца банка стояла.", .at = Point { 0.87f, 0.6f }, .width = 0.2f, .tailAt = Point { 0.7375f, 0.4f } });
    panel({ .rect = { 0.6f, 0.5f, 0.4f, 0.5f }, .bg = img::hood::hood_evening, .focus = { 0.75f, 0.4f }, .zoom = 2.05f });
    co_await papik(Say { .text = "не испортилась?", .at = Point { 0.6f, 0.125f }, .width = 0.5f, .tailAt = Point { 0.525f, 0.3125f } });
    panel({ .rect = { 0, 0.5f, 0.6f, 0.5f }, .bg = img::hood::paint_pour, .focus = { 0.66f, 0.33f }, .zoom = 2.f });
    co_await irina(Say { .text = "краска не портится. портятся сиськи к тридцати.", .at = Point { 0.225f, 0.775f }, .width = 0.4f, .tailAt = Point { 0.375f, 0.575f } });
}

/// The first coat: his hands, her commands («ближе к металлу» was Yara's in chapter 6; now it is the sister's).
Scene<> hoodSpray(const beforeparty::invitation::Result& ch7) {
    page();
    panel({ .rect = { 0.425f, 0, 0.575f, 0.3f }, .bg = img::hood::paint_pour, .focus = { 0.4737f, 0.5582f }, .zoom = 1.9873f });
    co_await irina(Say { .text = "твой капот — ты и красишь.", .at = Point { 0.775f, 0.7f }, .width = 0.4f, .tailAt = Point { 0.875f, 0.3f } });
    panel({ .rect = { 0, 0, 0.425f, 0.3f }, .bg = img::hood::spraying, .focus = { 0.5018f, 0.3197f }, .zoom = 1.8f });
    co_await papik(Say { .text = "а ты?", .at = Point { 1.0882f, 0.175f }, .tailAt = Point { 0.9875f, 0.4375f } });
    co_await irina(Say { .text = "а я командую.", .at = Point { 0.4f, 0.225f }, .tailAt = Point { 0.2125f, 0.525f } });
    panel({ .rect = { 0.2f, 0.3f, 0.8f, 0.7f }, .bg = img::hood::spraying, .focus = { 0.5f, 0.45f } });
    sound("airbrush");
    co_await sfx("пшшш", Point { 0.6f, 0.425f });
    co_await irina(Say { .text = "ближе. ты не стену красишь.", .at = Point { -0.0568f, 0.65f }, .width = 0.22f, .tailAt = Point { 0.1375f, 0.425f } });
    co_await irina(Say { .text = "ровно. на краю не останавливайся.", .at = Point { -0.1077f, 0.9f }, .join = true, .width = 0.375f, .tailAt = Point { 0.0125f, 0.6f } });
}

/// A run on the edge: «потом подшкурю» — «сейчас. пока мокрое.» His «потом» caught in the paint.
Scene<> hoodRun(const beforeparty::invitation::Result& ch7) {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::hood::spraying, .focus = { 0.4f, 0.4f }, .zoom = 1.4f });
    if (ch7.visitedNika()) {
        co_await papik(Say { .text = "В Москве я так же: не останавливался. Два дня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.625f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.7875f, 0.3f } });
    }
    co_await irina(Say { .text = "стоп.", .kind = BubbleKind::SHOUT, .at = Point { 0.175f, 0.675f }, .tailAt = Point { 0.3625f, 0.4875f } });
    panel({ .rect = { 0.55f, 0.4f, 0.45f, 0.32f }, .bg = img::hood::run_close, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "потёк", .at = Point { 0.4f, 0.15f }, .noTail = true });
    panel({ .rect = { 0, 0.4f, 0.55f, 0.32f }, .bg = img::hood::reveal, .focus = { 0.5851f, 0.2761f }, .zoom = 1.8112f });
    co_await papik(Say { .text = "потом подшкурю", .at = Point { 1.054f, 0.7f }, .width = 0.35f, .tailAt = Point { 0.9f, 0.4125f } });
    co_await irina(Say { .text = "сейчас. пока мокрое. «потом» будет уже поздно", .at = Point { 0.525f, 0.6f }, .width = 0.4f, .tailAt = Point { 0.25f, 0.525f } });
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::hood::run_fix, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "как обычно - через жопу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.3f }, .width = 0.22f, .tailAt = Point { 0.975f, 0.65f } });
}

/// The second coat: her hand over his on the gun, then she lets go and he rides on (the bike, when they were kids).
Scene<> hoodSecondCoat() {
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::guide_hands, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "второй. дай руку.", .at = Point { 0.9f, 0.125f }, .width = 0.2f, .tailAt = Point { 0.775f, 0.275f } });
    co_await irina(Say { .text = "от плеча. не от кисти.", .at = Point { 0.875f, 0.5f }, .join = true, .width = 0.2f, .tailAt = Point { 0.9125f, 0.15f } });
    co_await papik(Say { .text = "Так она меня на велике держала. За багажник.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.55f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.3125f } });
    panel({ .rect = { 0.45f, 0.56f, 0.55f, 0.44f }, .bg = img::hood::clear_coat, .focus = { 0.3f, 0.4f }, .zoom = 2.f });
    co_await irina(Say { .text = "отпускаю.", .at = Point { 0.775f, 0.025f }, .width = 0.35f, .tailAt = Point { 0.7125f, 0.225f } });
    co_await papik(Say { .text = "погоди, не отпускай.", .at = Point { 0.6f, 0.7557f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.55f } });
    panel({ .rect = { 0, 0.56f, 0.45f, 0.44f }, .bg = img::hood::clear_coat, .focus = { 0.3f, 0.35f }, .zoom = 2.1f });
    co_await irina(Say { .text = "уже отпустила. видишь — едет.", .at = Point { 0.3f, 0.725f }, .width = 0.45f, .tailAt = Point { 0.5875f, 0.575f } });
}

/// The break between the coats: the big-sister talk, «я прыгнула, а ты?».
Scene<> hoodBreak(Ledger& L, const beforeparty::invitation::Result& ch7) {
    const bool heFirst = ch7.hood && std::holds_alternative<beforeparty::irina::HoodMonth>(*ch7.hood);
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::hood::buckets_break, .focus = { 0.5f, 0.55f } });
    co_await irina(Say { .text = "пятнадцать минут. пусть схватится.", .at = Point { 0.15f, 0.7f }, .width = 0.24f, .tailAt = Point { 0.25f, 0.3375f } });
    panel({ .rect = { 0, 0.4f, 1, 0.36f }, .bg = img::hood::irina_break_close, .focus = { 0.5f, 0.4f } });
    if (ch7.irinaQuit) {
        co_await irina(Say { .text = "я прыгнула.", .at = Point { 0.225f, 0.2f }, .tailAt = Point { 0.4375f, 0.325f } });
    } else {
        co_await irina(Say { .text = "я вот не прыгнула.", .at = Point { 0.86f, 0.125f }, .width = 0.26f, .tailAt = Point { 0.7375f, 0.325f } });
        co_await irina(Say { .text = "выключила телефон на три часа — и руки трясутся.", .at = Point { 0.86f, 0.6f }, .join = true, .width = 0.28f, .tailAt = Point { 0.8375f, 0.15f } });
    }
    co_await irina(Say { .text = "а ты?", .at = Point { 0.2f, 0.525f }, .join = true, .tailAt = Point { 0.425f, 0.4375f } });
    // the pause: he looks into the cup, no words
    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = img::hood::papik_break_close, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    co_await papik(Say { .text = "...", .at = Point { 0.325f, 0.525f }, .tailAt = Point { 0.4875f, 0.4375f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::hood::buckets_break, .focus = { 0.3f, 0.45f }, .zoom = 1.5f });
    if (ch7.visitedNika()) {
        KN_RECALLS(L, Moment::PAPIK_VISITED_NIKA, "«из Москвы в одной рубашке вернулся»: the Moscow trip");
        co_await irina(Say { .text = "Барсук сказал, ты в пидороскву гонял к девчонке", .at = Point { 0.775f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.525f, 0.275f } });
        co_await irina(Say { .text = "гврит, рожа у тебя была такая - как будто сиськи в первый раз увидел", .at = Point { 0.625f, 0.6801f }, .join = true, .width = 0.3f, .tailAt = Point { 0.775f, 0.25f } });
        co_await irina(Say { .text = "рада за тебя.", .at = Point { 0.2f, 0.775f }, .width = 0.225f, .tailAt = Point { 0.3f, 0.475f } });
        panel({ .rect = { 0, 0.46f, 1, 0.54f }, .bg = img::hood::papik_break_close, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
        co_await papik(Say { .text = "Барсук много говорит.", .at = Point { 0.325f, 0.525f }, .tailAt = Point { 0.4875f, 0.4375f } });
    } else if (std::holds_alternative<beforeparty::one_shirt::VisitNotOffered>(ch7.visit)) {
        // Nika never asked him over («ладно, я поняла», 05_one_shirt/Nika.cpp): nobody sent him to Moscow
        co_await irina(Say { .text = "Барсук говорит, ты из дома не вылезаешь.", .at = Point { 0.8f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.56f, 0.36f } });
        panel({ .rect = { 0, 0.46f, 1, 0.54f }, .bg = img::hood::papik_break_close, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
        co_await papik(Say { .text = "Барсук много говорит.", .at = Point { 0.325f, 0.525f }, .tailAt = Point { 0.4875f, 0.4375f } });
    } else {
        co_await irina(Say { .text = "мы с Барсуком тебя в Москву гнали", .at = Point { 0.775f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.525f, 0.275f } });
        co_await irina(Say { .text = "не поехал?", .at = Point { 0.625f, 0.6801f }, .join = true, .width = 0.3f, .tailAt = Point { 0.775f, 0.25f } });
        panel({ .rect = { 0, 0.46f, 1, 0.54f }, .bg = img::hood::papik_break_close, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
        co_await papik(Say { .text = "ниасилил.", .at = Point { 0.325f, 0.525f }, .tailAt = Point { 0.4875f, 0.4375f } });
    }
    const AString jump = [&]() -> AString {
        if (ch7.visitedNika()) return "я съездил. это был прыжок";
        if (heFirst) return "я тебе сегодня сам написал. это мой прыжок";
        return "я сегодня из дома вышел. для меня это прыжок";
    }();
    auto answer = co_await choose<beforeparty::hood::HoodAnswer>(L, {
        { .text = "«" + jump + "»", .pick = beforeparty::hood::HoodJumped {} },
        { .text = "«не знаю пока, куда прыгать»", .pick = beforeparty::hood::HoodNotYet {} },
    });
    if (std::holds_alternative<beforeparty::hood::HoodJumped>(answer)) {
        co_await papik(Say { .text = jump + ".", .at = Point { 0.25f, 0.8f }, .join = true, .width = 0.3f, .tailAt = Point { 0.3125f, 0.525f } });
    } else {
        co_await papik(Say { .text = "не знаю пока, куда прыгать.", .at = Point { 0.225f, 0.825f }, .join = true, .width = 0.3f, .tailAt = Point { 0.325f, 0.5375f } });
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::hood::irina_break_close, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    if (std::holds_alternative<beforeparty::hood::HoodJumped>(answer)) {
        co_await irina(Say { .text = "засчитано.", .at = Point { 0.8759f, 0.2f }, .tailAt = Point { 0.75f, 0.3f } });
        co_await irina(Say { .text = "маленький, но прыжок. я с маленького бака начала.", .at = Point { 0.225f, 0.625f }, .join = true, .width = 0.3f, .tailAt = Point { 0.5125f, 0.5125f } });
    } else {
        co_await irina(Say { .text = "нормально. я тоже не знала.", .at = Point { 0.82f, 0.12f }, .width = 0.26f, .tailAt = Point { 0.76f, 0.26f } });
        co_await irina(Say { .text = "знала только, где не хочу.", .at = Point { 0.8f, 0.7f }, .join = true, .width = 0.26f, .tailAt = Point { 0.82f, 0.12f } });
    }
    // how the jump looked from inside: the lift and the knee, or thirty-four drafts in her notes
    panel({ .rect = { 0, 0.35f, 1, 0.65f }, .bg = img::hood::buckets_break, .focus = { 0.3f, 0.5f }, .zoom = 1.5f });
    if (ch7.irinaQuit) {
        co_await irina(Say { .text = "я заявление в лифте писала на коленке", .at = Point { 0.82f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.2375f } });
        co_await irina(Say { .text = "почерк как у первоклашки. начальник говорит: «подумай»", .at = Point { 0.82f, 0.5f }, .join = true, .width = 0.28f, .tailAt = Point { 0.82f, 0.14f } });
        co_await irina(Say { .text = "а я три года думала. хватит", .at = Point { 0.8f, 0.85f }, .join = true, .width = 0.26f, .tailAt = Point { 0.82f, 0.5f } });
    } else {
        co_await irina(Say { .text = "а я заявление каждое утро пишу в заметках", .at = Point { 0.82f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.32f } });
        co_await irina(Say { .text = "тридцать четыре черновика, ни одного не отправила", .at = Point { 0.82f, 0.55f }, .join = true, .width = 0.28f, .tailAt = Point { 0.82f, 0.14f } });
        co_await papik(Say { .text = "ир.", .at = Point { 0.1f, 0.88f }, .tailAt = Point { -0.05f, 0.75f } });
    }

    page();
    // the whole frame, both on their buckets: the zoomed crop cut her off and her lines stood on his shoulder with the tail
    // into the hood (r10 paw reader, 2026-12-07). Her chain goes between her and the hood: the ceiling, then the floor
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::buckets_break, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "«потом» это для пусси. не откладывай.", .at = Point { 0.475f, 0.1926f }, .width = 0.25f, .tailAt = Point { 0.3f, 0.3f } });
    co_await irina(Say { .text = "и маме позвони. она про тебя почему-то у меня спрашивает", .at = Point { 0.375f, 0.7301f }, .join = true, .width = 0.3f, .tailAt = Point { 0.47f, 0.12f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::papik_break_close, .focus = { 0.55f, 0.45f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Она тоже три месяца тянула. Ради меня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1636f, 0.35f }, .width = 0.26f, .tailAt = Point { 0.4125f, 0.2875f } });
}

/// Kuni's one message (the real Kuni's, asked 2026-12-05, her pick of three): she misses him while he is out of her world.
Scene<> hoodKuni() {
    page();
    static constexpr auto kuniSays = "скучаю. но ты там занят, весь такой маляр-хуяр. ладно, работай, черт с тобой";
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::hood::phone_bench, .focus = { 0.5829f, 0.4596f }, .zoom = 1.615f });
    screen(sc::messenger("Kuni~", { { "Kuni~", kuniSays } })); screenCorners(Quad { { 0.4597f, 0.28f }, { 0.8035f, 0.5409f }, { 0.6439f, 0.7055f }, { 0.3158f, 0.3906f } });
    screenCorners({ { 0.4597f, 0.2800f }, { 0.8035f, 0.5409f }, { 0.6439f, 0.7055f }, { 0.3158f, 0.3906f } });   // lying on the bench: read it landscape
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::hood::hands_type, .focus = { 0.5252f, 0.5083f }, .zoom = 1.4859f });
    screen(sc::messenger("Kuni~", { { "Kuni~", kuniSays } })); screenArea({ 0.2935f, 0.2414f, 0.139f, 0.2539f });
    // she knows of her since the workshop, and «а эту свою… в телефоне…» on the call (02_irina/Irina.cpp): recognition, not news
    co_await irina(Say { .text = "это твоя? из телефона?", .at = Point { 0.56f, 0.1475f }, .width = 0.24f, .tailAt = Point { 0.725f, 0.275f } });
    co_await papik(Say { .text = "она", .at = Point { 0.525f, 0.4f }, .tailAt = Point { 0.4625f, 0.6125f } });
    // co_await irina(Say { .text = "скучает.", .at = Point { 0.56f, 0.85f }, .tailAt = Point { 0.72f, 0.45f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::hood::hands_type, .focus = { 0.72f, 0.3f }, .zoom = 1.8f });
    co_await irina(Say { .text = "ты к ней тоже ходишь, как я сюда?", .at = Point { 0.225f, 0.35f }, .width = 0.24f, .tailAt = Point { 0.4125f, 0.5625f } });
    co_await irina(Say { .text = "чтобы было куда?", .at = Point { 0.2f, 0.75f }, .join = true, .width = 0.225f, .tailAt = Point { 0.2375f, 0.2625f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::hood::hands_type, .focus = { 0.4f, 0.55f }, .zoom = 1.4f });
    screen(sc::messenger("Kuni~", { { "Kuni~", kuniSays }, mine("скоро буду. руки в краске"), minePhoto(img::hood::photo_hood_half) }));
    co_await papik(Say { .text = "Чтобы было куда. И к кому.", .at = Point { 0.425f, 0.846f }, .width = 0.24f, .tailAt = Point { 0.6f, 1.05f } });
}

/// The last coat, the reveal, the handprint, «в субботу?»; at home the paint stays, and Kuni at the bathroom door.
Scene<> hoodDone(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    const bool kept = ch7.hood && std::holds_alternative<beforeparty::irina::HoodPaint>(*ch7.hood);
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::hood::clear_coat, .focus = { 0.5f, 0.45f } });
    sound("airbrush");
    co_await sfx("пшшш", Point { 0.525f, 0.425f });
    co_await irina(Say { .text = "лак. последний слой.", .at = Point { 0.125f, 0.625f }, .tailAt = Point { 0.2f, 0.475f } });
    co_await irina(Say { .text = "дальше — всё.", .at = Point { 0.1267f, 0.925f }, .join = true, .width = 0.25f, .tailAt = Point { 0.1875f, 0.6125f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::hood::clear_coat, .focus = { 0.5f, 0.6f }, .zoom = 2.f, .ignoreValidationErrors = true });   // the last pass, no words

    // the peak: the page turns to the glossy hood
    page();
    panel({ .rect = { 0, 0, 1, 0.68f }, .bg = img::hood::reveal, .focus = { 0.5f, 0.5f }, .border = false, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0.5f, 0.68f, 0.5f, 0.32f }, .bg = img::hood::reveal, .focus = { 0.35f, 0.25f }, .zoom = 2.2f });
    co_await irina(Say { .text = "ну вот.", .at = Point { 0.35f, 0.25f }, .tailAt = Point { 0.5625f, 0.45f } });
    panel({ .rect = { 0, 0.68f, 0.5f, 0.32f }, .bg = img::hood::reveal, .focus = { 0.65f, 0.25f }, .zoom = 2.2f });
    co_await papik(Say { .text = "ну вот.", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.45f, 0.35f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::hood::reveal, .focus = { 0.4f, 0.3f }, .zoom = 1.5f });
    co_await irina(Say { .text = "и суббот не будет.", .at = Point { 0.84f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.675f, 0.325f } });
    if (kept) {
        co_await papik(Say { .text = "будут. просто так. я ж сказал.", .at = Point { 0.775f, 0.65f }, .width = 0.24f, .tailAt = Point { 0.9f, 0.4375f } });
    } else {
        co_await papik(Say { .text = "будут. там машины ещё на три года.", .at = Point { 0.15f, 0.8f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.4f } });
    }
    panel({ .rect = { 0, 0.4f, 1, 0.36f }, .bg = img::hood::handprint, .focus = { 0.5f, 0.5f } });
    co_await sfx("хлоп", Point { 0.1f, 0.4f });   // beside his shoulder, off his face and off the print
    co_await irina(Say { .text = "это тебе. на память.", .at = Point { 0.86f, 0.16f }, .width = 0.2f, .tailAt = Point { 0.72f, 0.32f } });
    // his protest bottom left, under the print: the reader sees the hand first
    co_await papik(Say { .text = "ир! рубашка!", .kind = BubbleKind::SHOUT, .at = Point { 0.2f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.3125f, 0.375f } });
    // her answer to his shout, her grin up close: in one panel «не отстирается» stood right of his shout and was read
    // before it (r10 paw reader, the author 2026-12-07)
    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = img::hood::handprint_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f });
    co_await irina(Say { .text = "не отстирается. носи.", .at = Point { 0.82f, 0.45f }, .width = 0.24f, .tailAt = Point { 0.64f, 0.6f } });   // on the empty wall right of her, the tail to her mouth: her slap and his shoulder are on the left

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::gun_wash, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "сутки не трогать. ни пальцем.", .at = Point { 0.55f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.3875f, 0.275f } });
    co_await papik(Say { .text = "а если потрогаю?", .at = Point { 0.5f, 0.5f }, .tailAt = Point { 0.675f, 0.3375f } });
    co_await irina(Say { .text = "будет на капоте твой отпечаток. как у тебя мой.", .at = Point { 0.16f, 0.725f }, .width = 0.26f, .tailAt = Point { 0.3f, 0.45f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::lock_up, .focus = { 0.68f, 0.5f } });
    sound("key_turn");
    co_await sfx("клац", Point { 0.8587f, 0.625f });
    co_await irina(Say { .text = "маме фотку скинь. она про этот капот третий месяц спрашивает.", .at = Point { 0.625f, 0.175f }, .width = 0.3f, .tailAt = Point { 0.4625f, 0.4625f } });
    co_await irina(Say { .text = "в субботу?", .at = Point { 0.475f, 0.825f }, .join = true, .width = 0.175f, .tailAt = Point { 0.6125f, 0.1875f } });
    co_await papik(Say { .text = "в субботу.", .at = Point { 0.175f, 0.9f }, .width = 0.225f, .tailAt = Point { 0.15f, 0.6f } });   // clearly lower-left of «в субботу?»: the answer is read last

    // at home, the same night: the paint does not come off, and the photo goes to mum before «потом» can start
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::sink_hands, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Не отходит.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.375f }, .width = 0.25f, .tailAt = Point { 0.4125f, 0.2625f } });
    co_await papik(Say { .text = "Ну и пусть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.55f }, .join = true, .width = 0.175f, .noTail = true });
    // Kuni at the bathroom door (the author, 2026-12-09: his two lines are his; hers by the real Kuni, kuni_proxy
    // 2026-12-09, her pick of three). Night, she for herself: his shirt (docs/characters/kuni «Одежда по сценам»).
    // 💀 fading (fading(L)): on duty in the uniform, a service question, and the print is a stain to replace (the real Kuni)
    const bool fade = fading(L);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = fade ? img::hood::sink_kuni_flat : img::hood::sink_kuni_door, .focus = { 0.62f, 0.4f }, .zoom = 1.25f });
    co_await kuni(Say { .text = fade ? "чем могу помочь?" : "ну чё, смывается?", .at = Point { 0.5f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.68f, 0.3f } });
    co_await papik(Say { .text = "отстирываю руки.", .at = Point { 0.2f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.15f, 1.05f } });   // he is the camera at the basin

    page();
    panel({ .rect = { 0.4f, 0, 0.6f, 0.5f }, .bg = img::hood::sink_shirt, .focus = { 0.68f, 0.45f } });
    co_await papik(Say { .text = "прикинь, Ира на рубашке мне след оставила!", .at = Point { 0.24f, 0.36f }, .width = 0.44f, .tailAt = Point { 0.47f, 0.25f } });
    panel({ .rect = { 0, 0, 0.4f, 0.5f }, .bg = fade ? img::hood::sink_kuni_flat : img::hood::sink_kuni_smile, .focus = { 0.77f, 0.35f }, .zoom = 1.3f });
    co_await kuni(Say { .text = fade ? "отстирается." : "ну и славно.", .at = Point { 0.26f, 0.42f }, .width = 0.5f, .tailAt = Point { 0.55f, 0.3625f } });
    co_await kuni(Say { .text = fade ? "утром скажите — закажу новую." : "цени такие моменты", .at = Point { 0.27f, 0.75f }, .join = true, .width = 0.52f, .tailAt = Point { 0.26f, 0.42f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::phone_night, .focus = { 0.4727f, 0.4103f }, .zoom = 1.4628f });
    screen(sc::messenger("Мама", { minePhoto(img::hood::photo_hood), mine("докрасили с Ирой") })); screenCorners(Quad { { 0.264f, 0.1983f }, { 0.4186f, 0.149f }, { 0.5773f, 0.6106f }, { 0.4227f, 0.6887f } });
    screenCorners({ { 0.2640f, 0.1983f }, { 0.4186f, 0.1490f }, { 0.5773f, 0.6106f }, { 0.4227f, 0.6887f } });
    co_await papik(Say { .text = "Сегодня. Не потом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.6f, 1.05f } });
    screen(sc::messenger("Мама", { minePhoto(img::hood::photo_hood), mine("докрасили с Ирой"), { "Мама", "Красота!!! Сам-то когда приедешь?" } }));
    screenCorners({ { 0.2640f, 0.1983f }, { 0.4186f, 0.1490f }, { 0.5773f, 0.6106f }, { 0.4227f, 0.6887f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.15f });
}

Scene<> garage(Ledger& L, const beforeparty::invitation::Result& ch7) {
    music("daily");
    co_await garageMessage(ch7);
    co_await garageLeave(L, ch7);
    if (ch7.irinaQuit) co_await garageDay(ch7);
    else co_await garageEvening();
    co_await hoodPrep(ch7);
    co_await hoodSpray(ch7);
    co_await hoodRun(ch7);
    co_await hoodBreak(L, ch7);
    co_await hoodKuni();
    co_await hoodSecondCoat();
    co_await hoodDone(L, ch7);
}

}   // namespace

Scene<> chapterHood(Ledger& L, const world::wedding::Result& ch4, const world::care::Result& ch5, const beforeparty::invitation::Result& ch7) {
    if (!ch4.workshop()) {   // no workshop: the parents' dinner is a chapter of its own (09_parents)
        co_await chapterParents(L, ch5, ch7);
        co_return;
    }
    co_await chapter({ .title = "Глава 13. Капот" });
    co_await garage(L, ch7);
}

}   // namespace story

namespace {

story::world::wedding::Result workshopDay() { return story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushGo {} }; }

}   // namespace

/// The workshop, she quit, «давай докрасим» on her call, back from Moscow, Yara rented Valera's garage: by day.
KN_SANDBOX(hood_quit) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    L.moments.add(story::Moment::PAPIK_VISITED_NIKA);   // VisitGo
    co_await story::chapterHood(L, workshopDay(), story::world::care::Result {},
                                story::beforeparty::invitation::Result { .irinaQuit = true, .hood = story::beforeparty::irina::Hood { story::beforeparty::irina::HoodPaint {} },
                                                   .yara = story::beforeparty::yara_garage::YaraCalled { .garageRented = true }, .visit = story::beforeparty::one_shirt::VisitGo {} });
}

/// The workshop, she stayed, «ещё месяц» on her call (he writes first), no Moscow: the evening after her work.
KN_SANDBOX(hood_stay) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    co_await story::chapterHood(L, workshopDay(), story::world::care::Result {},
                                story::beforeparty::invitation::Result { .hood = story::beforeparty::irina::Hood { story::beforeparty::irina::HoodMonth {} } });
}

/// … she fades (kunisCharacterDevelopment ≤ serveMaxSelf): the uniform at the bathroom door, «чем могу помочь?»
KN_SANDBOX(hood_fading) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    co_await story::chapterHood(L, workshopDay(), story::world::care::Result {},
                                story::beforeparty::invitation::Result { .hood = story::beforeparty::irina::Hood { story::beforeparty::irina::HoodMonth {} } });
}
