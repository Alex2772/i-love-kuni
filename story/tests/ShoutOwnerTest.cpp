// A shout belongs to the face in the frame: the spiky SHOUT has no tail a reader follows, so when its speaker is not
// drawn in the art at all and another marked head is in the crop, the reader gives the shout to that face. Reader wave
// 1 G/H (reports/reader-review/full-w1-G.md #5, full-w1-H.md #3): his «НЕ НАЗЫВАЙ МЕНЯ ТАК» on Kuni's close-up
// (kuni_door) and over her phone (phone_irl_kuni) read as hers. The fix is his own reaction frame (papik_face*_shout).
// Checked on every click of every branch, with the crop the game uses (kn::layout::coverFit on the reference page).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>

#include "SharedWalk.h"

#include <algorithm>
#include <memory>
#include <string_view>
#include <utility>
#include <set>

namespace {

struct ShoutOwnerCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::set<AString> reported;   // origin of the line: one error per line, not per branch
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    /// Empty if the shout may stand on this panel, otherwise why not.
    AString errorOf(const kn::Panel& p, const kn::Bubble& b) const {
        if (b.kind != kn::BubbleKind::SHOUT || b.speaker.empty()) return {};
        const auto art = state->art(kn::ImageCache::key(p.bg, p.tone));
        if (!art || !art->layout) return {};
        const auto& anchors = art->layout->anchors;
        if (anchors.find(b.speaker) != anchors.end()) return {};   // he is drawn: SpeakerIsInTheFrameOfHisLine checks the crop
        const auto box = kn::layout::panelBox({ kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT }, p);
        const auto fit = kn::layout::coverFit({}, box.size, art->size, p.focus, p.zoom);
        for (const auto& [who, head] : anchors) {
            const auto at = fit.map(head);
            if (at.x >= 0 && at.y >= 0 && at.x <= box.size.x && at.y <= box.size.y) {
                return "«" + b.text + "» (a shout of " + b.speaker + ", " + b.origin + ") stands on " + p.bg + ", which shows " +
                       who + " and not " + b.speaker + ": the shout reads as " + who + "'s; give it a frame of its speaker";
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

const size_t SHOUT = walk::add("Story.ShoutStandsOnItsSpeaker", [] { return kn::ExploreCheck(ShoutOwnerCheck {}); });

}   // namespace

/**
 * A SHOUT of someone who is not in the art must not stand on another character's face (docs/STORY_API.md «Порядок
 * баблов: читаемость кадра»): a reaction frame of the one who shouts, or a crop with nobody's head in it.
 */
TEST(Story, ShoutStandsOnItsSpeaker) {
    std::set<AString> seen;
    for (const auto& [entry, r] : walk::reports(SHOUT)) {
        for (const auto& e : r.errors) {
            if (seen.insert(AString(e.substr(0, e.find(" after")))).second) ADD_FAILURE() << walk::what(entry) << ": " << e;
        }
    }
}
