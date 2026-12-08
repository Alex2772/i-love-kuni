// «Глава 13. Капот» (TASK_side_cast_expansion.md «Календарь», week 2 Wednesday from midday), every route. Before it: the
// noon at his desk (wednesdayNoon); after it, with no card: Wednesday night and Thursday (weekClose, Week.cpp; SoreThursday.cpp).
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
// - No workshop: Irina takes him to their parents' for dinner (docs/locations/parents, Kuni's world too: the chapter stays
//   in one world, as Irina's pie visit came into the mansion in chapter 9 «Кризис»): mum is a voice and hands (as on
//   the phone in ch8 «Родители», 02_world/05_second_week/Parents.cpp), dad hands and a newspaper. He picks up mum's call,
//   answers her «кем ты работаешь» (or says «потом» once more), the hood comes up as the thing they never did, his old
//   model car with the bare grey hood, mum's «и фотку пришли» — the seed of the selfie in 🪂 Ника (99_endings/jump_nika).
// Kuni: one line per route, by the real Kuni (ask_plot_coauthor_kuni, 2026-12-05, her picks of three).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/05_beforeparty/08_hood/Images.h"

using namespace kn;

namespace story {

namespace {

/// Dad: in the frame only his hands and the newspaper (docs/locations/parents); his first words come late and are few.
inline constexpr kn::Character dad { .id = "dad", .name = "Папа" };

namespace sc = screens7;

// ---------------------------------------------------------------------------------------------------------------------
// The workshop route: Irina's workshop

/// Wednesday after the noon at his desk (wednesdayNoon, Week.cpp): the hood promised on her call. «давай докрасим» — she holds him to it; «ещё месяц» — he breaks it first.
Scene<> garageMessage(const Ch7Result& ch7) {
    const bool heFirst = ch7.hood && std::holds_alternative<ch7::HoodMonth>(*ch7.hood);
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
    co_await papik(Say { .text = "По—", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.15f }, .tailAt = Point { 0.6f, 0.4f } });
    panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.5f, 0.42f }, .zoom = 1.9f });
    screen(sc::messenger("Ира", { { "Ира", "капот сам себя не покрасит :D" }, mine("ок, подкачусь. ко скольки?"), { "Ира", when } }));
    co_await papik(Say { .text = "Не потом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.88f }, .tailAt = Point { 0.4f, 1.05f } });
}

/// He gets ready at the hour Irina named: by day if she quit, after dark if she stayed. In Kuni's world (the author,
/// 2026-12-08): the mansion hall, she at the foot of the stairs, «опять уходишь?» (the author's line); his answer is the
/// look back from the door.
Scene<> garageLeave(const Ch7Result& ch7) {
    const bool day = ch7.irinaQuit;
    page(Transition::FADE);   // from the noon message to the hour she named
    panel({ .rect = { 0.45f, 0, 0.55f, 0.32f }, .bg = day ? img::hood::leave_zip_day : img::hood::leave_zip_evening, .focus = { 0.58f, 0.5f }, .zoom = 1.4f, .ignoreValidationErrors = true });
    co_await sfx("вжж", Point { 0.28f, 0.8f });   // by the zipper
    panel({ .rect = { 0, 0, 0.45f, 0.32f }, .bg = day ? img::hood::leave_keys_day : img::hood::leave_keys_evening, .focus = { 0.55f, 0.5f }, .zoom = 1.2f, .ignoreValidationErrors = true });
    co_await sfx("клац", Point { 0.25f, 0.25f });   // above the swinging keys
    panel({ .rect = { 0, 0.32f, 1, 0.38f }, .bg = day ? img::hood::leave_kuni_day : img::hood::leave_kuni_evening, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = "опять уходишь?", .at = Point { 0.62f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.42f, 0.3f } });
    // the answer is a look back from the door across the empty hall
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = day ? img::hood::leave_door_day : img::hood::leave_door_evening, .focus = { 0.52f, 0.55f }, .zoom = 2.1f, .ignoreValidationErrors = true });
    co_await beat();
}

/// She quit: the workshop by day, the shutter up, her first order on the bench; her life after the jump in daylight.
Scene<> garageDay(const Ch7Result& ch7) {
    page(Transition::FADE);
    panel({ .rect = { 0.475f, 0, 0.525f, 0.5f }, .bg = img::hood::coop_day, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "о! живой!", .kind = BubbleKind::SHOUT, .at = Point { 0.55f, 0.1587f }, .tailAt = Point { 0.8125f, 0.3375f } });
    co_await irina(Say { .text = "заходи. только на бак не дыши.", .at = Point { 0.425f, 0.825f }, .join = true, .width = 0.375f, .tailAt = Point { 0.7375f, 0.425f } });
    panel({ .rect = { 0, 0, 0.475f, 0.5f }, .bg = img::hood::tank_intro, .focus = { 0.3496f, 0.4577f }, .zoom = 1.219f });
    co_await beat();
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::tank_day, .focus = { 0.5f, 0.45f } });
    sound("airbrush");
    co_await sfx("пшш", Point { 0.45f, 0.2f });
    // the question top right over his head, her answer far lower left: nobody reads it first
    co_await papik(Say { .text = "это чьё?", .at = Point { 0.9f, 0.08f }, .tailAt = Point { 0.83f, 0.25f } });
    co_await irina(Say { .text = "дяди Коли с соседнего ряда.", .at = Point { 0.175f, 0.6f }, .width = 0.24f, .tailAt = Point { 0.2375f, 0.4125f } });
    co_await irina(Say { .text = "мой первый заказ.", .at = Point { 0.14f, 0.9f }, .join = true, .width = 0.22f, .tailAt = Point { 0.175f, 0.6f } });

    page();
    panel({ .rect = { 0.3f, 0, 0.7f, 0.3f }, .bg = img::hood::tank_close, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "он мне за него деньги даст. живые. за краску.", .at = Point { 0.8f, 0.2f }, .width = 0.32f, .tailAt = Point { 0.5f, 0.4f } });
    // the tank again, silent: the lightness of a first order
    panel({ .rect = { 0, 0, 0.3f, 0.3f }, .bg = img::hood::tank_day, .focus = { 0.22f, 0.6f }, .zoom = 2.2f, .ignoreValidationErrors = true });
    // his question one row lower than her words, the answer lower still
    panel({ .rect = { 0, 0.3f, 1, 0.3f }, .bg = img::hood::tank_day, .focus = { 0.6f, 0.42f }, .zoom = 1.5f });
    co_await papik(Say { .text = "а работа?", .at = Point { 0.3f, 0.22f }, .tailAt = Point { 0.66f, 0.55f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::hood::talk_day, .focus = { 0.5f, 0.45f } });
    co_await irina(Say { .text = "нету. у меня теперь каждый день суббота.", .at = Point { 0.5f, 0.14f }, .width = 0.3f, .tailAt = Point { 0.43f, 0.3f } });

    // «и как?» — «страшно до усрачки.», then her hands and the hood say the rest of the silence
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::irina_day_close, .focus = { 0.62f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "и как?", .at = Point { 0.88f, 0.1f }, .tailAt = Point { 1.05f, 0.2f } });
    co_await irina(Say { .text = "страшно до усрачки.", .at = Point { 0.78f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.45f } });
    panel({ .rect = { 0.6f, 0.5f, 0.4f, 0.5f }, .bg = img::hood::talk_day, .focus = { 0.56f, 0.62f }, .zoom = 1.8f, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.5f, 0.6f, 0.5f }, .bg = img::hood::talk_day, .focus = { 0.38f, 0.72f }, .zoom = 2.4f, .ignoreValidationErrors = true });

    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::hood::talk_day, .focus = { 0.5f, 0.45f } });
    co_await irina(Say { .text = "ипотека никуда не делась.", .at = Point { 0.55f, 0.14f }, .width = 0.24f, .tailAt = Point { 0.38f, 0.34f } });
    co_await irina(Say { .text = "в понедельник в семь глаза открыла, по будильнику. лежу и не знаю, куда себя деть.", .at = Point { 0.6f, 0.62f }, .join = true, .width = 0.34f, .tailAt = Point { 0.55f, 0.14f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::hood::talk_day, .focus = { 0.3f, 0.4f }, .zoom = 1.6f });
    co_await irina(Say { .text = "а к обеду покрасила бак. и не заметила, как стемнело.", .at = Point { 0.78f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.4f } });
    if (ch7.yaraOpened()) {
        co_await irina(Say { .text = "Яра, кстати, гараж у Валеры взяла. две дуры без начальства.", .at = Point { 0.75f, 0.75f }, .join = true, .width = 0.3f, .tailAt = Point { 0.75f, 0.15f } });
    }
    co_await papik(Say { .text = "А я её в «норм» записал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.85f }, .width = 0.24f, .tailAt = Point { 0.3f, 1.05f } });

    // dusk by the clock on the bench, then the hood (its frames are the evening ones of both branches)
    page(Transition::FADE);
}

/// She stayed: the evening after her work, the office clothes, the shutter's padlock, the coveralls over the blouse, «Работа» off.
Scene<> garageEvening() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::hood::coop_evening, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "не смотри так. я с работы.", .at = Point { 0.36f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.22f, 0.3f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::hood::arrive_evening, .focus = { 0.5f, 0.45f } });
    sound("key_turn");
    co_await sfx("клац", Point { 0.14f, 0.78f });
    co_await irina(Say { .text = "десять минут — и я человек.", .at = Point { 0.16f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.3f, 0.32f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::coveralls_evening, .focus = { 0.4f, 0.45f } });
    screen(sc::phone("19:41", { { "Работа", "Входящий вызов" } }));
    screenCorners({ { 0.2204f, 0.8438f }, { 0.2747f, 0.8594f }, { 0.2130f, 0.9363f }, { 0.1447f, 0.9123f } });   // her phone lies in perspective
    sound("buzz");
    co_await sfx("вжжж", Point { 0.45f, 0.82f });
    co_await irina(Say { .text = "ага. щас.", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.35f, 0.25f } });
    panel({ .rect = { 0.5f, 0.56f, 0.5f, 0.44f }, .bg = img::hood::phone_off, .focus = { 0.5f, 0.5f } });
    screen(sc::phone("19:41", { { "Работа", "Входящий вызов" } }));
    co_await sfx("щёлк", Point { 0.8f, 0.78f });
    panel({ .rect = { 0, 0.56f, 0.5f, 0.44f }, .bg = img::hood::coveralls_evening, .focus = { 0.25f, 0.3f }, .zoom = 2.f });
    co_await papik(Say { .text = "ты ж не ушла.", .at = Point { 0.75f, 0.15f }, .tailAt = Point { 1.05f, 0.3f } });
    co_await irina(Say { .text = "я и не ушла. я выключила. это разное.", .at = Point { 0.25f, 0.75f }, .width = 0.4f, .tailAt = Point { 0.45f, 0.45f } });
}

/// The hood itself, the evening of both branches: sanding, tape, the paint.
Scene<> hoodPrep(const Ch7Result& ch7) {
    const bool kept = ch7.hood && std::holds_alternative<ch7::HoodPaint>(*ch7.hood);
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::hood_evening, .focus = { 0.5f, 0.45f } });
    if (ch7.irinaQuit) {
        co_await irina(Say { .text = "о. стемнело уже. бак высох — давай твой.", .at = Point { 0.84f, 0.1f }, .width = 0.26f, .tailAt = Point { 0.25f, 0.25f } });
    }
    co_await irina(Say { .text = "ну. здравствуй, позор.", .at = Point { 0.5f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.27f, 0.3f } });
    if (kept) {
        co_await irina(Say { .text = "«давай докрасим», сказал. я запомнила.", .at = Point { 0.13f, 0.85f }, .width = 0.24f, .tailAt = Point { 0.25f, 0.55f } });
    } else {
        co_await irina(Say { .text = "месяц, между прочим, не прошёл.", .at = Point { 0.13f, 0.85f }, .width = 0.24f, .tailAt = Point { 0.25f, 0.55f } });
    }
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::hood::hood_sanding, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "шкуришь, обезжириваешь. потом скотч.", .at = Point { 0.84f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.4f } });   // to her pointing arm on the left: to the right edge it was his (r10 yara reader, 2026-12-07)
    co_await papik(Say { .text = "ты сказала «потом».", .at = Point { 0.6f, 0.5f }, .tailAt = Point { 0.64f, 0.3f } });   // up into his black shirt, not out of the bottom
    co_await irina(Say { .text = "по делу можно.", .at = Point { 0.14f, 0.84f }, .tailAt = Point { -0.05f, 0.7f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.48f }, .bg = img::hood::hood_masking, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "скотч по краю. тяни и прижимай сразу.", .at = Point { 0.84f, 0.14f }, .width = 0.26f, .tailAt = Point { 1.05f, 0.3f } });
    co_await papik(Say { .text = "«потом поправлю» — потом не поправишь.", .at = Point { 0.5f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.5f, -0.05f } });
    // Yara's words from the paint shop (02_world/04_care/YaraShop.cpp); without the talk at the workshop he never went
    // there with her, and the line is his own (story/tests/SideCastDropTest.cpp)
    const bool yaraTaught = ch7.yaraMet();
    co_await irina(Say { .text = yaraTaught ? "…это тебя Яра так учит?" : "…сам дошёл? не верю.", .at = Point { 0.2f, 0.82f }, .width = 0.3f, .tailAt = Point { -0.05f, 0.7f } });
    panel({ .rect = { 0.6f, 0.48f, 0.4f, 0.52f }, .bg = img::hood::hood_evening, .focus = { 0.75f, 0.4f }, .zoom = 2.f });
    co_await papik(Say { .text = yaraTaught ? "Яра." : "сам.", .at = Point { 0.3f, 0.12f }, .tailAt = Point { 0.55f, 0.28f } });
    panel({ .rect = { 0, 0.48f, 0.6f, 0.52f }, .bg = img::hood::paint_pour, .focus = { 0.58f, 0.45f }, .zoom = 1.2f });
    co_await irina(Say { .text = "вишня. три месяца банка стояла.", .at = Point { 0.25f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.25f } });
    co_await papik(Say { .text = "не испортилась?", .at = Point { 0.21f, 0.48f }, .width = 0.26f, .tailAt = Point { -0.05f, 0.6f } });
    co_await irina(Say { .text = "краска не портится. портятся планы.", .at = Point { 0.2f, 0.85f }, .width = 0.36f, .tailAt = Point { 0.5f, 0.55f } });
}

/// The first coat: his hands, her commands («ближе к металлу» was Yara's in chapter 6; now it is the sister's).
Scene<> hoodSpray(const Ch7Result& ch7) {
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::hood::paint_pour, .focus = { 0.4f, 0.5f }, .zoom = 1.8f });
    co_await irina(Say { .text = "твой капот — ты и красишь.", .at = Point { 0.82f, 0.25f }, .width = 0.22f, .tailAt = Point { 0.55f, 0.4f } });
    co_await papik(Say { .text = "а ты?", .at = Point { 0.55f, 0.6f }, .tailAt = Point { 0.5f, 1.05f } });
    co_await irina(Say { .text = "а я командую.", .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.5f, 0.45f } });
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::hood::spraying, .focus = { 0.5f, 0.45f } });
    sound("airbrush");
    co_await sfx("пшшш", Point { 0.5f, 0.55f });
    co_await irina(Say { .text = "ближе. ты не стену красишь.", .at = Point { 0.15f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.25f } });
    co_await irina(Say { .text = "ровно. на краю не останавливайся.", .at = Point { 0.14f, 0.82f }, .join = true, .width = 0.22f, .tailAt = Point { 0.15f, 0.1f } });
}

/// A run on the edge: «потом подшкурю» — «сейчас. пока мокрое.» His «потом» caught in the paint.
Scene<> hoodRun(const Ch7Result& ch7) {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::hood::spraying, .focus = { 0.4f, 0.4f }, .zoom = 1.4f });
    if (ch7.visitedNika()) {
        co_await papik(Say { .text = "В Москве я так же: не останавливался. Два дня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.68f, 0.35f } });
    }
    co_await irina(Say { .text = "стоп.", .kind = BubbleKind::SHOUT, .at = Point { 0.12f, 0.7f }, .tailAt = Point { 0.22f, 0.4f } });
    panel({ .rect = { 0, 0.4f, 1, 0.32f }, .bg = img::hood::run_close, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "потёк.", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 1.05f, 0.05f } });
    co_await papik(Say { .text = "потом подшкурю.", .at = Point { 0.5f, 0.42f }, .tailAt = Point { 0.5f, 1.05f } });
    co_await irina(Say { .text = "сейчас. пока мокрое. «потом» — это когда засохло.", .at = Point { 0.15f, 0.8f }, .width = 0.26f, .tailAt = Point { -0.05f, 0.9f } });
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::hood::run_fix, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Как всё у меня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.25f }, .width = 0.22f, .tailAt = Point { 0.4f, 0.55f } });
}

/// The second coat: her hand over his on the gun, then she lets go and he rides on (the bike, when they were kids).
Scene<> hoodSecondCoat() {
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::guide_hands, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "второй. дай руку.", .at = Point { 0.84f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.68f, 0.3f } });
    co_await irina(Say { .text = "от плеча. не от кисти.", .at = Point { 0.84f, 0.6f }, .join = true, .width = 0.2f, .tailAt = Point { 0.84f, 0.12f } });
    co_await papik(Say { .text = "Так она меня на велике держала. За багажник.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.85f }, .width = 0.24f, .tailAt = Point { 0.35f, 0.6f } });
    panel({ .rect = { 0.45f, 0.56f, 0.55f, 0.44f }, .bg = img::hood::clear_coat, .focus = { 0.3f, 0.4f }, .zoom = 2.f });
    co_await irina(Say { .text = "отпускаю.", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.55f, 0.3f } });
    co_await papik(Say { .text = "погоди, не отпускай.", .at = Point { 0.72f, 0.5f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.55f } });
    panel({ .rect = { 0, 0.56f, 0.45f, 0.44f }, .bg = img::hood::clear_coat, .focus = { 0.3f, 0.35f }, .zoom = 2.1f });
    co_await irina(Say { .text = "уже отпустила. видишь — едет.", .at = Point { 0.3f, 0.8f }, .width = 0.36f, .tailAt = Point { 0.55f, 0.45f } });
}

/// The break between the coats: the big-sister talk, «я прыгнула, а ты?».
Scene<> hoodBreak(Ledger& L, const Ch7Result& ch7) {
    const bool heFirst = ch7.hood && std::holds_alternative<ch7::HoodMonth>(*ch7.hood);
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::hood::buckets_break, .focus = { 0.5f, 0.55f } });
    co_await irina(Say { .text = "пятнадцать минут. пусть схватится.", .at = Point { 0.45f, 0.14f }, .width = 0.24f, .tailAt = Point { 0.28f, 0.3f } });
    panel({ .rect = { 0, 0.4f, 1, 0.36f }, .bg = img::hood::irina_break_close, .focus = { 0.5f, 0.4f } });
    if (ch7.irinaQuit) {
        co_await irina(Say { .text = "я прыгнула.", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.62f, 0.32f } });
    } else {
        co_await irina(Say { .text = "я вот не прыгнула.", .at = Point { 0.8f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.62f, 0.32f } });
        co_await irina(Say { .text = "выключила телефон на три часа — и руки трясутся.", .at = Point { 0.82f, 0.5f }, .join = true, .width = 0.28f, .tailAt = Point { 0.8f, 0.14f } });
    }
    co_await irina(Say { .text = "а ты?", .at = Point { 0.84f, 0.86f }, .join = true, .tailAt = Point { 0.8f, 0.5f } });
    // the pause: he looks into the cup, no words
    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = img::hood::papik_break_close, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::hood::buckets_break, .focus = { 0.3f, 0.45f }, .zoom = 1.5f });
    if (ch7.visitedNika()) {
        co_await irina(Say { .text = "Барсук сказал, ты из Москвы в одной рубашке вернулся. и рожа другая.", .at = Point { 0.8f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.56f, 0.36f } });
        co_await papik(Say { .text = "Барсук много говорит.", .at = Point { 0.15f, 0.85f }, .tailAt = Point { 0.35f, 1.05f } });
    } else if (std::holds_alternative<ch7::VisitNotOffered>(ch7.visit)) {
        // Nika never asked him over («ладно, я поняла», 05_one_shirt/Nika.cpp): nobody sent him to Moscow
        co_await irina(Say { .text = "Барсук говорит, ты из дома не вылезаешь.", .at = Point { 0.8f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.56f, 0.36f } });
        co_await papik(Say { .text = "Барсук много говорит.", .at = Point { 0.15f, 0.85f }, .tailAt = Point { 0.35f, 1.05f } });
    } else {
        co_await irina(Say { .text = "мы с Барсуком тебя в Москву гнали. не поехал?", .at = Point { 0.8f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.56f, 0.36f } });
        co_await papik(Say { .text = "не смог.", .at = Point { 0.15f, 0.85f }, .tailAt = Point { 0.35f, 1.05f } });
    }
    panel({ .rect = { 0, 0.46f, 1, 0.54f }, .bg = img::hood::papik_break_close, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
    const AString jump = [&]() -> AString {
        if (ch7.visitedNika()) return "я съездил. это был прыжок";
        if (heFirst) return "я тебе сегодня сам написал. это мой прыжок";
        return "я сегодня из дома вышел. для меня это прыжок";
    }();
    auto answer = co_await choose<ch7::HoodAnswer>(L, {
        { .text = "«" + jump + "»", .pick = ch7::HoodJumped {} },
        { .text = "«не знаю пока, куда прыгать»", .pick = ch7::HoodNotYet {} },
    });
    if (std::holds_alternative<ch7::HoodJumped>(answer)) {
        co_await papik(Say { .text = jump + ".", .at = Point { 0.82f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.35f } });
    } else {
        co_await papik(Say { .text = "не знаю пока, куда прыгать.", .at = Point { 0.82f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.35f } });
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::irina_break_close, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    if (std::holds_alternative<ch7::HoodJumped>(answer)) {
        co_await irina(Say { .text = "засчитано.", .at = Point { 0.82f, 0.12f }, .tailAt = Point { 0.76f, 0.26f } });
        co_await irina(Say { .text = "маленький, но прыжок. я с маленького бака начала.", .at = Point { 0.8f, 0.7f }, .join = true, .width = 0.3f, .tailAt = Point { 0.82f, 0.12f } });
    } else {
        co_await irina(Say { .text = "нормально. я тоже не знала.", .at = Point { 0.82f, 0.12f }, .width = 0.26f, .tailAt = Point { 0.76f, 0.26f } });
        co_await irina(Say { .text = "знала только, где не хочу.", .at = Point { 0.8f, 0.7f }, .join = true, .width = 0.26f, .tailAt = Point { 0.82f, 0.12f } });
    }
    // how the jump looked from inside: the lift and the knee, or thirty-four drafts in her notes
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::buckets_break, .focus = { 0.3f, 0.5f }, .zoom = 1.5f });
    if (ch7.irinaQuit) {
        co_await irina(Say { .text = "я заявление в лифте писала. на коленке.", .at = Point { 0.82f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.32f } });
        co_await irina(Say { .text = "почерк как у первоклашки. начальник говорит: «подумай».", .at = Point { 0.82f, 0.5f }, .join = true, .width = 0.28f, .tailAt = Point { 0.82f, 0.14f } });
        co_await irina(Say { .text = "а я три года думала. хватит.", .at = Point { 0.8f, 0.85f }, .join = true, .width = 0.26f, .tailAt = Point { 0.82f, 0.5f } });
    } else {
        co_await irina(Say { .text = "а я его каждое утро пишу. заявление. в заметках.", .at = Point { 0.82f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.32f } });
        co_await irina(Say { .text = "тридцать четыре черновика. ни одного не отправила.", .at = Point { 0.82f, 0.55f }, .join = true, .width = 0.28f, .tailAt = Point { 0.82f, 0.14f } });
        co_await papik(Say { .text = "ир.", .at = Point { 0.1f, 0.88f }, .tailAt = Point { -0.05f, 0.75f } });
    }

    page();
    // the whole frame, both on their buckets: the zoomed crop cut her off and her lines stood on his shoulder with the tail
    // into the hood (r10 paw reader, 2026-12-07). Her chain goes between her and the hood: the ceiling, then the floor
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::buckets_break, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "главное — не «потом».", .at = Point { 0.47f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.3f } });
    co_await irina(Say { .text = "и маме позвони. она про тебя у меня спрашивает, а не у тебя.", .at = Point { 0.48f, 0.8f }, .join = true, .width = 0.3f, .tailAt = Point { 0.47f, 0.12f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::papik_break_close, .focus = { 0.55f, 0.45f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Она тоже три месяца тянула. Ради меня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.4f } });
}

/// Kuni's one message (the real Kuni's, asked 2026-12-05, her pick of three): she misses him while he is out of her world.
Scene<> hoodKuni() {
    page();
    const AString kuniSays = "скучаю. но ты там занят, весь такой маляр-хуяр. ладно, работай, черт с тобой";
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::hood::phone_bench, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    screen(sc::messenger("Kuni~", { { "Kuni~", kuniSays } }));
    screenCorners({ { 0.4597f, 0.2800f }, { 0.8035f, 0.5409f }, { 0.6439f, 0.7055f }, { 0.3158f, 0.3906f } });   // lying on the bench: read it landscape
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::hood::hands_type, .focus = { 0.5f, 0.45f } });
    screen(sc::messenger("Kuni~", { { "Kuni~", kuniSays } }));
    // she knows of her since the workshop, and «а эту свою… в телефоне…» on the call (02_irina/Irina.cpp): recognition, not news
    co_await irina(Say { .text = "это твоя? из телефона?", .at = Point { 0.84f, 0.1f }, .width = 0.24f, .tailAt = Point { 0.75f, 0.3f } });
    co_await papik(Say { .text = "она.", .at = Point { 0.6f, 0.45f }, .tailAt = Point { 0.45f, 1.05f } });
    co_await irina(Say { .text = "скучает.", .at = Point { 0.56f, 0.85f }, .tailAt = Point { 0.72f, 0.45f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::hood::hands_type, .focus = { 0.72f, 0.3f }, .zoom = 1.8f });
    co_await irina(Say { .text = "ты к ней тоже ходишь, как я сюда?", .at = Point { 0.3f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.55f, 0.3f } });
    co_await irina(Say { .text = "чтобы было куда?", .at = Point { 0.25f, 0.75f }, .join = true, .tailAt = Point { 0.3f, 0.15f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::hood::hands_type, .focus = { 0.4f, 0.55f }, .zoom = 1.4f });
    screen(sc::messenger("Kuni~", { { "Kuni~", kuniSays }, mine("скоро буду. руки в краске"), mine("[фото: капот, наполовину вишнёвый]") }));
    co_await papik(Say { .text = "Чтобы было куда. И к кому.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.85f }, .width = 0.24f, .tailAt = Point { 0.6f, 1.05f } });
}

/// The last coat, the reveal, the handprint, «в субботу?».
Scene<> hoodDone(const Ch7Result& ch7) {
    const bool kept = ch7.hood && std::holds_alternative<ch7::HoodPaint>(*ch7.hood);
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::hood::clear_coat, .focus = { 0.5f, 0.45f } });
    sound("airbrush");
    co_await sfx("пшшш", Point { 0.5f, 0.6f });
    co_await irina(Say { .text = "лак. последний слой.", .at = Point { 0.15f, 0.1f }, .tailAt = Point { 0.3f, 0.25f } });
    co_await irina(Say { .text = "дальше — всё.", .at = Point { 0.14f, 0.85f }, .join = true, .tailAt = Point { 0.15f, 0.1f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::hood::clear_coat, .focus = { 0.5f, 0.6f }, .zoom = 2.f, .ignoreValidationErrors = true });   // the last pass, no words

    // the peak: the page turns to the glossy hood
    page();
    panel({ .rect = { 0, 0, 1, 0.68f }, .bg = img::hood::reveal, .focus = { 0.5f, 0.5f }, .border = false, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0.5f, 0.68f, 0.5f, 0.32f }, .bg = img::hood::reveal, .focus = { 0.35f, 0.25f }, .zoom = 2.2f });
    co_await irina(Say { .text = "ну вот.", .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.55f, 0.35f } });
    panel({ .rect = { 0, 0.68f, 0.5f, 0.32f }, .bg = img::hood::reveal, .focus = { 0.65f, 0.25f }, .zoom = 2.2f });
    co_await papik(Say { .text = "ну вот.", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.45f, 0.35f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::hood::reveal, .focus = { 0.4f, 0.3f }, .zoom = 1.5f });
    co_await irina(Say { .text = "и суббот не будет.", .at = Point { 0.84f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.55f, 0.3f } });
    if (kept) {
        co_await papik(Say { .text = "будут. просто так. я ж сказал.", .at = Point { 0.15f, 0.8f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.4f } });
    } else {
        co_await papik(Say { .text = "будут. там машины ещё на три года.", .at = Point { 0.15f, 0.8f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.4f } });
    }
    panel({ .rect = { 0, 0.4f, 1, 0.36f }, .bg = img::hood::handprint, .focus = { 0.5f, 0.5f } });
    co_await sfx("хлоп", Point { 0.1f, 0.4f });   // beside his shoulder, off his face and off the print
    co_await irina(Say { .text = "это тебе. на память.", .at = Point { 0.86f, 0.16f }, .width = 0.2f, .tailAt = Point { 0.72f, 0.32f } });
    // his protest bottom left, under the print: the reader sees the hand first
    co_await papik(Say { .text = "ир! рубашка!", .kind = BubbleKind::SHOUT, .at = Point { 0.2f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.3f, 0.6f } });
    // her answer to his shout, her grin up close: in one panel «не отстирается» stood right of his shout and was read
    // before it (r10 paw reader, the author 2026-12-07)
    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = img::hood::handprint_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f });
    co_await irina(Say { .text = "не отстирается. носи.", .at = Point { 0.82f, 0.45f }, .width = 0.24f, .tailAt = Point { 0.64f, 0.6f } });   // on the empty wall right of her, the tail to her mouth: her slap and his shoulder are on the left

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::gun_wash, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "сутки не трогать. ни пальцем.", .at = Point { 0.52f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.36f, 0.28f } });
    co_await papik(Say { .text = "а если потрогаю?", .at = Point { 0.5f, 0.42f }, .tailAt = Point { 0.66f, 0.3f } });
    co_await irina(Say { .text = "будет на капоте твой отпечаток. как у тебя мой.", .at = Point { 0.16f, 0.7f }, .width = 0.26f, .tailAt = Point { 0.3f, 0.45f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::lock_up, .focus = { 0.68f, 0.5f } });
    sound("key_turn");
    co_await sfx("клац", Point { 0.55f, 0.75f });
    co_await irina(Say { .text = "маме фотку скинь. она про этот капот третий месяц спрашивает.", .at = Point { 0.82f, 0.13f }, .width = 0.3f, .tailAt = Point { 0.82f, 0.5f } });
    co_await irina(Say { .text = "в субботу?", .at = Point { 0.8f, 0.4f }, .join = true, .tailAt = Point { 0.82f, 0.13f } });
    co_await papik(Say { .text = "в субботу.", .at = Point { 0.17f, 0.64f }, .tailAt = Point { 0.6f, 0.3f } });   // clearly lower-left of «в субботу?»: the answer is read last

    // at home, the same night: the paint does not come off, and the photo goes to mum before «потом» can start
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::sink_hands, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Не отходит.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.15f }, .tailAt = Point { 0.35f, -0.05f } });
    co_await papik(Say { .text = "Ну и пусть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.82f }, .join = true, .tailAt = Point { 0.17f, 0.26f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::phone_night, .focus = { 0.45f, 0.4f }, .zoom = 1.2f });
    screen(sc::messenger("Мама", { mine("[фото: капот]"), mine("докрасили с Ирой") }));
    screenCorners({ { 0.2640f, 0.1983f }, { 0.4186f, 0.1490f }, { 0.5773f, 0.6106f }, { 0.4227f, 0.6887f } });
    co_await papik(Say { .text = "Сегодня. Не потом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.6f, 1.05f } });
    screen(sc::messenger("Мама", { mine("[фото: капот]"), mine("докрасили с Ирой"), { "Мама", "красота!!! сам-то когда приедешь?" } }));
    screenCorners({ { 0.2640f, 0.1983f }, { 0.4186f, 0.1490f }, { 0.5773f, 0.6106f }, { 0.4227f, 0.6887f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.15f });
}

Scene<> garage(Ledger& L, const Ch7Result& ch7) {
    music("daily");
    co_await garageMessage(ch7);
    co_await garageLeave(ch7);
    if (ch7.irinaQuit) co_await garageDay(ch7);
    else co_await garageEvening();
    co_await hoodPrep(ch7);
    co_await hoodSpray(ch7);
    co_await hoodRun(ch7);
    co_await hoodBreak(L, ch7);
    co_await hoodKuni();
    co_await hoodSecondCoat();
    co_await hoodDone(ch7);
}

// ---------------------------------------------------------------------------------------------------------------------
// No workshop: dinner at the parents'

/// What mum remembers of his ch8 «Родители» answer: the girl's name, or nothing.
AString mumAsksGirl(const Ledger& L, const Ch5Result& ch5) {
    if (toldMumHerName(L)) return "а Куни твоя как? имя странное, я до сих пор думаю.";
    return match(ch5.parents,
                 [](ch5::ParentsNika) -> AString { return "а Ника твоя как? хорошее имя."; },
                 [](ch5::ParentsMei) -> AString { return "а иностранка твоя как? Мэй?"; },
                 [](ch5::ParentsYara) -> AString { return "а Яра твоя как?"; },
                 [](ch5::ParentsDrop) -> AString { return "ты в тот раз трубку бросил. я не обиделась. почти. нашёл кого-нибудь?"; },
                 [](const auto&) -> AString { return "ну что, нашёл кого-нибудь?"; });
}

/// Is there a girl mum can ask a photo of.
bool mumKnowsAGirl(const Ledger& L, const Ch5Result& ch5) {
    if (toldMumHerName(L)) return true;
    return std::holds_alternative<ch5::ParentsNika>(ch5.parents) || std::holds_alternative<ch5::ParentsMei>(ch5.parents) ||
           std::holds_alternative<ch5::ParentsYara>(ch5.parents);
}

/// Wednesday after the noon at his desk: Irina's order, his «по—», and by day mum's call he picks up (in ch8 it was «мам, я занят. потом»).
Scene<> parentsMorning() {
    page();
    const auto& phone = img::chats::phone;
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = phone, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    screen(sc::messenger("Ира", { { "Ира", "сегодня ужин у родителей. в 19:00" }, { "Ира", "мама с утра котлеты лепит. и не «потом» :D" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.45f, 0.62f }, .zoom = 2.2f });
    co_await papik(Say { .text = "По—", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.15f }, .tailAt = Point { 0.6f, 0.4f } });
    panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.5f, 0.42f }, .zoom = 1.9f });
    screen(sc::messenger("Ира", { { "Ира", "мама с утра котлеты лепит. и не «потом» :D" }, mine("приду"), { "Ира", "кто ты и что сделал с моим братом :D" } }));

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::phone, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    screen(sc::phone("14:20", { { "Мама", "Входящий вызов" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    co_await papik(Say { .text = "Мама.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.2f }, .tailAt = Point { 0.3f, 0.5f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::phone, .focus = { 0.5f, 0.55f }, .zoom = 1.6f });
    co_await sfx("тык", Point { 0.8f, 0.85f });
    // a staircase down-left: he and the voice from the phone take turns
    co_await papik(Say { .text = "да, мам.", .at = Point { 0.84f, 0.1f }, .tailAt = Point { 1.05f, 0.25f } });
    co_await mom(Say { .text = "сынок? Ира сказала, ты придёшь… правда?", .at = Point { 0.62f, 0.32f }, .width = 0.26f, .tailAt = Point { 0.5f, 0.5f } });
    co_await papik(Say { .text = "правда.", .at = Point { 0.4f, 0.58f }, .tailAt = Point { 0.55f, 1.05f } });
    co_await mom(Say { .text = "ой. ну я тогда ещё салат.", .at = Point { 0.16f, 0.82f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.6f } });
}

/// The evening at their block: Irina in person, for the first time on this road.
Scene<> parentsArrive(const Ch7Result& ch7) {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::podezd, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "ну чё, живой?", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.75f, 0.3f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::hood::irina_look, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "похудел. по роже видно.", .at = Point { 0.84f, 0.14f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "я жру как обычно.", .at = Point { 0.16f, 0.2f }, .tailAt = Point { -0.05f, 0.4f } });
    co_await irina(Say { .text = "вот именно.", .at = Point { 0.16f, 0.82f }, .tailAt = Point { 0.45f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::podezd, .focus = { 0.7f, 0.42f }, .zoom = 1.6f });
    co_await irina(Say { .text = "сто лет тебя вживую не видела. только «потом» в телеге.", .at = Point { 0.3f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.35f } });
    if (ch7.visitedNika()) {
        co_await irina(Say { .text = "а он, оказывается, в Москву катается.", .at = Point { 0.28f, 0.78f }, .join = true, .width = 0.3f, .tailAt = Point { 0.3f, 0.15f } });
    }
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::irina_look, .focus = { 0.45f, 0.4f }, .zoom = 1.3f });
    co_await irina(Say { .text = "мама будет про работу. и про девушку. терпи.", .at = Point { 0.82f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.55f, 0.4f } });
    co_await papik(Say { .text = "а тебя?", .at = Point { 0.16f, 0.5f }, .tailAt = Point { -0.05f, 0.6f } });
    co_await irina(Say { .text = "а меня — «когда замуж». я привыкла.", .at = Point { 0.16f, 0.85f }, .width = 0.26f, .tailAt = Point { 0.45f, 0.6f } });
    sound("doorbell");
    co_await sfx("трр", Point { 0.45f, 0.9f });

    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::hall_slippers, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "проходите, проходите! вот тапочки.", .at = Point { 0.84f, 0.1f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.35f } });
    co_await papik(Say { .text = "привет, мам.", .at = Point { 0.25f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
    co_await mom(Say { .text = "ой, какой худой…", .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.95f, 0.7f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::hood::table, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "садитесь, остынет!", .at = Point { 0.5f, 0.1f }, .tailAt = Point { 0.2f, -0.05f } });
    co_await sfx("шшш", Point { 0.88f, 0.75f });   // dad's newspaper
}

/// The table: mum's questions, Irina's kick, Kuni's message under the table, «кем ты работаешь».
Scene<> parentsTable(Ledger& L, const Ch5Result& ch5) {
    page();
    panel({ .rect = { 0, 0, 1, 0.44f }, .bg = img::hood::table, .focus = { 0.35f, 0.3f }, .zoom = 1.5f });
    co_await mom(Say { .text = "ну как ты там?", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.6f, -0.05f } });
    panel({ .rect = { 0.5f, 0.44f, 0.5f, 0.56f }, .bg = img::hood::papik_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "нормально, мам.", .at = Point { 0.7f, 0.12f }, .tailAt = Point { 0.5f, 0.35f } });
    co_await mom(Say { .text = mumAsksGirl(L, ch5), .at = Point { 0.72f, 0.8f }, .width = 0.42f, .tailAt = Point { 1.05f, 0.7f } });
    panel({ .rect = { 0, 0.44f, 0.5f, 0.56f }, .bg = img::hood::irina_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "мам…", .at = Point { 0.25f, 0.85f }, .tailAt = Point { 1.05f, 0.7f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.42f }, .bg = img::hood::kick, .focus = { 0.5f, 0.5f } });
    co_await sfx("тык", Point { 0.5f, 0.6f });
    panel({ .rect = { 0, 0, 0.5f, 0.42f }, .bg = img::hood::irina_table, .focus = { 0.5f, 0.42f }, .zoom = 1.4f });
    co_await irina(Say { .text = "скажи уже что-нибудь.", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.82f }, .width = 0.4f, .tailAt = Point { 0.45f, 0.55f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::hood::phone_lap, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    // the real Kuni's line (ask_plot_coauthor_kuni, 2026-12-05, her pick of three): on his phone, under the table
    screen(sc::messenger("Kuni~", { { "Kuni~", "маме скажи что у тебя есть куни. шучу-шучу... или нет?" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.15f });

    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::hood::papik_table, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Только не сейчас.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.8f, 0.5f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::hood::irina_table, .focus = { 0.5f, 0.4f } });
    co_await irina(Say { .text = "кто там? покраснел весь.", .at = Point { 0.84f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.74f, 0.42f } });
    co_await papik(Say { .text = "по работе.", .at = Point { 0.16f, 0.15f }, .tailAt = Point { -0.05f, 0.3f } });
    co_await mom(Say { .text = "а работаешь-то ты кем, скажи наконец?", .at = Point { 0.2f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.3f, -0.05f } });
    auto work = co_await choose<ch7::MumWork>(L, {
        { .text = "«программист. делаю одну программу. она разговаривает»", .pick = ch7::MumWorkTold {} },
        { .text = "«потом расскажу, мам»", .pick = ch7::MumWorkLater {} },
    });

    page();
    if (std::holds_alternative<ch7::MumWorkTold>(work)) {
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::hood::papik_table, .focus = { 0.62f, 0.42f }, .zoom = 1.2f });   // his face left of centre: at focus 0.5 the first cloud lay on his eye and the tail was hidden under the second (reader, 2026-12-05)
        co_await papik(Say { .text = "программист. делаю одну программу.", .at = Point { 0.84f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.68f, 0.45f } });
        co_await papik(Say { .text = "она… разговаривает.", .at = Point { 0.84f, 0.5f }, .join = true, .tailAt = Point { 0.84f, 0.12f } });
        co_await mom(Say { .text = "как Алиса?", .at = Point { 0.16f, 0.52f }, .tailAt = Point { -0.05f, 0.3f } });
        co_await papik(Say { .text = "…лучше.", .at = Point { 0.16f, 0.86f }, .tailAt = Point { 0.45f, 0.6f } });
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::hood::dad_hands, .focus = { 0.5f, 0.45f } });
        co_await dad(Say { .text = "сам написал?", .at = Point { 0.5f, 0.1f }, .tailAt = Point { 0.5f, -0.05f } });
        co_await papik(Say { .text = "сам.", .at = Point { 0.14f, 0.35f }, .tailAt = Point { -0.05f, 0.4f } });
        co_await dad(Say { .text = "…молодец.", .at = Point { 0.14f, 0.8f }, .tailAt = Point { 0.4f, 0.55f } });
    } else {
        // on him, not on Irina: her frame was on the two pages before
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::hood::papik_table, .focus = { 0.62f, 0.42f }, .zoom = 1.2f });   // his face left of centre: at focus 0.5 the first cloud lay on his eye and the tail was hidden under the second (reader, 2026-12-05)
        co_await papik(Say { .text = "потом расскажу, мам.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.68f, 0.45f } });
        co_await irina(Say { .text = "опять «потом».", .at = Point { 0.16f, 0.45f }, .tailAt = Point { -0.05f, 0.5f } });
        co_await mom(Say { .text = "ну потом так потом…", .at = Point { 0.16f, 0.84f }, .tailAt = Point { -0.05f, 0.9f } });
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::hood::dad_hands, .focus = { 0.5f, 0.45f } });
        co_await sfx("шшш", Point { 0.75f, 0.2f });
        co_await dad(Say { .text = "отстань от него, мать.", .at = Point { 0.3f, 0.12f }, .tailAt = Point { 0.5f, -0.05f } });
    }
}

/// Dad asks about the car: the hood they never did, said out loud in person.
Scene<> parentsHood() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::hood::dad_hands, .focus = { 0.5f, 0.35f }, .zoom = 1.4f });
    co_await dad(Say { .text = "а машина твоя как? капот хоть докрасил?", .at = Point { 0.5f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.5f, -0.05f } });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::hood::irina_table, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "капот сам себя не покрасит.", .at = Point { 0.84f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "пот—", .at = Point { 0.16f, 0.2f }, .tailAt = Point { -0.05f, 0.3f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::hood::papik_table, .focus = { 0.5f, 0.42f }, .zoom = 1.6f, .ignoreValidationErrors = true });   // the word stuck: a silent frame
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::hood::papik_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "…в субботу.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.6f, 0.35f } });
    co_await papik(Say { .text = "давай в субботу.", .at = Point { 0.84f, 0.82f }, .join = true, .tailAt = Point { 0.84f, 0.12f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::hood::irina_surprised, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "…серьёзно?", .at = Point { 0.84f, 0.15f }, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "серьёзно.", .at = Point { 0.16f, 0.8f }, .tailAt = Point { -0.05f, 0.7f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::hood::table, .focus = { 0.5f, 0.3f }, .zoom = 1.3f });
    co_await mom(Say { .text = "ну наконец-то. а то у Иры в мастерской место занимает.", .at = Point { 0.5f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.2f, -0.05f } });
}

/// Mum's album: the boy with the model, and her «он у меня всё откладывает — а потом делает».
Scene<> parentsAlbum() {
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::album_hands, .focus = { 0.5f, 0.5f } });
    co_await mom(Say { .text = "вот, смотри. ты с моделькой. неделю клеил, не спал.", .at = Point { 0.84f, 0.12f }, .width = 0.26f, .tailAt = Point { 1.05f, 0.3f } });
    co_await irina(Say { .text = "а капот бросил.", .at = Point { 0.16f, 0.15f }, .tailAt = Point { -0.05f, 0.3f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::hood::album_hands, .focus = { 0.6f, 0.6f }, .zoom = 1.8f });
    co_await mom(Say { .text = "не бросил. отложил.", .at = Point { 0.84f, 0.15f }, .width = 0.22f, .tailAt = Point { 1.05f, 0.05f } });
    co_await mom(Say { .text = "он у меня всё откладывает — а потом делает.", .at = Point { 0.82f, 0.8f }, .join = true, .width = 0.26f, .tailAt = Point { 0.84f, 0.15f } });
    co_await papik(Say { .text = "Она в меня верит больше, чем я.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.88f }, .width = 0.24f, .tailAt = Point { 0.3f, 1.05f } });
}

/// His old room: the model car dad gave him, painted all but the hood.
Scene<> parentsRoom() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::hood::old_room, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "сходи к себе, там коробка твоя. забери наконец!", .at = Point { 0.84f, 0.1f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.3f } });
    co_await irina(Say { .text = "помнишь? папа на десять лет подарил.", .at = Point { 0.16f, 0.14f }, .width = 0.24f, .tailAt = Point { 0.35f, 0.35f } });
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::hood::model_close, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "капот так и не покрасил.", .at = Point { 0.84f, 0.15f }, .width = 0.22f, .tailAt = Point { 1.05f, -0.05f } });
    co_await irina(Say { .text = "двадцать лет «потом».", .at = Point { 0.16f, 0.82f }, .tailAt = Point { -0.05f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::old_room, .focus = { 0.62f, 0.4f }, .zoom = 1.6f });
    co_await irina(Say { .text = "забирай. в субботу и его докрасим.", .at = Point { 0.84f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.85f, 0.35f } });
    co_await irina(Say { .text = "маленький капот, большой капот.", .at = Point { 0.84f, 0.85f }, .join = true, .width = 0.24f, .tailAt = Point { 0.84f, 0.12f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::model_close, .focus = { 0.45f, 0.5f }, .zoom = 1.3f });
    co_await papik(Say { .text = "краска засохла.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 1.05f, -0.05f } });
    co_await irina(Say { .text = "краска не портится. портятся планы.", .at = Point { 0.2f, 0.85f }, .width = 0.3f, .tailAt = Point { -0.05f, 0.95f } });
}

/// The dishes: the sister's own «норм», answered.
Scene<> parentsDishes() {
    page();
    panel({ .rect = { 0, 0, 1, 0.52f }, .bg = img::hood::sink_dishes, .focus = { 0.5f, 0.45f } });
    sound("dishes");
    co_await irina(Say { .text = "я заявление писала. два раза. и стёрла.", .at = Point { 0.84f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.35f, 0.3f } });
    co_await papik(Say { .text = "почему?", .at = Point { 0.84f, 0.85f }, .tailAt = Point { 0.65f, 0.6f } });
    co_await irina(Say { .text = "ипотека. и страшно.", .at = Point { 0.14f, 0.85f }, .tailAt = Point { 0.3f, 0.5f } });
    panel({ .rect = { 0, 0.52f, 1, 0.48f }, .bg = img::hood::sink_dishes, .focus = { 0.32f, 0.35f }, .zoom = 1.55f });
    co_await irina(Say { .text = "отчёты по субботам. ну в целом норм.", .at = Point { 0.84f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.45f, 0.35f } });
    co_await papik(Say { .text = "это не норм, Ир.", .at = Point { 0.16f, 0.82f }, .tailAt = Point { -0.05f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::hood::sink_dishes, .focus = { 0.38f, 0.35f }, .zoom = 2.f });
    co_await irina(Say { .text = "…знаю.", .at = Point { 0.84f, 0.15f }, .tailAt = Point { 0.55f, 0.35f } });
    co_await irina(Say { .text = "поэтому капот. хоть что-то моё по субботам.", .at = Point { 0.84f, 0.75f }, .join = true, .width = 0.24f, .tailAt = Point { 0.84f, 0.15f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::hood::sink_dishes, .focus = { 0.65f, 0.35f }, .zoom = 1.7f });
    co_await papik(Say { .text = "А я ни разу не пришёл.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.4f, 0.35f } });
}

/// The balcony with dad: few words, hands on the rail; mum holds the phone in the evenings and does not call.
Scene<> parentsBalcony() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::hood::balcony_dad, .focus = { 0.5f, 0.5f } });
    co_await dad(Say { .text = "не курю. постоять.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.72f, 0.35f } });
    co_await dad(Say { .text = "мать вечером телефон в руке держит.", .at = Point { 0.82f, 0.82f }, .join = true, .width = 0.26f, .tailAt = Point { 0.84f, 0.12f } });
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::hood::balcony_dad, .focus = { 0.72f, 0.55f }, .zoom = 1.8f });
    co_await dad(Say { .text = "не звонит. боится — ты занят.", .at = Point { 0.25f, 0.2f }, .width = 0.3f, .tailAt = Point { -0.05f, 0.3f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::hood::balcony_dad, .focus = { 0.35f, 0.45f }, .zoom = 1.8f });
    co_await papik(Say { .text = "я правда был занят.", .at = Point { 0.84f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.35f } });
    co_await dad(Say { .text = "знаю. я тоже был. двадцать лет.", .at = Point { 0.16f, 0.82f }, .width = 0.26f, .tailAt = Point { -0.05f, 0.7f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::hood::balcony_dad, .focus = { 0.5f, 0.55f }, .zoom = 1.3f });
    co_await dad(Say { .text = "позвони ей. сам. ей это… ну, ты понял.", .at = Point { 0.84f, 0.12f }, .width = 0.26f, .tailAt = Point { 0.75f, 0.35f } });
    co_await sfx("хлоп", Point { 0.66f, 0.55f });   // his hand on the son's shoulder: at the dad's side, off the son's chest
    co_await papik(Say { .text = "понял.", .at = Point { 0.16f, 0.82f }, .tailAt = Point { 0.3f, 0.6f } });
}

/// The door: mum's cutlets and «фотку пришли» (the selfie of 🪂 Ника answers it), Irina's «в субботу», his message to mum.
Scene<> parentsLeave(const Ledger& L, const Ch5Result& ch5) {
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::door_container, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "вот, котлеты. в морозилку.", .at = Point { 0.84f, 0.1f }, .width = 0.22f, .tailAt = Point { 1.05f, 0.35f } });
    co_await mom(Say { .text = "и звони хоть. не «потом».", .at = Point { 0.84f, 0.82f }, .join = true, .width = 0.22f, .tailAt = Point { 0.84f, 0.1f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::hood::door_container, .focus = { 0.75f, 0.5f }, .zoom = 1.8f });
    co_await papik(Say { .text = "позвоню.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.3f, -0.05f } });
    co_await mom(Say { .text = mumKnowsAGirl(L, ch5) ? "и фотку пришли! хоть посмотрю на неё." : "и фотку пришли! хоть свою.", .at = Point { 0.3f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.75f, -0.05f } });

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::hood::street_night, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "в субботу в одиннадцать. в мастерской.", .at = Point { 0.84f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.75f, 0.3f } });
    co_await irina(Say { .text = "и не «потом».", .at = Point { 0.84f, 0.82f }, .join = true, .tailAt = Point { 0.84f, 0.12f } });
    co_await papik(Say { .text = "не потом.", .at = Point { 0.16f, 0.82f }, .tailAt = Point { 0.25f, 0.4f } });
    // at home, the same night: he writes to mum first
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::hood::home_desk, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    screen(sc::messenger("Мама", { mine("доехал. спасибо за котлеты"), { "Мама", "))) звони" } }));
    screenCorners({ { 0.2796f, 0.2248f }, { 0.4235f, 0.1466f }, { 0.5798f, 0.5986f }, { 0.4276f, 0.6827f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.15f, 0.2f });
}

Scene<> parents(Ledger& L, const Ch5Result& ch5, const Ch7Result& ch7) {
    music("daily");
    co_await parentsMorning();
    co_await parentsArrive(ch7);
    music("tender_fire");
    co_await parentsTable(L, ch5);
    co_await parentsHood();
    co_await parentsAlbum();
    co_await parentsRoom();
    co_await parentsDishes();
    co_await parentsBalcony();
    co_await parentsLeave(L, ch5);
}

}   // namespace

Scene<> chapterHood(Ledger& L, const Ch4Result& ch4, const Ch5Result& ch5, const Ch7Result& ch7) {
    co_await chapter({ .title = "Глава 13. Капот" });
    if (ch4.workshop()) co_await garage(L, ch7);
    else co_await parents(L, ch5, ch7);
}

}   // namespace story

namespace {

story::Ch4Result workshopDay() { return story::Ch4Result { .airbrush = story::ch4::AirbrushGo {} }; }
/// A default Ch4Result is the workshop (AirbrushGo is the variant's first): the no-workshop route says so.
story::Ch4Result homeDay() { return story::Ch4Result { .airbrush = story::ch4::AirbrushStay {} }; }

}   // namespace

/// No workshop, nobody named to mum: the dinner (`--choices 0` tells her the job).
KN_SANDBOX(hood) {
    story::Ledger L;
    co_await story::chapterHood(L, homeDay(), story::Ch5Result {}, story::Ch7Result {});
}

/// No workshop, he named Kuni to mum in ch8 and went to Moscow.
KN_SANDBOX(hood_parents_kuni) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI);
    co_await story::chapterHood(L, homeDay(), story::Ch5Result { .parents = story::ch5::ParentsKuni {} },
                                story::Ch7Result { .visit = story::ch7::VisitGo {} });
}

/// The workshop, she quit, «давай докрасим» on her call, back from Moscow, Yara rented Valera's garage: by day.
KN_SANDBOX(hood_quit) {
    story::Ledger L;
    co_await story::chapterHood(L, workshopDay(), story::Ch5Result {},
                                story::Ch7Result { .irinaQuit = true, .hood = story::ch7::Hood { story::ch7::HoodPaint {} },
                                                   .yara = story::ch7::YaraCalled { .garageRented = true }, .visit = story::ch7::VisitGo {} });
}

/// The workshop, she stayed, «ещё месяц» on her call (he writes first), no Moscow: the evening after her work.
KN_SANDBOX(hood_stay) {
    story::Ledger L;
    co_await story::chapterHood(L, workshopDay(), story::Ch5Result {},
                                story::Ch7Result { .hood = story::ch7::Hood { story::ch7::HoodMonth {} } });
}
