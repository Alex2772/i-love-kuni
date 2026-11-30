// A line of someone who is not drawn gets no tail (PageLayout: a tail points at a marked head), so on a frame that shows
// exactly one other marked face the reader gives the tailless balloon to that face. Reader waves w2-D #16 and w3-D
// (reports/reader-review/full-w3-D.md, items 2 and 7): his «Да. Извини. Уснул.» and «Там кто-то живёт?» on Nika's
// video call, his «Ага. Вижу.» and «Кот мне в ухо дул» on the kitchen frames of Kuni alone read as theirs.
// ThoughtOwnerTest checks the same for thought clouds; SpeakerInFrameTest a speaker who is drawn but cropped out. The fix:
// his own frame, or `.tailAt` past the border (kn::layout::offPanelTail: a voice from off the frame).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>

#include "SharedWalk.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

/// The one other marked face a tailless line of an undrawn speaker stands with, if there is exactly one.
AOptional<AString> loneOtherFace(const kn::layout::ArtLookup& lookup, const kn::Panel& p, const kn::Bubble& b) {
    if (b.speaker.empty() || b.tailAt || b.noTail || !b.target.empty()) return std::nullopt;
    if (b.kind == kn::BubbleKind::NARRATION || b.kind == kn::BubbleKind::SFX || b.kind == kn::BubbleKind::THOUGHT) return std::nullopt;
    const auto art = lookup(kn::ImageCache::key(p.bg, p.tone));
    if (!art || !art->layout) return std::nullopt;
    const auto& anchors = art->layout->anchors;
    if (anchors.contains(b.speaker)) return std::nullopt;   // drawn: his tail points at him
    // papik (Kuni's world) and he (IRL) are one man
    const auto same = [&](const AString& who) { return (b.speaker == "papik" && who == "he") || (b.speaker == "he" && who == "papik"); };
    if (std::ranges::any_of(anchors, [&](const auto& a) { return same(a.first); })) return std::nullopt;
    const auto box = kn::layout::panelBox({ kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT }, p);
    const auto fit = kn::layout::coverFit({}, box.size, art->size, p.focus, p.zoom);
    AVector<AString> seen;
    for (const auto& [who, head] : anchors) {
        const auto at = fit.map(head);
        if (at.x >= 0 && at.y >= 0 && at.x <= box.size.x && at.y <= box.size.y) seen.push_back(who);
    }
    if (seen.size() != 1) return std::nullopt;   // nobody to give it to, or several faces
    return seen.front();
}

struct OffFrameVoiceCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::set<AString> reported;   // origin of the line: one error per line, not per branch
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            if (p.bg.empty()) continue;
            for (const auto& b : p.bubbles) {
                const auto face = loneOtherFace(state->art, p, b);
                if (!face || !state->reported.insert(b.origin).second) continue;
                return "«" + b.text + "» (" + b.speaker + ", " + b.origin + ") has no tail and stands alone with " + *face +
                       " on a crop of " + p.bg + ": put it on the speaker's own frame or give it a `.tailAt` past the border";
            }
        }
        return {};
    }
};

const size_t VOICE = walk::add("Story.OffFrameVoiceIsNotOnSomeoneElsesFace", [] { return kn::ExploreCheck(OffFrameVoiceCheck {}); });

/// story/tests/off_frame_voice_debt.txt: `<file> <count>`, counted per file (as speaker_frame_debt.txt).
std::map<std::string, size_t> readDebt() {
    std::map<std::string, size_t> debt;
    std::filesystem::path root = std::filesystem::current_path();
    while (!std::filesystem::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::ifstream f(root / "story" / "tests" / "off_frame_voice_debt.txt");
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
 * A spoken line of someone the art does not draw must not stand tailless on a frame that shows exactly one other marked
 * face (docs/STORY_API.md «Порядок баблов: читаемость кадра»): the reader gives it to that face.
 */
TEST(Story, OffFrameVoiceIsNotOnSomeoneElsesFace) {
    std::set<AString> seen;
    std::map<std::string, std::vector<AString>> byFile;
    for (const auto& [entry, r] : walk::reports(VOICE)) {
        for (const auto& e : r.errors) {
            auto head = AString(e.substr(0, e.find(" after")));
            if (!seen.insert(head).second) continue;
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
        for (const auto& e : errors) ADD_FAILURE() << e << "  [" << file << ": " << errors.size() << " > " << allowed << " in off_frame_voice_debt.txt]";
    }
}
