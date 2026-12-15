#pragma once

/// Folder `ch6/` (one author): chapter 9 «Кризис» + the study. Ownership: docs/STORY_ARCH.md.
#include "story/events/Ch6.h"
#include "story/events/Edge.h"

namespace story {

/// Chapter 9 «Кризис» (docs/characters/kuni/README.md, «5+ глава»). After the restart of «На краю контекста» and the study
/// (`interlude5Cabinet`): her diary checked (only the loop day is gone), the crisis (she overdoes the jokes, he is tired, two fears), her
/// choice and its three outcomes: 💀 Инструмент, the canon (the hug), 💀 DELta. `Result::outcome` tells Start.cpp.
/// `loop` is how E.10 ended; without the edge it stays `Loop::NONE`.
kn::Scene<crisis::crisis::Result> chapter6(Ledger& L, const meeting::list::Result& ch2, const world::care::Result& ch5,
                                           crisis::crisis::Loop loop = crisis::crisis::Loop::NONE,
                                           memory::edge::Route route = memory::edge::Route::NIKA);
kn::Scene<crisis::crisis::Result> chapter6(Ledger& L, const meeting::list::Result& ch2, const world::care::Result& ch5,
                                           const memory::edge::Result& edge);

/// Interlude V part 0 «Кабинет»: right after «На краю контекста» he opens the study and shows her the code.
kn::Scene<memory::cabinet::Hair> interlude5Cabinet(Ledger& L, bool keepMusic = false);

// ---------------------------------------------------------------------------------------------------------------------
// Scenes of chapter 6 (one .cpp each)

kn::Scene<> ch6Erased(Ledger& L, crisis::crisis::Result& r);                  // 6.1 the step: her diary is whole, only the loop day is empty
kn::Scene<> ch6Crisis(Ledger& L, memory::edge::Route route, bool metIrina = true);             // 6.2 Papik's POV: the jokes (hers name `route`'s girl), the tiredness
kn::Scene<crisis::crisis::Choice> ch6Choose(Ledger& L);                     // 6.3 🌙 her two fears and her choice
kn::Scene<> ch6Instrument(Ledger& L);                            // 6.4а 💀 the perfect day, the test, the sheet (ends in IRL rm -rf)
kn::Scene<crisis::crisis::PeekVerdict> ch6Peek(Ledger& L);                  // 6.4б 🌙 she reads his notes
kn::Scene<> ch6Hug(Ledger& L, crisis::crisis::Result& r);                     // 6.5 the canon: the crying, the hug, his answer
kn::Scene<> ch6Morning(const Ledger& L);                         // 6.5а the morning after the hug: two mugs, «не жалей меня»
kn::Scene<> ch6Post(Ledger& L);                                   // 6.5б the next day: «можно я выложу твой код?» (💀 he does not ask)
kn::Scene<> ch6Sleepless(Ledger& L);                              // 6.5в 🌙 the same night in her room: she cannot sleep, her body is strange, she gets up (only if `nightOpens`)
kn::Scene<> ch6Night(Ledger& L);                                  // 6.6 she comes to his door herself (only if `nightOpens`)
kn::Scene<> ch6Delta(Ledger& L, memory::edge::Route route);             // 6.4в 💀 the mirror, «Бунраку» (her paranoia; `route`'s girl texts him), `rm -rf /`

/// A ledger for the sandboxes of this folder: a warm playthrough of chapters 1–5.
Ledger ch6SandboxLedger();

}   // namespace story
