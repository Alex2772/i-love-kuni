// 7.7 «Ника: приезжай» ⭐⭐ (only at nika ≥ Thresholds::nikaScene). A video call, tired Nika; «приезжай». Buy a ticket
// (Kuni helps pack, his black shirt goes into the bag), «посмотрим» (she's just tired of waiting), or «приезжай ты».
#include "Parts.h"
#include "Screens.h"
#include "story/Achievements.h"
#include "story/images/Ch7.h"

using namespace kn;
using namespace std::chrono_literals;

namespace story {

namespace {

/// The IRL Papik on the arena of his room, from behind (ClickerArgs::hero).
const ClickerFigure IRL_PAPIK { .image = img::ch7::clicker_papik_irl, .hitLeft = img::ch7::clicker_papik_irl_punch_left,
                                .hitRight = img::ch7::clicker_papik_irl_punch_right };

/// «одиночество»: the boss after «переезд», on a page of his own, so the one who lost replays him from the history
/// (his card there) without «переезд» and the talk before him. Beaten: «читериш?».
Scene<clicks::Outcome> aloneFight(Ledger& L) {
    minigame(true, "Одиночество", MinigameBy::PAPIK);
    page();
    music("fear_alone");   // on the beat of the talk's loop: its card waits for it
    const auto fight = co_await clicker({
        .background = img::ch7::clicker_irl_room_empty,
        .foe = img::ch7::foe_alone,
        .hero = IRL_PAPIK,
        .name = "одиночество",
        .stats = ch7::ALONE,
        .damage = float(L.strength),
        .giveUp = "…а, ну его",
        .beaten = "повержено!",
        .swing = {
            { .image = img::ch7::foe_alone_windup, .scale = 1.25f, .nameY = 0.5f, .hold = 420ms },
            { .image = img::ch7::foe_alone_swing, .scale = 1.05f, .nameY = 0.32f, .hold = 110ms },
            { .image = img::ch7::foe_alone_impact, .scale = 1.15f, .nameY = 0.24f, .hold = 90ms },
        },
        .intro = ClickerIntro { .title = "УЕХАТЬ ОТ СВОИХ" },
        .music = "fear_alone",
    });
    minigame(false);
    if (fight == clicks::Outcome::WON) achievement(achievements::CHEATIN);
    co_return fight;
}

/// The ticket on the screen and «переезд» in the way (a clicker, author 2026-11-25). Beaten: MoscowBuy; after the
/// workshop the one after him lands and talks (ClickerSequel), and only beating him too buys the ticket. Lost, let win or
/// «ладно, ты прав»: «посмотрим» after all.
Scene<ch7::Moscow> moveFight(Ledger& L) {
    const auto workshop = KN_WHY(L.moments.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    AOptional<ClickerSequel> sequel;
    if (workshop) {
        // the talk on the arena: the lines are the author's (2026-11-25); the music grows with it, stem by stem
        AVector<ClickerLine> lines {
            { .text = "ты же пошёл на аэрографию." },
            { .text = "ты сделал над собой огромное усилие." },
            { .text = "ты хочешь это..." },
            { .text = "...потерять?" },
            { .who = ClickerLine::Who::HERO, .text = "замолчи!", .layers = { { .stem = "theme", .level = 0.6f } } },
        };
        if (L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)) {
            lines << ClickerLine { .text = "ты же пересилил себя, чтобы заговорить с Ярой.", .layers = { { .stem = "theme", .level = 1 } } };
        }
        lines << ClickerLine { .text = "Останься в своём городе.", .layers = { { .stem = "theme", .level = 1 } } };
        lines << ClickerLine { .text = "Тебе же придётся привыкать к новому городу." };
        sequel = ClickerSequel {
            .heroLine = "Почему я слышу музыку босса?",
            .music = "fear_moscow_talk",
            .heroLayers = { { .stem = "pulse", .level = 1 } },
            .foe = img::ch7::foe_alone,
            .landing = img::ch7::foe_alone_landing,
            .landLayers = { { .stem = "drums", .level = 1 }, { .stem = "riff", .level = 1 } },
            .lines = std::move(lines),
            .fight = "Я ТЕБЯ УЕЕЕБУ!!",
            .backDown = "ладно, ты прав. останусь здесь",
        };
    }
    minigame(true, "Переезд", MinigameBy::PAPIK);
    page();
    music("fear_moscow");   // the clicker restarts it with its card
    auto fight = co_await clicker({
        .background = img::ch7::clicker_irl_room_empty,
        .foe = img::ch7::foe_moscow,
        .hero = IRL_PAPIK,
        .name = "переезд",
        .stats = ch7::MOVE,
        .damage = float(L.strength),
        .giveUp = "…а, ну его",
        .beaten = "повержен!",
        .swing = {
            { .image = img::ch7::foe_moscow_windup, .scale = 1.2f, .nameY = 0.45f, .hold = 420ms },
            { .image = img::ch7::foe_moscow_swing, .scale = 1.05f, .nameY = 0.3f, .hold = 110ms },
            { .image = img::ch7::foe_moscow_impact, .scale = 1.15f, .nameY = 0.22f, .hold = 90ms },
        },
        .intro = ClickerIntro { .title = "ПЕРЕЕХАТЬ В МОСКВУ" },
        .music = "fear_moscow",
        .reward = Strength::MOSCOW,
        .sequel = std::move(sequel),
    });
    minigame(false);
    if (fight == clicks::Outcome::WON || fight == clicks::Outcome::FIGHT_ON || fight == clicks::Outcome::BACK_DOWN) {
        L.apply(ch7::MoveBeaten {});
    }
    if (fight == clicks::Outcome::FIGHT_ON) fight = co_await aloneFight(L);
    if (fight == clicks::Outcome::WON) {
        L.apply(ch7::MoscowBuy {});
        co_return ch7::MoscowBuy {};
    }
    music("jump");
    // the fear won: the ticket is not paid, the phone goes face down
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch7::phone_hand, .focus = { 0.5f, 0.38f }, .zoom = 1.5f, .ignoreValidationErrors = true });   // the screen: checked by the author (2026-11-30)
    screen(screens7::phone("00:12", { { "Москва · сегодня 07:40", "Оплатить" } }));
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch7::papik_bed_phone_irl_gloom, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…завтра куплю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
    L.apply(ch7::MoscowLater {});
    co_return ch7::MoscowLater {};
}

}   // namespace

Scene<ch7::Moscow> c7Nika(Ledger& L) {
    using T = Thresholds;
    KN_IF(L.bonds.papikBondToNika < T::nikaScene) {
        page();
        // not the Yara page again (full-w5-G p13/p16, both readers: the same two frames): the phone close, then him in bed.
        // After midnight: Mei's «я ж говорил» came at 23:40, 22:15 here ran the clock backwards
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::ch7::phone_hand, .focus = { 0.51f, 0.42f }, .zoom = 1.6f });
        screen(screens7::phone("00:20", { { "Ника", "ладно, я поняла" } }));
        sound("buzz");
        co_await sfx("вжжж", Point { 0.85f, 0.12f });   // the notification heard (full-w7-G p16)
        co_await narrate("Она устала ждать, что он позовёт. Больше не пишет.");   // her name: after Mei «она» read as Mei (i1)
        // his face after it (wave w1 G#12): what became of her he learns later, from the outside (epilogues «что стало с ними»)
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::ch7::papik_bed_phone_irl_gloom, .focus = { 0.5f, 0.45f } });   // no smile under it (w3 H#8); gloom on him (full-w7-G p16)
        co_await narrate("Он набирает «позвони». Стирает. «Как защита?» Стирает.", Point { 0.8f, 0.1f }, 0.3f);
        co_await papik(Say { .text = "Защиту она и без меня сдаст", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
        co_return ch7::MoscowNotOffered {};
    }

    music("jump");
    // the second time the move is offered (the first one: ch5 «приезжай как-нибудь», the third: the ticket below). «Переехать»
    // runs away from the cursor three times: he breaks himself
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::ch7::phone_hand, .focus = { 0.51f, 0.42f }, .zoom = 1.6f });
    screen(screens7::phone("23:52", { { "Ника", "не «приезжай». переезжай. я серьёзно" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    co_await narrate("Вечером она пишет не «приезжай». Она пишет «переезжай».", Point { 0.8f, 0.72f }, 0.32f);
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::ch7::papik_bed_phone_irl, .focus = { 0.5f, 0.45f } });
    auto move = co_await chooseRunaway<ch7::Move>(L, {
        { .text = "«Переехать»", .pick = ch7::MoveYes {} },
        { .text = "«потом»", .pick = ch7::MoveLater {} },
    }, { .text = "«Переехать»", .dodges = 3 });
    if (std::holds_alternative<ch7::MoveYes>(move)) {
        co_await papik(Say { .text = "Переехать. Всё ещё херовая идея. А палец уже нажал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.8f }, .width = 0.34f, .tailAt = Point { 0.4289f, 0.5881f } });
    } else {
        co_await papik(Say { .text = "потом", .at = Point { 0.2f, 0.8f }, .tailAt = Point { 0.4289f, 0.5881f } });
    }

    page();
    // one face per line (author 2026-11-14: one expression for the whole call): glad or flat about the defence, flat about her
    // mother, serious when she asks, sad on the last «просто приезжай»
    const auto passed = KN_WHY(L.bonds.papikBondToNika >= Thresholds::epilogueNika);
    panel({ .rect = { 0.4f, 0, 0.6f, 0.5f }, .bg = passed ? img::ch7::nika_call_flat_smile : img::ch7::nika_call_flat, .focus = { 0.5f, 0.45f } });
    sound("buzz");
    co_await narrate("Видеозвонок. Ника усталая, за спиной чужая кухня.", Point { 0.6f, 0.167f }, 0.5f);
    // tailed to her on the laptop, not to his head (wave w1 H#2)
    co_await nika(Say { .text = passed ? "сдала! савельев чуть не плакал. по-настоящему." : "защиту перенесли. савельев сказал «ну, бывает». как будто это он перенёс.",
                        .at = Point { 0.6f, 0.78f }, .width = 0.6f, .tailAt = Point { 0.76f, 0.6f } });   // inside the frame: it hung into the row below (layout pass 1)
    panel({ .rect = { 0, 0, 0.4f, 0.5f }, .bg = img::ch7::nika_call_flat_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1202f });
    co_await nika(Say { .text = "мать всё равно хочет «нормальную работу». мне в питере студию предлагали. или на фрилансе остаться.",
                        .at = Point { 0.5f, 0.7f }, .width = 0.84f, .tailAt = Point { 0.5f, 0.35f } });   // up: the tall column lay on «слушай. приезжай.» in the row below (layout pass 1)

    // her face, in reading order (reader review 2026-11-13: the echo was read before what it echoes, on his face)
    panel({ .rect = { 0, 0.5f, 1, 0.27f }, .bg = img::ch7::nika_call_flat_serious_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });   // her face on the laptop: on his back her lines read as his
    // the tail level to her face on the laptop, not down to the cat (wave s) or the keyboard (full-w5-H p16, both readers)
    co_await nika(Say { .text = "слушай. приезжай.", .at = Point { 0.7f, 0.217f }, .tailAt = Point { 0.43f, 0.24f } });
    // every line tailed to her face on the laptop (w3 H#4: the last one had no tail and «приезжай» was asked «чья?»)
    co_await nika(Say { .text = L.notes.has(Note::NIKA_COME) ? "только не говори опять «посмотрим»" : "я серьёзно. я устала писать «как-нибудь».",
                        .at = Point { 0.717f, 0.683f }, .join = true, .noTail = true });
    panel({ .rect = { 0, 0.77f, 1, 0.23f }, .bg = img::ch7::nika_call_flat_sad_close, .focus = { 0.5000f, 0.5001f }, .zoom = 1.1200f });
    co_await nika(Say { .text = "не «как-нибудь». просто приезжай.", .at = Point { 0.8f, 0.5f }, .tailAt = Point { 0.58f, 0.5f } });

    // the third time: the button runs from the cursor, from the finger too (the author 2026-11-22: «ломает себя»)
    const auto offer = co_await chooseRunaway<ch7::MoscowOffer>(L, {
        { .text = "(купить билет, прямо сейчас)", .pick = ch7::MoscowTry {} },
        { .text = "«посмотрим»", .pick = ch7::MoscowLater {} },
        { .text = "«приезжай ты»", .pick = ch7::MoscowInvite {} },
    }, { .text = "(купить билет, прямо сейчас)", .dodges = 3 });
    // and the ticket is not bought at once: «переезд» first (the one after it, if he went to the workshop)
    const ch7::Moscow m = co_await match(offer,
        [&](ch7::MoscowTry) -> Scene<ch7::Moscow> { return moveFight(L); },
        [](ch7::MoscowLater later) -> Scene<ch7::Moscow> { co_return later; },
        [](ch7::MoscowInvite invite) -> Scene<ch7::Moscow> { co_return invite; });

    page();
    if (std::holds_alternative<ch7::MoscowBuy>(m)) {
        // the ticket itself on the screen: ticket_phone has her on it and no ticket (wave w1 H#9)
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::phone_hand, .focus = { 0.5f, 0.38f }, .zoom = 1.5f });
        // after midnight: Mei's «я ж говорил» came at 23:40, 22:31 here ran the clock backwards (full-w6-H p15→p17, both)
        screen(screens7::phone("00:12", { { "Билет оплачен", "Москва · сегодня 07:40 · 1 пассажир" } }));
        co_await narrate("Он покупает. Сразу, пока не передумал. Палец сам нажимает «оплатить».");
        co_await sfx("тык", Point { 0.28f, 0.8f });   // in: it ran off the page left (layout pass 2); the finger on the button, the sound the readers missed (full-w6-H)
        co_await sfx("дзынь", Point { 0.8f, 0.8f });   // paid; «динь» is Kuni's bell only
        // two rows, not four boxes in one: her question beside the caption, his answer and her «угу» under it
        // his head in the frame too (cut off above, his «один.» had nobody to come from)
        panel({ .rect = { 0, 0.4f, 1, 0.34f }, .bg = img::ch7::ticket_phone, .focus = { 0.7f, 0.3f }, .zoom = 1.4f });
        co_await narrate("Билет — на том же экране, где она. Она видит.", Point { 0.4f, 0.1f }, 0.4f);
        co_await kuni(Say { .text = "…один?", .at = Point { 0.47f, 0.36f }, .tailAt = Point { 0.43f, 0.6f } });   // on the dark screen above her, under the caption (w14 debt)
        co_await papik(Say { .text = "один.", .at = Point { 0.54f, 0.56f }, .tailAt = Point { 0.75f, 0.35f } });   // under her question, not right of it: on the right it stood past «…один?» shown before it (w14 debt)
        co_await kuni(Say { .text = "угу.", .at = Point { 0.18f, 0.84f }, .tailAt = Point { 0.3574f, 0.7513f } });
        panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::ch7::bag_phone, .focus = { 0.5f, 0.45f }, .zoom = 1.2f, .ignoreValidationErrors = true });   // the English balloons: checked by the author (2026-11-30)
        co_await narrate("Она не спорит. Из телефона на столе подсказывает, что собрать: носки, зарядку, свитер.", Point { 0.82f, 0.32f }, 0.32f);   // by hand, top right: placed by the engine it stuck out of the strip (layout pass 2)
        co_await kuni(Say { .text = "чёрную рубашку возьми, не в майке же ехать", .at = Point { 0.45f, 0.25f }, .width = 0.38f, .tailAt = Point { 0.224f, 0.396f } });   // wider, shorter: the English column ran under the next bubble (layout pass 1)
        co_await kuni(Say { .text = "чтоб было что надеть, когда живой", .at = Point { 0.415f, 0.76f }, .width = 0.38f, .tailAt = Point { 0.224f, 0.396f } });
    } else if (std::holds_alternative<ch7::MoscowLater>(m)) {
        // her sad face for «ну да» (the whole page was one flat frame)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::nika_call_flat_sad, .focus = { 0.4f, 0.45f } });
        co_await papik(Say { .text = "посмотрим.", .at = Point { 0.717f, 0.25f }, .tailAt = Point { 0.3742f, 0.309f } });
        co_await nika(Say { .text = "ну да.", .at = Point { 0.817f, 0.467f }, .tailAt = Point { 0.7075f, 0.4141f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::nika_call_flat_sad_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1253f });
        co_await narrate("Она не обижается. Она просто устала ждать — это слышно по паузе.", Point { 0.8f, 0.2f }, 0.34f);
        co_await nika(Say { .text = "ладно. не пропадай совсем.", .at = Point { 0.35f, 0.7f }, .tailAt = Point { 0.525f, 0.425f } });
    } else {
        // she laughs into her fist at «ебанутый», smiles at the tea (one face per line)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::nika_call_flat_laugh, .focus = { 0.4f, 0.45f } });
        // his lines by his head (upper left), hers by the laptop (right of it)
        co_await papik(Say { .text = "приезжай ты. у меня однушка, зато кот.", .at = Point { 0.7f, 0.183f }, .tailAt = Point { 0.3742f, 0.2975f } });
        // layout pass 3: her reply clearly lower: the tall English bubble of his stood level with hers, the right one was read first
        co_await nika(Say { .text = "в твою однушку? ты ебанутый?", .at = Point { 0.73f, 0.7f }, .tailAt = Point { 0.7496f, 0.5299f } });
        co_await narrate("Пауза. Камера дёргается — она смеётся в кулак.", Point { 0.2f, 0.66f }, 0.3f);
        panel({ .rect = { 0.55f, 0.5f, 0.45f, 0.5f }, .bg = img::ch7::nika_call_flat_smile_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
        co_await nika(Say { .text = "…а чай там хоть нормальный?", .at = Point { 0.25f, 0.5f }, .width = 0.46f, .tailAt = Point { 0.5f, 0.36f } });   // under her face on the left: at the top it lay on her fringe   // top, right of his answer: low it was read after his «три сорта» (layout pass 3)
        panel({ .rect = { 0, 0.5f, 0.55f, 0.5f }, .bg = img::ch7::papik_face2, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
        co_await papik(Say { .text = "три сорта. и один из них даже не просрочен.", .at = Point { 0.66f, 0.14f }, .tailAt = Point { 0.3473f, 0.2301f } });
        co_await nika(Say { .text = "ну тогда я подумаю", .at = Point { 0.74f, 0.86f }, .tailAt = Point { 1.f, 0.8f } });   // to the frame edge, not into the next frame (layout pass 3); from the laptop on the right, not from his face
    }
    co_return m;
}

}   // namespace story

KN_SANDBOX(c7_nika_buy) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    co_await story::c7Nika(L);
}

// the ticket with the workshop and Yara behind him: «переезд», then «одиночество» lands and talks
KN_SANDBOX(c7_nika_buy_workshop) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.strength = story::Strength::START + story::Strength::LAZINESS + story::Strength::AWKWARDNESS;
    co_await story::c7Nika(L);
}

KN_SANDBOX(c7_nika_none) {
    story::Ledger L;
    co_await story::c7Nika(L);
}
