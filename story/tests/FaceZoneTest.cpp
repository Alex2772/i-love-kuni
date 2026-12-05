// Does a line cover a face, and does it stand by the one who says it? Two classes the reader waves kept bringing back
// (reports/reader-review/full-w2-G.md, H.md, I.md): the spiky «НЕ НАЗЫВАЙ МЕНЯ ТАК» over his eyes (ch7/FourCouples),
// Irina's lines and his thought on his video-call inset (ch7/Irina), «я не вывожу» by Kuni and her answer by him
// (ch7/Mei). BubbleCrowdTest's FACE sees a head only deep inside a box (the head point in its inner 60%), so a big
// balloon whose edge lies over the eyes passes it. Here, on the same layout as the game (kn::layout::layoutPanel on the
// reference page, real fonts, data/img/<id>.json anchors), over the whole game (every branch, the final state of every
// page):
//   FACE_ZONE  the ink of a text box covers more than FACE_SHARE of a face: the square the engine itself keeps free
//              around every marked head (PageLayout.cpp hintsOf, a side of 16% of the panel height);
//   SIDE       a line stands on the other character's side: two marked heads apart in the panel, and the box is past the
//              middle between them, nearer the other one (its tail crosses the frame, the reader gives it to the face
//              it stands by); two heads close together, and the box much nearer the other one (NEARER). Lines with a
//              hand-chosen tail (`tailAt`), no tail or another tail target are the author's.
//   FACE_TOUCH the drawn balloon (the oval of kn::layout::balloonOval, bigger than its box) lies on more than FACE_TOUCH
//              of a face (kn::layout::PanelLayout::faces: cut from the art's `avoid` rect around the head, mapped
//              through the crop, so it grows with the zoom). The engine does not move it (the author places the
//              boxes; a nudge made them jump in the game and the editor, 2026-11-21). FACE_ZONE's square is a fixed 16% of the panel height, so in a close-up
//              the eyes were outside it and a balloon across them passed (ch7/Irina, author 2026-11-21: «всё наслоилось
//              нахуй на лица», after eleven reader runs that did not say it either);
//   TAIL_FACE  the tail of a speech balloon or a circle of a thought's trail ends inside a face (as drawn by
//              ui/render/Bubbles.cpp bodyOf): the circles of «persona.md…» sat on his eye. The engine stops every tail
//              at the face edge (kn::layout::tailStop); this guards that rule.
// The fix is typographic: move the box, give the line its own frame, or mark the head the art has (anchors).
//
// Story.FacesFreeAndLinesByTheirSpeakers fails on an offender not in story/tests/face_zone_debt.txt (counted per kind and
// file, so moving lines does not break it). A listed one that is fixed is printed, not failed: fixers work on the story in
// parallel; delete its line. KN_FACE_DEBT=<file> writes the current list in the debt format.
#include <gtest/gtest.h>

#include <AUI/Platform/AFontManager.h>

#include <kn/Director.h>
#include <kn/ImageCache.h>
#include <kn/Paths.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/BubbleText.h>
#include <kn/layout/PageLayout.h>

#include "HandTail.h"
#include "SharedWalk.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;
using kn::layout::Box;

/// A face is covered when the ink lies on more than this share of its square.
constexpr float FACE_SHARE = 0.4f;
/// Half the side of a face square, of the panel height: the engine's own head margin (PageLayout.cpp hintsOf).
using kn::layout::FACE_HALF;
/// A tail end this far inside the face rect (share of its smaller side) is on the face, not by it.
constexpr float TAIL_INSIDE = 0.12f;
/// Two heads are apart when their centres differ by more than this share of the panel width horizontally.
constexpr float HEADS_APART = 0.15f;
/// A box is on the other's side when its centre is past the middle between the heads by this share of their distance.
constexpr float PAST_MIDDLE = 0.1f;
/// Two heads closer than HEADS_APART: the side says nothing, the distance does. A box this much nearer the other head
/// than its own has its tail run through the other face first (wave 3 D: Yara's «дядь Валер!» by his head on paint_shop,
/// her head 0.15 of the width further: SIDE skipped the pair, the reader gave it to him).
constexpr float NEARER = 0.6f;

/// "…/story/src/story/01_meeting/01_rain/Bell.cpp:31" -> "01_meeting/01_rain/Bell.cpp:31"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

std::string fileOf(const std::string& where) { return where.substr(0, where.rfind(':')); }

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

/// The final state of every page of every branch (as BubbleCrowdTest collects them).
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

// Story.FacesFreeAndLinesByTheirSpeakers is switched off (author, 2026-11-24): it makes more trouble than it catches.
// Its face zones come from the art's json, and a crop of the art, a censored data/ copy (04_crisis/01_crisis/hug_cry) or a tail the
// author aimed at a face by hand all read as faults while the pages look right in both the censored and the full art.
// const size_t CHECK = walk::add("Story.FacesFreeAndLinesByTheirSpeakers", [] { return kn::ExploreCheck(collector()); });
const size_t TAIL_CHECK = walk::add("Story.TailShowsPastItsBalloon", [] { return kn::ExploreCheck(collector()); });

/// What of the box is ink: a narration plate is its whole box, a balloon the ellipse inside it (as BubbleCrowdTest).
Box inkOf(const Box& b, kn::BubbleKind kind) {
    if (kind == kn::BubbleKind::NARRATION) return b;
    constexpr float CORNER = 0.08f;
    return { b.pos + b.size * CORNER, b.size * (1.f - 2.f * CORNER) };
}

std::string quote(const AString& t) {
    constexpr size_t LETTERS = 40;
    const std::string s = t.toStdString();
    size_t letters = 0, end = 0;
    for (; end < s.size(); ++end) {
        if ((s[end] & 0xC0) == 0x80) continue;
        if (letters++ == LETTERS) break;
    }
    return "«" + s.substr(0, end) + (end < s.size() ? "…" : "") + "»";
}

/// The ends of what a balloon draws towards `tip` (ui/render/Bubbles.cpp bodyOf): the point of a speech or shout tail,
/// the circles of a thought's trail.
std::vector<glm::vec2> tailEnds(const Box& box, kn::BubbleKind kind, glm::vec2 tip, float fontSize, bool byHand = false) {
    const auto shape = kn::layout::tailShape(kind, box.size * 0.5f, tip - box.center(), fontSize, byHand);
    std::vector<glm::vec2> out;
    for (const auto& c : shape.trail) out.push_back(box.center() + shape.dir * c.at);
    if (shape.tip > 0) out.push_back(box.center() + shape.dir * shape.tip);
    return out;
}

struct Issue {
    std::string kind;    // FACE_ZONE, SIDE
    std::string where;   // file:line of the line in the script
    std::string what;
};

/// The tail of a line shows less than this share of its font size past the balloon: the reader sees none. 0.3 let
/// through a nub, and her close-up line read as tailless (w22 a p51; kn::layout::MIN_TAIL is a font size now)
constexpr float TAIL_SHOWS = 0.45f;

/// How far past its panel border a trail circle may reach, px: the outline's antialiasing.
constexpr float TRAIL_SLACK = 1.f;

/// The centre (share of the panel `size`, panel px) of a circle of the trail of `shape` (a thought from `box`) that
/// reaches past the panel, if one does.
AOptional<glm::vec2> trailLeavesPanel(const kn::layout::TailShape& shape, const Box& box, glm::vec2 size) {
    // a balloon the author set past the panel border (its centre is out) trails back in across that border by design
    const glm::vec2 centre = box.center();
    if (glm::any(glm::lessThan(centre, glm::vec2(0.f))) || glm::any(glm::greaterThan(centre, size))) return std::nullopt;
    for (const auto& c : shape.trail) {
        const glm::vec2 at = box.center() + shape.dir * c.at;
        if (glm::any(glm::lessThan(at - c.radius, glm::vec2(-TRAIL_SLACK))) || glm::any(glm::greaterThan(at + c.radius, size + TRAIL_SLACK))) {
            return at / size;
        }
    }
    return std::nullopt;
}

/// Empty if the line stands by its speaker, otherwise the other character it stands by.
AOptional<AString> standsBy(const kn::Bubble& b, const Box& box, const kn::layout::PanelLayout& layout) {
    if (b.speaker.empty() || b.kind == kn::BubbleKind::NARRATION || b.kind == kn::BubbleKind::SFX) return std::nullopt;
    if (b.tailAt || b.noTail || !b.target.empty()) return std::nullopt;
    const auto own = layout.heads.find(b.speaker);
    if (own == layout.heads.end()) return std::nullopt;
    const float centre = box.pos.x + box.size.x * 0.5f;
    for (const auto& [who, head] : layout.heads) {
        if (who == b.speaker) continue;
        const float apart = head.x - own->second.x;
        if (std::abs(apart) < layout.rect.size.x * HEADS_APART) {
            const glm::vec2 c = box.pos + box.size * 0.5f;
            if (glm::distance(c, head) < glm::distance(c, own->second) * NEARER) return who;
            continue;
        }
        const float middle = own->second.x + apart * 0.5f;
        const float past = (centre - middle) / apart;   // > 0: towards the other one
        if (past > PAST_MIDDLE) return who;
    }
    return std::nullopt;
}

[[maybe_unused]] std::vector<Issue> analyze() {   // for the switched-off Story.FacesFreeAndLinesByTheirSpeakers
    std::vector<Issue> out;
    const auto fonts = kn::layout::BubbleFonts::load(kn::layout::REF_WIDTH);
    const auto art = kn::layout::artOnDisk();
    const auto measure = [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
        return kn::layout::measureBubble(b, fonts, panelWidth, pageWidth).size;
    };
    std::set<std::string> seen;   // one issue once, however many pages and branches show it
    auto add = [&](Issue i) {
        if (seen.insert(i.kind + i.where + i.what).second) out.push_back(std::move(i));
    };
    for (const auto& [first, variants] : collector().state->pages) {
        for (const auto& [key, page] : variants) {
            for (const auto& p : page.panels) {
                if (p.vn || p.bubbles.empty() || p.checkedByAuthor()) continue;   // the author's (Panel::checkedByAuthor)
                const auto where = shortOrigin(p.origin);
                if (where.starts_with("debug") || where.starts_with("/")) continue;   // the bubble test bench
                const auto layout = kn::layout::layoutPanel(p, measure, art);
                const float half = layout.rect.size.y * FACE_HALF;
                const auto& faces = layout.faces;
                if (const char* t = std::getenv("KN_FACE_TRACE"); t && (std::string_view(t) == "*" || where.find(t) != std::string::npos)) {
                    std::cout << "[trace] " << where << " " << p.bg << " panel " << layout.rect.size.x << "x" << layout.rect.size.y;
                    if (auto e = art(kn::ImageCache::key(p.bg, p.tone))) {   // the crop: where the art lies in the panel
                        const auto fit = kn::layout::coverFit({}, layout.rect.size, e->size, p.focus, p.zoom);
                        std::cout << " fit " << fit.pos.x << " " << fit.pos.y << " " << fit.size.x << " " << fit.size.y;
                    }
                    std::cout << "\n";
                    for (const auto& [who, h] : layout.heads) std::cout << "  head " << who << " " << h.x << "," << h.y << "\n";
                    for (const auto& [who, f] : faces) std::cout << "  face " << who << " " << f.pos.x << "," << f.pos.y << " " << f.size.x << "x" << f.size.y << "\n";
                    for (size_t bi = 0; bi < layout.bubbles.size(); ++bi) {
                        const auto& bx = layout.bubbles[bi].box;
                        std::cout << "  box " << shortOrigin(p.bubbles[bi].origin) << " k" << int(p.bubbles[bi].kind) << (p.bubbles[bi].join ? "j" : "") << " " << quote(p.bubbles[bi].text) << " " << bx.pos.x << "," << bx.pos.y << " " << bx.size.x << "x" << bx.size.y;
                        if (const auto& t = layout.bubbles[bi].tail) std::cout << " tail " << t->x << "," << t->y;
                        std::cout << "\n";
                    }
                }
                for (size_t bi = 0; bi < layout.bubbles.size() && bi < p.bubbles.size(); ++bi) {
                    if (!layout.bubbles[bi].ordered) continue;   // SFX letters are art
                    const auto& b = p.bubbles[bi];
                    const auto& box = layout.bubbles[bi].box;
                    const Box ink = inkOf(box, b.kind);
                    for (const auto& [who, head] : layout.heads) {
                        const Box face { head - half, glm::vec2(half * 2.f) };
                        const float share = kn::layout::overlap(ink, face) / (face.size.x * face.size.y);
                        if (share <= FACE_SHARE) continue;
                        add({ .kind = "FACE_ZONE", .where = shortOrigin(b.origin),
                              .what = quote(b.text) + " covers " + std::to_string(int(share * 100)) + "% of the face of " +
                                      who.toStdString() + " (" + p.bg.toStdString() + ")" });
                    }
                    for (const auto& [who, face] : faces) {
                        const float share = kn::layout::faceShare(box, b.kind, face);
                        if (share > kn::layout::FACE_TOUCH) {
                            if (const char* dump = std::getenv("KN_FACE_DUMP")) {   // what the check saw, to draw it (calibration)
                                std::ofstream f(dump, std::ios::app);
                                AOptional<kn::layout::Fit> fit;
                                if (auto e = art(kn::ImageCache::key(p.bg, p.tone))) fit = kn::layout::coverFit({}, layout.rect.size, e->size, p.focus, p.zoom);
                                f << shortOrigin(b.origin) << "\t" << p.bg << "\t" << int(share * 100) << "\t" << layout.rect.size.x << " " << layout.rect.size.y
                                  << "\t" << (fit ? fit->pos.x : 0) << " " << (fit ? fit->pos.y : 0) << " " << (fit ? fit->size.x : 0) << " " << (fit ? fit->size.y : 0)
                                  << "\t" << face.pos.x << " " << face.pos.y << " " << face.size.x << " " << face.size.y
                                  << "\t" << box.pos.x << " " << box.pos.y << " " << box.size.x << " " << box.size.y << " " << kn::layout::balloonOval(b.kind).scale << "\n";
                            }
                            add({ .kind = "FACE_TOUCH", .where = shortOrigin(b.origin),
                                  .what = quote(b.text) + " lies on " + std::to_string(int(share * 100)) + "% of the face of " +
                                          who.toStdString() + " (" + p.bg.toStdString() + ")" });
                        }
                        // a tail placed by hand ends where the author put it, on a face too (kn::layout::tailByHand)
                        if (!layout.bubbles[bi].tail || kn::layout::tailsOffPanel(b) || kn::test::tailByHand(p, bi)) continue;
                        const float in = glm::min(face.size.x, face.size.y) * TAIL_INSIDE;
                        const Box core { face.pos + in, face.size - in * 2.f };
                        for (const auto& end : tailEnds(box, b.kind, *layout.bubbles[bi].tail, float(fonts.of(b.kind).size))) {
                            if (end.x < core.pos.x || end.y < core.pos.y || end.x > core.pos.x + core.size.x || end.y > core.pos.y + core.size.y) continue;
                            add({ .kind = "TAIL_FACE", .where = shortOrigin(b.origin),
                                  .what = quote(b.text) + ": its " + (b.kind == kn::BubbleKind::THOUGHT ? "trail" : "tail") +
                                          " ends on the face of " + who.toStdString() + (who == b.speaker ? " (own)" : "") + " (" + p.bg.toStdString() + ")" });
                            break;
                        }
                    }
                    if (auto other = standsBy(b, box, layout)) {
                        add({ .kind = "SIDE", .where = shortOrigin(b.origin),
                              .what = quote(b.text) + " of " + b.speaker.toStdString() + " stands by " + other->toStdString() +
                                      " (" + p.bg.toStdString() + ")" });
                    }
                }
            }
        }
    }
    std::sort(out.begin(), out.end(), [](const Issue& a, const Issue& b) { return a.where + a.kind < b.where + b.kind; });
    return out;
}


/// A line with a tail (its speaker in the frame, or a `tailAt`) whose tail does not show:
///   TAILLESS   it ends inside its own balloon (kn::layout::tailShape shows ~0): stopped at a face right by the box
///              (w17 a p51 «Я хочу остаться горничной…», p54 «…двенадцать», w16 a p67 «Я сказала нет.»);
///   SWALLOWED  its end lies inside another balloon of its join chain, drawn as one outline with it, and it is not
///              aimed into it: the engine moves such a tail to that balloon when it has none of its own (w17 a p52
///              «Я знаю / Хочу»), so this is a chain where no other balloon shows a tail of its own.
///   TAIL_FACE_HAND  a tail placed by hand (`tailAt`) ends inside a face (as TAIL_FACE does for automatic ones);
///   TRAIL_OUT  a circle of a thought's trail lies past its panel border: it hangs in the page margin or the gutter and
///              leads nowhere (w21 d p29, p31, p33, p40, p48: an off-panel thinker's cloud by the frame edge, its last
///              circle cut by the page edge). Aim the trail inside the frame, at the thinker or what is hers.
std::vector<Issue> tailIssues() {
    std::vector<Issue> out;
    const auto fonts = kn::layout::BubbleFonts::load(kn::layout::REF_WIDTH);
    const auto art = kn::layout::artOnDisk();
    const auto measure = [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
        return kn::layout::measureBubble(b, fonts, panelWidth, pageWidth).size;
    };
    std::set<std::string> seen;
    auto add = [&](Issue i) {
        if (seen.insert(i.kind + i.where).second) out.push_back(std::move(i));
    };
    for (const auto& [first, variants] : collector().state->pages) {
        for (const auto& [key, page] : variants) {
            for (const auto& p : page.panels) {
                if (p.vn || p.bubbles.empty() || p.checkedByAuthor()) continue;   // the author's (Panel::checkedByAuthor)
                const auto where = shortOrigin(p.origin);
                if (where.starts_with("debug") || where.starts_with("/")) continue;   // the bubble test bench
                const auto layout = kn::layout::layoutPanel(p, measure, art);
                for (size_t bi = 0; bi < layout.bubbles.size() && bi < p.bubbles.size(); ++bi) {
                    const auto& b = p.bubbles[bi];
                    const auto& [box, tail, ordered] = layout.bubbles[bi];
                    if (!tail || b.noTail || kn::layout::balloonOval(b.kind).scale == 0) continue;
                    const float fontSize = float(fonts.of(b.kind).size);
                    const auto shape = kn::layout::tailShape(b.kind, box.size * 0.5f, *tail - box.center(), fontSize, kn::layout::tailByHand(b));
                    const auto what = quote(b.text) + " of " + b.speaker.toStdString() + " (" + p.bg.toStdString() + ")";
                    // a tail the author placed ends where he put it: not in an eye (mangaka §3, the tail never lies on the face)
                    if (kn::layout::tailByHand(b) && !kn::layout::tailsOffPanel(b)) {
                        const auto ends = tailEnds(box, b.kind, *tail, fontSize, true);
                        for (const auto& [who, face] : layout.faces) {
                            const float in = glm::min(face.size.x, face.size.y) * TAIL_INSIDE;
                            const Box core { face.pos + in, face.size - in * 2.f };
                            const bool inside = std::ranges::any_of(ends, [&](glm::vec2 e) {
                                return e.x >= core.pos.x && e.y >= core.pos.y && e.x <= core.pos.x + core.size.x && e.y <= core.pos.y + core.size.y;
                            });
                            if (!inside) continue;
                            // a tail aimed at its own speaker ends at his mouth: that is where a tail belongs, as on any
                            // page of the book; only a tail that lands on someone else's face misattributes the line
                            if (who == b.speaker) continue;
                            add({ .kind = "TAIL_FACE_HAND", .where = shortOrigin(b.origin),
                                  .what = what + ": its hand-placed " + (b.kind == kn::BubbleKind::THOUGHT ? "trail" : "tail") +
                                          " ends on the face of " + who.toStdString() });
                            break;
                        }
                    }
                    if (const auto out = trailLeavesPanel(shape, box, layout.rect.size)) {
                        add({ .kind = "TRAIL_OUT", .where = shortOrigin(b.origin),
                              .what = what + ": a circle of its trail at " + "({:.2f}, {:.2f})"_format(out->x, out->y).toStdString() + " lies past the panel border" });
                    }
                    // placed by hand: as long as the author made it (kn::layout::tailByHand)
                    if (kn::test::tailByHand(p, bi)) continue;
                    if (shape.shows() < fontSize * TAIL_SHOWS) {
                        add({ .kind = "TAILLESS", .where = shortOrigin(b.origin), .what = what + ": its tail ends inside the balloon" });
                        continue;
                    }
                    const float end = shape.trail.empty() ? shape.tip : shape.trail.front().at;
                    const glm::vec2 at = box.center() + shape.dir * end;
                    // one outline, one tail: a second tail hidden in the chain is a seam (ch5/YaraShop «и чужая краска», aimed
                    // up into the first on purpose) as long as another balloon of the chain shows its own
                    const auto chain = kn::layout::joinChain(p, bi);
                    const bool chainShows = std::ranges::any_of(chain, [&](size_t j) {
                        if (j >= layout.bubbles.size() || !layout.bubbles[j].tail || p.bubbles[j].noTail) return false;
                        const auto& o = layout.bubbles[j];
                        const float size = float(fonts.of(p.bubbles[j].kind).size);
                        return kn::layout::tailShape(p.bubbles[j].kind, o.box.size * 0.5f, *o.tail - o.box.center(), size, kn::layout::tailByHand(p.bubbles[j])).shows() >= size * TAIL_SHOWS;
                    });
                    if (chainShows) continue;
                    for (size_t j : chain) {
                        if (j >= layout.bubbles.size() || !kn::layout::inBalloon(layout.bubbles[j].box, p.bubbles[j].kind, at)) continue;
                        add({ .kind = "SWALLOWED", .where = shortOrigin(b.origin),
                              .what = what + ": its tail ends inside the joined " + quote(p.bubbles[j].text) });
                        break;
                    }
                }
            }
        }
    }
    std::sort(out.begin(), out.end(), [](const Issue& a, const Issue& b) { return a.where + a.kind < b.where + b.kind; });
    return out;
}

/// "KIND file" -> how many are listed in story/tests/<file>
std::map<std::string, size_t> debt(const char* file = "face_zone_debt.txt") {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::map<std::string, size_t> r;
    std::ifstream f(root / "story" / "tests" / file);
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') ++r[fileOf(l)];
    }
    return r;
}

}   // namespace

// Story.FacesFreeAndLinesByTheirSpeakers is switched off (author, 2026-11-24): it makes more trouble than it catches.
// Its face zones come from the art's json, and a crop of the art, a censored data/ copy (04_crisis/01_crisis/hug_cry) or a tail the
// author aimed at a face by hand all read as faults while the pages look right in both the censored and the full art.
// TEST(Story, FacesFreeAndLinesByTheirSpeakers) {
//     walk::reports(CHECK);
//     const auto issues = analyze();
//     if (const char* path = std::getenv("KN_FACE_DEBT")) {
//         std::ofstream f(path);
//         f << "# Lines on a face or by the wrong speaker (story/tests/FaceZoneTest.cpp). Fix the panel, delete the line. "
//              "Format: KIND file:line. Counted per kind and file.\n";
//         for (const auto& i : issues) f << i.kind << " " << i.where << "\n";
//     }
//     std::map<std::string, std::vector<const Issue*>> now;
//     for (const auto& i : issues) now[i.kind + " " + fileOf(i.where)].push_back(&i);
//     const auto listed = debt();
//     for (const auto& [file, list] : now) {
//         const size_t allowed = listed.count(file) ? listed.at(file) : 0;
//         if (list.size() <= allowed) continue;
//         for (const auto* i : list) {
//             ADD_FAILURE() << i->kind << " " << i->where << ": " << i->what << " (" << allowed
//                           << " allowed in story/tests/face_zone_debt.txt): move the box off the face / to its speaker's side";
//         }
//     }
//     for (const auto& [file, n] : listed) {
//         const size_t have = now.count(file) ? now.at(file).size() : 0;
//         if (have < n) std::cout << "[face_zone_debt] " << file << ": " << have << " now, " << n << " listed: delete "
//                                 << (n - have) << " line(s)\n";
//     }
// }

/**
 * A line whose speaker is in the frame (or with a `tailAt`) shows its tail: kn::layout::tailStop keeps the end a
 * MIN_TAIL past the outline, so a TAILLESS one is an engine bug; a SWALLOWED one is the script's (aim the first
 * balloon's tail away from the rest of its chain, or move the boxes); a TRAIL_OUT one too (aim the trail inside the
 * frame). Debt: story/tests/tail_shows_debt.txt, counted per
 * kind and file; KN_TAIL_SHOWS_DEBT=<file> writes the current list.
 */
TEST(Story, TailShowsPastItsBalloon) {
    walk::reports(TAIL_CHECK);
    const auto issues = tailIssues();
    if (const char* path = std::getenv("KN_TAIL_SHOWS_DEBT")) {
        std::ofstream f(path);
        f << "# Tails that do not show (story/tests/FaceZoneTest.cpp, Story.TailShowsPastItsBalloon). Fix the panel, delete "
             "the line. Format: KIND file:line. Counted per kind and file.\n";
        for (const auto& i : issues) f << i.kind << " " << i.where << "\n";
    }
    std::map<std::string, std::vector<const Issue*>> now;
    for (const auto& i : issues) now[i.kind + " " + fileOf(i.where)].push_back(&i);
    const auto listed = debt("tail_shows_debt.txt");
    for (const auto& [file, list] : now) {
        const size_t allowed = listed.count(file) ? listed.at(file) : 0;
        if (list.size() <= allowed) continue;
        for (const auto* i : list) {
            ADD_FAILURE() << i->kind << " " << i->where << ": " << i->what << " (" << allowed
                          << " allowed in story/tests/tail_shows_debt.txt)";
        }
    }
    for (const auto& [file, n] : listed) {
        const size_t have = now.count(file) ? now.at(file).size() : 0;
        if (have < n) std::cout << "[tail_shows_debt] " << file << ": " << have << " now, " << n << " listed: delete "
                                << (n - have) << " line(s)\n";
    }
}
