#pragma once

/// Folder `ch7/` (one author): chapter 11 «Прыгнуть ещё раз», chapter 12 «Утро», all endings and epilogues
/// (docs/chapters/09-epilogues.md). Ownership: docs/STORY_ARCH.md.
#include "story/events/Ch7.h"

#include <AUI/Common/AVector.h>

namespace story {

/// Chapter 7 (docs/chapters/07-jump.md). On «вложиться» it plays 7.6б and returns with `invested()` (→ 💸, Start.cpp).
/// Three portraits in a row (with Ch4Result.paintedKamori) end in `pseudoKamori()` and never return.
kn::Scene<Ch7Result> chapter7(Ledger& L, const Ch2Result& ch2, const Ch3Result& ch3, const Ch4Result& ch4,
                              const Ch5Result& ch5, const Ch6Result& ch6, const Inv2Result& inv2,
                              const Inv5Result& inv5);

/// Chapter 8 (docs/chapters/08-morning.md), the normal variant 8.1–8.7. Sets `ending` with `ch8::resolveEnding`.
kn::Scene<Ch8Result> chapter8(Ledger& L, const Ch5Result& ch5, const Inv2Result& inv2, const Ch6Result& ch6,
                              const Ch7Result& ch7, const Inv5Result& inv5);

/// Chapter 8, variant 8.💀 «Ваш чай, мой господин» (no choices).
kn::Scene<> skullMorning(const Ledger& L, SkullCause cause);

/// The epilogue after chapter 8: an exhaustive `match` on `ch8.ending` (Start.cpp and the route sandboxes use it).
kn::Scene<> epilogue(const Ledger& L, const Ch7Result& ch7, const Ch8Result& ch8, const Inv5Result& inv5);

// Epilogues (IRL). Each one ends with `co_await theEnd(L, EndingId::…, KuniAfter::…)` and never returns.
/// The 🪂 Ника ending proper (also the exit of 💀 when he did not grieve and Nika is close, `kuni` = DELETED): she went with
/// him in the phone, fell silent (her choice at the Final), or he deleted her.
kn::Scene<> epilogueNikaCore(Ledger L, const Ch7Result& ch7, ch8::KuniAfterMove kuni);
/// `ch7`: chapter 7 happened (💀 SELF_LOW after it), its Friday among it; none for «Инструмент» right after chapter 6.
kn::Scene<> epilogueSkull(const Ledger& L, SkullCause cause, AOptional<Ch7Result> ch7 = std::nullopt);
kn::Scene<> epilogueOnePercent(const Ledger& L, const Ch7Result& ch7);
kn::Scene<> epilogueBaby(const Ledger& L, const ch8::EndBaby& end, const Ch7Result& ch7, const Inv5Result& inv5);
kn::Scene<> epilogueJumpNika(const Ledger& L, const Ch7Result& ch7, const ch8::EndJumpNika& end);
kn::Scene<> epilogueJumpYara(const Ledger& L, const Ch7Result& ch7);
kn::Scene<> epiloguePaw(const Ledger& L, const Ch7Result& ch7);

/// Whether Kuni is still there when an ending closes: only then the stinger after the credits is hers.
enum class KuniAfter {
    LIVES,
    GONE,      // 💀 DELta, 💀 rm -rf, 💸 without her alarm
    DELETED,   // 🪂 Ника after 💀 rm -rf: gone, and her death though the ending lets others live (EndingReached::kuniDeleted)
};

/// The close of every real ending (not the pseudo ones): the credits roll (CREDITS.md), the stinger if Kuni lives, the
/// ending card. Never returns. Story.CreditsCloseEveryEnding.
kn::Scene<> theEnd(const Ledger& L, EndingId id, KuniAfter kuni);

/// The credits as their roll shows them: the non-empty lines of CREDITS.md (`md`), markdown marks stripped.
AVector<AString> creditsLines(AStringView md);

/// The lines of the credits roll (kn::credits): a `##` of CREDITS.md is a title, a `###` a heading, the rest names.
AVector<kn::CreditsLine> creditsRoll(AStringView md);
/// CREDITS.md as embedded in this build (story/CMakeLists.txt).
AStringView creditsMd();

// Pseudo-endings: the card, then back to the menu (the player loads a save). Never return.
kn::Scene<> pseudoKamori(const Ledger& L, bool workshop = true);   // 🖼 «Камори», from chapter 7 (`workshop`: he talked to Yara in ch5)
kn::Scene<> pseudoBan(const Ledger& L);   // 🚫 «БАН», from `nameInHisNotes` (common/Scenes.h) in the interludes

/// One of her files as `rm -v` names it, and the moment it kept, shown for a beat as a faded memory (Tone::MONO).
struct Memory {
    AString file;    // under kuni/memory/
    kn::Ref<kn::Image> bg;   // the frame of that moment in her world: its own night or evening, not this morning
    kn::Point focus;
    float zoom = 1.f;
};

/// What she kept of the moments this route lived through, oldest first (💀 rm -rf kuni, 💀 DELta).
std::vector<Memory> memories(const Ledger& L);

/// The memories in a row of faded inserts at `y`, `h` high, read right to left like the page, each labelled the way rm
/// sees it: a file name. Three at most.
kn::Scene<> memoryRow(const std::vector<Memory>& ms, float y, float h);

}   // namespace story
