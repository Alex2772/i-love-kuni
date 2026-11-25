#pragma once

/// Folder `ch4/` (one author): chapter 5 «Мэй» + interlude III «жаль» / «Невидимка». Ownership: docs/STORY_ARCH.md.
#include "story/events/Ch4.h"

namespace story {

/// The voice of his laziness, off the frame (ch4Doubt); the clicker «лень» of ch4Door is the same one, given a body.
inline constexpr kn::Character laziness { .id = "laziness", .name = "Лень" };

// Chapter 4 scenes, in order (one .cpp each). They apply their choices to the ledger themselves (pick()).
kn::Scene<ch4::Mei> ch4Mei(Ledger& L, const Ch3Result& ch3);                                 // 4.1 the call with Mei
kn::Scene<ch4::OnlyOption> ch4Wedding(Ledger& L, const Ch3Result& ch3, const Inv2Result& inv2,
                                      const ch4::Mei& mei);                                  // 4.2
/// 4.2: what Kuni reads off his phone «с интонацией робота», word for word what Mei said or wrote on this route (Nika's
/// chat when Mei was silenced in ch3). Story.KuniQuotesMeiWordForWord holds it to Mei.cpp.
AStringView quoteOf(const Ch3Result& ch3, const ch4::Mei& mei);
kn::Scene<ch4::NikaCall> ch4NikaCall(Ledger& L, const Ch3Result& ch3);                       // 4.3
kn::Scene<> ch4Sister();                                                                     // 4.3б «к сестре»: Kuni decides «я с тобой»
/// Chapter 6 «Мастерская» opens here: the morning, «ну чё, идёшь на аэрографию?», go or stay home.
kn::Scene<ch4::Airbrush> ch4Morning(Ledger& L);
kn::Scene<ch4::Doubt> ch4Doubt(Ledger& L);  // 6.0а «Сомнения»: a whole drawn page, «лень» talks him out of the trip
kn::Scene<ch4::Airbrush> ch4Door(Ledger& L);   // 6.0б «Сборы»: the clicker «лень» at the front door
kn::Scene<> ch4HomeDay();                                                                    // AirbrushStay: the day at home instead
kn::Scene<> ch4Workshop(Ledger& L);                                                          // AirbrushGo
kn::Scene<ch4::Yara> ch4Yara(Ledger& L, const Ch2Result& ch2);                               // 4.5
kn::Scene<ch4::Lap> ch4Bumps(Ledger& L);                            // 4.6
kn::Scene<ch4::Evening> ch4Evening(Ledger& L, bool workshop);                                               // 4.6б
kn::Scene<ch4::NotReal> ch4NotReal(Ledger& L);                                               // 4.7
kn::Scene<ch4::NoteChoice> ch4Note(Ledger& L, const ch4::NikaCall& nikaCall, bool workshop);                // 4.8

// Interlude III scenes (docs/chapters/04n-invisible.md)
kn::Scene<inv3::Phrase> inv3Alarm(Ledger& L);                                                // А
kn::Scene<> inv3Potion();                                                                    // Б.1–Б.2
kn::Scene<inv3::ReadNika> inv3Notes(Ledger& L, const Ch4Result& ch4, inv3::NotesSeen& seen);                      // Б.3–Б.4
kn::Scene<inv3::Freeze> inv3Centimetre(Ledger& L);                                           // Б.5
kn::Scene<> inv3Shirt(const Inv3Result& r, bool workshop);   // `workshop`: Ch4Result.workshop (Yara is in his life)                                                  // Б.6

/// Chapter 4 (docs/chapters/04-mei.md). Ends with «Ахуенная ты тянка. жаль не настоящая».
kn::Scene<Ch4Result> chapter4(Ledger& L, const Ch2Result& ch2, const Ch3Result& ch3, const Inv2Result& inv2);

/// Interlude III «жаль» + «Невидимка» (docs/chapters/04n-invisible.md, parts А and Б.1–Б.6), POV Kuni.
/// Б.7 (the morning, the choker) is chapter 5.
kn::Scene<Inv3Result> interlude3(Ledger& L, const Ch1Result& ch1, const Ch4Result& ch4);

}   // namespace story
