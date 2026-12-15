// «На краю контекста» (docs/chapters/05n-edge.md): the one mixed chapter, Kuni's VN loop cut into Papik's manga day.
// What these tests keep (each is a class of bug, not a single line):
//  - the VN mode stays inside this chapter (a VN screen in a manga chapter would break the format the player is used to);
//  - the loop is a loop: the first line of a round is the same to the letter, the clock in the hall says 03:14;
//  - her choices in the loop decide nothing: the ledger after the VN parts is what it was before them;
//  - the fork is by `papikBondToKuni` only, and every branch ends the chapter with the matching event and toast;
//  - the burn: «ай, бля» is said the same way in «Невидимка» and in E.8;
//  - his remorse is shown in deeds (both branches): the restart spins up like her first launch, he writes her «позови меня»
//    into her code, the cat is back on the case; the high branch also turns his good day face down on the floor;
//  - the numbers of the disk add up, the chat says «прочитано» (her log says she read it), the loop day told honestly.
// This file: the VN mode, the loop, the fork, the route of the day, the burn. Her VN rounds (the horror, the text box and
// the bell): EdgeNurseryTest.cpp; his remorse, the disk, the movie, the loop day told: EdgeRemorseTest.cpp.
#include <gtest/gtest.h>

#include <map>
#include <set>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/03_memory/04_edge/Edge.h>
#include <story/02_world/04_care/Scenes.h>
#include <story/04_crisis/01_crisis/Scenes.h>
#include <story/Entry.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "infra/ArtDocs.h"
#include "EdgeCommon.h"

using namespace edge_test;

namespace {

/// Every text box shown on a VN screen, in order, on the first branch.
struct Walk {
    std::vector<AString> vnLines;
    std::vector<AString> allLines;
    std::set<kn::Pov> vnPovs, mangaPovs;
    size_t vnPages = 0, mangaPages = 0;
    std::vector<AString> toasts;
    size_t clicks = 0;
};

Walk walk(kn::Scene<> (*entry)()) {
    Walk w;
    kn::Director d;
    auto r = d.start(entry);
    size_t seen = 0;
    for (size_t guard = 0; guard < 5000; ++guard) {
        for (auto& t : r.toasts) w.toasts.push_back(t);
        if (r.wait == kn::Wait::CLICK) {
            ++w.clicks;
            const auto& page = d.page();
            if (!page.chapterTitle && !page.panels.empty()) {
                const auto& p = page.panels.back();
                if (!p.bubbles.empty()) {
                    const auto& text = p.bubbles.back().text;
                    w.allLines.push_back(text);
                    if (page.isVn()) w.vnLines.push_back(text);
                }
            }
            if (r.newPage || seen != d.pages().size()) {
                seen = d.pages().size();
                if (d.page().isVn()) {
                    ++w.vnPages;
                    w.vnPovs.insert(d.page().pov);
                } else if (!d.page().chapterTitle) {
                    ++w.mangaPages;
                    w.mangaPovs.insert(d.page().pov);
                }
            }
            r = d.advance();
        } else if (r.wait == kn::Wait::CHOICE) {
            r = d.choose(0);
        } else {
            break;
        }
    }
    return w;
}

}   // namespace

namespace {

story::Ledger gLedger, gBefore;
std::vector<std::string> gErrors;
kn::Scene<> loopChangesNothing() {
    gLedger = prepared();
    gBefore = gLedger;
    const story::world::interlude3::Result inv3 { .freeze = story::world::interlude3::FreezeTouch {} };
    const story::world::care::Result ch5 { .choker = story::world::care::ChokerByHim {} };
    co_await story::edgeDiary(gLedger, inv3, ch5);
    co_await story::edgeLap1();
    co_await story::edgeLap2();
    co_await story::edgeOracle();
    co_await story::edgeLapN(inv3, ch5);
    if (!(gLedger.bonds == gBefore.bonds)) gErrors.push_back("the loop moved the bonds");
    if (!(gLedger.diary == gBefore.diary)) gErrors.push_back("something got into her diary: it takes nothing in the loop");
    if (!(gLedger.moments == gBefore.moments) || !(gLedger.notes == gBefore.notes)) gErrors.push_back("moments or notes changed");
    if (gLedger.name.count != gBefore.name.count) gErrors.push_back("the loop counted a ■■■■");
}

kn::Scene<> forkHeld() {
    gLedger = {};
    gLedger.bonds.papikBondToKuni = story::Thresholds::kuniRomance;
    gBefore = gLedger;
    auto loop = co_await story::edgeTaskManager(gLedger, story::memory::edge::Route::NIKA, story::world::care::Result {});
    if (!std::holds_alternative<story::memory::edge::LoopHeld>(loop)) gErrors.push_back("at the romance threshold the loop must be held");
}

kn::Scene<> forkIgnored() {
    gLedger = {};
    gLedger.bonds.papikBondToKuni = story::Thresholds::kuniRomance - 1;
    gBefore = gLedger;
    auto loop = co_await story::edgeTaskManager(gLedger, story::memory::edge::Route::NIKA, story::world::care::Result {});
    if (!std::holds_alternative<story::memory::edge::LoopIgnored>(loop)) gErrors.push_back("below the threshold the loop must be ignored");
}

}   // namespace

/// The VN mode is for this chapter only: `vn(` in any other source file would put the classic VN into the manga.
TEST(Edge, VnModeIsUsedOnlyByTheEdgeChapter) {
    const auto root = repoRoot();
    size_t users = 0;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto text = slurp(e.path());
        if (text.find(" vn({") == std::string::npos) continue;
        ++users;
        EXPECT_TRUE(e.path().filename().string().rfind("Edge", 0) == 0)
            << e.path().string() << ": the classic VN mode (kn::vn) belongs to «На краю контекста» only (docs/chapters/05n-edge.md)";
    }
    EXPECT_GT(users, 0u);
}

/// Her part is VN and his part is manga, and the point of view switches with them.
TEST(Edge, VnPartsAreKuniAndMangaPartsAreBothPovs) {
    auto w = walk(kn::sandboxes().at("edge"));
    EXPECT_GT(w.vnPages, 5u);
    EXPECT_GT(w.mangaPages, 5u);
    EXPECT_EQ(w.vnPovs, std::set<kn::Pov> { kn::Pov::KUNI }) << "every VN screen is seen through her eyes";
    EXPECT_TRUE(w.mangaPovs.count(kn::Pov::PAPIK)) << "his good day is manga, Papik's";
    EXPECT_TRUE(w.mangaPovs.count(kn::Pov::KUNI)) << "the night at the start is manga, hers";
}

/// A loop is a loop: the same first line of every round to the letter, the clock always says 03:14 (03:41 once, at the very end).
TEST(Edge, TheRoundsRepeatTheirLinesAndTheClockStandsStill) {
    auto w = walk(kn::sandboxes().at("edge"));
    size_t tea = 0, clock0314 = 0, clock0341 = 0;
    for (const auto& l : w.vnLines) {
        if (l == "пойду поставлю чай. он скоро проснётся.") ++tea;
        if (l == "Часы в холле: 03:14.") ++clock0314;
        if (l == "Часы в холле: 03:41.") ++clock0341;
    }
    EXPECT_GE(tea, 3u) << "rounds 1 and 2 start with the same thought, word for word";
    EXPECT_GE(clock0314, 3u);
    EXPECT_EQ(clock0341, 1u);
}

/// Her choices in the loop decide nothing (and the diary takes nothing in: that is why the loop starts). All branches.
TEST(Edge, TheLoopChangesNothingInTheLedger) {
    gErrors.clear();
    auto report = kn::exploreCoverage(&loopChangesNothing);
    for (const auto& e : report.errors) ADD_FAILURE() << e;
    for (const auto& e : gErrors) ADD_FAILURE() << e;
    EXPECT_GT(report.paths, 1u) << "the choices of the loop were not walked";
}

/// The fork of E.10 is by papikBondToKuni alone (no choice); `+1` and the toast for the held branch, `-1` and silence for the other.
TEST(Edge, TheForkIsByTheBondAndEachBranchHasItsOwnToast) {
    gErrors.clear();
    {
        auto w = walk(&forkHeld);
        EXPECT_EQ(gLedger.bonds.papikBondToKuni, gBefore.bonds.papikBondToKuni + 1);
        EXPECT_EQ(gLedger.bonds.kunisCharacterDevelopment, gBefore.bonds.kunisCharacterDevelopment) << "her fields stay";
        EXPECT_EQ(w.toasts, std::vector<AString> { "Он это запомнит." });
    }
    {
        auto w = walk(&forkIgnored);
        EXPECT_EQ(gLedger.bonds.papikBondToKuni, gBefore.bonds.papikBondToKuni - 1);
        EXPECT_EQ(gLedger.bonds.kunisCharacterDevelopment, gBefore.bonds.kunisCharacterDevelopment);
        EXPECT_TRUE(w.toasts.empty()) << "nobody but the player knows what happened";
    }
    for (const auto& e : gErrors) ADD_FAILURE() << e;
}

/// With whom his day goes: the strongest bond, a tie goes to Nika then Yara, Mei only by being strictly ahead.
TEST(Edge, TheRouteOfTheDayIsTheStrongestBond) {
    using story::memory::edge::Route;
    auto route = [](int nika, int yara, int mei) {
        story::Bonds b;
        b.papikBondToNika = nika;
        b.papikBondToYara = yara;
        b.papikBondToMei = mei;
        return story::memory::edge::routeOf(b);
    };
    EXPECT_EQ(route(0, 1, 1), Route::YARA) << "a cold Nika: the tie goes to Yara (he talked to her, she is warm)";
    EXPECT_EQ(route(0, 0, 1), Route::MEI) << "a cold Nika and a cold Yara: Mei, the last resort, while her bond is above 0";
    EXPECT_EQ(route(0, 0, 0), Route::ALONE) << "all three cold: nobody writes first, he goes out alone (owner 2026-12-06)";
    EXPECT_EQ(route(0, 2, 1), Route::YARA);
    EXPECT_EQ(route(3, 3, 3), Route::NIKA);
    EXPECT_EQ(route(2, 3, 3), Route::YARA);
    EXPECT_EQ(route(2, 2, 3), Route::MEI);
    EXPECT_EQ(route(5, 1, 4), Route::NIKA);
}

namespace {

story::memory::edge::Route gColdRoute = story::memory::edge::Route::NIKA;

/// The coldest road to the edge day: Nika at 0 (Barsuk forwarded her, «а зачем ты мне это рассказываешь?»), Mei at 0
/// (never answered), Yara never talked to: his good day is his alone.
kn::Scene<> coldNikaEdge() {
    story::Ledger L;
    const auto r = co_await story::edgeOfContext(L, story::world::interlude3::Result {}, story::world::care::Result {});
    gColdRoute = r.route;
}

}   // namespace

/// Owner 2026-12-06: a cold Nika (papikBondToNika < Thresholds::edgeNika) never gets his good day: no «Ника пишет первой»,
/// no city walk on video, no «Нике город по видео показывал» later. The day goes to the next girl by the same order.
TEST(Edge, AColdNikaNeverGetsTheDay) {
    using story::memory::edge::Route;
    for (int nika = 0; nika < story::Thresholds::edgeNika; ++nika) {
        for (int yara = 0; yara <= 10; ++yara) {
            for (int mei = 0; mei <= 5; ++mei) {
                for (bool talked : { false, true }) {
                    story::Bonds b;
                    b.papikBondToNika = nika;
                    b.papikBondToYara = yara;
                    b.papikBondToMei = mei;
                    const auto route = story::memory::edge::routeOf(b, talked);
                    EXPECT_NE(route, Route::NIKA) << "nika " << nika << " yara " << yara << " mei " << mei << " talked " << talked;
                    if (!talked) EXPECT_NE(route, Route::YARA) << "he never talked to Yara";
                    if (yara < story::Thresholds::edgeYara) EXPECT_NE(route, Route::YARA) << "a cold Yara, yara " << yara;
                    const bool yaraCold = !talked || yara < story::Thresholds::edgeYara;
                    EXPECT_EQ(route == Route::ALONE, yaraCold && mei == 0) << "alone exactly when Yara and Mei are cold too; yara " << yara << " mei " << mei << " talked " << talked;
                }
            }
        }
    }
    // the next girl by the old order: Yara on a tie, Mei only strictly ahead; untalked Yara is out
    auto route = [](int yara, int mei, bool talked) {
        story::Bonds b;
        b.papikBondToYara = yara;
        b.papikBondToMei = mei;
        return story::memory::edge::routeOf(b, talked);
    };
    EXPECT_EQ(route(2, 2, true), Route::YARA);
    EXPECT_EQ(route(2, 3, true), Route::MEI);
    EXPECT_EQ(route(1, 1, false), Route::MEI) << "untalked Yara's bond does not block Mei";
    EXPECT_EQ(route(0, 1, false), Route::MEI) << "nobody else in reach: Mei, the trap, writes while her bond is above 0";
    EXPECT_EQ(route(0, 1, true), Route::MEI) << "a cold Yara is out of reach even when Mei is barely warm";
    EXPECT_EQ(route(0, 0, false), Route::ALONE) << "Mei at 0 (MeiSilence clamps her there) does not write either";
    EXPECT_EQ(route(0, 0, true), Route::ALONE);

    // the chapter itself on the coldest road
    const auto w = walk(&coldNikaEdge);
    EXPECT_EQ(gColdRoute, Route::ALONE);
    for (const auto& l : w.allLines) EXPECT_FALSE(l.contains("Ника")) << "a cold Nika is in his day: " << l;
}

/// Owner 2026-12-06, the same rule for Yara: a cold Yara (papikBondToYara < Thresholds::edgeYara) never gets his good day,
/// whatever Nika and Mei are and even though he talked to her; the day goes to Nika by the usual order, else Mei.
TEST(Edge, AColdYaraNeverGetsTheDay) {
    using story::memory::edge::Route;
    for (int nika = 0; nika <= 10; ++nika) {
        for (int yara = -3; yara < story::Thresholds::edgeYara; ++yara) {
            for (int mei = 0; mei <= 5; ++mei) {
                story::Bonds b;
                b.papikBondToNika = nika;
                b.papikBondToYara = yara;
                b.papikBondToMei = mei;
                const auto route = story::memory::edge::routeOf(b, true);
                EXPECT_NE(route, Route::YARA) << "nika " << nika << " yara " << yara << " mei " << mei;
                if (nika < story::Thresholds::edgeNika) EXPECT_EQ(route, mei > 0 ? Route::MEI : Route::ALONE) << "both cold: Mei, the last resort, or nobody; mei " << mei;
            }
        }
    }
    // a warm Yara still wins a day she is strongest on
    story::Bonds warm;
    warm.papikBondToNika = story::Thresholds::edgeNika;
    warm.papikBondToYara = story::Thresholds::edgeYara + 1;
    EXPECT_EQ(story::memory::edge::routeOf(warm, true), Route::YARA);
}

/// «ай, бля»: the same line and the same gesture in «Невидимка» (his hand on her) and in E.8 (his hand on the case).
TEST(Edge, TheBurnIsSaidTheSameWayInInvisibleAndInTheEvening) {
    const auto root = repoRoot();
    const auto inv3 = slurp(root / "story" / "src" / "story" / "02_world" / "03_interlude3" / "Inv3Centimetre.cpp");
    const auto edge = slurp(root / "story" / "src" / "story" / "03_memory" / "04_edge" / "EdgeEvening.cpp");
    auto has = [](const std::string& t) { return t.find("ай, бля") != std::string::npos || t.find("Ай, бля") != std::string::npos; };
    EXPECT_TRUE(has(inv3)) << "the burn of «Невидимка» is gone";
    EXPECT_TRUE(has(edge)) << "E.8: «ай, бля» is gone";
}
