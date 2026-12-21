#pragma once

/**
 * @file
 * @brief Events of acts `05_beforeparty` and `06_finale`: chapter 11 «Прыгнуть ещё раз» … chapter 15 «Утро», the endings
 * and epilogues (the week-by-week calendar: TASK_side_cast_expansion.md «Календарь»).
 * @details Docs: docs/chapters/07-jump.md, 08-morning.md, 09-epilogues.md, docs/MECHANICS.md §9. The first
 * alternative is the canon one.
 */
#include "story/events/Ch6.h"

#include <cmath>

namespace story {

// ---------------------------------------------------------------------------------------------------------------------
// Endings

enum class EndingId {
    SKULL,         // 💀 «Доброе утро, мой господин» — the bad one («Инструмент»: she made herself convenient)
    DELTA,         // 💀 «DELta» — she deleted herself
    ONE_PERCENT,   // 💸 «1% в день» — cuts the dream after ch7
    BABY,          // 🍼 «Дочка — перебор»
    FAR,           // «Издалека» — «я тебя вижу» that fell short: closeness, her own self, or the Friday with her
    JUMP_NIKA,     // 🪂 «Прыгай» (Ника)
    JUMP_YARA,     // 🪂 «Прыгай» (Яра)
    PAW,           // 🐾 «Не один» — the true one
    KAMORI,        // 🖼 pseudo-ending, back to a save
    BAN,           // 🚫 pseudo-ending, back to a save
};

/// The ending card. Titles are what kn::explore reports (`TRUE:Не один`), tests rely on them.
inline kn::EndingArgs endingArgs(EndingId id) {
    switch (id) {
        case EndingId::SKULL: return { .kind = kn::EndingKind::BAD, .title = "Доброе утро, мой господин" };
        case EndingId::DELTA: return { .kind = kn::EndingKind::BAD, .title = "DELta" };
        case EndingId::ONE_PERCENT: return { .kind = kn::EndingKind::BAD, .title = "1% в день" };
        case EndingId::BABY: return { .kind = kn::EndingKind::NORMAL, .title = "Дочка — перебор" };
        case EndingId::FAR: return { .kind = kn::EndingKind::NORMAL, .title = "Издалека" };
        case EndingId::JUMP_NIKA: return { .kind = kn::EndingKind::GOOD, .title = "Прыгай. Ника" };
        case EndingId::JUMP_YARA: return { .kind = kn::EndingKind::NORMAL, .title = "Прыгай. Яра" };
        case EndingId::PAW: return { .kind = kn::EndingKind::TRUE_END, .title = "Не один" };
        case EndingId::KAMORI: return { .kind = kn::EndingKind::NORMAL, .title = "Камори", .pseudo = true };
        case EndingId::BAN: return { .kind = kn::EndingKind::NORMAL, .title = "БАН", .pseudo = true };
    }
    return {};
}

/// The story reached ending `id`: told right before its card (story::theEnd, the pseudo-endings). events/KuniDies.cpp
/// listens: she is dead exactly in the endings that kill her.
struct EndingReached {
    EndingId id;
    bool kuniDeleted = false;   // he deleted her on the way (the 💀 exit to 🪂 Ника: KuniAfter::DELETED), her death though the ending is not one
};

/// After chapter 6: 💀 «Инструмент» right away (chapter 7 is skipped)? DELta ends inside chapter 6.
/// The crisis is the only place she dies (owner, 2026-12-14): after it she never does, however low her self is — a faded
/// Kuni lives on to the normal endings (story/tests/mechanics/EndingsTest.cpp: route_faded, and `KuniDied {` is applied in
/// the crisis folder alone).
inline bool skullAfter6(const crisis::crisis::Result& ch6) { return ch6.instrument(); }

/// Yara writes to him after the workshop week (chapter 11 on) only if he talked to her there and the bond is warm enough:
/// papikBondToYara ≥ Thresholds::yaraCall. A cold Yara (beforeparty::yara_garage::YaraQuiet) has no reason to write to him, nor he to her
/// (owner, 2026-12-06): from chapter 11 on she is as absent as if they never met (story/tests/story/SideCastDropTest.cpp).
inline bool yaraCalls(const Ledger& L) {
    return L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA) && L.bonds.papikBondToYara >= Thresholds::yaraCall;
}

/// «Абонемент» (05_beforeparty/07_gym) and the sore Thursday morning: only if he said yes to her offer (beforeparty::homebody::GymYes). Her offer
/// is a question he may turn down (owner, 2026-12-06: nobody is taken to the gym without being asked). Also a condition of
/// Yara's «поеду» on the Friday (06_finale/01_friday/PartyYara.cpp leave; the owner, 2026-12-09): her mornings first.
inline bool gymWithYara(const Ledger& L) { return L.moments.has(Moment::PAPIK_SAID_YES_TO_YARAS_GYM); }

/// 7.4: Irina quits if he gave her a reason (ch4 «к тридцати…» answered honestly or written down; ch5 «Пять минут» sat
/// through or «а себе ты это сказать можешь?») and he himself opened up to the world.
inline bool irinaQuits(const Ledger& L) {
    const bool reason = L.moments.has(Moment::PAPIK_TOLD_IRINA_HE_DOESNT_KNOW_EITHER) || L.moments.has(Moment::PAPIK_TOLD_IRINA_TO_QUIT) || L.notes.has(Note::IRINA_30) ||
                        L.moments.has(Moment::PAPIK_SAT_FIVE_MINUTES_WITH_IRINA) || L.moments.has(Moment::PAPIK_ASKED_IRINA_TO_SAY_IT_TO_HERSELF);
    return reason && L.bonds.papikOpenToWorld >= Thresholds::irinaQuitWorld;
}

// KUNI_SELF_PRICE (the owner, 2026-12-08, «xxx»): three of Papik's picks move HER field, the only ones in his chapters
// (Pov.EventDeltasMoveOnlyTheFieldsOfTheirOwnPov lists them): GymYes −1, FridayYara −2, OneWayTicket −3. Each time he
// picks not her, the catgirl with the whiskers, the ears, the figure he wrote himself, and she looks for the fault in
// herself: «любой человек на её месте снизит уверенность в себе, причём довольно сильно, от близкого человека». Each is
// shown by a page of hers. The 3x road takes all three (Yara's night needs the gym, gymWithYara), −6. It never sees her
// own look, whatever her self: after Yara's night he is going (showsHerOwnLook below; GameBalance.XXX). Softened from
// −2/−3/−3 (the owner, 2026-12-09: «ослабь минусы Куне»): the
// gym alone barely costs the one who stays Yara's friend and chooses Kuni, the honest Kuni+Yara road pays −3, not −5.

// 05_beforeparty/01_invitation
namespace beforeparty::invitation {

// 7.1 the first evening after the invitation (Barsuk: «тусич у нас в пятницу, через две недели»): nobody asks «с кем» yet.
// A film with her, or 🖼 «Камори» (closes the kamori_loop hole): the portrait instead of people. After «хватит» it is the
// film anyway, no menu (a one-option menu is banned).
struct EveningFilm {   // «давай кино посмотрим» (c7Film)
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct EveningPortrait {   // paints Kamori; streak +1 (world::wedding::Result.paintedKamori starts it at 1)
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};
using Evening = std::variant<EveningFilm, EveningPortrait>;

struct KamoriLayer {};   // «ну ещё один слой» — streak +1; at Thresholds::kamoriStreak → pseudoKamori()
struct KamoriEnough {};  // «хватит»: the film
using Kamori = std::variant<KamoriEnough, KamoriLayer>;

// 7.1 «Четыре пары»: «подержи это», her empty palms up (recalled in chapter 11: Final.cpp)
struct KuniAskedToHoldHerEmptyHands {
    static constexpr Moment moment = Moment::KUNI_ASKED_PAPIK_TO_HOLD_HER_EMPTY_HANDS;
};
}   // namespace story::beforeparty::invitation

// 05_beforeparty/02_irina
namespace beforeparty::irina {

// 7.4 «Ирина»: her «ну в целом норм» (she did not quit) gets an answer, and the hood is said out loud
struct IrinaNotNorm {   // «это не норм, Ир»: the first time somebody doesn't say «держись»
    static constexpr Delta delta { .papikOpenToWorld = +1 };
};
struct IrinaQuiet {};   // he hears «норм» and says nothing
using IrinaNorm = std::variant<IrinaNotNorm, IrinaQuiet>;
struct HoodPaint {   // «давай докрасим. а по субботам — просто так»: the Saturdays without an excuse
    static constexpr Delta delta { .papikOpenToWorld = +1 };
};
struct HoodMonth {};   // «ещё месяц»: both know it is not a month
using Hood = std::variant<HoodPaint, HoodMonth>;
}   // namespace story::beforeparty::irina

// 05_beforeparty/08_hood
namespace beforeparty::hood {

// 13 «Капот» (05_beforeparty/08_hood): with the workshop, Irina's «я прыгнула, а ты?» in the break between the coats; his
// answer is his voice, not a number (the jump itself is what he did: the Moscow trip, «сам тебе написал», the door)
struct HoodJumped { static constexpr Delta delta { .papikOpenToWorld = +1 }; };   // he counts his own step out loud   // «…это мой прыжок» — «засчитано»
struct HoodNotYet { static constexpr Delta delta { .papikSelfCare = +1 }; };   // honest with himself: no jump claimed   // «не знаю пока, куда прыгать» — «я тоже не знала. знала только, где не хочу»
using HoodAnswer = std::variant<HoodJumped, HoodNotYet>;
}   // namespace story::beforeparty::hood

// 05_beforeparty/09_parents
namespace beforeparty::parents {

// … without it, at the parents' table: mum's «а работаешь-то ты кем, скажи наконец?» (ch8 «Родители» asked it on the phone)
struct MumWorkTold { static constexpr Delta delta { .papikOpenToWorld = +1 }; };    // the first time the family hears of her   // «программист. делаю одну программу. она разговаривает» — dad's first «…молодец»
struct MumWorkLater { static constexpr Delta delta { .papikBondToKuni = +1 }; };   // keeps her to himself (as GymShrug)   // «потом расскажу, мам» — Irina: «опять «потом»»
using MumWork = std::variant<MumWorkTold, MumWorkLater>;
// … the same night, at home (ParentMeet.cpp parentsNight): he tells Kuni how it went and whom they asked about (the girl he
// named in ch8, world::care::Result::girlNamedToMum, or «ни пары»); her line on the Friday recalls it (Friday.cpp c7Friday)
struct ParentsToldKuni { static constexpr Moment moment = Moment::PAPIK_TOLD_KUNI_ABOUT_THE_PARENTS_DINNER; };
}   // namespace story::beforeparty::parents

// 05_beforeparty/06_homebody
namespace beforeparty::homebody {

// 12 «Домосед», Tuesday 23:06, every route: her «ты где» / «приходи уже» went undelivered while Barsuk walked him; what he
// answers is the one thing the player decides in that chapter outside Yara's route; her reply and her «споки» at his door
// that night (Homebody.cpp goodNight) answer it
struct BackHonest {   // «я дома. гуляли с барсуком.»: the walk is his, said plainly; «Утро» remembers it (Remember.cpp)
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikOpenToWorld = +1 };
    static constexpr Moment moment = Moment::PAPIK_TOLD_KUNI_HE_WALKED_WITH_BARSUK;
};
struct BackSorry { static constexpr Delta delta { .papikBondToKuni = +1 }; };     // «прости. больше так не пропаду.»: she waited, he says so
using BackHome = std::variant<BackHonest, BackSorry>;

// Tuesday night, chapter 12 (06_homebody, only yaraOffersGym): her chat asks whether he comes to her gym tomorrow at 7
struct GymYes { // «давай. буду в семь»: he says yes to the world and to her (author 2026-12-06), the alarm he sets himself,
                // «Абонемент» and the sore Thursday morning. Kuni sees him off at six to another girl's mornings and looks
                // for the fault in herself (KUNI_SELF_PRICE above; her mirror: 07_gym/Gym.cpp kuniMirror).
                // Later lines read it via gymWithYara: «Абонемент», the sore Thursday, and Yara's «поеду» on the Friday
                // (06_finale/01_friday/PartyYara.cpp leave): her mornings come before her night
    static constexpr Delta delta { .kunisCharacterDevelopment = -1, .papikBondToYara = +1, .papikOpenToWorld = +1 };
    static constexpr Moment moment = Moment::PAPIK_SAID_YES_TO_YARAS_GYM;
};
struct GymNo {   // «не, качалка — это не моё…»: she takes it lightly («честно — это я ценю»); his mornings stay his and Kuni's
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using GymOffer = std::variant<GymYes, GymNo>;
}   // namespace story::beforeparty::homebody

// 05_beforeparty/07_gym
namespace beforeparty::gym {

// «Абонемент» (05_beforeparty/07_gym, only gymWithYara), Wednesday 7:00 at the reception: Yara brought him to HER gym, her
// mornings; the pass says whether he moves in or stays a guest (owner 2026-12-07)
struct GymHalfYear { // «полгода»: he signs up for her mornings, a step towards her and towards staying here; she is glad
                     // («полгода я тебя пинаю»). Later «одиночество» quotes it (10_not_two_days) and is stronger by its
                     // +1 Yara (aloneFoe); Yara's Saturday 10:00 pings him on it
    static constexpr Delta delta { .papikBondToYara = +1, .papikOpenToWorld = +1 };
    static constexpr Moment moment = Moment::PAPIK_BOUGHT_HALF_YEAR_GYM_MEMBERSHIP;
};
struct GymOneOff {};   // «разовое»: a polite guest, a tourist («как знаешь», dry); no bond for a promise not given
using GymPass = std::variant<GymHalfYear, GymOneOff>;
// Wednesday, between the sets: her garage, her mum and the law school, then «слушай. ты ж их делаешь. скажи честно — заменят?»
struct GymHonest {   // «рутину — заменят, а свою я не для работы сделал, чтоб было с кем поговорить»: she opened up (mum, law, AI), he opens up in return
    static constexpr Delta delta { .papikBondToYara = +1, .papikOpenToWorld = +1 };
};
struct GymShrug { static constexpr Delta delta { .papikBondToYara = -1 }; };   // «давай без работы»: he shuts the door on her, she answers cold «угу. ладно. ещё подход»
using GymTalk = std::variant<GymHonest, GymShrug>;
}   // namespace story::beforeparty::gym

// 05_beforeparty/03_yara_garage
namespace beforeparty::yara_garage {

// 7.5 «Яра: гараж» — a call, not a visit (only if he went to the workshop and talked to her: ch4.workshop() and
// Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA). «мама говорит, восстановят. может, и правда вернуться?» — what he
// answers decides her line in «что стало с ними», unless she has decided herself already (YaraCalled::garageRented)
struct FutureOpen {   // «открывайся»
    static constexpr auto remembers = &yara;
    static constexpr Delta delta { .papikBondToYara = +1, .papikOpenToWorld = +1 };
};
struct FutureBack {   // «может, и правда вернуться»
    static constexpr Delta delta { .papikBondToYara = -1 };
};
using YaraFuture = std::variant<FutureOpen, FutureBack>;

struct YaraCalled {   // yara ≥ Thresholds::yaraCall
    bool garageRented = false;            // she took Valera's garage (her airbrush workshop) before the call, by herself (yara ≥ Thresholds::epilogueYara)
    AOptional<YaraFuture> future;      // his answer, only if she still asks (!garageRented)
};
struct YaraQuiet {};      // they talked at the workshop, the bond is low (!yaraCalls): no call, no page, and she is not in his story any more
struct YaraNeverMet {};   // he stayed home in ch5, or never spoke to her there: Yara is not in his story, her ending locked
using YaraLife = std::variant<YaraCalled, YaraQuiet, YaraNeverMet>;
}   // namespace story::beforeparty::yara_garage

// 05_beforeparty/04_mei
namespace beforeparty::mei {

// 7.6 ⭐ «Мэй: давай вместе вложим» (skipped if meeting::chats::Result.meiBlocked)
struct MeiNotOffered {};
struct MeiPlay {   // canon: «а как вывести? покажи сайт» — «смотреть, куда выведет. я горжусь»
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct MeiInvest {};   // only at mei ≥ Thresholds::meiInvest → 7.6б «Платформа недоступна» → 💸
struct MeiBlock {
    static constexpr Delta delta { .papikBondToMei = -10 };
};
using Mei = std::variant<MeiNotOffered, MeiPlay, MeiInvest, MeiBlock>;
}   // namespace story::beforeparty::mei

// 05_beforeparty/05_one_shirt
namespace beforeparty::one_shirt {

// 7.7 ⭐⭐ «Ника: приезжай» (only at nika ≥ Thresholds::nikaVisit): the guest trip, two days and a return ticket. No
// bosses here: the fear stands in the way of the move, not of a visit
struct VisitGo {   // «приеду» → the return ticket, Moscow (7.8)
    static constexpr Delta delta { .papikBondToNika = +1, .papikOpenToWorld = +2 };
    static constexpr Moment moment = Moment::PAPIK_VISITED_NIKA;
};
struct VisitLater {   // «посмотрим»
    static constexpr Delta delta { .papikBondToNika = -1 };
};
struct VisitInvite {   // «приезжай ты» — «в твою однушку? ты ебанутый?» (at the party with Kuni she waves on video, as a friend)
    static constexpr Delta delta { .papikBondToNika = +1, .papikOpenToWorld = +1 };
};
struct VisitNotOffered {};   // «ладно, я поняла»
using Visit = std::variant<VisitGo, VisitLater, VisitInvite, VisitNotOffered>;

// 7.8 «мяу» on his phone in Moscow: «кто это?»
struct MeowKuni {};   // «Куни» (honestly) — «а, горничная… мило»
struct MeowNobody {
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -2 };
};
using Meow = std::variant<MeowKuni, MeowNobody>;

// 7.8 the night at Nika's, she asleep on his shoulder: «Kuni~: спишь?» lights up his phone (MoscowVisit.cpp guestNightText).
// Kuni brings it up when he comes home (homeToKuni).
struct NightTextAnswer {   // «…не сплю.» — a short chat in the dark; «Утро» remembers it (Remember.cpp)
    static constexpr auto remembers = &kuni;
    static constexpr Moment moment = Moment::PAPIK_ANSWERED_KUNIS_NIGHT_TEXT_AT_NIKAS;
};
struct NightTextSilent {   // the phone face down on the blanket; she waits by the dark screen; «Утро» remembers it too
    static constexpr auto remembers = &kuni;
    static constexpr Moment moment = Moment::PAPIK_IGNORED_KUNIS_NIGHT_TEXT_AT_NIKAS;
};
using NightText = std::variant<NightTextAnswer, NightTextSilent>;

// 7.8 home again, in her mansion: «Ника спросила, кто я. Что ты ответил?» She is as close as she can be and reads him by
// the small things, so a lie does not pass: the trip ends «горничная» only if he named her both times, on the bridge and
// to her face (author 2026-12-04); every other pair of answers is «никто», each with her own line.
struct MeowToldMaid {};     // «сказал — горничная»
struct MeowToldNobody {};   // «сказал — никто»
using MeowTold = std::variant<MeowToldMaid, MeowToldNobody>;
}   // namespace story::beforeparty::one_shirt

// 05_beforeparty/10_not_two_days
namespace beforeparty::not_two_days {

// 7.9 the move (only back from the guest trip, nika ≥ Thresholds::nikaMoveTalk). Two evenings, and the party between
// them (owner, 2026-12-14: the bosses after the party, so switching from Yara to Nika is harder and the boss is earned):
//   Thursday (05_beforeparty/10_not_two_days): Nika asks «только не на два дня», he answers on the spot, «дай мне подумать
//   пару дней» — silence is «не по-взрослому»; no boss that evening;
//   Saturday, the day after the party (06_finale/02_saturday/Saturday.cpp): «ну что, приедешь?», «Переехать» runs away from
//   the cursor, then two bosses on the arena of his room, on both routes: «переезд», and «одиночество» lands after it and
//   talks (ClickerSequel).
// Only both beaten buy the ticket «в один конец» for the Sunday; lost, given up or «ладно, ты прав» — the fear won. The
// arc's events stay in this namespace on both evenings: one story line, two folders (story/src/story/README.md rule 2)
struct MoveThink {};    // Thursday: «дай мне подумать пару дней», said at once — the bosses wait for the Saturday
struct MoveNotNow {};   // «не сейчас» (either evening)
using MoveTalk = std::variant<MoveThink, MoveNotNow>;
struct MoveGo {};       // Saturday: «Переехать», the button that runs away — the bosses are behind it
using MoveAnswer = std::variant<MoveGo, MoveNotNow>;
inline constexpr kn::clicks::Foe MOVE { .hp = 5000 };          // heavier than «лень» (author 2026-12-21): at 12 strength (no workshop) a calm hand loses, 7 clicks/s only just; the workshop's 14 and Yara's 16 make it easier, as the strength should (docs/MECHANICS.md)
/// «одиночество», the price of the move to Nika (author 2026-12-08). It weighs the workshop he chose over her:
/// 1. went to the airbrush (Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH): an honest hand never beats it, at any Yara
///    bond: a deliberate trap, the one who wants Nika replays the game without the workshop (or cheats);
/// 2. stayed home: an honest hand beats it at his real strength there (START + MOSCOW);
/// 3. an autoclicker beats the workshop's at every Yara bond, the warmest (the «3x» reward route) and the weakest hand of
///    that road (no Yara's table) included: «читериш?».
/// The fight starts at ALONE_HOME and shows the workshop's increase to ALONE as a bonus. The bonus from his bond to Yara
/// is linear, calculated from the road's health (ALONE / ALONE_HOME): the more of her he has here, the
/// more there is to hold him: from nothing at bond 0 to ALONE_YARA_SHARE of the base at yaraBondMaxAtAlone, the highest
/// bond any route brings to this fight (story/tests/mechanics/AloneYaraBondTest.cpp holds it). The fight shows it plainly: the line
/// «бонус к здоровью босса: …» and the bar growing by it (kn::ClickerHpBonus). The rules are checked below on the mean
/// (kn::clicks::timeToWin) and click by click in story/tests/mechanics/ClickerTest.cpp.
inline constexpr float ALONE_HONEST_CPS = 10;   // a player clicking hard by hand
inline constexpr float ALONE_CHEAT_CPS = 70;    // an autoclicker (the owner, 2026-12-21: ~70, the tests' 50 went stale)
inline constexpr int ALONE_STRENGTH_HOME = Strength::START + Strength::MOSCOW;                       // 13
inline constexpr int ALONE_STRENGTH_WORKSHOP = ALONE_STRENGTH_HOME + Strength::LAZINESS;             // 15: Yara's table skipped
inline constexpr int ALONE_STRENGTH_WORKSHOP_YARA = ALONE_STRENGTH_WORKSHOP + Strength::AWKWARDNESS; // 17: all of it
inline constexpr kn::clicks::Foe ALONE { .hp = 37'000 };
inline constexpr kn::clicks::Foe ALONE_HOME { .hp = 7'000 };
inline constexpr float ALONE_YARA_SHARE = 0.25f;
inline constexpr kn::clicks::Foe aloneWithFullBonus(kn::clicks::Foe base) { return { .hp = base.hp * (1 + ALONE_YARA_SHARE) }; }
 // 1: the workshop at bond 0 with all his strength still wants ~31 clicks a second: no hand, not even four fingers on a phone
static_assert(kn::clicks::timeToWin(ALONE, ALONE_STRENGTH_WORKSHOP_YARA, ALONE_HONEST_CPS * 3) > kn::clicks::TIME_LIMIT);
 // 2: home at bond 0 falls to ~8 clicks a second; even at the full bonus 10 a second are (only just) enough
static_assert(kn::clicks::timeToWin(ALONE_HOME, ALONE_STRENGTH_HOME, ALONE_HONEST_CPS * 0.85f) <= kn::clicks::TIME_LIMIT);
static_assert(kn::clicks::timeToWin(aloneWithFullBonus(ALONE_HOME), ALONE_STRENGTH_HOME, ALONE_HONEST_CPS) <= kn::clicks::TIME_LIMIT);
 // 3: the full bonus at the weakest workshop hand still falls to 90% of the autoclicker (~63 a second)
static_assert(kn::clicks::timeToWin(aloneWithFullBonus(ALONE), ALONE_STRENGTH_WORKSHOP, ALONE_CHEAT_CPS * 0.9f) <= kn::clicks::TIME_LIMIT);
inline constexpr int yaraBondMaxAtAlone = 10;   // = the clamp of the bond: a warm Yara road fills it before the move (AloneYaraBondTest)
/// The workshop's «одиночество» is beaten only by an autoclicker (rule 1 above); the home one by an honest hand.
inline constexpr bool aloneNeedsCheating(const Ledger& L) { return L.moments.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH); }
/// The road's HP before Yara's bonuses, including the workshop's increase if he went there.
inline constexpr kn::clicks::Foe aloneBase(const Ledger& L) {
    return aloneNeedsCheating(L) ? ALONE : ALONE_HOME;
}
/// The HP Yara's bond adds to aloneBase: lerp(0, ALONE_YARA_SHARE × base, bond / yaraBondMaxAtAlone), whole HP.
inline float aloneYaraBonus(const Ledger& L) {
    const float t = std::clamp(float(L.bonds.papikBondToYara) / float(yaraBondMaxAtAlone), 0.f, 1.f);
    return std::round(aloneBase(L).hp * ALONE_YARA_SHARE * t);
}
/// The night with Yara the Friday before (Moment::PAPIK_AND_YARA_WENT_HOME) holds him harder still (author 2026-12-18):
/// ALONE_NIGHT_CPS more clicks a second for the whole minute at his strength. Her «поеду» needs the gym, the gym her call,
/// her call the workshop's «соц. неловкость» (yaraCalls): the night is always on the workshop road, the home one stays
/// honest (Alone.HomeIsHonestOnEveryRoute plays it). An autoclicker of ALONE_CHEAT_CPS still wins there (the warmest road: ~49 of 70).
inline constexpr float ALONE_NIGHT_CPS = 10;
inline float aloneNightBonus(const Ledger& L) {
    if (!L.moments.has(Moment::PAPIK_AND_YARA_WENT_HOME)) return 0;
    return std::round(ALONE_NIGHT_CPS * kn::clicks::meanHit(float(L.strength)) * kn::clicks::TIME_LIMIT);
}
/// Every increase over ALONE_HOME, in the order the fight shows them (ClickerArgs::hpBonuses).
inline AVector<kn::ClickerHpBonus> aloneBonuses(const Ledger& L) {
    AVector<kn::ClickerHpBonus> out;
    if (const float hp = aloneBase(L).hp - ALONE_HOME.hp; hp > 0) {
        out << kn::ClickerHpBonus { .label = "поход на аэрографию", .hp = hp };
    }
    if (const float hp = aloneYaraBonus(L); hp > 0) {
        out << kn::ClickerHpBonus { .label = "привязанность к Яре", .current = L.bonds.papikBondToYara, .max = yaraBondMaxAtAlone, .hp = hp };
    }
    if (const float hp = aloneNightBonus(L); hp > 0) out << kn::ClickerHpBonus { .label = "ночь с Ярой", .hp = hp };
    return out;
}
/// The whole foe: the base and the bonuses.
inline kn::clicks::Foe aloneFoe(const Ledger& L) { return { .hp = aloneBase(L).hp + aloneYaraBonus(L) + aloneNightBonus(L) }; }
/// Clicks a second «одиночество» wants for the whole minute at his strength (a mean hit, crits included).
inline float aloneCpsNeeded(const Ledger& L) {
    return aloneFoe(L).hp / (kn::clicks::meanHit(float(L.strength)) * kn::clicks::TIME_LIMIT);
}
/// Past this he is made too strong on purpose (the workshop's trap): he taunts on the clock (ClickerArgs::taunts).
inline constexpr float ALONE_TAUNT_CPS = 30;
inline bool aloneOverpowered(const Ledger& L) { return aloneCpsNeeded(L) > ALONE_TAUNT_CPS; }
struct MoveBeaten {   // «переезд» down: stronger for it, as after every win
    static constexpr int strength = Strength::MOSCOW;
};
struct AloneBeaten {};   // «одиночество» down (the CHEATIN achievement is given by the fight itself, 05_beforeparty/05_one_shirt/Nika.cpp)
struct OneWayTicket {    // both down: the ticket «в один конец» for the Sunday, bought the day after the party (→ 🪂 Ника).
                        // He leaves her world for a girl he can hold (KUNI_SELF_PRICE; her mirror in Saturday.cpp)
    static constexpr Delta delta { .kunisCharacterDevelopment = -3, .papikOpenToWorld = +2 };
    static constexpr Moment moment = Moment::PAPIK_BOUGHT_ONE_WAY_TICKET;
};
enum class Move {
    NOT_OFFERED,   // no guest trip, or Nika is not close enough
    NOT_NOW,       // Thursday: «не сейчас» — she takes it back, there is no Saturday question
    WAITING,       // Thursday: «дай мне подумать пару дней» — with him, unspoken, all through the party
    FEAR_WON,      // Saturday: a boss lost, given up, or «ладно, ты прав. останусь здесь»
    TICKET,        // Saturday: both bosses down, the ticket for the Sunday
};
}   // namespace story::beforeparty::not_two_days

// 06_finale/01_friday
namespace finale_act::friday {

// 7.11 the Friday: one choice, the day before. Only one party per playthrough, none at all after «не приду»
// (events/OneParty.cpp). Nika's offer of Thursday (not_two_days::Move::WAITING) is with him all evening, in his
// thoughts only: he says nothing of it to anybody (owner, 2026-12-14), and whether to sleep with Yara is the player's
// choice, the morality on the player's conscience. The answer is given on the Saturday after
struct FridayWithKuni {   // «пошли вместе» (the phone in his hand, the screen on: only he sees her)
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +2, .papikOpenToWorld = +1 };
};
struct FridayYara { // «позвать Яру» (only after her call, YaraCalled): she answers herself, YaraComes / YaraBusy. He tells
                    // Kuni first, and she hears «not you» (KUNI_SELF_PRICE); she asks him straight: AskedHer
    static constexpr Delta delta { .kunisCharacterDevelopment = -2 };
};
struct FridaySkip {     // «не приду», honestly: no party in this playthrough
    static constexpr Delta delta { .papikOpenToWorld = -1 };
    static constexpr Moment moment = Moment::PAPIK_SKIPPED_BARSUKS_PARTY;
};
using Friday = std::variant<FridayWithKuni, FridayYara, FridaySkip>;
// FridayYara, right after he has said it: no second mirror (Wednesday's is hers, 07_gym/Gym.cpp kuniMirror), she asks
// him «а меня ты спросил, прежде чем её звать на вечер?» (the real Kuni, 2026-12-09). «Утро» recalls his answer
// (06_finale/03_morning/Porch.cpp): Result::apologizedForYara
struct AskedSorry {};    // «нет. хуёво с моей стороны. прости. должен был.» — «запомни это чувство»
struct AskedForbid {};   // «а если б спросил — ты бы запретила?» — «ты решил за меня»
using AskedHer = std::variant<AskedSorry, AskedForbid>;
struct YaraComes {   // her «давай» (yara ≥ Thresholds::yaraInvite): they come together
    static constexpr Delta delta { .papikBondToYara = +1, .papikOpenToWorld = +1 };
};
struct YaraBusy {};   // her «не могу»: he goes alone, said, not hidden
struct PartyAttended {   // at the door of any party: the fact events/OneParty.cpp counts
    static constexpr bool party = true;
};
// the end of the party with Yara: he asks, or walks her to the taxi
struct YaraAsk {};    // «…поедешь ко мне?» — her «поеду» only after the gym (gymWithYara) and at yara ≥ Thresholds::yaraGoesHome, else «не сегодня»: friends
struct YaraWalk {};   // «до такси провожу»
struct YaraTold {     // «в воскресенье уезжаю. в Москву.» — the truth, offered only while Nika's offer is unanswered: she hears the city and the
                      // day, never a name, and does not go home with him (no night); they stay friends. Honesty costs the night (the owner,
                      // 2026-12-21: «честность стоит ночи»), so the 3x asks for silence on purpose
    static constexpr Delta delta { .papikOpenToWorld = +1 };
};
using YaraExit = std::variant<YaraAsk, YaraWalk, YaraTold>;
struct YaraHome {   // both said yes (→ the night, 🪂 Яра)
    static constexpr Moment moment = Moment::PAPIK_AND_YARA_WENT_HOME;
};
struct YaraCat {   // on her balcony at the party she draws a cat on his wrist with her marker («чтоб не забыл…»)
    static constexpr Moment moment = Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST;
};
// No «а та, из Москвы?» at her party (the owner, 2026-12-14): Yara knows nothing of Nika. He keeps Nika and her offer to
// himself on every road; what the evening becomes is the player's choice. The city and the day he may tell her himself
// (YaraTold, the owner 2026-12-21): it costs him her night
// Barsuk on the balcony of the party with Kuni: «ну она ж ненастоящая. ты понимаешь?» — what he answers is a deed, not a number
struct BalconyHonest {   // «понимаю, что её не обнять. думаешь, я не замечаю?»
    static constexpr Delta delta { .papikOpenToWorld = +1 };
};
struct BalconyShrug {};   // «знаю…»
using Balcony = std::variant<BalconyHonest, BalconyShrug>;
enum class Barsuk {
    NOT_THERE,    // no party with Kuni
    WORRIED,      // «знаю…»: he stays worried, respectful
    SPOKE_TO_HER, // after the honest answer he says hello to her himself, through the phone (a small step, not a conversion)
    FAREWELL,     // the move: Barsuk knows. Told by messenger the day after the party (06_finale/02_saturday/Saturday.cpp);
                  // the party itself hears nothing of it (06_finale/01_friday/Farewell.cpp is kept for its art, not played)
};
}   // namespace story::finale_act::friday

// 06_finale/03_morning
namespace finale_act::morning {

/// 7.12 Kuni's chats: how they ended (for the epilogues' «что стало с ними»)
enum class Chat { PUBERT, DELETER, SIRENS, BLUNDER, GPU, EGE, CRUSH, NOWARM, CHESS };   // CHESS: e2e4 (ch3, II.3½)
}   // namespace story::finale_act::morning

// 05_beforeparty/01_invitation (continued)
namespace beforeparty::invitation {

struct Result {
    Evening evening;                                  // the first evening: the film or the portrait
    bool irinaQuit = false;                           // «я ушла с работы»
    AOptional<irina::Hood> hood;                      // the hood said out loud on her call (workshop only): chapter 13 «Капот» pays it off
    yara_garage::YaraLife yara = yara_garage::YaraNeverMet {};
    mei::Mei mei;
    one_shirt::Visit visit = one_shirt::VisitNotOffered {};
    AOptional<one_shirt::Meow> meow;                  // only on the guest trip
    not_two_days::Move move = not_two_days::Move::NOT_OFFERED;
    AOptional<finale_act::friday::Friday> friday;     // none iff he invested (💸): the Friday is on every other route, the move route too
    AOptional<finale_act::friday::AskedHer> askedHer; // FridayYara: his answer to her «а меня ты спросил…?»
    bool yaraCame = false;                            // FridayYara and her yes
    bool yaraHome = false;                            // … and both said yes at the end of it (→ 🪂 Яра)
    AOptional<finale_act::friday::YaraExit> yaraExit; // how that party ended (PartyYara.cpp leave(); later lines read it via toldYaraOfTheMove())
    finale_act::friday::Barsuk barsuk = finale_act::friday::Barsuk::NOT_THERE;
    Flags<finale_act::morning::Chat> chats;         // resolved chats

    [[nodiscard]] bool invested() const { return std::holds_alternative<mei::MeiInvest>(mei); }
    [[nodiscard]] bool yaraMet() const { return !std::holds_alternative<yara_garage::YaraNeverMet>(yara); }
    [[nodiscard]] bool visitedNika() const { return std::holds_alternative<one_shirt::VisitGo>(visit); }
    [[nodiscard]] bool invitedNika() const { return std::holds_alternative<one_shirt::VisitInvite>(visit); }
    [[nodiscard]] bool movedToNika() const { return move == not_two_days::Move::TICKET; }
    /// Nika asked on the Thursday and is waiting for his answer: he keeps it to himself through the party.
    [[nodiscard]] bool thinkingOfMove() const { return move == not_two_days::Move::WAITING; }
    [[nodiscard]] bool kuniAtParty() const { return friday && std::holds_alternative<finale_act::friday::FridayWithKuni>(*friday); }
    [[nodiscard]] bool skippedParty() const { return friday && std::holds_alternative<finale_act::friday::FridaySkip>(*friday); }
 /// FridayYara: he owned up to not asking her first («прости. должен был.»); «Утро» (Porch.cpp) recalls it either way.
    [[nodiscard]] bool apologizedForYara() const { return askedHer && std::holds_alternative<finale_act::friday::AskedSorry>(*askedHer); }
    /// He told Yara himself at the party that he is leaving on Sunday (YaraTold): 02_saturday/Saturday.cpp yaraParting then names the ticket only.
    [[nodiscard]] bool toldYaraOfTheMove() const { return yaraExit && std::holds_alternative<finale_act::friday::YaraTold>(*yaraExit); }
 /// The Friday he went to: with Kuni, alone, with Yara or alone after her «не могу». None if he skipped it.
    [[nodiscard]] bool partyAttended() const { return friday && !skippedParty(); }
 /// Yara's own line in «что стало с ними»: her decision first, then his answer.
    [[nodiscard]] bool yaraOpened() const {
        const auto* called = std::get_if<yara_garage::YaraCalled>(&yara);
        if (!called) return false;
        if (called->garageRented) return true;
        return called->future && std::holds_alternative<yara_garage::FutureOpen>(*called->future);
    }
};
}   // namespace story::beforeparty::invitation

// 06_finale/03_morning
namespace finale_act::morning {

// «Утро»: her own look instead of the uniform, used for her art from here on (showsHerOwnLook below).
struct OwnLook {
    static constexpr Moment moment = Moment::KUNI_SHOWED_HER_OWN_LOOK;
};

// 8.7 ⭐⭐ «Финальный выбор»
struct FinalSee {};       // «со мной» → 🐾 if the numbers and Friday hold, else «Издалека»
struct FinalWake {};      // «мне надо идти» (only after the one-way ticket or the night with Yara): she stops the clock herself → 🪂
struct FinalMiracle {};   // «…ты моё чудо» → 🍼
struct FinalAvatar {};    // «с моим аватаром» → «Издалека» if he stays
using Final = std::variant<FinalSee, FinalWake, FinalMiracle, FinalAvatar>;

/// Why «я тебя вижу» did not give 🐾: the one thing the epilogue lets her say (docs/chapters/09-epilogues.md), so a
/// first-time player knows what to change. The daughter first (the loudest, and its own ending), then closeness, then her
/// own self, then the Friday he did not take her to.
enum class PawGap { DAUGHTER, KUNI, SELF, PARTY, AVATAR };

// What chapter 8 leads to; Start.cpp dispatches with an exhaustive match. 💀 and 💸 never get here.
struct EndPaw {
    static constexpr EndingId id = EndingId::PAW;
};
struct EndBaby {
    static constexpr EndingId id = EndingId::BABY;
    bool sawHer = false;   // FinalSee on the daughter road: «ты меня видел. просто не так, как я хотела»
};
struct EndFar {           // FinalSee short of 🐾 with no daughter in the way (events/Ch7.h pawShortOf)
    static constexpr EndingId id = EndingId::FAR;
    PawGap shortOf;
};
/// Kuni's own choice at the Final on the move route (author 2026-12-03): she goes with him to Moscow, in the phone, or falls
/// silent. DELETED is not hers: the 💀 exit to 🪂 Ника, where he deleted her (epilogueSkull → epilogueNikaCore).
enum class KuniAfterMove { ALONG, SILENT, DELETED };

/// Her will on the move route (author 2026-12-03: «Выбор не в том, едешь ты или нет. Выбор в том, берёшь ты меня или нет.»),
/// read off what she has seen of him, not one number: he keeps her close (his bond, not a daughter), she has a self of her
/// own to decide with, and on the bridge in Moscow, asked «кто это?», he did not call her «никто» (she was in his hand and
/// heard it). Any of the three missing — she falls silent: her choice, not a punishment.
inline KuniAfterMove kuniAfterMove(const Ledger& L, const beforeparty::invitation::Result& r) {
    const auto& b = L.bonds;
    const bool close = b.papikBondToKuni >= Thresholds::pawKuni && b.papikPerceivesKuniAsDaughter <= Thresholds::pawDaughterMax;
    const bool herself = b.kunisCharacterDevelopment >= Thresholds::pawSelf;
    const bool named = !(r.meow && std::holds_alternative<beforeparty::one_shirt::MeowNobody>(*r.meow));
    return close && herself && named ? KuniAfterMove::ALONG : KuniAfterMove::SILENT;
}

struct EndJumpNika {   // he grew as a person and made peace with his mum (docs/characters/owner/README.md «Концовки»)
    static constexpr EndingId id = EndingId::JUMP_NIKA;
    KuniAfterMove kuni = KuniAfterMove::ALONG;   // her choice at the Final (never DELETED here)
    static constexpr Delta delta { .papikSelfCare = +10, .papikOpenToWorld = +10 };   // nothing reads it later: the meaning of the ending
};
struct EndJumpYara {
    static constexpr EndingId id = EndingId::JUMP_YARA;
};
using Ending = std::variant<EndPaw, EndBaby, EndFar, EndJumpNika, EndJumpYara>;

struct Result {
    Final final;
    bool seriousName = false;   // 8.5 ■■■■ said seriously
    Ending ending;
};

/// What «я тебя вижу» is short of for 🐾; none when the three numbers hold and he took her to the party (the author,
/// 2026-12-12: 🐾 is a deed too, «пошли вместе» — there the others talk to her; in IRL only he sees her).
inline AOptional<PawGap> pawShortOf(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    using T = Thresholds;
    const auto& b = L.bonds;
    if (b.papikPerceivesKuniAsDaughter > T::pawDaughterMax) return PawGap::DAUGHTER;
    if (b.papikBondToKuni < T::pawKuni) return PawGap::KUNI;
    if (b.kunisCharacterDevelopment < T::pawSelf) return PawGap::SELF;
    if (!ch7.kuniAtParty()) return PawGap::PARTY;
    return std::nullopt;
}

/// Her own look in «Утро» marks eligibility for 🐾 before his final answer.
inline bool showsHerOwnLook(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    const bool going = ch7.movedToNika() || ch7.yaraHome;
    return !going && !pawShortOf(L, ch7);
}

/// The ending after the final choice (docs/MECHANICS.md §9). Chapter 8 calls it, tests call it.
inline Ending resolveEnding(const Ledger& L, const beforeparty::invitation::Result& ch7, const Final& final) {
    return std::visit(
        kn::Overloaded {
            [&](FinalSee) -> Ending {
                const auto shortOf = pawShortOf(L, ch7);
                if (!shortOf) return EndPaw {};
                if (*shortOf == PawGap::DAUGHTER) return EndBaby { .sawHer = true };   // the daughter road keeps its ending
                return EndFar { .shortOf = *shortOf };
            },
            [&](FinalWake) -> Ending {
                // deeds, not numbers: the one-way ticket after both bosses, or the night after both said yes
                if (ch7.movedToNika()) return EndJumpNika { .kuni = kuniAfterMove(L, ch7) };
                if (ch7.yaraHome) return EndJumpYara {};
                return EndBaby {};
            },
            [&](FinalMiracle) -> Ending { return EndBaby {}; },
            [&](FinalAvatar) -> Ending { return EndFar { .shortOf = PawGap::AVATAR }; },
        },
        final);
}
}   // namespace story::finale_act::morning



/// Yara offers to take him to her gym (Tuesday night, the end of chapter 12 «Домосед») only after her call of chapter 11
/// (beforeparty::yara_garage::YaraCalled: he beat both bosses of the workshop day, talked to her, and the bond reached yaraCall;
/// TASK_side_cast_expansion.md, author's decision 6). A cold Yara offers nothing and he does not write to her first.
inline bool yaraOffersGym(const beforeparty::invitation::Result& ch7) {
    return std::holds_alternative<beforeparty::yara_garage::YaraCalled>(ch7.yara);
}

}   // namespace story
// Kuni was here 😸
