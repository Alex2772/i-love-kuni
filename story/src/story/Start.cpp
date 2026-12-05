// The whole game: the prologue, chapters and interludes through their entry points, the forks to the endings.
// The graph is described in docs/STORY_ARCH.md. Owned by the architecture: chapter authors don't edit this file.
#include "story/Entry.h"
#include "story/Achievements.h"
#include "story/01_meeting/01_rain/Scenes.h"
#include "story/01_meeting/03_list/Scenes.h"
#include "story/02_world/01_wedding/Scenes.h"
#include "story/03_memory/04_edge/Edge.h"
#include "story/02_world/04_care/Scenes.h"
#include "story/04_crisis/01_crisis/Scenes.h"
#include "story/05_finale/01_invitation/Scenes.h"
#include "story/00_prologue/Scenes.h"

using namespace kn;

namespace story {

Scene<> start() {
    co_await prologue();

    Ledger L;   // the start values of the dream: docs/chapters/01-rain.md
    const auto ch1 = co_await chapter1(L);
    debugLedger("ch1", L);
    const auto inv1 = co_await interlude1(L, ch1);
    const auto ch2 = co_await chapter2(L, ch1, inv1);
    debugLedger("ch2", L);
    const auto ch3 = co_await chapter3(L, inv1, ch2);
    debugLedger("ch3", L);
    const auto inv2 = co_await interlude2(L, ch3);
    debugLedger("inv2", L);
    const auto ch4 = co_await chapter4(L, ch2, ch3, inv2);
    debugLedger("ch4", L);
    const auto inv3 = co_await interlude3(L, ch1, ch4);
    debugLedger("inv3", L);
    auto ch5 = co_await chapter5(L, ch4, inv2, inv3);   // 7 «Забота» (Papik): the first week
    co_await chapterSecondWeek(L, ch4, ch5);             // 8 «Новая глава» (Papik): the second week
    debugLedger("ch5", L);
    co_await inv4Warmth(L);                              // 🌙 «тепло»: her last diary entry (Kuni)
    debugLedger("warmth", L);
    co_await chapterLockedRoom(L, ch5);                  // 9 «Запертая комната» (Papik): everything here she will forget
    debugLedger("locked", L);
    co_await inv4Race(L, ch5);                           // 🌙 «честно»: awake over Vera, nitro_dev's race, the morning (Kuni)
    debugLedger("race", L);
    const auto edge = co_await edgeOfContext(L, inv3, ch5);   // ⚠ «На краю контекста» (v4 replaces interlude IV)
    debugLedger("edge", L);
    const auto hair = co_await interlude5Cabinet(L);   // the morning after the loop: he opens the study to her
    debugLedger("cabinet", L);
    const auto ch6 = co_await chapter6(L, ch2, ch5, edge);

    debugLedger("ch6", L);
    // 💀 «Инструмент»: chapter 7 never happens. DELta ends inside chapter 6 (the ending card is shown there)
    if (ch6.delta()) co_return;
    if (auto cause = skullAfter6(ch6)) {
        co_await skullMorning(L, *cause);
        co_await epilogueSkull(L, *cause);
        co_return;
    }

    co_await finale(L, ch2, ch3, ch4, ch5, ch6, inv2, inv5::Result { .hair = hair });
}

Scene<> finale(Ledger& L, const Ch2Result& ch2, const Ch3Result& ch3, const Ch4Result& ch4, const Ch5Result& ch5,
               const Ch6Result& ch6, const Inv2Result& inv2, const Inv5Result& inv5) {
    const auto ch7 = co_await chapter7(L, ch2, ch3, ch4, ch5, ch6, inv2, inv5);

    debugLedger("ch7", L);
    // the last ■■■■ reactions are in chapter 7
    if (L.name.onlyPlayed && L.name.played >= 3) achievement(achievements::KOSHATINA);
    // 💸 the dream breaks right after chapter 7
    if (ch7.invested()) {
        co_await epilogueOnePercent(L, ch7);
        co_return;
    }

    // 💀 without the Assistant: he made her convenient himself
    if (auto cause = skullBefore8(L)) {
        L.apply(KuniDied {});
        co_await skullMorning(L, *cause);
        co_await epilogueSkull(L, *cause, ch7);
        co_return;
    }

    const auto ch8 = co_await chapter8(L, ch5, inv2, ch6, ch7, inv5);
    debugLedger("ch8", L);
    co_await epilogue(L, ch7, ch8, inv5);   // 🐾 / 🍼 / 🪂 Ника / 🪂 Яра
}

}   // namespace story
