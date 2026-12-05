// A line belongs to the face in the frame: when the art marks the speaker's head (data/img/<id>.json anchors), but the
// panel's crop cuts the speaker out and shows another marked head instead, the reader gives the line to the face he
// sees. Reader wave 1 D (reports/reader-review/full-w1-D.md, item 1): «Две недели вместе… / А я ебашил как лошадь» on a
// close-up of Kuni's «:3» out of floor_talk read as her lines. Checked on every click of every branch, with the crop the
// game uses (kn::layout::coverFit on the reference page).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>

#include "SharedWalk.h"

#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

struct SpeakerInFrameCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::set<AString> reported;   // origin of the line: one error per line, not per branch
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    /// Empty if the line may stand on this panel, otherwise why not.
    AString errorOf(const kn::Panel& p, const kn::Bubble& b) const {
        if (b.speaker.empty() || b.kind == kn::BubbleKind::NARRATION || b.kind == kn::BubbleKind::SFX) return {};
        const auto art = state->art(kn::ImageCache::key(p.bg, p.tone));
        if (!art || !art->layout) return {};
        const auto& anchors = art->layout->anchors;
        const auto own = anchors.find(b.speaker);
        if (own == anchors.end()) return {};   // the speaker is not drawn in this art: an off-screen voice is fine
        const auto box = kn::layout::panelBox({ kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT }, p);
        const auto fit = kn::layout::coverFit({}, box.size, art->size, p.focus, p.zoom);
        const auto inside = [&](glm::vec2 frac) {
            const auto at = fit.map(frac);
            return at.x >= 0 && at.y >= 0 && at.x <= box.size.x && at.y <= box.size.y;
        };
        if (inside(own->second)) return {};
        for (const auto& [who, head] : anchors) {
            if (who != b.speaker && inside(head)) {
                return "«" + b.text + "» (" + b.speaker + ", " + b.origin + ") stands on a crop of " + p.bg + " that shows " +
                       who + " and cuts " + b.speaker + " out: move the focus to the speaker or put the line on a frame of him";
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

const size_t SPEAKER = walk::add("Story.SpeakerIsInTheFrameOfHisLine", [] { return kn::ExploreCheck(SpeakerInFrameCheck {}); });

}   // namespace

namespace {

/// story/tests/speaker_frame_debt.txt: `<file> <count>` — how many such lines a scene file still has (counted per file,
/// so a line moved inside the file does not break the test). A reaction shot of the listener under a line that cannot
/// be hers is the author's call; a file over its count has a new one to look at.
std::map<std::string, size_t> readDebt() {
    std::map<std::string, size_t> debt;
    std::filesystem::path root = std::filesystem::current_path();
    while (!std::filesystem::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::ifstream f(root / "story" / "tests" / "speaker_frame_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (l.empty() || l[0] == '#') continue;
        std::istringstream ss(l);
        std::string file;
        size_t count = 0;
        if (ss >> file >> count) debt[file] = count;
    }
    return debt;
}

}   // namespace

/**
 * A speaker whose head the art marks must not be cropped out of the panel of his line while another marked head stays
 * in (docs/STORY_API.md «Порядок баблов: читаемость кадра»). The fix is a crop on the speaker or another frame.
 */
TEST(Story, SpeakerIsInTheFrameOfHisLine) {
    std::set<AString> seen;
    std::map<std::string, std::vector<AString>> byFile;
    for (const auto& [entry, r] : walk::reports(SPEAKER)) {
        for (const auto& e : r.errors) {
            auto head = AString(e.substr(0, e.find(" after")));
            if (!seen.insert(head).second) continue;
            // the origin is «story/src/story/03_memory/02_locked/Vera.cpp:65»: the file is the unit of the debt
            const auto from = head.find("story/src/");
            const auto colon = head.find(':', from);
            const std::string file = from == AString::NPOS ? "?" : head.substr(from, colon - from).toStdString();
            byFile[file].push_back(walk::what(entry) + ": " + e);
        }
    }
    const auto debt = readDebt();
    for (const auto& [file, errors] : byFile) {
        const auto allowed = debt.contains(file) ? debt.at(file) : 0;
        if (errors.size() <= allowed) continue;
        for (const auto& e : errors) ADD_FAILURE() << e << "  [" << file << ": " << errors.size() << " > " << allowed << " in speaker_frame_debt.txt]";
    }
}
