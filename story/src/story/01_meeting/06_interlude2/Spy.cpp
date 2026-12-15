// II.5 «Он и Ника»: she walks past the study; he is awake, his face in the phone light, he LAUGHS, quietly, into a fist.
// Without Nika (ch3: none) he watches Izya and doesn't laugh: shorter, no choice. ⭐ «Подсмотреть» / tea / grey.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/Achievements.h"
#include "story/01_meeting/06_interlude2/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

namespace {

/// SpyGrey: she knocks and recites the formula, he says no, that's all. No tray and no uniform: she came as she was,
/// in his shirt, with nothing in her hands (the author, 2026-11-25: «откуда у Куни уже чай и форма?»).
Scene<> knock() {
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::interlude2::knock_door, .focus = { 0.35f, 0.45f }, .zoom = 1.2f });
    sound("door");
    co_await sfx("тук-тук", Point { 0.42f, 0.1f });   // high on the open door leaf, off her face
    co_await kuni(Say { .text = "Господину что-нибудь нужно?", .at = Point { 0.53f, 0.6f }, .width = 0.24f, .tailAt = Point { 0.32f, 0.3f } });   // on the back wall between them, under the knock
    panel({ .rect = { 0, 0.45f, 1, 0.3f }, .bg = img::interlude2::knock_door, .focus = { 0.8f, 0.4f }, .zoom = 1.8f });
    co_await papik(Say { .text = "не, всё ок", .at = Point { 0.225f, 0.45f }, .width = 0.2f, .tailAt = Point { 0.4125f, 0.5f } });
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::interlude2::hall_tail_gloom, .focus = { 0.6f, 0.5f }, .zoom = 1.4f });
    sound("door_close");
    co_await sfx("клац", Point { 0.82f, 0.35f });   // the study door at the right edge
}

/// One of her sugar choices: `text` puts a spoon in, «(не насыпать)» doesn't.
ChoiceAwaiter<bool> spoonChoice(AStringView text) {
    return choice<bool>({
        { .text = AString(text), .pick = true },
        { .text = "(не насыпать)", .pick = false },
    });
}

/// SpyTea: the tea she makes herself in the night kitchen, step by step (the author, 2026-11-25). Right is his own way,
/// two spoons and not stirred («чай: две ложки, НЕ размешивать»): «спасибо, Кунь <3»; anything else gets a dry «спасибо.».
Scene<> makeTea(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::interlude2::kitchen_kettle, .focus = { 0.5f, 0.5f } });
    co_await interact(gesture::Tap { .zone = { 0.66f, 0.42f, 0.17f, 0.32f }, .sound = "kettle_click" }, "включить чайник", "Включите чайник");
    co_await sfx("щёлк", Point { 0.825f, 0.35f });   // under the switch, small: a click, not a bang
    // it doesn't boil at once: the light on, then her waiting, a long panel
    panel({ .rect = { 0.65f, 0.45f, 0.35f, 0.55f }, .bg = img::interlude2::kettle_close, .focus = { 0.62f, 0.55f } });
    co_await beat();
    panel({ .rect = { 0, 0.45f, 0.65f, 0.55f }, .bg = img::interlude2::kettle_wait, .focus = { 0.45f, 0.45f } });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::interlude2::kettle_boil, .focus = { 0.5f, 0.45f } });
    sound("kettle_boil");
    co_await sfx("шшш", Point { 0.72f, 0.15f });   // the steam over the kettle
    co_await sfx("щёлк", Point { 0.7322f, 0.7f });   // the switch snaps off, under it
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::interlude2::tea_pour, .focus = { 0.5f, 0.5f } });
    co_await interact(gesture::Drag { .zone = { 0.47f, 0.2f, 0.28f, 0.4f }, .along = { -0.08f, 0.12f },
                                      .frames = { img::interlude2::tea_pour_mid, img::interlude2::tea_pour_full }, .sound = "tea_pour" },
                      "налить чай", "Налейте чай");

    page();
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::interlude2::tea_sugar_bowl, .focus = { 0.5f, 0.5f } });
    co_await beat();
    meeting::interlude2::Cup cup;
    // each spoon a narrow panel of its own, right to left across the second row: quick, like the hand
    static constexpr std::array SPOON_CHOICES = { "(насыпать сахар)", "(насыпать вторую ложку сахара)", "(насыпать третью ложку сахара)" };
    static constexpr std::array SPOON_SOUNDS = { "sugar_pour_1", "sugar_pour_2", "sugar_pour_3" };
    static constexpr std::array SPOON_ZOOMS = { 1.4f, 1.7f, 2.0f };
    constexpr float SPOON_W = 1.f / std::size(SPOON_CHOICES);
    for (size_t i = 0; i < std::size(SPOON_CHOICES); ++i) {
        if (!co_await spoonChoice(SPOON_CHOICES[i])) break;
        cup.spoons = int(i) + 1;
        panel({ .rect = { 1 - SPOON_W * float(i + 1), 0.35f, SPOON_W, 0.3f }, .bg = img::interlude2::tea_sugar, .focus = { 0.4f, 0.45f }, .zoom = SPOON_ZOOMS[i] });
        sound(SPOON_SOUNDS[i]);
        co_await sfx("шурх", Point { 0.5f, 0.85f });
    }
    if (cup.spoons < int(std::size(SPOON_CHOICES))) {
        // the rest of the row: the cup as it is now
        panel({ .rect = { 0, 0.35f, 1 - SPOON_W * float(cup.spoons), 0.3f }, .bg = img::interlude2::tea_sugar_bowl, .focus = { 0.25f, 0.5f }, .zoom = 1.5f });
        co_await beat();
    }
    if (cup.spoons > 0) {
        cup.stirred = co_await choice<bool>({
            { .text = "(размешать сахар)", .pick = true },
            { .text = "(не размешивать)", .pick = false },
        });
    }
    const bool carryHere = !cup.stirred;   // the third row is free: she carries it right here
    if (cup.stirred) {
        panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::interlude2::tea_stir_k, .focus = { 0.5f, 0.5f } });
        co_await interact(gesture::Stir { .zone = { 0.27f, 0.38f, 0.42f, 0.3f }, .turns = 3,
                                          .frames = { img::interlude2::tea_stir_k_n, img::interlude2::tea_stir_k_e, img::interlude2::tea_stir_k_w },
                                          .sound = { "spoon_clink_1", "spoon_clink_2", "spoon_clink_3", "spoon_clink_4", "spoon_clink_5" } },
                          "размешать сахар", "Размешайте сахар");
        sound("spoon_done");
        page();
        panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::interlude2::tea_carry, .focus = { 0.6f, 0.45f }, .zoom = 1.2f });
        co_await beat();
    } else {
        panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::interlude2::tea_carry, .focus = { 0.6f, 0.45f }, .zoom = 1.2f });
        co_await beat();
        page();
    }
    const float top = carryHere ? 0 : 0.3f;
    panel({ .rect = { 0, top, 1, 0.75f - top }, .bg = img::interlude2::tea_left, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Под локоть. Не глядя в экран.", Point { 0.85f, 0.1f }, 0.3f);
    const auto tea = cup.tea();
    co_await match(tea,
        [&](meeting::interlude2::TeaRight) -> Scene<> {
            co_await papik(Say { .text = "спасибо, Кунь <3", .at = Point { 0.75f, 0.4f }, .width = 0.28f, .tailAt = Point { 1.05f, 0.7f } });   // he is off the frame on the right: his arm comes in from there
            L.apply(tea);
            achievement(achievements::HIS_TEA);
            panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::interlude2::hall_tail, .focus = { 0.6f, 0.45f }, .zoom = 1.3f });
            co_await narrate("Она не отвечает. Но уши, в темноте коридора, тёплые.", Point { 0.2f, 0.5f }, 0.35f);
        },
        [&](meeting::interlude2::TeaWrong) -> Scene<> {
            co_await papik(Say { .text = "спасибо.", .at = Point { 0.78f, 0.4f }, .width = 0.18f, .tailAt = Point { 1.05f, 0.7f } });
            L.apply(tea);
            panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::interlude2::hall_tail_gloom, .focus = { 0.6f, 0.5f }, .zoom = 1.4f, .ignoreValidationErrors = true });
            co_await beat();
        });
}

}   // namespace

Scene<meeting::interlude2::Spy> inv2Spy(Ledger& L, const meeting::chats::Result& ch3) {
    music("night_kuni");
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::interlude2::hall_tail, .focus = { 0.5f, 0.5f } });
    // co_await narrate("За дверью кабинета свет. Он не спит.", Point { 0.8716f, 0.146f });
    if (ch3.noNika()) {
        co_await narrate("Он смотрит Изю. На лице синий свет экрана. Не смеётся.");
        co_await kuni(Say { .text = "Не смеётся. Просто смотрит. Один.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.55f }, .tailAt = Point { 0.7347f, 0.4f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude2::hall_tail_gloom, .focus = { 0.5f, 0.7f }, .zoom = 1.8f });
        // co_await narrate("Она стоит в коридоре. Хвост вниз. Но не входит.");
        meeting::interlude2::Spy s = meeting::interlude2::SpyNotThere {};
        L.apply(s);
        co_return s;
    }
    co_await narrate("Он смеётся. Тихо. В кулак.", Point { 0.58f, 0.26f });   // left and lower: side by side the two boxes read as one (w28b2 p. 114)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude2::hall_tail_gloom, .focus = { 0.5f, 0.7f }, .zoom = 1.8f });   // gloom over her on «Хвост вниз» (full-w8 leftovers)
    co_await kuni(Say { .text = "Со мной ржал громче. А с ней — иначе.", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.5f }, .tailAt = Point { 0.725f, 0.275f } });   // left: the English cloud lay on the gloom scribbles at her leg (w17 b)   // by her at the right edge, under the caption

    auto spy = co_await pick<meeting::interlude2::Spy>(L, {
        { .text = "(постучать) «Господину что-нибудь нужно?»", .pick = meeting::interlude2::SpyGrey {} },
        { .text = "(подойти и подсмотреть через плечо)", .pick = meeting::interlude2::SpySaw {} },
        { .text = "(пойти на кухню, поставить чайник)", .pick = meeting::interlude2::SpyTea {} },
    });

    page();
    if (std::holds_alternative<meeting::interlude2::SpySaw>(spy)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::interlude2::over_shoulder, .focus = { 0.5f, 0.5f } });
        screen(sc::chat("02:14", { { "nika_msk", "ахаха ты дебил" }, { "Вы", "сама такая" } }));
        // co_await narrate("Через его плечо. Она тихая, он не замечает.", Point { 0.8699f, 0.146f });
        // co_await narrate("«ахаха ты дебил». Его ответ: «сама такая».");
        co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude2::hall_tail, .focus = { 0.5f, 0.7f }, .zoom = 1.5f });
        co_await kuni(Say { .text = "Он так со мной разговаривает. То есть… так же.", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.175f }, .tailAt = Point { 0.8f, 0.1375f } });
        co_await narrate("Она уходит. Босиком по мрамору, неслышно. Он не оборачивается.", Point { 0.175f, 0.6892f });   // its top under the thought's: on the border it sat higher and was read first (layout pass 1)
    } else if (std::holds_alternative<meeting::interlude2::SpyTea>(spy)) {
        co_await makeTea(L);
    } else {
        co_await knock();
    }
    co_return spy;
}

}   // namespace story

KN_SANDBOX(inv2_spy) {
    story::Ledger L;
    co_await story::inv2Spy(L, story::meeting::chats::Result { .nika = story::meeting::chats::NikaStarted {} });
}
