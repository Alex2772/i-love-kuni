// Time passes on the phone too: a narration box that says time went by («Через минуту опять.») over a phone screen
// needs a later clock on that screen than the earlier phones of its scene. Reader review w3a
// (reports/reader-review/full-w3-A.md, item 7): ch1/Pubert «Через минуту опять» stood over the same 05:12 as before.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "SharedWalk.h"

#include <algorithm>
#include <array>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <tuple>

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
