// A thought cloud belongs to the face in the frame. When the thinker is not drawn in the art at all (his voice over a
// frame of someone else, Kuni invisible in interlude III) and the crop shows exactly one other marked head, the reader
// gives the cloud to that face: reader waves w1-C and w2-C (reports/reader-review/full-w2-C.md, items 1, 2, 8) read his
// «Капот я крашу третий месяц…» as Irina's, his «Она работает. А я стою тут…» as Yara's and Kuni's «только попробуй»
// as the cat's. Speech is not checked: its tail points off the frame. SpeakerInFrameTest covers a thinker who is drawn
// but cropped out; this one covers a thinker who is not drawn.
// Story.ThoughtHasItsThinker: the same cloud on a crop with no marked face at all is nobody's, and the neighbour frame
// gives it away: w3-C read «Капот я крашу…» on the hood alone, next to Irina's close-up, as hers a third time. An
// explicit `.tailAt` names the place of a thinker the art can't draw (Kuni invisible: the drop, the cable) and passes.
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

/// What a thought cloud stands with on its crop: the marked heads in the frame other than the thinker. Empty optional when
/// the line is not a thought of someone undrawn (speech, the thinker drawn, a trail off the frame, art without layout).
AOptional<AVector<AString>> facesAround(const kn::layout::ArtLookup& lookup, const kn::Panel& p, const kn::Bubble& b) {
    if (b.speaker.empty() || b.kind != kn::BubbleKind::THOUGHT) return std::nullopt;
    if (kn::layout::tailsOffPanel(b)) return std::nullopt;   // the trail leaves the frame: the thinker is off it (ch1/Dawn, her doorway)
    if (p.vn) return std::nullopt;   // a VN text box: no trail, the name plate says whose it is
    // a sprite of the thinker is drawn over the art (`layer({ .as = kuni })`): the cloud is by her
    if (std::ranges::any_of(p.layers, [&](const auto& l) { return l.as == b.speaker; })) return std::nullopt;
    const auto art = lookup(kn::ImageCache::key(p.bg, p.tone));
    if (!art || !art->layout) return std::nullopt;
    const auto& anchors = art->layout->anchors;
    if (anchors.contains(b.speaker)) return std::nullopt;   // drawn: SpeakerInFrameTest decides
    // papik (Kuni's world) and he (IRL) are one man: his thought over his own IRL face is his. «лень» (ch4Doubt) is his
    // own inner voice, its clouds are his thoughts by design (author 2026-11-25): over his face they are read right
    const auto same = [&](const AString& who) {
        return (b.speaker == "papik" && who == "he") || (b.speaker == "he" && who == "papik") ||
               (b.speaker == "laziness" && (who == "papik" || who == "he"));
    };
    if (std::ranges::any_of(anchors, [&](const auto& a) { return same(a.first); })) return std::nullopt;
    const auto box = kn::layout::panelBox({ kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT }, p);
    const auto fit = kn::layout::coverFit({}, box.size, art->size, p.focus, p.zoom);
    AVector<AString> seen;
    for (const auto& [who, head] : anchors) {
        const auto at = fit.map(head);
        if (at.x >= 0 && at.y >= 0 && at.x <= box.size.x && at.y <= box.size.y) seen.push_back(who);
    }
    return seen;
}

/// `errorOf(faces, panel, bubble)`: empty if the cloud may stand there, otherwise what the reader does with it.
template <typename ErrorOf>
struct CloudCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::set<AString> reported;   // origin of the line: one error per line, not per branch
    };
    std::shared_ptr<State> state = std::make_shared<State>();
    ErrorOf errorOf;

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            if (p.bg.empty()) continue;
            for (const auto& b : p.bubbles) {
                const auto faces = facesAround(state->art, p, b);
                if (!faces) continue;
                if (auto e = errorOf(*faces, p, b); !e.empty() && state->reported.insert(b.origin).second) return e;
            }
        }
        return {};
    }
};

/// exactly one other face in the frame: the cloud is read as that face's
constexpr auto onSomeoneElsesFace = [](const AVector<AString>& faces, const kn::Panel& p, const kn::Bubble& b) -> AString {
    if (faces.size() != 1) return {};   // nobody to give it to, or several faces: the tail-less cloud is nobody's
    return "«" + b.text + "» (" + b.speaker + "'s thought, " + b.origin + ") stands alone with " + faces.front() +
           " on a crop of " + p.bg + ": put it on a frame without her face, or make it a box";
};

/// no face at all and no `.tailAt` naming where the thinker is: the cloud floats, the neighbour frame takes it.
/// A `.join`ed cloud is the rest of its chain: the author's chains have one trail, from the first cloud
constexpr auto withoutAThinker = [](const AVector<AString>& faces, const kn::Panel& p, const kn::Bubble& b) -> AString {
    if (!faces.empty() || b.tailAt || b.join) return {};
    return "«" + b.text + "» (" + b.speaker + "'s thought, " + b.origin + ") stands on a crop of " + p.bg +
           " with no face: put it on the thinker's own face, give the trail a `.tailAt` to where the thinker is, or make it a box";
};

const size_t THOUGHT = walk::add("Story.ThoughtIsNotOnSomeoneElsesFace", [] { return kn::ExploreCheck(CloudCheck { .errorOf = onSomeoneElsesFace }); });
const size_t FACELESS = walk::add("Story.ThoughtHasItsThinker", [] { return kn::ExploreCheck(CloudCheck { .errorOf = withoutAThinker }); });

/// `<file> <count>` per line, counted per file (see speaker_frame_debt.txt).
std::map<std::string, size_t> readDebt(const char* name) {
    std::map<std::string, size_t> debt;
    std::filesystem::path root = std::filesystem::current_path();
    while (!std::filesystem::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::ifstream f(root / "story" / "tests" / name);
    for (std::string l; std::getline(f, l);) {
        if (l.empty() || l[0] == '#') continue;
        std::istringstream ss(l);
        std::string file;
        size_t count = 0;
        if (ss >> file >> count) debt[file] = count;
    }
    return debt;
}

/// The errors of one check grouped by file, failed where a file has more than its debt.
void expectWithinDebt(size_t check, const char* debtFile) {
    std::set<AString> seen;
    std::map<std::string, std::vector<AString>> byFile;
    for (const auto& [entry, r] : walk::reports(check)) {
        for (const auto& e : r.errors) {
            auto head = AString(e.substr(0, e.find(" after")));
            if (!seen.insert(head).second) continue;
            const auto from = head.find("story/src/");
            const auto colon = head.find(':', from);
            const std::string file = from == AString::NPOS ? "?" : head.substr(from, colon - from).toStdString();
            byFile[file].push_back(walk::what(entry) + ": " + e);
        }
    }
    const auto debt = readDebt(debtFile);
    for (const auto& [file, errors] : byFile) {
        const auto allowed = debt.contains(file) ? debt.at(file) : 0;
        if (errors.size() <= allowed) continue;
        for (const auto& e : errors) ADD_FAILURE() << e << "  [" << file << ": " << errors.size() << " > " << allowed << " in " << debtFile << "]";
    }
}

}   // namespace

/**
 * A thought of someone who is not drawn must not stand on a frame that shows exactly one other marked face
 * (docs/STORY_API.md «Порядок баблов: читаемость кадра»). The fix is a frame without that face, or a narration box.
 */
TEST(Story, ThoughtIsNotOnSomeoneElsesFace) { expectWithinDebt(THOUGHT, "thought_owner_debt.txt"); }

/**
 * Nor on a frame with no face at all, unless its trail names the thinker's place (`.tailAt`): a floating cloud is given
 * to the face on the next frame (w3-C, «Капот я крашу…» on the hood beside Irina). The fix is the thinker's own face.
 */
TEST(Story, ThoughtHasItsThinker) { expectWithinDebt(FACELESS, "faceless_thought_debt.txt"); }
