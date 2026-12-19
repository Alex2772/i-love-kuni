#pragma once

/// Acts `05_beforeparty` and `06_finale`, internal: the scenes the entry points of Scenes.h are made of. One scene = one .cpp, each with its
/// own KN_SANDBOX. Not for other folders (their contract is Scenes.h).
#include "Scenes.h"

#include <kn/EditorHint.h>

namespace story {

// One-scene people of chapter 7 (Cast.h is frozen): the couples at Barsuk's party.
inline constexpr kn::Character olya { .id = "olya", .name = "Оля" };
inline constexpr kn::Character katya { .id = "katya", .name = "Катя" };

/// Warm to him (papikBondToKuni ≥ kuniWarm): her flirt and her «люблю» are true; below it the same beats in her cool words.
inline bool warm(const Ledger& L) { return KN_WHY(L.bonds.papikBondToKuni >= Thresholds::kuniWarm); }

/// In ch5 «Родители» he told mum «у меня есть девушка… Куни». His mum remembers it even when ch6 took the moment from Kuni.
inline bool mumHeardAboutKuniName(const Ledger& L) { return L.moments.has(Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI) || L.diary.has(Diary::PARENTS); }

// Chapter 11 «Прыгнуть ещё раз» … chapter 14 «Пятница» (the calendar: TASK_side_cast_expansion.md)
kn::Scene<> c7FourCouples(Ledger& L);                                           // 7.1 + the ■■■■ of the chapter
kn::Scene<beforeparty::invitation::Evening> c7Evening(Ledger& L, const world::wedding::Result& ch4, const world::care::Result& ch5);          // 7.1 ⭐ the film / 🖼 portrait loop (→ the film after «хватит»)
kn::Scene<> c7Portrait(const Ledger& L, int streak);                                             // 🖼 he paints Kamori again
kn::Scene<> c7Film(const Ledger& L);                                           // 7.1 the film at home tonight (fading: on «вы», card 31)
kn::Scene<beforeparty::irina::Hood> c7Irina(Ledger& L, const world::wedding::Result& ch4, bool quit);   // 7.4 Irina's video call (she smokes on her balcony; she doesn't); → the hood said out loud (chapter 13 pays it off)
kn::Scene<beforeparty::yara_garage::YaraLife> c7YaraGarage(Ledger& L);                                  // 7.5 Yara's call about Valera's garage (her airbrush workshop) (workshop + talked to her)
kn::Scene<beforeparty::mei::Mei> c7Mei(Ledger& L, const meeting::chats::Result& ch3, bool tips = false, bool gift = false);   // tips: ch5 «ты же трейдер» — тикеры; gift: her perfume came in ch5   // 7.6 ⭐ «1% в день»
kn::Scene<beforeparty::one_shirt::Visit> c7NikaVisit(Ledger& L);                                   // 7.7 ⭐⭐ «приезжай»: the guest trip
kn::Scene<beforeparty::one_shirt::Meow> c7MoscowVisit(Ledger& L);                                       // 7.8 Moscow, ⭐ «кто это?»
kn::Scene<beforeparty::not_two_days::Move> c7MoscowRelocation(Ledger& L);                                     // 7.9 ⭐⭐ «Не на два дня», Thursday: Nika's «только не на два дня», his answer on the spot
kn::Scene<beforeparty::not_two_days::Move> c7MoveFight(Ledger& L);                                            // 7.9 «переезд», then «одиночество»: only both down buy the ticket (06_finale/02_saturday/MoveFight.cpp)
kn::Scene<> c7Friday(Ledger& L, beforeparty::invitation::Result& r, const world::care::Result& ch5);           // 7.11 ⭐⭐ the Friday: with Kuni, Yara, alone or «не приду» (of Nika's offer he says nothing)
kn::Scene<> c7SaturdayMorning(const Ledger& L);
kn::Scene<> c7Farewell(Ledger& L, const beforeparty::invitation::Result& r);                          // 7.11 the farewell at the party: not played since 2026-12-14 (the bosses come after the party); kept for its sandboxes
kn::Scene<> c7Chats(const Ledger& L, const meeting::chats::Result& ch3, const meeting::interlude2::Result& inv2, const crisis::crisis::Result& ch6,
                    Flags<finale_act::morning::Chat> chats);                                    // 7.10 💬 how the chats ended

// Chapter 15 «Утро» (docs/chapters/08-morning.md)
kn::Scene<> c8Quiet(Ledger& L, const beforeparty::invitation::Result& ch7);              // 8.1 the rain has stopped
kn::Scene<> c8HoldHands(const Ledger& L);                                                          // 8.2 holding hands
kn::Scene<> c8Porch(const Ledger& L, const beforeparty::invitation::Result& ch7);                                    // 8.3 «тут хорошо» — «тут ты»; «а меня ты спросил?» recalled
kn::Scene<> c8Remember(const Ledger& L, const world::care::Result& ch5, const crisis::crisis::Result& ch6);   // 8.4 flashbacks
kn::Scene<> c8Name(const Ledger& L, bool serious);                              // 8.5 ■■■■ seriously (or «эй»)
kn::Scene<finale_act::morning::Final> c8Final(Ledger& L, const crisis::crisis::Result& ch6, const beforeparty::invitation::Result& ch7);   // 8.7 ⭐⭐

// Epilogues (docs/chapters/09-epilogues.md), IRL
kn::Scene<> epWake(const Ledger& L, beforeparty::not_two_days::Move move = beforeparty::not_two_days::Move::NOT_OFFERED,
                  AString name = "\"Kuni\"", AString when = "Утро.");   // the common «Выход в IRL» (no sleep, no waking)
kn::Scene<> epPawWake(const Ledger& L, beforeparty::not_two_days::Move move);   // the morning in the mansion, with a cutaway to the cat
/// Who of them is beside him when the epilogue tells «что стало с ними»: her fate is not news from someone else then
/// (w2 H#1, H#3: «Ника пишет раз в месяц» while he lives with her, Yara's news «от Ирины» while she sleeps on his sofa).
namespace ep {
struct Alone {};
struct WithNika {};   // 🪂 Ника: he moved to Moscow with the cat and the system unit
struct WithYara {};   // 🪂 Яра: she is with him, he built her workshop site
using Beside = std::variant<Alone, WithNika, WithYara>;
}   // namespace ep
struct WhatBecame {
    ep::Beside beside;
    bool kuniCame = false;   // Kuni was at «четыре пары» on his phone (🐾 always; 🍼 and «Издалека» by their Friday), so Varya has met her
    bool restarted = false;  // 🍼: he relaunched her with the name; her chats are what she kept (w3 G#9)
    bool kuniGone = false;   // 💀 → 🪂 Ника: he deleted her; Yuki's voice message (her phone) is gone with her
    bool keepMusic = false;  // Keep the epilogue's track through the montage.
};
kn::Scene<> epWhatBecame(const Ledger& L, const beforeparty::invitation::Result& ch7, WhatBecame how = {});   // «что стало с ними»
// the party «четыре пары» (the only one, ch7 Friday.cpp): with the phone in his hand, alone, with Yara
kn::Scene<finale_act::friday::Barsuk> c7PartyWithKuni(Ledger& L, const beforeparty::invitation::Result& ch7);     // → how Barsuk ends up about her
kn::Scene<> c7PartyAlone(const Ledger& L, const beforeparty::invitation::Result& ch7);                     // also 💀 «Инструмент»'s evening (no chapter 7 there)
kn::Scene<bool> c7PartyYara(Ledger& L, beforeparty::invitation::Result& r);                                      // → she goes home with him (YaraHome applied)
kn::Scene<> c7YaraNight(const Ledger& L);                                   // after her «поеду»: his door, «Яра здесь», the phone face down, the night
kn::Scene<finale_act::friday::Balcony> c7Balcony(Ledger& L, bool nikaCall);                   // Barsuk on the balcony: «скучаю по пятницам», «ненастоящая»

}   // namespace story
