#pragma once

/// Folder `ch1/` (one author): chapter 1 «Мокрая киска» + interlude I «sat». Ownership: docs/STORY_ARCH.md.
#include "story/events/Ch1.h"

namespace story {

/// Chapter 1 (docs/chapters/01-rain.md). Starts with its chapter card; the ledger comes with the start values.
kn::Scene<Ch1Result> chapter1(Ledger& L);

/// Interlude I «sat» (docs/chapters/01n-sat.md), POV Kuni.
kn::Scene<Inv1Result> interlude1(Ledger& L, const Ch1Result& ch1);

// ---------------------------------------------------------------------------------------------------------------------
// Chapter 1 scenes, in order (one .cpp each, each with its KN_SANDBOX).

kn::Scene<> ch1Dining();                                   // 1.1 the table for twelve, 03:47, «0 новых»
kn::Scene<ch1::Approach> ch1Bell(Ledger& L);               // 1.2 «динь», the fence, ⭐ how to approach
kn::Scene<> ch1Marble();                                 // 1.3 the clock, the stairs, the tail
kn::Scene<ch1::Lap> ch1Fireplace(Ledger& L);               // 1.4 the towel, «у тебя тут горячо», ⭐ lap
kn::Scene<ch1::Name> ch1Name(Ledger& L);                   // 1.5 tea, «Куни», ⭐ the name
kn::Scene<> ch1Night(const ch1::Lap& lap);                 // 1.6 she sleeps in the armchair, he on the sofa
kn::Scene<ch1::Maid> ch1Morning(Ledger& L, const ch1::Name& name);   // 1.7 the uniform, toast, ⭐ the maid
kn::Scene<> ch1Clock();                                    // 1.8 03:47, the cat on the clock

// ---------------------------------------------------------------------------------------------------------------------
// Interlude I scenes.

kn::Scene<> inv1Walk();                                              // I.1 the chandelier, 12 chairs, the mirror
kn::Scene<> inv1Oracle();                                            // I.2 the Oracle: sat / unsat
kn::Scene<inv1::Entry> inv1Diary(Ledger& L, const Ch1Result& ch1);   // I.3 📝 the first entry
kn::Scene<inv1::Pubert> inv1Pubert(Ledger& L);                       // I.4 💬 «ну позязя»
kn::Scene<> inv1Dawn(const inv1::Pubert& pubert);                    // I.5 she falls asleep by the sofa

}   // namespace story
