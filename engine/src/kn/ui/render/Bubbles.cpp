#include <AUI/Logging/ALogger.h>
#include "kn/ui/GameView.h"
#include "Draw.h"
#include "kn/layout/BubblePlacer.h"

#include <AUI/Render/RenderHints.h>

#include <cmath>
#include <numbers>
#include <functional>
#include <limits>
#include <map>

using namespace kn::draw;

namespace {

/// Distance from the center of an ellipse to its edge along a unit direction.
float radiusAlong(glm::vec2 rad, glm::vec2 dir) { return 1.f / glm::length(dir / rad); }

/// Geometry of a balloon (around its center, px): the body (ellipse, cloud, burst) with the tail and, for a thought,
/// the trail of small circles apart.
struct Body {
    SdShape body, trail;
};

Body bodyOf(const kn::Bubble& b, float fontSize, glm::vec2 half, AOptional<glm::vec2> tailTo) {
    constexpr float PI = std::numbers::pi_v<float>;
    Body out;
    auto& [body, trail] = out;
    switch (b.kind) {
        case kn::BubbleKind::THOUGHT: {
            glm::vec2 rad = half * kn::layout::balloonOval(b.kind).scale;
            // bumpy cloud edge: a thought reads as a thought even with no trail (thinker not in the panel).
            // The bumps end at the ellipse, the core is smaller so the dips between them show
            float bump = fontSize * 0.55f;
            body.parts.push_back(SdEllipse { {}, rad - bump * 0.6f });
            float perimeter = PI * (3.f * (rad.x + rad.y) - std::sqrt((3.f * rad.x + rad.y) * (rad.x + 3.f * rad.y)));
            int n = glm::max(8, int(perimeter / (bump * 1.7f)));
            for (int i = 0; i < n; ++i) {
                float a = float(i) / float(n) * 2.f * PI;
                glm::vec2 at = glm::vec2(std::cos(a), std::sin(a)) * (rad - bump);
                body.parts.push_back(SdEllipse { at, glm::vec2(bump) });
            }
            // trail of small circles towards the thinker; none when he isn't in the panel, or it points at a random
            // object in the art and reads as that object thinking. Its end is the frame or, for a thinker in it, the edge
            // of his face (kn::layout::tailStop, kn::layout::tailShape)
            if (tailTo) {
                const auto shape = kn::layout::tailShape(b.kind, half, *tailTo, fontSize, kn::layout::tailsOffPanel(b));
                for (const auto& c : shape.trail) trail.parts.push_back(SdEllipse { shape.dir * c.at, glm::vec2(c.radius) });
            }
            break;
        }
        case kn::BubbleKind::SHOUT: {
            glm::vec2 rad = half * kn::layout::balloonOval(b.kind).scale;
            body.parts.push_back(SdEllipse { {}, rad });
            size_t seed = std::hash<AString> {}(b.text);
            const int spikes = 18;
            for (int i = 0; i < spikes; ++i) {
                float a0 = (float(i) - 0.5f) / spikes * 2.f * PI;
                float a1 = (float(i) + 0.5f) / spikes * 2.f * PI;
                float am = float(i) / spikes * 2.f * PI;
                float len = 1.25f + rnd(seed, i) * 0.25f;
                body.parts.push_back(SdTriangle { glm::vec2(std::cos(a0), std::sin(a0)) * rad * 0.9f,
                                                  glm::vec2(std::cos(a1), std::sin(a1)) * rad * 0.9f,
                                                  glm::vec2(std::cos(am), std::sin(am)) * rad * len });
            }
            // one long spike to the speaker: without it a shout on her panel read as hers (reader i1, both)
            if (tailTo) {
                const auto shape = kn::layout::tailShape(b.kind, half, *tailTo, fontSize, kn::layout::tailsOffPanel(b));
                const glm::vec2 perp(-shape.dir.y, shape.dir.x), base = shape.dir * shape.base;
                const float bw = fontSize * 0.6f;
                body.parts.push_back(SdTriangle { base + perp * bw, base - perp * bw, shape.dir * shape.tip });
            }
            break;
        }
        default: {   // speech, whisper
            glm::vec2 rad = half * kn::layout::balloonOval(b.kind).scale;
            body.parts.push_back(SdEllipse { {}, rad });
            if (tailTo) {
                // its end: the face edge (kn::layout::tailStop) or, from off the frame, the panel edge (kn::layout::tailShape)
                const auto shape = kn::layout::tailShape(b.kind, half, *tailTo, fontSize, kn::layout::tailsOffPanel(b));
                const glm::vec2 perp(-shape.dir.y, shape.dir.x), base = shape.dir * shape.base;
                const float bw = fontSize * 0.45f;
                body.parts.push_back(SdTriangle { base + perp * bw, base - perp * bw, shape.dir * shape.tip });
            }
            break;
        }
    }
    return out;
}

/// A balloon merged into this one: its silhouette is added to ours.
struct Merged {
    const kn::Bubble* bubble;
    glm::vec2 half;
    glm::vec2 offset;              // its center relative to ours, px
    AOptional<glm::vec2> tailTo;   // relative to its own center
};

/// The bumps of two clouds meeting tip to tip leave small pockets between them: each got an ink ring and no fill,
/// specks in the seam of one cloud (letterer, two passes in a row). A core across the seam fills them; only around
/// the seam itself and only for clouds that (nearly) touch: a core between far clouds is a trunk, not a cloud.
AOptional<SdEllipse> seamCore(float fontSize, glm::vec2 half, glm::vec2 otherHalf, glm::vec2 offset) {
    const glm::vec2 dir = glm::normalize(offset);
    const float tip = radiusAlong(half * 1.08f, dir), otherTip = radiusAlong(otherHalf * 1.08f, dir);
    const float gap = glm::length(offset) - tip - otherTip;
    if (gap > fontSize) return std::nullopt;   // apart: a chain of separate clouds, nothing to fill
    const bool vertical = std::abs(offset.y) > std::abs(offset.x);
    const glm::vec2 across = vertical ? glm::vec2(1, 0) : glm::vec2(0, 1);
    const glm::vec2 along = vertical ? glm::vec2(0, 1) : glm::vec2(1, 0);
    const float thick = 0.5f * glm::min(radiusAlong(half, across), radiusAlong(otherHalf, across));
    const float reach = glm::max(gap, 0.f) * 0.5f + fontSize * 0.8f;
    return SdEllipse { dir * (tip + glm::max(gap, 0.f) * 0.5f), across * thick + along * reach };
}

/// Silhouette of a balloon (around the center, in px) and its paint, rasterized with antialiased edges. `merged`
/// balloons become part of the silhouette: one outline around the union and the fill covers the seams between them,
/// so two clouds that touch read as one.
ShapeTexture balloon(const kn::Bubble& b, float fontSize, IRenderer& render, glm::vec2 half, float stroke,
                     AOptional<glm::vec2> tailTo, const std::vector<Merged>& merged = {}) {
    Body mine = bodyOf(b, fontSize, half, tailTo);
    for (const auto& m : merged) {
        Body other = bodyOf(*m.bubble, fontSize, m.half, m.tailTo);
        for (auto part : other.body.parts) {
            if (auto* e = std::get_if<SdEllipse>(&part)) e->center += m.offset;
            if (auto* t = std::get_if<SdTriangle>(&part)) {
                t->a += m.offset;
                t->b += m.offset;
                t->c += m.offset;
            }
            mine.body.parts.push_back(part);
        }
        if (b.kind == kn::BubbleKind::THOUGHT && m.bubble->kind == kn::BubbleKind::THOUGHT) {
            if (auto core = seamCore(fontSize, half, m.half, m.offset)) mine.body.parts.push_back(*core);
        }
    }
    auto& [body, trail] = mine;
    std::vector<SdLayer> layers;
    if (b.kind == kn::BubbleKind::WHISPER && merged.empty()) {
        layers = { { .shape = &body, .color = AColor::WHITE },
                   { .shape = &body, .color = INK, .ring = stroke * 1.3f, .dash = stroke * 4.f, .gap = stroke * 2.5f } };   // dashes a few strokes long, square to the edge (Shape.cpp, Contour)
    } else {
        layers = { { .shape = &body, .color = INK, .grow = stroke }, { .shape = &body, .color = AColor::WHITE } };
    }
    if (!trail.parts.empty()) {
        layers.push_back({ .shape = &trail, .color = INK, .grow = stroke });
        layers.push_back({ .shape = &trail, .color = AColor::WHITE });
    }
    return rasterize(render, layers);
}

}   // namespace


kn::layout::ArtLookup GameView::artLookup() const {
    return [this](const AString& key) -> AOptional<kn::layout::ArtView> {
        const auto* e = mImages.peek(key);
        if (!e) return std::nullopt;
        return kn::layout::ArtView { .size = glm::vec2(e->size), .layout = &e->layout };
    };
}

/**
 * Where the bubbles are comes from the reference layout (kn::layout::layoutPage: a page of REF_WIDTH px, fonts at
 * their reference size), so it never depends on the window size, the landscape zoom or on which panel is the newest:
 * a page looks the same on the first play, after loading and on another screen. Here the reference boxes are scaled to
 * the panel on screen and the text is set in the screen fonts with the same line breaks.
 */
void GameView::ensureReference(PageState& state) const {
    size_t content = state.page.panels.size();
    for (const auto& p : state.page.panels) content = content * 31 + p.bubbles.size();
    if (state.referenceFor != content) {
        state.referenceFor = content;
        state.reference = kn::layout::layoutPage(
            state.page,
            [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
                return kn::layout::measureBubble(b, mReferenceFonts, panelWidth, pageWidth).size;
            },
            artLookup());
    }
}

void GameView::ensureLayout(PageState& state, IRenderer& render, const Rect& page) {
    if (state.layoutForSize != page.size) {
        state.layouts.clear();
        state.layoutForSize = page.size;
    }
    ensureReference(state);
    for (size_t pi = 0; pi < state.page.panels.size() && pi < state.reference.size(); ++pi) {
        const auto& p = state.page.panels[pi];
        const auto& ref = state.reference[pi];
        auto r = panelRect(page, p);
        const glm::vec2 k = r.size / glm::max(ref.rect.size, glm::vec2(1));
        for (size_t bi = 0; bi < p.bubbles.size() && bi < ref.bubbles.size(); ++bi) {
            const auto& b = p.bubbles[bi];
            const auto& rb = ref.bubbles[bi];
            auto& l = state.layouts[{ pi, bi }];
            if (!l.font) {
                // the same line breaks as in the reference, set in the screen font
                auto lines = kn::layout::measureBubble(b, mReferenceFonts, ref.rect.size.x, kn::layout::REF_WIDTH).lines;
                const auto& fs = mBubbleFonts.of(b.kind);
                auto text = kn::layout::remeasure(b, lines, fs);
                if (b.width && b.kind != kn::BubbleKind::SFX) text.size.x = glm::max(text.size.x, *b.width * r.size.x);
                l.font = fs;
                l.lineHeight = text.lineHeight;
                l.lineWidths = text.widths;
                l.size = glm::min(text.size, glm::vec2(r.size.x * 0.98f, text.size.y));
                l.lines.clear();
                for (const auto& line : text.lines) l.lines.push_back(render.prerenderString({ 0, 0 }, line, fs));
            }
            // the center from the reference (a relayout may have moved it), kept inside the panel
            glm::vec2 pos = rb.box.center() * k - l.size * 0.5f;
            // a box placed by hand stays where the author put it, even half over the edge of the page
            l.pos = b.at ? pos : glm::clamp(pos, glm::vec2(0), glm::max(glm::vec2(0), r.size - l.size));
            AOptional<glm::vec2> tail;
            if (rb.tail) tail = *rb.tail * k;
            // compared with the tail the outline was made for, not with the previous frame: a drag that skipped
            // the rebuilds must still end with the outline that points where the tail is
            const bool sameTail = bool(tail) == bool(l.drawnTail) && (!tail || *tail == *l.drawnTail);
            // the balloon outline depends on the tail. While a box is dragged the old outline is drawn at the new
            // place (rebuilding it on every pointer event is what lags); it is made again when the pointer is released.
            // The end of the tail is the exception: the outline is what the author looks at, a few rebuilds a second
            const bool dragging = mEdit.drag != EditState::Drag::NONE;
            const bool followsTail = mEdit.drag == EditState::Drag::TAIL && int(pi) == mEdit.panel && int(bi) == mEdit.bubble &&
                                     Clock::now() - l.shapeBuilt >= std::chrono::milliseconds(60);
            if ((l.pos != l.drawnAt || !sameTail) && (!(dragging && l.shape.texture) || (followsTail && !sameTail))) {
                l.shape = {};
                l.drawnAt = l.pos;
            }
            l.tail = tail;
        }
    }
}

AOptional<AString> GameView::onomatopoeiaKey(const kn::Bubble& b) {
    if (b.kind != kn::BubbleKind::SFX) return std::nullopt;
    /// A lettering picture `onomatopoeia/<file>_<variant>`, and the variants that may be picked.
    struct Lettering {
        std::string file;
        AVector<int> variants = { 1, 2 };
    };
    static const Lettering SHSHSH { .file = "shshsh", .variants = { 2 } };   // _1 has «» and «!» drawn in the art
    static const std::map<std::string, Lettering> WORDS = {
        { "бам", { "bam" } },     { "бум", { "bum" } },       { "бах", { "bah" } },    { "хлоп", { "hlop" } },
        { "тык", { "tyk" } },     { "щёлк", { "schelk" } },   { "щелк", { "schelk" } }, { "тр-р-р-р", { "trrrr" } },
        { "шшшшш", SHSHSH },      { "шшшшшш", SHSHSH },       { "бззз", { "bzzz" } },  { "бзз", { "bzzz" } },
        { "тинь", { "tin" } },    { "вжжж", { "vzhzh" } },    { "вжж", { "vzhzh" } },
        // English (kn::tr has run by now): the same lettering drawn in Latin letters, `en_` files
        { "bam", { "en_bam" } },  { "bzzz", { "en_bzzz" } },  { "click", { "en_click" } }, { "rrrrt", { "en_rrrrt" } },
        { "tap", { "en_tap" } },  { "slam", { "en_slam" } },  { "smack", { "en_smack" } }, { "shhhhhh", { "en_shhhhhh" } },
    };
    std::string word;
    for (char32_t c : b.text.toUtf32()) {   // code points: AString walks UTF-8 bytes, so no Cyrillic word ever matched
        c = (c >= U'А' && c <= U'Я') || (c >= U'A' && c <= U'Z') ? c + 32 : c == U'Ё' ? U'ё' : c;
        if (c == U'!' || c == U'.' || c == U'«' || c == U'»') continue;
        word += AString(std::u32string(1, c)).toStdString();
    }
    auto it = WORDS.find(word);
    if (it == WORDS.end()) return std::nullopt;
    // one of the lettering variants, fixed for this place in the script
    const auto& [file, variants] = it->second;
    const int variant = variants[std::hash<std::string> {}(word + b.origin.toStdString()) % variants.size()];
    return kn::ImageCache::multiplyKey("onomatopoeia/" + AString(file) + "_" + AString::number(variant));
}

bool GameView::drawOnomatopoeia(const kn::Bubble& b, const BubbleLayout& l, IRenderer& render, glm::vec2 panelSize) {
    auto key = onomatopoeiaKey(b);
    if (!key) return false;
    auto* img = mImages.get(*key, render);
    if (!img) return false;
    // as wide as the word's box allows, but inside the panel around the box centre (a little over its border is the
    // style): a long word at the edge («шшшшшш», the English «BZZZ») was cut by the page on both sides
    const float centre = l.pos.x + l.size.x * 0.5f;
    const float room = 2.1f * glm::min(centre, panelSize.x - centre);
    const float width = glm::clamp(room, l.size.x * 1.2f, l.size.x * 2.1f);
    glm::vec2 size(width, width * float(img->size.y) / float(img->size.x));
    // and not much taller than the word's box: a tall picture of a short word (the English «BZZZ» for the plain-text
    // «вжжж») came out three boxes tall and covered the phone it buzzes on
    // (the box is as tall as the turned word, kn::layout::SFX_TILT; the picture is not turned: its straight height)
    const float maxHeight = (l.size.y - l.size.x * std::sin(kn::layout::SFX_TILT)) * 2.4f;
    if (size.y > maxHeight) size *= maxHeight / size.y;
    // black ink with the alpha of the lettering (ImageCache "multiply"), drawn normally: Blending::INVERSE_SRC is
    // `src * (1 - src)` in the GL renderer, which turned the white paper of the picture into a black box
    // a white rim under the ink first: black lettering over dark art was unreadable (w23 e); the plain-text sounds have
    // their white stroke in drawText
    if (auto* halo = mImages.get(kn::ImageCache::haloKey(*key), render)) {
        render.rectangle(ATexturedBrush { .texture = halo->texture, .imageRendering = ImageRendering::SMOOTH }, -size * 0.5f,
                         size);
    }
    render.rectangle(ATexturedBrush { .texture = img->texture, .imageRendering = ImageRendering::SMOOTH }, -size * 0.5f,
                     size);
    return true;
}

void GameView::drawBubble(const kn::Panel& p, const kn::Bubble& b, BubbleLayout& l, IRenderer& render,
                          const Rect& r, float appear, std::span<const JoinedBalloon> joined) {
    if (appear <= 0.f) return;
    RenderHints::PushState s(render);
    glm::vec2 center = r.pos + l.pos + l.size * 0.5f;
    // pop-in from above: drop down a few px and scale up
    float k = easeOutBack(appear);
    float drop = (1.f - easeOutCubic(appear)) * -l.size.y * 0.25f;
    render.translate(center + glm::vec2(0, drop));
    render.setTransform(glm::scale(glm::mat4(1.f), glm::vec3(0.6f + 0.4f * k, 0.6f + 0.4f * k, 1.f)));
    render.setColor(AColor(1, 1, 1, glm::clamp(appear * 2.f, 0.f, 1.f)));
    glm::vec2 half = l.size * 0.5f;
    const float stroke = glm::max(1.5f, float(l.font->size) * 0.09f);

    // the lines of a text box centered on the current origin (the box center)
    auto drawText = [&render](const kn::Bubble& tb, const auto& tl) {
    const glm::vec2 half = tl.size * 0.5f;
    float totalH = tl.lineHeight * float(tl.lines.size());
    float y = -totalH * 0.5f;
    for (size_t i = 0; i < tl.lines.size(); ++i) {
        RenderHints::PushMatrix m(render);
        float x = tb.kind == kn::BubbleKind::NARRATION ? -half.x + tl.font->size * 0.6f : -tl.lineWidths[i] * 0.5f;
        float baseline = y + tl.lineHeight * float(i) + float(tl.font->getAscenderHeight());
        if (tb.kind == kn::BubbleKind::SFX) {
            // outlined SFX: white stroke behind black letters, slight tilt
            render.setTransform(glm::rotate(glm::mat4(1.f), -kn::layout::SFX_TILT, glm::vec3(0, 0, 1)));
            for (glm::vec2 o : { glm::vec2(-3, 0), glm::vec2(3, 0), glm::vec2(0, -3), glm::vec2(0, 3) }) {
                RenderHints::PushState s2(render);
                render.translate(glm::vec2(x, baseline) + o);
                render.setColor(AColor::WHITE);
                tl.lines[i]->draw();
            }
        }
        render.translate({ x, baseline });
        render.setColor(INK);
        tl.lines[i]->draw();
    }
    };

    // tail target: the speaker's head found by ensureLayout (art hints or a layer marked with as=<speaker>)
    AOptional<glm::vec2> tailTo;
    if (l.tail) tailTo = r.pos + *l.tail - center;

    // merged into the earlier balloons of its join chain: one outline around them all (narration and SFX are not
    // clouds: no merge, and they end the chain)
    auto isCloud = [](const kn::Bubble& c) {
        return c.kind != kn::BubbleKind::NARRATION && c.kind != kn::BubbleKind::SFX;
    };
    std::vector<Merged> merged;
    AVector<glm::vec2> mergedAt;
    if (isCloud(b)) {
        for (const auto& [jb, jl] : joined) {
            if (!jl.font || !isCloud(jb)) break;
            const glm::vec2 jCenter = jl.pos + jl.size * 0.5f;
            AOptional<glm::vec2> jTail;
            if (jl.tail) jTail = *jl.tail - jCenter;
            merged.push_back({ &jb, jl.size * 0.5f, jCenter - (l.pos + l.size * 0.5f), jTail });
            mergedAt.push_back(merged.back().offset);
        }
    }

    if (b.kind == kn::BubbleKind::NARRATION) {
        render.rectangle(ASolidBrush { AColor(1, 1, 1) }, -half, l.size);
        strokeRect(render, ASolidBrush { INK }, -half, l.size, stroke);
    } else if (b.kind != kn::BubbleKind::SFX) {
        // a box being resized keeps its old outline for a moment: a few rebuilds a second are enough to follow it
        const bool resizing = mEdit.drag != EditState::Drag::NONE && l.shape.texture &&
                              Clock::now() - l.shapeBuilt < std::chrono::milliseconds(120);
        if (!l.shape.texture || l.drawnJoin != mergedAt ||
            (l.drawnSize != l.size && !resizing)) {
            l.drawnSize = l.size;
            l.shapeBuilt = Clock::now();
            l.shape = balloon(b, float(l.font->size), render, half, stroke, tailTo, merged);
            l.drawnTail = l.tail;
            l.drawnJoin = std::move(mergedAt);
        }
        drawShape(render, l.shape);
    }

    if (b.kind == kn::BubbleKind::SFX && drawOnomatopoeia(b, l, render, r.size)) return;
    drawText(b, l);
    // the union fill went over the earlier balloons' text: set it again
    for (size_t i = 0; i < merged.size(); ++i) {
        RenderHints::PushState s2(render);
        render.translate(merged[i].offset);
        drawText(*merged[i].bubble, joined[i].layout);
    }
}
// Kuni was here 😸
