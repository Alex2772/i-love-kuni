// 7.9 the move ⭐⭐ (only back from Moscow, nika ≥ Thresholds::nikaMoveTalk): «приезжай ещё. только не на два дня» —
// «Переехать» runs away from the cursor, then «переезд» and «одиночество» on the arena of his room, on both routes. Both
// beaten: the ticket «в один конец», he tells Kuni («а чё это вдруг Ника?»), packs, and no Friday for him: Barsuk hears
// it on the speaker, and Kuni puts in one line.
#include "story/05_finale/01_invitation/Parts.h"
#include "story/05_finale/01_invitation/Screens.h"
#include "story/Achievements.h"
#include "story/05_finale/01_invitation/Images.h"
#include "story/05_finale/02_irina/Images.h"
#include "story/99_endings/moscow_move/Images.h"
#include "story/05_finale/05_moscow_visit/Images.h"
#include "story/05_finale/03_yara_box/Images.h"

using namespace kn;
using namespace std::chrono_literals;

namespace story {

namespace {
/// The IRL Papik on the arena of his room, from behind (ClickerArgs::hero).
const ClickerFigure IRL_PAPIK { .image = img::moscow_move::clicker_papik_irl, .hitLeft = img::moscow_move::clicker_papik_irl_punch_left,
                                .hitRight = img::moscow_move::clicker_papik_irl_punch_right };

/// «одиночество»: the boss after «переезд», on a page of his own, so the one who lost replays him from the history
/// (his card there) without «переезд» and the talk before him. Beaten: «читериш?».
Scene<clicks::Outcome> aloneFight(Ledger& L, bool workshop) {
    minigame(true, "Одиночество", MinigameBy::PAPIK);
    page();
    music("fear_alone");   // on the beat of the talk's loop: its card waits for it
    const auto fight = co_await clicker({
        .background = img::moscow_move::clicker_irl_room_empty,
        .foe = img::moscow_move::foe_alone,
        .hero = IRL_PAPIK,
        .name = "одиночество",
        .stats = ch7::aloneFoe(workshop),
        .damage = float(L.strength),
        .giveUp = "…а, ну его",
        .beaten = "повержено!",
        .swing = {
            { .image = img::moscow_move::foe_alone_windup, .scale = 1.25f, .nameY = 0.5f, .hold = 420ms },
            { .image = img::moscow_move::foe_alone_swing, .scale = 1.05f, .nameY = 0.32f, .hold = 110ms },
            { .image = img::moscow_move::foe_alone_impact, .scale = 1.15f, .nameY = 0.24f, .hold = 90ms },
        },
        .intro = ClickerIntro { .title = "УЕХАТЬ ОТ СВОИХ" },
        .music = "fear_alone",
    });
    minigame(false);
    if (fight == clicks::Outcome::WON) {
        achievement(achievements::CHEATIN);
        L.apply(ch7::AloneBeaten {});
    }
    co_return fight;
}

/// The talk of «одиночество» on the arena after «переезд» is down (ClickerSequel): the lines are the author's (2026-11-25);
/// the music grows with it, stem by stem. Without the workshop he quotes nothing of it.
AVector<ClickerLine> aloneTalk(const Ledger& L, bool workshop) {
    AVector<ClickerLine> lines;
    if (workshop) {
        lines << ClickerLine { .text = "ты же пошёл на аэрографию." };
        lines << ClickerLine { .text = "ты сделал над собой огромное усилие." };
        lines << ClickerLine { .text = "ты хочешь это..." };
        lines << ClickerLine { .text = "...потерять?" };
        lines << ClickerLine { .who = ClickerLine::Who::HERO, .text = "замолчи!", .layers = { { .stem = "theme", .level = 0.6f } } };
        if (L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)) {
            lines << ClickerLine { .text = "ты же пересилил себя, чтобы заговорить с Ярой.", .layers = { { .stem = "theme", .level = 1 } } };
        }
    } else {
        // the home route has no workshop to quote: what he has just won back without it (Barsuk, mum, the door)
        lines << ClickerLine { .text = "ты же только начал выходить из дома." };
        lines << ClickerLine { .text = "мама звонит, и ты берёшь трубку." };
        lines << ClickerLine { .text = "ты хочешь это..." };
        lines << ClickerLine { .text = "...потерять?" };
        lines << ClickerLine { .who = ClickerLine::Who::HERO, .text = "замолчи!", .layers = { { .stem = "theme", .level = 0.6f } } };
        lines << ClickerLine { .text = "Барсук там один останется. по пятницам.", .layers = { { .stem = "theme", .level = 1 } } };
    }
    lines << ClickerLine { .text = "Останься в своём городе.", .layers = { { .stem = "theme", .level = 1 } } };
    lines << ClickerLine { .text = "Тебе же придётся привыкать к новому городу." };
    return lines;
}

/// The ticket on the screen and «переезд» in the way (a clicker, author 2026-11-25). Beaten, the one after him lands and
/// talks (ClickerSequel) on both routes, and only beating him too buys the ticket «в один конец». Lost, let win or
/// «ладно, ты прав»: the fear won.
Scene<ch7::Move> moveFight(Ledger& L) {
    const auto workshop = KN_WHY(L.moments.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    ClickerSequel sequel {
        .heroLine = "Почему я слышу музыку босса?",
        .music = "fear_moscow_talk",
        .heroLayers = { { .stem = "pulse", .level = 1 } },
        .foe = img::moscow_move::foe_alone,
        .landing = img::moscow_move::foe_alone_landing,
        .landLayers = { { .stem = "drums", .level = 1 }, { .stem = "riff", .level = 1 } },
        .lines = aloneTalk(L, workshop),
        .fight = "Я ТЕБЯ УЕЕЕБУ!!",
        .backDown = "ладно, ты прав. останусь здесь",
    };
    minigame(true, "Переезд", MinigameBy::PAPIK);
    page();
    music("fear_moscow");   // the clicker restarts it with its card
    auto fight = co_await clicker({
        .background = img::moscow_move::clicker_irl_room_empty,
        .foe = img::moscow_move::foe_moscow,
        .hero = IRL_PAPIK,
        .name = "переезд",
        .stats = ch7::MOVE,
        .damage = float(L.strength),
        .giveUp = "…а, ну его",
        .beaten = "повержен!",
        .swing = {
            { .image = img::moscow_move::foe_moscow_windup, .scale = 1.2f, .nameY = 0.45f, .hold = 420ms },
            { .image = img::moscow_move::foe_moscow_swing, .scale = 1.05f, .nameY = 0.3f, .hold = 110ms },
            { .image = img::moscow_move::foe_moscow_impact, .scale = 1.15f, .nameY = 0.22f, .hold = 90ms },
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
    if (fight == clicks::Outcome::FIGHT_ON) fight = co_await aloneFight(L, workshop);
    music("jump");
    page();
    if (fight == clicks::Outcome::WON) {
        L.apply(ch7::OneWayTicket {});
        // the ticket itself on the screen
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.38f }, .zoom = 1.5f, .ignoreValidationErrors = true });   // the screen: checked by the author (2026-11-30)
        // a Saturday: after the Friday he is not going to (Barsuk hears why on the speaker, barsukCall)
        screen(screens7::phone("00:12", { { "Билет оплачен", "Москва · суббота · в один конец · 1 пассажир" } }));
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::moscow_move::papik_bed_phone_irl, .focus = { 0.5f, 0.45f } });
        // the summing-up of the fear boss (author 2026-12-03): overpowered on purpose, and still only a fear
        co_await narrate("Страх потерять своих — настоящий. Только после переезда он проходит быстро: свои остаются на связи.", Point { 0.8f, 0.12f }, 0.36f);
        co_await papik(Say { .text = "В один конец. Насовсем.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
        co_return ch7::Move::TICKET;
    }
    // the fear won: the ticket is not paid, the phone goes face down
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.38f }, .zoom = 1.5f, .ignoreValidationErrors = true });   // the screen: checked by the author (2026-11-30)
    screen(screens7::phone("00:12", { { "Москва · в один конец", "Оплатить" } }));
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::moscow_visit::papik_bed_phone_irl_gloom, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…завтра куплю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
    co_return ch7::Move::FEAR_WON;
}

/// After the ticket he tells Kuni: «а чё это вдруг Ника?» — his «там я… дышу», her doubt (her own lines, X3), then her
/// answer to the move, warm or cool by how he has treated her (N4), and she packs him for good (W5: the shirt again).
Scene<> tellKuniMove(const Ledger& L) {
    const auto warm = KN_WHY(L.bonds.papikBondToKuni >= Thresholds::kuniWarm);
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.42f } });
    co_await papik(Say { .text = "Куни. я переезжаю. в Москву, к Нике.", .at = Point { 0.8f, 0.24f }, .width = 0.34f, .tailAt = Point { 0.88f, 1.02f } });
    co_await kuni(Say { .text = "а чё это вдруг Ника?", .at = Point { 0.17f, 0.5f }, .width = 0.24f, .tailAt = Point { 0.42f, 0.4f } });
    panel({ .rect = { 0, 0.34f, 1, 0.26f }, .bg = img::irina::papik_face2_flat, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "…я был у неё. она живая, понимаешь?", .at = Point { 0.2f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.42f, 0.4f } });
    co_await papik(Say { .text = "там я… дышу.", .at = Point { 0.2f, 0.72f }, .join = true, .width = 0.22f, .tailAt = Point { 0.2f, 0.25f } });
    // her doubt in two breaths, one row each: the mocking echo, then the real question
    panel({ .rect = { 0, 0.6f, 1, 0.2f }, .bg = img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.42f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "…Дышит он.", .at = Point { 0.82f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.35f } });
    co_await kuni(Say { .text = "Ну окей. Допустим.", .at = Point { 0.18f, 0.7f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.55f } });
    panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.42f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "А сам-то понял, что делаешь?", .at = Point { 0.8f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.35f } });
    co_await kuni(Say { .text = "Или как всегда — сначала в омут, потом разбираться?", .at = Point { 0.2f, 0.68f }, .width = 0.34f, .tailAt = Point { 0.4f, 0.55f } });

    // her answer to the move: warm or cool, her own two cuts (N4); the phone blinks between «приняла» and «не выкидывай»
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = warm ? img::invitation::phone_irl_kuni_sit : img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.42f }, .zoom = 1.3f });
    co_await kuni(Say { .text = warm ? "Ясно. Не скажу «рада» — это будет ложь, а ты услышишь." : "Поняла. Удачи вам.", .at = Point { 0.8f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.4f } });
    co_await kuni(Say { .text = warm ? "Ты выбрал — я приняла." : "Я не вещь на полке и не собака под дверью.", .at = Point { 0.18f, 0.72f }, .width = 0.28f, .tailAt = Point { 0.4f, 0.5f } });
    panel({ .rect = { 0, 0.3f, 1, 0.18f }, .bg = img::invitation::phone_down, .focus = { 0.5f, 0.5f }, .zoom = 1.5f });   // the blink: her phone lights up on the sill, no words (another frame: phone_hand would stand on three pages in a row)
    sound("buzz");
    co_await sfx("вжж", Point { 0.75f, 0.5f });
    panel({ .rect = { 0, 0.48f, 1, 0.27f }, .bg = warm ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.42f }, .zoom = 1.3f });
    co_await kuni(Say { .text = warm ? "Телефон не выкидывай. Если что пойдёт не так — я здесь." : "Решил — иди. Если я ещё нужна — ты знаешь, где меня найти.", .at = Point { 0.8f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.4f } });
    co_await kuni(Say { .text = warm ? "Не чтобы ждать. А потому что я вообще никуда не денусь. Едь, раз решил." : "Если нет — ну, бывает.", .at = Point { 0.18f, 0.7f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.5f } });
    // packing for good: the black shirt, as before Moscow, and now «когда живой» (W5)
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::moscow_visit::bag_phone, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "Гребаную майку сними, чёрную рубашку возьми.", .at = Point { 0.45f, 0.25f }, .width = 0.38f, .tailAt = Point { 0.224f, 0.396f } });
    co_await kuni(Say { .text = "Чтоб было что надеть, когда живой, а не в чём хоронить.", .at = Point { 0.415f, 0.76f }, .join = true, .width = 0.38f, .tailAt = Point { 0.45f, 0.25f } });
}

/// Barsuk hears it on the speaker instead of seeing him on Friday: his joy and his own loss, then Kuni puts in ONE line
/// from the phone (X1), and he hangs for a second (a small step, not acceptance; author 2026-12-03). The charger pays
/// off the metro.
Scene<> barsukCall() {
    page();
    panel({ .rect = { 0, 0, 1, 0.32f }, .bg = img::invitation::phone_hand, .focus = { 0.51f, 0.42f }, .zoom = 1.5f });
    screen(screens7::messenger("Барсук", { screens7::status("звонок · 00:41 · громкая связь") }));
    co_await papik(Say { .text = "на тусич не приду. я в Москву. насовсем.", .at = Point { 0.8f, 0.24f }, .width = 0.32f, .tailAt = Point { 0.85f, 1.04f } });
    co_await barsuk(Say { .text = "…к Нике?", .at = Point { 0.18f, 0.72f }, .tailAt = Point { 0.42f, 0.5f } });
    panel({ .rect = { 0, 0.32f, 1, 0.34f }, .bg = img::moscow_move::papik_bed_phone_irl, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "ага.", .at = Point { 0.85f, 0.2f }, .tailAt = Point { 0.62f, 0.4f } });
    co_await barsuk(Say { .text = "рад за тебя, отшельник. честно.", .at = Point { 0.17f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.15f } });
    // his own loss, a beat of its own on the call screen
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::invitation::phone_hand, .focus = { 0.51f, 0.42f }, .zoom = 1.4f });
    screen(screens7::messenger("Барсук", { screens7::status("звонок · 00:42 · громкая связь") }));
    co_await barsuk(Say { .text = "бля. а пятницы теперь с кем?", .at = Point { 0.8f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.58f, 0.5f } });

    // her one line from the speaker, on the phone: she lives in it
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::moscow_move::phone_irl_kuni_wave, .focus = { 0.51f, 0.42f } });
    co_await kuni(Say { .text = "Слушай, я тебя отвлекать не буду, ты там думаешь небось.", .at = Point { 0.8f, 0.18f }, .width = 0.32f, .tailAt = Point { 0.6f, 0.3f } });
    co_await kuni(Say { .text = "Но скажи ему, чтоб зарядку взял.", .at = Point { 0.18f, 0.48f }, .width = 0.3f, .tailAt = Point { 0.42f, 0.4f } });
    co_await kuni(Say { .text = "Он вечно забывает.", .at = Point { 0.2f, 0.78f }, .join = true, .width = 0.26f, .tailAt = Point { 0.18f, 0.48f } });
    // Barsuk hangs: the call ticks on, nobody speaks; then his answer to her, not to him
    panel({ .rect = { 0, 0.45f, 1, 0.22f }, .bg = img::invitation::phone_hand, .focus = { 0.51f, 0.42f }, .zoom = 2.0f });   // the second he hangs: no words
    screen(screens7::messenger("Барсук", { screens7::status("звонок · 00:43 · громкая связь") }));
    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::moscow_move::papik_bed_phone_irl, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await barsuk(Say { .text = "…ага. зарядку. понял.", .at = Point { 0.84f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.55f, 0.12f } });
    co_await barsuk(Say { .text = "она у тебя… ладно. потом расскажешь.", .at = Point { 0.17f, 0.6f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.15f } });
}

}   // namespace

Scene<ch7::Move> c7MoscowRelocation(Ledger& L) {
    music("jump");
    page(Transition::FADE);   // days after the trip
    // the spec's talk on a call: she asks first, he says the word
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::moscow_visit::nika_call_flat_smile_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f });
    sound("buzz");
    co_await nika(Say { .text = "приезжай ещё.", .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.6f, 0.35f } });
    co_await nika(Say { .text = "только не на два дня.", .at = Point { 0.78f, 0.62f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.2f } });
    panel({ .rect = { 0, 0.36f, 1, 0.3f }, .bg = img::irina::papik_face2_flat, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "ты сейчас про переезд?", .at = Point { 0.2f, 0.25f }, .width = 0.26f, .tailAt = Point { 0.42f, 0.42f } });
    panel({ .rect = { 0.45f, 0.66f, 0.55f, 0.34f }, .bg = img::moscow_visit::nika_call_flat_serious_close, .focus = { 0.5f, 0.5f }, .zoom = 1.3f });
    co_await nika(Say { .text = "ага. страшно?", .at = Point { 0.78f, 0.2f }, .tailAt = Point { 0.55f, 0.35f } });
    panel({ .rect = { 0, 0.66f, 0.45f, 0.34f }, .bg = img::yara_box::papik_face2_flat_gloom, .focus = { 0.6f, 0.4f }, .zoom = 1.5f });
    co_await papik(Say { .text = "пиздец.", .at = Point { 0.25f, 0.2f }, .tailAt = Point { 0.45f, 0.4f } });
    // «Переехать» runs away from the cursor three times: he breaks himself
    const auto talk = co_await chooseRunaway<ch7::MoveTalk>(L, {
        { .text = "«Переехать»", .pick = ch7::MoveStep {} },
        { .text = "«не сейчас»", .pick = ch7::MoveNotNow {} },
    }, { .text = "«Переехать»", .dodges = 3 });
    if (std::holds_alternative<ch7::MoveNotNow>(talk)) {
        co_await papik(Say { .text = "не сейчас", .at = Point { 0.25f, 0.8f }, .tailAt = Point { 0.45f, 0.5f } });
        co_return ch7::Move::NOT_NOW;
    }
    co_await papik(Say { .text = "Переехать.", .at = Point { 0.25f, 0.8f }, .tailAt = Point { 0.45f, 0.5f } });
    const auto move = co_await moveFight(L);
    if (move != ch7::Move::TICKET) co_return move;
    co_await tellKuniMove(L);
    co_await barsukCall();
    co_return move;
}

}   // namespace story

KN_SANDBOX(c7_nika_move) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    L.strength = story::Strength::START;
    co_await story::c7MoscowRelocation(L);
}

// the move with the workshop and Yara behind him: «переезд», then «одиночество» lands and talks
KN_SANDBOX(c7_nika_move_workshop) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.strength = story::Strength::START + story::Strength::LAZINESS + story::Strength::AWKWARDNESS;
    co_await story::c7MoscowRelocation(L);
}
