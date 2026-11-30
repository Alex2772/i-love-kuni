// Kuni's thoughts while nobody can see her (interlude III «Невидимка») are clouds that belong to nobody in the picture.
// Reader wave 1 C (reports/reader-review/full-w1-C.md): a tail from her thought to the cat or to his face gives the
// thought to them. Checked on every click of every branch, with the crop the game uses.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>

#include "SharedWalk.h"

#include <memory>
#include <set>

namespace {

/**
 * Kuni's thought on art that doesn't draw her (she is invisible, or off-frame) must not point its tail at someone who
 * is drawn: the reader gives the thought to that head. Reader review w1-C (Inv3Centimetre): «только попробуй.» with a
 * tail to the cat read as the cat's, «секунда. что делать?» with a tail to his face as his. Her invisible thoughts are
 * clouds without a tail (`.noTail`), at the edge of the frame.
 */
struct InvisibleThoughtCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::set<AString> reported;
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    AString errorOf(const kn::Panel& p, const kn::Bubble& b) const {
        if (b.speaker != "kuni" || b.kind != kn::BubbleKind::THOUGHT || b.noTail) return {};
        const auto art = state->art(kn::ImageCache::key(p.bg, p.tone));
        if (!art || !art->layout) return {};
        const auto& anchors = art->layout->anchors;
        if (anchors.contains("kuni")) return {};   // she is drawn: the tail goes to her
        const auto box = kn::layout::panelBox({ kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT }, p);
        const auto fit = kn::layout::coverFit({}, box.size, art->size, p.focus, p.zoom);
        AOptional<glm::vec2> tail;
        if (b.tailAt) tail = glm::vec2(b.tailAt->x, b.tailAt->y) * box.size;
        else if (auto t = anchors.find(b.target); !b.target.empty() && t != anchors.end()) tail = fit.map(t->second);
        if (!tail) return {};
        for (const auto& [who, head] : anchors) {
            if (glm::distance(fit.map(head), *tail) < 0.15f * box.size.x) {
                return "«" + b.text + "» (" + b.origin + "): Kuni is not drawn in " + p.bg + ", and her thought's tail points at " +
                       who + ": give it `.noTail = true` and put it at the edge of the frame";
            }
        }
        return {};
    }

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            if (p.bg.empty()) continue;
            for (const auto& b : p.bubbles) {
                if (auto e = errorOf(p, b); !e.empty() && state->reported.insert(b.origin).second) return e;
            }
        }
        return {};
    }
};

const size_t INVISIBLE = walk::add("Story.InvisibleKunisThoughtPointsAtNobody", [] { return kn::ExploreCheck(InvisibleThoughtCheck {}); });

}   // namespace

TEST(Story, InvisibleKunisThoughtPointsAtNobody) {
    std::set<AString> seen;
    for (const auto& [entry, r] : walk::reports(INVISIBLE)) {
        for (const auto& e : r.errors) {
            if (seen.insert(AString(e.substr(0, e.find(" after")))).second) ADD_FAILURE() << walk::what(entry) << ": " << e;
        }
    }
}
