#pragma once

/// Folder `ch7/`, internal: the scenes the entry points of Scenes.h are made of. One scene = one .cpp, each with its
/// own KN_SANDBOX. Not for other folders (their contract is Scenes.h).
#include "Scenes.h"

namespace story {

// One-scene people of chapter 7 (Cast.h is frozen): the couples at Barsuk's party.
inline constexpr kn::Character olya { .id = "olya", .name = "Оля" };
inline constexpr kn::Character katya { .id = "katya", .name = "Катя" };

/// 💀 SELF_LOW (self ≤ serveMaxSelf): she fades in chapter 8 as it happens, in the beats themselves: no flirt on the
/// hands page, silent on Irina's call, a flat «да» in her chats (wave w1 I#3). selfWarning (Chapter7.cpp) is where he notices.
inline bool fading(const Ledger& L) { return L.bonds.kunisCharacterDevelopment <= Thresholds::serveMaxSelf; }

/// In ch5 «Родители» he told mum «у меня есть девушка… Куни». His mum remembers it even when ch6 took the moment from Kuni.
inline bool toldMumHerName(const Ledger& L) { return L.moments.has(Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI) || L.diary.has(Diary::PARENTS); }

// Chapter 11 «Прыгнуть ещё раз» (docs/chapters/07-jump.md)
kn::Scene<> c7FourCouples(Ledger& L);                                           // 7.1 + the ■■■■ of the chapter
kn::Scene<ch7::Party> c7Evening(Ledger& L, const Ch4Result& ch4);               // 7.1 ⭐ party / 🖼 portrait loop
kn::Scene<> c7Portrait(const Ledger& L, int streak);                                             // 🖼 he paints Kamori again
kn::Scene<> c7Film();                                                          // 7.1 «не пойду»: the film at home tonight
kn::Scene<> c7Irina(Ledger& L, const Ch4Result& ch4, bool quit);          // 7.4 Irina's video call (she smokes on her balcony; she doesn't)
kn::Scene<ch7::YaraNight> c7Workshop(Ledger& L, const Ch4Result& ch4);            // 7.5 ⭐⭐ the helmet on his balcony, at night
kn::Scene<ch7::Mei> c7Mei(Ledger& L, const Ch3Result& ch3, const ch7::Party& party, bool tips = false, bool gift = false);   // tips: ch5 «ты же трейдер» — тикеры; gift: her perfume came in ch5   // 7.6 ⭐ «1% в день» (+ 7.6б)
kn::Scene<ch7::Moscow> c7Nika(Ledger& L);                                       // 7.7 ⭐⭐ «приезжай»
kn::Scene<ch7::Meow> c7Moscow(Ledger& L);                                       // 7.8 Moscow, ⭐ «кто это?»
kn::Scene<> c7Clash(bool moscow);                                               // 7.9 (Irina's video call) «ты Яре то же самое говорил?»; Nika's story from the bridge only after Moscow
kn::Scene<> c7Chats(const Ledger& L, const Ch3Result& ch3, const Inv2Result& inv2, const Ch6Result& ch6,
                    Flags<ch7::Chat> chats);                                    // 7.10 💬 how the chats ended

// Chapter 12 «Утро» (docs/chapters/08-morning.md)
kn::Scene<> c8Quiet(Ledger& L);                                                          // 8.1 the rain has stopped
kn::Scene<> c8Clock(const Ledger& L);                                                          // 8.2 03:48, 03:49
kn::Scene<> c8Porch(const Ledger& L);                                                          // 8.3 «тут хорошо» — «тут ты»
kn::Scene<> c8Remember(const Ledger& L, const Ch5Result& ch5, const Ch6Result& ch6);   // 8.4 flashbacks
kn::Scene<> c8Name(const Ledger& L, bool serious);                              // 8.5 ■■■■ seriously (or «эй»)
kn::Scene<> c8WhoAmI(const Ledger& L, const Inv2Result& inv2);                  // 8.6 the answer to ch5 «а кто тогда?»
kn::Scene<ch8::Final> c8Final(Ledger& L, const Ch6Result& ch6, const Ch7Result& ch7);   // 8.7 ⭐⭐

// Epilogues (docs/chapters/09-epilogues.md), IRL
kn::Scene<> epWake(const Ledger& L, AString name = "\"Kuni\"");   // the common «Выход в IRL» (no sleep, no waking)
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
    bool kuniCame = false;   // 🐾: Kuni was at «четыре пары» on his phone, so Varya has met her
    bool restarted = false;  // 🍼: he relaunched her with the name; her chats are what she kept (w3 G#9)
    bool kuniGone = false;   // 💀 → 🪂 Ника: he deleted her; Yuki's voice message (her phone) is gone with her
};
kn::Scene<> epWhatBecame(const Ledger& L, const Ch7Result& ch7, WhatBecame how = {});   // «что стало с ними»
// the party «четыре пары» (the only one; Barsuk invited in 7.1): 🐾 with the phone in his hand, 💀 alone
kn::Scene<> epPartyWithKuni(const Ledger& L, const Ch7Result& ch7, bool diary);
kn::Scene<> epPartyAlone(const Ledger& L, const Ch7Result& ch7);
kn::Scene<> epBalcony(const Ledger& L, bool accepts, int below);              // Barsuk on the balcony: «скучаю по пятницам», «ненастоящая»

}   // namespace story
