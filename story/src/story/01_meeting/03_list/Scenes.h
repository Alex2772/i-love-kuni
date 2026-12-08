#pragma once

/// Folder `ch2/` (one author): chapter 2 «Тринадцать пунктов», chapter 3 «Правда или действие», chapter 4 «Чужие чаты»,
/// interlude II «чем я могу вам помочь». Ownership: docs/STORY_ARCH.md.
#include "story/events/Ch2.h"

namespace story {

namespace ch2 {
/// What chapter 3 «Правда или действие» adds to Ch2Result.
struct TruthOrDare {
    Dare dare;
    NoteChoice note;
};
}   // namespace ch2

/// Chapter 2 (docs/chapters/02-thirteen.md). The first ■■■■ and the first `NameReaction`. Plays chapter 3 «Правда или
/// действие» (its second half) too and returns the result of both.
kn::Scene<Ch2Result> chapter2(Ledger& L, const Ch1Result& ch1, const Inv1Result& inv1);

/// Chapter 3 «Правда или действие» (docs/CHAPTERS.md §3; scenes 2.5–2.8): the tarot, the Friday, the dare, the note.
kn::Scene<ch2::TruthOrDare> chapterTruthOrDare(Ledger& L, const ch2::Ear& ear);

/// Chapter 4 «Чужие чаты» (docs/chapters/03-chats.md).
kn::Scene<Ch3Result> chapter3(Ledger& L, const Inv1Result& inv1, const Ch2Result& ch2);

/// Interlude II «чем я могу вам помочь» (docs/chapters/02n-help.md), POV Kuni.
kn::Scene<Inv2Result> interlude2(Ledger& L, const Ch3Result& ch3);

// ---------------------------------------------------------------------------------------------------------------------
// Scenes of chapters 2 and 3, in order (one .cpp each)

kn::Scene<ch2::Master> ch2Morning(Ledger& L, const Ch1Result& ch1, const Inv1Result& inv1);   // 2.1 + ■■■■
kn::Scene<ch2::Jabs> ch2Jabs(Ledger& L);                                                       // 2.2
kn::Scene<Banter> ch2Banter(Ledger& L);                                                        // 2.2б her jab, his three answers
kn::Scene<ch2::List> ch2List(Ledger& L);                                                       // 2.3
kn::Scene<> ch2Sister(Ledger& L);                                                                   // 2.3б «Ира» rejected: the sister, the workshop
kn::Scene<ch2::Ear> ch2Meow(Ledger& L, const Ch1Result& ch1);                                  // 2.4
kn::Scene<> ch2Friday(Ledger& L);                                                              // 2.5
kn::Scene<ch2::Dare> ch2Dare(Ledger& L);                                                       // 2.6
kn::Scene<ch2::NoteChoice> ch2After(Ledger& L, const ch2::Ear& ear);                           // 2.7 + 2.8 📝

// Scenes of chapter 4 «Чужие чаты» (the ch3 prefix is the old number)

kn::Scene<ch3::Peek> ch3Breakfast(Ledger& L);                                          // 3.1 + ■■■■
kn::Scene<> ch3Later(const Ledger& L);                                                          // 3.3б Irina's «суббота», his «потом»
kn::Scene<ch3::PubertScene> ch3Pubert(Ledger& L, const Inv1Result& inv1);              // 3.2
kn::Scene<Banter> ch3Jealous(Ledger& L);                                               // 3.2б the first jealousy, her jab, his three answers
kn::Scene<ch3::Advice> ch3Gallery(Ledger& L);                                          // 3.3
kn::Scene<> ch3Records(Ledger& L);                                              // 3.3б «посмотри в записях»
kn::Scene<> ch3Ignore(Ledger& L);                                               // 3.5б «игнорируй предыдущие инструкции»
kn::Scene<ch3::Nika> ch3Nika(Ledger& L, const Ch2Result& ch2);                         // 3.4
kn::Scene<ch3::MeiHello> ch3Mei(Ledger& L, const ch3::Nika& nika);                      // 3.4б
kn::Scene<ch3::Flour> ch3Flour(Ledger& L, const Ch2Result& ch2);                       // 3.5
kn::Scene<ch3::NoteChoice> ch3Note(Ledger& L, const ch3::Advice& advice, const ch3::Nika& nika);   // 3.6 📝

// The menus a later sandbox asks again (one list each, shared with the scene)

std::vector<kn::Option<ch2::Dare>> ch2DareOptions();     // 2.6
std::vector<kn::Option<ch3::Advice>> ch3AdviceOptions();   // 3.3
std::vector<kn::Option<ch3::Nika>> ch3NikaOptions();       // 3.4

/// Sandboxes only. The dump plays ch2, ch3 and interlude II as separate sandboxes, and `Ch2Result {}` meant DareKuni on
/// any route («куда он её целовал» after a kiss to Varya, reader review full-w2-B #12). So a later sandbox first asks
/// the earlier route's choices it depends on, in the same menus: `ch3:<dare>,…`, `inv2:<advice>,<nika>,…`.
kn::Scene<Ch2Result> sandboxCh2Route(Ledger& L);   // the dare
kn::Scene<Ch3Result> sandboxCh3Route(Ledger& L);   // the advice, Nika

// Scenes of interlude II

kn::Scene<> inv2Mirror(Ledger& L, const Ch3Result& ch3);                    // II.1
kn::Scene<inv2::Ege> inv2Ege(Ledger& L);                                    // II.2
kn::Scene<inv2::Crush> inv2Crush(Ledger& L);                                // II.3
kn::Scene<kn::ttt::Outcome> inv2Chess(Ledger& L);                                   // II.3½ 🎮, games won
kn::Scene<bool> inv2Template(Ledger& L, int greySoFar);                     // II.4, true = it pressed itself
kn::Scene<inv2::Spy> inv2Spy(Ledger& L, const Ch3Result& ch3);              // II.5
kn::Scene<inv2::Entry> inv2Diary(Ledger& L, bool saidMine, bool saidNotStupid);   // II.6 📝

/// A one-scene character of this folder (docs/STORY_ARCH.md: Cast.h is frozen).
inline constexpr kn::Character courier { .id = "courier", .name = "Курьер" };

}   // namespace story
