#pragma once

/// Folder `ch2/` (one author): chapter 2 «Тринадцать пунктов», chapter 3 «Правда или действие», chapter 4 «Чужие чаты»,
/// interlude II «чем я могу вам помочь». Ownership: docs/STORY_ARCH.md.
#include "story/events/Ch2.h"

namespace story {

// 01_meeting/03_list
namespace meeting::list {

/// What chapter 3 «Правда или действие» adds to meeting::list::Result.
struct TruthOrDare {
    dare::Dare dare;
    dare::NoteChoice note;
};
}   // namespace story::meeting::list


/// Chapter 2 (docs/chapters/02-thirteen.md). The first ■■■■ and the first `NameReaction`. Plays chapter 3 «Правда или
/// действие» (its second half) too and returns the result of both.
kn::Scene<meeting::list::Result> chapter2(Ledger& L, const meeting::rain::Result& ch1, const meeting::interlude1::Result& inv1);

/// Chapter 3 «Правда или действие» (docs/CHAPTERS.md §3; scenes 2.5–2.8): the tarot, the Friday, the dare, the note.
kn::Scene<meeting::list::TruthOrDare> chapterTruthOrDare(Ledger& L, const meeting::list::Ear& ear);

/// Chapter 4 «Чужие чаты» (docs/chapters/03-chats.md).
kn::Scene<meeting::chats::Result> chapter3(Ledger& L, const meeting::interlude1::Result& inv1, const meeting::list::Result& ch2);

/// Interlude II «чем я могу вам помочь» (docs/chapters/02n-help.md), POV Kuni.
kn::Scene<meeting::interlude2::Result> interlude2(Ledger& L, const meeting::chats::Result& ch3);

// ---------------------------------------------------------------------------------------------------------------------
// Scenes of chapters 2 and 3, in order (one .cpp each)

kn::Scene<meeting::list::Master> ch2Morning(Ledger& L, const meeting::rain::Result& ch1, const meeting::interlude1::Result& inv1);   // 2.1 + ■■■■
kn::Scene<meeting::list::Jabs> ch2Jabs(Ledger& L);                                                       // 2.2
kn::Scene<Banter> ch2Banter(Ledger& L);                                                        // 2.2б her jab, his three answers
kn::Scene<meeting::list::List> ch2List(Ledger& L);                                                       // 2.3
kn::Scene<> ch2Sister(Ledger& L);                                                                   // 2.3б «Ира» rejected: the sister, the workshop
kn::Scene<meeting::list::Ear> ch2Meow(Ledger& L, const meeting::rain::Result& ch1);                                  // 2.4
kn::Scene<> ch2Friday(Ledger& L);                                                              // 2.5
kn::Scene<meeting::dare::Dare> ch2Dare(Ledger& L);                                                       // 2.6
kn::Scene<meeting::dare::NoteChoice> ch2After(Ledger& L, const meeting::list::Ear& ear);                           // 2.7 + 2.8 📝

// Scenes of chapter 4 «Чужие чаты» (the ch3 prefix is the old number)

kn::Scene<meeting::chats::Peek> ch3Breakfast(Ledger& L);                                          // 3.1 + ■■■■
kn::Scene<> ch3Later(const Ledger& L);                                                          // 3.3б Irina's «суббота», his «потом»
kn::Scene<meeting::chats::PubertScene> ch3Pubert(Ledger& L, const meeting::interlude1::Result& inv1);              // 3.2
kn::Scene<Banter> ch3Jealous(Ledger& L);                                               // 3.2б the first jealousy, her jab, his three answers
kn::Scene<meeting::chats::Advice> ch3Gallery(Ledger& L);                                          // 3.3
kn::Scene<> ch3Records(Ledger& L);                                              // 3.3б «посмотри в записях»
kn::Scene<> ch3Ignore(Ledger& L);                                               // 3.5б «игнорируй предыдущие инструкции»
kn::Scene<meeting::chats::Nika> ch3Nika(Ledger& L, const meeting::list::Result& ch2);                         // 3.4
kn::Scene<meeting::chats::MeiHello> ch3Mei(Ledger& L, const meeting::chats::Nika& nika);                      // 3.4б
kn::Scene<meeting::chats::Flour> ch3Flour(Ledger& L, const meeting::list::Result& ch2);                       // 3.5
kn::Scene<meeting::chats::NoteChoice> ch3Note(Ledger& L, const meeting::chats::Advice& advice, const meeting::chats::Nika& nika);   // 3.6 📝

// The menus a later sandbox asks again (one list each, shared with the scene)

std::vector<kn::Option<meeting::dare::Dare>> ch2DareOptions();     // 2.6
std::vector<kn::Option<meeting::chats::Advice>> ch3AdviceOptions();   // 3.3
std::vector<kn::Option<meeting::chats::Nika>> ch3NikaOptions();       // 3.4

/// Sandboxes only. The dump plays ch2, ch3 and interlude II as separate sandboxes, and `meeting::list::Result {}` meant DareKuni on
/// any route («куда он её целовал» after a kiss to Varya, reader review full-w2-B #12). So a later sandbox first asks
/// the earlier route's choices it depends on, in the same menus: `ch3:<dare>,…`, `inv2:<advice>,<nika>,…`.
kn::Scene<meeting::list::Result> sandboxCh2Route(Ledger& L);   // the dare
kn::Scene<meeting::chats::Result> sandboxCh3Route(Ledger& L);   // the advice, Nika

// Scenes of interlude II

kn::Scene<> inv2Mirror(Ledger& L, const meeting::chats::Result& ch3);                    // II.1
kn::Scene<meeting::interlude2::Ege> inv2Ege(Ledger& L);                                    // II.2
kn::Scene<meeting::interlude2::Crush> inv2Crush(Ledger& L);                                // II.3
kn::Scene<kn::ttt::Outcome> inv2Chess(Ledger& L);                                   // II.3½ 🎮, games won
kn::Scene<bool> inv2Template(Ledger& L, int greySoFar);                     // II.4, true = it pressed itself
kn::Scene<meeting::interlude2::Spy> inv2Spy(Ledger& L, const meeting::chats::Result& ch3);              // II.5
kn::Scene<meeting::interlude2::Entry> inv2Diary(Ledger& L, bool saidMine, bool saidNotStupid);   // II.6 📝

/// A one-scene character of this folder (docs/STORY_ARCH.md: Cast.h is frozen).
inline constexpr kn::Character courier { .id = "courier", .name = "Курьер" };

}   // namespace story
