// Every click shows something: a panel has its art, a click shows a new thing, the button never comes before the text,
// a screen clock goes forward. One section per former file.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/ImageCache.h>
#include <kn/Registry.h>
#include <kn/Resources.h>
#include <story/Entry.h>

#include "infra/SharedWalk.h"

#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <string>

// ==== section: VisibleTest ====
// Every click of every branch shows something: no empty page, no white panel with nothing in it, no art that is
// missing (the game draws a placeholder), no screen() on art that has no `- screen:` box (the engine then draws
// nothing and the phone stays blank). See docs/STORY_API.md «Экраны».
namespace visible {

namespace {

struct VisibleCheck {
    std::shared_ptr<std::map<AString, kn::ImageCache::Layout>> layouts = std::make_shared<std::map<AString, kn::ImageCache::Layout>>();
    std::shared_ptr<std::map<AString, bool>> exists = std::make_shared<std::map<AString, bool>>();

    const kn::ImageCache::Layout& layout(const AString& id) const {
        auto it = layouts->find(id);
        if (it == layouts->end()) it = layouts->emplace(id, kn::ImageCache::readLayout(id)).first;
        return it->second;
    }

    bool art(const AString& id) const {
        auto it = exists->find(id);
        if (it == exists->end()) it = exists->emplace(id, kn::ImageCache::exists(id)).first;
        return it->second;
    }

    AString operator()(const kn::Director& d) const {
        if (d.wait() != kn::Wait::CLICK) return {};
        const auto& page = d.page();
        if (page.chapterTitle) return {};
        if (page.panels.empty() && !page.blank) return "empty page: no panel, no chapter card (kn::blankPage if on purpose)";
        for (size_t i = 0; i < page.panels.size(); ++i) {
            const auto& p = page.panels[i];
            const AString where = "panel " + AString::number(i + 1) + " «" + (p.bg.empty() ? AString("white") : p.bg) + "»";
            if (p.depthCard) {
                if (!p.wholePage()) return where + ": a depth card must fill the page";
                if (kn::res::hasExtras() && !art(kn::ImageCache::resourceKey(p.depthCard->resource))) {
                    return where + ": missing depth card art " + p.depthCard->resource;
                }
            } else if (p.bg.empty() && p.layers.empty() && p.bubbles.empty() && !p.screen) {
                return where + " is empty: no art, no layer, no text";
            }
            if (!p.bg.empty() && !art(p.bg)) return where + ": no data/img/" + p.bg + ".{webp,png,jpg}";
            for (const auto& l : p.layers) {
                if (!art(l.image)) return where + ": layer art data/img/" + l.image + " is missing";
            }
            for (const auto& b : p.bubbles) {
                if (b.text.empty()) return where + ": an empty text box";
            }
            if (!p.screen) continue;
            if (p.bg.empty() || !layout(p.bg).screen) {
                return where + ": screen() on art without a `- screen:` box in docs/art, the screen stays blank";
            }
            const auto& s = *p.screen;
            if (s.kind == kn::ScreenKind::PHONE || s.kind == kn::ScreenKind::CHAT || s.kind == kn::ScreenKind::VIDEOS ? s.notifications.empty() && s.title.empty()
                                                : s.lines.empty() && !s.cursor) {
                return where + ": screen() with nothing on it";
            }
        }
        return {};
    }
};

void expectClean(const kn::ExploreReport& r, const AString& what) {
    for (const auto& e : r.errors) ADD_FAILURE() << what << ": " << e;
}

}   // namespace

namespace {

/// A line that points at a button («готовый ответ») must come after a screen that draws it: the player has to
/// have seen the button before the text tells them to press it.
AString buttonIsShownBeforeMention(const kn::Director& d) {
    if (d.wait() != kn::Wait::CLICK) return {};
    const auto& page = d.page();
    // the phone may sit in a silent panel next to the one with the text (inv2 `phoneBed`): any panel of the page counts
    bool shown = false;
    for (const auto& p : page.panels) {
        if (p.screen && p.screen->kind == kn::ScreenKind::PHONE && !p.screen->button.empty()) shown = true;
    }
    for (size_t i = 0; i < page.panels.size(); ++i) {
        for (const auto& b : page.panels[i].bubbles) {
            if (b.text.lowercase().contains("готовый ответ") && !shown) {
                return "panel " + AString::number(i + 1) + ": «" + b.text +
                       "» names the grey button, but no phone screen with `button` was shown before it";
            }
        }
    }
    return {};
}

}   // namespace

namespace {

/**
 * The clock on the screens goes forward (reader review w1-C: the alarm said 03:14, his phone a page later 03:12).
 * An interlude (Kuni's POV) is one night from the 03:14 alarm on, so its screens never show an earlier time; in
 * Papik's chapters days pass between scenes, so there the clock is held only inside one scene file. A jump back of more
 * than six hours is the next day. One object per entry; a path of the walk starts over from the first click.
 */
struct ClockGoesForward {
    struct State {
        uint64_t steps = 0;
        AString group;   // "interlude" or the scene file
        int minutes = -1;
        AString shown;   // "03:14 (02_world/03_interlude3/Inv3Alarm.cpp:30)"
        size_t page = 0;
        std::map<size_t, AString> titles;   // panel -> the title already counted on this page
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    static AOptional<int> minutesOf(const AString& title) {
        const auto s = title.toStdString();
        if (s.size() != 5 || s[2] != ':' || !isdigit(s[0]) || !isdigit(s[1]) || !isdigit(s[3]) || !isdigit(s[4])) return std::nullopt;
        return std::stoi(s.substr(0, 2)) * 60 + std::stoi(s.substr(3, 2));
    }

    AString operator()(const kn::Director& d) const {
        auto& st = *state;
        const auto steps = d.position().steps;
        if (steps < st.steps) st = {};   // the next path of the walk
        st.steps = steps;
        const auto& page = d.page();
        if (page.chapterTitle) {
            st.group = {};
            st.minutes = -1;
            return {};
        }
        if (d.pages().size() != st.page) {
            st.page = d.pages().size();
            st.titles.clear();
        }
        for (size_t i = 0; i < page.panels.size(); ++i) {
            const auto& p = page.panels[i];
            if (!p.screen) continue;
            if (auto it = st.titles.find(i); it != st.titles.end() && it->second == p.screen->title) continue;   // seen
            st.titles[i] = p.screen->title;
            const auto t = minutesOf(p.screen->title);
            if (!t) continue;
            const AString file = p.screenOrigin.substr(0, p.screenOrigin.rfind(':'));
            const AString group = page.pov == kn::Pov::KUNI ? AString("interlude") : file;
            const AString shown = p.screen->title + " (" + p.screenOrigin + ")";
            if (group != st.group) {
                st.group = group;
            } else if (*t < st.minutes && st.minutes - *t < 6 * 60) {
                return "the clock goes back: " + st.shown + ", then " + shown;
            }
            st.minutes = *t;
            st.shown = shown;
        }
        return {};
    }
};

}   // namespace

const size_t CLOCK = walk::add("Story.ScreenClockGoesForward", [] { return kn::ExploreCheck(ClockGoesForward {}); });
const size_t BUTTON = walk::add("Story.ButtonIsShownBeforeTextMentionsIt",
                                [] { return kn::ExploreCheck(&buttonIsShownBeforeMention); });
const size_t VISIBLE = walk::add("Story.EveryClickShowsSomething", [] { return kn::ExploreCheck(VisibleCheck {}); });

TEST(Story, ButtonIsShownBeforeTextMentionsIt) {
    for (const auto& [entry, r] : walk::reports(BUTTON)) expectClean(r, walk::what(entry));
}

TEST(Story, ScreenClockGoesForward) {
    for (const auto& [entry, r] : walk::reports(CLOCK)) expectClean(r, walk::what(entry));
}

TEST(Story, EveryClickShowsSomething) {
    for (const auto& [entry, r] : walk::reports(VISIBLE)) expectClean(r, walk::what(entry));
}

}   // namespace visible

// ==== section: PanelsHaveArtTest ====
// Every panel in the story has a background image: `panel({ .rect = {...} })` alone is an empty white page with speech
// bubbles (the canon review found one in chapter 7, «Вот. Узнаю.» on a white sheet).
namespace panels_have_art {

namespace fs = std::filesystem;

TEST(Story, EveryPanelHasABackground) {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "src" / "story") && root != root.root_path()) root = root.parent_path();
    const std::regex bare(R"(panel\(\{\s*\.rect\s*=\s*\{[^}]*\}\s*\}\))");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story")) {
        if (e.path().extension() != ".cpp") continue;
        std::ifstream f(e.path());
        size_t n = 0;
        for (std::string l; std::getline(f, l);) {
            ++n;
            EXPECT_FALSE(std::regex_search(l, bare)) << e.path().string() << ":" << n << ": a panel without .bg is a white page: " << l;
        }
    }
}

}   // namespace panels_have_art
