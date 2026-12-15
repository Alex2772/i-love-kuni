// The endings of docs/STORY_ARCH.md: the route sandboxes (story/src/story/99_endings/Routes.cpp) run the real chapters 6–8
// with preset ledgers and reach theirs; cards, epilogues. That every ending is reachable through story::start() at an
// honest pace is GameBalance.EveryEndingReachableByHand.
#include <gtest/gtest.h>
#include <magic_enum.hpp>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Endings.h>
#include <story/Entry.h>
#include <kn/ImageCache.h>

#include "infra/SharedWalk.h"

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
    story::EndingId::DELTA, story::EndingId::ONE_PERCENT, story::EndingId::BABY, story::EndingId::FAR, story::EndingId::JUMP_NIKA,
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

/// The ending «я тебя вижу» gives when `gap` is what it lacked (events/Ch7.h pawShortOf): the daughter road keeps 🍼 and
/// remembers the Final, the rest is «Издалека» naming the lack. `where` names the ledger for a failure.
void expectShortOf(story::finale_act::morning::PawGap gap, const story::finale_act::morning::Ending& ending, AStringView where) {
    namespace morning = story::finale_act::morning;
    if (gap == morning::PawGap::DAUGHTER) {
        EXPECT_TRUE(std::holds_alternative<morning::EndBaby>(ending) && std::get<morning::EndBaby>(ending).sawHer) << where << ": the daughter road keeps 🍼 and remembers «я тебя вижу»";
        return;
    }
    EXPECT_TRUE(std::holds_alternative<morning::EndFar>(ending) && std::get<morning::EndFar>(ending).shortOf == gap)
        << where << ": «Издалека», short of " << magic_enum::enum_name(gap);
}

}   // namespace

/// The whole game in coverage mode: every option of every choice is taken at least once, no failures.
const size_t START_COVERAGE = walk::add("Endings.StartCoverage", walk::noCheck, walk::startOnly);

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
        { "route_far", story::EndingId::FAR },
        { "route_jump_nika", story::EndingId::JUMP_NIKA },
        { "route_jump_nika_silent", story::EndingId::JUMP_NIKA },
        { "route_jump_nika_workshop", story::EndingId::JUMP_NIKA },
        { "route_nika_visit_only", story::EndingId::PAW },
        { "route_jump_yara", story::EndingId::JUMP_YARA },
        { "route_yara_friends", story::EndingId::PAW },
        { "route_yara_quiet", story::EndingId::PAW },
        { "route_one_percent", story::EndingId::ONE_PERCENT },
        { "route_kamori", story::EndingId::KAMORI },
        { "route_faded", story::EndingId::FAR },   // her self at the floor: a living ending, she does not die after the crisis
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
/// приду», 🪂 only by its deeds, 🐾 only with the Friday he took her to): a broken one throws in the explorer and lands in
/// `errors`.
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
/// the real chapters 7–8 still end in 🐾; and one point less on any of the three never does (docs/MECHANICS.md §9). The
/// thresholds are its floor, not all of it: the numbers below hold with the Friday he took her to (PawNeedsTheParty).
TEST(Endings, PawWithoutPerfectPlay) {
    namespace morning = story::finale_act::morning;
    const auto& r = routeWalk("route_paw_min");
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    EXPECT_TRUE(r.endings.contains(key(story::EndingId::PAW)));
    using T = story::Thresholds;
    story::Ledger L;
    L.bonds = { .papikBondToKuni = T::pawKuni, .papikPerceivesKuniAsDaughter = T::pawDaughterMax, .kunisCharacterDevelopment = T::pawSelf };
    // the Friday he took her to: the numbers alone decide below
    const story::beforeparty::invitation::Result ch7 { .friday = story::finale_act::friday::FridayWithKuni {} };
    EXPECT_TRUE(std::holds_alternative<morning::EndPaw>(morning::resolveEnding(L, ch7, morning::FinalSee {})));
    // one point off a key: closeness and her self are «Издалека» naming it, the daughter road keeps 🍼
    for (int missing = 0; missing < 3; ++missing) {
        auto M = L;
        if (missing == 0) --M.bonds.papikBondToKuni;
        if (missing == 1) ++M.bonds.papikPerceivesKuniAsDaughter;
        if (missing == 2) --M.bonds.kunisCharacterDevelopment;
        const auto gap = missing == 0 ? morning::PawGap::KUNI : missing == 1 ? morning::PawGap::DAUGHTER : morning::PawGap::SELF;
        expectShortOf(gap, morning::resolveEnding(M, ch7, morning::FinalSee {}), "🐾 must need all three, missing " + AString::number(missing));
    }
}

/// 🐾 is a deed too, not three numbers (the author, 2026-12-12: «пошли вместе» — there the others talk to her): with the numbers
/// exactly there and no Friday with her, «я тебя вижу» ends in «Издалека» naming the party. events/OneParty.cpp holds the
/// party on the ledger at the card; the Friday with her is chapter 7's Result, and it is held here.
TEST(Endings, PawNeedsTheParty) {
    namespace morning = story::finale_act::morning;
    namespace friday = story::finale_act::friday;
    using Ch7 = story::beforeparty::invitation::Result;
    using Gap = morning::PawGap;
    using T = story::Thresholds;
    const auto ledger = [](int kuni, int daughter, int self) {
        story::Ledger L;
        L.bonds = { .papikBondToKuni = kuni, .papikPerceivesKuniAsDaughter = daughter, .kunisCharacterDevelopment = self };
        return L;
    };
    // the three numbers exactly at their thresholds
    const auto there = ledger(T::pawKuni, T::pawDaughterMax, T::pawSelf);
    const Ch7 withHer { .friday = friday::FridayWithKuni {} };
    const Ch7 withoutHer { .friday = friday::FridayAlone {} };
    const auto see = [](const story::Ledger& L, const Ch7& ch7) { return morning::resolveEnding(L, ch7, morning::FinalSee {}); };

    // the Friday with her: 🐾
    EXPECT_TRUE(std::holds_alternative<morning::EndPaw>(see(there, withHer)));
    // the same numbers without her on the Friday: «Издалека», short of the party
    const std::vector<std::pair<AString, Ch7>> fridaysWithoutHer = {
        { "no Friday", Ch7 {} },
        { "with Yara", Ch7 { .friday = friday::FridayYara {} } },
        { "alone", Ch7 { .friday = friday::FridayAlone {} } },
        { "«не приду»", Ch7 { .friday = friday::FridaySkip {} } },
    };
    for (const auto& [how, ch7] : fridaysWithoutHer) {
        EXPECT_TRUE(morning::pawShortOf(there, ch7) == Gap::PARTY) << how;
        expectShortOf(Gap::PARTY, see(there, ch7), how);
    }
    // several short at once: the first is named, the daughter over all, then closeness, then her own self, then the
    // Friday; and the ending follows the one named: 🍼 only from the daughter, «Издалека» never carries DAUGHTER
    struct Short {
        const char* road;
        bool daughter = false;
        bool kuni = false;
        bool self = false;
        bool noParty = false;
        Gap named;
    };
    const auto roads = std::to_array<Short>({
        { .road = "the daughter and closeness", .daughter = true, .kuni = true, .named = Gap::DAUGHTER },
        { .road = "the daughter and her self", .daughter = true, .self = true, .named = Gap::DAUGHTER },
        { .road = "the daughter and the Friday", .daughter = true, .noParty = true, .named = Gap::DAUGHTER },
        { .road = "closeness and her self", .kuni = true, .self = true, .named = Gap::KUNI },
        { .road = "closeness and the Friday", .kuni = true, .noParty = true, .named = Gap::KUNI },
        { .road = "her self and the Friday", .self = true, .noParty = true, .named = Gap::SELF },
        { .road = "the daughter, closeness and her self", .daughter = true, .kuni = true, .self = true, .named = Gap::DAUGHTER },
        { .road = "the daughter, closeness and the Friday", .daughter = true, .kuni = true, .noParty = true, .named = Gap::DAUGHTER },
        { .road = "the daughter, her self and the Friday", .daughter = true, .self = true, .noParty = true, .named = Gap::DAUGHTER },
        { .road = "closeness, her self and the Friday", .kuni = true, .self = true, .noParty = true, .named = Gap::KUNI },
        { .road = "all four", .daughter = true, .kuni = true, .self = true, .noParty = true, .named = Gap::DAUGHTER },
    });
    for (const auto& s : roads) {
        // one point off each of the three, and no Friday with her
        const auto L = ledger(T::pawKuni - s.kuni, T::pawDaughterMax + s.daughter, T::pawSelf - s.self);
        const auto& ch7 = s.noParty ? withoutHer : withHer;
        EXPECT_TRUE(morning::pawShortOf(L, ch7) == s.named) << s.road << ": the first lack is named";
        expectShortOf(s.named, see(L, ch7), s.road);
    }
}

/// 💀 has one cause: her own choice in chapter 6. The crisis is the only place she dies (owner, 2026-12-14): her self at
/// the floor is a faded Kuni on the road to a living ending, never 💀. DELta is its own ending, reached from her choice
/// «забить».
TEST(Endings, KuniDiesOnlyInTheCrisis) {
    story::crisis::crisis::Result instrument;
    instrument.outcome = story::crisis::crisis::Outcome::INSTRUMENT;
    EXPECT_TRUE(story::skullAfter6(instrument));
    EXPECT_FALSE(story::skullAfter6(story::crisis::crisis::Result {}));
    EXPECT_TRUE(routeWalk("route_skull_fix").endings.contains(key(story::EndingId::SKULL)));
    EXPECT_FALSE(routeWalk("route_faded").endings.contains(key(story::EndingId::SKULL))) << "her self at the floor killed her after the crisis";
    const auto& r = routeWalk("route_delta");
    EXPECT_TRUE(r.endings.contains(key(story::EndingId::DELTA))) << "route_delta";
}

/// The source says the same (Endings.KuniDiesOnlyInTheCrisis walks the self at the floor only): `KuniDied` is applied in
/// the crisis folder alone. The two ending files only preset it for their sandboxes.
TEST(Endings, KuniDiedIsAppliedInTheCrisisOnly) {
    namespace fs = std::filesystem;
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "src") && root != root.root_path()) root = root.parent_path();
    int applied = 0;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story")) {
        if (e.path().extension() != ".cpp") continue;
        const auto path = e.path().generic_string();
        const bool preset = path.ends_with("99_endings/skull/EpilogueSkull.cpp") || path.ends_with("99_endings/jump_nika/EpilogueJumpNika.cpp");
        std::ifstream f(e.path());
        for (std::string l; std::getline(f, l);) {
            if (l.find_first_not_of(" \t") != std::string::npos && l.substr(l.find_first_not_of(" \t")).starts_with("//")) continue;   // a comment quoting the call
            if (l.find("KuniDied {") == std::string::npos) continue;   // the event (KN_ON) and its comments are not applications
            ++applied;
            EXPECT_TRUE(path.find("/04_crisis/") != std::string::npos || preset)
                << path << ": KuniDied applied outside the crisis: she dies only there (owner, 2026-12-14)";
        }
    }
    EXPECT_GT(applied, 0);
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

/// A card is one for every road to its ending, and the Friday of chapter 7 (Friday.cpp) is the player's on the way to an
/// ending after it: a summary that names the party tells a player what he did not do (the owner, 2026-12-12: 🐾 «он идёт
/// на тусич с Куни» after he stayed home with her, 🍼 «идёт на тусич один» after he went with her). The roads are read off
/// resolveEnding itself: an ending that more than one Friday leads to has no party in its summary. Since 🐾 is bought by
/// the Friday with her as well (the author, 2026-12-12) it is one road, and its card names the party again.
TEST(Endings, CardsDoNotTellOneRoadsParty) {
    namespace morning = story::finale_act::morning;
    namespace friday = story::finale_act::friday;
    namespace move = story::beforeparty::not_two_days;
    using Ch7 = story::beforeparty::invitation::Result;
    using T = story::Thresholds;
    const std::vector<std::pair<AString, Ch7>> fridays = {
        { "с Куни", Ch7 { .friday = friday::FridayWithKuni {} } },
        { "с Ярой", Ch7 { .friday = friday::FridayYara {} } },
        { "один", Ch7 { .friday = friday::FridayAlone {} } },
        { "«не приду»", Ch7 { .friday = friday::FridaySkip {} } },
    };
    const auto ledger = [](int kuni, int daughter, int self) {
        story::Ledger L;
        L.bonds = { .papikBondToKuni = kuni, .papikPerceivesKuniAsDaughter = daughter, .kunisCharacterDevelopment = self };
        return L;
    };
    // 🐾 at its thresholds, and each key one point short (→ 🍼 on the daughter road, «Издалека» otherwise)
    const std::vector ledgers = {
        ledger(T::pawKuni, T::pawDaughterMax, T::pawSelf),
        ledger(T::pawKuni - 1, T::pawDaughterMax, T::pawSelf),
        ledger(T::pawKuni, T::pawDaughterMax + 1, T::pawSelf),
        ledger(T::pawKuni, T::pawDaughterMax, T::pawSelf - 1),
    };
    const std::vector<morning::Final> finals = { morning::FinalSee {}, morning::FinalWake {}, morning::FinalMiracle {} };
    std::map<story::EndingId, std::set<AString>> fridaysTo;
    for (const auto& [with, ch7] : fridays) {
        for (const bool ticket : { false, true }) {
            for (const bool night : { false, true }) {
                if (ticket && ch7.skippedParty()) continue;   // «не приду» is not offered after the ticket (Friday.cpp)
                if (night && !std::holds_alternative<friday::FridayYara>(*ch7.friday)) continue;   // her night follows her party
                Ch7 road = ch7;
                road.move = ticket ? move::Move::TICKET : move::Move::NOT_OFFERED;
                road.yaraHome = night;
                for (const auto& L : ledgers) {
                    for (const auto& final : finals) {
                        const auto ending = morning::resolveEnding(L, road, final);
                        fridaysTo[std::visit([](const auto& e) { return std::decay_t<decltype(e)>::id; }, ending)].insert(with);
                    }
                }
            }
        }
    }
    // the roads as the story has them, so the checks below are not empty ones: 🐾 by the Friday with her alone, «Издалека»
    // and 🍼 by all four, 🪂 Ника by three («не приду» is not offered after the ticket), 🪂 Яра by her own
    EXPECT_EQ(fridaysTo[story::EndingId::PAW].size(), 1u);
    EXPECT_TRUE(fridaysTo[story::EndingId::PAW].contains("с Куни")) << "🐾 is the Friday he took her to";
    EXPECT_EQ(fridaysTo[story::EndingId::FAR].size(), fridays.size());
    EXPECT_EQ(fridaysTo[story::EndingId::BABY].size(), fridays.size());
    EXPECT_EQ(fridaysTo[story::EndingId::JUMP_NIKA].size(), 3u);
    EXPECT_EQ(fridaysTo[story::EndingId::JUMP_YARA].size(), 1u);
    const auto namesTheParty = [](const kn::EndingCard& card) {
        return std::ranges::any_of(std::to_array<AStringView>({ "тусич", "Тусич", "вечеринк", "Вечеринк" }),
                                   [&](AStringView word) { return AString(card.summary).contains(word); });
    };
    const auto cardOf = [](story::EndingId id) { return *std::ranges::find_if(story::ENDINGS, [&](const kn::EndingCard& c) { return kn::endingKey(c.ending) == key(id); }); };
    EXPECT_TRUE(namesTheParty(cardOf(story::EndingId::JUMP_YARA))) << "the words are seen where they may stand";
    // one road, hers: the card of 🐾 may tell the party again; the two roads of every Friday keep quiet about it
    EXPECT_TRUE(namesTheParty(cardOf(story::EndingId::PAW))) << "«" << key(story::EndingId::PAW) << "» is the Friday with her, and its card does not say so";
    for (const auto id : { story::EndingId::BABY, story::EndingId::FAR }) {
        EXPECT_FALSE(namesTheParty(cardOf(id))) << "«" << key(id) << "» is reached by every Friday, and its card says: " << AString(cardOf(id).summary);
    }
    for (const auto& card : story::ENDINGS) {
        const auto id = std::ranges::find_if(ALL, [&](story::EndingId i) { return key(i) == kn::endingKey(card.ending); });
        if (id == ALL.end() || fridaysTo[*id].size() < 2) continue;   // before the Friday (💀, 💸, the pseudo-endings), or one party, as 🪂 Яра's and 🐾's
        EXPECT_FALSE(namesTheParty(card)) << "«" << card.ending.title << "» is reached by more than one Friday, and its card says: " << AString(card.summary);
    }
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
