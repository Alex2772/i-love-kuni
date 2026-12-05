// One frame is not the panel of page after page: the reader takes it for a picture stuck on screen. Reader waves w3 G
// #13 and w4 (QA.md «Волны w3/w4» №4): ch7 «Чаты» put every chat on the same «у камина с телефоном» frame
// (05_beforeparty/01_invitation/phone_hand_home at one crop), on four pages in a row. A panel whose frame (picture and crop, see Frame) was also
// on the previous page AND the page before that is an offender: a frame repeated on two pages is a callback, on three it
// is a stuck frame. Checked on every page of every branch, in reading order; a VN screen, a chapter card and a minigame page
// break the run.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "SharedWalk.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;

/// How many pages in a row may show one frame.
constexpr size_t MAX_RUN = 2;

/// One frame as the reader sees it: the picture and its crop. Another crop of the same picture (a face close-up out of
/// the wide shot) is another frame, as in any manga; the `_pink` twin of a picture (Moment::KUNI_KEPT_PINK_HAIR) is the same one.
struct Frame {
    AString art;
    kn::Point focus;
    float zoom = 1.f;
    AString origin;   // where the panel is made: the message names the earlier pages of the run

    static Frame of(const kn::Panel& p) {
        AString art = p.bg;
        if (art.endsWith("_pink")) art = art.substr(0, art.length() - 5);
        return { .art = std::move(art), .focus = p.focus, .zoom = p.zoom, .origin = p.origin };
    }

    [[nodiscard]] bool sameAs(const Frame& o) const {
        constexpr float NEAR = 0.12f;   // of the picture: the crop is all but the same
        constexpr float ZOOM = 1.35f;   // a close-up starts here
        return art == o.art && std::abs(focus.x - o.focus.x) < NEAR && std::abs(focus.y - o.focus.y) < NEAR &&
               std::max(zoom, o.zoom) / std::min(zoom, o.zoom) < ZOOM;
    }
};

struct RepeatedFrameCheck {
    struct State {
        std::vector<std::vector<Frame>> pages;   // the frames of every page of the current path so far, by page index
        std::set<std::string> found;             // "06_finale/02_her_chats/Chats.cpp:42": panel() call sites of the offenders
        std::map<std::string, AString> what;     // the offender's picture, for the message
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    AString operator()(const kn::Director& d) const {
        const auto& page = d.page();
        const size_t at = d.pages().size();   // grows by one with every page: a fresh walk starts at 1 again
        if (at == 0) return {};
        auto& pages = state->pages;
        pages.resize(at);   // a new path forgets the pages after this one
        auto& frames = pages[at - 1];
        frames.clear();
        if (page.isVn() || page.chapterTitle || page.minigame) return {};   // not a manga page: the run breaks
        for (const auto& p : page.panels) {
            // a frame the author checked by eye (Panel::checkedByAuthor) neither repeats nor makes a run
            if (!p.bg.empty() && !p.checkedByAuthor()) frames.push_back(Frame::of(p));
        }
        if (at < MAX_RUN + 1) return {};
        for (const auto& p : page.panels) {
            if (p.bg.empty() || p.checkedByAuthor()) continue;
            const auto frame = Frame::of(p);
            const auto onPage = [&](size_t i) {
                return std::ranges::any_of(pages[i], [&](const Frame& f) { return f.sameAs(frame); });
            };
            bool stuck = true;
            for (size_t back = 1; back <= MAX_RUN && stuck; ++back) stuck = onPage(at - 1 - back);
            if (!stuck) continue;
            AString before;   // the same frame on the pages before: which scenes made the run
            for (size_t back = MAX_RUN; back >= 1; --back) {
                for (const auto& f : pages[at - 1 - back]) {
                    if (!f.sameAs(frame)) continue;
                    before += " ← " + f.origin.substr(f.origin.find("story/src/story/") == std::string::npos ? 0 : f.origin.find("story/src/story/") + 16);
                    break;
                }
            }
            std::string o = p.origin.toStdString();
            const auto cut = o.find("story/src/story/");
            if (cut == std::string::npos) continue;   // the engine's own test scenes
            o = o.substr(cut + 16);
            state->found.insert(o);
            state->what[o] = frame.art + " (" + before + ")";
        }
        return {};
    }
};

RepeatedFrameCheck& check() {
    static RepeatedFrameCheck c;
    return c;
}

std::map<std::string, std::vector<std::string>> debtOf(const char* name) {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::map<std::string, std::vector<std::string>> r;
    std::ifstream f(root / "story" / "tests" / name);
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') r[l.substr(0, l.rfind(':'))].push_back(l);
    }
    return r;
}

}   // namespace

const size_t REPEATED_FRAME = walk::add("Story.NoFrameIsStuckForThreePages", [] { return kn::ExploreCheck(check()); });

/// Known offenders per FILE in story/tests/repeated_frame_debt.txt (as the other debt lists): a new one fails, so does a
/// fixed one still listed. Fix: another frame of the scene (another angle, a close-up), not a zoom of the same picture.
TEST(Story, NoFrameIsStuckForThreePages) {
    walk::reports(REPEATED_FRAME);
    const auto& s = *check().state;
    const auto debt = debtOf("repeated_frame_debt.txt");
    std::map<std::string, std::vector<std::string>> now;
    for (const auto& o : s.found) now[o.substr(0, o.rfind(':'))].push_back(o);
    for (const auto& [f, list] : now) {
        const size_t allowed = debt.count(f) ? debt.at(f).size() : 0;
        if (list.size() <= allowed) continue;
        for (const auto& o : list) {
            ADD_FAILURE() << o << ": " << s.what.at(o).toStdString() << " is on this page and on the " << MAX_RUN
                          << " pages before it: one frame stuck on screen, draw another angle (" << allowed
                          << " allowed in repeated_frame_debt.txt)";
        }
    }
    for (const auto& [f, list] : debt) {
        const size_t have = now.count(f) ? now.at(f).size() : 0;
        if (have < list.size()) {
            ADD_FAILURE() << f << ": " << have << " offenders, " << list.size() << " listed: delete " << (list.size() - have)
                          << " line(s) from story/tests/repeated_frame_debt.txt";
        }
    }
}
