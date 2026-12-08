// Whose line, thought or tail it is: the detectors that a balloon stands on, points at and belongs to its own speaker
// (the face zone, the tail, the thought cloud, the off-frame voice, the shout, the speaker in the frame). One file of
// sections, one per detector; each section keeps its own test names, debt file (story/tests/debt/) and helpers.
#include <gtest/gtest.h>

#include <AUI/Platform/AFontManager.h>
#include <glm/glm.hpp>
#include <kn/Director.h>
#include <kn/ImageCache.h>
#include <kn/Paths.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/BubbleText.h>
#include <kn/layout/PageLayout.h>

#include "infra/HandTail.h"
#include "infra/SharedWalk.h"
#include "infra/Debt.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// ==== section: FaceZoneTest ====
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
// Story.FacesFreeAndLinesByTheirSpeakers fails on an offender not in story/tests/debt/face_zone_debt.txt (counted per kind and
// file, so moving lines does not break it). A listed one that is fixed is printed, not failed: fixers work on the story in
// parallel; delete its line. KN_FACE_DEBT=<file> writes the current list in the debt format.
namespace face_zone {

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

/// "KIND file" -> how many are listed in story/tests/debt/<file>
std::map<std::string, size_t> debt(AStringView file = "face_zone_debt.txt") {
    std::map<std::string, size_t> r;
    for (const auto& l : debts::entries(file)) ++r[fileOf(l)];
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
//         f << "# Lines on a face or by the wrong speaker (story/tests/layout/OwnerTest.cpp). Fix the panel, delete the line. "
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
//                           << " allowed in story/tests/debt/face_zone_debt.txt): move the box off the face / to its speaker's side";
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
 * frame). Debt: story/tests/debt/tail_shows_debt.txt, counted per
 * kind and file; KN_TAIL_SHOWS_DEBT=<file> writes the current list.
 */
TEST(Story, TailShowsPastItsBalloon) {
    walk::reports(TAIL_CHECK);
    const auto issues = tailIssues();
    if (const char* path = std::getenv("KN_TAIL_SHOWS_DEBT")) {
        std::ofstream f(path);
        f << "# Tails that do not show (story/tests/layout/OwnerTest.cpp, Story.TailShowsPastItsBalloon). Fix the panel, delete "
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
                          << " allowed in story/tests/debt/tail_shows_debt.txt)";
        }
    }
    for (const auto& [file, n] : listed) {
        const size_t have = now.count(file) ? now.at(file).size() : 0;
        if (have < n) std::cout << "[tail_shows_debt] " << file << ": " << have << " now, " << n << " listed: delete "
                                << (n - have) << " line(s)\n";
    }
}

}   // namespace face_zone

// ==== section: TaillessLineTest ====
// A spoken line has a tail to the one who says it. The engine aims a tail only at a head marked in the art
// (data/img/<id>.json anchors, a layer with `as`) inside the crop, or at a hand-chosen `tailAt`; otherwise the balloon
// has no tail at all, and the reader gives it to the nearest face or to whoever spoke last. Reader wave 3
// (reports/reader-review/full-w3-H.md #3, #4, #7): Kuni's «будильник меня разбудит» on the hands-only m_palms read as his
// (ch7/Final), Nika's «просто приезжай» on the laptop with no marked head (ch7/Nika), and his «„правильно понял“» over his
// own eyes on phone_hand_home, whose face was drawn but never marked: FaceZoneTest and TailOwnerTest see only marked
// heads, so a face the json does not know is invisible to them too. The fix: mark the head the art has (docs/art
// anchors), give the line a `tailAt` to its speaker (off the frame: to the edge he is behind), or `.noTail` on purpose.
//
// Story.SpokenLineHasATail fails on an offender not in story/tests/debt/tailless_line_debt.txt (counted per file, so moving
// lines does not break it). A listed one that is fixed is printed, not failed: delete its line.
// KN_TAILLESS_DEBT=<file> writes the current list in the debt format.
namespace tailless_line {

namespace {

namespace fs = std::filesystem;

/// "…/story/src/story/01_meeting/01_rain/Bell.cpp:31" -> "01_meeting/01_rain/Bell.cpp:31"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

std::string fileOf(const std::string& where) { return where.substr(0, where.rfind(':')); }

struct TaillessCheck {
    struct State {
        kn::layout::ArtLookup art = kn::layout::artOnDisk();
        std::map<std::string, std::string> found;   // origin -> what
    };
    std::shared_ptr<State> state = std::make_shared<State>();

    /// Is the speaker's head inside the crop of the panel (the engine aims the tail only at such a head)?
    bool headInFrame(const kn::Panel& p, const AString& who) const {
        for (const auto& l : p.layers) {
            if (l.as == who) return true;
        }
        const auto art = state->art(kn::ImageCache::key(p.bg, p.tone));
        if (!art || !art->layout) return true;   // no hints at all: not this test's business
        const auto& anchors = art->layout->anchors;
        const auto own = anchors.find(who);
        if (own == anchors.end()) return false;
        const auto box = kn::layout::panelBox({ kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * kn::layout::PAGE_ASPECT }, p);
        const auto at = kn::layout::coverFit({}, box.size, art->size, p.focus, p.zoom).map(own->second);
        return at.x >= 0 && at.y >= 0 && at.x <= box.size.x && at.y <= box.size.y;
    }

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            if (p.vn || p.bg.empty()) continue;
            for (const auto& b : p.bubbles) {
                if (b.kind != kn::BubbleKind::SPEECH && b.kind != kn::BubbleKind::WHISPER) continue;
                if (b.speaker.empty() || b.noTail || b.tailAt || !b.target.empty()) continue;
                if (headInFrame(p, b.speaker)) continue;
                const auto where = shortOrigin(b.origin);
                if (where.starts_with("debug") || where.starts_with("/")) continue;   // the bubble test bench
                state->found.emplace(where, "«" + b.text.toStdString() + "» of " + b.speaker.toStdString() + " on " +
                                                p.bg.toStdString() + ": no head of " + b.speaker.toStdString() +
                                                " in the crop, no tailAt");
            }
        }
        return {};
    }
};

const TaillessCheck& check() {
    static const TaillessCheck c;
    return c;
}

const size_t CHECK = walk::add("Story.SpokenLineHasATail", [] { return kn::ExploreCheck(check()); });

/// file -> how many are listed
std::map<std::string, size_t> debt() {
    std::map<std::string, size_t> r;
    for (const auto& l : debts::entries("tailless_line_debt.txt")) ++r[fileOf(l)];
    return r;
}

}   // namespace

/**
 * A SPEECH or WHISPER line points its tail at its speaker (docs/STORY_API.md «Порядок баблов: читаемость кадра»): his
 * head marked in the art and in the crop, or a `tailAt`.
 */
TEST(Story, SpokenLineHasATail) {
    walk::reports(CHECK);
    const auto& found = check().state->found;
    if (const char* path = std::getenv("KN_TAILLESS_DEBT")) {
        std::ofstream f(path);
        f << "# Spoken lines without a tail (story/tests/layout/OwnerTest.cpp). Mark the head, give a tailAt, delete the "
             "line. Format: file:line. Counted per file.\n";
        for (const auto& [where, what] : found) f << where << "\n";
    }
    std::map<std::string, std::vector<std::pair<std::string, std::string>>> now;
    for (const auto& [where, what] : found) now[fileOf(where)].emplace_back(where, what);
    const auto listed = debt();
    for (const auto& [file, list] : now) {
        const size_t allowed = listed.count(file) ? listed.at(file) : 0;
        if (list.size() <= allowed) continue;
        for (const auto& [where, what] : list) {
            ADD_FAILURE() << where << ": " << what << " (" << allowed << " allowed in story/tests/debt/tailless_line_debt.txt)";
        }
    }
    for (const auto& [file, n] : listed) {
        const size_t have = now.count(file) ? now.at(file).size() : 0;
        if (have < n) std::cout << "[tailless_line_debt] " << file << ": " << have << " now, " << n << " listed: delete "
                                << (n - have) << " line(s)\n";
    }
}

}   // namespace tailless_line

// ==== section: TailOwnerTest ====
// A hand-chosen tail (`tailAt`) points at the one who speaks. Reader wave w2-B (reports/reader-review/full-w2-B.md,
// items 1 and 6): Kuni's «…не знаю. помню.» had its tail in Papik's open mouth, Barsuk's «не-е. вообще нет. я…» pointed
// at Papik and Kuni. The engine aims an automatic tail at the speaker's head itself; a `tailAt` written by hand (or by
// `--edit`) is not checked by anything else, and after a crop or a bubble moves it can end up on another face.
// Checked on every click of every branch, with the crop the game uses (kn::layout::coverFit on the reference page) and
// the heads marked in data/img/<id>.json.
namespace tail_owner {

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

/// story/tests/debt/tail_owner_debt.txt: `<file> <count>` — how many such tails a scene file still has (per file, so a line
/// moved inside the file does not break the test). A file over its count has a new one to look at.
std::map<std::string, size_t> readDebt(AStringView name = "tail_owner_debt.txt") {
    std::map<std::string, size_t> debt;
    for (const auto& l : debts::entries(name)) {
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

/// Every tail ends nearer its speaker's head than any other marked head (TailNearestCheck); story/tests/debt/tail_nearest_debt.txt
/// holds the files that still have such tails.
TEST(Story, TailEndsNearestItsSpeaker) { expectWithinDebt(NEAREST, "tail_nearest_debt.txt"); }

}   // namespace tail_owner

// ==== section: ThoughtOwnerTest ====
// A thought cloud belongs to the face in the frame. When the thinker is not drawn in the art at all (his voice over a
// frame of someone else, Kuni invisible in interlude III) and the crop shows exactly one other marked head, the reader
// gives the cloud to that face: reader waves w1-C and w2-C (reports/reader-review/full-w2-C.md, items 1, 2, 8) read his
// «Капот я крашу третий месяц…» as Irina's, his «Она работает. А я стою тут…» as Yara's and Kuni's «только попробуй»
// as the cat's. Speech is not checked: its tail points off the frame. SpeakerInFrameTest covers a thinker who is drawn
// but cropped out; this one covers a thinker who is not drawn.
// Story.ThoughtHasItsThinker: the same cloud on a crop with no marked face at all is nobody's, and the neighbour frame
// gives it away: w3-C read «Капот я крашу…» on the hood alone, next to Irina's close-up, as hers a third time. An
// explicit `.tailAt` names the place of a thinker the art can't draw (Kuni invisible: the drop, the cable) and passes.
namespace thought_owner {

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
std::map<std::string, size_t> readDebt(AStringView name) {
    std::map<std::string, size_t> debt;
    for (const auto& l : debts::entries(name)) {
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

}   // namespace thought_owner

// ==== section: InvisibleThoughtTest ====
// Kuni's thoughts while nobody can see her (interlude III «Невидимка») are clouds that belong to nobody in the picture.
// Reader wave 1 C (reports/reader-review/full-w1-C.md): a tail from her thought to the cat or to his face gives the
// thought to them. Checked on every click of every branch, with the crop the game uses.
namespace invisible_thought {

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

}   // namespace invisible_thought

// ==== section: OffFrameVoiceTest ====
// A line of someone who is not drawn gets no tail (PageLayout: a tail points at a marked head), so on a frame that shows
// exactly one other marked face the reader gives the tailless balloon to that face. Reader waves w2-D #16 and w3-D
// (reports/reader-review/full-w3-D.md, items 2 and 7): his «Да. Извини. Уснул.» and «Там кто-то живёт?» on Nika's
// video call, his «Ага. Вижу.» and «Кот мне в ухо дул» on the kitchen frames of Kuni alone read as theirs.
// ThoughtOwnerTest checks the same for thought clouds; SpeakerInFrameTest a speaker who is drawn but cropped out. The fix:
// his own frame, or `.tailAt` past the border (kn::layout::offPanelTail: a voice from off the frame).
namespace off_frame_voice {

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

/// story/tests/debt/off_frame_voice_debt.txt: `<file> <count>`, counted per file (as speaker_frame_debt.txt).
std::map<std::string, size_t> readDebt() {
    std::map<std::string, size_t> debt;
    for (const auto& l : debts::entries("off_frame_voice_debt.txt")) {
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

}   // namespace off_frame_voice

// ==== section: ShoutOwnerTest ====
// A shout belongs to the face in the frame: the spiky SHOUT has no tail a reader follows, so when its speaker is not
// drawn in the art at all and another marked head is in the crop, the reader gives the shout to that face. Reader wave
// 1 G/H (reports/reader-review/full-w1-G.md #5, full-w1-H.md #3): his «НЕ НАЗЫВАЙ МЕНЯ ТАК» on Kuni's close-up
// (kuni_door) and over her phone (phone_irl_kuni) read as hers. The fix is his own reaction frame (papik_face*_shout).
// Checked on every click of every branch, with the crop the game uses (kn::layout::coverFit on the reference page).
namespace shout_owner {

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

}   // namespace shout_owner

// ==== section: SpeakerInFrameTest ====
// A line belongs to the face in the frame: when the art marks the speaker's head (data/img/<id>.json anchors), but the
// panel's crop cuts the speaker out and shows another marked head instead, the reader gives the line to the face he
// sees. Reader wave 1 D (reports/reader-review/full-w1-D.md, item 1): «Две недели вместе… / А я ебашил как лошадь» on a
// close-up of Kuni's «:3» out of floor_talk read as her lines. Checked on every click of every branch, with the crop the
// game uses (kn::layout::coverFit on the reference page).
namespace speaker_in_frame {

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

/// story/tests/debt/speaker_frame_debt.txt: `<file> <count>` — how many such lines a scene file still has (counted per file,
/// so a line moved inside the file does not break the test). A reaction shot of the listener under a line that cannot
/// be hers is the author's call; a file over its count has a new one to look at.
std::map<std::string, size_t> readDebt() {
    std::map<std::string, size_t> debt;
    for (const auto& l : debts::entries("speaker_frame_debt.txt")) {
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

}   // namespace speaker_in_frame
