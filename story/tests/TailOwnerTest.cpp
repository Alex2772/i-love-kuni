// A hand-chosen tail (`tailAt`) points at the one who speaks. Reader wave w2-B (reports/reader-review/full-w2-B.md,
// items 1 and 6): Kuni's «…не знаю. помню.» had its tail in Papik's open mouth, Barsuk's «не-е. вообще нет. я…» pointed
// at Papik and Kuni. The engine aims an automatic tail at the speaker's head itself; a `tailAt` written by hand (or by
// `--edit`) is not checked by anything else, and after a crop or a bubble moves it can end up on another face.
// Checked on every click of every branch, with the crop the game uses (kn::layout::coverFit on the reference page) and
// the heads marked in data/img/<id>.json.
#include <gtest/gtest.h>

#include <AUI/Platform/AFontManager.h>
#include <kn/Director.h>
#include <kn/Paths.h>
#include <kn/layout/BubbleText.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>

#include "HandTail.h"
#include "SharedWalk.h"

#include <glm/glm.hpp>

#include <filesystem>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

/// The tip is «on» a head when it is this close to it (fractions of the panel height): about a face.
constexpr float ON_HEAD = 0.14f;

struct TailOwnerCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::set<AString> reported;   // one error per line, not per branch
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    /// Empty if the tail of the line may point where it points, otherwise why not.
    AString errorOf(const kn::Panel& p, const kn::Bubble& b) const {
        if (!b.tailAt || b.noTail || b.speaker.empty() || !b.target.empty()) return {};
        if (b.kind == kn::BubbleKind::NARRATION || b.kind == kn::BubbleKind::SFX) return {};
        const auto art = state->art(kn::ImageCache::key(p.bg, p.tone));
        if (!art || !art->layout) return {};
        const auto& anchors = art->layout->anchors;
        const auto own = anchors.find(b.speaker);
        if (own == anchors.end()) return {};   // the speaker is not drawn here: his tail points where the author says
        const auto box = kn::layout::panelBox({ kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT }, p);
        const auto fit = kn::layout::coverFit({}, box.size, art->size, p.focus, p.zoom);
        const glm::vec2 tip { b.tailAt->x * box.size.x, b.tailAt->y * box.size.y };
        const float onHead = ON_HEAD * box.size.y;
        const float toOwn = glm::distance(tip, glm::vec2(fit.map(own->second)));
        for (const auto& [who, head] : anchors) {
            if (who == b.speaker) continue;
            const float toOther = glm::distance(tip, glm::vec2(fit.map(head)));
            if (toOther < onHead && toOther < toOwn * 0.5f) {
                return "«" + b.text + "» (" + b.speaker + ", " + b.origin + "): its tailAt points at " + who + " on " + p.bg +
                       ", not at " + b.speaker + ": aim the tail at the speaker or drop tailAt";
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

const size_t TAIL = walk::add("Story.HandTailPointsAtItsSpeaker", [] { return kn::ExploreCheck(TailOwnerCheck {}); });

/// What the layout of a panel depends on: its frame, its art crop and its lines.
AString keyOf(const kn::Panel& p) {
    auto n = [](float v) { return AString::number(int(v * 1000)); };
    AString k = n(p.rect.x) + "," + n(p.rect.y) + "," + n(p.rect.w) + "," + n(p.rect.h) + "|" + p.bg + "|" +
                AString::number(int(p.tone)) + "|" + n(p.focus.x) + "," + n(p.focus.y) + "," + n(p.zoom);
    for (const auto& b : p.bubbles) {
        k += "|" + AString::number(int(b.kind)) + "," + b.speaker + "," + b.target + "," + (b.at ? n(b.at->x) + ";" + n(b.at->y) : AString("-")) +
             (b.tailAt ? n(b.tailAt->x) + ";" + n(b.tailAt->y) : AString("-")) + "," + b.text;
    }
    return k;
}

/// Where a drawn tail ends, roughly (panel px): it leaves the box `box` toward `aim` and reaches a little past the box
/// edge (kn::ui::render bubbles cap its length at a few letters), never past the aim itself.
glm::vec2 tailTip(const kn::layout::Box& box, glm::vec2 aim, float reach) {
    const glm::vec2 center = box.pos + box.size * 0.5f;
    const glm::vec2 d = aim - center;
    const float len = glm::length(d);
    if (len < 1.f) return center;
    const glm::vec2 dir = d / len;
    const glm::vec2 half = box.size * 0.5f;
    const float toEdge = glm::min(std::abs(dir.x) > 1e-4f ? half.x / std::abs(dir.x) : 1e9f,
                                  std::abs(dir.y) > 1e-4f ? half.y / std::abs(dir.y) : 1e9f);
    return center + dir * glm::min(len, toEdge + reach);
}

/// Every tail of a line, automatic or by hand, ends nearer the speaker's head than any other marked head in the panel
/// (reader review w3 F #9, E #5, E #10: Kuni's «…ладно.», «понятно.», «Я тебя люблю.», «…ты чего?» pointed away from her,
/// at his hand, his hair or the empty corridor, because a head mark was off or the line stood by the other figure).
struct TailNearestCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        kn::layout::BubbleFonts fonts;
        std::set<AString> reported;
        std::set<AString> checked;   // panels already laid out: a panel is the same on every click that shows it
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    TailNearestCheck() {
        state->fonts = kn::layout::BubbleFonts::load(kn::layout::REF_WIDTH);
    }

    AString errorOf(const kn::Panel& p, const kn::layout::PanelLayout& l, size_t i) const {
        const auto& b = p.bubbles[i];
        if (b.noTail || b.speaker.empty() || b.kind == kn::BubbleKind::NARRATION || b.kind == kn::BubbleKind::SFX) return {};
        // a tail placed by hand ends at its handle, the author's choice (TailOwner checks whose head it is)
        if (kn::layout::tailsOffPanel(b) || kn::test::tailByHand(p, i) || !l.bubbles[i].tail) return {};
        const auto& owner = b.target.empty() ? b.speaker : b.target;
        const auto own = l.heads.find(owner);
        if (own == l.heads.end()) return {};   // the speaker is not drawn here: the tail points where the author says
        const auto inside = [&](glm::vec2 h) { return h.x >= 0 && h.y >= 0 && h.x <= l.rect.size.x && h.y <= l.rect.size.y; };
        if (!inside(own->second)) return {};
        const glm::vec2 tip = tailTip(l.bubbles[i].box, *l.bubbles[i].tail, l.rect.size.y * 0.08f);
        const float toOwn = glm::distance(tip, own->second);
        for (const auto& [who, head] : l.heads) {
            if (who == owner || !inside(head)) continue;
            if (glm::distance(tip, head) < toOwn) {
                return "«" + b.text + "» (" + b.speaker + ", " + b.origin + "): its tail ends nearer " + who + " than " + owner +
                       " on " + p.bg + ": put the line by its speaker, aim the tail (tailAt) or fix the head marks";
            }
        }
        return {};
    }

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            if (p.bg.empty() || p.vn || p.bubbles.empty()) continue;
            if (!state->checked.insert(keyOf(p)).second) continue;
            const auto l = kn::layout::layoutPanel(
                p, [&](const kn::Bubble& b, float panelWidth, float pageWidth) { return kn::layout::measureBubble(b, state->fonts, panelWidth, pageWidth).size; },
                state->art);
            for (size_t i = 0; i < p.bubbles.size() && i < l.bubbles.size(); ++i) {
                if (auto e = errorOf(p, l, i); !e.empty() && state->reported.insert(p.bubbles[i].origin).second) return e;
            }
        }
        return {};
    }
};

const size_t NEAREST = walk::add("Story.TailEndsNearestItsSpeaker", [] { return kn::ExploreCheck(TailNearestCheck {}); });

/// story/tests/tail_owner_debt.txt: `<file> <count>` — how many such tails a scene file still has (per file, so a line
/// moved inside the file does not break the test). A file over its count has a new one to look at.
std::map<std::string, size_t> readDebt(const char* name = "tail_owner_debt.txt") {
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

}   // namespace

namespace {

/// The errors of check `id`, by scene file, against the debt file `debtName`: a file over its count fails.
void expectWithinDebt(size_t id, const char* debtName) {
    std::set<AString> seen;
    std::map<std::string, std::vector<AString>> byFile;
    for (const auto& [entry, r] : walk::reports(id)) {
        for (const auto& e : r.errors) {
            const auto head = AString(e.substr(0, e.find(" after")));
            if (!seen.insert(head).second) continue;
            const auto from = head.find("story/src/");
            const auto colon = head.find(':', from);
            const std::string file = from == AString::NPOS ? "?" : head.substr(from, colon - from).toStdString();
            byFile[file].push_back(walk::what(entry) + ": " + head);
        }
    }
    const auto debt = readDebt(debtName);
    for (const auto& [file, errors] : byFile) {
        const auto allowed = debt.contains(file) ? debt.at(file) : 0;
        if (errors.size() <= allowed) continue;
        for (const auto& e : errors) ADD_FAILURE() << e << "  [" << file << ": " << errors.size() << " > " << allowed << " in " << debtName << "]";
    }
    if (std::getenv("KN_PRINT_DEBT")) {
        for (const auto& [file, errors] : byFile) std::cout << debtName << ": " << file << " " << errors.size() << "\n";
    }
}

}   // namespace

/**
 * A `tailAt` must not land on another marked head while the speaker's head is far from it (docs/STORY_API.md «Порядок
 * баблов: читаемость кадра»): the reader gives the line to the face the tail touches.
 */
TEST(Story, HandTailPointsAtItsSpeaker) { expectWithinDebt(TAIL, "tail_owner_debt.txt"); }

/// Every tail ends nearer its speaker's head than any other marked head (TailNearestCheck); story/tests/tail_nearest_debt.txt
/// holds the files that still have such tails.
TEST(Story, TailEndsNearestItsSpeaker) { expectWithinDebt(NEAREST, "tail_nearest_debt.txt"); }
