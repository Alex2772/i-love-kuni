// 🚫 «БАН» (common/NameHim.cpp, 05_beforeparty/01_invitation/PseudoEndings.cpp pseudoBan): she writes ■■■■ into his notes at night, invisible.
// Reader wave w6-C (both readers): the run of «хи. ещё?» was a dressed Kuni in a bright daytime corridor and a blank phone,
// the same frame twice, nobody saw what she wrote, and the ban page showed her dressed in the library with «всё. бан.» in
// his voice while he slept.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>
#include <story/common/Scenes.h>
#include "story/02_world/03_interlude3/Images.h"

namespace {

kn::Scene<> lastWrites() {
    story::Ledger L;
    L.name.count = story::Thresholds::banNameCount - 3;
    kn::page();
    kn::panel({ .rect = { 0, 0, 1, 1 }, .bg = story::img::interlude3::phone_air });
    co_await story::nameInHisNotes(L);
}

bool namesOnScreen(const kn::Panel& p) {
    if (!p.screen) return false;
    for (const auto& l : p.screen->lines) {
        if (l.contains("■■■■")) return true;
    }
    for (const auto& n : p.screen->notifications) {
        if (n.text.contains("заблокированы")) return true;
    }
    return false;
}

}   // namespace

// Every page of the run is his floating phone (she is invisible: no picture of her), and its screen shows what she wrote.
TEST(NameHim, EveryWriteShowsHisPhoneWithWhatSheWrote) {
    kn::ExploreCheck check = [](const kn::Director& d) -> AString {
        const auto& panels = d.page().panels;
        if (panels.empty() || panels.front().bubbles.empty()) return {};
        const auto& first = panels.front().bubbles.front().text;
        const bool hers = first.contains("хи. ещё?") || first.contains("ещё одно") || first.contains("Тринадцатый");
        if (!hers) return {};
        for (const auto& p : panels) {
            if (p.bg != "02_world/03_interlude3/phone_air") return "«" + first + "» on " + p.bg + ": she is invisible, the frame is his floating phone";
            if (!namesOnScreen(p)) return "«" + first + "»: the phone does not show what she wrote";
        }
        return {};
    };
    auto r = kn::exploreCoverage([] { return lastWrites(); }, check);
    for (const auto& e : r.errors) ADD_FAILURE() << e;
}

// He sleeps: the block is his rule, not his voice.
TEST(NameHim, HeDoesNotSpeakWhileHeSleeps) {
    kn::ExploreCheck check = [](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) {
                if (b.speaker == "papik") return "«" + b.text + "»: he is asleep in this scene";
            }
        }
        return {};
    };
    auto r = kn::exploreCoverage([] { return lastWrites(); }, check);
    for (const auto& e : r.errors) ADD_FAILURE() << e;
}

// «Тринадцатый» is the counter of every ■■■■, aloud ones too: the note on the screen holds fewer lines, and the box said
// «Тринадцатый раз» over twelve of them (reader wave w7-C, both readers counted the lines).
TEST(NameHim, TheBanCountSaysItCountsTheAloudOnesToo) {
    kn::ExploreCheck check = [](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) {
                if (b.text.contains("Тринадцат") && !b.text.contains("вслух") && !b.text.contains("за всё время")) return "«" + b.text + "»: the count reads as the lines of the note";
            }
        }
        return {};
    };
    auto r = kn::exploreCoverage([] { return lastWrites(); }, check);
    for (const auto& e : r.errors) ADD_FAILURE() << e;
}
