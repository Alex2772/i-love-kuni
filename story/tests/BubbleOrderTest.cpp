// Text boxes appear in manga reading order on every click of every branch. The boxes are placed by the same code the
// game uses (kn::layout::layoutPanel on the reference page, real fonts, art hints from data/img), so what this sees is
// what the player sees, on any screen. Rules: docs/STORY_API.md «Пузыри».
#include <gtest/gtest.h>

#include <AUI/Platform/AFontManager.h>

#include <kn/Director.h>
#include <kn/Lang.h>
#include <kn/Paths.h>
#include <kn/Registry.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/BubbleText.h>
#include <kn/layout/PageLayout.h>
#include <kn/layout/ScreenFit.h>
#include <kn/ui/GameView.h>
#include <story/Entry.h>

#include "SharedWalk.h"

#include <algorithm>
#include <filesystem>
#include <cstdlib>
#include <fstream>
#include <map>
#include <iostream>
#include <memory>
#include <set>

namespace {

/// Everything a panel's layout depends on: equal keys, equal layouts (pages are shared by many branches).
AString keyOf(const kn::Panel& p) {
    auto n = [](float v) { return AString::number(int(v * 1000)); };
    AString k = n(p.rect.x) + "," + n(p.rect.y) + "," + n(p.rect.w) + "," + n(p.rect.h) + "|" + p.bg + "|" +
                AString::number(int(p.tone)) + "|" + n(p.focus.x) + "," + n(p.focus.y) + "," + n(p.zoom) + "|" +
                (p.border ? "b" : "-");
    for (const auto& l : p.layers) {
        k += "|L" + l.image + "," + n(l.pos.x) + "," + n(l.pos.y) + "," + n(l.h) + "," + (l.anchorCenter ? "c" : "-") +
             "," + l.as;
    }
    if (p.screen) {
        k += "|S" + AString::number(int(p.screen->kind)) + "," + AString::number(p.screen->lines.size()) + "," +
             AString::number(p.screen->rows);
        for (const auto& n : p.screen->notifications) k += "|N" + n.from + ":" + n.text;
        k += "|T" + p.screen->title;
    }
    for (const auto& b : p.bubbles) {
        k += "|B" + AString::number(int(b.kind)) + "," + b.speaker + "," + AString::number(int(b.spot)) + "," + (b.join ? "j" : "-") +
             (b.at ? n(b.at->x) + ";" + n(b.at->y) : AString("-")) + "," + b.text;
    }
    return k;
}

/// The language for the scope (the English layout check), restored on any exit.
struct LangGuard {
    kn::Lang was;
    explicit LangGuard(kn::Lang l) : was(kn::lang()) { kn::setLang(l); }
    ~LangGuard() { kn::setLang(was); }
};

struct BubbleOrderCheck {
    struct State {
        kn::layout::BubbleFonts fonts;
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::map<AString, AString> errors;   // panel key -> error
    };
    std::shared_ptr<State> state;
    /// The author's hand placement (`.at`) normally exempts a panel from the order/overlap check (see below). With this set the exemption is
    /// off: a box the author put by hand still has to come in the order the reader reads it.
    bool checkHandPlaced = false;

    /// KN_DUMP_PANELS=<file>: what the author needs to place a broken panel by hand (sizes in panel px).
    static void dump(const kn::Panel& p, const kn::layout::PanelLayout& l) {
        const char* path = std::getenv("KN_DUMP_PANELS");
        if (!path) return;
        std::ofstream out(path, std::ios::app);
        out << "PANEL " << p.bg.toStdString() << " " << int(l.rect.size.x) << "x" << int(l.rect.size.y) << "\n";
        for (const auto& a : l.avoid) {
            out << "  AVOID " << int(a.pos.x) << " " << int(a.pos.y) << " " << int(a.size.x) << " " << int(a.size.y) << "\n";
        }
        for (size_t i = 0; i < p.bubbles.size() && i < l.bubbles.size(); ++i) {
            const auto& b = p.bubbles[i];
            const auto& lb = l.bubbles[i];
            out << "  B " << int(b.kind) << " " << (b.speaker.empty() ? "-" : b.speaker.toStdString()) << " "
                << int(lb.box.size.x) << "x" << int(lb.box.size.y) << " head ";
            if (lb.tail) out << int(lb.tail->x) << "," << int(lb.tail->y); else out << "-";
            out << " at " << (b.at ? "manual" : "auto") << "@" << int(lb.box.pos.x) << "," << int(lb.box.pos.y) << " | " << b.text.toStdString() << "\n";
        }
    }

    explicit BubbleOrderCheck(bool checkHandPlaced = false) : state(std::make_shared<State>()), checkHandPlaced(checkHandPlaced) {
        state->fonts = kn::layout::BubbleFonts::load(kn::layout::REF_WIDTH);
    }

    kn::layout::PanelLayout layOut(const kn::Panel& p) const {
        return kn::layout::layoutPanel(
            p,
            [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
                return kn::layout::measureBubble(b, state->fonts, panelWidth, pageWidth).size;
            },
            state->art);
    }

    /// A box must stay on the page even when the author placed it by hand: a `.at` far outside the panel puts the line
    /// off the page and the reader never sees it (QA 2026-11-12: «Он влетает в дверь…», ch4 «Капот я крашу третий
    /// месяц…», «Он смотрит на неё. Ему хорошо…» were all lost this way).
    static AString offPageError(const kn::Panel& p, const kn::layout::PanelLayout& layout, bool sfx = true) {
        if (p.vn) return {};
        const glm::vec2 page(kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT);
        for (size_t i = 0; i < layout.bubbles.size() && i < p.bubbles.size(); ++i) {
            if (!sfx && p.bubbles[i].kind == kn::BubbleKind::SFX) continue;
            const auto& b = layout.bubbles[i].box;
            const glm::vec2 lo = glm::max(layout.rect.pos + b.pos, glm::vec2(0));
            const glm::vec2 hi = glm::min(layout.rect.pos + b.pos + b.size, page);
            const glm::vec2 in = glm::max(hi - lo, glm::vec2(0));
            // whole, not «mostly»: a box cut by the page edge by a line loses the line (reader review 2026-11-13: «ДВА
            // ДНЯ НАЗАД» and «Варя подсаживается…» with their tops cut)
            if (in.x >= b.size.x - 1.f && in.y >= b.size.y - 1.f) continue;
            return "text box off the page: «" + p.bubbles[i].text + "» " + AString::number(int(layout.rect.pos.x + b.pos.x)) +
                   "," + AString::number(int(layout.rect.pos.y + b.pos.y)) + " " + AString::number(int(b.size.x)) + "x" +
                   AString::number(int(b.size.y)) + " in panel " + AString::number(int(layout.rect.size.x)) + "x" +
                   AString::number(int(layout.rect.size.y)) + " of page " + AString::number(int(page.x)) + "x" +
                   AString::number(int(page.y));
        }
        return {};
    }

    AString operator()(const kn::Director& d) const {
        const auto& panels = d.page().panels;
        for (size_t pi = 0; pi < panels.size(); ++pi) {
            const auto& p = panels[pi];
            if (p.bubbles.empty() && !p.screen) continue;
            auto key = keyOf(p);
            auto it = state->errors.find(key);
            if (it == state->errors.end()) {
                auto layout = kn::layout::layoutPanel(
                    p,
                    [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
                        return kn::layout::measureBubble(b, state->fonts, panelWidth, pageWidth).size;
                    },
                    state->art);
                // a panel with a box the author placed by hand (`.at`, `--edit`) is the author's decision: the pace, the
                // pauses and the power between the boxes are set by their places, the reading order and the overlaps
                // are not the checks' to argue with (nor is a panel marked `.ignoreValidationErrors`). Panels placed
                // by the engine keep both checks.
                const bool placedByHand = !checkHandPlaced && (p.ignoreValidationErrors ||
                    std::any_of(p.bubbles.begin(), p.bubbles.end(), [](const kn::Bubble& b) { return b.at.hasValue(); }));
                AString error = offPageError(p, layout);
                // the English reader gets the same boxes with longer words: a narrow box the Russian line fits grows
                // taller than its panel in English (reader review full-w10 b EN p19 «Everyone cracks up…», p55 «After
                // the handprint…» ran off the top of the page). SFX are pictures of the lettering, not this text.
                if (error.empty()) {
                    const LangGuard en(kn::Lang::EN);
                    kn::Page page;
                    page.panels.push_back(p);
                    const auto enPanel = kn::tr(std::move(page)).panels.front();
                    if (const auto e = offPageError(enPanel, layOut(enPanel), false); !e.empty()) error = "EN " + e;
                }
                // a screen (diary editor, terminal, laptop) is read like text: the crop of the art must not cut it
                // (reader review 2026-11-13: the diary editor's title came out «евник», the landscape art's screen
                // rect was wider than the portrait panel shows)
                if (error.empty() && p.screen && p.screen->kind != kn::ScreenKind::PHONE && !p.bg.empty()) {
                    if (auto e = state->art(kn::ImageCache::key(p.bg, p.tone)); e && e->layout &&
                        (e->layout->screen || p.screenArea) && e->layout->screenAngle == 0) {
                        const auto sc = p.screenArea ? glm::vec4(p.screenArea->x, p.screenArea->y, p.screenArea->w, p.screenArea->h)
                                                     : *e->layout->screen;
                        const auto fit = kn::layout::coverFit({}, layout.rect.size, e->size, p.focus, p.zoom);
                        const glm::vec2 lo = fit.map({ sc.x, sc.y }), hi = fit.map({ sc.x + sc.z, sc.y + sc.w });
                        const float slack = layout.rect.size.x * 0.02f;
                        // the first rows are the text (a terminal, an editor): the top must be in; the bottom of a tall
                        // screen may go (the cabinet's «building kuni…» line was above a 2.5× crop, reader saw a torso)
                        if (lo.x < -slack || hi.x > layout.rect.size.x + slack || lo.y < -slack) {
                            error = "screen cut by the panel (" + p.bg + " at " + p.origin + "): x " + AString::number(int(lo.x)) + ".." +
                                    AString::number(int(hi.x)) + ", top " + AString::number(int(lo.y)) + " px of a " +
                                    AString::number(int(layout.rect.size.x)) + "x" + AString::number(int(layout.rect.size.y)) +
                                    " px panel, move the focus or set screenArea() to the visible part";
                        }
                    }
                }
                if (error.empty() && !placedByHand) {
                    error = kn::layout::bubbleOrderError(p, layout);
                    const bool hand = p.ignoreValidationErrors ||
                        std::any_of(p.bubbles.begin(), p.bubbles.end(), [](const kn::Bubble& b) { return b.at.hasValue(); });
                    if (error.empty() && !hand) error = kn::layout::bubbleOverlapError(p, layout);
                }
                if (error.empty() && !p.ignoreValidationErrors) error = kn::layout::sfxCoverError(p, layout, [](const kn::Bubble& b) {
                    return !GameView::onomatopoeiaKey(b);   // a picture of the lettering is not turned
                });
                // the same panel laid out again must give the same boxes (screenshot #5: the bubble stood under
                // one square the first time and under another the second)
                auto again = kn::layout::layoutPanel(
                    p,
                    [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
                        return kn::layout::measureBubble(b, state->fonts, panelWidth, pageWidth).size;
                    },
                    state->art);
                for (size_t i = 0; i < layout.bubbles.size() && error.empty(); ++i) {
                    if (layout.bubbles[i].box.pos != again.bubbles[i].box.pos) error = "layout is not deterministic";
                }
                // text drawn on a phone in the art must be inside the phone's screen (screenshot 13-33-18)
                if (error.empty() && p.screen && !p.bg.empty()) {
                    auto e = state->art(kn::ImageCache::key(p.bg, p.tone));
                    if (e && ((e->layout && e->layout->screen) || p.screenArea)) {
                        auto sc = p.screenArea ? glm::vec4(p.screenArea->x, p.screenArea->y, p.screenArea->w, p.screenArea->h)
                                               : *e->layout->screen;
                        auto fit = kn::layout::coverFit({}, layout.rect.size, e->size, p.focus, p.zoom);
                        error = kn::layout::screenOverflowError(*p.screen, glm::vec2(sc.z, sc.w) * fit.size,
                                                                AFontManager::inst().getDefaultFont());
                        if (error.empty()) {   // a chat cut at the top, a broken word (reader wave o)
                            static auto mono = AFontManager::inst().getFont(
                                AUrl::file(kn::dataDir().file("fonts").file("AdwaitaMono-Regular.ttf")));
                            error = kn::layout::textScreenOverflowError(*p.screen, glm::vec2(sc.z, sc.w) * fit.size, mono);
                        }
                    }
                }
                if (!error.empty() || std::getenv("KN_DUMP_ALL")) dump(p, layout);
                it = state->errors.emplace(key, std::move(error)).first;
            }
            if (!it->second.empty()) return "panel #" + AString::number(pi) + " " + it->second;
        }
        return {};
    }
};

void expectClean(const kn::ExploreReport& r, const AString& what) {
    std::set<AString> seen;   // one error per panel, not per branch that passes it
    for (const auto& e : r.errors) {
        auto head = AString(e.substr(0, e.find(" after")));
        if (seen.insert(head).second) ADD_FAILURE() << what << ": " << e;
    }
    EXPECT_EQ(r.truncated, 0u) << what << ": too many branches to walk";
}

}   // namespace

/**
 * Manga reading order of text boxes (docs/STORY_API.md «Пузыри»): inside a panel the reader takes the highest box,
 * and of the boxes level with it the rightmost; the boxes must appear in exactly that order. Checked on every click,
 * so a box that appears to the right of (or above) one shown before it fails, and so does a relayout that reshuffles
 * the boxes. Panels are checked by Story.PanelsAppearInMangaOrder.
 */
// one check (one cache of laid out panels) for all the entries; made at walk time: it loads a font
const size_t BUBBLE_ORDER = walk::add("Story.BubblesAppearInMangaOrder", [] {
    static const BubbleOrderCheck check;
    return kn::ExploreCheck(check);
});

TEST(Story, BubblesAppearInMangaOrder) {
    for (const auto& [entry, r] : walk::reports(BUBBLE_ORDER)) expectClean(r, walk::what(entry));
}

/**
 * Nothing the story draws may run out of its panel (docs/STORY_API.md «Пузыри»): text boxes (bubbleOverlapError) and
 * the messages of a phone screen (screenOverflowError) are checked in BubblesAppearInMangaOrder on every click of every branch.
 */

/**
 * Art hints (data/img/<id>.json) must lie inside the picture: a head point or an avoid box outside 0..1 points the
 * bubble tail at nothing (screenshot #4: a tail pointed at the wall, the head was elsewhere). Whether a point is on the
 * head itself is checked by eye on docs/art: put the anchor on the face, not on the object next to it.
 */
TEST(Story, ArtHintsAreInsideThePicture) {
    size_t checked = 0;
    const std::string root = kn::dataDir().file("img").toStdString();
    for (const auto& e : std::filesystem::recursive_directory_iterator(root)) {
        if (e.path().extension() != ".json") continue;
        auto id = AString(std::filesystem::relative(e.path(), root).replace_extension("").string());
        auto layout = kn::ImageCache::readLayout(id);
        ++checked;
        for (const auto& [who, p] : layout.anchors) {
            EXPECT_TRUE(p.x >= 0 && p.x <= 1 && p.y >= 0 && p.y <= 1) << id << ": anchor " << who;
        }
        for (const auto& a : layout.avoid) {
            EXPECT_TRUE(a.x >= 0 && a.y >= 0 && a.z > 0 && a.w > 0 && a.x + a.z <= 1.001f && a.y + a.w <= 1.001f)
                << id << ": avoid box";
        }
    }
    EXPECT_GT(checked, 0u);
}

/**
 * The same order rule on the panels the author placed by hand. `BubblesAppearInMangaOrder` exempts them, and the whole prologue is hand-placed,
 * so a box standing above the one that comes first in the script (p.32: «Всё не то.» over «Через несколько ночей…») passed every test and
 * every reader. Here only the order is asked (overlaps stay the author's call); see reports/reader-review/prologue.md.
 * Every sandbox since 2026-11-13: the focus group stumbled on the same hand-placed panels in ch2, ch5, the cabinet (23 panels).
 */
const size_t HAND_ORDER = walk::add(
    "Story.PrologueHandPlacedBubblesKeepReadingOrder",
    [] {
        static const BubbleOrderCheck check(true);
        return kn::ExploreCheck(check);
    },
    [](const AString& entry) { return !entry.empty(); });

TEST(Story, PrologueHandPlacedBubblesKeepReadingOrder) {
    for (const auto& [entry, r] : walk::reports(HAND_ORDER)) expectClean(r, walk::what(entry));
}

namespace {


/**
 * KN_ZONE_FIX=<file>: a tool for the passed-zone debt, not a rule. Every panel of every route with a box in the passed
 * zone, out of reading order or on another box gets the nearest layout without that (boxes moved as little as
 * possible, off faces, by their tails, no tail past another head). A line used on several panels gets one place for all
 * of them. Written as "file:line x y" centres in panel fractions; "- file:line bg" for a panel with no such layout.
 * Apply, then look at every page.
 */
struct ZoneFix {
    struct Score {
        int hard = 0;     // passed zone, reading order, boxes on each other: what the tests fail on
        int bad = 0;      // tail too long or past another head, box on a face
        float soft = 0;   // moved, tail length, close to the edge
        [[nodiscard]] float total() const { return float(hard) * 1e6f + float(bad) * 1e4f + soft; }
    };

    const kn::Panel& panel;
    const kn::layout::PanelLayout& layout;   // the boxes as the author placed them: moves are measured from there
    glm::vec2 size = layout.rect.size;
    float diag = glm::length(size);

    Score score(const std::vector<kn::layout::Box>& b) const {
        using namespace kn::layout;
        Score r;
        std::vector<Box> ordered;
        for (size_t j = 0; j < b.size(); ++j) {
            const auto& l = layout.bubbles[j];
            const glm::vec2 lo = b[j].pos, hi = b[j].pos + b[j].size;
            const float m = size.x * 0.015f;
            r.soft += (glm::max(0.f, m - lo.x) + glm::max(0.f, m - lo.y) + glm::max(0.f, hi.x - size.x + m) + glm::max(0.f, hi.y - size.y + m)) * 50.f;
            r.soft += glm::length(b[j].center() - l.box.center()) / diag * 300.f;
            const auto& bubble = panel.bubbles[j];
            if (l.tail && !bubble.noTail && bubble.kind != kn::BubbleKind::NARRATION && bubble.kind != kn::BubbleKind::SFX) {
                const bool off = tailsOffPanel(bubble);
                const glm::vec2 t = off ? offPanelTail(b[j], size, *bubble.tailAt, panel.quad) : *l.tail, q = glm::clamp(t, lo, hi), d = t - q;
                const float len = glm::length(d) / glm::max(size.x, size.y);   // as Story.BubblesReadableOrListed TAIL
                r.soft += len * 3000.f;
                if (len > 0.33f) ++r.bad;
                const auto& who = bubble.target.empty() ? bubble.speaker : bubble.target;
                for (const auto& [name, h] : layout.heads) {
                    if (off || name == who || glm::dot(d, d) <= 0) continue;
                    const float k = glm::clamp(glm::dot(h - q, d) / glm::dot(d, d), 0.f, 1.f);
                    if (glm::length(q + d * k - h) < diag * 0.06f) ++r.bad;
                }
            }
            // out of the panel only if the author had it out: there it lies on the next panel's boxes
            const auto inside = [&](const Box& x) {
                return x.pos.x >= -0.5f && x.pos.y >= -0.5f && x.pos.x + x.size.x <= size.x + 0.5f && x.pos.y + x.size.y <= size.y + 0.5f;
            };
            if (inside(l.box) && !inside(b[j])) ++r.bad;
            for (const auto& a : layout.avoid) {
                const float o = overlap(b[j], a);
                if (o <= 0) continue;
                r.soft += 300.f + o / (b[j].size.x * b[j].size.y) * 3000.f;
                if (o / (a.size.x * a.size.y) > 0.25f) ++r.bad;
            }
            for (size_t i = 0; i < j; ++i) {
                if (panel.bubbles[j].join && i + 1 == j) continue;
                const float pad = size.x * 0.012f;
                const Box padded { b[i].pos - pad, b[i].size + pad * 2.f };
                if (float o = overlap(b[j], padded); o > 0) {
                    r.soft += o / (b[j].size.x * b[j].size.y) * 3000.f;
                    const float limit = glm::min(b[i].size.x * b[i].size.y, b[j].size.x * b[j].size.y) * 0.01f;
                    if (overlap(b[j], b[i]) > limit && overlap(layout.bubbles[j].box, layout.bubbles[i].box) <= limit) ++r.hard;
                }
                if (l.ordered && layout.bubbles[i].ordered && inPassedZone(b[i], b[j])) ++r.hard;
            }
            if (l.ordered) ordered.push_back(b[j]);
        }
        auto inOrder = [&](float level) {
            const auto o = readingOrder(ordered, level);
            for (size_t k = 0; k < o.size(); ++k) {
                if (o[k] != k) return false;
            }
            return true;
        };
        if (!inOrder(LEVEL)) ++r.hard;
        if (!inOrder(LEVEL * 0.6f)) r.soft += 2000.f;
        if (!inOrder(LEVEL * 1.4f)) r.soft += 2000.f;
        return r;
    }

    /// `b` with the free boxes moved (a box and the boxes joined to it move together); empty if no layout is clean
    AOptional<std::vector<kn::layout::Box>> solve(std::vector<kn::layout::Box> b, const std::vector<bool>& frozen) const {
        std::vector<std::vector<size_t>> groups;
        for (size_t j = 0; j < b.size(); ++j) {
            if (panel.bubbles[j].join && !groups.empty()) groups.back().push_back(j);
            else groups.push_back({ j });
        }
        const int badBefore = score(b).bad;
        float best = score(b).total();
        for (int round = 0; round < 4; ++round) {
            for (const auto& g : groups) {
                if (std::any_of(g.begin(), g.end(), [&](size_t m) { return frozen[m]; })) continue;
                const glm::vec2 anchor = b[g.front()].center();
                glm::vec2 bestDelta {};
                for (int iy = 0; iy <= 60; ++iy) {
                    for (int ix = 0; ix <= 60; ++ix) {
                        const glm::vec2 d = glm::vec2(ix, iy) / 60.f * size - anchor;
                        auto t = b;
                        for (auto m : g) t[m].pos += d;
                        if (const float c = score(t).total(); c < best - 1e-3f) {
                            best = c;
                            bestDelta = d;
                        }
                    }
                }
                for (auto m : g) b[m].pos += bestDelta;
            }
        }
        const auto r = score(b);
        if (r.hard > 0 || r.bad > badBefore) return std::nullopt;
        return b;
    }
};

/// every panel seen on any route, for ZoneFix
struct FixPanel {
    kn::Panel panel;
    kn::layout::PanelLayout layout;
};

/// "file:line x y" lines for KN_ZONE_FIX
std::vector<std::string> zoneFixes(const std::vector<FixPanel>& all) {
    std::map<AString, std::set<AString>> texts;   // origin -> texts it showed: more than one = data-driven, keep
    for (const auto& f : all) {
        for (const auto& b : f.panel.bubbles) texts[b.origin].insert(b.text);
    }
    auto keep = [&](const kn::Bubble& b) { return texts[b.origin].size() > 1 || b.origin.contains(".h:"); };
    std::map<AString, glm::vec2> decided;   // origin -> centre (panel fractions)
    std::set<AString> unsolved;
    for (int pass = 0; pass < 4; ++pass) {
        bool changed = false;
        unsolved.clear();
        for (const auto& f : all) {
            const ZoneFix fix { .panel = f.panel, .layout = f.layout };
            std::vector<kn::layout::Box> b;
            std::vector<bool> frozen, pinned;
            for (size_t j = 0; j < f.layout.bubbles.size(); ++j) {
                auto box = f.layout.bubbles[j].box;
                const auto& bubble = f.panel.bubbles[j];
                const bool has = decided.contains(bubble.origin);
                if (has) box.pos = decided[bubble.origin] * fix.size - box.size * 0.5f;
                b.push_back(box);
                const bool fixedHere = !f.layout.bubbles[j].ordered || keep(bubble);
                frozen.push_back(fixedHere || has);
                pinned.push_back(fixedHere);
            }
            {
                // only a panel with a box in the passed zone (now: with the places chosen for other panels) is touched
                bool zone = false;
                for (size_t j = 0; j < b.size(); ++j) {
                    for (size_t i = 0; i < j; ++i) {
                        zone = zone || (f.layout.bubbles[i].ordered && f.layout.bubbles[j].ordered && kn::layout::inPassedZone(b[i], b[j]));
                    }
                }
                if (!zone && fix.score(b).hard == 0) continue;
                if (!zone && fix.score(b).hard <= ZoneFix { .panel = f.panel, .layout = f.layout }.score([&] {
                        std::vector<kn::layout::Box> o;
                        for (const auto& l : f.layout.bubbles) o.push_back(l.box);
                        return o;
                    }()).hard) continue;   // as bad as the author left it: not ours
            }
            auto solved = fix.solve(b, frozen);
            if (!solved) solved = fix.solve(b, pinned);   // the places chosen for other panels don't fit here: move them too
            if (!solved) {
                unsolved.insert(f.panel.bubbles.front().origin + " " + f.panel.bg);
                continue;
            }
            for (size_t j = 0; j < solved->size(); ++j) {
                if (pinned[j]) continue;
                const glm::vec2 c = (*solved)[j].center() / fix.size;
                const auto& o = f.panel.bubbles[j].origin;
                if (auto it = decided.find(o); it == decided.end() || glm::length(it->second - c) > 1e-4f) {
                    decided[o] = c;
                    changed = true;
                }
            }
        }
        if (!changed) break;
    }
    std::map<AString, glm::vec2> original;
    std::set<AString> hadAt;
    for (const auto& f : all) {
        for (size_t j = 0; j < f.panel.bubbles.size(); ++j) {
            const auto& o = f.panel.bubbles[j].origin;
            original.emplace(o, f.layout.bubbles[j].box.center() / f.layout.rect.size);
            if (f.panel.bubbles[j].at) hadAt.insert(o);
        }
    }
    std::vector<std::string> out;
    for (const auto& [o, c] : decided) {
        if (hadAt.contains(o) && glm::length(original[o] - c) < 0.002f) continue;
        out.push_back("{} {} {}"_format(o, std::round(c.x * 1000) / 1000, std::round(c.y * 1000) / 1000).toStdString());
    }
    for (const auto& u : unsolved) out.push_back(("- " + u).toStdString());
    return out;
}

/// Every box in the passed zone of an earlier one (kn::layout::inPassedZone), hand-placed or not: origin -> message.
struct PassedZoneCheck {
    struct State {
        kn::layout::BubbleFonts fonts = kn::layout::BubbleFonts::load(kn::layout::REF_WIDTH);
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::set<AString> seen;               // panel keys laid out already
        std::map<AString, AString> issues;    // file:line of the late box -> what is wrong
        std::vector<FixPanel> all;            // KN_ZONE_FIX only
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (p.bubbles.size() < 2 || p.vn || !state->seen.insert(keyOf(p)).second) continue;
            auto layout = kn::layout::layoutPanel(
                p,
                [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
                    return kn::layout::measureBubble(b, state->fonts, panelWidth, pageWidth).size;
                },
                state->art);
            bool bad = false;
            for (size_t j = 0; j < layout.bubbles.size() && j < p.bubbles.size(); ++j) {
                if (!layout.bubbles[j].ordered) continue;
                for (size_t i = 0; i < j; ++i) {
                    if (!layout.bubbles[i].ordered || !kn::layout::inPassedZone(layout.bubbles[i].box, layout.bubbles[j].box)) continue;
                    state->issues.emplace(AString(p.bubbles[j].origin).replaceAll("story/src/story/", ""),
                                          "«" + p.bubbles[j].text + "» stands right of / above «" + p.bubbles[i].text + "» shown before it (" + p.bg + ")");
                    bad = true;
                    break;
                }
            }
            if (bad) {
                if (const char* dir = std::getenv("KN_ZONE_SHOW")) show(dir, p, layout);
            }
            if (std::getenv("KN_ZONE_FIX")) state->all.push_back({ p, layout });
        }
        return {};   // collected, judged against the debt in the test
    }

    /// KN_ZONE_SHOW=<dir>: the offending panel as json (art crop, boxes, heads in panel px) for a picture by hand
    /// (dev tool, rendered by a script; not part of the test).
    static void show(const char* dir, const kn::Panel& p, const kn::layout::PanelLayout& layout) {
        static size_t n = 0;
        std::ofstream f(std::filesystem::path(dir) / "{:03}.json"_format(n++).toStdString());
        auto box = [](const kn::layout::Box& b) { return "[{}, {}, {}, {}]"_format(b.pos.x, b.pos.y, b.size.x, b.size.y); };
        auto quoted = [](AString s) { return "\"" + s.replaceAll("\\", "\\\\").replaceAll("\"", "\\\"") + "\""; };
        f << "{\"bg\": " << quoted(p.bg) << ", \"size\": [" << layout.rect.size.x << ", " << layout.rect.size.y << "], \"focus\": ["
          << p.focus.x << ", " << p.focus.y << "], \"zoom\": " << p.zoom << ", \"boxes\": [";
        for (size_t i = 0; i < layout.bubbles.size() && i < p.bubbles.size(); ++i) {
            f << (i ? ", " : "") << "{\"box\": " << box(layout.bubbles[i].box) << ", \"text\": " << quoted(p.bubbles[i].text)
              << ", \"origin\": " << quoted(AString(p.bubbles[i].origin).replaceAll("story/src/story/", "")) << "}";
        }
        f << "], \"heads\": {";
        bool first = true;
        for (const auto& [who, at] : layout.heads) {
            f << (first ? "" : ", ") << quoted(who) << ": [" << at.x << ", " << at.y << "]";
            first = false;
        }
        f << "}}\n";
    }
};

const PassedZoneCheck PASSED_ZONE_CHECK;
const size_t PASSED_ZONE = walk::add("Story.NoBoxRightOfOrAboveAnEarlierOne", [] { return kn::ExploreCheck(PASSED_ZONE_CHECK); });

/**
 * Across a gutter: two panels side by side in one row (their heights overlap by more than half the lower one), the right
 * one read first. The eye enters the row at its highest box, so the first box of the later (left) panel must lie lower
 * than the first box of the earlier (right) one, by at least CROSS_LEVEL of the shorter box: level boxes across a gutter
 * read left first too (letterers w16 a p1, p58, p63; c p3, p45, p50, p56). Inside one panel this is
 * NoBoxRightOfOrAboveAnEarlierOne. A panel that spans more rows than its neighbour (taller by CROSS_TALL) is a row of its
 * own: its first box may sit anywhere beside the shorter panels.
 */
constexpr float CROSS_LEVEL = 0.25f;
constexpr float CROSS_TALL = 1.5f;

struct CrossPanelCheck {
    struct State {
        kn::layout::BubbleFonts fonts = kn::layout::BubbleFonts::load(kn::layout::REF_WIDTH);
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::set<AString> seen;               // pages (keys of their panels) laid out already
        std::map<AString, AString> issues;    // file:line of the later panel's first box -> what is wrong
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    /// The first box read in a panel and its line, page px.
    struct First {
        kn::layout::Box box;
        const kn::Bubble* bubble;
    };

    AOptional<First> firstOf(const kn::Panel& p) const {
        if (p.vn || p.silent || p.bubbles.empty()) return std::nullopt;
        auto layout = kn::layout::layoutPanel(
            p,
            [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
                return kn::layout::measureBubble(b, state->fonts, panelWidth, pageWidth).size;
            },
            state->art);
        for (size_t j = 0; j < layout.bubbles.size() && j < p.bubbles.size(); ++j) {
            if (!layout.bubbles[j].ordered) continue;
            auto box = layout.bubbles[j].box;
            box.pos += layout.rect.pos;
            return First { .box = box, .bubble = &p.bubbles[j] };
        }
        return std::nullopt;
    }

    AString operator()(const kn::Director& d) const {
        const auto& panels = d.page().panels;
        AString key;
        for (const auto& p : panels) key += keyOf(p) + "#";
        if (!state->seen.insert(key).second) return {};
        std::vector<AOptional<First>> first;
        for (const auto& p : panels) first.push_back(firstOf(p));
        for (size_t earlier = 0; earlier < panels.size(); ++earlier) {
            for (size_t later = earlier + 1; later < panels.size(); ++later) {
                if (!first[earlier] || !first[later]) continue;
                const auto& a = panels[earlier].rect;
                const auto& b = panels[later].rect;
                if (b.x + b.w > a.x + 0.01f) continue;   // not left of it: a panel read first on the left is the panel order's business
                const float shared = std::min(a.y + a.h, b.y + b.h) - std::max(a.y, b.y);
                if (shared < 0.5f * std::min(a.h, b.h)) continue;     // not one row
                if (std::max(a.h, b.h) > CROSS_TALL * std::min(a.h, b.h)) continue;
                const auto& fa = *first[earlier];
                const auto& fb = *first[later];
                const float need = CROSS_LEVEL * std::min(fa.box.size.y, fb.box.size.y);
                if (fb.box.top() - fa.box.top() >= need) continue;
                state->issues.emplace(AString(fb.bubble->origin).replaceAll("story/src/story/", ""),
                                      "«" + fb.bubble->text + "» (left panel, read second) is not lower than «" + fa.bubble->text +
                                          "» (right panel, read first): {:.0f} px"_format(fb.box.top() - fa.box.top()));
            }
        }
        return {};
    }
};

const CrossPanelCheck CROSS_PANEL_CHECK;
const size_t CROSS_PANEL = walk::add("Story.LeftPanelStartsBelowTheRightOne", [] { return kn::ExploreCheck(CROSS_PANEL_CHECK); });

std::string zoneFileOf(const AString& where) { return where.toStdString().substr(0, where.toStdString().rfind(':')); }

}   // namespace

/**
 * Japanese order, strict (author 2026-11-18, ch1 «Не знаю. Ждала, наверное.» → «Кого?»): when a box appears, everything
 * right of it and above it is behind the eye. A later box there fails, hand-placed or not: move it left and down, give
 * the line to another panel, or put the speakers of the panel in reading order. Old offenders are listed in
 * story/tests/passed_zone_debt.txt (file:line, counted per file; KN_ZONE_DEBT=<file> writes the current list).
 */
TEST(Story, NoBoxRightOfOrAboveAnEarlierOne) {
    walk::reports(PASSED_ZONE);
    const auto& issues = PASSED_ZONE_CHECK.state->issues;
    if (const char* path = std::getenv("KN_ZONE_DEBT")) {
        std::ofstream f(path);
        f << "# Boxes right of / above a box shown before them (story/tests/BubbleOrderTest.cpp, Story.NoBoxRightOfOrAboveAnEarlierOne).\n"
             "# Fix the panel, delete the line. Format: file:line. Counted per file.\n";
        for (const auto& [where, what] : issues) f << where.toStdString() << "\n";
    }
    if (const char* path = std::getenv("KN_ZONE_FIX")) {
        std::ofstream f(path);
        for (const auto& l : zoneFixes(PASSED_ZONE_CHECK.state->all)) f << l << "\n";
    }
    std::map<std::string, size_t> listed;
    {
        auto root = std::filesystem::current_path();
        while (!std::filesystem::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
        std::ifstream f(root / "story" / "tests" / "passed_zone_debt.txt");
        for (std::string l; std::getline(f, l);) {
            if (!l.empty() && l[0] != '#') ++listed[zoneFileOf(AString(l))];
        }
    }
    std::map<std::string, std::vector<std::pair<AString, AString>>> now;
    for (const auto& [where, what] : issues) now[zoneFileOf(where)].emplace_back(where, what);
    for (const auto& [file, list] : now) {
        const size_t allowed = listed.count(file) ? listed.at(file) : 0;
        if (list.size() <= allowed) continue;
        for (const auto& [where, what] : list) {
            ADD_FAILURE() << where << ": " << what << " (" << allowed << " allowed in story/tests/passed_zone_debt.txt): put it left of and below every earlier box";
        }
    }
    for (const auto& [file, n] : listed) {
        const size_t have = now.count(file) ? now.at(file).size() : 0;
        if (have < n) std::cout << "[passed_zone_debt] " << file << ": " << have << " now, " << n << " listed: delete " << (n - have) << " line(s)\n";
    }
}

/**
 * The row of panels read right to left (CrossPanelCheck): the first box of a left panel lies lower than the first box of
 * the panel right of it. Old offenders are listed in story/tests/cross_panel_debt.txt (file:line, counted per file, can
 * only shrink; KN_CROSS_DEBT=<file> writes the current list).
 */
TEST(Story, LeftPanelStartsBelowTheRightOne) {
    walk::reports(CROSS_PANEL);
    const auto& issues = CROSS_PANEL_CHECK.state->issues;
    if (const char* path = std::getenv("KN_CROSS_DEBT")) {
        std::ofstream f(path);
        f << "# Left panel's first box not lower than the right panel's (story/tests/BubbleOrderTest.cpp, Story.LeftPanelStartsBelowTheRightOne).\n"
             "# Fix the row, delete the line. Format: file:line. Counted per file.\n";
        for (const auto& [where, what] : issues) f << where.toStdString() << "\n";
    }
    std::map<std::string, size_t> listed;
    {
        auto root = std::filesystem::current_path();
        while (!std::filesystem::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
        std::ifstream f(root / "story" / "tests" / "cross_panel_debt.txt");
        for (std::string l; std::getline(f, l);) {
            if (!l.empty() && l[0] != '#') ++listed[zoneFileOf(AString(l))];
        }
    }
    std::map<std::string, std::vector<std::pair<AString, AString>>> now;
    for (const auto& [where, what] : issues) now[zoneFileOf(where)].emplace_back(where, what);
    for (const auto& [file, list] : now) {
        const size_t allowed = listed.count(file) ? listed.at(file) : 0;
        if (list.size() <= allowed) continue;
        for (const auto& [where, what] : list) {
            ADD_FAILURE() << where << ": " << what << " (" << allowed << " allowed in story/tests/cross_panel_debt.txt): lower the left panel's first box or raise the right one's";
        }
    }
    for (const auto& [file, n] : listed) {
        const size_t have = now.count(file) ? now.at(file).size() : 0;
        if (have < n) std::cout << "[cross_panel_debt] " << file << ": " << have << " now, " << n << " listed: delete " << (n - have) << " line(s)\n";
    }
}
