#pragma once

/**
 * @file
 * @brief Events of «На краю контекста» (docs/chapters/05n-edge.md, formerly interlude IV «Вторая»): ch5/Edge*.cpp.
 * @details A mixed chapter: Kuni's VN parts (the loop) alternate with Papik's manga parts (his good day). Her choices
 * in the loop decide nothing, so nothing of hers is declared here; the only fork is his, in E.9–E.10, and it is not a
 * choice but `papikBondToKuni`. The namespace is `edge`, not `inv…`, so the Papik rules of story/tests/PovTest.cpp apply
 * to the whole chapter: the loop never moves `kunisCharacterDevelopment`.
 */
#include "story/events/Ch5.h"

namespace story {

namespace edge {

/// With whom his day goes: the strongest of the three bonds (a tie goes to Nika, then Yara). Mei wins only by being
/// strictly ahead of both: she is the trap, not the default.
enum class Route { NIKA, YARA, MEI };

/// `talkedToYara`: Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA; without it her day is never his (a bond of 0
/// beats Nika's -1, but he never spoke to her).
[[nodiscard]] constexpr Route routeOf(const Bonds& b, bool talkedToYara = true) noexcept {
    if (b.papikBondToMei > b.papikBondToNika && b.papikBondToMei > b.papikBondToYara) return Route::MEI;
    if (talkedToYara && b.papikBondToYara > b.papikBondToNika) return Route::YARA;
    return Route::NIKA;
}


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
using Loop = std::variant<LoopHeld, LoopIgnored>;   // no choice: the restart is done by Papik himself (E.9)

[[nodiscard]] inline Loop loopOf(const Bonds& b) {
    if (b.papikBondToKuni >= Thresholds::kuniRomance) return LoopHeld {};
    return LoopIgnored {};
}

struct Result {
    Route route = Route::NIKA;
    Loop loop;   // E.11 «Стикер» is cut (STORY.md «Открытые вопросы» 3): nothing survives the loop

    [[nodiscard]] bool held() const { return std::holds_alternative<LoopHeld>(loop); }
    [[nodiscard]] bool ignored() const { return std::holds_alternative<LoopIgnored>(loop); }
};

}   // namespace edge

using EdgeResult = edge::Result;

}   // namespace story
