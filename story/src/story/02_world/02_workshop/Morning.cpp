// 5.0 «Утро» (chapter 5 «Мастерская»): a typical Saturday morning, Kuni asks if he is going to the airbrush circle. He goes
// (the chapter as it was: the workshop, Irina, Yara, the bumps) or stays home, and then the airbrush is gone from the
// story: no workshop, no paint shop, no Irina's car, no ch7 hood and no Yara at all (story/tests/story/AirbrushTest.cpp).
// Kuni's question is the author's; her other lines are the real Kuni's (ask_plot_coauthor_kuni, 2026-11-23), cut to the
// balloons. Irina's messages are hers: dry, «:D».
#include "story/02_world/01_wedding/Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "story/02_world/01_wedding/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/01_meeting/03_list/Images.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;
using namespace std::chrono_literals;
namespace sc = story::screens::wedding;

namespace story {

Scene<world::workshop::Airbrush> ch4Morning(Ledger& L) {
    music("daily");
    page(Transition::FADE);   // the next morning
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::chats::breakfast, .focus = { 0.6f, 0.45f } });
    // co_await narrate("Суббота. Утро как утро: тосты, чай.", Point { 0.35f, 0.2f }, 0.28f);   // on the window left of her
    co_await kuni(Say { .text = "ну чё, идёшь на аэрографию? тебе собираться пора", .at = Point { 0.275f, 0.65f }, .width = 0.28f, .tailAt = Point { 0.55f, 0.35f } });   // under the caption, not right of it
    panel({ .rect = { 0, 0.38f, 1, 0.3f }, .bg = img::list::papik_kitchen, .focus = { 0.5f, 0.35f } });
    co_await narrate("Вчера он сам сказал «завтра».", Point { 0.83f, 0.3f }, 0.28f);

    auto airbrush = co_await pick<world::workshop::Airbrush>(L, {
        // the biggest fork of the game, said on the buttons: home cuts the workshop, Yara and her ending out (reports/choices_audit.md #27)
        { .text = "«да, собираемся, выходим»", .pick = world::workshop::AirbrushGo {}, },
        { .text = "«да нее, дома остаёмся»", .pick = world::workshop::AirbrushStay {}, },
    });
    // his pick said out loud, in his frame, left of and under the caption
    const bool go = std::holds_alternative<world::workshop::AirbrushGo>(airbrush);
    co_await papik(Say { .text = go ? "Да, собираемся, выходим." : "Да нее, дома остаёмся.", .at = Point { 0.18f, 0.6f }, .width = 0.26f, .tailAt = Point { 0.42f, 0.38f } });

    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::chats::breakfast, .focus = { 0.64f, 0.35f }, .zoom = 1.8f });
    if (!go) {
        co_await kuni(Say { .text = "ха, так и знала. ну сиди, ленивая жопа.", .at = Point { 0.2f, 0.45f }, .width = 0.28f, .tailAt = Point { 0.45f, 0.35f } });
        co_return airbrush;
    }
    co_await kuni(Say { .text = "о, чудо! шевели булками, а то Ира опять напишет, что ты всё просрёшь", .at = Point { 0.2f, 0.45f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.35f } });
    if (std::holds_alternative<world::workshop::DoubtStay>(co_await ch4Doubt(L))) co_return world::workshop::AirbrushStay {};   // he gave in: a day at home
    co_return co_await ch4Door(L);
}

/// 6.0а «Сомнения»: «да, собираемся» said, he dresses in the bedroom, and the voice of his laziness, off the frame, talks
/// him out of it. The page was drawn whole, as one picture (art/base/02_world/02_workshop/doubt_page, author 2026-11-25), and is cut into
/// its four panels on the same grid: sits with a sock (top), his face (right), tips over backwards (left), lies flat
/// (bottom). What «лень» says is his own thought (a cloud, no tail: it has no mouth); his answers to it are whispered.
Scene<world::workshop::Doubt> ch4Doubt(Ledger& L) {
    music("doubt");   // his doubt: low, measured, no tune; only while «лень» wakes up, the next page is the morning again
    // «лень» wakes up: the page is one picture with its own frames (horror ink, «лень» a black mass with eyes), the
    // author's layout: the boxes only, no panel grid of ours
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::workshop::lazy_wakes, .focus = { 0.5f, 0.5f }, .border = false, .ignoreValidationErrors = true });
    // its eyes open (right): under them in the black; he walks (left): beside his head on the white
    co_await laziness(Say { .text = "ты не хочешь.", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.325f }, .width = 0.2f, .noTail = true });
    co_await papik(Say { .text = "я хочу туда пойти", .kind = BubbleKind::WHISPER, .at = Point { 0.45f, 0.475f }, .width = 0.14f, .tailAt = Point { 0.3125f, 0.4125f } });
    // the peak: it walks right behind him, its words on the right by its shoulder, his «…» on the white behind his back
    co_await laziness(Say { .text = "тебе не надо никуда идти", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.625f }, .width = 0.2f, .noTail = true });
    co_await papik(Say { .text = "…", .kind = BubbleKind::WHISPER, .at = Point { 0.35f, 0.8902f }, .tailAt = Point { 0.375f, 0.825f } });

    page();
    music("daily");
    panel({ .rect = { 0, 0, 1, 0.348f }, .bg = img::workshop::doubt_sock, .focus = { 0.5f, 0.5f } });
    // the voice in the top right corner over the window, his answer left of his head over the canopy
    co_await laziness(Say { .text = "а может не надо?", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.3f }, .width = 0.2f, .noTail = true });
    co_await papik(Say { .text = "Надо. Я же обещал.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.32f }, .width = 0.18f, .tailAt = Point { 0.4f, 0.3f } });
    panel({ .rect = { 0.545f, 0.348f, 0.455f, 0.33f }, .bg = img::workshop::doubt_face, .focus = { 0.5f, 0.5f } });
    // the voice on his hair, sticking out over the top border; his answer on his shirt under the chin
    co_await laziness(Say { .text = "кому, Ире? переживёт.", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.05f }, .width = 0.5f, .noTail = true });
    co_await papik(Say { .text = "Я краску купил. Дорогую.", .kind = BubbleKind::WHISPER, .at = Point { 0.25f, 0.84f }, .width = 0.42f, .tailAt = Point { 0.425f, 0.625f } });
    panel({ .rect = { 0, 0.348f, 0.545f, 0.33f }, .bg = img::workshop::doubt_fall, .focus = { 0.5f, 0.5f } });
    // the empty wall over his fall
    co_await laziness(Say { .text = "краска не скиснет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.075f }, .width = 0.375f, .noTail = true });
    co_await laziness(Say { .text = "а ты устал. приляг. на пять минуточек.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.875f }, .width = 0.42f, .noTail = true });
    panel({ .rect = { 0, 0.678f, 1, 0.322f }, .bg = img::workshop::doubt_flat, .focus = { 0.5f, 0.5f } });
    // his «на пять» on the pillow by his head, the voice over his arm, his last doubt on the bedspread down left, its tail
    // under the voice towards his chest
    co_await papik(Say { .text = "…на пять.", .kind = BubbleKind::WHISPER, .at = Point { 0.91f, 0.17f }, .width = 0.12f, .tailAt = Point { 0.8066f, 0.1794f } });
    co_await laziness(Say { .text = "вот. умничка.", .kind = BubbleKind::THOUGHT, .at = Point { 0.475f, 0.2f }, .width = 0.14f, .noTail = true });
    co_await papik(Say { .text = "Ира ж сожрёт. И Куня ржать будет.", .kind = BubbleKind::WHISPER, .at = Point { 0.175f, 0.75f }, .width = 0.2f, .tailAt = Point { 0.3875f, 0.5625f } });

    auto doubt = co_await pick<world::workshop::Doubt>(L, {
        { .text = "всё-таки еду", .pick = world::workshop::DoubtGo {} },
        { .text = "всё-таки остаюсь дома", .pick = world::workshop::DoubtStay {} },
    });
    if (std::holds_alternative<world::workshop::DoubtStay>(doubt)) {
        // he gave in: still flat on the bed he gives «лень» its answer, then goes down to the hall and tells Kuni, who
        // waits at the front door (she can't know it otherwise), and she takes it with a stony face
        page();
        panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::workshop::doubt_flat, .focus = { 0.5f, 0.5f } });
        co_await papik(Say { .text = "Не. Не сегодня.", .kind = BubbleKind::WHISPER, .at = Point { 0.234f, 0.225f }, .width = 0.15f, .tailAt = Point { 0.4875f, 0.2625f } });
        // down the stairs: he from behind at their foot, she small at the door, his words over the stairwell by his head
        panel({ .rect = { 0, 0.3f, 1, 0.32f }, .bg = img::workshop::clicker_hall, .focus = { 0.4f, 0.5f } });
        co_await papik(Say { .text = "Кунь. Я не еду.", .at = Point { 0.33f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.2f, 0.33f } });
        panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::workshop::hall_door_kuni_stone, .focus = { 0.6f, 0.4f } });
        co_await kuni(Say { .text = "пизда рулю.", .at = Point { 0.375f, 0.3f }, .width = 0.2f, .tailAt = Point { 0.5174f, 0.3407f } });
    }
    co_return doubt;
}

/// 6.0б «Сборы»: «да, собираемся, выходим» said, and at the front door he wants to stay home more than anything. Not
/// told in pictures: played. «лень» stands between him and the door (a clicker, kn::clicker), and the player either
/// beats him down within a minute, and is the stronger for it (world::workshop::LazinessBeaten, story::Strength, shown in the fight),
/// or presses «…а, ну его» (or is too slow: he swings, smash, black) and the day is at home after all (world::workshop::LazinessWon,
/// AirbrushStay). Author 2026-11-24.
/// Kuni's lines are the real Kuni's (ask_plot_coauthor_kuni, 2026-11-24).
Scene<world::workshop::Airbrush> ch4Door(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::clicker_hall, .focus = { 0.4f, 0.5f } });
    co_await narrate("Прихожая. Кроссовки уже на нём.", Point { 0.85f, 0.1292f }, 0.275f);
    // his thoughts in the empty middle of the hall, where «лень» will stand; each lower and left of the one before
    co_await papik(Say { .text = "Надо. Сам же хотел.", .kind = BubbleKind::THOUGHT, .at = Point { 0.43f, 0.22f }, .width = 0.24f, .tailAt = Point { 0.22f, 0.4f } });
    co_await papik(Say { .text = "…а там люди. И ехать час. А компик — вот он.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.62f }, .join = true, .width = 0.27f, .noTail = true });   // lower, wider: in English its text ran over «I wanted this myself» (author 2026-11-30)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::hall_door_kuni, .focus = { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "так, я знаю этот взгляд.", .at = Point { 0.25f, 0.18f }, .width = 0.28f, .tailAt = Point { 0.4605f, 0.2993f } });
    co_await kuni(Say { .text = "сейчас ты скажешь «ну я подумал...» и пойдёшь раздеваться. я угадала?", .at = Point { 0.2106f, 0.575f }, .join = true, .width = 0.3f, .tailAt = Point { 0.275f, 0.175f } });

    minigame(true, "Лень", MinigameBy::PAPIK);
    page();
    music("fear_laziness");   // the author's fight music; the clicker restarts it with its card, on its ~1 s intro
    const auto fight = co_await clicker({
        .background = img::workshop::clicker_hall_empty,
        .foe = img::workshop::foe_laziness,
        .hero = { .image = img::workshop::clicker_papik, .hitLeft = img::workshop::clicker_papik_punch_left, .hitRight = img::workshop::clicker_papik_punch_right },
        .witness = { .image = img::workshop::clicker_kuni },
        .name = "лень",
        .stats = world::workshop::LAZINESS,
        .damage = float(L.strength),
        .giveUp = "…а, ну его",
        .beaten = "повержена!",
        // a minute (clicks::TIME_LIMIT), then he swings: knocked down is as good as «…а, ну его» (author 2026-11-24)
        .swing = {
            { .image = img::workshop::foe_laziness_windup, .scale = 1.22f, .nameY = 0.47f, .hold = 420ms },
            { .image = img::workshop::foe_laziness_swing, .scale = 1.02f, .nameY = 0.3f, .hold = 110ms },
            { .image = img::workshop::foe_laziness_impact, .scale = 1.15f, .nameY = 0.22f, .hold = 90ms },
        },
        // black, red «страх / ЛЕНЬ» for the intro of the music, black alone, then the fight cut in (author 2026-11-24)
        .intro = ClickerIntro { .title = "ЛЕНЬ" },
        .music = "fear_laziness",
        .reward = Strength::LAZINESS,
    });
    minigame(false);
    music("daily");   // the morning again

    page();
    if (fight == clicks::Outcome::WON) {
        L.apply(world::workshop::LazinessBeaten {});
        // the hall again, as before the fight: the middle of it is empty now, and he goes to the door
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::clicker_hall, .focus = { 0.4f, 0.5f }, .ignoreValidationErrors = true });   // he walks to the door: the art shows it
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::hall_door_kuni, .focus = { 0.6f, 0.4f } });
        co_await kuni(Say { .text = "молодец. я в тебя верила.", .at = Point { 0.25f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.4605f, 0.3052f } });
        co_await kuni(Say { .text = "не заставляй меня сомневаться в тебе.", .at = Point { 0.2f, 0.6f }, .join = true, .width = 0.26f, .tailAt = Point { 0.25f, 0.15f } });
        co_return world::workshop::AirbrushGo {};
    }
    L.apply(world::workshop::LazinessWon {});
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::clicker_hall, .focus = { 0.4f, 0.5f } });
    co_await papik(Say { .text = "Не. Не сегодня.", .at = Point { 0.4f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.25f, 0.375f } });
    co_await narrate("Он снимает кроссовки.", Point { 0.3f, 0.9f }, 0.28f);   // over his back, under his words
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::hall_door_kuni_stone, .focus = { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "пизда рулю.", .at = Point { 0.375f, 0.3f }, .width = 0.2f, .tailAt = Point { 0.4469f, 0.4218f } });
    co_return world::workshop::AirbrushStay {};
}

/// AirbrushStay: the Saturday at home, in the order of its light: his coffee and her comments in the morning kitchen,
/// Irina's «я так и знала» in the afternoon and his «заболел», the remote in the evening; then the evening by the fire
/// (ch4Evening, ch4NotReal) as on the other road.
Scene<> ch4HomeDay() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::papik_kitchen, .focus = { 0.5f, 0.35f } });
    co_await narrate("В мастерской сегодня без него. Он варит кофе, она стоит рядом и комментирует.", Point { 0.84f, 0.15f }, 0.28f);   // on the copper hood
    co_await kuni(Say { .text = "ты уверен, что это съедобно?", .at = Point { 0.17f, 0.2f }, .width = 0.28f, .tailAt = Point { -0.05f, 0.3f } });   // she is beside him, off the frame
    co_await kuni(Say { .text = "выглядит, как будто я в это плюнула. хотя я не плюю, я культурная.", .at = Point { 0.16f, 0.5f }, .join = true, .width = 0.3f, .noTail = true });   // one cloud with the first, on the window
    // the sister, as sarcastic as she is (author 2026-11-23: «:D» is her signature)
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::chats::phone, .focus = { 0.535f, 0.3018f }, .zoom = 2.1735f });
    screen(sc::chat("15:20", { { "Ира", "ну и где ты? я так и знала :D" } }));
    sound("buzz");
    // co_await narrate("Днём пишет Ира.", Point { 0.5f, 0.06f }, 0.4f);
    co_await sfx("вжжж", Point { 0.5f, 0.93f });
    // Kuni reads it over his shoulder: the kitchen still, her lines on the window left of her
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::chats::breakfast, .focus = { 0.5f, 0.4f } });
    co_await kuni(Say { .text = "хахахахаха, а я чё говорила?", .at = Point { 0.35f, 0.12f }, .width = 0.6f, .tailAt = Point { 0.7623f, 0.2391f } });
    co_await kuni(Say { .text = "давай, придумай что-нибудь получше, чем «заболел»", .at = Point { 0.32f, 0.39f }, .join = true, .width = 0.6f, .noTail = true });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::chats::phone, .focus = { 0.5466f, 0.38f }, .zoom = 1.783f });
    screen(sc::chat("15:22", { { .from = "→ Ира", .text = "заболел", .mine = true }, { "Ира", "ага. ленью :D" },
                               { "Ира", "в следующую субботу не придёшь — приеду сама. с пирогом" } }));
    // co_await narrate("Он всё равно пишет «заболел».", Point { 0.55f, 0.075f }, 0.55f);   // over the phone, off its clock and the sent «заболел»
    co_await papik(Say { .text = "Не стыдно. Почти.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.9f }, .width = 0.6f, .tailAt = Point { 0.5f, 1.05f } });   // his, over the hand that types
    // the evening: the remote. His frame with the caption, then both of them, her lines over the fireplace on her side
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::workshop::sofa_quiet, .focus = { 0.7f, 0.35f }, .zoom = 1.2f, .ignoreValidationErrors = true });
    // co_await narrate("Вечером он полчаса листает каналы.", Point { 0.5f, 0.07f }, 0.8f);   // under the curtain rail, over his head
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::sofa_quiet, .focus = { 0.45f, 0.45f } });
    co_await kuni(Say { .text = "полчаса уже листаешь, ни хера не выбрал.", .at = Point { 0.3f, 0.15f }, .width = 0.36f, .tailAt = Point { 0.5394f, 0.2881f } });
    co_await kuni(Say { .text = "давай сюда пульт, пока я не озверела", .at = Point { 0.28f, 0.36f }, .join = true, .width = 0.36f, .noTail = true });
}

}   // namespace story

KN_SANDBOX(ch4_morning) {
    story::Ledger L;
    if (std::holds_alternative<story::world::workshop::AirbrushStay>(co_await story::ch4Morning(L))) co_await story::ch4HomeDay();
}

/// The bedroom page alone: «лень» talks him out of the trip.
KN_SANDBOX(ch4_doubt) {
    story::Ledger L;
    co_await story::ch4Doubt(L);
}

/// The front door and the clicker «лень» alone, at full strength.
KN_SANDBOX(ch4_door) {
    story::Ledger L;
    if (std::holds_alternative<story::world::workshop::AirbrushStay>(co_await story::ch4Door(L))) co_await story::ch4HomeDay();
}

/// The day at home without the morning's choice (AirbrushStay).
KN_SANDBOX(ch4_home_day) { co_await story::ch4HomeDay(); }
