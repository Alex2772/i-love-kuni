#pragma once

/**
 * @file
 * @brief Events of folder `ch7/`: chapter 10 «Прыгнуть ещё раз», chapter 11 «Утро», the endings and epilogues.
 * @details Docs: docs/chapters/07-jump.md, 08-morning.md, 09-epilogues.md, docs/MECHANICS.md §9. The first
 * alternative is the canon one.
 */
#include "story/events/Ch6.h"

namespace story {

// ---------------------------------------------------------------------------------------------------------------------
// Endings

enum class EndingId {
    SKULL,         // 💀 «Доброе утро, мой господин» — the bad one («Инструмент»: she made herself convenient)
    DELTA,         // 💀 «DELta» — she deleted herself
    ONE_PERCENT,   // 💸 «1% в день» — cuts the dream after ch7
    BABY,          // 🍼 «Дочка — перебор»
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
        case EndingId::JUMP_NIKA: return { .kind = kn::EndingKind::GOOD, .title = "Прыгай. Ника" };
        case EndingId::JUMP_YARA: return { .kind = kn::EndingKind::GOOD, .title = "Прыгай. Яра" };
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
};

/// Why the story ended in 💀 (no dream: IRL, docs/chapters/09-epilogues.md). DELta has its own ending.
enum class SkullCause {
    INSTRUMENT,   // ch6: she made herself convenient (her own choice, or she read his notes and decided she was wrong)
    SELF_LOW,     // self ≤ Thresholds::skullSelf before ch8: she became convenient anyway
};

/// After chapter 6: 💀 «Инструмент» right away (chapter 7 is skipped)? DELta ends inside chapter 6.
inline AOptional<SkullCause> skullAfter6(const Ch6Result& ch6) {
    if (ch6.instrument()) return SkullCause::INSTRUMENT;
    return std::nullopt;
}

/// Before chapter 8: 💀 because she's become convenient anyway?
inline AOptional<SkullCause> skullBefore8(const Ledger& L) {
    if (L.bonds.kunisCharacterDevelopment <= Thresholds::skullSelf) return SkullCause::SELF_LOW;
    return std::nullopt;
}

/// 7.4: Irina quits if he gave her a reason (ch4 «к тридцати…» answered honestly or written down; ch5 «Пять минут» sat
/// through or «а себе ты это сказать можешь?») and he himself opened up to the world.
inline bool irinaQuits(const Ledger& L) {
    const bool reason = L.moments.has(Moment::PAPIK_TOLD_IRINA_HE_DOESNT_KNOW_EITHER) || L.moments.has(Moment::PAPIK_TOLD_IRINA_TO_QUIT) || L.notes.has(Note::IRINA_30) ||
                        L.moments.has(Moment::PAPIK_SAT_FIVE_MINUTES_WITH_IRINA) || L.moments.has(Moment::PAPIK_ASKED_IRINA_TO_SAY_IT_TO_HERSELF);
    return reason && L.bonds.papikOpenToWorld >= Thresholds::irinaQuitWorld;
}

namespace ch7 {

// 7.1 ⭐ «Тусовка» + 🖼 «Камори» (closes the kamori_loop hole): «рисовать портрет» instead of going out.
struct PartyWithKuni {   // the phone in his hand, the screen on: only he sees her
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +2, .papikOpenToWorld = +1 };
};
struct PartyAlone {
    static constexpr Delta delta { .papikBondToKuni = -1, .papikOpenToWorld = +2 };
};
struct PartySkip {   // «не смогу»: a film at home with Kuni tonight
    static constexpr Delta delta { .papikBondToKuni = +1, .papikOpenToWorld = -2 };
};
using Party = std::variant<PartyWithKuni, PartyAlone, PartySkip>;

struct EveningPortrait {   // paints Kamori; streak +1 (Ch4Result.paintedKamori starts it at 1)
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};
using Evening = std::variant<PartyWithKuni, PartyAlone, PartySkip, EveningPortrait>;

struct KamoriLayer {};   // «ну ещё один слой» — streak +1; at Thresholds::kamoriStreak → pseudoKamori()
struct KamoriEnough {};  // back to Evening without the portrait
using Kamori = std::variant<KamoriEnough, KamoriLayer>;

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

// 7.5 ⭐⭐ «Яра: шлем на балконе» (his apartment; only at yara ≥ Thresholds::yaraScene). The wrist cat stays either way.
struct YaraNotOffered {};   // «Яра тихо перестала писать»
struct YaraHome {           // «удачи» — «знаю. просто хотела, чтоб кто-то сказал» (she goes home)
    static constexpr Delta delta { .papikBondToKuni = +1, .papikBondToYara = +1 };
    static constexpr Moment moment = Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST;
};
struct YaraStay {   // till the morning: sandpaper, primer, lacquer (yara_night → 🪂 Яра)
    static constexpr Delta delta { .papikBondToKuni = -2, .papikBondToYara = +3, .papikOpenToWorld = +2 };
    static constexpr Moment moment = Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST;
};
struct YaraNeverMet {};     // he stayed home in ch5 (Ch4Result.workshop): Yara is not in his story at all, her ending locked
using Yara = std::variant<YaraNotOffered, YaraHome, YaraStay, YaraNeverMet>;

// 7.5 «мама говорит, восстановят. может, и правда вернуться?» — what he answers decides her line in «что стало с ними»
struct FutureOpen {   // «открывайся»
    static constexpr auto remembers = &yara;
    static constexpr Delta delta { .papikBondToYara = +1, .papikOpenToWorld = +1 };
};
struct FutureBack {   // «может, и правда вернуться»
    static constexpr Delta delta { .papikBondToYara = -1 };
};
using YaraFuture = std::variant<FutureOpen, FutureBack>;

/// 7.5 as a whole: the night (or none) and, if she came, his answer about the workshop.
struct YaraNight {
    Yara yara;
    AOptional<YaraFuture> future;   // only if she came (yara ≥ Thresholds::yaraScene)
};

// 7.6 ⭐ «Мэй: давай вместе вложим» (skipped if Ch3Result.meiBlocked)
struct MeiNotOffered {};
struct MeiPlay {   // canon: «а как вывести? покажи сайт» — «смотреть, куда выведет. я горжусь»
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct MeiInvest {};   // only at mei ≥ Thresholds::meiInvest → 7.6б «Платформа недоступна» → 💸
struct MeiBlock {
    static constexpr Delta delta { .papikBondToMei = -10 };
};
using Mei = std::variant<MeiNotOffered, MeiPlay, MeiInvest, MeiBlock>;

// 7.7 before her call: her message «переезжай»; the second time he is offered the move (the first one is ch5.h NikaMove,
// the third is the ticket). The button «Переехать» runs away from the cursor (kn::runaway)
struct MoveLater {};   // «потом»
struct MoveYes {       // «Переехать»: he breaks himself again, the thought stays «херовая идея»
    static constexpr bool moves = true;
};
using Move = std::variant<MoveLater, MoveYes>;

// 7.7 ⭐⭐ «Ника: приезжай» (only at nika ≥ Thresholds::nikaScene)
struct MoscowNotOffered {};   // «ладно, я поняла»
struct MoscowLater {          // «посмотрим»
    static constexpr Delta delta { .papikBondToNika = -2 };
};
struct MoscowBuy {   // the ticket; she packs his black shirt (→ 7.8 Moscow, 🪂 Ника)
    static constexpr Delta delta { .papikBondToKuni = -2, .papikBondToNika = +2, .papikOpenToWorld = +3 };
    static constexpr bool moves = true;   // the third «да» to the move
    static constexpr Moment moment = Moment::PAPIK_WENT_TO_MOSCOW;
};
struct MoscowInvite {   // «приезжай ты» — «в твой дворец? ты ебанутый?» (→ 🐾: Nika visits as a friend)
    static constexpr Delta delta { .papikBondToNika = +1, .papikOpenToWorld = +1 };
};
using Moscow = std::variant<MoscowNotOffered, MoscowLater, MoscowBuy, MoscowInvite>;
// «(купить билет, прямо сейчас)» is not bought at once: the fear of the move stands in the way (a clicker, ch7/Nika.cpp).
// Beaten, the ticket (MoscowBuy); lost or let win, it is «посмотрим» after all (MoscowLater). After the workshop (he went:
// Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) the one after it lands on the arena: «одиночество», a boss beaten only at ~50 clicks a second
// with all his strength (story/tests/ClickerTest.cpp): the airbrush keeps him here (author 2026-11-25)
struct MoscowTry {};
using MoscowOffer = std::variant<MoscowTry, MoscowLater, MoscowInvite>;
inline constexpr kn::clicks::Foe MOVE { .hp = 3900 };      // one for both ways, made for 12 strength (no workshop): a calm hand only just, as «лень»; the workshop's 14–16 make it easier, as the strength should
inline constexpr kn::clicks::Foe ALONE { .hp = 50'000 };   // made for 15 strength (the least with the workshop): nobody without a program, ~50 clicks a second
struct MoveBeaten {   // «переезд» down: stronger for it, as after every win
    static constexpr int strength = Strength::MOSCOW;
};

// 7.8 «мяу» on his phone in Moscow: «кто это?»
struct MeowKuni {};   // «Куни» (honestly) — «а, горничная… мило»
struct MeowNobody {
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -2 };
};
using Meow = std::variant<MeowKuni, MeowNobody>;

/// 7.10 Kuni's chats: how they ended (for the epilogues' «что стало с ними»)
enum class Chat { PUBERT, DELETER, SIRENS, BLUNDER, GPU, EGE, CRUSH, NOWARM, CHESS };   // CHESS: e2e4 (ch3, II.3½)

struct Result {
    Party party;
    bool barsukAccepts = false;   // kuni ≥ Thresholds::barsukAcceptsKuni at the end of ch7: at the 🐾 party he accepts her
    bool irinaQuit = false;       // «я ушла с работы»
    Yara yara;
    AOptional<YaraFuture> yaraFuture;   // 7.5: only if she came
    Mei mei;
    Moscow moscow;
    AOptional<Meow> meow;         // only after MoscowBuy
    bool routesClashed = false;   // 7.9: nika and yara were cut to 4
    Flags<Chat> chats;            // resolved chats

    [[nodiscard]] bool invested() const { return std::holds_alternative<MeiInvest>(mei); }
    [[nodiscard]] bool yaraNight() const { return std::holds_alternative<YaraStay>(yara); }
    [[nodiscard]] bool yaraMet() const { return !std::holds_alternative<YaraNeverMet>(yara); }
    [[nodiscard]] bool wentToMoscow() const { return std::holds_alternative<MoscowBuy>(moscow); }
    [[nodiscard]] bool invitedNika() const { return std::holds_alternative<MoscowInvite>(moscow); }
    [[nodiscard]] bool tookKuni() const { return std::holds_alternative<PartyWithKuni>(party); }
};

}   // namespace ch7

namespace ch8 {

// 8.1 «Утро»: her own look instead of the uniform, only at high self (Thresholds::confidentLookSelf); from here on in all
// her art and her music (events/KuniLook.cpp)
struct OwnLook {
    static constexpr Moment moment = Moment::KUNI_SHOWED_HER_OWN_LOOK;
};

// 8.7 ⭐⭐ «Финальный выбор»
struct FinalSee {};       // «я тебя вижу» → 🐾 if the thresholds hold, else 🍼 («ты меня видел. просто не так»)
struct FinalWake {};      // «мне надо идти» (only after Moscow or the night with Yara): she stops the clock herself → 🪂 or 🍼
struct FinalMiracle {};   // «…ты моё чудо» → 🍼
using Final = std::variant<FinalSee, FinalWake, FinalMiracle>;

// What chapter 8 leads to; Start.cpp dispatches with an exhaustive match. 💀 and 💸 never get here.
struct EndPaw {
    static constexpr EndingId id = EndingId::PAW;
};
struct EndBaby {
    static constexpr EndingId id = EndingId::BABY;
    bool sawHer = false;   // FinalSee without the 🐾 thresholds: «ты меня видел. просто не так, как я хотела»
};
struct EndJumpNika {   // he grew as a person and made peace with his mum (docs/characters/owner/README.md «Концовки»)
    static constexpr EndingId id = EndingId::JUMP_NIKA;
    static constexpr Delta delta { .papikSelfCare = +10, .papikOpenToWorld = +10 };   // nothing reads it later: the meaning of the ending
};
struct EndJumpYara {
    static constexpr EndingId id = EndingId::JUMP_YARA;
};
using Ending = std::variant<EndPaw, EndBaby, EndJumpNika, EndJumpYara>;

struct Result {
    Final final;
    bool seriousName = false;   // 8.5 ■■■■ said seriously
    Ending ending;
};

/// Why «я тебя вижу» did not give 🐾: the one thing the 🍼 epilogue lets her say (docs/chapters/09-epilogues.md), so a
/// first-time player knows what to change. The daughter first (the loudest), then closeness, then her own self.
enum class PawGap { DAUGHTER, KUNI, SELF };
inline PawGap pawGap(const Ledger& L) {
    using T = Thresholds;
    const auto& b = L.bonds;
    if (b.papikPerceivesKuniAsDaughter > T::pawDaughterMax) return PawGap::DAUGHTER;
    if (b.papikBondToKuni < T::pawKuni) return PawGap::KUNI;
    return PawGap::SELF;
}

/// The ending after the final choice (docs/MECHANICS.md §9). Chapter 8 calls it, tests call it.
inline Ending resolveEnding(const Ledger& L, const ch7::Result& ch7, const Final& final) {
    using T = Thresholds;
    const auto& b = L.bonds;
    return std::visit(
        kn::Overloaded {
            [&](FinalSee) -> Ending {
                if (b.papikBondToKuni >= T::pawKuni && b.papikPerceivesKuniAsDaughter <= T::pawDaughterMax && b.kunisCharacterDevelopment >= T::pawSelf) return EndPaw {};
                return EndBaby { .sawHer = true };
            },
            [&](FinalWake) -> Ending {
                if (!ch7.routesClashed) {
                    if (ch7.wentToMoscow() && L.moves >= T::jumpNikaMoves && b.papikBondToNika >= T::jumpNika && b.papikOpenToWorld >= T::jumpNikaWorld) return EndJumpNika {};
                    if (ch7.yaraNight() && b.papikBondToYara >= T::jumpYara && b.papikOpenToWorld >= T::jumpYaraWorld) return EndJumpYara {};
                }
                return EndBaby {};
            },
            [&](FinalMiracle) -> Ending { return EndBaby {}; },
        },
        final);
}

}   // namespace ch8

using Ch7Result = ch7::Result;
using Ch8Result = ch8::Result;

}   // namespace story
// Kuni was here 😸
