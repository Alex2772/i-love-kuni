// Chapter 6 «Мастерская» opens with a choice (02_world/02_workshop/Morning.cpp, author 2026-11-23): go to the airbrush circle or stay
// home. Staying home takes the airbrush out of the story entirely: no workshop, no paint shop, no Irina's car, no ch7
// hood or Yara night, Yara never appears again and her ending is locked. Irina stays a person on the phone.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>

#include "SharedWalk.h"

#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string_view>

namespace {

/// The options of the morning choice (Choice::text, without quotes, as the reader sees them).
constexpr std::string_view STAY = "«да нее, дома остаёмся»";
constexpr std::string_view GO = "«да, собираемся, выходим»";
/// «да, собираемся, выходим», and then «…а, ну его» at the front door (the clicker «лень», ch4Door): home after all.
constexpr std::string_view GAVE_UP = "Кликер: сдался";

/// The scenes of the airbrush set: a panel made in one of them is the workshop line (Panel::origin).
/// Panel::origin is the path under story/src/story (the act tree); the old `/ch4/…` names matched nothing after the move.
constexpr std::array AIRBRUSH_SCENES = {
    "/02_world/02_workshop/Workshop.cpp:", "/02_world/02_workshop/Yara.cpp:",        "/02_world/02_workshop/Bumps.cpp:",
    "/02_world/04_care/YaraShop.cpp:",     "/02_world/05_second_week/IrinaCar.cpp:", "/02_world/05_second_week/Workshop.cpp:",
    "/05_beforeparty/02_irina/",           "/05_beforeparty/03_yara_garage/",        "/05_beforeparty/07_gym/",
    "/05_beforeparty/08_hood/GymThursday.cpp:", "/06_finale/01_friday/PartyYara.cpp:", "/06_finale/01_friday/YaraNight.cpp:",
    "/99_endings/jump_yara/",
};

/// Her name in any case (not «ярко», «ярость»).
bool namesYara(const AString& text) {
    for (const char* form : { "Яра", "Яру", "Яре", "Ярой", "Яры" }) {
        if (text.contains(form)) return true;
    }
    return false;
}

struct Seen {
    size_t stayWalks = 0;
    size_t goWalks = 0;
    size_t gaveUpWalks = 0;   // of the stayWalks: said «выходим», then gave up at the door
};

/// Which road the current walk took: read once per page from the choices made before it (PageRecord::start).
struct Road {
    size_t page = 0;
    bool stay = false;
    bool go = false;
    bool lazinessDone = false;   // the first clicker after «выходим» is «лень»; later ones (ch7 «переезд») are not the door

    void update(const kn::Director& d, Seen& seen) {
        const auto& pages = d.pages();
        if (pages.size() == page) return;
        if (pages.size() < page) *this = {};   // a new path
        page = pages.size();
        if (pages.empty() || stay) return;
        for (const auto& c : pages.back().start.choices) {
            if (c.text == STAY.data()) {
                stay = true;
                ++seen.stayWalks;
            }
            if (c.text == GO.data() && !go) {
                go = true;
                ++seen.goWalks;
            }
            if (go && !lazinessDone && c.text.starts_with("Кликер: ") && c.text != GAVE_UP.data()) lazinessDone = true;
            if (go && !lazinessDone && c.text == GAVE_UP.data()) {
                // «лень» won at the door: the road home, the first clicker after the morning choice is this one
                go = false;
                stay = true;
                --seen.goWalks;
                ++seen.stayWalks;
                ++seen.gaveUpWalks;
                return;
            }
        }
    }
};

auto seen = std::make_shared<Seen>();

kn::ExploreCheck airbrushGone() {
    return [road = Road {}](const kn::Director& d) mutable -> AString {
        road.update(d, *seen);
        if (!road.stay) return {};
        for (const auto& p : d.page().panels) {
            for (const auto* scene : AIRBRUSH_SCENES) {
                if (p.origin.contains(scene)) return "he stayed home in ch5, yet " + p.origin + " is on the page";
            }
            for (const auto& b : p.bubbles) {
                if (b.speaker == "yara") return "he stayed home in ch5, yet Yara speaks: «" + b.text + "» (" + b.origin + ")";
                if (namesYara(b.text)) return "he stayed home in ch5, yet Yara is named: «" + b.text + "» (" + b.origin + ")";
            }
            if (p.screen) {
                for (const auto& n : p.screen->notifications) {
                    if (n.from == "Яра" || namesYara(n.text)) return "he stayed home in ch5, yet Yara writes: «" + n.text + "»";
                }
            }
        }
        return {};
    };
}

/// «соц. неловкость» (02_world/02_workshop/Yara.cpp) lost or never fought: he does not drive to the paint shop with Yara (02_world/04_care/YaraShop.cpp).
/// A road that reaches it has won both clickers, «лень» and «соц. неловкость».
kn::ExploreCheck shopNeedsAwkwardnessBeaten() {
    return [](const kn::Director& d) -> AString {
        if (d.pages().empty()) return {};
        for (const auto& p : d.page().panels) {
            if (!p.origin.contains("/02_world/04_care/YaraShop.cpp:")) continue;
            size_t wins = 0;
            for (const auto& c : d.pages().back().start.choices) wins += c.text == "Кликер: победа";
            if (wins < 2) return "«соц. неловкость» was not beaten, yet he is at the paint shop with Yara: " + p.origin;
        }
        return {};
    };
}

const size_t SHOP = walk::add("Airbrush.ShopNeedsAwkwardnessBeaten", shopNeedsAwkwardnessBeaten, walk::startOnly);

const size_t AIRBRUSH = walk::add("Airbrush.StayingHomeTakesTheWorkshopOut", airbrushGone, walk::startOnly);

}   // namespace

/// story::start() in coverage mode: on every path that answered «да нее, дома остаёмся» no airbrush scene is reached,
/// Yara neither speaks nor is named, and her ending (EpilogueJumpYara) never comes. Both roads are walked.
TEST(Airbrush, StayingHomeTakesTheWorkshopOut) {
    const auto& r = walk::reports(AIRBRUSH).front().second;
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    EXPECT_GT(seen->stayWalks, 0u) << "no walk stayed home: the choice in 02_world/02_workshop/Morning.cpp is gone";
    EXPECT_GT(seen->goWalks, 0u) << "no walk went to the workshop";
    EXPECT_GT(seen->gaveUpWalks, 0u) << "no walk gave up to «лень» at the door (ch4Door)";
}

namespace { std::string sourceOf(const std::string& scene); }

/// The walk above only samples roads, so the gate itself is pinned too: the shop call is guarded by the moment.
TEST(Airbrush, ShopCallIsGuardedByTheMoment) {
    const auto text = sourceOf("02_world/04_care/Chapter5.cpp");
    const auto call = text.find("co_await ch5YaraShop(L)");
    ASSERT_NE(call, std::string::npos);
    const auto line = text.rfind('\n', call);
    EXPECT_NE(text.find("Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA", line), std::string::npos);
    EXPECT_LT(text.find("Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA", line), call) << "ch5YaraShop must be guarded by PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA";
}

/// No paint shop with Yara unless «соц. неловкость» was beaten.
TEST(Airbrush, ShopNeedsAwkwardnessBeaten) {
    for (const auto& e : walk::reports(SHOP).front().second.errors) ADD_FAILURE() << e;
}

namespace {

std::string sourceOf(const std::string& scene) {
    for (std::filesystem::path p = std::filesystem::current_path();; p = p.parent_path()) {
        const auto file = p / "story" / "src" / "story" / scene;
        if (std::filesystem::exists(file)) {
            std::ifstream f(file);
            return { std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>() };
        }
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << scene << " not found above " << std::filesystem::current_path();
    return {};
}

}   // namespace

/// Before the morning choice of chapter 4 the reader learns twice that he airbrushes (author 2026-11-22: «до гл. 4 добавить 2+
/// намёка»): Irina's «капот сам себя не покрасит» (01_meeting/05_chats/Later.cpp), the hood on her photo and «не могу заставить себя пойти на
/// аэрографию» (01_meeting/03_list/Sister.cpp), the plan «завтра на аэрографию» (02_world/01_wedding/Sister.cpp).
TEST(Airbrush, HintsComeBeforeTheMorningChoice) {
    size_t hints = 0;
    for (const char* scene : { "01_meeting/05_chats/Later.cpp", "01_meeting/03_list/Sister.cpp", "02_world/01_wedding/Sister.cpp" }) {
        const auto text = sourceOf(scene);
        if (text.find("капот") != std::string::npos || text.find("аэрографи") != std::string::npos) ++hints;
    }
    EXPECT_GE(hints, 2u);
}
