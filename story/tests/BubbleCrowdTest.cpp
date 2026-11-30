// Can the reader read every panel in one go, in the order the script means? The rule is docs/STORY_API.md «Порядок
// баблов: читаемость кадра»; this file is its detector over the whole game (story::start() and every KN_SANDBOX, every
// branch, the final state of every page). It lays the pages out with the game's own code (kn::layout::layoutPanel on
// the reference page, real fonts, art hints) and finds:
//   OVERLAP  two text boxes lie on top of each other, in one panel or across a panel border (the hand-placed ones too),
//            or a later balloon as drawn (its oval is bigger than its box) hides the lines of an earlier one;
//   FACE     a text box covers a head marked in the art (data/img/<id>.json anchors);
//   CROWD    more clouds in a panel than the hand-made baseline (prologue, ch1, ch2) ever puts into a panel of its size;
//   ORDER    the manga reading order of the boxes is not the script order (hand-placed panels too);
//   UNSURE   the order holds for the standard reader but not for a stricter or laxer one (LEVEL ×0.6 / ×1.4): the
//            reader has to guess which box is next;
//   TAIL     a tail longer than LONG_TAIL of the panel: the box sits at one edge and its tail runs across the art to a
//            head or a border far away, a stripe through the picture (the author, 2026-11-14). Put the box by its speaker
//            (or by the border its off-frame voice comes from).
//   WIDE     a text box (speech, thought, narration, shout) at least WIDE_BOX of the page wide: a banner across the art,
//            not a manga column (the author, 2026-11-15). Narrower `.width` with more lines, two boxes, or a tall narrow
//            plate at a panel edge.
//   GLUE     one speaker's balloons in a row in one panel whose ovals touch but are drawn as two outlines (join them,
//            `.join = true`, the tail `.tailAt` the earlier balloon's centre). A `.join` with a gap is a pause, not a bug
//            (ch7/Balcony «ну ты понял.», the author's СКЛЕЙКА, w17).
//   NARROW   a column so narrow that STARVED_RUN lines in a row hold at most STARVED_LETTERS letters each: the reader
//            spells it letter by letter («я / н- / е / т- / о», ch6/Crisis, the author 2026-11-21). A narrow vertical
//            box with broken words is the manga look the author wants («коло- / коль- / чик не / зве- / нит»): only
//            the letter-per-line column is a bug. Widen it a little, or give the line a bigger panel or page.
// The fix is always typographic: move the boxes, split the panel, add a panel or a page; never number the boxes.
//
// KN_LANG=en lays the pages out in English (the debt list is for the Russian text).
// Story.BubbleReadabilityReport always passes; KN_BUBBLE_REPORT=<file.md> writes the table per part and every offender
// (file:line of the line in the script). Story.BubblesReadableOrListed fails on an offender that is not in
// story/tests/bubble_crowd_debt.txt and on a listed one that is fixed (counted per kind and file, so moving lines does
// not break it). KN_BUBBLE_DEBT=<file> writes the current list in the debt format.
#include <gtest/gtest.h>

#include <AUI/Platform/AFontManager.h>
#include <AUI/Util/kAUI.h>

#include <kn/Director.h>
#include <kn/Lang.h>
#include <kn/Paths.h>
#include <kn/Resources.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/BubbleText.h>
#include <kn/layout/PageLayout.h>

#include "HandTail.h"
#include "SharedWalk.h"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string_view>
#include <tuple>
#include <vector>

namespace {

namespace fs = std::filesystem;
using kn::layout::Box;

enum class Kind { OVERLAP, FACE, CROWD, ORDER, UNSURE, TAIL, WIDE, NARROW, GLUE };
constexpr std::array KINDS = { Kind::OVERLAP, Kind::FACE, Kind::CROWD, Kind::ORDER, Kind::UNSURE, Kind::TAIL, Kind::WIDE, Kind::NARROW, Kind::GLUE };

/// the longest tail, from the box to its tip, as a share of the panel's longer side
constexpr float LONG_TAIL = 0.35f;
/// the widest text box, as a share of the page width
constexpr float WIDE_BOX = 0.5f;
/// NARROW: this many lines in a row of at most STARVED_LETTERS letters
constexpr size_t STARVED_RUN = 3;
constexpr size_t STARVED_LETTERS = 2;

/// Letters (Latin, Cyrillic, digits) in a line of UTF-8 text: hyphens, punctuation, spaces and quotes don't count.
constexpr size_t lettersIn(std::string_view line) {
    size_t n = 0;
    for (size_t i = 0; i < line.size();) {
        const auto c = static_cast<unsigned char>(line[i]);
        const size_t len = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
        char32_t cp = len == 1 ? c : len == 2 ? c & 0x1F : len == 3 ? c & 0x0F : c & 0x07;
        for (size_t k = 1; k < len && i + k < line.size(); ++k) cp = (cp << 6) | (static_cast<unsigned char>(line[i + k]) & 0x3F);
        const bool ascii = (cp >= U'a' && cp <= U'z') || (cp >= U'A' && cp <= U'Z') || (cp >= U'0' && cp <= U'9');
        if (ascii || (cp >= 0xC0 && cp <= 0x24F && cp != 0xD7 && cp != 0xF7) || (cp >= 0x400 && cp <= 0x4FF) || cp == 0x25A0) ++n;   // ■: a censored name
        i += len;
    }
    return n;
}
static_assert(lettersIn("н-") == 1 && lettersIn("чик не") == 5 && lettersIn("«ок»…") == 2);

/// The longest run of lines with at most STARVED_LETTERS letters.
size_t starvedRun(const std::vector<AString>& lines) {
    size_t run = 0, best = 0;
    for (const auto& l : lines) {
        run = lettersIn(l.toStdString()) <= STARVED_LETTERS ? run + 1 : 0;
        best = std::max(best, run);
    }
    return best;
}

constexpr const char* nameOf(Kind k) {
    switch (k) {
        case Kind::OVERLAP: return "OVERLAP";
        case Kind::FACE: return "FACE";
        case Kind::CROWD: return "CROWD";
        case Kind::ORDER: return "ORDER";
        case Kind::UNSURE: return "UNSURE";
        case Kind::TAIL: return "TAIL";
        case Kind::WIDE: return "WIDE";
        case Kind::NARROW: return "NARROW";
        case Kind::GLUE: return "GLUE";
    }
    return "?";
}

/// Kinds the failing test holds to the debt list. UNSURE is in the report only: the stricter/laxer readers are the
/// placer's safety margin, a hand-placed row a few px off level trips them without a reader ever stumbling. GLUE has a
/// test and a debt list of its own (Story.OneSpeakersTouchingBalloonsJoined, both languages at once).
constexpr bool enforced(Kind k) { return k != Kind::UNSURE && k != Kind::GLUE; }

/**
 * The most clouds (a `.join` chain is one cloud, SFX are art) a panel may hold, by the share of the page it takes. Taken
 * from the hand-made baseline (prologue + ch1 + ch2, the report prints its histogram): a panel under a third of the
 * page holds 3 (the baseline never puts more), up to 60% of the page 4 (more: 3 panels of 220), a bigger one 5.
 */
constexpr size_t maxClouds(float pageShare) {
    if (pageShare < 0.3f) return 3;
    if (pageShare < 0.6f) return 4;
    return 5;
}

/// Boxes may touch: a visible overlap is more than this share of the smaller box (bubbleOverlapError uses the same).
constexpr float OVERLAP_SHARE = 0.01f;
/// The lines of one `.join` cloud may touch (a line's leading lies on the next one): more than this share is text on text.
constexpr float JOIN_TEXT_SHARE = 0.15f;
/// …or more than this share of a line's height, whatever the share of the boxes.
constexpr float JOIN_TEXT_LINES = 0.5f;
/// A later balloon is drawn over an earlier one: its oval (bigger than its box, kn::layout::balloonOval) may hide no more
/// than this share of the earlier box's lines. The boxes shrunk to their ink did not touch, the drawn oval still lay on
/// the last line («…на втором этаже?» under «гостей не было ни разу…», ch5/LockedMorning, w14 d p75).
constexpr float TEXT_HIDDEN_SHARE = 0.03f;
/// A head is covered when it is inside the box shrunk by this share of the box on every side (the balloon is an
/// ellipse in the box: its corners are empty).
constexpr float FACE_INSET = 0.2f;

/// "…/story/src/story/ch1/Bell.cpp:30" -> "ch1/Bell.cpp:30"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

/// The part of the story a scene file belongs to, as the reader meets it (folders mix parts: interludes live in the
/// chapters, the edge in ch5, the epilogues in ch7).
std::string partOf(const std::string& origin) {
    const auto dir = origin.substr(0, origin.find('/'));
    const auto file = origin.substr(origin.find('/') + 1);
    if (file.starts_with("Interlude") || file.starts_with("Inv")) return "interludes";
    if (dir == "ch5" && file.starts_with("Edge")) return "edge";
    if (dir == "ch7" && (file.starts_with("Epilogue") || file.starts_with("PseudoEndings"))) return "epilogues";
    if (dir == "ch2" && file.starts_with("Chapter3")) return "ch3";
    if (origin.find('/') == std::string::npos || origin.starts_with("/")) return "?";
    return dir;
}

bool baseline(const std::string& part) { return part == "prologue" || part == "ch1" || part == "ch2"; }

struct Issue {
    Kind kind;
    std::string where;   // file:line of the line in the script (CROWD, ORDER: of the panel)
    std::string what;
    float score = 1;     // how bad, for the worst places
};

/// The page as a string that grows while the page fills: a later state of the same page starts with an earlier one.
AString serialize(const kn::Page& page) {
    auto n = [](float v) { return AString::number(int(v * 1000)); };
    AString s;
    for (const auto& p : page.panels) {
        s += "\x1fP" + p.origin + "," + n(p.rect.x) + "," + n(p.rect.y) + "," + n(p.rect.w) + "," + n(p.rect.h) + "," +
             p.bg + "," + n(p.focus.x) + "," + n(p.focus.y) + "," + n(p.zoom);
        for (const auto& b : p.bubbles) s += "\x1f" "B" + b.origin + "," + b.text;
    }
    return s;
}

struct Collector {
    struct State {
        std::map<AString, std::vector<std::pair<AString, kn::Page>>> pages;   // first panel() -> final states
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    AString operator()(const kn::Director& d) const {
        const auto& page = d.page();
        if (page.isVn() || page.chapterTitle || page.panels.empty() || page.minigame) return {};
        auto key = serialize(page);
        auto& variants = state->pages[page.panels.front().origin];
        if (std::any_of(variants.begin(), variants.end(), [&](const auto& v) { return v.first.startsWith(key); })) return {};
        std::erase_if(variants, [&](const auto& v) { return key.startsWith(v.first); });
        variants.emplace_back(std::move(key), page);
        return {};
    }
};

const Collector& collector() {
    static const Collector c;
    return c;
}

struct Analysis {
    std::vector<Issue> issues;
    /// baseline histogram: page share bucket (tenths) -> clouds -> panels
    std::map<int, std::map<size_t, size_t>> baselineClouds;
    std::map<std::string, size_t> panelsPerPart;
};

float overlapShare(const Box& a, const Box& b) {
    return kn::layout::overlap(a, b) / glm::max(glm::min(a.size.x * a.size.y, b.size.x * b.size.y), 1.f);
}

bool covers(const Box& b, glm::vec2 point) {
    const glm::vec2 lo = b.pos + b.size * FACE_INSET, hi = b.pos + b.size * (1.f - FACE_INSET);
    return point.x > lo.x && point.y > lo.y && point.x < hi.x && point.y < hi.y;
}

/// «the first 40 letters…» of a line (letters, not bytes: the text is UTF-8)
std::string quote(const AString& t) {
    constexpr size_t LETTERS = 40;
    const std::string s = t.toStdString();
    size_t letters = 0, end = 0;
    for (; end < s.size(); ++end) {
        if ((s[end] & 0xC0) == 0x80) continue;   // a continuation byte
        if (letters++ == LETTERS) break;
    }
    return "«" + s.substr(0, end) + (end < s.size() ? "…" : "") + "»";
}

/// What of the box is ink: a narration plate is its whole box, a balloon is the ellipse inside it (the corners of the
/// box are empty, two balloons whose boxes touch at the corners do not touch on the page).
Box inkOf(const Box& b, kn::BubbleKind kind) {
    if (kind == kn::BubbleKind::NARRATION) return b;
    constexpr float CORNER = 0.08f;
    return { b.pos + b.size * CORNER, b.size * (1.f - 2.f * CORNER) };
}

/// Where the lines of a box are: the box without the padding of its balloon (kn::layout::bubblePadding).
Box textOf(const Box& b, kn::BubbleKind kind, const kn::layout::BubbleFonts& fonts) {
    const glm::vec2 pad = glm::min(kn::layout::bubblePadding(kind, float(fonts.of(kind).size)), b.size * 0.5f);
    return { b.pos + pad, b.size - pad * 2.f };
}

/// GLUE: ovals closer than this (page px) touch on the page.
constexpr float TOUCH_PX = 4.f;
/// GLUE: the ovals are sampled on a grid of this many points a side over the two boxes.
constexpr int TOUCH_GRID = 48;

/// Do the balloons of `a` and `b` as drawn (kn::layout::inBalloon) share a point, each grown by `grow` px? Sampled on
/// the overlap of their ovals' bounds only: over the two boxes a grid missed the thin lens where two ovals meet.
bool ovalsTouch(const Box& a, kn::BubbleKind ka, const Box& b, kn::BubbleKind kb, float grow) {
    const auto grown = [&](const Box& x) { return Box { x.pos - grow, x.size + grow * 2.f }; };
    const auto bounds = [](const Box& x, kn::BubbleKind k) {
        const float scale = glm::max(kn::layout::balloonOval(k).scale, 1.f);
        return Box { x.center() - x.size * 0.5f * scale, x.size * scale };
    };
    const Box ga = grown(a), gb = grown(b), oa = bounds(ga, ka), ob = bounds(gb, kb);
    const glm::vec2 lo = glm::max(oa.pos, ob.pos), hi = glm::min(oa.pos + oa.size, ob.pos + ob.size);
    if (hi.x < lo.x || hi.y < lo.y) return false;
    for (int y = 0; y <= TOUCH_GRID; ++y) {
        for (int x = 0; x <= TOUCH_GRID; ++x) {
            const glm::vec2 pt = lo + (hi - lo) * glm::vec2(x, y) / float(TOUCH_GRID);
            if (kn::layout::inBalloon(ga, ka, pt) && kn::layout::inBalloon(gb, kb, pt)) return true;
        }
    }
    return false;
}

/// A balloon that can be one cloud with the next line of its speaker (not a plate, an SFX or a burst).
constexpr bool gluable(kn::BubbleKind k) { return k == kn::BubbleKind::SPEECH || k == kn::BubbleKind::WHISPER || k == kn::BubbleKind::THOUGHT; }

/// One text box on the page, in page px.
struct OnPage {
    Box box;
    const kn::Bubble* bubble;
    size_t panel;
    size_t index;   // in the panel
};

/// "(0.42, 0.87)": a point in panel fractions
std::string at(glm::vec2 v) {
    std::ostringstream o;
    o.precision(2);
    o << std::fixed << "(" << v.x << ", " << v.y << ")";
    return o.str();
}

/// The box as GameView draws it (page px): the layout keeps a box in its panel and squeezes one taller than the panel,
/// the screen sets the whole text at the centre of the laid out box, so a tall column runs past the panel and onto the
/// next panel's balloon («гостей не было ни разу…» over «…на втором этаже?», ch5/LockedMorning, w14 d p75: the squeezed
/// boxes did not touch). A box the author placed (`Say::at`) may stick out; the others stay in the panel.
Box drawnBox(const kn::Bubble& b, const Box& laidOut, const Box& panel, const kn::layout::BubbleFonts& fonts) {
    if (b.kind == kn::BubbleKind::SFX) return { panel.pos + laidOut.pos, laidOut.size };
    const glm::vec2 text = kn::layout::measureBubble(b, fonts, panel.size.x, kn::layout::REF_WIDTH).size;
    const glm::vec2 size = glm::min(text, glm::vec2(panel.size.x * 0.98f, text.y));
    glm::vec2 pos = laidOut.center() - size * 0.5f;
    if (!b.at) pos = glm::clamp(pos, glm::vec2(0), glm::max(glm::vec2(0), panel.size - size));
    return { panel.pos + pos, size };
}

/// KN_LANG=en lays the pages out in English
kn::Lang envLang() {
    if (const char* l = std::getenv("KN_LANG")) {
        if (auto lang = kn::langFromString(l)) return *lang;
    }
    return kn::Lang::RU;
}

Analysis analyze(kn::Lang lang) {
    Analysis out;
    const auto fonts = kn::layout::BubbleFonts::load(kn::layout::REF_WIDTH);
    const auto art = kn::layout::artOnDisk();
    const auto measure = [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
        return kn::layout::measureBubble(b, fonts, panelWidth, pageWidth).size;
    };
    std::set<std::string> seen;   // one issue once, however many pages and branches show it
    auto add = [&](Issue i) {
        // a panel-wide issue is one per panel() even when its branches (pink twins, other lines) differ
        const bool perPanel = i.kind == Kind::CROWD || i.kind == Kind::ORDER || i.kind == Kind::UNSURE;
        auto key = std::string(nameOf(i.kind)) + i.where + (perPanel ? "" : i.what);
        if (seen.insert(key).second) out.issues.push_back(std::move(i));
    };
    std::set<std::string> countedPanels;

    // the pages as the reader of `lang` sees them (kn::tr), the same rules; then the language of KN_LANG again: the
    // tests run after this one read the pages in it (they have no KN_LANG of their own)
    kn::setLang(lang);
    AUI_DEFER { kn::setLang(envLang()); };
    // the game's own table: a test run before this one (engine LangTest) may have left its own, or an empty one
    if (lang == kn::Lang::EN) {
        const auto text = kn::res::read("lang/en.txt");
        kn::setLangTable(kn::parseLangTable(AString(text.data(), text.size())));
    }
    for (const auto& [first, variants] : collector().state->pages) {
        for (const auto& [key, source] : variants) {
            const auto page = kn::tr(source);
            std::vector<OnPage> boxes;
            for (size_t pi = 0; pi < page.panels.size(); ++pi) {
                const auto& p = page.panels[pi];
                if (p.vn || p.bubbles.empty() || p.checkedByAuthor()) continue;   // the author's (Panel::checkedByAuthor)
                const auto layout = kn::layout::layoutPanel(p, measure, art);
                const auto where = shortOrigin(p.origin);
                const auto part = partOf(where);
                if (part == "debug" || part == "?") continue;   // the bubble test bench, not the story
                const float share = p.rect.w * p.rect.h;

                size_t clouds = 0;
                for (size_t bi = 0; bi < layout.bubbles.size() && bi < p.bubbles.size(); ++bi) {
                    if (!layout.bubbles[bi].ordered) continue;
                    if (!p.bubbles[bi].join || bi == 0) ++clouds;
                    boxes.push_back({ .box = drawnBox(p.bubbles[bi], layout.bubbles[bi].box, layout.rect, fonts),
                                      .bubble = &p.bubbles[bi], .panel = pi, .index = bi });
                    if (const auto& tip = layout.bubbles[bi].tail; tip && !p.bubbles[bi].noTail && !kn::test::tailByHand(p, bi) &&
                                                                  p.bubbles[bi].kind != kn::BubbleKind::NARRATION && p.bubbles[bi].kind != kn::BubbleKind::SFX) {
                        const auto& box = layout.bubbles[bi].box;
                        const float gap = glm::length(*tip - glm::clamp(*tip, box.pos, box.pos + box.size));
                        const float side = glm::max(layout.rect.size.x, layout.rect.size.y);
                        if (gap > LONG_TAIL * side) {
                            add({ .kind = Kind::TAIL, .where = shortOrigin(p.bubbles[bi].origin),
                                  .what = quote(p.bubbles[bi].text) + " (" + p.bg.toStdString() + "): its tail runs " +
                                          std::to_string(int(gap * 100 / side)) + "% of the panel from the box at " + at(box.center() / layout.rect.size) +
                                          " to " + at(*tip / layout.rect.size) + ": put the box by its speaker",
                                  .score = gap / side * 2.f });
                        }
                    }
                    if (const float w = layout.bubbles[bi].box.size.x / kn::layout::REF_WIDTH;
                        w >= WIDE_BOX && p.bubbles[bi].kind != kn::BubbleKind::SFX) {
                        add({ .kind = Kind::WIDE, .where = shortOrigin(p.bubbles[bi].origin),
                              .what = quote(p.bubbles[bi].text) + " (" + p.bg.toStdString() + "): the box is " +
                                      std::to_string(int(w * 100)) + "% of the page wide: a narrower column, or two boxes",
                              .score = w * 2.f });
                    }
                    if (p.bubbles[bi].kind != kn::BubbleKind::SFX) {
                        const auto text = kn::layout::measureBubble(p.bubbles[bi], fonts, layout.rect.size.x, kn::layout::REF_WIDTH);
                        if (const size_t run = starvedRun(text.lines); run >= STARVED_RUN) {
                            std::string shown;
                            for (const auto& l : text.lines) shown += (shown.empty() ? "" : " / ") + l.toStdString();
                            size_t cut = std::min<size_t>(shown.size(), 120);
                            while (cut < shown.size() && (static_cast<unsigned char>(shown[cut]) & 0xC0) == 0x80) --cut;   // not inside a letter
                            shown.resize(cut);
                            add({ .kind = Kind::NARROW, .where = shortOrigin(p.bubbles[bi].origin),
                                  .what = quote(p.bubbles[bi].text) + " (" + p.bg.toStdString() + "): " + std::to_string(run) +
                                          " lines in a row of at most " + std::to_string(STARVED_LETTERS) + " letters («" + shown +
                                          "»): a little wider, or a bigger panel", .score = float(run) });
                        }
                    }
                    for (const auto& [who, head] : layout.heads) {
                        if (!covers(layout.bubbles[bi].box, head)) continue;
                        add({ .kind = Kind::FACE, .where = shortOrigin(p.bubbles[bi].origin),
                              .what = quote(p.bubbles[bi].text) + " on the face of " + who.toStdString() + " (" + p.bg.toStdString() + ")" });
                    }
                }
                if (countedPanels.insert(where + "|" + p.bg.toStdString() + "|" + std::to_string(clouds)).second) {
                    ++out.panelsPerPart[part];
                    if (baseline(part)) ++out.baselineClouds[int(share * 10)][clouds];
                }
                if (clouds > maxClouds(share)) {
                    add({ .kind = Kind::CROWD, .where = where,
                          .what = std::to_string(clouds) + " clouds in a panel of " + std::to_string(int(share * 100)) +
                                  "% of the page (max " + std::to_string(maxClouds(share)) + "), " + p.bg.toStdString() +
                                  ", first " + quote(p.bubbles.front().text),
                          .score = float(clouds - maxClouds(share)) * 2.f });
                }
                if (auto e = kn::layout::bubbleOrderError(p, layout); !e.empty()) {
                    add({ .kind = Kind::ORDER, .where = where, .what = e.toStdString(), .score = 3.f });
                } else {
                    std::vector<Box> ordered;
                    for (const auto& b : layout.bubbles) if (b.ordered) ordered.push_back(b.box);
                    if (!kn::layout::readsInScriptOrder(ordered, kn::layout::LEVEL * 0.6f) ||
                        !kn::layout::readsInScriptOrder(ordered, kn::layout::LEVEL * 1.4f)) {
                        add({ .kind = Kind::UNSURE, .where = where,
                              .what = "(" + p.bg.toStdString() + ") a stricter or laxer reader goes another way, first " +
                                      quote(p.bubbles.front().text), .score = 0.5f });
                    }
                }
            }
            // overlaps on the page: a narration plate on a panel border may lie on a balloon of the next panel
            for (size_t i = 0; i < boxes.size(); ++i) {
                for (size_t j = i + 1; j < boxes.size(); ++j) {
                    const auto& a = boxes[i];
                    const auto& b = boxes[j];
                    // one speaker's next balloon: one cloud when the ovals touch, two when they don't
                    if (a.panel == b.panel && b.index == a.index + 1 && a.bubble->kind == b.bubble->kind && gluable(a.bubble->kind) &&
                        !a.bubble->speaker.empty() && a.bubble->speaker == b.bubble->speaker) {
                        if (!b.bubble->join && ovalsTouch(a.box, a.bubble->kind, b.box, b.bubble->kind, TOUCH_PX * 0.5f)) {
                            add({ .kind = Kind::GLUE, .where = shortOrigin(b.bubble->origin),
                                  .what = quote(b.bubble->text) + " touches " + quote(a.bubble->text) +
                                          " of the same speaker as two outlines: `.join = true` with `.tailAt` its centre, or apart" });
                        }
                        // a `.join` whose ovals stand apart is a pause inside one speech, its tail into the earlier
                        // balloon keeps the chain (the author, 2026-11-25): no check
                    }
                    // a `.join` chain is one cloud: its parts overlap on purpose
                    if (a.panel == b.panel) {
                        const auto& bubbles = page.panels[a.panel].bubbles;
                        bool chain = true;
                        for (size_t k = a.index + 1; k <= b.index && chain; ++k) chain = bubbles[k].join;
                        if (chain) {
                            // …but their lines never: «ой, ребята, мне так с вами хорошо.» and «я вас очень люблю.» were
                            // written on each other in one cloud (reader wave 3, full-w3-B #1)
                            const Box ta = textOf(a.box, a.bubble->kind, fonts), tb = textOf(b.box, b.bubble->kind, fonts);
                            const float t = overlapShare(ta, tb);
                            // …nor one line of them: a tall cloud shares little of its area with one line written on
                            // another («…I wrecked my life.» on «And I want my own…», full-w10 c EN p68, p70)
                            const glm::vec2 lo = glm::max(ta.pos, tb.pos), hi = glm::min(ta.pos + ta.size, tb.pos + tb.size);
                            const float line = float(fonts.of(b.bubble->kind).size);
                            const bool lineOnLine = hi.y - lo.y > line * JOIN_TEXT_LINES && hi.x - lo.x > line;
                            if (t > JOIN_TEXT_SHARE || lineOnLine) {
                                add({ .kind = Kind::OVERLAP, .where = shortOrigin(b.bubble->origin),
                                      .what = quote(b.bubble->text) + " written on " + quote(a.bubble->text) + " in one cloud (" +
                                              std::to_string(int(t * 100)) + "% of the smaller)",
                                      .score = 1.f + t * 4.f });
                            }
                            continue;
                        }
                    }
                    const float s = overlapShare(inkOf(a.box, a.bubble->kind), inkOf(b.box, b.bubble->kind));
                    if (s <= OVERLAP_SHARE) {
                        if (b.bubble->kind == kn::BubbleKind::SFX || a.bubble->kind == kn::BubbleKind::SFX) continue;
                        const float hidden = kn::layout::faceShare(b.box, b.bubble->kind, textOf(a.box, a.bubble->kind, fonts));
                        if (hidden <= TEXT_HIDDEN_SHARE) continue;
                        add({ .kind = Kind::OVERLAP, .where = shortOrigin(b.bubble->origin),
                              .what = quote(b.bubble->text) + " drawn over the lines of " + quote(a.bubble->text) + " (" +
                                      std::to_string(int(hidden * 100)) + "% of them" + (a.panel != b.panel ? ", across panels" : "") + ")",
                              .score = 1.f + hidden * 4.f });
                        continue;
                    }
                    add({ .kind = Kind::OVERLAP, .where = shortOrigin(b.bubble->origin),
                          .what = quote(b.bubble->text) + " on " + quote(a.bubble->text) + " (" +
                                  std::to_string(int(s * 100)) + "% of the smaller" + (a.panel != b.panel ? ", across panels" : "") + ")",
                          .score = 1.f + s * 4.f });
                }
            }
        }
    }
    std::sort(out.issues.begin(), out.issues.end(), [](const Issue& a, const Issue& b) {
        return std::tie(a.where, a.kind, a.what) < std::tie(b.where, b.kind, b.what);
    });
    return out;
}

const size_t REPORT = walk::add("Story.BubbleReadabilityReport", [] { return kn::ExploreCheck(collector()); });
const size_t ENFORCED = walk::add("Story.BubblesReadableOrListed", [] { return kn::ExploreCheck(collector()); });
const size_t GLUED = walk::add("Story.OneSpeakersTouchingBalloonsJoined", [] { return kn::ExploreCheck(collector()); });
const size_t OVERLAID = walk::add("Story.BalloonTextsDoNotOverlapInEitherLanguage", [] { return kn::ExploreCheck(collector()); });

const Analysis& analysis(kn::Lang lang) {
    static std::map<kn::Lang, Analysis> cache;
    if (auto it = cache.find(lang); it != cache.end()) return it->second;
    return cache.emplace(lang, analyze(lang)).first->second;
}

const Analysis& analysis() { return analysis(envLang()); }

std::string fileOf(const std::string& where) { return where.substr(0, where.rfind(':')); }

/// "KIND file:line" -> the debt lines, by "KIND file"
std::map<std::string, std::vector<std::string>> debt() {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::map<std::string, std::vector<std::string>> r;
    std::ifstream f(root / "story" / "tests" / "bubble_crowd_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') r[fileOf(l)].push_back(l);
    }
    return r;
}

}   // namespace

TEST(Story, BubbleReadabilityReport) {
    walk::reports(REPORT);
    const auto& a = analysis();
    std::map<std::string, std::map<Kind, size_t>> perPart;
    for (const auto& i : a.issues) ++perPart[partOf(i.where)][i.kind];

    std::ostringstream md;
    md << "# Читаемость кадров: баблы\n\nПравило: docs/STORY_API.md «Порядок баблов: читаемость кадра». Детектор: "
          "story/tests/BubbleCrowdTest.cpp. Ниже: нарушения по частям (уникальные места), худшие места и все нарушения.\n\n"
          "| часть | панелей |";
    for (auto k : KINDS) md << " " << nameOf(k) << " |";
    md << "\n| --- | --- |";
    for (size_t i = 0; i < std::size(KINDS); ++i) md << " --- |";
    md << "\n";
    for (const auto& [part, n] : a.panelsPerPart) {
        md << "| " << part << " | " << n << " |";
        for (auto k : KINDS) md << " " << (perPart[part].count(k) ? perPart[part][k] : 0) << " |";
        md << "\n";
    }

    md << "\n## Эталон: облаков на панель (prologue + ch1 + ch2)\n\n| доля страницы | облаков: панелей |\n| --- | --- |\n";
    for (const auto& [bucket, h] : a.baselineClouds) {
        md << "| " << bucket * 10 << "–" << bucket * 10 + 10 << "% |";
        for (const auto& [clouds, n] : h) md << " " << clouds << ": " << n << ";";
        md << "\n";
    }

    std::map<std::string, float> perPlace;   // panel/line -> score
    for (const auto& i : a.issues) perPlace[i.where] += i.score;
    std::vector<std::pair<std::string, float>> worst(perPlace.begin(), perPlace.end());
    std::sort(worst.begin(), worst.end(), [](const auto& x, const auto& y) { return x.second > y.second; });
    md << "\n## Худшие места\n\n";
    for (size_t i = 0; i < worst.size() && i < 20; ++i) md << "- `" << worst[i].first << "` (" << worst[i].second << ")\n";

    md << "\n## Все нарушения\n\n";
    for (const auto& i : a.issues) md << "- " << nameOf(i.kind) << " `" << i.where << "`: " << i.what << "\n";

    if (const char* out = std::getenv("KN_BUBBLE_REPORT")) std::ofstream(out) << md.str();
    if (const char* out = std::getenv("KN_BUBBLE_DEBT")) {
        std::ofstream f(out);
        f << "# Panels that are hard to read (story/tests/BubbleCrowdTest.cpp, rule: docs/STORY_API.md «Порядок баблов: "
             "читаемость кадра»). Fix the panel, delete the line. Format: KIND file:line. Counted per kind and file.\n";
        for (const auto& i : a.issues) if (enforced(i.kind)) f << nameOf(i.kind) << " " << i.where << "\n";
    }
    std::cout << md.str().substr(0, md.str().find("\n## Худшие"));
    SUCCEED();
}

TEST(Story, BubblesReadableOrListed) {
    walk::reports(ENFORCED);
    const auto listed = debt();
    std::map<std::string, std::vector<const Issue*>> now;
    for (const auto& i : analysis().issues) {
        if (enforced(i.kind)) now[std::string(nameOf(i.kind)) + " " + fileOf(i.where)].push_back(&i);
    }
    for (const auto& [file, list] : now) {
        const size_t allowed = listed.count(file) ? listed.at(file).size() : 0;
        if (list.size() <= allowed) continue;
        for (const auto* i : list) {
            ADD_FAILURE() << nameOf(i->kind) << " " << i->where << ": " << i->what << " (" << allowed
                          << " allowed in story/tests/bubble_crowd_debt.txt; rule: docs/STORY_API.md «Порядок баблов: читаемость кадра»)";
        }
    }
    for (const auto& [file, list] : listed) {
        const size_t have = now.count(file) ? now.at(file).size() : 0;
        if (have < list.size()) {
            ADD_FAILURE() << file << ": " << have << " offenders, " << list.size() << " listed: delete " << (list.size() - have)
                          << " line(s) from story/tests/bubble_crowd_debt.txt";
        }
    }
}

// СКЛЕЙКА (the author, w17): one speaker's balloons in a row whose ovals touch are one cloud (`.join`); a `.join` with a
// gap between the ovals is a pause inside the speech (2026-11-25). Both languages at once, so the list holds whichever text shows it: «file:line» per offender,
// story/tests/glue_debt.txt. Fix the balloons, delete the line.
TEST(Story, OneSpeakersTouchingBalloonsJoined) {
    walk::reports(GLUED);
    std::map<std::string, std::string> now;   // file:line -> what, in the language that shows it
    for (const kn::Lang lang : { kn::Lang::RU, kn::Lang::EN }) {
        for (const auto& i : analysis(lang).issues) {
            if (i.kind == Kind::GLUE) now.emplace(i.where, (lang == kn::Lang::RU ? "RU " : "EN ") + i.what);
        }
    }
    std::set<std::string> listed;
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::ifstream f(root / "story" / "tests" / "glue_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') listed.insert(l);
    }
    for (const auto& [where, what] : now) {
        if (!listed.contains(where)) ADD_FAILURE() << "GLUE " << where << ": " << what << " (not in story/tests/glue_debt.txt)";
    }
    for (const auto& where : listed) {
        if (!now.contains(where)) ADD_FAILURE() << "GLUE " << where << ": fixed in both languages, delete it from story/tests/glue_debt.txt";
    }
    if (const char* out = std::getenv("KN_GLUE_DEBT")) {
        std::ofstream d(out);
        d << "# One speaker's balloons that touch as two outlines (story/tests/BubbleCrowdTest.cpp,\n"
             "# Story.OneSpeakersTouchingBalloonsJoined, both languages). Fix the balloons, delete the line. Format: file:line.\n";
        for (const auto& [where, what] : now) d << where << "\n";
    }
}

// ТЕКСТ НА ТЕКСТЕ в обоих языках (the author, 2026-11-30): English lines are longer, a box that fits in Russian grows
// taller and its text lands on the next balloon of the same `.join` chain (ch4/Morning «Надо. Сам же хотел.» under
// «…а там люди…»). The OVERLAP of the detector above, RU and EN at once, no debt list: fix the balloons.
TEST(Story, BalloonTextsDoNotOverlapInEitherLanguage) {
    walk::reports(OVERLAID);
    for (const kn::Lang lang : { kn::Lang::RU, kn::Lang::EN }) {
        for (const auto& i : analysis(lang).issues) {
            if (i.kind != Kind::OVERLAP) continue;
            ADD_FAILURE() << (lang == kn::Lang::RU ? "RU " : "EN ") << "OVERLAP " << i.where << ": " << i.what
                          << " (move `.at` / narrow `.width` so the texts do not meet in either language)";
        }
    }
}
