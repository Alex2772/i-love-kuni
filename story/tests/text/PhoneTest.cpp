// The clock on a phone: on a drawn phone it agrees with the light of its picture (docs/art), and on the screens it goes
// forward when the text says time passed. One section per check.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "infra/ArtDocs.h"
#include "infra/SharedWalk.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

// ==== section: PhoneClockTest ====
// The clock on a drawn phone agrees with the light of the picture it is drawn on (w3 H#10: «08:40» on the phone over the
// night frame of the page before). A `screens::invitation::phone("HH:MM", …)` belongs to the last panel picture above it; when that
// picture has `- time:` in docs/art, a clock between 06:00 and 17:59 needs a light one (morning/day), a clock between
// 21:00 and 04:59 a dark one (evening/night). The twilight hours in between may be either. Reads the sources as text,
// so every branch is covered.
namespace phone_clock {

namespace {

namespace fs = std::filesystem;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs" / "art") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "docs/art and story/src not found above " << fs::current_path();
    return {};
}

std::vector<std::string> linesOf(const fs::path& p) {
    std::ifstream f(p);
    std::vector<std::string> r;
    for (std::string l; std::getline(f, l);) r.push_back(l);
    return r;
}

/// "jump_nika::e_empty_wallet" -> "night", from `### e_empty_wallet` + `- time: night` in docs/art/99_endings/jump_nika.md (`none` is left out).
std::map<std::string, std::string> timesOfArt(const fs::path& root) {
    std::map<std::string, std::string> r;
    for (const auto& md : artdocs::docs(root)) {
        std::string id;
        for (const auto& l : linesOf(md)) {
            if (l.rfind("### ", 0) == 0) {
                id = artdocs::slugOf(artdocs::folderOf(root, md)) + "::" + l.substr(4);
            } else if (!id.empty() && l.rfind("- time:", 0) == 0) {
                std::istringstream ss(l.substr(7));
                std::string time;
                ss >> time;
                if (time != "none") r[id] = time;   // `none`: no light cue to agree with
            }
        }
    }
    return r;
}

/// Known before the test, outside the epilogues: the night `phone_hand` frame under a day clock in the ch7 scenes. `file time`;
/// remove a line when its scene is fixed (a fixed line left here fails too).
const std::set<std::string> DEBT = {
};

enum class Light { LIGHT, DARK, EITHER };

constexpr Light lightOf(int hour) {
    // the book runs in October: by 17 the Moscow sky is going pink and it is dark at 18 (the walk at 17:40, r10)
    if (hour >= 6 && hour < 17) return Light::LIGHT;
    if (hour >= 21 || hour < 5) return Light::DARK;
    return Light::EITHER;
}

}   // namespace

TEST(PhoneClock, MatchesTheLightOfItsPicture) {
    const auto root = repoRoot();
    const auto times = timesOfArt(root);
    const std::regex panel(R"(panel\(.*img::(\w+)::(\w+))");
    const std::regex phone(R"(phone\("(\d\d):(\d\d)\")");
    std::set<std::string> debtSeen;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        std::string picture;
        for (size_t i = 0; i < lines.size(); ++i) {
            std::smatch m;
            if (std::regex_search(lines[i], m, panel)) picture = m[1].str() + "::" + m[2].str();
            if (!std::regex_search(lines[i], m, phone)) continue;
            const auto t = times.find(picture);
            if (t == times.end()) continue;
            const auto want = lightOf(std::stoi(m[1].str()));
            const bool dark = t->second == "evening" || t->second == "night";
            if (want == Light::EITHER || (want == Light::DARK) == dark) continue;
            const auto key = e.path().filename().string() + " " + m[1].str() + ":" + m[2].str();
            if (DEBT.contains(key)) {
                debtSeen.insert(key);
                continue;
            }
            EXPECT_EQ(want == Light::DARK, dark) << e.path().string() << ":" << i + 1 << ": the phone says " << m[1] << ":" << m[2]
                                                 << ", but «" << picture << "» is drawn " << t->second << " (docs/art `- time:`)";
        }
    }
    for (const auto& d : DEBT) {
        EXPECT_TRUE(debtSeen.contains(d)) << d << ": fixed, remove it from DEBT";
    }
}

}   // namespace phone_clock

// ==== section: PhoneTimeTest ====
// Time passes on the phone too: a narration box that says time went by («Через минуту опять.») over a phone screen
// needs a later clock on that screen than the earlier phones of its scene. Reader review w3a
// (reports/reader-review/full-w3-A.md, item 7): ch1/Pubert «Через минуту опять» stood over the same 05:12 as before.
namespace phone_time {

namespace {

constexpr std::array LATER = { "через минуту", "Через минуту", "минуту спустя", "Минуту спустя", "через час", "Через час" };

struct Phone {
    std::string file;   // "01_meeting/02_interlude1/Pubert.cpp"
    int line = 0;
    std::string time;   // the lock-screen clock (Screen::title)
    bool later = false;    // a box on its panel says the time went by
    auto operator<=>(const Phone&) const = default;
};

/// "…/story/src/story/01_meeting/02_interlude1/Pubert.cpp:24" -> { "01_meeting/02_interlude1/Pubert.cpp", 24 }
std::pair<std::string, int> where(std::string s) {
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    const auto colon = s.rfind(':');
    if (colon == std::string::npos) return { s, 0 };
    return { s.substr(0, colon), std::atoi(s.c_str() + colon + 1) };
}

bool saysLater(const kn::Panel& p) {
    return std::ranges::any_of(p.bubbles, [](const kn::Bubble& b) {
        if (b.kind != kn::BubbleKind::NARRATION) return false;
        const auto text = b.text.toStdString();
        return std::ranges::any_of(LATER, [&](const char* w) { return text.find(w) != std::string::npos; });
    });
}

struct Phones {
    std::shared_ptr<std::set<Phone>> seen = std::make_shared<std::set<Phone>>();

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (!p.screen || p.screen->kind != kn::ScreenKind::PHONE || p.screen->title.empty()) continue;
            auto [file, line] = where(p.screenOrigin.toStdString());
            seen->insert({ .file = std::move(file), .line = line, .time = p.screen->title.toStdString(), .later = saysLater(p) });
        }
        return {};
    }
};

Phones& phones() {
    static Phones p;
    return p;
}

}   // namespace

const size_t PHONE_TIME = walk::add("Story.TimePassesOnThePhone", [] { return kn::ExploreCheck(phones()); });

TEST(Story, TimePassesOnThePhone) {
    walk::reports(PHONE_TIME);
    const auto& seen = *phones().seen;
    for (const auto& later : seen) {
        if (!later.later) continue;
        const bool stood = std::ranges::any_of(seen, [&](const Phone& before) {
            return !before.later && before.file == later.file && before.line < later.line && before.time == later.time;
        });
        if (stood) {
            ADD_FAILURE() << later.file << ":" << later.line << ": the text says time went by, the phone still shows " << later.time
                          << " as on an earlier screen of the scene";
        }
    }
}

}   // namespace phone_time
