// 5.0 «Утро» (chapter 5 «Мастерская»): a typical Saturday morning, Kuni asks if he is going to the airbrush circle. He goes
// (the chapter as it was: the workshop, Irina, Yara, the bumps) or stays home, and then the airbrush is gone from the
// story: no workshop, no paint shop, no Irina's car, no ch7 hood and no Yara at all (story/tests/AirbrushTest.cpp).
// Kuni's question is the author's; her other lines are the real Kuni's (ask_plot_coauthor_kuni, 2026-11-23), cut to the
// balloons. Irina's messages are hers: dry, «:D».
#include "Scenes.h"
#include "../ch2/Common.h"
#include "Screens.h"
#include "story/images/Ch3.h"
#include "story/images/Ch4.h"

using namespace kn;
using namespace std::chrono_literals;
namespace sc = story::screens::ch4;

namespace story {

Scene<ch4::Airbrush> ch4Morning(Ledger& L) {
    music("daily");
    page(Transition::FADE);   // the next morning
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::ch3::breakfast, .focus = { 0.6f, 0.45f } });
    // co_await narrate("Суббота. Утро как утро: тосты, чай.", Point { 0.35f, 0.2f }, 0.28f);   // on the window left of her
    co_await kuni(Say { .text = "ну чё, идёшь на аэрографию? тебе собираться пора", .at = Point { 0.275f, 0.65f }, .width = 0.28f, .tailAt = Point { 0.55f, 0.35f } });   // under the caption, not right of it
    panel({ .rect = { 0, 0.38f, 1, 0.3f }, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.35f } });
    co_await narrate("Он смотрит в чай. Вчера он сам сказал «завтра».", Point { 0.83f, 0.3f }, 0.28f);

    auto airbrush = co_await pick<ch4::Airbrush>(L, {
        // the biggest fork of the game, said on the buttons: home cuts the workshop, Yara and her ending out (reports/choices_audit.md #27)
        { .text = "«да, собираемся, выходим»", .pick = ch4::AirbrushGo {}, },
        { .text = "«да нее, дома остаёмся»", .pick = ch4::AirbrushStay {}, },
    });
    // his pick said out loud, in his frame, left of and under the caption
    const bool go = std::holds_alternative<ch4::AirbrushGo>(airbrush);
    co_await papik(Say { .text = go ? "Да, собираемся, выходим." : "Да нее, дома остаёмся.", .at = Point { 0.18f, 0.6f }, .width = 0.26f, .tailAt = Point { 0.42f, 0.38f } });

    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::ch3::breakfast, .focus = { 0.64f, 0.35f }, .zoom = 1.8f });
    if (!go) {
        co_await kuni(Say { .text = "ха, так и знала. ну сиди, ленивая жопа.", .at = Point { 0.2f, 0.45f }, .width = 0.28f, .tailAt = Point { 0.45f, 0.35f } });
        co_return airbrush;
    }
    co_await kuni(Say { .text = "о, чудо! шевели булками, а то Ира опять напишет, что ты всё просрёшь", .at = Point { 0.2f, 0.45f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.35f } });
    co_return co_await ch4Door(L);
}

/// 6.0б «Сборы»: «да, собираемся, выходим» said, and at the front door he wants to stay home more than anything. Not
/// told in pictures: played. «лень» stands between him and the door (a clicker, kn::clicker), and the player either
/// beats him down within a minute, spending most of Papik's strength for the game (ch4::LazinessBeaten, story::Energy),
/// or presses «…а, ну его» (or is too slow: he swings, smash, black) and the day is at home after all (ch4::LazinessWon,
/// AirbrushStay). Author 2026-11-24.
/// Kuni's lines are the real Kuni's (ask_plot_coauthor_kuni, 2026-11-24).
Scene<ch4::Airbrush> ch4Door(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::clicker_hall, .focus = { 0.4f, 0.5f } });
    co_await narrate("Прихожая. Кроссовки уже на нём.", Point { 0.5f, 0.07f }, 0.4f);
    // his thoughts in the empty middle of the hall, where «лень» will stand; each lower and left of the one before
    co_await papik(Say { .text = "Надо. Сам же хотел.", .kind = BubbleKind::THOUGHT, .at = Point { 0.43f, 0.27f }, .width = 0.22f, .tailAt = Point { 0.22f, 0.4f } });
    co_await papik(Say { .text = "…а там люди. И ехать час. И компик — вот он.", .kind = BubbleKind::THOUGHT, .at = Point { 0.37f, 0.53f }, .join = true, .width = 0.24f, .noTail = true });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch4::hall_door_kuni, .focus = { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "так, я знаю этот взгляд.", .at = Point { 0.25f, 0.18f }, .width = 0.28f, .tailAt = Point { 0.55f, 0.35f } });
    co_await kuni(Say { .text = "сейчас ты скажешь «ну я подумал...» и пойдёшь раздеваться. я угадала?", .at = Point { 0.24f, 0.5f }, .join = true, .width = 0.3f, .noTail = true });

    minigame(true, "Лень", MinigameBy::PAPIK);
    page();
    music("fear_laziness");   // the author's fight music; the clicker restarts it with its card, on its ~1 s intro
    const auto fight = co_await clicker({
        .background = img::ch4::clicker_hall_empty,
        .foe = img::ch4::foe_laziness,
        .hero = { .image = img::ch4::clicker_papik, .hitLeft = img::ch4::clicker_papik_punch_left, .hitRight = img::ch4::clicker_papik_punch_right },
        .witness = { .image = img::ch4::clicker_kuni },
        .name = "лень",
        .stats = ch4::LAZINESS,
        .damage = Energy::hit(L.energy),
        .giveUp = "…а, ну его",
        .beaten = "повержена!",
        // a minute (clicks::TIME_LIMIT), then he swings: knocked down is as good as «…а, ну его» (author 2026-11-24)
        .swing = {
            { .image = img::ch4::foe_laziness_windup, .scale = 1.22f, .nameY = 0.47f, .hold = 420ms },
            { .image = img::ch4::foe_laziness_swing, .scale = 1.02f, .nameY = 0.3f, .hold = 110ms },
            { .image = img::ch4::foe_laziness_impact, .scale = 1.15f, .nameY = 0.22f, .hold = 90ms },
        },
        // black, red «страх / ЛЕНЬ» for the intro of the music, black alone, then the fight cut in (author 2026-11-24)
        .intro = ClickerIntro { .title = "ПОДНЯТЬ ЖОПУ С ДИВАНА" },
        .music = "fear_laziness",
    });
    minigame(false);
    music("daily");   // the morning again

    page();
    if (fight == clicks::Outcome::WON) {
        L.apply(ch4::LazinessBeaten {});
        // the hall again, as before the fight: the middle of it is empty now, and he goes to the door
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::clicker_hall, .focus = { 0.4f, 0.5f } });
        co_await narrate("Он идёт к двери. И открывает её.", Point { 0.5f, 0.07f }, 0.4f);
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch4::hall_door_kuni, .focus = { 0.6f, 0.4f } });
        co_await kuni(Say { .text = "молодец. я в тебя верила.", .at = Point { 0.25f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.55f, 0.35f } });
        co_await kuni(Say { .text = "не заставляй меня сомневаться в тебе.", .at = Point { 0.24f, 0.43f }, .join = true, .width = 0.26f, .noTail = true });
        co_return ch4::AirbrushGo {};
    }
    L.apply(ch4::LazinessWon {});
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::clicker_hall, .focus = { 0.4f, 0.5f } });
    co_await papik(Say { .text = "Не. Не сегодня.", .at = Point { 0.4f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.25f, 0.375f } });
    co_await narrate("Он снимает кроссовки.", Point { 0.3f, 0.9f }, 0.28f);   // over his back, under his words
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch4::hall_door_kuni_stone, .focus = { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "пизда рулю.", .at = Point { 0.375f, 0.3f }, .width = 0.2f, .tailAt = Point { 0.55f, 0.35f } });
    co_return ch4::AirbrushStay {};
}

/// AirbrushStay: the Saturday at home, in the order of its light: his coffee and her comments in the morning kitchen,
/// Irina's «я так и знала» in the afternoon and his «заболел», the remote in the evening; then the evening by the fire
/// (ch4Evening, ch4NotReal) as on the other road.
Scene<> ch4HomeDay() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.35f } });
    co_await narrate("В мастерской сегодня без него. Он варит кофе, она стоит рядом и комментирует.", Point { 0.84f, 0.15f }, 0.28f);   // on the copper hood
    co_await kuni(Say { .text = "ты уверен, что это съедобно?", .at = Point { 0.17f, 0.2f }, .width = 0.28f, .tailAt = Point { -0.05f, 0.3f } });   // she is beside him, off the frame
    co_await kuni(Say { .text = "выглядит, как будто я в это плюнула. хотя я не плюю, я культурная.", .at = Point { 0.16f, 0.5f }, .join = true, .width = 0.3f, .noTail = true });   // one cloud with the first, on the window
    // the sister, as sarcastic as she is (author 2026-11-23: «:D» is her signature)
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::ch4::phone, .focus = { 0.535f, 0.3018f }, .zoom = 2.1735f });
    screen(sc::chat("15:20", { { "Ира", "ну и где ты? я так и знала :D" } }));
    sound("buzz");
    co_await narrate("Днём пишет Ира.", Point { 0.5f, 0.06f }, 0.4f);
    co_await sfx("вжжж", Point { 0.5f, 0.93f });
    // Kuni reads it over his shoulder: the kitchen still, her lines on the window left of her
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::ch3::breakfast, .focus = { 0.5f, 0.4f } });
    co_await kuni(Say { .text = "хахахахаха, а я чё говорила?", .at = Point { 0.35f, 0.12f }, .width = 0.6f, .tailAt = Point { 0.8f, 0.25f } });
    co_await kuni(Say { .text = "давай, придумай что-нибудь получше, чем «заболел»", .at = Point { 0.32f, 0.39f }, .join = true, .width = 0.6f, .noTail = true });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::ch4::phone, .focus = { 0.5466f, 0.38f }, .zoom = 1.783f });
    screen(sc::chat("15:22", { { .from = "→ Ира", .text = "заболел", .mine = true }, { "Ира", "ага. ленью :D" },
                               { "Ира", "в следующую субботу не придёшь — приеду сама. с пирогом" } }));
    co_await narrate("Он всё равно пишет «заболел».", Point { 0.55f, 0.075f }, 0.55f);   // over the phone, off its clock and the sent «заболел»
    co_await papik(Say { .text = "Не стыдно. Почти.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.9f }, .width = 0.6f, .tailAt = Point { 0.5f, 1.05f } });   // his, over the hand that types
    // the evening: the remote. His frame with the caption, then both of them, her lines over the fireplace on her side
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::ch3::sofa_quiet, .focus = { 0.7f, 0.35f }, .zoom = 1.2f });
    co_await narrate("Вечером он полчаса листает каналы.", Point { 0.5f, 0.07f }, 0.8f);   // under the curtain rail, over his head
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch3::sofa_quiet, .focus = { 0.45f, 0.45f } });
    co_await kuni(Say { .text = "полчаса уже листаешь, ни хера не выбрал.", .at = Point { 0.3f, 0.15f }, .width = 0.36f, .tailAt = Point { 0.56f, 0.3f } });
    co_await kuni(Say { .text = "давай сюда пульт, пока я не озверела", .at = Point { 0.28f, 0.36f }, .join = true, .width = 0.36f, .noTail = true });
}

}   // namespace story

KN_SANDBOX(ch4_morning) {
    story::Ledger L;
    if (std::holds_alternative<story::ch4::AirbrushStay>(co_await story::ch4Morning(L))) co_await story::ch4HomeDay();
}

/// The front door and the clicker «лень» alone, at full strength.
KN_SANDBOX(ch4_door) {
    story::Ledger L;
    if (std::holds_alternative<story::ch4::AirbrushStay>(co_await story::ch4Door(L))) co_await story::ch4HomeDay();
}

/// The day at home without the morning's choice (AirbrushStay).
KN_SANDBOX(ch4_home_day) { co_await story::ch4HomeDay(); }
