// A manga page is filled: the panels reach the bottom of the page. A page whose last panel ends at the middle leaves
// a white half (reader reviews: "the bottom half of the page is empty, looks unfinished"). The final state of every
// page of every branch is checked, VN screens and chapter cards are not pages of this kind.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Entry.h>

#include "SharedWalk.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <vector>

namespace {

namespace fs = std::filesystem;

/// Known offenders, one `file:line` per line of story/tests/<name> (the line is for the reader of the list). The story is
/// being brought into line chapter by chapter. Lines of a scene move when it is edited, so only the number of offenders
/// per FILE is compared: a new offender fails the test, and so does a fixed one that is still listed.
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

/// "…/story/src/story/01_meeting/01_rain/Bell.cpp:30" -> "01_meeting/01_rain/Bell.cpp:30"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

/// Reports offenders over the per-file count in the debt list and files that have fewer offenders than listed.
void expectDebt(const std::set<std::string>& found, const std::map<std::string, std::vector<std::string>>& debt,
                const char* file, const std::function<std::string(const std::string&)>& message) {
    std::map<std::string, std::vector<std::string>> now;
    for (const auto& o : found) now[o.substr(0, o.rfind(':'))].push_back(o);
    for (const auto& [f, list] : now) {
        const size_t allowed = debt.count(f) ? debt.at(f).size() : 0;
        if (list.size() > allowed) {
            for (const auto& o : list) ADD_FAILURE() << message(o) << " (" << allowed << " allowed in " << file << ")";
        }
    }
    for (const auto& [f, list] : debt) {
        const size_t have = now.count(f) ? now.at(f).size() : 0;
        if (have < list.size()) ADD_FAILURE() << f << ": " << have << " offenders, " << list.size() << " listed: delete " << (list.size() - have) << " line(s) from story/tests/" << file;
    }
}

/// Panels of the page must cover the page down to this fraction of its height.
constexpr float MIN_BOTTOM = 0.98f;   // 0.95 still read as «пустая белая полоса, недоверстано» (reader review warmth5, inv3 p.50)

struct Seen {
    std::vector<AString> origins;   // panel() call sites in order: identifies the page
    AString firstLine;              // the first text box of the page: two pages that start with the same helper panels
                                    // (01_meeting/03_list/PhoneBed.h) are different pages, not one growing page (reports/reader-review/
                                    // full-w1-B.md: a half-empty inv2 page passed as «the start» of the next scene)
    float bottom = 0;
};

size_t bubbleCount(const kn::Page& page) {
    size_t n = 0;
    for (const auto& p : page.panels) n += p.bubbles.size();
    return n;
}

struct FillCheck {
    std::shared_ptr<std::map<AString, Seen>> pages = std::make_shared<std::map<AString, Seen>>();

    AString operator()(const kn::Director& d) const {
        const auto& page = d.page();
        if (page.isVn() || page.chapterTitle || page.panels.empty()) return {};
        // a page of panels the author checked by eye (a whole-page picture: Panel::checkedByAuthor)
        if (std::ranges::all_of(page.panels, &kn::Panel::checkedByAuthor)) return {};
        Seen s;
        if (bubbleCount(page) > 0 && !d.pages().empty() && !d.pages().back().lines.empty()) {
            s.firstLine = d.pages().back().lines.front().text;
        }
        AString key = s.firstLine + "#";
        for (const auto& p : page.panels) {
            s.origins.push_back(p.origin);
            key += p.origin + ";";
            s.bottom = std::max(s.bottom, p.rect.y + p.rect.h);
        }
        pages->emplace(key, std::move(s));
        return {};
    }
};

/// A state that is the beginning of a longer page (the page grows with every click) is not a finished page.
std::vector<const Seen*> finished(const std::map<AString, Seen>& all) {
    std::vector<const Seen*> r;
    for (const auto& [k, s] : all) {
        bool grows = false;
        for (const auto& [k2, s2] : all) {
            if (&s2 == &s || s2.origins.size() <= s.origins.size()) continue;
            if (!s.firstLine.empty() && s.firstLine != s2.firstLine) continue;
            if (std::equal(s.origins.begin(), s.origins.end(), s2.origins.begin())) { grows = true; break; }
        }
        if (!grows) r.push_back(&s);
    }
    return r;
}

}   // namespace

static FillCheck& fillCheck() {
    static FillCheck check;
    return check;
}

const size_t PAGE_FILL = walk::add("Story.PagesAreFilledToTheBottom", [] { return kn::ExploreCheck(fillCheck()); });

TEST(Story, PagesAreFilledToTheBottom) {
    walk::reports(PAGE_FILL);
    const auto& check = fillCheck();

    std::set<std::string> found;
    std::map<std::string, int> bottoms;
    for (const auto* s : finished(*check.pages)) {
        if (s->bottom >= MIN_BOTTOM) continue;
        // the engine's own test scenes (engine/tests/DirectorTest.cpp) are half pages on purpose, and their absolute path
        // in a debt list only matched one checkout
        if (s->origins.front().find("story/src/story/") == AString::NPOS) continue;
        found.insert(shortOrigin(s->origins.front()));
        bottoms[shortOrigin(s->origins.front())] = int(s->bottom * 100);
    }
    expectDebt(found, debtOf("page_fill_debt.txt"), "page_fill_debt.txt", [&](const std::string& o) {
        return "the page starting at " + o + " ends at " + std::to_string(bottoms[o]) + "% of its height: white at the bottom";
    });
}

/**
 * A panel is on screen only while some wait (a text box click or a choice) comes after it. A panel added after the
 * last text box of its page is replaced by the next page() at once and the reader never sees it (reader review: the
 * phone close-up with the notifications was in the code, but not in the book). Give such a panel a text box after it.
 */
static std::vector<AString>& lostPanels() {
    static std::vector<AString> errors;
    return errors;
}

const size_t LOST_PANELS = walk::add("Story.NoPanelIsLostAtThePageTurn", [] {
    static auto reported = std::make_shared<std::set<AString>>();
    return kn::ExploreCheck([](const kn::Director& d) -> AString {
        for (const auto& o : d.unseenPanels()) {
            if (reported->insert(o).second) lostPanels().push_back(o);
        }
        return {};
    });
});

TEST(Story, NoPanelIsLostAtThePageTurn) {
    walk::reports(LOST_PANELS);
    const auto* errors = &lostPanels();
    std::set<std::string> found;
    for (const auto& o : *errors) found.insert(shortOrigin(o));
    expectDebt(found, debtOf("lost_panels_debt.txt"), "lost_panels_debt.txt", [](const std::string& o) {
        return "the panel at " + o + " is never shown: the page turns right after it";
    });
}

/**
 * A phone held sideways frames the newest panel at every click. A panel with no click of its own, followed by one on
 * another row, is skipped: the camera goes straight past it (ch2 «После»: the dishes panel without its narration, the
 * view went right to «Её хвост касается его ноги»). The Director holds such a panel for a click of its own
 * (Director::holdPassedPanel, author 2026-11-15: art-only panels), so this guards that the hold covers every case.
 */
static std::vector<AString>& passedPanels() {
    static std::vector<AString> errors;
    return errors;
}

const size_t PASSED_PANELS = walk::add("Story.NoPanelIsPassedByTheCamera", [] {
    static auto reported = std::make_shared<std::set<AString>>();
    return kn::ExploreCheck([](const kn::Director& d) -> AString {
        for (const auto& o : d.passedPanels()) {
            if (reported->insert(o).second) passedPanels().push_back(o);
        }
        return {};
    });
});

TEST(Story, NoPanelIsPassedByTheCamera) {
    walk::reports(PASSED_PANELS);
    std::set<std::string> found;
    for (const auto& o : passedPanels()) found.insert(shortOrigin(o));
    expectDebt(found, debtOf("passed_panels_debt.txt"), "passed_panels_debt.txt", [](const std::string& o) {
        return "the panel at " + o + " has no click of its own: in landscape the camera goes past it to the next row";
    });
}

/**
 * A screen() changed after the last text box of its page is never on screen either: the reader sees the old text (or
 * an empty phone) and asks what she wrote (reader review full-w1-B: «чё надо» in inv2 «Шаблон» was never shown).
 * Give the change a text box after it.
 */
static std::vector<AString>& lostScreens() {
    static std::vector<AString> errors;
    return errors;
}

const size_t LOST_SCREENS = walk::add("Story.NoScreenIsLostAtThePageTurn", [] {
    static auto reported = std::make_shared<std::set<AString>>();
    return kn::ExploreCheck([](const kn::Director& d) -> AString {
        for (const auto& o : d.unseenScreens()) {
            if (reported->insert(o).second) lostScreens().push_back(o);
        }
        return {};
    });
});

TEST(Story, NoScreenIsLostAtThePageTurn) {
    walk::reports(LOST_SCREENS);
    std::set<std::string> found;
    for (const auto& o : lostScreens()) found.insert(shortOrigin(o));
    expectDebt(found, debtOf("lost_screens_debt.txt"), "lost_screens_debt.txt", [](const std::string& o) {
        return "the screen() of the panel at " + o + " changes after the last text box of the page: never shown";
    });
}
