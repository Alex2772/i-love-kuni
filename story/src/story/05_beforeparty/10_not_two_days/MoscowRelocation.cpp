// 7.9 «Не на два дня» ⭐⭐ (only back from Moscow, nika ≥ Thresholds::nikaMoveTalk; Thursday of week 2): «приезжай ещё.
// только не на два дня» — «Переехать» runs away from the cursor, then «переезд» and «одиночество» on the arena of his room,
// on both routes. Both beaten: the ticket «в один конец» for Saturday, he sits up with the cat, Nika answers «приезжай.», then he tells Kuni («а чё это вдруг Ника?») and packs.
// The Friday in between is his farewell: Barsuk learns it there, live (06_finale/01_friday/Farewell.cpp).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/Achievements.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/02_irina/Images.h"
#include "story/05_beforeparty/10_not_two_days/Images.h"
#include "story/05_beforeparty/05_one_shirt/Images.h"
#include "story/05_beforeparty/03_yara_garage/Images.h"

using namespace kn;
using namespace std::chrono_literals;

namespace story {

namespace {
/// The IRL Papik on the arena of his room, from behind (ClickerArgs::hero).
const ClickerFigure IRL_PAPIK { .image = img::not_two_days::clicker_papik_irl, .hitLeft = img::not_two_days::clicker_papik_irl_punch_left,
                                .hitRight = img::not_two_days::clicker_papik_irl_punch_right };

/// «одиночество»: the boss after «переезд», on a page of his own, so the one who lost replays him from the history
/// (his card there) without «переезд» and the talk before him. Beaten after the airbrush: «читериш?».
Scene<clicks::Outcome> aloneFight(Ledger& L) {
    minigame(true, "Одиночество", MinigameBy::PAPIK);
    page();
    music("fear_alone");   // on the beat of the talk's loop: its card waits for it
    const auto fight = co_await clicker({
        .background = img::not_two_days::clicker_irl_room_empty,
        .foe = img::not_two_days::foe_alone,
        .hero = IRL_PAPIK,
        .name = "одиночество",
        .stats = ch7::aloneBase(L),
        .hpBonuses = ch7::aloneBonuses(L),   // Yara's bond, shown before the clock starts
        .damage = float(L.strength),
        .giveUp = "…а, ну его",
        .beaten = "повержено!",
        .swing = {
            { .image = img::not_two_days::foe_alone_windup, .scale = 1.25f, .nameY = 0.5f, .hold = 420ms },
            { .image = img::not_two_days::foe_alone_swing, .scale = 1.05f, .nameY = 0.32f, .hold = 110ms },
            { .image = img::not_two_days::foe_alone_impact, .scale = 1.15f, .nameY = 0.24f, .hold = 90ms },
        },
        .intro = ClickerIntro { .title = "УЕХАТЬ ОТ СВОИХ" },
        .music = "fear_alone",
    });
    minigame(false);
    if (fight == clicks::Outcome::WON) {
        if (ch7::aloneNeedsCheating(L)) achievement(achievements::CHEATIN);   // the home road is beaten honestly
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
        // «Абонемент» (05_beforeparty/07_gym): her mornings paid six months ahead, the punch
        if (L.moments.has(Moment::PAPIK_BOUGHT_HALF_YEAR_GYM_MEMBERSHIP)) {
            lines << ClickerLine { .text = "ты полгода вперёд оплатил. сам.", .layers = { { .stem = "theme", .level = 1 } } };
            lines << ClickerLine { .text = "она тебя каждое утро в семь ждёт." };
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
        .foe = img::not_two_days::foe_alone,
        .landing = img::not_two_days::foe_alone_landing,
        .landLayers = { { .stem = "drums", .level = 1 }, { .stem = "riff", .level = 1 } },
        .lines = aloneTalk(L, workshop),
        .fight = "Я ТЕБЯ УЕЕЕБУ!!",
        .backDown = "ладно, ты прав. останусь здесь",
    };
    minigame(true, "Переезд", MinigameBy::PAPIK);
    page();
    music("fear_moscow");   // the clicker restarts it with its card
    auto fight = co_await clicker({
        .background = img::not_two_days::clicker_irl_room_empty,
        .foe = img::not_two_days::foe_moscow,
        .hero = IRL_PAPIK,
        .name = "переезд",
        .stats = ch7::MOVE,
        .damage = float(L.strength),
        .giveUp = "…а, ну его",
        .beaten = "повержен!",
        .swing = {
            { .image = img::not_two_days::foe_moscow_windup, .scale = 1.2f, .nameY = 0.45f, .hold = 420ms },
            { .image = img::not_two_days::foe_moscow_swing, .scale = 1.05f, .nameY = 0.3f, .hold = 110ms },
            { .image = img::not_two_days::foe_moscow_impact, .scale = 1.15f, .nameY = 0.22f, .hold = 90ms },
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
    music("jump");
    page();
    if (fight == clicks::Outcome::WON) {
        L.apply(ch7::OneWayTicket {});
        // the ticket itself on the screen
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.38f }, .zoom = 1.5f, .ignoreValidationErrors = true });   // the screen: checked by the author (2026-11-30)
        // a Saturday: after the Friday, his farewell (Barsuk learns it there). Thursday evening still: Barsuk's «завтра в
        // восемь» at 20:40 comes after it (06_finale/01_friday/Friday.cpp)
        screen(screens7::phone("20:31", { { "Билет оплачен", "Москва · суббота · в один конец · 1 пассажир" } }));
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::not_two_days::papik_bed_phone_irl, .focus = { 0.5f, 0.45f } });
        // the summing-up of the fear boss (author 2026-12-03): overpowered on purpose, and still only a fear
        co_await narrate("Страх потерять своих — настоящий. Только после переезда он проходит быстро: свои остаются на связи.", Point { 0.8f, 0.12f }, 0.36f);
        co_await papik(Say { .text = "В один конец. Насовсем.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
        co_return ch7::Move::TICKET;
    }
    // the fear won: the ticket is not paid, the phone goes face down
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.38f }, .zoom = 1.5f, .ignoreValidationErrors = true });   // the screen: checked by the author (2026-11-30)
    screen(screens7::phone("20:31", { { "Москва · в один конец", "Оплатить" } }));
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::one_shirt::papik_bed_phone_irl_gloom, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…завтра куплю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
    co_return ch7::Move::FEAR_WON;
}

/// The reaction after the bosses (mangaka §7, sequel): he sits up in the dark, the cat; his «взял» to Nika and her joy he
/// does not see; then the hard part, Kuni.
Scene<> afterTicket() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::not_two_days::bed_sit_cat, .focus = { 0.5f, 0.45f } });
    co_await sfx("мрр", Point { 0.8f, 0.55f });   // the cat beside him
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::not_two_days::cat_look, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "кота — с собой.", .kind = BubbleKind::THOUGHT, .at = Point { 0.7f, 0.14f }, .width = 0.4f, .tailAt = Point { 0.95f, -0.05f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    screen(screens7::messenger("Ника", { mine("взял. на субботу. в один конец."), { "Ника", "ты дурак?" }, { "Ника", "…" }, { "Ника", "приезжай." } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.1f });

    page();
    // her side: the joy he does not see, alone in the kitchen
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::not_two_days::nika_kitchen_reply, .focus = { 0.4f, 0.45f }, .zoom = 1.2f });
    co_await nika(Say { .text = "…дурак.", .kind = BubbleKind::WHISPER, .at = Point { 0.7f, 0.2f }, .width = 0.16f, .tailAt = Point { 0.42f, 0.35f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::not_two_days::bed_sit_cat, .focus = { 0.48f, 0.35f }, .zoom = 1.7f });
    co_await papik(Say { .text = "Теперь — самое трудное.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.25f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.35f } });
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
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::one_shirt::bag_phone, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "Гребаную майку сними, чёрную рубашку возьми.", .at = Point { 0.45f, 0.25f }, .width = 0.38f, .tailAt = Point { 0.224f, 0.396f } });
    co_await kuni(Say { .text = "Чтоб было что надеть, когда живой, а не в чём хоронить.", .at = Point { 0.415f, 0.76f }, .join = true, .width = 0.38f, .tailAt = Point { 0.45f, 0.25f } });

    // the price of the ticket (ch7::OneWayTicket, KUNI_SELF_PRICE): he is packed, the call is over, she is alone at the mirror
    // of a mansion that will be empty, and she turns «там я дышу» on herself. Her own thoughts (kuni_proxy, 2026-12-08),
    // cut to the bubbles. Art to do (spec in the «xxx» proposal, for docs/art/05_beforeparty/10_not_two_days.md): nt_k_mirror,
    // nt_k_mirror_close;
    // phone_irl_kuni_hurt stands in
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "С ней он «дышит».", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.14f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.3f } });
    co_await kuni(Say { .text = "А со мной что — задыхается?", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.7f }, .join = true, .width = 0.24f, .tailAt = Point { 0.8f, 0.14f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.32f }, .zoom = 2.f });
    co_await kuni(Say { .text = "Я что, душила его всё это время?", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.42f, 0.4f } });
}

}   // namespace

Scene<ch7::Move> c7MoscowRelocation(Ledger& L) {
    music("nika_call");
    // the call right after her «тык» (NotTwoDays.cpp): she asks first, then hears what she has asked
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::one_shirt::nika_call_flat_smile_close, .focus = { 0.5f, 0.3f }, .zoom = 1.f });
    co_await nika(Say { .text = "приезжай ещё.", .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.6f, 0.35f } });
    co_await nika(Say { .text = "только не на два дня.", .at = Point { 0.78f, 0.62f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.2f } });
    // her side: she did not know she wanted it until she said it (docs/characters/nika «две чашки»)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::not_two_days::nika_kitchen_said, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "…я это вслух сказала?", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.45f, 0.35f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::irina::papik_face2_flat, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "ты сейчас про переезд?", .at = Point { 0.17f, 0.55f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.75f } });
    panel({ .rect = { 0.45f, 0.36f, 0.55f, 0.64f }, .bg = img::one_shirt::nika_call_flat_serious_close, .focus = { 0.5f, 0.5f }, .zoom = 1.3f });
    co_await nika(Say { .text = "ага. страшно?", .at = Point { 0.78f, 0.2f }, .tailAt = Point { 0.55f, 0.35f } });
    panel({ .rect = { 0, 0.36f, 0.45f, 0.64f }, .bg = img::yara_garage::papik_face2_flat_gloom, .focus = { 0.6f, 0.4f }, .zoom = 1.5f });
    co_await papik(Say { .text = "пиздец.", .at = Point { 0.28f, 0.1f }, .tailAt = Point { 0.38f, 0.25f } });
    // «Переехать» runs away from the cursor three times: he breaks himself
    const auto talk = co_await chooseRunaway<ch7::MoveTalk>(L, {
        { .text = "«Переехать»", .pick = ch7::MoveStep {} },
        { .text = "«не сейчас»", .pick = ch7::MoveNotNow {} },
    }, { .text = "«Переехать»", .dodges = 3 });
    if (std::holds_alternative<ch7::MoveNotNow>(talk)) {
        co_await papik(Say { .text = "не сейчас", .at = Point { 0.28f, 0.92f }, .tailAt = Point { 0.45f, 0.8f } });
        co_return ch7::Move::NOT_NOW;
    }
    co_await papik(Say { .text = "Переехать.", .at = Point { 0.28f, 0.92f }, .tailAt = Point { 0.45f, 0.8f } });
    const auto move = co_await moveFight(L);
    if (move != ch7::Move::TICKET) co_return move;
    co_await afterTicket();
    co_await tellKuniMove(L);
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

// the same with Yara close (papikBondToYara 6 of ch7::yaraBondMaxAtAlone): «одиночество» shows its Yara bonus and grows by it
KN_SANDBOX(c7_nika_move_yara) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    L.bonds.papikBondToYara = 6;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.strength = story::Strength::START + story::Strength::LAZINESS + story::Strength::AWKWARDNESS;
    co_await story::c7MoscowRelocation(L);
}
