// The text of a monitor or a phone chat is read like the bubbles: every row must be whole in the part of the screen the
// panel shows. The engine lays the rows out in that part (kn::layout::visibleTextScreen), this measures them there with
// the game's mono font: a row too long for it is broken or cut, and the story line has to be shorter
// (reader wave 2, full-w2-E #9: «…сейчас поставлю чай и» clipped by the panel edge in 03_memory/04_edge/EdgeEvening.cpp).
#include <gtest/gtest.h>

#include <AUI/Platform/AFontManager.h>

#include <kn/Director.h>
#include <kn/ImageCache.h>
#include <kn/Paths.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>
#include <kn/layout/ScreenFit.h>

#include "infra/SharedWalk.h"

#include <map>
#include <memory>
#include <set>

namespace {

struct ScreenCropCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        _<AFont> mono = AFontManager::inst().getFont(AUrl::file(kn::dataDir().file("fonts").file("AdwaitaMono-Regular.ttf")));
        std::map<AString, AString> checked;   // panel origin + screen -> error
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    AString errorOf(const kn::Panel& p) const {
        const auto& s = *p.screen;
        auto e = state->art(kn::ImageCache::key(p.bg, p.tone));
        // a turned screen or one set by its corners is laid out in its own rectangle, not cropped by the panel
        if (!e || !e->layout || e->layout->screenAngle != 0 || p.screenCorners || !(e->layout->screen || p.screenArea)) return {};
        const auto sc = p.screenArea ? glm::vec4(p.screenArea->x, p.screenArea->y, p.screenArea->w, p.screenArea->h)
                                     : *e->layout->screen;
        const glm::vec2 pageSize(kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT);
        const auto panel = kn::layout::panelBox(pageSize, p);
        const auto fit = kn::layout::coverFit({}, panel.size, e->size, p.focus, p.zoom);
        const kn::layout::Box screen { fit.map({ sc.x, sc.y }), glm::vec2(sc.z, sc.w) * fit.size };
        const auto visible = kn::layout::visibleTextScreen(s, screen, panel.size);
        return kn::layout::textScreenOverflowError(s, visible.size, state->mono);
    }

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            if (!p.screen || p.bg.empty()) continue;
            if (p.screen->kind != kn::ScreenKind::EDITOR && p.screen->kind != kn::ScreenKind::TERMINAL) continue;
            AString key = p.origin + "|" + p.bg;
            for (const auto& l : p.screen->lines) key += "|" + l;
            auto it = state->checked.find(key);
            if (it == state->checked.end()) it = state->checked.emplace(key, errorOf(p)).first;
            if (!it->second.empty()) return p.origin + " (" + p.bg + "): " + it->second;
        }
        return {};
    }
};

const size_t SCREEN_CROP = walk::add("Story.ScreenRowsAreWholeInTheVisiblePart", [] {
    static const ScreenCropCheck check;
    return kn::ExploreCheck(check);
});

}   // namespace

TEST(Story, ScreenRowsAreWholeInTheVisiblePart) {
    for (const auto& [entry, r] : walk::reports(SCREEN_CROP)) {
        std::set<AString> seen;
        for (const auto& e : r.errors) {
            auto head = AString(e.substr(0, e.find(" after")));
            if (seen.insert(head).second) ADD_FAILURE() << walk::what(entry) << ": " << e;
        }
    }
}
