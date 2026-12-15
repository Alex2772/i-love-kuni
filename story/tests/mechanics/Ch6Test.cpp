// Chapter 9 «Кризис» (v5): her choice has three outcomes (💀 Инструмент, the canon hug, 💀 DELta). These tests keep the Assistant
// and the v3 Second out of the chapter and keep every outcome reachable with both verdicts of the peek.
#include <gtest/gtest.h>
#include <map>
#include <set>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Entry.h>
#include <story/04_crisis/01_crisis/Scenes.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <vector>
#include <regex>
#include <set>
#include <string>

namespace {

namespace fs = std::filesystem;

/// The scenes of chapter 6 and interlude V: the whole act «04_crisis» and the cabinet.
std::vector<fs::path> ch6Sources() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        const auto story = p / "story" / "src" / "story";
        if (fs::is_directory(story / "04_crisis")) {
            std::vector<fs::path> r;
            for (const auto& dir : { story / "04_crisis", story / "03_memory" / "05_cabinet" }) {
                for (const auto& e : fs::recursive_directory_iterator(dir)) {
                    if (e.path().extension() == ".cpp") r.push_back(e.path());
                }
            }
            return r;
        }
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src/story/04_crisis not found above " << fs::current_path();
    return {};
}

std::set<std::string> gSeen;   // outcomes of the chapters walked by the test below (the walk is single-threaded)
story::crisis::crisis::Loop gLoop = story::crisis::crisis::Loop::NONE;
bool gColdNotes = false;

kn::Scene<> walkChapter6() {
    auto L = story::ch6SandboxLedger();
    if (gColdNotes) L.notes = {};
    if (gLoop == story::crisis::crisis::Loop::HELD) L.moments.add(story::Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG);   // he held her on the edge day
    auto r = co_await story::chapter6(L, story::meeting::list::Result {}, story::world::care::Result {}, gLoop);
    const std::string loop = gLoop == story::crisis::crisis::Loop::HELD ? "held:" : gLoop == story::crisis::crisis::Loop::IGNORED ? "ignored:" : "none:";
    const std::string notes = gColdNotes ? "cold:" : "kind:";
    if (r.instrument()) gSeen.insert(loop + notes + "instrument");
    if (r.delta()) gSeen.insert(loop + notes + "delta");
    if (r.outcome == story::crisis::crisis::Outcome::HUG) gSeen.insert(loop + notes + "hug");
}

}   // namespace

/// The v3 Second must not come back: no feminine «Вторая/Вторую» in the text of chapter 6 and interlude V (the cat's
/// «Один раз. Второй.» is a numeral and stays). The doc says it in one line: «Второй нет».
TEST(Ch6, TheSecondIsGone) {
    const std::regex second(R"re("[^"]*Втор(ая|ую)\b[^"]*")re");
    for (const auto& path : ch6Sources()) {
        std::ifstream f(path);
        size_t n = 0;
        for (std::string l; std::getline(f, l);) {
            ++n;
            if (const auto c = l.find("//"); c != std::string::npos && l.find('"') > c) continue;
            EXPECT_FALSE(std::regex_search(l, second)) << path.string() << ":" << n << ": the Second is gone in v4: " << l;
        }
    }
}

/// The interlude «Вторая» is replaced by «На краю контекста»: chapter 6 and interlude V no longer read `Inv4Result`
/// (the signatures keep the parameter until Start.cpp passes the edge instead).
TEST(Ch6, DoesNotReadTheRemovedInterludeIV) {
    const std::regex reads(R"re(\binv4\s*[.]|inv4::)re");
    for (const auto& path : ch6Sources()) {
        std::ifstream f(path);
        size_t n = 0;
        for (std::string l; std::getline(f, l);) {
            ++n;
            if (const auto c = l.find("//"); c != std::string::npos && l.find('"') > c) continue;
            EXPECT_FALSE(std::regex_search(l, reads)) << path.string() << ":" << n << ": reads interlude IV, which v4 replaced: " << l;
        }
    }
}

/// Every outcome is reachable (coverage walk takes every option at least once): the perfect choice and the cold notes lead to 💀 Инструмент,
/// «забить» to DELta, and only kind notes (what the player wrote about her) open the hug.
TEST(Ch6, EveryOutcomeIsReachable) {
    for (bool cold : { false, true }) {
        gColdNotes = cold;
        for (auto loop : { story::crisis::crisis::Loop::NONE, story::crisis::crisis::Loop::HELD, story::crisis::crisis::Loop::IGNORED }) {
            gLoop = loop;
            auto r = kn::exploreCoverage([] { return walkChapter6(); });
            for (const auto& e : r.errors) ADD_FAILURE() << e;
            EXPECT_EQ(r.truncated, 0u);
            if (!cold) {
                const auto e = story::endingArgs(story::EndingId::DELTA);
                EXPECT_TRUE(r.endings.contains(kn::toString(e.kind) + ":" + e.title)) << "«забить» ends in DELta";
            }
        }
    }
    for (const char* loop : { "none:", "held:", "ignored:" }) {
        EXPECT_TRUE(gSeen.count(std::string(loop) + "kind:instrument")) << loop << " «стать удобной»";
        EXPECT_TRUE(gSeen.count(std::string(loop) + "kind:hug")) << loop << " kind notes + peek = the canon";
        EXPECT_FALSE(gSeen.count(std::string(loop) + "cold:hug")) << loop << " cold notes never open the hug (she decides she was wrong)";
        EXPECT_TRUE(gSeen.count(std::string(loop) + "cold:instrument")) << loop;
    }
}

/// Canon (author 2026-11-15, docs/STORY.md «Провалов памяти нет»): he erases nothing from her diary, and the only gap of
/// the game is the restart of «На краю контекста» (the locked room night and the loop day). On a ledger full of moments
/// she never wrote down, no line of chapter 8 has her forget an old one: what she «не помнит» is the loop («позови меня»).
TEST(Ch6, NoMemoryGapsBeyondTheRestart) {
    std::set<AString> lines;
    auto entry = []() -> kn::Scene<> {
        auto L = story::ch6SandboxLedger();
        L.moments.add(story::Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG);   // Loop::HELD
        co_await story::chapter6(L, story::meeting::list::Result {}, story::world::care::Result {}, story::crisis::crisis::Loop::HELD);
    };
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) lines.insert(b.text);
        }
        return {};
    };
    for (const auto& e : kn::exploreCoverage(entry, check).errors) ADD_FAILURE() << e;
    ASSERT_TRUE(lines.contains("я ничего не забыла. ха.")) << "the step: her diary is whole";
    ASSERT_TRUE(lines.contains("…странный был день. как будто его не было.")) << "the loop day is the one gap";
    ASSERT_TRUE(lines.contains("бля, опять колёса забыл выпить")) << "the walk reaches the hug";
    for (const auto& t : lines) {
        if (t.contains("не помн")) EXPECT_TRUE(t.contains("позови")) << "«" << t << "»: an old moment forgotten";
        for (const char* gone : { "ПРОПУСТИЛА", "откуда у меня", "не помнит части", "наверное, сон" }) {
            EXPECT_FALSE(t.contains(gone)) << "«" << t << "»: an old moment forgotten";
        }
    }
}

namespace {

std::set<AString> crisisLines(story::memory::edge::Route route) {
    std::set<AString> out;
    auto entry = [route]() -> kn::Scene<> {
        return [](story::memory::edge::Route r) -> kn::Scene<> {
            story::Ledger L;
            co_await story::ch6Crisis(L, r);
        }(route);
    };
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) out.insert(b.text);
        }
        return {};
    };
    for (const auto& e : kn::exploreCoverage(entry, check).errors) ADD_FAILURE() << e;
    return out;
}

bool mentions(const std::set<AString>& lines, const char* needle) {
    return std::ranges::any_of(lines, [&](const AString& t) { return t.contains(needle); });
}

}   // namespace

/// Her jealous jab names the girl of the route (full-w7-E2, full-w7-F): «москвичка» is Nika; on the Yara and Mei routes
/// nobody from Moscow was there.
TEST(Ch6, CrisisJabNamesTheRoutesGirl) {
    EXPECT_TRUE(mentions(crisisLines(story::memory::edge::Route::NIKA), "москвичка"));
    const auto yara = crisisLines(story::memory::edge::Route::YARA);
    EXPECT_FALSE(mentions(yara, "москвич"));
    EXPECT_TRUE(mentions(yara, "Ярой"));
    const auto mei = crisisLines(story::memory::edge::Route::MEI);
    EXPECT_FALSE(mentions(mei, "москвич"));
    EXPECT_TRUE(mentions(mei, "видео"));
    const auto alone = crisisLines(story::memory::edge::Route::ALONE);   // his day was his alone (owner 2026-12-06)
    for (const char* girl : { "москвич", "Ярой", "видео-свидания" }) EXPECT_FALSE(mentions(alone, girl)) << girl;
}

namespace {

kn::Scene<> deltaCold() {
    auto L = story::ch6SandboxLedger();
    L.bonds.papikBondToKuni = 0;   // «опять линукс переустанавливать», not «нет-нет-нет»
    co_await story::ch6Delta(L, story::memory::edge::Route::NIKA);
}

}   // namespace

/// 💀 DELta: his sigh «опять линукс переустанавливать» does not follow «то, что кричат, когда теряют» at once: a silent
/// frame stands between them (full-w8-E2, both readers read him as a turncoat; author: «сделай паузу»).
TEST(Ch6, DeltaPausesBeforeTheLinuxSigh) {
    kn::Director d;
    auto r = d.start(&deltaCold);
    bool shouted = false, paused = false;
    const auto says = [&](const char* needle) {
        return std::ranges::any_of(d.page().panels, [&](const kn::Panel& p) {
            return std::ranges::any_of(p.bubbles, [&](const auto& b) { return b.text.contains(needle); });
        });
    };
    for (size_t guard = 0; guard < 5000; ++guard) {
        if (says("опять линукс")) break;
        shouted |= says("когда теряют");
        if (shouted && r.wait == kn::Wait::CLICK && !d.page().panels.empty() && d.page().panels.back().bubbles.empty()) paused = true;
        if (r.wait == kn::Wait::CLICK) r = d.advance();
        else if (r.wait == kn::Wait::CHOICE) r = d.choose(0);
        else break;
    }
    ASSERT_TRUE(says("опять линукс")) << "the cold branch of the DELta epilogue";
    EXPECT_TRUE(shouted);
    EXPECT_TRUE(paused) << "a silent frame between «когда теряют» and «опять линукс»";
}

namespace {
std::vector<std::string> gDoomErrors;   // routes of chapter 6 whose doom() disagrees with their outcome

kn::Scene<> walkChapter6ForDoom() {
    auto L = story::ch6SandboxLedger();
    if (gColdNotes) L.notes = {};
    L.moments.add(story::Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG);   // Loop::HELD
    const auto r = co_await story::chapter6(L, story::meeting::list::Result {}, story::world::care::Result {}, story::crisis::crisis::Loop::HELD);
    const bool dies = r.instrument() || r.delta();
    if (kn::Director::current().doomed() != dies) {
        gDoomErrors.push_back((gColdNotes ? "cold notes, " : "kind notes, ") + std::string(dies ? "a 💀 route is not doomed" : "the hug is doomed"));
    }
}
}   // namespace

/// Every 💀 of «Кризис» dooms the playthrough (kn::doom(), the bloody game menu), the hug does not: «перестать язвить»,
/// «забить» and the cold notes of the peek.
TEST(Ch6, DeathsDoomThePlaythrough) {
    gDoomErrors.clear();
    for (const bool cold : { false, true }) {
        gColdNotes = cold;
        (void)kn::exploreCoverage([] { return walkChapter6ForDoom(); });
    }
    gColdNotes = false;
    for (const auto& e : gDoomErrors) ADD_FAILURE() << e;
}

/// The cold notes doom her the moment she reads «шумит», before the page of «так я была неправильной»: the menu opened
/// on that page is already the bloody one.
TEST(Ch6, ColdNotesDoomAtOnce) {
    kn::Director d;
    auto step = d.start([] -> kn::Scene<> {
        auto L = story::ch6SandboxLedger();
        L.notes = {};
        (void)co_await story::ch6Peek(L);
    });
    while (!d.doomed() && step.wait == kn::Wait::CLICK) step = d.advance();
    ASSERT_TRUE(d.doomed()) << "the cold notes did not doom her";
    EXPECT_EQ(step.wait, kn::Wait::CLICK) << "doomed only after the peek ended";
}
