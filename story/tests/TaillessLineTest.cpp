// A spoken line has a tail to the one who says it. The engine aims a tail only at a head marked in the art
// (data/img/<id>.json anchors, a layer with `as`) inside the crop, or at a hand-chosen `tailAt`; otherwise the balloon
// has no tail at all, and the reader gives it to the nearest face or to whoever spoke last. Reader wave 3
// (reports/reader-review/full-w3-H.md #3, #4, #7): Kuni's «будильник меня разбудит» on the hands-only m_palms read as his
// (ch7/Final), Nika's «просто приезжай» on the laptop with no marked head (ch7/Nika), and his «„правильно понял“» over his
// own eyes on phone_hand_home, whose face was drawn but never marked: FaceZoneTest and TailOwnerTest see only marked
// heads, so a face the json does not know is invisible to them too. The fix: mark the head the art has (docs/art
// anchors), give the line a `tailAt` to its speaker (off the frame: to the edge he is behind), or `.noTail` on purpose.
//
// Story.SpokenLineHasATail fails on an offender not in story/tests/tailless_line_debt.txt (counted per file, so moving
// lines does not break it). A listed one that is fixed is printed, not failed: delete its line.
// KN_TAILLESS_DEBT=<file> writes the current list in the debt format.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>

#include "SharedWalk.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>

namespace {

namespace fs = std::filesystem;

/// "…/story/src/story/01_meeting/01_rain/Bell.cpp:30" -> "01_meeting/01_rain/Bell.cpp:30"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

std::string fileOf(const std::string& where) { return where.substr(0, where.rfind(':')); }

struct TaillessCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::map<std::string, std::string> found;   // origin -> what
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    /// Is the speaker's head inside the crop of the panel (the engine aims the tail only at such a head)?
    bool headInFrame(const kn::Panel& p, const AString& who) const {
        for (const auto& l : p.layers) {
            if (l.as == who) return true;
        }
        const auto art = state->art(kn::ImageCache::key(p.bg, p.tone));
        if (!art || !art->layout) return true;   // no hints at all: not this test's business
        const auto& anchors = art->layout->anchors;
        const auto own = anchors.find(who);
        if (own == anchors.end()) return false;
        const auto box = kn::layout::panelBox({ kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT }, p);
        const auto at = kn::layout::coverFit({}, box.size, art->size, p.focus, p.zoom).map(own->second);
        return at.x >= 0 && at.y >= 0 && at.x <= box.size.x && at.y <= box.size.y;
    }

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            if (p.vn || p.bg.empty()) continue;
            for (const auto& b : p.bubbles) {
                if (b.kind != kn::BubbleKind::SPEECH && b.kind != kn::BubbleKind::WHISPER) continue;
                if (b.speaker.empty() || b.noTail || b.tailAt || !b.target.empty()) continue;
                if (headInFrame(p, b.speaker)) continue;
                const auto where = shortOrigin(b.origin);
                if (where.starts_with("debug") || where.starts_with("/")) continue;   // the bubble test bench
                state->found.emplace(where, "«" + b.text.toStdString() + "» of " + b.speaker.toStdString() + " on " +
                                                p.bg.toStdString() + ": no head of " + b.speaker.toStdString() +
                                                " in the crop, no tailAt");
            }
        }
        return {};
    }
};

const TaillessCheck& check() {
    static const TaillessCheck c;
    return c;
}

const size_t CHECK = walk::add("Story.SpokenLineHasATail", [] { return kn::ExploreCheck(check()); });

/// file -> how many are listed
std::map<std::string, size_t> debt() {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::map<std::string, size_t> r;
    std::ifstream f(root / "story" / "tests" / "tailless_line_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') ++r[fileOf(l)];
    }
    return r;
}

}   // namespace

/**
 * A SPEECH or WHISPER line points its tail at its speaker (docs/STORY_API.md «Порядок баблов: читаемость кадра»): his
 * head marked in the art and in the crop, or a `tailAt`.
 */
TEST(Story, SpokenLineHasATail) {
    walk::reports(CHECK);
    const auto& found = check().state->found;
    if (const char* path = std::getenv("KN_TAILLESS_DEBT")) {
        std::ofstream f(path);
        f << "# Spoken lines without a tail (story/tests/TaillessLineTest.cpp). Mark the head, give a tailAt, delete the "
             "line. Format: file:line. Counted per file.\n";
        for (const auto& [where, what] : found) f << where << "\n";
    }
    std::map<std::string, std::vector<std::pair<std::string, std::string>>> now;
    for (const auto& [where, what] : found) now[fileOf(where)].emplace_back(where, what);
    const auto listed = debt();
    for (const auto& [file, list] : now) {
        const size_t allowed = listed.count(file) ? listed.at(file) : 0;
        if (list.size() <= allowed) continue;
        for (const auto& [where, what] : list) {
            ADD_FAILURE() << where << ": " << what << " (" << allowed << " allowed in story/tests/tailless_line_debt.txt)";
        }
    }
    for (const auto& [file, n] : listed) {
        const size_t have = now.count(file) ? now.at(file).size() : 0;
        if (have < n) std::cout << "[tailless_line_debt] " << file << ": " << have << " now, " << n << " listed: delete "
                                << (n - have) << " line(s)\n";
    }
}
