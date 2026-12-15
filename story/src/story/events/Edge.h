#pragma once

/**
 * @file
 * @brief Events of «На краю контекста» (docs/chapters/05n-edge.md, formerly interlude IV «Вторая»): ch5/Edge*.cpp.
 * @details A mixed chapter: Kuni's VN parts (the loop) alternate with Papik's manga parts (his good day). Her choices
 * in the loop decide nothing, so nothing of hers is declared here; the only fork is his, in E.9–E.10, and it is not a
 * choice but `papikBondToKuni`. Its namespace is `memory::edge` (03_memory/04_edge), not one of her interludes, so the
 * Papik rules of story/tests/mechanics/PovTest.cpp apply to the whole chapter: the loop never moves
 * `kunisCharacterDevelopment`.
 */
#include "story/events/Ch5.h"

namespace story {

namespace memory::edge {

/// With whom his day goes: the strongest of the three bonds (a tie goes to Nika, then Yara). Mei wins only by being
/// strictly ahead of both: she is the trap, not the default. ALONE: nobody writes first, and for once he goes out by
/// himself (owner 2026-12-06).
enum class Route { NIKA, YARA, MEI, ALONE };

/// `yaraSupported`: world::care::Result::yaraRight(), he told her «Ты правильно сделала» at her table in ch8 (which needs the talk,
/// Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA); without it her day is never his (the owner, 2026-12-08: Yara asks
/// him out only after that answer, and after it he told her he codes: her «ты ж кодер» on the day).
/// A cold girl never writes first (owner 2026-12-06): a cold Nika (papikBondToNika < Thresholds::edgeNika) or a cold Yara
/// (papikBondToYara < Thresholds::edgeYara) is out of reach, and the day goes to the next girl by the same order. Mei
/// writes to anyone with a bond above 0 (MeiSilence clamps it to 0); when all three are cold, his good day is his alone.
[[nodiscard]] constexpr Route routeOf(const Bonds& b, bool yaraSupported = true) noexcept {
    const bool nikaInReach = b.papikBondToNika >= Thresholds::edgeNika;
    const bool yaraInReach = yaraSupported && b.papikBondToYara >= Thresholds::edgeYara;
    const bool meiInReach = b.papikBondToMei >= Thresholds::meiWrites;
    if (!nikaInReach && !yaraInReach && !meiInReach) return Route::ALONE;
    if (!nikaInReach) {
        return yaraInReach && b.papikBondToYara >= b.papikBondToMei ? Route::YARA : Route::MEI;
    }
    if (b.papikBondToMei > b.papikBondToNika && b.papikBondToMei > b.papikBondToYara) return Route::MEI;
    if (yaraInReach && b.papikBondToYara > b.papikBondToNika) return Route::YARA;
    return Route::NIKA;
}

// E.6 Nika's route, page 4: «могу сказать. на ушко.» (EdgeDay.cpp nikaSize). The Moscow metro quotes it (MoscowVisit.cpp metroFlirt).
struct NikaSizeOffer {
    static constexpr Moment moment = Moment::NIKA_OFFERED_TO_WHISPER_HER_SIZE_TO_PAPIK;
};

// E.10а: he saw the logs and understood what the loop is like from the inside. «Он это запомнит.»
struct LoopHeld {
    static constexpr auto remembers = &he;
    static constexpr Delta delta { .papikBondToKuni = +1 };
    static constexpr Moment moment = Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG;
};
// E.10б: «опять тупорылая нейронка заглючила». Nobody but the player knows what happened. No toast.
struct LoopIgnored {
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
// no choice: the restart is done by Papik himself (E.9); papikBondToKuni ≥ Thresholds::kuniRomance holds her (edgeTaskManager)
using Loop = std::variant<LoopHeld, LoopIgnored>;

struct Result {
    Route route = Route::NIKA;
    Loop loop;   // E.11 «Стикер» is cut (STORY.md «Открытые вопросы» 3): nothing survives the loop

    [[nodiscard]] bool held() const { return std::holds_alternative<LoopHeld>(loop); }
    [[nodiscard]] bool ignored() const { return std::holds_alternative<LoopIgnored>(loop); }
};

}   // namespace story::memory::edge

// The old flat name: Delta.cpp (which the author keeps as it is) still opens this chapter as `edge`. Nobody else uses it.
namespace edge = memory::edge;

}   // namespace story
