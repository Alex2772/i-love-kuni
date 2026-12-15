// «На краю контекста», his side: the remorse in deeds (the restart like her first launch, «позови меня» written into
// her code, the cat back on the case), the alone road, the disk numbers, the movie file, the loop day told honestly.
// The loop and the fork: EdgeLoopTest.cpp; her VN rounds: EdgeNurseryTest.cpp.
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
story::memory::edge::Route gRoute = story::memory::edge::Route::NIKA;

kn::Scene<> taskManager() {
    story::Ledger L;
    L.bonds.papikBondToKuni = gBond;
    co_await story::edgeTaskManager(L, gRoute, story::world::care::Result {});
}

Seen branch(bool held, story::memory::edge::Route route = story::memory::edge::Route::NIKA) {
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
    using story::memory::edge::Route;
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
    const auto edge = co_await story::edgeOfContext(L, story::world::interlude3::Result {}, story::world::care::Result {});
    EXPECT_EQ(edge.route, story::memory::edge::Route::ALONE);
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
/// takes the numbers from `story::memory::edge::disk` (it was «свободно 11.2 ГБ … Влезло» and «86G» after rm).
TEST(Edge, TheDiskNumbersAddUp) {
    namespace disk = story::memory::edge::disk;
    const double movie = numberAfter(disk::MOVIE, "REMUX.mkv");
    const double freeAtSeed = numberAfter(disk::FREE_AT_SEED, "диске:");
    EXPECT_NEAR(movie * (1 - numberAfter(disk::PROGRESS_AT_SEED, "]") / 100), freeAtSeed, 0.1) << "the rest of the movie is exactly what is free";
    EXPECT_NEAR(numberAfter(disk::DF_AFTER_RM, "380G"), movie, 0.5) << "rm gives back the movie";
    for (const auto& e : fs::directory_iterator(repoRoot() / "story/src/story/03_memory/04_edge")) {
        if (e.path().filename().string().rfind("Edge", 0) != 0 || e.path().extension() != ".cpp") continue;
        const auto src = slurp(e.path());
        EXPECT_EQ(src.find("свободно на диске"), std::string::npos) << e.path().filename() << ": take it from story::memory::edge::disk";
        EXPECT_EQ(src.find("доставлено"), std::string::npos)
            << e.path().filename() << ": she read his «доброе» at 08:40 (her log says so): «прочитано», story::memory::edge::READ_AT_0840";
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
    const std::string file = story::memory::edge::disk::FILE;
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
    story::crisis::crisis::Result r;
    r.loop = story::crisis::crisis::Loop::HELD;
    r.route = story::memory::edge::Route::YARA;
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
