// Every ending of docs/STORY_ARCH.md is reachable: through story::start() itself or through the route sandboxes
// (story/src/story/99_endings/Routes.cpp), which run the real chapters 6–8 with preset ledgers.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Endings.h>
#include <story/Entry.h>
#include <kn/ImageCache.h>

#include "SharedWalk.h"

#include <filesystem>
#include <fstream>
#include <map>
#include <vector>
#include <regex>
#include <sstream>

namespace {

AString key(story::EndingId id) {
    auto e = story::endingArgs(id);
    return kn::toString(e.kind) + ":" + e.title;
}

const std::vector<story::EndingId> ALL = {
    story::EndingId::SKULL,
    story::EndingId::DELTA, story::EndingId::ONE_PERCENT, story::EndingId::BABY, story::EndingId::JUMP_NIKA,
    story::EndingId::JUMP_YARA, story::EndingId::PAW, story::EndingId::KAMORI, story::EndingId::BAN,
};

/// Every route sandbox (`route_*`, `end_*`), walked once for all the tests below. Each walk is thousands of paths, one
/// after another they were 185 s of the suite: kn::explore replays them on threads.
const kn::ExploreReport& routeWalk(const AString& name) {
    static const auto walks = [] {
        std::map<AString, kn::ExploreReport> m;
        for (const auto& [n, fn] : kn::sandboxes()) {
            if (n.startsWith("route_") || n.startsWith("end_")) m[n] = kn::explore(fn);
        }
        return m;
    }();
    return walks.at(name);
}

}   // namespace

/// The whole game in coverage mode: every option of every choice is taken at least once, no failures.
const size_t START_COVERAGE = walk::add("Endings.StartCoverage", walk::noCheck, walk::startOnly);
const size_t START_ENDINGS = walk::add("Endings.EveryEndingIsReachable", walk::noCheck, walk::startOnly);

TEST(Endings, StartCoverage) {
    const auto& r = walk::reports(START_COVERAGE).front().second;
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    EXPECT_EQ(r.truncated, 0u);
    EXPECT_EQ(r.fellOffEnd, 0u);
    std::cout << "[ start() coverage ] paths: " << r.paths << ", endings:";
    for (const auto& e : r.endings) std::cout << " «" << e << "»";
    std::cout << std::endl;
}

/// Each route sandbox reaches its ending through the real chapters 7–8 (or 6 for the Assistant).
TEST(Endings, RoutesReachTheirEndings) {
    const std::vector<std::pair<AString, story::EndingId>> routes = {
        { "route_paw", story::EndingId::PAW },
        { "route_paw_min", story::EndingId::PAW },
        { "route_baby", story::EndingId::BABY },
        { "route_jump_nika", story::EndingId::JUMP_NIKA },
        { "route_jump_nika_silent", story::EndingId::JUMP_NIKA },
        { "route_jump_nika_workshop", story::EndingId::JUMP_NIKA },
        { "route_nika_visit_only", story::EndingId::PAW },
        { "route_jump_yara", story::EndingId::JUMP_YARA },
        { "route_yara_friends", story::EndingId::PAW },
        { "route_yara_quiet", story::EndingId::PAW },
        { "route_one_percent", story::EndingId::ONE_PERCENT },
        { "route_kamori", story::EndingId::KAMORI },
        { "route_skull_self", story::EndingId::SKULL },
        { "route_skull_fix", story::EndingId::SKULL },
        { "end_ban", story::EndingId::BAN },
    };
    for (const auto& [name, id] : routes) {
        const auto& r = routeWalk(name);
        for (const auto& e : r.errors) ADD_FAILURE() << name << ": " << e;
        EXPECT_TRUE(r.endings.contains(key(id))) << name << " does not reach «" << key(id) << "»";
    }
}

/// Every route walk keeps the invariants of the chapter (events/OneParty.cpp: one party, none after the ticket or «не
/// приду», 🪂 only by its deeds): a broken one throws in the explorer and lands in `errors`.
TEST(Endings, RouteWalksKeepTheInvariants) {
    for (const auto& [name, fn] : kn::sandboxes()) {
        if (!name.startsWith("route_") && !name.startsWith("end_")) continue;
        for (const auto& e : routeWalk(name).errors) ADD_FAILURE() << name << ": " << e;
    }
}

/// The guest trip is not the move: «приеду» below the move talk never reaches 🪂 Ника; with no «приезжай» and no workshop
/// neither 🪂 is there at all (deeds, not bonds: TASK_game_ending_refactor.md).
TEST(Endings, GuestVisitIsNotTheMove) {
    EXPECT_FALSE(routeWalk("route_nika_visit_only").endings.contains(key(story::EndingId::JUMP_NIKA)));
    EXPECT_FALSE(routeWalk("route_paw").endings.contains(key(story::EndingId::JUMP_NIKA))) << "nika 2: no «приезжай» at all";
    EXPECT_FALSE(routeWalk("route_paw").endings.contains(key(story::EndingId::JUMP_YARA))) << "no workshop: no Yara";
}

/// The 💀 exit to 🪂 Ника: he deleted her, so she is dead in a living ending (KuniAfter::DELETED, events/KuniDies.cpp): the
/// epilogue walks to its end without breaking «she dies exactly in a death ending».
TEST(Endings, DeletedKuniInTheNikaEnding) {
    const auto& [name, fn] = *std::ranges::find_if(kn::sandboxes(), [](const auto& s) { return s.first == "ep_jump_nika_deleted"; });
    const auto r = kn::explore(fn);
    for (const auto& e : r.errors) ADD_FAILURE() << name << ": " << e;
    EXPECT_TRUE(r.endings.contains(key(story::EndingId::JUMP_NIKA)));
}

/// 🐾 is not a reward for perfect play: with exactly the thresholds (kuni 7, daughter 4, self 3) and no memories at all
/// the real chapters 7–8 still end in 🐾; and one point less on any of the three never does (docs/MECHANICS.md §9).
TEST(Endings, PawWithoutPerfectPlay) {
    const auto& r = routeWalk("route_paw_min");
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    EXPECT_TRUE(r.endings.contains(key(story::EndingId::PAW)));
    using T = story::Thresholds;
    story::Ledger L;
    L.bonds = { .papikBondToKuni = T::pawKuni, .papikPerceivesKuniAsDaughter = T::pawDaughterMax, .kunisCharacterDevelopment = T::pawSelf };
    EXPECT_TRUE(std::holds_alternative<story::ch8::EndPaw>(story::ch8::resolveEnding(L, {}, story::ch8::FinalSee {})));
    for (int missing = 0; missing < 3; ++missing) {
        auto M = L;
        if (missing == 0) --M.bonds.papikBondToKuni;
        if (missing == 1) ++M.bonds.papikPerceivesKuniAsDaughter;
        if (missing == 2) --M.bonds.kunisCharacterDevelopment;
        EXPECT_TRUE(std::holds_alternative<story::ch8::EndBaby>(story::ch8::resolveEnding(M, {}, story::ch8::FinalSee {})))
            << "🐾 must need all three, missing " << missing;
    }
}

/// 💀 has two independent causes (her own choice in chapter 6, and her self at the floor); a warm playthrough never does. DELta is
/// its own ending, reached from her choice «забить».
TEST(Endings, SkullHasIndependentCauses) {
    story::ch6::Result instrument;
    instrument.outcome = story::ch6::Outcome::INSTRUMENT;
    EXPECT_TRUE(story::skullAfter6(instrument) == story::SkullCause::INSTRUMENT);
    story::Ledger low;
    low.bonds.kunisCharacterDevelopment = story::Thresholds::skullSelf;
    EXPECT_TRUE(story::skullBefore8(low) == story::SkullCause::SELF_LOW);
    story::Ledger warm;
    warm.bonds.kunisCharacterDevelopment = story::Thresholds::skullSelf + 1;
    EXPECT_FALSE(story::skullBefore8(warm).hasValue());
    for (const char* name : { "route_skull_fix", "route_skull_self" }) {
        EXPECT_TRUE(routeWalk(name).endings.contains(key(story::EndingId::SKULL))) << name;
    }
    const auto& r = routeWalk("route_delta");
    EXPECT_TRUE(r.endings.contains(key(story::EndingId::DELTA))) << "route_delta";
}

/// The union of start() and the sandboxes covers every ending of the game.
TEST(Endings, EveryEndingIsReachable) {
    std::set<AString> reached = walk::reports(START_ENDINGS).front().second.endings;
    for (const auto& [name, fn] : kn::sandboxes()) {
        if (name.startsWith("route_") || name.startsWith("end_")) {
            const auto& r = routeWalk(name);
            reached.insert(r.endings.begin(), r.endings.end());
        }
    }
    for (auto id : ALL) EXPECT_TRUE(reached.contains(key(id))) << "unreachable: «" << key(id) << "»";
}

/// The «Концовки» screen of the main menu (story/src/story/Endings.h) has a card for every ending, one each.
TEST(Endings, EveryEndingHasACard) {
    std::set<AString> cards;
    for (const auto& c : story::ENDINGS) {
        cards.insert(kn::endingKey(c.ending));
        EXPECT_FALSE(c.summary.empty()) << c.ending.title;
        EXPECT_FALSE(c.hint.empty()) << c.ending.title << ": the «?» card points the way";
        EXPECT_TRUE(kn::ImageCache::exists(AString(c.art.image.id))) << c.ending.title << ": no " << c.art.image.id;
    }
    EXPECT_EQ(cards.size(), story::ENDINGS.size()) << "two cards of one ending";
    for (auto id : ALL) EXPECT_TRUE(cards.contains(key(id))) << "«" << key(id) << "» has no card";
    EXPECT_EQ(cards.size(), ALL.size());
}

/// The v4 frame of docs/STORY.md: nobody sleeps or wakes up, the black umbrella is gone (in IRL only he sees her, through the
/// phone). Chapters 11–12 and the epilogues (story/src/story/05_beforeparty, 06_finale, 99_endings) must not say otherwise in any string, nor draw the stale
/// pictures that are about the dream (`e_kkkk`: asleep on the keyboard) or the umbrella (`umbrella`). «без зонта» stays: it is
/// her diary about the first rain.
TEST(Endings, NoDreamAndNoUmbrellaInChaptersSevenToNine) {
    namespace fs = std::filesystem;
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "src") && root != root.root_path()) root = root.parent_path();
    const std::regex str(R"re("((?:[^"\\]|\\.)*)")re");
    const std::regex bad(R"re(просыпа|проснул|проснись|проснёт|снится|во сне|\bсон\b|зонт)re", std::regex::icase);
    const std::regex stale(R"re(img::\w+::(e_kkkk|umbrella)\b)re");
    int files = 0;
    std::vector<fs::path> sources;
    for (const char* act : { "05_beforeparty", "06_finale", "99_endings" }) {
        for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story" / act)) {
            if (e.path().extension() == ".cpp") sources.push_back(e.path());
        }
    }
    for (const auto& path : sources) {
        ++files;
        std::ifstream f(path);
        std::string l;
        for (int n = 1; std::getline(f, l); ++n) {
            if (l.rfind("//", 0) == 0 || l.find("KN_SANDBOX") != std::string::npos) continue;
            if (std::regex_search(l, stale)) ADD_FAILURE() << path.string() << ":" << n << ": a picture of the old frame: " << l;
            for (std::sregex_iterator it(l.begin(), l.end(), str), end; it != end; ++it) {
                std::string text = (*it)[1];
                for (size_t p; (p = text.find("без зонта")) != std::string::npos;) text.erase(p, 9);
                std::smatch m;
                if (std::regex_search(text, m, bad)) {
                    ADD_FAILURE() << path.string() << ":" << n << ": «" << m.str() << "» belongs to the dream/umbrella frame of v3: " << text;
                }
            }
        }
    }
    EXPECT_GT(files, 10);
}

/// Every epilogue (not 💀 / 💸) shows «что стало с ними» before the final frame (docs/chapters/09-epilogues.md).
TEST(Endings, EpiloguesShowWhatBecameOfThem) {
    namespace fs = std::filesystem;
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "src") && root != root.root_path()) root = root.parent_path();
    const auto endings = root / "story" / "src" / "story" / "99_endings";
    for (const char* name : { "baby/EpilogueBaby.cpp", "jump_nika/EpilogueJumpNika.cpp", "jump_yara/EpilogueJumpYara.cpp", "paw/EpiloguePaw.cpp" }) {
        std::ifstream f(endings / name);
        ASSERT_TRUE(f) << endings / name;
        std::stringstream ss;
        ss << f.rdbuf();
        EXPECT_NE(ss.str().find("epWhatBecame"), std::string::npos) << name;
    }
    for (const char* name : { "skull/EpilogueSkull.cpp" }) {
        std::ifstream f(endings / name);
        ASSERT_TRUE(f) << endings / name;
        std::stringstream ss;
        ss << f.rdbuf();
        EXPECT_EQ(ss.str().find("epWhatBecame"), std::string::npos) << name << ": the credits only";
    }
}
// Kuni was here 😸
