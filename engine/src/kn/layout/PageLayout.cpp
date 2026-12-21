#include "PageLayout.h"
#include "BubbleText.h"
#include "ScreenFit.h"
#include "ScreenQuad.h"

#include <algorithm>
#include <array>

#include <cmath>
#include <limits>
#include <numbers>
#include <cstdlib>
#include <iostream>

namespace kn::layout {

Box panelBox(glm::vec2 pageSize, const Panel& panel) {
    const auto& p = panel.rect;
    const float outer = pageSize.x * 0.045f;
    const float gutter = pageSize.x * 0.018f;
    glm::vec2 inner = pageSize - outer * 2.f;
    glm::vec2 pos = outer + glm::vec2(p.x, p.y) * inner;
    glm::vec2 size = glm::vec2(p.w, p.h) * inner;
    // gutters: shrink every edge that is not on the page border
    auto shrink = [&](float& start, float& len, float from, float to) {
        if (from > 0.001f) {
            start += gutter * 0.5f;
            len -= gutter * 0.5f;
        }
        if (to < 0.999f) len -= gutter * 0.5f;
    };
    shrink(pos.x, size.x, p.x, p.x + p.w);
    shrink(pos.y, size.y, p.y, p.y + p.h);
    if (!panel.border) {
        // full-bleed: extend borders touching the page edge
        if (p.x < 0.001f) {
            pos.x -= outer;
            size.x += outer;
        }
        if (p.y < 0.001f) {
            pos.y -= outer;
            size.y += outer;
        }
        if (p.x + p.w > 0.999f) size.x += outer;
        if (p.y + p.h > 0.999f) size.y += outer;
    }
    return { pos, size };
}

Fit coverFit(glm::vec2 boxPos, glm::vec2 boxSize, glm::vec2 imageSize, Point focus, float zoom) {
    float scale = glm::max(boxSize.x / imageSize.x, boxSize.y / imageSize.y) * zoom;
    glm::vec2 drawn = imageSize * scale;
    glm::vec2 pos = boxPos + boxSize * 0.5f - drawn * glm::vec2(focus.x, focus.y);
    pos = glm::clamp(pos, boxPos + boxSize - drawn, boxPos);
    return { pos, drawn };
}

namespace {

/// What the art of a panel says about free space: boxes to keep visible and where each character's head is (panel px).
struct PanelHints {
    std::vector<Box> avoid;
    std::map<AString, glm::vec2> heads;
    std::map<AString, Box> faces;
};

bool contains(const Box& b, glm::vec2 v) {
    return v.x >= b.pos.x && v.y >= b.pos.y && v.x <= b.pos.x + b.size.x && v.y <= b.pos.y + b.size.y;
}

/// PanelLayout::faces from the art's `avoid` rects (panel px, not clipped) and the heads.
std::map<AString, Box> facesOf(const std::vector<Box>& rects, const std::map<AString, glm::vec2>& heads, glm::vec2 size) {
    std::map<AString, Box> out;
    for (const auto& [who, head] : heads) {
        const float half = size.y * FACE_HALF;
        Box face { head - half, glm::vec2(half * 2.f) };
        const Box* best = nullptr;
        for (const auto& r : rects) {
            if (!contains(r, head)) continue;
            // a rect over two people says nothing about the size of one face
            if (std::ranges::any_of(heads, [&](const auto& o) { return o.first != who && contains(r, o.second); })) continue;
            if (!best || r.size.x * r.size.y < best->size.x * best->size.y) best = &r;
        }
        if (best) {
            const float side = glm::min(best->size.x, best->size.y) * FACE_SIDE;
            const glm::vec2 lo = glm::max(glm::vec2(head.x - side * 0.5f, head.y - side * FACE_ABOVE), best->pos);
            const glm::vec2 hi = glm::min(glm::vec2(head.x + side * 0.5f, head.y + side * (1.f - FACE_ABOVE)), best->pos + best->size);
            if (hi.x > lo.x && hi.y > lo.y) face = { lo, hi - lo };
        }
        // inside the panel only: what the crop cuts away is not covered
        const glm::vec2 lo = glm::max(face.pos, glm::vec2(0)), hi = glm::min(face.pos + face.size, size);
        if (hi.x > lo.x && hi.y > lo.y) out[who] = { lo, hi - lo };
    }
    return out;
}

PanelHints hintsOf(const Panel& p, glm::vec2 size, const ArtLookup& art) {
    PanelHints hints;
    std::vector<Box> artRects;   // the art's avoid rects, not clipped: the faces are cut from them
    auto clipToPanel = [&](Box b) {
        glm::vec2 lo = glm::max(b.pos, glm::vec2(0)), hi = glm::min(b.pos + b.size, size);
        if (hi.x > lo.x && hi.y > lo.y) hints.avoid.push_back({ lo, hi - lo });
    };
    if (!p.bg.empty()) {
        if (auto e = art(ImageCache::key(p.bg, p.tone)); e && e->layout) {
            const auto& layout = *e->layout;
            auto fit = coverFit({}, size, e->size, p.focus, p.zoom);
            for (const auto& a : layout.avoid) {
                glm::vec2 p0 = fit.map({ a.x, a.y }), p1 = fit.map({ a.x + a.z, a.y + a.w });
                artRects.push_back({ p0, p1 - p0 });
                clipToPanel({ p0, p1 - p0 });
            }
            if (p.screen && p.screenCorners) {
                // set by its corners: the box around them
                glm::vec2 lo(std::numeric_limits<float>::max()), hi(std::numeric_limits<float>::lowest());
                for (size_t i = 0; i < 4; ++i) {
                    const auto c = fit.map({ (*p.screenCorners)[i].x, (*p.screenCorners)[i].y });
                    lo = glm::min(lo, c);
                    hi = glm::max(hi, c);
                }
                clipToPanel({ lo, hi - lo });
            } else if (p.screen && (layout.screen || p.screenArea)) {
                // text on a screen is read like a bubble: keep it visible (bounding box of the rotated screen)
                auto sc = p.screenArea ? glm::vec4(p.screenArea->x, p.screenArea->y, p.screenArea->w, p.screenArea->h) : *layout.screen;
                glm::vec2 c = fit.map({ sc.x + sc.z * 0.5f, sc.y + sc.w * 0.5f });
                glm::vec2 half = glm::vec2(sc.z, sc.w) * fit.size * 0.5f;
                if (!isCardScreen(p.screen->kind) && p.screen->kind != ScreenKind::VIDEOS && layout.screenAngle == 0) {
                    // only the rows with text (a bit more for wrapped lines), empty screen below is free
                    float used = (2.f + float(p.screen->lines.size()) * 1.15f) / float(glm::max(p.screen->rows, 3));
                    float h = half.y * 2.f * glm::min(1.f, used);
                    c.y += h * 0.5f - half.y;
                    half.y = h * 0.5f;
                }
                float a = glm::radians(layout.screenAngle), ca = std::abs(std::cos(a)), sa = std::abs(std::sin(a));
                glm::vec2 ext { half.x * ca + half.y * sa, half.x * sa + half.y * ca };
                clipToPanel({ c - ext, ext * 2.f });
            }
            for (const auto& [who, at] : layout.anchors) {
                glm::vec2 h = fit.map(at);
                if (h.x >= 0 && h.y >= 0 && h.x <= size.x && h.y <= size.y) hints.heads[who] = h;
            }
        }
    }
    for (const auto& l : p.layers) {
        float h = size.y * l.h;
        auto e = art(ImageCache::key(l.image, p.tone));
        glm::vec2 sprite = e && e->size.y > 0 ? glm::vec2(h * e->size.x / e->size.y, h) : glm::vec2(h * 0.55f, h);
        glm::vec2 anchor = glm::vec2(l.pos.x, l.pos.y) * size;
        glm::vec2 pos = l.anchorCenter ? anchor - sprite * 0.5f : anchor - glm::vec2(sprite.x * 0.5f, sprite.y);
        clipToPanel({ pos + glm::vec2(sprite.x * 0.15f, 0), { sprite.x * 0.7f, sprite.y * 0.45f } });   // head and torso
        if (!l.as.empty()) hints.heads[l.as] = pos + glm::vec2(sprite.x * 0.5f, sprite.y * 0.18f);
    }
    // heads themselves stay visible
    for (const auto& [who, h] : hints.heads) {
        float rad = size.y * FACE_HALF;
        hints.avoid.push_back({ h - rad, glm::vec2(rad * 2.f) });
    }
    hints.faces = facesOf(artRects, hints.heads, size);
    return hints;
}

/**
 * A box that runs off the page goes back onto it, inset by the page's outer margin. The author places a box by hand for
 * the Russian line; the English one is taller in the same narrow column and climbed over the top of the page (reader
 * review full-w10 b EN: «Everyone cracks up…», «The night after the handprint…»). A box already on the page stays put,
 * so the Russian layout the author accepted does not move.
 */
void keepOnThePage(PanelLayout& layout, glm::vec2 pageSize) {
    const float inset = pageSize.x * 0.015f;
    const glm::vec2 lo = glm::vec2(inset) - layout.rect.pos;
    const glm::vec2 hi = pageSize - glm::vec2(inset) - layout.rect.pos;
    for (auto& b : layout.bubbles) {
        const bool off = b.box.pos.x < -layout.rect.pos.x || b.box.pos.y < -layout.rect.pos.y ||
                         b.box.pos.x + b.box.size.x > pageSize.x - layout.rect.pos.x ||
                         b.box.pos.y + b.box.size.y > pageSize.y - layout.rect.pos.y;
        if (!off) continue;
        b.box.pos = glm::clamp(b.box.pos, lo, glm::max(lo, hi - b.box.size));
    }
}

AString describe(const Box& b) {
    return "(" + AString::number(int(b.pos.x)) + ", " + AString::number(int(b.pos.y)) + ") " +
           AString::number(int(b.size.x)) + "x" + AString::number(int(b.size.y));
}

}   // namespace

glm::vec2 offPanelTail(const Box& box, glm::vec2 panelSize, Point aim, const Quad& quad) {
    const glm::vec2 c = box.center();
    const glm::vec2 lo = box.pos, hi = box.pos + box.size;
    struct Edge {
        float gap;       // from the box to the edge
        bool aimed;      // the author's point is on this side
        bool named;      // the author's point is past this side, not on it
        glm::vec2 tip;
    };
    const glm::vec2 along = glm::clamp(c, panelSize * 0.08f, panelSize * 0.92f);
    const glm::vec2 t = along / panelSize;   // where along the side, as a fraction of the rectangle
    // a point of the drawn side between two corners of the quad, in panel px
    auto side = [&](Point a, Point b, float f) { return glm::mix(glm::vec2(a.x, a.y), glm::vec2(b.x, b.y), f) * panelSize; };
    const std::array<Edge, 4> edges { {
        { lo.x, aim.x <= 0.f, aim.x < 0.f, side(quad.tl, quad.bl, t.y) },
        { panelSize.x - hi.x, aim.x >= 1.f, aim.x > 1.f, side(quad.tr, quad.br, t.y) },
        { lo.y, aim.y <= 0.f, aim.y < 0.f, side(quad.tl, quad.tr, t.x) },
        { panelSize.y - hi.y, aim.y >= 1.f, aim.y > 1.f, side(quad.bl, quad.br, t.x) },
    } };
    // past the border the author named the side: the tail leaves there, however near another edge is (ch1/Dawn: her
    // thought from the doorway on the right, the box near the bottom)
    if (auto named = std::ranges::find_if(edges, &Edge::named); named != edges.end()) return named->tip;
    // nearest; the aimed side wins unless another is clearly nearer (a few % of the panel)
    const float slack = glm::min(panelSize.x, panelSize.y) * 0.06f;
    const auto best = std::ranges::min_element(edges, {}, [&](const Edge& e) { return e.gap - (e.aimed ? slack : 0.f); });
    return best->tip;
}

OffPanelVoice offPanelVoice(Box box, BubbleKind kind, glm::vec2 panelSize, Point aim, float tail, bool placed, const Quad& quad) {
    const float scale = glm::max(balloonOval(kind).scale, 1.f);
    // the end moves along the side with the box: twice is enough for it to settle
    for (int pass = 0; pass < 2; ++pass) {
        const glm::vec2 tip = offPanelTail(box, panelSize, aim, quad), out = tip - box.center();
        // a box centred on the border: the end fell on its centre and the tail had no length (w17 ch5/EdgeEvening
        // «и это тоже я.»); it goes out to where the voice is
        const glm::vec2 toAim = glm::vec2(aim.x, aim.y) * panelSize - box.center();
        if (glm::length(out) < 1e-3f && glm::length(toAim) < 1e-3f) break;
        const glm::vec2 dir = glm::normalize(glm::length(out) < 1e-3f ? toAim : out);
        const float oval = 1.f / glm::length(dir / (box.size * 0.5f * scale));
        const float short_ = tail - (glm::length(out) - oval);
        if (short_ <= 0) break;
        // a thought's trail stays inside: its cloud steps in from the border like an unplaced box. Its end past the border
        // put the circles in the page margin or the gutter, leading nowhere (w21 d p29, p31, p33, p40, p48; FaceZoneTest
        // TRAIL_OUT)
        if (placed && kind != BubbleKind::THOUGHT) return { .box = box, .tip = tip + dir * short_ };
        box.pos = glm::clamp(box.pos - dir * short_, glm::vec2(0), glm::max(panelSize - box.size, glm::vec2(0)));
    }
    return { .box = box, .tip = offPanelTail(box, panelSize, aim, quad) };
}

float faceShare(const Box& box, BubbleKind kind, const Box& face) {
    if (face.size.x <= 0 || face.size.y <= 0) return 0;
    const auto oval = balloonOval(kind);
    if (oval.scale == 0) return overlap(box, face) / (face.size.x * face.size.y);
    const glm::vec2 c = box.center(), rad = box.size * 0.5f * oval.scale;
    constexpr int N = 16;
    int hit = 0;
    for (int y = 0; y < N; ++y) {
        for (int x = 0; x < N; ++x) {
            const glm::vec2 d = (face.pos + face.size * glm::vec2((float(x) + 0.5f) / N, (float(y) + 0.5f) / N) - c) / rad;
            hit += glm::dot(d, d) <= 1.f;
        }
    }
    return float(hit) / float(N * N);
}

glm::vec2 tailStop(const Box& box, BubbleKind kind, glm::vec2 target, const std::map<AString, Box>& faces, float minTail, glm::vec2 panel) {
    const glm::vec2 c = box.center(), ray = target - c;
    float enter = 1.f;   // along the ray from the box centre to the target
    for (const auto& [who, f] : faces) {
        // only the face it is aimed at: stopped at another face on its way, it pointed at that one (ch1/Fireplace «Кого?»)
        if (!contains(f, target)) continue;
        if (contains(f, c)) continue;   // the box is on that face already: keepOffFaces could not free it
        // slab test: where the segment c → target enters the rect
        float t0 = 0, t1 = 1;
        for (int k = 0; k < 2; ++k) {
            if (std::abs(ray[k]) < 1e-6f) {
                if (c[k] < f.pos[k] || c[k] > f.pos[k] + f.size[k]) t0 = 2;
                continue;
            }
            float a = (f.pos[k] - c[k]) / ray[k], b = (f.pos[k] + f.size[k] - c[k]) / ray[k];
            if (a > b) std::swap(a, b);
            t0 = glm::max(t0, a);
            t1 = glm::min(t1, b);
        }
        if (t0 <= t1 && t0 < enter) enter = t0;
    }
    const float length = glm::length(ray);
    if (length < 1e-3f) return target;
    // a speaker in the frame always gets a tail that shows (w17 a): never shorter than the outline plus minTail
    const glm::vec2 dir = ray / length;
    const auto stub = [&](glm::vec2 d, float share = 1.f) { return c + d * (tailShape(kind, box.size * 0.5f, d, 0, false).outline + minTail * share); };
    if (length * enter >= glm::distance(c, stub(dir))) return c + ray * enter;
    // so short a tail, straight, pokes into the face by the balloon: it turns a little to end beside it, by the cheek
    // rather than on the eyes (FaceZoneTest TAIL_FACE); with no room for the whole stub anywhere it gets shorter, down
    // to half of it, before it lies on the face (w22 a: the stub grew to a font size, ch6/Instrument «Чем ещё могу помочь»)
    // and stays in its frame: a stub longer than the way to a point by the border went past it into the gutter (w22 a,
    // ch5/EdgeEvening «перезапущу…», TRAIL_OUT)
    const auto inFrame = [&](glm::vec2 at) { return panel.x <= 0 || (at.x >= 0 && at.y >= 0 && at.x <= panel.x && at.y <= panel.y); };
    const auto offFaces = [&](glm::vec2 at) { return inFrame(at) && std::ranges::none_of(faces, [&](const auto& f) { return contains(f.second, at); }); };
    constexpr std::array TURNS = { 0.f, 10.f, 20.f, 30.f, 40.f, 50.f, 60.f };   // degrees, the least first
    for (float share : { 1.f, 0.8f, 0.65f, 0.5f }) {   // half: the old least, still over FaceZoneTest TAIL_SHOWS
        for (float turn : TURNS) {
            for (float side : { 1.f, -1.f }) {
                const float a = glm::radians(turn * side);
                const glm::vec2 d { dir.x * std::cos(a) - dir.y * std::sin(a), dir.x * std::sin(a) + dir.y * std::cos(a) };
                if (const auto at = stub(d, share); offFaces(at)) return at;
            }
        }
    }
    // no stub off the faces anywhere: where the tail stops short of the face, as before the stub (ch6/Instrument: her collar)
    if (const auto own = c + ray * enter; inFrame(own)) return own;
    return stub(dir);
}

float TailShape::shows() const {
    if (!trail.empty()) return trail.back().at + trail.back().radius - outline;
    return glm::max(tip - outline, 0.f);
}

TailShape tailShape(BubbleKind kind, glm::vec2 half, glm::vec2 to, float fontSize, bool toTheEnd) {
    const auto oval = balloonOval(kind);
    const float reach = glm::length(to);
    if (oval.scale == 0 || reach < 1e-3f) return {};
    TailShape out { .dir = to / reach };
    out.edge = 1.f / glm::length(out.dir / (half * oval.scale));
    out.outline = out.edge;
    switch (kind) {
        case BubbleKind::THOUGHT: {
            // the circles stop at the end: past it they sat on his eye (ch7/Irina «persona.md…») or in the next panel
            // placed by hand, the last circle lies on the handle: the three spread over the whole way there
            const float step = toTheEnd ? glm::max((reach - out.edge - fontSize * (0.6f + 0.17f)) / 2.f, fontSize * 0.75f) : fontSize * 0.75f;   // 0.17: the last circle's radius
            for (int i = 0; i < 3; ++i) {
                const TailShape::Circle circle { .at = out.edge + fontSize * 0.6f + float(i) * step, .radius = fontSize * (0.35f - float(i) * 0.09f) };
                if (circle.at + circle.radius > reach) break;
                out.trail.push_back(circle);
            }
            // a face right by the cloud leaves no room for the first circle: one smaller in the room there is, or the
            // thought had no trail at all and read as narration (w17 a p54 «…двенадцать»)
            if (const float room = reach - out.edge; out.trail.empty() && room >= fontSize * 0.4f) {
                const float radius = glm::min(fontSize * 0.3f, room * 0.35f);
                out.trail.push_back({ .at = reach - radius, .radius = radius });
            }
            break;
        }
        case BubbleKind::SHOUT: {
            out.outline = out.edge * 1.5f;   // the spikes reach 1.25–1.5 radii: the long one goes past them, or it hides among them
            out.base = out.edge * 0.85f;
            const float length = toTheEnd ? reach : out.edge * 0.75f + glm::clamp(reach * 0.3f, fontSize * 1.5f, fontSize * 3.f);
            out.tip = out.base + glm::min(length, glm::max(reach - out.base, 0.f));   // never past its end: the face edge (tailStop)
            break;
        }
        default: {   // speech, whisper
            out.base = out.edge * 0.8f;
            float length = glm::clamp(reach * 0.35f, fontSize * 0.8f, fontSize * 2.5f);
            // a voice from off the frame: the tail runs out to the panel edge (offPanelTail) and ends there: a longer one
            // crossed the gutter into the next panel (rr3 p16)
            // placed by hand, it ends on the handle (tailByHand)
            if (toTheEnd) length = reach - out.base;
            // never past its end either: the edge of the speaker's face (tailStop), aimed at the head mark it ran onto the eyes
            out.tip = out.base + glm::min(length, glm::max(reach - out.base, 0.f));
        }
    }
    return out;
}

CloudSeam cloudSeam(glm::vec2 half, glm::vec2 otherHalf, glm::vec2 offset, float fontSize) {
    const float distance = glm::length(offset);
    if (distance < 1e-3f) return {};
    const glm::vec2 dir = offset / distance;
    const float scale = balloonOval(BubbleKind::THOUGHT).scale;
    const auto radiusAlong = [](glm::vec2 rad, glm::vec2 d) { return 1.f / glm::length(d / rad); };
    const float tip = radiusAlong(half * scale, dir), otherTip = radiusAlong(otherHalf * scale, dir);
    CloudSeam out { .gap = distance - tip - otherTip };
    if (out.gap <= fontSize * SEAM_MERGE) {
        // the bumps of two clouds meeting tip to tip leave small pockets between them: each got an ink ring and no
        // fill, specks in the seam of one cloud (letterer, two passes in a row). A core across the seam fills them
        const bool vertical = std::abs(offset.y) > std::abs(offset.x);
        const glm::vec2 across = vertical ? glm::vec2(1, 0) : glm::vec2(0, 1);
        const glm::vec2 along = vertical ? glm::vec2(0, 1) : glm::vec2(1, 0);
        const float thick = 0.5f * glm::min(radiusAlong(half, across), radiusAlong(otherHalf, across));
        const float open = glm::max(out.gap, 0.f);
        out.core = CloudSeam::Ellipse { dir * (tip + open * 0.5f), across * thick + along * (open * 0.5f + fontSize * 0.8f) };
        return out;
    }
    // apart: beads across the gap, as the trail of a thought, none of them touching either cloud
    const int count = glm::clamp(int(out.gap / (fontSize * 0.9f)), 1, 4);
    const float step = out.gap / float(count);
    const float radius = glm::min(fontSize * SEAM_BEAD, step * 0.28f);
    for (int i = 0; i < count; ++i) {
        out.beads.push_back({ .center = dir * (tip + step * (float(i) + 0.5f)), .radii = glm::vec2(radius) });
    }
    return out;
}

std::vector<size_t> joinChain(const Panel& p, size_t i) {
    size_t first = i, last = i;
    while (first > 0 && first < p.bubbles.size() && p.bubbles[first].join) --first;
    while (last + 1 < p.bubbles.size() && p.bubbles[last + 1].join) ++last;
    std::vector<size_t> out;
    for (size_t j = first; j <= last && j < p.bubbles.size(); ++j) {
        if (j != i) out.push_back(j);
    }
    return out;
}

bool inBalloon(const Box& box, BubbleKind kind, glm::vec2 at) {
    const float scale = balloonOval(kind).scale;
    if (scale == 0) return contains(box, at);
    const glm::vec2 d = (at - box.center()) / (box.size * 0.5f * scale);
    return glm::dot(d, d) < 1.f;
}

bool crosses(const Box& box, BubbleKind kind, glm::vec2 tip, const Box& other, BubbleKind otherKind) {
    constexpr int STEPS = 16;
    const glm::vec2 c = box.center();
    for (int k = 1; k <= STEPS; ++k) {
        const glm::vec2 at = glm::mix(c, tip, float(k) / STEPS);
        if (!inBalloon(box, kind, at) && inBalloon(other, otherKind, at)) return true;
    }
    return false;
}

Box vnTextBox(glm::vec2 size) {
    const float margin = size.x * 0.04f, h = size.y * 0.27f;
    return { { margin, size.y - h - margin * 0.6f }, { size.x - margin * 2.f, h } };
}

PanelLayout layoutPanel(const Panel& p, const Measure& measure, const ArtLookup& art, float pageWidth) {
    const glm::vec2 pageSize = glm::floor(glm::vec2(pageWidth, pageWidth * PAGE_ASPECT));
    PanelLayout out { .rect = panelBox(pageSize, p) };
    const glm::vec2 size = out.rect.size;
    if (p.vn) {
        // a VN screen: one text box for every line, the manga reading order doesn't apply
        for (size_t i = 0; i < p.bubbles.size(); ++i) {
            out.bubbles.push_back({ .box = vnTextBox(size), .ordered = false });
        }
        return out;
    }
    const auto hints = hintsOf(p, size, art);
    PanelSpace space { .size = size, .margin = size.x * 0.03f, .avoid = hints.avoid };
    std::vector<Placed> placed;
    std::vector<AOptional<glm::vec2>> tails;
    bool chainTailed = false;   // an earlier balloon of this join chain has a tail
    for (size_t bi = 0; bi < p.bubbles.size(); ++bi) {
        const auto& b = p.bubbles[bi];
        if (!b.join) chainTailed = false;
        AOptional<glm::vec2> head;
        // the tail points at the speaker unless the author chose another character (or nobody); a joined balloon has
        // none of its own when the chain has one already: one outline, one tail (w17 a p52 «Хочу» stuck a second one
        // into her face)
        if (auto it = hints.heads.find(b.target.empty() ? b.speaker : b.target); it != hints.heads.end() && !hasNoTail(p, bi) && !(b.join && chainTailed)) {
            head = it->second;
        }
        // a place chosen by hand beats any head, but not «no tail» (hasNoTail: a joined thought draws no trail at all):
        // with both set a joined cloud kept its tail (w13 c Nika)
        if (b.tailAt && !hasNoTail(p, bi)) head = glm::vec2(b.tailAt->x, b.tailAt->y) * size;
        chainTailed = chainTailed || head.hasValue();
        AOptional<glm::vec2> at;
        if (b.at) at = glm::vec2(b.at->x, b.at->y) * size;
        glm::vec2 box = measure(b, size.x, pageSize.x);
        box.x = glm::min(box.x, size.x * 0.98f);
        tails.push_back(head);
        append(space, placed, { .size = box, .kind = b.kind, .head = head, .at = at, .spot = b.spot });
    }
    out.avoid = hints.avoid;
    out.heads = hints.heads;
    out.faces = hints.faces;
    std::vector<bool> offPanel;
    for (size_t i = 0; i < placed.size(); ++i) {
        offPanel.push_back(i < p.bubbles.size() && !hasNoTail(p, i) && tailsOffPanel(p.bubbles[i]));
        if (offPanel.back()) {
            const auto voice = offPanelVoice(placed[i].box, p.bubbles[i].kind, size, *p.bubbles[i].tailAt, pageSize.x * OFF_PANEL_TAIL, p.bubbles[i].at.hasValue(), p.quad);
            out.bubbles.push_back({ .box = voice.box, .tail = voice.tip, .ordered = placed[i].ordered });
            continue;
        }
        out.bubbles.push_back({ .box = placed[i].box, .tail = tails[i], .ordered = placed[i].ordered });
    }
    keepOnThePage(out, pageSize);
    // a tail points at the speaker but stops at the face: aimed at the head mark (the eyes) it ran onto them
    for (size_t i = 0; i < out.bubbles.size(); ++i) {
        auto& b = out.bubbles[i];
        if (b.tail && !offPanel[i] && i < p.bubbles.size() && !tailByHand(p.bubbles[i])) b.tail = tailStop(b.box, p.bubbles[i].kind, *b.tail, out.faces, pageSize.x * MIN_TAIL, size);
    }
    // one outline, one tail: a tail that runs into another balloon of its join chain hides in it, so it leaves from that
    // one, the nearer to the speaker (w17 a p52: «Я знаю» aimed down through «Хочу» under it and had none). A joined
    // thought takes it never (joinedThought): the trail stays on the cloud it leaves
    for (size_t i = 0; i < out.bubbles.size() && i < p.bubbles.size(); ++i) {
        if (!out.bubbles[i].tail || offPanel[i] || !tails[i]) continue;
        const auto& from = out.bubbles[i];
        AOptional<size_t> into;
        for (size_t j : joinChain(p, i)) {
            if (j >= out.bubbles.size() || joinedThought(p, j) || out.bubbles[j].tail || !crosses(from.box, p.bubbles[i].kind, *from.tail, out.bubbles[j].box, p.bubbles[j].kind)) continue;
            if (!into || glm::distance(out.bubbles[j].box.center(), *tails[i]) < glm::distance(out.bubbles[*into].box.center(), *tails[i])) into = j;
        }
        if (!into) continue;
        // placed by hand, it still ends on the handle: only the balloon it leaves from changes
        out.bubbles[*into].tail = tailByHand(p.bubbles[i]) ? *tails[i] : tailStop(out.bubbles[*into].box, p.bubbles[*into].kind, *tails[i], out.faces, pageSize.x * MIN_TAIL, size);
        out.bubbles[i].tail.reset();
    }
    return out;
}

std::vector<PanelLayout> layoutPage(const Page& page, const Measure& measure, const ArtLookup& art, float pageWidth) {
    std::vector<PanelLayout> result;
    result.reserve(page.panels.size());
    for (const auto& p : page.panels) result.push_back(layoutPanel(p, measure, art, pageWidth));
    return result;
}

AString bubbleOrderError(const Page& page, const std::vector<PanelLayout>& layout) {
    for (size_t pi = 0; pi < layout.size() && pi < page.panels.size(); ++pi) {
        if (auto e = bubbleOrderError(page.panels[pi], layout[pi]); !e.empty()) {
            return "panel #" + AString::number(pi) + " " + e;
        }
    }
    return {};
}

AString bubbleOrderError(const Panel& panel, const PanelLayout& layout) {
    std::vector<Box> boxes;
    std::vector<size_t> index;   // box -> bubble
    for (size_t bi = 0; bi < layout.bubbles.size(); ++bi) {
        if (!layout.bubbles[bi].ordered) continue;
        boxes.push_back(layout.bubbles[bi].box);
        index.push_back(bi);
    }
    auto order = readingOrder(boxes);
    for (size_t k = 0; k < order.size(); ++k) {
        if (order[k] == k) continue;
        // the first box a reader takes too early, and the one it jumps over
        const auto& early = layout.bubbles[index[order[k]]];
        const auto& skipped = layout.bubbles[index[k]];
        AString seq;
        for (auto o : order) seq += (seq.empty() ? "" : ">") + AString::number(o + 1);
        return "(" + panel.bg + "): text boxes appear 1>2>…, a manga reader goes " + seq + ": «" +
               panel.bubbles[index[order[k]]].text + "» " + describe(early.box) + " is read before «" +
               panel.bubbles[index[k]].text + "» " + describe(skipped.box) + " (panel " +
               AString::number(int(layout.rect.size.x)) + "x" + AString::number(int(layout.rect.size.y)) +
               " px of a " + AString::number(int(REF_WIDTH)) + " px page)";
    }
    return {};
}

AString bubbleZoneError(const Panel& panel, const PanelLayout& layout) {
    const auto& bs = layout.bubbles;
    for (size_t j = 0; j < bs.size() && j < panel.bubbles.size(); ++j) {
        if (!bs[j].ordered) continue;
        for (size_t i = 0; i < j; ++i) {
            if (!bs[i].ordered || !inPassedZone(bs[i].box, bs[j].box, passedEdge(layout.rect.size.x, oneCloud(panel, i, j)))) continue;
            const bool right = bs[j].box.center().y >= bs[i].box.top();
            return "(" + panel.bg + "): «" + panel.bubbles[j].text + "» " + describe(bs[j].box) + " comes after «" +
                   panel.bubbles[i].text + "» " + describe(bs[i].box) + " but stands " + (right ? "right of" : "above") +
                   " it, where the eye has already been: put it left of and below every earlier box (panel " +
                   AString::number(int(layout.rect.size.x)) + "x" + AString::number(int(layout.rect.size.y)) + " px)";
        }
    }
    return {};
}

AString bubbleOverlapError(const Panel& panel, const PanelLayout& layout) {
    const auto& bs = layout.bubbles;
    for (size_t i = 0; i < bs.size() && i < panel.bubbles.size(); ++i) {
        if (!bs[i].ordered) continue;
        const auto& a = bs[i].box;
        if (!panel.bubbles[i].at && (a.pos.x < -0.5f || a.pos.y < -0.5f || a.pos.x + a.size.x > layout.rect.size.x + 0.5f ||
            a.pos.y + a.size.y > layout.rect.size.y + 0.5f)) {
            return "(" + panel.bg + "): text box «" + panel.bubbles[i].text + "» " + describe(a) +
                   " sticks out of its panel " + AString::number(int(layout.rect.size.x)) + "x" +
                   AString::number(int(layout.rect.size.y)) + " px";
        }
        for (size_t j = i + 1; j < bs.size() && j < panel.bubbles.size(); ++j) {
            if (!bs[j].ordered) continue;
            // the author put both by hand (or merged them into one cloud on purpose): their call
            if (panel.bubbles[i].at && panel.bubbles[j].at) continue;
            if (panel.bubbles[j].join && j == i + 1) continue;
            const auto& b = bs[j].box;
            // a few px of touching is fine, a visible overlap is not
            const float limit = glm::min(a.size.x * a.size.y, b.size.x * b.size.y) * 0.01f;
            if (overlap(a, b) > limit) {
                return "(" + panel.bg + "): text boxes lie on top of each other: «" + panel.bubbles[i].text + "» " +
                       describe(a) + " and «" + panel.bubbles[j].text + "» " + describe(b) + " (panel " +
                       AString::number(int(layout.rect.size.x)) + "x" + AString::number(int(layout.rect.size.y)) +
                       " px of a " + AString::number(int(REF_WIDTH)) + " px page)";
            }
        }
    }
    return {};
}

AString sfxCoverError(const Panel& panel, const PanelLayout& layout, const std::function<bool(const Bubble&)>& lettered) {
    const auto& bs = layout.bubbles;
    const size_t n = std::min(bs.size(), panel.bubbles.size());
    for (size_t i = 0; i < n; ++i) {
        if (panel.bubbles[i].kind != BubbleKind::SFX || !lettered(panel.bubbles[i])) continue;
        const auto& word = bs[i].box;
        // the band of the letters: the straight line (the box without the turn, BubbleText remeasure) turned about the
        // centre of the box; the leading above and below the letters is not ink
        const float straight = word.size.y - word.size.x * std::sin(SFX_TILT);
        const glm::vec2 centre = word.pos + word.size * 0.5f;
        const glm::vec2 along(std::cos(SFX_TILT), -std::sin(SFX_TILT)), across(std::sin(SFX_TILT), std::cos(SFX_TILT));
        const glm::vec2 half(word.size.x * 0.5f, straight * 0.4f);
        constexpr float STEP = 2.f;
        for (size_t j = 0; j < n; ++j) {
            if (j == i || panel.bubbles[j].kind == BubbleKind::SFX) continue;
            const auto& other = bs[j].box;
            const glm::vec2 oc = other.pos + other.size * 0.5f, oh = other.size * 0.5f;
            // a caption is its rectangle, a balloon the ellipse in its box
            const bool rect = panel.bubbles[j].kind == BubbleKind::NARRATION;
            float covered = 0.f;
            for (float a = -half.x; a <= half.x; a += STEP) {
                for (float c = -half.y; c <= half.y; c += STEP) {
                    const glm::vec2 d = (centre + along * a + across * c - oc) / oh;
                    const bool in = rect ? (std::abs(d.x) <= 1.f && std::abs(d.y) <= 1.f) : glm::dot(d, d) <= 1.f;
                    if (in) covered += STEP * STEP;
                }
            }
            // a few px is the stroke touching the outline, a letter's foot is a few hundred
            if (covered > straight * straight * 0.05f) {
                return "(" + panel.bg + "): «" + panel.bubbles[j].text + "» " + describe(other) + " covers " +
                       AString::number(int(covered)) + " px² of the letters of the sound «" + panel.bubbles[i].text +
                       "» " + describe(word) + " (turned by " + AString::number(SFX_TILT) + " rad)";
            }
        }
    }
    return {};
}

}   // namespace kn::layout
