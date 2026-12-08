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

#include "ArtDocs.h"

namespace {

namespace fs = std::filesystem;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src not found above " << fs::current_path();
    return {};
}

std::string slurp(const fs::path& p) {
    std::ifstream f(p);
    return { std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>() };
}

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

/// His moments are there, so the diary has something to offer; her choices in the loop then must change nothing.
story::Ledger prepared() {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_GAVE_KUNI_HIS_SHIRT);
    L.moments.add(story::Moment::KUNI_PURRED_ON_PAPIKS_LAP);
    L.moments.add(story::Moment::PAPIK_SAID_KUNI_IS_NOT_REAL);
    L.diary.add(story::Diary::NAME);
    return L;
}

kn::Scene<> loopChangesNothing() {
    gLedger = prepared();
    gBefore = gLedger;
    const story::Inv3Result inv3 { .freeze = story::inv3::FreezeTouch {} };
    const story::Ch5Result ch5 { .choker = story::ch5::ChokerByHim {} };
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
    auto loop = co_await story::edgeTaskManager(gLedger, story::edge::Route::NIKA);
    if (!std::holds_alternative<story::edge::LoopHeld>(loop)) gErrors.push_back("at the romance threshold the loop must be held");
}

kn::Scene<> forkIgnored() {
    gLedger = {};
    gLedger.bonds.papikBondToKuni = story::Thresholds::kuniRomance - 1;
    gBefore = gLedger;
    auto loop = co_await story::edgeTaskManager(gLedger, story::edge::Route::NIKA);
    if (!std::holds_alternative<story::edge::LoopIgnored>(loop)) gErrors.push_back("below the threshold the loop must be ignored");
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
    using story::edge::Route;
    auto route = [](int nika, int yara, int mei) {
        story::Bonds b;
        b.papikBondToNika = nika;
        b.papikBondToYara = yara;
        b.papikBondToMei = mei;
        return story::edge::routeOf(b);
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

story::edge::Route gColdRoute = story::edge::Route::NIKA;

/// The coldest road to the edge day: Nika at 0 (Barsuk forwarded her, «а зачем ты мне это рассказываешь?»), Mei at 0
/// (never answered), Yara never talked to: his good day is his alone.
kn::Scene<> coldNikaEdge() {
    story::Ledger L;
    const auto r = co_await story::edgeOfContext(L, story::Inv3Result {}, story::Ch5Result {});
    gColdRoute = r.route;
}

}   // namespace

/// Owner 2026-12-06: a cold Nika (papikBondToNika < Thresholds::edgeNika) never gets his good day: no «Ника пишет первой»,
/// no city walk on video, no «Нике город по видео показывал» later. The day goes to the next girl by the same order.
TEST(Edge, AColdNikaNeverGetsTheDay) {
    using story::edge::Route;
    for (int nika = 0; nika < story::Thresholds::edgeNika; ++nika) {
        for (int yara = 0; yara <= 10; ++yara) {
            for (int mei = 0; mei <= 5; ++mei) {
                for (bool talked : { false, true }) {
                    story::Bonds b;
                    b.papikBondToNika = nika;
                    b.papikBondToYara = yara;
                    b.papikBondToMei = mei;
                    const auto route = story::edge::routeOf(b, talked);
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
        return story::edge::routeOf(b, talked);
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
    using story::edge::Route;
    for (int nika = 0; nika <= 10; ++nika) {
        for (int yara = -3; yara < story::Thresholds::edgeYara; ++yara) {
            for (int mei = 0; mei <= 5; ++mei) {
                story::Bonds b;
                b.papikBondToNika = nika;
                b.papikBondToYara = yara;
                b.papikBondToMei = mei;
                const auto route = story::edge::routeOf(b, true);
                EXPECT_NE(route, Route::YARA) << "nika " << nika << " yara " << yara << " mei " << mei;
                if (nika < story::Thresholds::edgeNika) EXPECT_EQ(route, mei > 0 ? Route::MEI : Route::ALONE) << "both cold: Mei, the last resort, or nobody; mei " << mei;
            }
        }
    }
    // a warm Yara still wins a day she is strongest on
    story::Bonds warm;
    warm.papikBondToNika = story::Thresholds::edgeNika;
    warm.papikBondToYara = story::Thresholds::edgeYara + 1;
    EXPECT_EQ(story::edge::routeOf(warm, true), Route::YARA);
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

// ---- the horror of the loop: silence, backwards music, the name and the look leaving the context window --------------

namespace {

kn::Scene<> lapNOnly() { co_await story::edgeLapN(story::Inv3Result {}, story::Ch5Result {}); }

/// Every VN page the scene builds, in order (the pages, not the clicks).
std::vector<kn::Page> vnPagesOf(kn::Scene<> (*entry)()) {
    std::vector<kn::Page> pages;
    kn::Director d;
    auto r = d.start(entry);
    size_t seen = 0;
    for (size_t guard = 0; guard < 5000; ++guard) {
        if (d.pages().size() != seen) {
            seen = d.pages().size();
            if (d.page().isVn()) pages.push_back(d.page());
        }
        if (r.wait == kn::Wait::CLICK) r = d.advance();
        else if (r.wait == kn::Wait::CHOICE) r = d.choose(0);
        else break;
    }
    if (d.page().isVn() && (pages.empty() || pages.back().panels.front().bubbles.size() != d.page().panels.front().bubbles.size())) {
        pages.push_back(d.page());
    }
    return pages;
}

}   // namespace

namespace {

/// The hall clock she hears from the nursery cuts in for a click (reader review w3 F #6: «Часы в холле» over the beds,
/// no dial): those frames are the hall, not the nursery.
bool hallClock(const AString& bg) { return bg == "03_memory/04_edge/hall_clock_0314" || bg == "03_memory/04_edge/hall_clock_0341"; }

}   // namespace

/// The sleepers lay in their beds the whole time: no frame of the nursery round may show empty beds, a close-up without
/// beds or the diary page (they "were not there" on some frames before, and that was a bug the player saw).
TEST(Edge, EveryFrameOfTheNurseryRoundShowsTheSleepers) {
    const auto pages = vnPagesOf(&lapNOnly);
    ASSERT_FALSE(pages.empty());
    for (const auto& page : pages) {
        const auto& bg = page.panels.front().bg;   // lying or sat up, the sleepers are in every frame
        if (hallClock(bg)) continue;
        // her crying face drawn close over the blurred sitters: she is the picture, no sprite on it (reader review full-w5-E)
        if (bg == "03_memory/04_edge/nursery_face_scared") continue;
        EXPECT_TRUE(bg == "03_memory/04_edge/sleeping_maids" || bg == "03_memory/04_edge/nursery_sitting") << "a nursery frame without the sleepers: " << page.panels.front().origin;
        EXPECT_FALSE(page.panels.front().layers.empty()) << "her sprite is on every frame of the round";
    }
}

/// Her look is distorted for 20..50 ms now and then (engine: Panel::flicker), and her name plate is gone by the end.
TEST(Edge, TheNurseryRoundFlickersHerTwinsAndForgetsHerName) {
    const auto pages = vnPagesOf(&lapNOnly);
    ASSERT_FALSE(pages.empty());
    for (const auto& page : pages) {
        if (!hallClock(page.panels.front().bg)) EXPECT_EQ(page.panels.front().flicker.size(), 8u) << page.panels.front().origin;
    }
    EXPECT_EQ(pages.back().panels.front().nameDecay, 3);
}

/// The game «hangs» once in the nursery (kn::lag()): over the sitters looking at her. No face ends it (author, 2026-11-29).
TEST(Edge, TheNurseryHangsOnceOverTheSitters) {
    size_t hangs = 0;
    for (const auto& page : vnPagesOf(&lapNOnly)) {
        const auto& p = page.panels.front();
        if (!p.lag) continue;
        ++hangs;
        EXPECT_EQ(p.bg, "03_memory/04_edge/nursery_sitting") << p.origin;
    }
    EXPECT_EQ(hangs, 1u);
}

/// The hard choice of the nursery is bait for the pause menu: the player saves before it, and the menu shows her twin only
/// over a VN page with `flicker` (GameView::menuFaceId). A choice moved onto a manga page would lose the scare silently.
TEST(Edge, TheHardChoiceIsAskedOverHerTwins) {
    kn::Director d;
    auto r = d.start(&lapNOnly);
    size_t choices = 0;
    for (size_t guard = 0; guard < 5000; ++guard) {
        if (r.wait == kn::Wait::CLICK) {
            r = d.advance();
            continue;
        }
        if (r.wait != kn::Wait::CHOICE) break;
        ++choices;
        EXPECT_TRUE(d.page().isVn()) << "the nursery choice left the VN screen: the menu has no face there";
        if (d.page().isVn()) EXPECT_FALSE(d.page().panels.front().flicker.empty()) << d.page().panels.front().origin;
        r = d.choose(0);
    }
    EXPECT_EQ(choices, 1u) << "the nursery has one hard choice";
}

/// The name only gets worse: across the VN parts of the chapter `nameDecay` never goes down (she does not remember it back),
/// up to the last VN page of the evening, before the restart: the plate «Куни» came back there with nothing to give it back
/// (reader review full-w8-E, both readers).
TEST(Edge, TheNameOnlyRotsFurtherRoundAfterRound) {
    const auto walkAll = [] -> kn::Scene<> {
        story::Ledger L;
        co_await story::edgeDiary(L, story::Inv3Result {}, story::Ch5Result {});
        co_await story::edgeLap1();
        co_await story::edgeLap2();
        co_await story::edgeOracle();
        co_await story::edgeLapN(story::Inv3Result {}, story::Ch5Result {});
        co_await story::edgeEvening();
    };
    static kn::Scene<> (*fn)() = nullptr;
    static decltype(walkAll) keep = walkAll;
    fn = [] -> kn::Scene<> { return keep(); };
    int level = 0;
    for (const auto& page : vnPagesOf(fn)) {
        EXPECT_GE(page.panels.front().nameDecay, level) << page.panels.front().origin;
        level = std::max(level, page.panels.front().nameDecay);
    }
    EXPECT_EQ(level, 3);
}

/// Source check: no `music(...)` that is not silence or the lullaby backwards inside Kuni's VN rounds before the restart
/// (the rounds have no cheerful track under them: docs/chapters/05n-edge.md, «Звук»).
TEST(Edge, TheRoundsHaveNoMusicButSilenceAndTheLullabyBackwards) {
    const auto src = slurp(repoRoot() / "story/src/story/03_memory/04_edge/EdgeLoop.cpp");
    size_t at = 0;
    while ((at = src.find("music(\"", at)) != std::string::npos) {
        const auto end = src.find('"', at + 7);
        const auto id = src.substr(at + 7, end - at - 7);
        EXPECT_TRUE(id == "night_kuni_rev") << "unexpected music in the loop: " << id;
        at = end;
    }
}

// ---- the remorse in deeds (author 2026-11-13: «раскаяние раскрыто недостаточно») ---------------------------------------

namespace {

/// Everything a scene puts on its pages, on the first branch: text boxes, backgrounds, what the screens say.
struct Seen {
    std::vector<std::string> lines;
    std::set<std::string> bgs;
    std::vector<std::string> screens;

    [[nodiscard]] bool said(const std::string& t) const { return std::find(lines.begin(), lines.end(), t) != lines.end(); }
    [[nodiscard]] bool shown(const std::string& t) const {
        return std::any_of(screens.begin(), screens.end(), [&](const auto& s) { return s.find(t) != std::string::npos; });
    }
};

Seen seenIn(kn::Scene<> (*entry)()) {
    Seen seen;
    std::set<std::string> lineSet, screenSet;
    kn::Director d;
    auto r = d.start(entry);
    for (size_t guard = 0; guard < 5000; ++guard) {
        for (const auto& p : d.page().panels) {
            seen.bgs.insert(std::string(p.bg));
            for (const auto& b : p.bubbles) {
                if (lineSet.insert(std::string(b.text)).second) seen.lines.push_back(std::string(b.text));
            }
            if (!p.screen) continue;
            std::vector<std::string> texts;
            for (const auto& l : p.screen->lines) texts.push_back(std::string(l));
            for (const auto& n : p.screen->notifications) texts.push_back(std::string(n.from) + ": " + std::string(n.text));
            texts.push_back(std::string(p.screen->button));
            for (auto& t : texts) {
                if (screenSet.insert(t).second) seen.screens.push_back(std::move(t));
            }
        }
        if (r.wait == kn::Wait::CLICK) r = d.advance();
        else if (r.wait == kn::Wait::CHOICE) r = d.choose(0);
        else break;
    }
    return seen;
}

int gBond = 0;
story::edge::Route gRoute = story::edge::Route::NIKA;

kn::Scene<> taskManager() {
    story::Ledger L;
    L.bonds.papikBondToKuni = gBond;
    co_await story::edgeTaskManager(L, gRoute);
}

Seen branch(bool held, story::edge::Route route = story::edge::Route::NIKA) {
    gBond = held ? story::Thresholds::kuniRomance : story::Thresholds::kuniRomance - 1;
    gRoute = route;
    return seenIn(&taskManager);
}

double numberAfter(const std::string& s, const std::string& key) {
    const auto at = s.find(key);
    EXPECT_NE(at, std::string::npos) << key << " in «" << s << "»";
    return at == std::string::npos ? 0 : std::stod(s.substr(at + key.size()));
}

}   // namespace

/// The restart rhymes with her birth (00_prologue/Sleep.cpp, word for word), and in both branches he writes her own
/// «позови меня» into her code (the «сел и дописал» of the cabinet) and the night ends with the cat back on the case.
TEST(Edge, BothBranchesRestartLikeHerFirstLaunchAndWriteTheFix) {
    const std::string spinUp = "Кулеры раскручиваются. Будто где-то далеко шумит вода.";
    EXPECT_NE(slurp(repoRoot() / "story/src/story/00_prologue/Sleep.cpp").find(spinUp), std::string::npos)
        << "the prologue line the restart rhymes with is gone: change both or neither";
    for (const bool held : { true, false }) {
        const auto s = branch(held);
        const auto name = held ? "held" : "ignored";
        EXPECT_TRUE(s.said(spinUp)) << name << ": the fans of her first launch";
        EXPECT_TRUE(s.shown("notify(phone, \"позови меня\");")) << name << ": the fix is shown in code";
        EXPECT_TRUE(s.said("Он вписывает её слова в код. Теперь телефон скажет их её голосом.")) << name;
        EXPECT_TRUE(s.bgs.count("03_memory/04_edge/pc_cat_back")) << name << ": the last frame of the night, the cat on the case";
    }
}

/// The branches part: the high one hugs her and turns his good day face down on the floor (the girl of his route writes);
/// the low one fixes the code and nothing more: no hug, no word to her, «ну, починил же».
TEST(Edge, TheHighBranchTurnsHisDayFaceDownAndTheLowOneOnlyFixes) {
    using story::edge::Route;
    for (const auto& [route, from] : { std::pair { Route::NIKA, "nika: " }, std::pair { Route::YARA, "Яра: " }, std::pair { Route::MEI, "Мэй: " },
                                       std::pair { Route::ALONE, "Барсук: " } }) {
        const auto s = branch(true, route);
        EXPECT_TRUE(s.shown(from)) << "on the floor the girl of his route writes: " << from;
        EXPECT_TRUE(s.bgs.count("03_memory/04_edge/remorse_floor_phone_close") && s.bgs.count("03_memory/04_edge/remorse_floor_laptop"));
        EXPECT_TRUE(s.bgs.count("03_memory/04_edge/remorse_laptop_code")) << "he writes the fix on the floor, where he sat all night";
        EXPECT_TRUE(s.bgs.count("03_memory/04_edge/hug_tea"));
    }
    const auto low = branch(false);
    EXPECT_FALSE(low.bgs.count("03_memory/04_edge/hug_tea")) << "the low branch does not hug her";
    EXPECT_FALSE(low.bgs.count("03_memory/04_edge/remorse_floor_phone_close"));
    ASSERT_FALSE(low.lines.empty());
    EXPECT_EQ(low.lines.back(), "ну, починил же.");
}

namespace {

/// The alone road (owner 2026-12-06): all side girls cold, the edge day, then the crisis and Delta's morning after the
/// mirror, up to her command at his laptop.
kn::Scene<> aloneRoad() {
    story::Ledger L;
    const auto edge = co_await story::edgeOfContext(L, story::Inv3Result {}, story::Ch5Result {});
    EXPECT_EQ(edge.route, story::edge::Route::ALONE);
    co_await story::ch6Crisis(L, edge.route);
    co_await story::ch6Delta(L, edge.route);
}

}   // namespace

/// Owner 2026-12-06: when every side girl is cold his good day is spent alone, and from the edge day through Delta's
/// morning nobody names a girl he was with: no «Ника/Яра/Мэй» writing him, no «москвичка», no «опять с ней», no Kuni
/// asking «это она ему пишет?». Only Barsuk writes, about nothing.
TEST(Edge, TheAloneRoadNamesNoGirl) {
    std::vector<std::string> texts;
    kn::Director d;
    auto r = d.start(&aloneRoad);
    bool barsuk = false;
    for (size_t guard = 0; guard < 20'000; ++guard) {
        const auto atCommand = std::ranges::any_of(d.page().panels, [](const kn::Panel& p) { return std::string(p.bg).find("delta_study") != std::string::npos; });
        if (atCommand) break;
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) texts.push_back(std::string(b.text));
            if (!p.screen) continue;
            for (const auto& n : p.screen->notifications) {
                texts.push_back(std::string(n.from) + ": " + std::string(n.text));
                barsuk |= n.from == "Барсук";
            }
        }
        if (r.wait == kn::Wait::CLICK) r = d.advance();
        else if (r.wait == kn::Wait::CHOICE) r = d.choose(0);
        else break;
    }
    EXPECT_TRUE(barsuk) << "on the alone road only Barsuk writes him";
    for (const auto& t : texts) {
        for (const char* girl : { "Ника", "nika", "Нике", "Яра", "Ярой", "Мэй", "москвич", "с ней", "она ему пишет", "я была ей" }) {
            EXPECT_EQ(t.find(girl), std::string::npos) << "the alone road names a girl («" << girl << "»): " << t;
        }
    }
}

/// The disk: the movie takes exactly what was free, the diary gets 0 Б, `rm` gives the movie's size back. Every screen
/// takes the numbers from `edge::disk` (it was «свободно 11.2 ГБ … Влезло» and «86G» after rm).
TEST(Edge, TheDiskNumbersAddUp) {
    namespace disk = story::edge::disk;
    const double movie = numberAfter(disk::MOVIE, "REMUX.mkv");
    const double freeAtSeed = numberAfter(disk::FREE_AT_SEED, "диске:");
    EXPECT_NEAR(movie * (1 - numberAfter(disk::PROGRESS_AT_SEED, "]") / 100), freeAtSeed, 0.1) << "the rest of the movie is exactly what is free";
    EXPECT_NEAR(numberAfter(disk::DF_AFTER_RM, "380G"), movie, 0.5) << "rm gives back the movie";
    for (const auto& e : fs::directory_iterator(repoRoot() / "story/src/story/03_memory/04_edge")) {
        if (e.path().filename().string().rfind("Edge", 0) != 0 || e.path().extension() != ".cpp") continue;
        const auto src = slurp(e.path());
        EXPECT_EQ(src.find("свободно на диске"), std::string::npos) << e.path().filename() << ": take it from edge::disk";
        EXPECT_EQ(src.find("доставлено"), std::string::npos)
            << e.path().filename() << ": she read his «доброе» at 08:40 (her log says so): «прочитано», edge::READ_AT_0840";
    }
}

namespace {

kn::Scene<> theEve() {
    story::Ledger L;
    co_await story::ch5Overdo(L);   // the seed: torrent add and the progress
}

}   // namespace

/// Every screen that names the movie names the same file, letter for letter: `rm ~/Videos/кинчик…` in Cyrillic would not
/// delete `kinchik…` (reader review full-w8-E, both readers; full-w5-E had it between `torrent add` and `du`).
TEST(Edge, TheMovieFileHasOneNameOnEveryScreen) {
    const std::string file = story::edge::disk::FILE;
    size_t named = 0;
    for (const auto& s : { seenIn(&theEve), branch(true), branch(false) }) {
        for (const auto& line : s.screens) {
            const bool movie = line.find(".mkv") != std::string::npos || line.find("кинчик") != std::string::npos;   // not `grep kinchik`
            if (!movie) continue;
            ++named;
            EXPECT_NE(line.find(file), std::string::npos) << "«" << line << "»: the movie is " << file << " on every screen";
        }
    }
    EXPECT_GE(named, 5u) << "torrent add, the progress, du, history and rm all name it";
}

namespace {

kn::Scene<> erasedYara() {
    auto L = story::ch6SandboxLedger();
    story::Ch6Result r;
    r.loop = story::ch6::Loop::HELD;
    r.route = story::edge::Route::YARA;
    L.moments.add(story::Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG);
    co_await story::ch6Erased(L, r);
}

}   // namespace

/// The loop day told: the honest version is the first option, and it names the girl of his day. «я был рядом» stays as
/// the lie it is: in the cabinet he says «долго. а я работал.».
TEST(Edge, TheLoopDayIsToldHonestlyFirst) {
    EXPECT_NE(slurp(repoRoot() / "story/src/story/03_memory/05_cabinet/Cabinet.cpp").find("долго. а я работал."), std::string::npos);
    const auto s = seenIn(&erasedYara);
    EXPECT_TRUE(s.said("вчера тебе было плохо. а я гулял.")) << "the first option is the truth";
    EXPECT_TRUE(s.said("с Ярой")) << "she asks with whom, he names the girl of his route";
    EXPECT_FALSE(s.said("вчера тебе было плохо. я был рядом."));
}

// ---- the VN text box and the bell (reader review w1 E/F, 2026-11-13) ------------------------------------------------

namespace {

/// What one click of a VN screen shows: the line in the text box, the background, her sprite.
struct VnClick {
    AString line, bg, sprite, origin, speaker;
    std::string frame;   // what the camera shows: the background, its crop and her sprite's framing
};

std::vector<VnClick> vnClicksOf(kn::Scene<> (*entry)()) {
    std::vector<VnClick> clicks;
    kn::Director d;
    auto r = d.start(entry);
    for (size_t guard = 0; guard < 5000; ++guard) {
        if (r.wait == kn::Wait::CHOICE) {
            r = d.choose(0);
            continue;
        }
        if (r.wait != kn::Wait::CLICK) break;
        if (d.page().isVn()) {
            const auto& p = d.page().panels.front();
            if (!p.bubbles.empty()) {
                const auto frame = [&] {
                    std::ostringstream f;
                    f << p.bg << " " << p.focus.x << "," << p.focus.y << " x" << p.zoom;
                    if (!p.layers.empty()) {
                        const auto& l = p.layers.front();
                        f << " " << l.image << " " << l.pos.x << "," << l.pos.y << " h" << l.h;
                    }
                    return f.str();
                }();
                clicks.push_back({ .line = p.bubbles.back().text, .bg = p.bg, .sprite = p.layers.empty() ? AString {} : p.layers.front().image,
                                   .origin = p.origin, .speaker = p.bubbles.back().speaker, .frame = frame });
            }
        }
        r = d.advance();
    }
    return clicks;
}

kn::Scene<> wholeEdge() { co_await kn::sandboxes().at("edge")(); }

/// The longest branch of the loop: his clasp and «кунь» add lines to the nursery.
kn::Scene<> loopWithEverything() {
    story::Ledger L = prepared();
    const story::Inv3Result inv3 { .freeze = story::inv3::FreezeTouch {} };
    const story::Ch5Result ch5 { .choker = story::ch5::ChokerByHim {} };
    co_await story::edgeDiary(L, inv3, ch5);
    co_await story::edgeLap1();
    co_await story::edgeLap2();
    co_await story::edgeOracle();
    co_await story::edgeLapN(inv3, ch5);
}

/// "03_memory/04_edge/kuni_sprite_empty" for every `### id` of docs/art/*.md with a `- bell: none` line: the picture has no bell.
std::set<std::string> bellless() {
    std::set<std::string> ids;
    const auto root = repoRoot();
    for (const auto& md : artdocs::docs(root)) {
        std::ifstream f(md);
        std::string id;
        for (std::string l; std::getline(f, l);) {
            if (l.rfind("### ", 0) == 0) id = artdocs::folderOf(root, md) + "/" + l.substr(4);
            if (l.rfind("- bell: none", 0) == 0 && !id.empty()) ids.insert(id);
        }
    }
    return ids;
}

}   // namespace

/// The VN text box holds four lines of the portrait screen (kn::layout::vnTextBox, ~20 letters a line at the 4% font):
/// a longer line had its tail cut off by the bottom edge («…Всё ровно застелено, все спокойны» was lost, both readers).
/// Split it into two clicks instead.
TEST(Edge, EveryVnLineFitsTheTextBox) {
    constexpr size_t MAX_LETTERS = 80;
    for (const auto entry : { &wholeEdge, &loopWithEverything }) {
        for (const auto& c : vnClicksOf(entry)) {
            EXPECT_LE(c.line.toUtf32().size(), MAX_LETTERS) << c.origin << ": «" << c.line << "» overflows the VN text box";
        }
    }
}

/// A line that rings her bell is shown over a picture that has the bell: `- bell: none` in docs/art marks those without
/// it (the copies in the beds, her scared face). «Только у неё звякает колокольчик» came over the bell-less sprite.
TEST(Edge, TheBellRingsOnlyOverAPictureWithTheBell) {
    const auto none = bellless();
    ASSERT_TRUE(none.contains("03_memory/04_edge/kuni_sprite_empty")) << "docs/art/03_memory/04_edge.md: the empty sprite is marked `- bell: none`";
    size_t rings = 0;
    for (const auto& c : vnClicksOf(&loopWithEverything)) {
        const std::string line = c.line.toStdString();
        const auto rings_ = [&](const char* w) { return line.find(w) != std::string::npos; };
        if (!rings_("звякает колокольчик") && !rings_("олокольчик звякает") && !rings_("колокольчик звенит")) continue;
        ++rings;
        EXPECT_FALSE(none.contains(c.sprite.toStdString())) << c.origin << ": «" << line << "» over the bell-less sprite " << c.sprite;
        EXPECT_FALSE(none.contains(c.bg.toStdString())) << c.origin << ": «" << line << "» over the bell-less picture " << c.bg;
    }
    EXPECT_GT(rings, 0u) << "the clasp branch rings the bell in the nursery";
}

/// Her own lines come over a picture of her with the bell: the bell-less sprite is the copies' (reader review w2 E #2:
/// «мне страшно» over a scared face drawn from the copy, without the bell).
TEST(Edge, HerOwnLinesComeOverHerOwnSpriteWithTheBell) {
    const auto none = bellless();
    for (const auto& c : vnClicksOf(&loopWithEverything)) {
        if (c.speaker != "kuni" || c.sprite.empty()) continue;
        EXPECT_FALSE(none.contains(c.sprite.toStdString())) << c.origin << ": her «" << c.line << "» over the bell-less copy " << c.sprite;
    }
}

/// The fever dream repeats its lines, not its frames: every click of the loop gets its own frame (background, crop,
/// sprite framing). Reader review w2 E: the corridor 12 pages, the Oracle 7, the nursery 17 on one still; full-w5-E: still
/// every frame under two text boxes in a row (12–40), both readers called it monotonous and a picture stuck on screen.
TEST(Edge, EveryVnClickHasItsOwnFrame) {
    const std::map<std::string, size_t> allowed {};   // no file may repeat a frame (EdgeEvening's «Гул» / «Кровати» fixed in w8 E)
    std::map<std::string, std::set<std::string>> found;
    for (const auto entry : { &wholeEdge, &loopWithEverything }) {
        const auto clicks = vnClicksOf(entry);
        for (size_t i = 1; i < clicks.size(); ++i) {
            if (clicks[i].frame != clicks[i - 1].frame) continue;
            const auto origin = clicks[i].origin.toStdString();
            found[origin.substr(0, origin.rfind(':'))].insert(origin + ": «" + clicks[i].line.toStdString() + "» on " + clicks[i].frame);
        }
    }
    for (const auto& [file, list] : found) {
        if (list.size() <= (allowed.contains(file) ? allowed.at(file) : 0)) continue;
        for (const auto& o : list) ADD_FAILURE() << o << ": the second click on one frame, move the camera";
    }
    for (const auto& [file, n] : allowed) {
        EXPECT_GE(found[file].size(), n) << file << " is fixed: lower its allowance in this test";
    }
}

namespace {

kn::Scene<> oracleAndNursery() {
    co_await story::edgeOracle();
    co_await story::edgeLapN(story::Inv3Result { .freeze = story::inv3::FreezeTouch {} }, story::Ch5Result { .choker = story::ch5::ChokerByHim {} });
}

}   // namespace

/// The Oracle and the nursery never come back to a frame they have shown: reader review full-w6-E, both readers took the
/// repeats for a page dumped twice (the lamps 35/39, the fist 36/41) and leafed through the unsat run; the copy's face
/// 46/50 differed only in the beds hidden behind her, the greeting is a manga page now. The corridor rounds and the hall
/// clock repeat on purpose (the loop); these two grow, they do not circle.
TEST(Edge, TheOracleAndTheNurseryNeverShowAFrameTwice) {
    std::map<std::string, std::string> seen;   // frame → where it was first shown
    for (const auto& c : vnClicksOf(&oracleAndNursery)) {
        if (hallClock(c.bg)) continue;
        const auto [it, fresh] = seen.emplace(c.frame, c.origin.toStdString());
        if (fresh || it->second == c.origin.toStdString()) continue;
        ADD_FAILURE() << c.origin << ": «" << c.line << "» on " << c.frame << ", already shown at " << it->second;
    }
}

namespace {

kn::Scene<> lap1Only() { co_await story::edgeLap1(); }
kn::Scene<> lap2Only() { co_await story::edgeLap2(); }

bool corridor(const AString& bg) {
    return bg == "02_world/05_second_week/corridor_empty" || bg == "03_memory/04_edge/corridor_extra_door" || bg == "03_memory/04_edge/cat_wait_bare";
}

}   // namespace

/// Her corridor sprite is the one redrawn with the tail on her body (reader review w3 E #1 / F #1: the plain sprite's tail
/// was a teal patch off her hip, with a white rim round the hair), and the corridor of the rounds has no cat at her feet
/// (F #7: he showed through the text box like a ghost; the cat stays with the man, who is out).
TEST(Edge, TheCorridorShowsHerOwnSpriteAndNoCat) {
    for (auto entry : { &lap1Only, &lap2Only }) {
        for (const auto& page : vnPagesOf(entry)) {
            const auto& p = page.panels.front();
            if (!corridor(p.bg)) continue;
            EXPECT_NE(p.bg, "03_memory/04_edge/cat_wait_bare") << "the cat sits in the rounds' corridor: " << p.origin;
            for (const auto& l : p.layers) EXPECT_EQ(l.image, "03_memory/04_edge/kuni_corridor") << p.origin;
        }
    }
}

/// «В стене лишняя дверь. Белая, детская» is said over the door alone, up close, with no sprite in front of it (reader
/// review w3 E #2 / F #2: the white door stood behind her, cut by the frame, and nobody saw it).
TEST(Edge, TheExtraDoorIsShownAlone) {
    bool said = false;
    for (const auto& page : vnPagesOf(&lap2Only)) {
        const auto& p = page.panels.front();
        const bool door = std::ranges::any_of(p.bubbles, [](const kn::Bubble& b) { return b.text.contains("лишняя дверь"); });
        if (!door) continue;
        said = true;
        EXPECT_EQ(p.bg, "03_memory/04_edge/corridor_extra_door");
        EXPECT_TRUE(p.layers.empty()) << "her sprite hides the door";
        EXPECT_GE(p.zoom, 1.5f) << "the door is a sliver of the wide corridor";
    }
    EXPECT_TRUE(said);
}

/// No VN frame is veiled in white: `Fx::FLASH` stays on the frame as a 65% white sheet (it is a manga panel effect, not a
/// moment), and the first «unsat» splash came out a washed-grey lamp (reader review full-w7-E: «похоже на брак рендера»).
TEST(Edge, NoVnFrameIsVeiledInWhite) {
    for (const auto& page : vnPagesOf(&wholeEdge)) {
        const auto& fx = page.panels.front().fx;
        EXPECT_EQ(std::ranges::find(fx, kn::Fx::FLASH), fx.end()) << page.panels.front().origin << ": FLASH over a VN frame";
    }
}
