// «Пропуск» (GameWindow::startSkip) passes only the clicks this machine has shown (Persist::seen, seenKey()), so a click
// read once must have the same key every time it comes again: on a second playthrough, and after «Продолжить» or a
// chapter save, which replay the story to a position (Director::start with `resume`). A key that depends on how the
// click was reached stops the skip on text the player has read («пропуск работает только до следующей панели»).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Save.h>
#include <story/Entry.h>

#include <set>

namespace {

struct Click {
    kn::Position position;   // where «Продолжить» would replay to
    uint64_t key;
    AString what;            // the newest text of the page, for the failure message
};

AString describe(const kn::Page& page) {
    if (page.chapterTitle) return "card «" + *page.chapterTitle + "»";
    AString out;
    for (const auto& p : page.panels) {
        out += "[" + p.bg;
        if (!p.bubbles.empty()) out += ": " + p.bubbles.back().text;
        out += "] ";
    }
    return out;
}

/// Reads on from where `d` stands, the first option at every menu, as a player would: every click is a key.
std::vector<Click> readOn(kn::Director& d, kn::StepResult r, size_t maxClicks = std::numeric_limits<size_t>::max()) {
    std::vector<Click> clicks;
    for (size_t guard = 0; guard < 100000 && clicks.size() < maxClicks; ++guard) {
        if (r.wait == kn::Wait::CLICK) {
            clicks.push_back({ .position = d.position(), .key = kn::seenKey(d.page()), .what = describe(d.page()) });
            r = d.advance();
        } else if (r.wait == kn::Wait::CHOICE) {
            r = d.choose(0);
        } else {
            return clicks;
        }
    }
    return clicks;
}

std::set<uint64_t> keysOf(const std::vector<Click>& clicks) {
    std::set<uint64_t> keys;
    for (const auto& c : clicks) keys.insert(c.key);
    return keys;
}

}   // namespace

/// The whole story read twice: the second reading is all seen, the skip would pass it to the end.
TEST(Skip, SecondReadingIsSeen) {
    kn::Director first;
    const auto read = readOn(first, first.start(&story::start));
    ASSERT_GT(read.size(), 500u) << "the walk ended early";
    const auto seen = keysOf(read);

    kn::Director second;
    const auto again = readOn(second, second.start(&story::start));
    ASSERT_EQ(again.size(), read.size());
    for (size_t i = 0; i < again.size(); ++i) {
        ASSERT_TRUE(seen.contains(again[i].key)) << "click " << i << " is not seen on the second reading: " << again[i].what;
    }
}

/// «Продолжить», a chapter save and a page of the history replay to a position: the clicks after it have the keys they
/// had when they were read straight through.
TEST(Skip, ResumedReadingIsSeen) {
    kn::Director first;
    const auto read = readOn(first, first.start(&story::start));
    const auto seen = keysOf(read);

    std::vector<kn::Position> starts;
    for (const auto& page : first.pages()) {
        if (page.chapterCard) starts.push_back(page.start);   // «Главы»
    }
    for (size_t i = 0; i < read.size(); i += 97) starts.push_back(read[i].position);   // «Продолжить», mid-page too
    ASSERT_GT(starts.size(), 10u);

    for (const auto& at : starts) {
        kn::Director d;
        const auto clicks = readOn(d, d.start(&story::start, &at), 60);
        ASSERT_FALSE(d.replayDiverged());
        for (const auto& c : clicks) {
            ASSERT_TRUE(seen.contains(c.key)) << "resumed at click " << at.steps << ": click " << c.position.steps
                                              << " is not seen: " << c.what;
        }
    }
}
