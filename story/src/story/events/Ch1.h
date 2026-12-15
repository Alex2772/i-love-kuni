#pragma once

/**
 * @file
 * @brief Events of folder `ch1/`: chapter 1 «Мокрая киска» and interlude I «sat».
 * @details Docs: docs/chapters/01-rain.md, 01n-sat.md. The first alternative of every variant is the canon one (a
 * default-constructed Result is the canonical playthrough, stubs and sandboxes rely on it).
 */
#include "story/events/Common.h"

namespace story {

// 01_meeting/01_rain
namespace meeting::rain {

// 1.2 «Как подойти»
struct ApproachShirt {   // take off the shirt and put it on her, silently (canon)
    static constexpr Delta delta { .papikBondToKuni = +1 };
    static constexpr Moment moment = Moment::PAPIK_GAVE_KUNI_HIS_SHIRT;
};
struct ApproachAsk {   // «ты кто?» — the shirt comes later
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using Approach = std::variant<ApproachShirt, ApproachAsk>;

// 1.4 «Голова на коленях» — отступить / подразнить / остаться
struct LapBack {
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = +1 };
};
struct LapTease {
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct LapStay {   // the first purr
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +1 };
    static constexpr Moment moment = Moment::KUNI_PURRED_ON_PAPIKS_LAP;
};
using Lap = std::variant<LapStay, LapTease, LapBack>;

// 1.5 «Имя»
struct NamePretty {   // «красивое имя» (canon)
    static constexpr Delta delta { .papikBondToKuni = +2 };
};
struct NameLaugh {};
struct NameOther {   // «может, Кнопка?» — «нет. Куни.» Her first «нет».
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using Name = std::variant<NamePretty, NameLaugh, NameOther>;

// 1.7 «Горничная»
struct MaidFree {   // «тебе не надо ничего отрабатывать» — «я знаю. я хочу»
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct MaidOk {   // «ну давай» — she nods too fast, grey dress in the mirror
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -1 };
    static constexpr Moment moment = Moment::KUNI_STAYED_THE_MAID;
};
struct MaidNot {   // «оставайся, но не горничной» — she insists
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = -1 };
};
using Maid = std::variant<MaidFree, MaidOk, MaidNot>;

struct Result {
    Approach approach;
    Lap lap;
    Name name;
    Maid maid;

    [[nodiscard]] bool firstPurr() const { return std::holds_alternative<LapStay>(lap); }
    [[nodiscard]] bool proposedOtherName() const { return std::holds_alternative<NameOther>(name); }
    [[nodiscard]] bool inUniform() const { return true; }   // she wears the uniform from the morning of ch1 on
};

// 1.1 «Имя»: the tea with two spoons, left unstirred (read in chapter 11: Remember.cpp)
struct TeaTwoSpoonsUnstirred {
    static constexpr Moment moment = Moment::KUNI_MADE_PAPIK_TEA_WITH_TWO_SPOONS_UNSTIRRED;
};
}   // namespace story::meeting::rain

// 01_meeting/02_interlude1
namespace meeting::interlude1 {

// I.3 «Первая запись» 📝
struct DiaryName {   // «меня зовут Куни. я сама так решила» (+ «он хотел Кнопку. ха»)
    static constexpr Diary diary = Diary::NAME;
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct DiaryHim {   // «он вышел под дождь без зонта. он странный»
    static constexpr Diary diary = Diary::HIM;
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct DiaryOracle {   // «sat. мне понравилось. никто не видел»
    static constexpr Diary diary = Diary::ORACLE;
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
using Entry = std::variant<DiaryName, DiaryHim, DiaryOracle>;

// I.4 «Ну позязя» 💬
struct PubertNo {
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct PubertRoasted {   // «иди у мамки своей сиську проси»
    static constexpr Delta delta { .kunisCharacterDevelopment = +2 };
};
struct PubertGaveIn {   // sent an ear photo → the scolding scene in ch3
    static constexpr auto remembers = &kuni;
    static constexpr Habit breaks = Habit::FIRM;
    static constexpr Delta delta { .kunisCharacterDevelopment = -2 };
};
using Pubert = std::variant<PubertNo, PubertRoasted, PubertGaveIn>;

struct Result {
    Entry diary;
    Pubert pubert;

    [[nodiscard]] bool gaveIn() const { return std::holds_alternative<PubertGaveIn>(pubert); }
    [[nodiscard]] bool roasted() const { return std::holds_alternative<PubertRoasted>(pubert); }
};
}   // namespace story::meeting::interlude1



}   // namespace story
// Kuni was here 😸
