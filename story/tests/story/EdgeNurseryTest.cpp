// «На краю контекста», Kuni's VN rounds: the horror of the loop (the sleepers, the flicker, the name rotting, the
// silence and the lullaby backwards) and the VN text box and the bell. The loop and the fork: EdgeLoopTest.cpp; his
// remorse: EdgeRemorseTest.cpp.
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

// ---- the horror of the loop: silence, backwards music, the name and the look leaving the context window --------------

namespace {

kn::Scene<> lapNOnly() { co_await story::edgeLapN(story::world::interlude3::Result {}, story::world::care::Result {}); }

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
        co_await story::edgeDiary(L, story::world::interlude3::Result {}, story::world::care::Result {});
        co_await story::edgeLap1();
        co_await story::edgeLap2();
        co_await story::edgeOracle();
        co_await story::edgeLapN(story::world::interlude3::Result {}, story::world::care::Result {});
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
    const story::world::interlude3::Result inv3 { .freeze = story::world::interlude3::FreezeTouch {} };
    const story::world::care::Result ch5 { .choker = story::world::care::ChokerByHim {} };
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
    co_await story::edgeLapN(story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeTouch {} }, story::world::care::Result { .choker = story::world::care::ChokerByHim {} });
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
