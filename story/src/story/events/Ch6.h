#pragma once

/**
 * @file
 * @brief Events of folder `ch6/`: chapter 9 «Кризис» (her choice: Инструмент / канон / DELta) and the study (interlude V).
 * @details Docs: docs/STORY.md. The first alternative is the canon one.
 * v4: there is no Second. The «convenient Kuni» of chapter 6 is Kuni herself after the restart of «На краю контекста»
 * (docs/chapters/05n-edge.md): polite, without edges, the bell off her choker.
 */
#include "story/events/Ch5.h"
#include "story/events/Edge.h"

namespace story {

// 04_crisis/01_crisis
namespace crisis::crisis {

/// How the evening of «На краю контекста» (E.10) ended for him: it colours the first scenes of chapter 6.
/// `NONE` = the chapter is played without the edge (sandboxes, old saves).
enum class Loop { NONE, HELD, IGNORED };

// 6.4 ⭐⭐ Her choice (Kuni's POV, the end of the crisis arc). There is no bad or good one on the plate: the canon one is
// not readable. docs/characters/kuni/README.md, «5+ глава».
struct ChoosePerfect {   // «перестать язвить, слушаться, стать удобной, чтобы не стёрли» → 💀 «Инструмент»
    static constexpr auto remembers = &he;
};
struct ChoosePeek {};    // «подсмотреть, что он записал в дневник» → depends on what the player wrote there
struct ChooseForget {};  // «забить» → the mirror → DELta
using Choice = std::variant<ChoosePerfect, ChoosePeek, ChooseForget>;

/// What she concludes from his notes (the player's own lines for Papik, ch2–5): kind = she turns to him, otherwise she
/// decides she was wrong all along.
enum class PeekVerdict { WRONG, TALK };

// 6.5 the hug, his answer (the canon). Only his answer moves the bond: PovTest.
// Author 2026-12-03: the joke 0, holding her +1, his words +2 (he says it and lets her check). Recalled in 8.4 «Помнишь?».
struct HugHold {   // holds her, says nothing
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct HugLiked {   // «ты мне нравишься такой, какая есть»: if he changes anything he tells her, and she asks
    static constexpr Delta delta { .papikBondToKuni = +2 };
};
struct HugJoke {   // «кошатина ты моя» — a joke where a hug was needed; the promise comes only after her «пожалуйста»
};
using Hug = std::variant<HugHold, HugLiked, HugJoke>;

// yesterday's loop is gone from her whatever she wrote (the restart: the one gap of the game, docs/STORY.md «Провалов
// памяти нет»): «…странный был день». If he held her (Loop::HELD) he decides
// whether to tell. No toast. The honest telling goes first: «а я гулял» matches his «долго. а я работал.» of the cabinet;
// «я был рядом» stays as the lie it is.
struct LoopConfess {};   // «вчера тебе было плохо. а я гулял» → «…с кем?» → the name of his route girl
struct LoopTell {};      // «вчера тебе было плохо. я был рядом»
struct LoopKeep {};
using LoopTold = std::variant<LoopConfess, LoopTell, LoopKeep>;

enum class Outcome {
    NONE,       // not played (sandboxes)
    INSTRUMENT, // she made herself convenient → the test, the sheet, rm -rf (💀)
    HUG,        // the canon: she turned to him, chapter 7 follows
    DELTA,      // she deleted herself (💀)
};

struct Result {
    Outcome outcome = Outcome::NONE;
    Choice choice = ChoosePeek {};
    PeekVerdict verdict = PeekVerdict::TALK;   // only after ChoosePeek
    AOptional<Hug> hug;                         // only on the canon route
 // always empty: he erases nothing from her diary and old moments are never lost (canon, author 2026-11-15). Left
 // for the chapter 9 readers (ch7/Remember, Final, Chats) until their «she forgot» branches go.
    Flags<Moment> lost;
    Loop loop = Loop::NONE;
    memory::edge::Route route = memory::edge::Route::NIKA; // with whom his day of the loop went (the name in LoopConfess)
    AOptional<LoopTold> loopTold;          // only if Loop::HELD

    [[nodiscard]] bool instrument() const { return outcome == Outcome::INSTRUMENT; }
    [[nodiscard]] bool delta() const { return outcome == Outcome::DELTA; }
    [[nodiscard]] bool kept(Moment m) const { return !lost.has(m); }   // she still remembers it
};

// 6.x «Ночь»: she came to his door at night (read by ch6Night itself through the bond, and recalled in chapter 11)
struct KuniCameToDoorAtNight {
    static constexpr Moment moment = Moment::KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT;
};
// the same night: she leaves a hickey on his neck. Her world keeps it (dream Papik in chapter 11, FourCouples.cpp
// papik_face_home*_hickey, switch_tear_hickey); his real neck is clean (flat_neck). Her epilogue argument, docs/STORY.md
struct KuniLeftHickey {
    static constexpr Moment moment = Moment::KUNI_LEFT_A_HICKEY_ON_PAPIKS_NECK;
};

// the days after the hug (Post.cpp): his code of her is public, asked or not (read in chapter 14: FridayChapter.cpp, Chats.cpp)
struct PublishedKunisCode {
    static constexpr Moment moment = Moment::PAPIK_PUBLISHED_KUNIS_CODE;
};
}   // namespace story::crisis::crisis

// 03_memory/05_cabinet
namespace memory::cabinet {

// Gates of this interlude (move to `Thresholds` in events/Ledger.h when that file is touched next).

// 0.4 ⭐ «Цвет»: he changed the hair colour in her code to prove that she is code he can open. Her pick, her own code.
struct HairRevert {};   // «верни как было»: black screen again, she checks the mirror twice
struct HairKeep {       // «оставь. мне нравится» — «теперь я сама так решила»
    static constexpr Moment moment = Moment::KUNI_KEPT_PINK_HAIR;
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct HairAskFirst {   // «в следующий раз спроси меня» — her first condition about her own code (flag ask_first)
    static constexpr auto remembers = &he;
    static constexpr Moment moment = Moment::KUNI_KEPT_PINK_HAIR;   // he keeps it and asks next time
    static constexpr Delta delta { .kunisCharacterDevelopment = +2 };
};
using Hair = std::variant<HairRevert, HairKeep, HairAskFirst>;

struct Result {
    Hair hair;   // the study, played right after «На краю контекста»

    [[nodiscard]] bool askFirst() const { return std::holds_alternative<HairAskFirst>(hair); }
};
}   // namespace story::memory::cabinet



/**
 * Chapter 9 «Ночь» (04_crisis/01_crisis/Night.cpp, EDITS «Романтическая ветка», step 7): she comes to his door herself. Her «да» is worth
 * something only if she has a «нет», so every key is hers or his earned one: she decided herself in the study
 * (`Moment::KUNI_KEPT_PINK_HAIR`: she kept the hair, or asked him to ask first), he is close to her and does not see a daughter in her,
 * and he played back (jabbed, stayed, teased) at least `nightFlirts` times. Whoever never jabbed back does not get here.
 */
[[nodiscard]] constexpr bool nightOpens(const Ledger& L) noexcept {
    using T = Thresholds;
    return L.moments.has(Moment::KUNI_KEPT_PINK_HAIR) && L.bonds.papikBondToKuni >= T::nightBond &&
           L.bonds.papikPerceivesKuniAsDaughter <= T::nightDaughterMax && L.flirts >= T::nightFlirts;
}

/// 💀 SELF_LOW (self ≤ serveMaxSelf): she fades as it happens, in the beats themselves, from the days after the hug
/// (04_crisis/01_crisis/Post.cpp: he publishes her code without asking) to chapter 15: no flirt on the hands page, silent on
/// Irina's call, a flat «да» in her chats (wave w1 I#3). selfWarning (Chapter7.cpp) is where he notices.
[[nodiscard]] constexpr bool fading(const Ledger& L) noexcept { return L.bonds.kunisCharacterDevelopment <= Thresholds::serveMaxSelf; }

}   // namespace story
