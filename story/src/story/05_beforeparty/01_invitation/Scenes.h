#pragma once

/// Acts `05_beforeparty` and `06_finale`: chapter 11 «Прыгнуть ещё раз» … chapter 15 «Утро», all endings and epilogues
/// (docs/chapters/09-epilogues.md). The entry of every chapter of the two weeks is here, called in story order by
/// story::finale (Start.cpp); the calendar: TASK_side_cast_expansion.md «Календарь». Ownership: docs/STORY_ARCH.md.
/// A chapter only some routes see has a title card with a name and no number (story/tests/story/TreeTest.cpp).
#include "story/events/Ch7.h"

#include <AUI/Common/AVector.h>

namespace story {

/// «Глава 11. Прыгнуть ещё раз» (05_beforeparty/01_invitation … 04_mei, Nika's call of 05_one_shirt), week 1 Monday to
/// Thursday. On «вложиться» it plays 7.6б and returns with `invested()` (→ 💸, Start.cpp). Three portraits in a row (with
/// world::wedding::Result.paintedKamori) end in `pseudoKamori()` and never return. The later chapters fill the rest of `beforeparty::invitation::Result`.
kn::Scene<beforeparty::invitation::Result> chapter7(Ledger& L, const meeting::chats::Result& ch3, const world::wedding::Result& ch4,
                                                    const world::care::Result& ch5);

/// «Одна рубашка» (05_beforeparty/05_one_shirt), no number: only after «приеду» (`ch7.visitedNika()`). From the train on
/// Friday night of week 1 to «иди в душ» at home on Monday of week 2.
kn::Scene<beforeparty::one_shirt::Meow> chapterOneShirt(Ledger& L);

/// «Глава 12. Домосед» (05_beforeparty/06_homebody), every route: week 2 Monday and Tuesday (Barsuk's walk, Kuni waiting,
/// the night at the migration; after her garage call, `yaraOffersGym`: Yara's «пойдёшь?» to her gym, beforeparty::homebody::GymOffer). The
/// rest of its week is `wednesdayNoon` and `weekClose`, played where those days fall.
kn::Scene<> chapterHomebody(Ledger& L, const beforeparty::invitation::Result& ch7);

/// «Абонемент» (05_beforeparty/07_gym), no number: only if he said yes to Yara's offer (`gymWithYara`,
/// events/Ch7.h). Week 2 Wednesday 7:00:
/// the first morning, «полгода» or «разовое» at the reception (beforeparty::gym::GymPass).
kn::Scene<> chapterGym(Ledger& L, const beforeparty::invitation::Result& ch7);

/// Wednesday noon (08_hood/Week.cpp), no card, every route: the tail of chapter 12, or of «Абонемент» after the gym: the lead
/// about the night commit, Barsuk's «живой?».
kn::Scene<> wednesdayNoon(const Ledger& L);

/// Chapter 13, every route: week 2 Wednesday from midday into the night. «Капот» (05_beforeparty/08_hood): Irina and the
/// hood if he went to the workshop (`ch4.workshop()`); without it it plays «Отцы и дети» (chapterParents) instead.
kn::Scene<> chapterHood(Ledger& L, const world::wedding::Result& ch4, const world::care::Result& ch5, const beforeparty::invitation::Result& ch7);

/// «Глава 13. Отцы и дети» (05_beforeparty/09_parents): instead of «Капот» when he did not go to the workshop; chapterHood
/// plays it. The dinner at the parents' (mum remembers what he told her in ch5 «Родители»), the real world with the IRL Papik.
kn::Scene<> chapterParents(Ledger& L, const world::care::Result& ch5, const beforeparty::invitation::Result& ch7);

/// The rest of week 2 after chapter 13 (10_not_two_days/WeekClose.cpp), no card, every route: Wednesday night (Nika's call with the two mugs
/// after Moscow, her chat if she called and he did not go), Thursday: `soreThursday` with Yara, the release, the swings
/// alone and Barsuk's call. «Не на два дня» (Thursday 19:52) and the Friday follow it.
kn::Scene<> weekClose(Ledger& L, const beforeparty::invitation::Result& ch7);

/// «Абонемент», Thursday morning (10_not_two_days/SoreThursday.cpp, pictures of 07_gym), played by `weekClose` after the gym of
/// Wednesday: sore legs, nothing more (no second session).
kn::Scene<> soreThursday();

/// «Не на два дня» (05_beforeparty/10_not_two_days), no number: back from Moscow and nika ≥ Thresholds::nikaMoveTalk. Week 2
/// Thursday evening: Nika's «приезжай ещё. только не на два дня» and his answer on the spot, «дай мне подумать пару дней»
/// (owner, 2026-12-14). The bosses and the ticket are the Saturday after the party (Parts.h c7Saturday).
kn::Scene<beforeparty::not_two_days::Move> chapterNotTwoDays(Ledger& L);

/// The Saturday after the party, no card (06_finale/03_morning/Saturday.cpp), played by Start.cpp after `chapterFriday`:
/// only where he asked Nika for two days on the Thursday (not_two_days::Move::WAITING). «ну что, приедешь?», «переезд» and
/// «одиночество», the ticket «в один конец» for the Sunday, he tells Kuni, then Barsuk and Yara by messenger. Sets `move`
/// and `barsuk` of `r`.
kn::Scene<beforeparty::not_two_days::Move> c7Saturday(Ledger& L, beforeparty::invitation::Result& r);

/// The girl his parents asked about at the dinner of «Отцы и дети» (09_parents/ParentMeet.cpp): the one he named in ch8 or
/// Kuni's diary across the memory boundary; none = dad's «ни пары». Read by: her Friday line (Friday.cpp c7Friday).
AOptional<AStringView> girlParentsAskedAbout(const Ledger& L, const world::care::Result& ch5);

/// «Глава 14. Пятница» (06_finale/01_friday, 02_her_chats), every route that is still in the dream: Barsuk's party (of
/// Nika's offer he says nothing), then how Kuni's chats ended. Fills `friday`, `barsuk`, `yara*` and `chats` of `r`.
kn::Scene<> chapterFriday(Ledger& L, beforeparty::invitation::Result& r, const meeting::chats::Result& ch3, const world::care::Result& ch5,
                          const meeting::interlude2::Result& inv2, const crisis::crisis::Result& ch6);

/// «Глава 15. Утро» (06_finale/03_morning), the normal variant 8.1–8.7. Sets `ending` with `finale_act::morning::resolveEnding`.
kn::Scene<finale_act::morning::Result> chapter8(Ledger& L, const world::care::Result& ch5, const meeting::interlude2::Result& inv2,
                                                const crisis::crisis::Result& ch6, const beforeparty::invitation::Result& ch7,
                                                const memory::cabinet::Result& inv5);

/// The 💀 morning «Ваш чай, мой господин» (no choices): «Глава 12. Утро» right after «Ассистентка». The only 💀: after the
/// crisis she never dies, whatever her self is.
kn::Scene<> skullMorning(const Ledger& L);

/// The epilogue after chapter 8: an exhaustive `match` on `ch8.ending` (Start.cpp and the route sandboxes use it).
kn::Scene<> epilogue(const Ledger& L, const beforeparty::invitation::Result& ch7, const finale_act::morning::Result& ch8,
                     const memory::cabinet::Result& inv5);

// Epilogues (IRL). Each one ends with `co_await theEnd(L, EndingId::…, KuniAfter::…)` and never returns.
/// The 🪂 Ника ending proper (also the exit of 💀 when he did not grieve and Nika is close, `kuni` = DELETED): she went with
/// him in the phone, fell silent (her choice at the Final), or he deleted her.
kn::Scene<> epilogueNikaCore(Ledger L, const beforeparty::invitation::Result& ch7, finale_act::morning::KuniAfterMove kuni);
/// The 💀 epilogue: right after chapter 6, chapter 7 never happened.
kn::Scene<> epilogueSkull(const Ledger& L);
kn::Scene<> epilogueOnePercent(const Ledger& L, const beforeparty::invitation::Result& ch7);
kn::Scene<> epilogueBaby(const Ledger& L, const finale_act::morning::EndBaby& end, const beforeparty::invitation::Result& ch7,
                         const memory::cabinet::Result& inv5);
/// «Издалека»: the same pages as 🍼's with her own words; `shortOf` is what «я тебя вижу» lacked (PawGap, never DAUGHTER).
kn::Scene<> epilogueFar(const Ledger& L, const finale_act::morning::EndFar& end, const beforeparty::invitation::Result& ch7,
                        const memory::cabinet::Result& inv5);
kn::Scene<> epilogueJumpNika(const Ledger& L, const beforeparty::invitation::Result& ch7, const finale_act::morning::EndJumpNika& end);
kn::Scene<> epilogueJumpYara(const Ledger& L, const beforeparty::invitation::Result& ch7);
kn::Scene<> epiloguePaw(const Ledger& L, const beforeparty::invitation::Result& ch7);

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
kn::Scene<> pseudoKamori(const Ledger& L, const world::care::Result& ch5);   // 🖼 «Камори», from chapter 7 (Yara's text on his phone only if yaraCalls)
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
