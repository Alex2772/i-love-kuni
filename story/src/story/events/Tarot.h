#pragma once

/// Events of the tarot minigame (story/tarot/). The reading is cosmetic: nothing of it goes into the ledger or the endings.
#include "story/Cast.h"

#include <variant>

namespace story::tarot {

/// What a spoken question is about.
enum class Area { WORK, STUDY, LOVE, MONEY, HEALTH };
inline constexpr size_t AREAS = size_t(Area::HEALTH) + 1;

/// How the question is put. Always about the player's own part, never about somebody else's will (docs/art/tarot.md, rules in
/// story/tarot/Play.cpp). `FOR_HIM` / `FOR_HER` are the bad question «а он (она) меня любит?»: she turns it around.
enum class Focus { MY_PART, MY_FEELINGS, OBSTACLE, NEXT_STEP, FOR_HIM, FOR_HER };
enum class Horizon { MONTH, YEAR, NO_LIMIT };

/// He keeps the question to himself: no area, no wording, no horizon.
struct InHisHead {
    bool operator==(const InHisHead&) const = default;
};
/// The first choice of a reading: an area, or the question held in his head.
using Topic = std::variant<Area, InHisHead>;

/// A question said aloud, assembled by the rules.
struct Spoken {
    Area area;
    Focus focus;
    Horizon horizon;
};
/// What he asked.
using Question = std::variant<Spoken, InHisHead>;

enum class Spread { THREE, FIVE, YES_NO };
/// How the cards fell in total.
enum class Verdict { WARM, MIXED, COLD };

struct Skipped {};   // he put the cards away
struct Done {
    Spread spread = Spread::THREE;
    Verdict verdict = Verdict::MIXED;
};
using Result = std::variant<Skipped, Done>;

}   // namespace story::tarot
