// 7.9 «Не на два дня», the bosses: Saturday night, the day after the party (Saturday.cpp c7Saturday after «Переехать»).
// «переезд» and «одиночество» on the arena of his room, on both routes; «одиночество» lands after «переезд» and talks
// (ClickerSequel). Only both beaten buy the ticket «в один конец» for the Sunday; lost, let win or «ладно, ты прав» — the
// fear won. After the party, not before it (owner, 2026-12-14): the talk quotes the night before, so switching from Yara to
// Nika costs a fight.
// The scene lives in this folder because the story plays it right before «Утро» (story/src/story/README.md rule 8); the
// events stay in beforeparty::not_two_days and the pictures are Thursday's (img::not_two_days): one story line.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/Achievements.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/10_not_two_days/Images.h"
#include "story/05_beforeparty/05_one_shirt/Images.h"

#include <AUI/Thread/AFuture.h>

using namespace kn;
using namespace std::chrono_literals;

namespace story {

namespace {

/// The IRL Papik on the arena of his room, from behind (ClickerArgs::hero).
const ClickerFigure IRL_PAPIK { .image = img::not_two_days::clicker_papik_irl, .hitLeft = img::not_two_days::clicker_papik_irl_punch_left,
                                .hitRight = img::not_two_days::clicker_papik_irl_punch_right };

/// His lines on the clock when he is made too strong on purpose (aloneOverpowered: the workshop's trap, the autoclicker's
/// return), the author's (2026-12-18): at 40 and 20 seconds left, mocking the hand that is not fast enough, hurt by the
/// one that is.
AVector<ClickerTaunt> aloneTaunts(const Ledger& L) {
    if (!beforeparty::not_two_days::aloneOverpowered(L)) return {};
    return {
        { .at = 40, .losing = "я тебя не чувствую", .winning = "больно..." },
        { .at = 20, .losing = "ты не одолеешь меня", .winning = "как ты..." },
    };
}

/// The epic stem of fear_alone: earned by the pace where he is made too strong (the workshop), there at once where an
/// honest hand beats him (home).
AVector<StemLevel> aloneEpicAtOnce(const Ledger& L) {
    if (beforeparty::not_two_days::aloneNeedsCheating(L)) return {};
    return { { .stem = "epic", .level = 1 } };
}
AVector<AString> aloneEpicOnPace(const Ledger& L) {
    if (!beforeparty::not_two_days::aloneNeedsCheating(L)) return {};
    return { "epic" };
}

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
        .stats = beforeparty::not_two_days::aloneBase(L),
        .hpBonuses = beforeparty::not_two_days::aloneBonuses(L),   // Yara's bond, shown before the clock starts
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
        // the workshop's trap: the card's drop, then a sad base, the first try is lost by hand to it; the whole band only
        // while his hand would beat him in time. At home he is beaten anyway: the whole band from the card (author 2026-12-18)
        .paceStems = aloneEpicOnPace(L),
        .musicLayers = aloneEpicAtOnce(L),
        .taunts = aloneTaunts(L),
    });
    minigame(false);
    if (fight == clicks::Outcome::WON) {
        if (beforeparty::not_two_days::aloneNeedsCheating(L)) achievement(achievements::CHEATIN);   // the home road is beaten honestly
        L.apply(beforeparty::not_two_days::AloneBeaten {});
    }
    co_return fight;
}

/// The talk of «одиночество» on the arena after «переезд» is down (ClickerSequel): the lines are the author's (2026-11-25;
/// Barsuk and the party on every road, the owner, 2026-12-14: the boss names what the reader saw the night before); the
/// music grows with it, stem by stem, and stays calm (the author, 2026-12-18: he talks him out of it, he does not threaten).
/// Without the workshop he quotes nothing of it.
AVector<ClickerLine> aloneTalk(const Ledger& L, bool workshop) {
    const bool atTheParty = L.parties > 0;
    AVector<ClickerLine> lines;
    if (workshop) {
        lines << ClickerLine { .text = "ты же пошёл на аэрографию." };
        lines << ClickerLine { .text = "ты сделал над собой огромное усилие." };
        if (L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)) {
            lines << ClickerLine { .text = "ты же пересилил себя, чтобы заговорить с Ярой.", .layers = { { .stem = "theme", .level = 1 } } };
        }
        // «Абонемент» (05_beforeparty/07_gym): her mornings paid six months ahead, the punch
        if (L.moments.has(Moment::PAPIK_BOUGHT_HALF_YEAR_GYM_MEMBERSHIP)) {
            lines << ClickerLine { .text = "ты полгода вперёд оплатил. сам.", .layers = { { .stem = "theme", .level = 1 } } };
            lines << ClickerLine { .text = "она тебя каждое утро в семь ждёт." };
        }
    } else {
        // the home route has no workshop to quote: what he has just won back without it (the door, his mum)
        lines << ClickerLine { .text = "ты же только начал выходить из дома." };
        lines << ClickerLine { .text = "мама звонит, и ты берёшь трубку." };
    }
    // the night before, on both roads: the party he was at, and Barsuk with his Fridays
    if (atTheParty) lines << ClickerLine { .text = "вчера был тусич. все свои." };
    lines << ClickerLine { .text = "Барсук там один останется. по пятницам.", .layers = { { .stem = "theme", .level = 1 } } };
    lines << ClickerLine { .text = "ты хочешь это..." };
    lines << ClickerLine { .text = "...потерять?" };
    lines << ClickerLine { .who = ClickerLine::Who::HERO, .text = "замолчи!", .layers = { { .stem = "theme", .level = 0.6f } } };
    lines << ClickerLine { .text = "Останься в своём городе.", .layers = { { .stem = "theme", .level = 1 } } };
    lines << ClickerLine { .text = "Тебе же придётся привыкать к новому городу." };
    return lines;
}

/// After «переезд» is down, on the arena of his room (ClickerArgs::sequel): the boss music he hears, «одиночество» lands
/// and talks (`talk`), and he answers with one of the two buttons. Fought on: black at once, aloneFight's card on its beat.
AFuture<clicks::Outcome> aloneLands(ClickerArena& arena, AVector<ClickerLine> talk) {
    arena.music("fear_moscow_talk");    // on the end hit of the fight's music, all its stems off
    co_await AThread::asyncSleep(3s);   // «переезд» sinks, then the empty arena
    co_await arena.say({ .who = ClickerLine::Who::HERO, .text = "Почему я слышу музыку босса?",
                         .layers = { { .stem = "pulse", .level = 1 } }, .fade = 2500ms, .read = 1200ms });
    co_await arena.land({ .foe = img::not_two_days::foe_alone, .landing = img::not_two_days::foe_alone_landing,
                          .layers = { { .stem = "pad", .level = 1 } } });
    for (auto& line : talk) co_await arena.say(std::move(line));
    co_return co_await arena.choose({ .fight = "Я ТЕБЯ УЕЕЕБУ!!", .backDown = "ладно, ты прав. останусь здесь" });
}

}   // namespace

/// «переезд» in the way (a clicker, author 2026-11-25). Beaten, the one after him lands and talks (ClickerSequel) on both
/// routes, and only beating him too buys the ticket «в один конец». Lost, let win or «ладно, ты прав»: the fear won.
Scene<beforeparty::not_two_days::Move> c7MoveFight(Ledger& L) {
    const auto workshop = KN_WHY(L.moments.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    minigame(true, "Переезд", MinigameBy::PAPIK);
    page();
    music("fear_moscow");   // the clicker restarts it with its card
    auto fight = co_await clicker({
        .background = img::not_two_days::clicker_irl_room_empty,
        .foe = img::not_two_days::foe_moscow,
        .hero = IRL_PAPIK,
        .name = "страх переезда",
        .stats = beforeparty::not_two_days::MOVE,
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
        .sequel = [talk = aloneTalk(L, workshop)](ClickerArena& arena) { return aloneLands(arena, talk); },
    });
    minigame(false);
    if (fight == clicks::Outcome::WON || fight == clicks::Outcome::FIGHT_ON || fight == clicks::Outcome::BACK_DOWN) {
        L.apply(beforeparty::not_two_days::MoveBeaten {});
    }
    if (fight == clicks::Outcome::FIGHT_ON) fight = co_await aloneFight(L);
    music("jump");
    page();
    if (fight == clicks::Outcome::WON) {
        L.apply(beforeparty::not_two_days::OneWayTicket {});
        // the ticket itself on the screen
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.5069f, 0.3166f }, .zoom = 2.4607f, .ignoreValidationErrors = true });   // the screen: checked by the author (2026-11-30)
        // the Sunday: the morning after this Saturday night is «Утро» (Chapter8.cpp), and he is gone
        screen(screens::invitation::phone("22:40", { { "Билет оплачен", "Москва · воскресенье · в один конец · 1 пассажир" } })); screenArea({ 0.4209f, 0.2283f, 0.172f, 0.5148f });
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::not_two_days::papik_bed_phone_irl, .focus = { 0.5f, 0.45f } });
        co_await papik(Say { .text = "В один конец. Насовсем.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
        co_return beforeparty::not_two_days::Move::TICKET;
    }
    // the fear won: the ticket is not paid, the phone goes face down
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.38f }, .zoom = 1.5f, .ignoreValidationErrors = true });   // the screen: checked by the author (2026-11-30)
    screen(screens::invitation::phone("22:40", { { "Москва · в один конец", "Оплатить" } })); screenArea({ 0.42f, 0.2035f, 0.172f, 0.5345f });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::one_shirt::papik_bed_phone_irl_gloom, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…потом куплю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
    co_return beforeparty::not_two_days::Move::FEAR_WON;
}

}   // namespace story

KN_SANDBOX(c7_move_fight) {
    story::Ledger L;
    L.strength = story::Strength::START;
    co_await story::c7MoveFight(L);
}

// with the workshop and Yara behind him: «переезд», then «одиночество» lands and talks
KN_SANDBOX(c7_move_fight_workshop) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.strength = story::Strength::START + story::Strength::LAZINESS + story::Strength::AWKWARDNESS;
    co_await story::c7MoveFight(L);
}

// the same with Yara close (papikBondToYara 6 of beforeparty::not_two_days::yaraBondMaxAtAlone): «одиночество» shows its Yara bonus and grows by it
KN_SANDBOX(c7_move_fight_yara) {
    story::Ledger L;
    L.bonds.papikBondToYara = 6;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.strength = story::Strength::START + story::Strength::LAZINESS + story::Strength::AWKWARDNESS;
    co_await story::c7MoveFight(L);
}

// the warmest Yara road with her night the Friday before: both bonuses, ~49 clicks a second, he taunts on the clock
KN_SANDBOX(c7_move_fight_yara_night) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::beforeparty::not_two_days::yaraBondMaxAtAlone;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.moments.add(story::Moment::PAPIK_AND_YARA_WENT_HOME);
    L.strength = story::Strength::START + story::Strength::LAZINESS + story::Strength::AWKWARDNESS;
    co_await story::c7MoveFight(L);
}
