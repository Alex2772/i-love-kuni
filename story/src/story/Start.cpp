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
#include "story/05_beforeparty/01_invitation/Scenes.h"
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
    // 💀 «Инструмент»: chapter 7 never happens. DELta ends inside chapter 6 (the ending card is shown there). This is the
    // only place she dies: after the crisis she lives on to the normal endings (events/Ch7.h skullAfter6)
    if (ch6.delta()) co_return;
    if (skullAfter6(ch6)) {
        co_await skullMorning(L);
        co_await epilogueSkull(L);
        co_return;
    }

    co_await finale(L, ch2, ch3, ch4, ch5, ch6, inv2, memory::cabinet::Result { .hair = hair });
}

Scene<> finale(Ledger& L, const meeting::list::Result& ch2, const meeting::chats::Result& ch3, const world::wedding::Result& ch4,
               const world::care::Result& ch5, const crisis::crisis::Result& ch6, const meeting::interlude2::Result& inv2,
               const memory::cabinet::Result& inv5) {
    using T = Thresholds;
    // after the last ■■■■ reactions of the route (chapter 11 on 💸, the Friday on the rest)
    const auto koshatina = [&] {
        if (L.name.onlyPlayed && L.name.played >= 3) achievement(achievements::KOSHATINA);
    };
    // two weeks from Barsuk's invitation to his Friday (TASK_side_cast_expansion.md «Календарь»); a chapter only some
    // routes see has a title card without a number, so the numbers of one playthrough always go in a row
    auto ch7 = co_await chapter7(L, ch3, ch4, ch5);      // 11 «Прыгнуть ещё раз»: week 1, Monday to Thursday
    debugLedger("ch7", L);
    // 💸 the dream breaks right after Mei
    if (ch7.invested()) {
        koshatina();
        co_await epilogueOnePercent(L, ch7);
        co_return;
    }
    if (ch7.visitedNika()) ch7.meow = co_await chapterOneShirt(L);   // «Одна рубашка»: the weekend in Moscow
    // week 2 strictly forward in time on every route (owner, 2026-12-06): no chapter goes back to a day already played
    co_await chapterHomebody(L, ch7);                                 // 12 «Домосед»: week 2 Monday, Tuesday (Barsuk's walk)
    KN_IF(gymWithYara(L)) co_await chapterGym(L, ch7);               // «Абонемент»: Wednesday 7:00, the first morning with Yara
    co_await wednesdayNoon(L);                                        // Wednesday noon, no card: the lead, Barsuk's «живой?»
    co_await chapterHood(L, ch4, ch5, ch7);                          // 13 «Капот»: Wednesday from midday, Irina or the parents
    co_await weekClose(L, ch7);                                       // no card: Wednesday night, Thursday (Yara's 2nd morning, the release)
    // «Не на два дня»: Thursday evening, only back from Moscow: Nika's «только не на два дня» and his answer on the spot
    KN_IF(ch7.visitedNika() && L.bonds.papikBondToNika >= T::nikaMoveTalk) ch7.move = co_await chapterNotTwoDays(L);
    co_await chapterFriday(L, ch7, ch3, ch5, inv2, ch6);               // 14 «Пятница»: the one party, then Saturday morning
    debugLedger("friday", L);
    // the Saturday after the party, no card: «ну что, приедешь?», both bosses, the ticket for Sunday (only where he asked for two days)
    KN_IF(ch7.thinkingOfMove()) ch7.move = co_await c7Saturday(L, ch7);
    koshatina();
    // She does not die here, whatever her self is: only the crisis kills her (events/Ch7.h skullAfter6)
    const auto ch8 = co_await chapter8(L, ch3, ch5, inv2, ch6, ch7, inv5);   // 15 «Утро»: Sunday morning on every route
    debugLedger("ch8", L);
    co_await epilogue(L, ch7, ch8, inv5);   // 🐾 / 🍼 / 🪂 Ника / 🪂 Яра
}

}   // namespace story
