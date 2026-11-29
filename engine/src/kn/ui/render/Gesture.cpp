// kn::interact on screen: the gesture is made right on the art of its panel (docs/STORY_API.md «Жесты на панели»).
// Everything is kept in fractions of the image, so a resize or the landscape camera never moves what was wiped.
#include "kn/ui/GameView.h"
#include "Draw.h"

#include <AUI/Thread/AThread.h>

#include <cmath>
#include <numbers>
#include <random>

using namespace std::chrono_literals;
using namespace kn::draw;

namespace {

constexpr auto FEEDBACK = 450ms;
// the gesture is made: its ripple / the fog fading, then the story goes on
constexpr auto MISS = 500ms;                // gesture::Find: the ripple of a tap past the thing
constexpr auto TAP_FRAME = 220ms;           // gesture::Tap: each of its frames after the tap
constexpr float TWO_PI = 2.f * std::numbers::pi_v<float>;
constexpr int FOG_COLUMNS = 40;             // the grid of the fog across its zone
constexpr float FOG_EDGE = 0.12f;           // of the zone: the fog thins out to its border
constexpr float WIPE_RADIUS = 0.06f;        // of the image height: the finger on the steam
constexpr size_t TRAIL = 28;                // points of the finger drawn behind it
const AColor FOG_COLOR { 0.86f, 0.84f, 0.8f };   // milky, a little warm: the candles are in the steam
constexpr float FOCUS_MAX_ZOOM = 2.5f;     // portrait: a tiny panel is not blown up to mush
constexpr float FOCUS_ROOM = 2.4f;         // the camera shows the gesture's zone this many times its size
constexpr float FOG_ALPHA = 0.97f;   // thick: what is behind the steam is found by wiping, not seen through it

float smoothstep(float a, float b, float x) {
    const float t = glm::clamp((x - a) / (b - a), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

/// How thick the steam is at `uv` of its zone without anything wiped: thinner to the border.
float fogBase(glm::vec2 uv) {
    const float edge = glm::min(glm::min(uv.x, 1.f - uv.x), glm::min(uv.y, 1.f - uv.y));
    return smoothstep(0.f, FOG_EDGE, edge);
}

/// The steam is not even: slow waves of thicker and thinner, a little thicker at the bottom where it settles.
float fogDensity(glm::vec2 uv) {
    const float waves = std::sin(uv.x * 7.1f + uv.y * 3.3f) * std::sin(uv.y * 9.7f - uv.x * 2.1f + 1.3f);
    return glm::clamp(0.9f + 0.06f * waves + 0.06f * uv.y, 0.f, 1.f);
}

/// How long the feedback plays once the gesture is made: a Tap's frames play out whole.
std::chrono::steady_clock::duration feedbackOf(const kn::Gesture& g) {
    if (const auto* tap = std::get_if<kn::gesture::Tap>(&g)) return std::max<std::chrono::steady_clock::duration>(FEEDBACK, TAP_FRAME * tap->frames.size());
    return FEEDBACK;
}

glm::vec2 center(const kn::Rect& z) { return { z.x + z.w * 0.5f, z.y + z.h * 0.5f }; }

/// The gesture's Overdo, if it has one (Stir, Rub, Tap).
const AOptional<kn::gesture::Overdo>& overdoOf(const kn::Gesture& g) {
    static const AOptional<kn::gesture::Overdo> NONE;
    return kn::match(
        g, [](const kn::gesture::Tap& t) -> const AOptional<kn::gesture::Overdo>& { return t.overdo; },
        [](const kn::gesture::Stir& s) -> const AOptional<kn::gesture::Overdo>& { return s.overdo; },
        [](const kn::gesture::Rub& r) -> const AOptional<kn::gesture::Overdo>& { return r.overdo; },
        [](const auto&) -> const AOptional<kn::gesture::Overdo>& { return NONE; });
}

/// On the thing of the zone: a finger is fat, a little round it counts.
bool onZone(const kn::Rect& z, glm::vec2 at) {
    return glm::all(glm::lessThanEqual(glm::abs(at - center(z)), glm::vec2(z.w, z.h) * 0.5f * 1.3f));
}

/// The frame of a gesture that goes by how much is done (Rub, Drag, Hold): frames[k] from (k + 1) / (n + 1) on.
AOptional<AString> frameByProgress(const std::vector<kn::Ref<kn::Image>>& frames, float progress) {
    if (frames.empty()) return std::nullopt;
    const int k = int(progress * (float(frames.size()) + 1.f)) - 1;
    if (k < 0) return std::nullopt;
    return AString(frames[glm::min(size_t(k), frames.size() - 1)]->id);
}

/// A ring (two strokes: dark under light, seen on any art).
void ring(IRenderer& render, glm::vec2 c, glm::vec2 r, float width, float alpha) {
    const auto pts = ellipse(c, r, 64);
    std::vector<std::pair<glm::vec2, glm::vec2>> segs;
    for (size_t i = 0; i < pts.size(); ++i) segs.emplace_back(pts[i], pts[(i + 1) % pts.size()]);
    render.lines(ASolidBrush { AColor(0, 0, 0, 0.45f * alpha) }, segs, ABorderStyle::Solid {},
                 AMetric(width * 2.2f, AMetric::T_PX));
    render.lines(ASolidBrush { AColor(1, 1, 1, 0.9f * alpha) }, segs, ABorderStyle::Solid {},
                 AMetric(width, AMetric::T_PX));
}

const AColor HINT { 1.f, 1.f, 1.f };          // the hint is neutral: white over a dark rim, seen on any art
const AColor HINT_TRACK { 0.62f, 0.62f, 0.64f };   // the part of the Stir's ring not gone round yet

AColor withAlpha(const AColor& c, float alpha) { return AColor(c.r, c.g, c.b, alpha); }

/// A smooth round dot (fillEllipse is scanlines: steps once the page is zoomed in).
void disc(IRenderer& render, const AColor& color, glm::vec2 c, float r) {
    render.roundedRectangle(ASolidBrush { color }, c - r, glm::vec2(r * 2.f), r);
}

/// The hint's ring from the top clockwise, `part` of it, in `color` over a dark rim. A chain of dots: a line keeps its
/// px width under the page's zoom and fillQuad is scanlines, both thin or stepped on a zoomed-in panel.
void hintRing(IRenderer& render, glm::vec2 c, float r, float width, float part, const AColor& color, float alpha) {
    if (alpha <= 0.01f || part <= 0) return;
    const float end = TWO_PI * glm::min(part, 1.f);
    const int n = glm::max(2, int(end * r / (width * 0.35f)));
    auto chain = [&](float radius, const AColor& col) {
        for (int i = 0; i <= n; ++i) {
            const float a = -std::numbers::pi_v<float> * 0.5f + float(i) / float(n) * end;
            disc(render, col, c + glm::vec2(std::cos(a), std::sin(a)) * r, radius);
        }
    };
    chain(width * 0.5f + glm::max(1.5f, width * 0.3f), AColor(0.08f, 0.08f, 0.1f, 0.85f * alpha));
    chain(width * 0.5f, withAlpha(color, alpha));
}

/// The computer mouse of the hint, `h` tall at `c`; `press` lights its left button.
void mouseIcon(IRenderer& render, glm::vec2 c, float h, float press, float alpha) {
    const glm::vec2 size(h * 0.64f, h);
    const glm::vec2 pos = c - size * 0.5f;
    const float rim = glm::max(1.5f, h / 16.f);
    // white outline, dark body (the reference: a dark mouse in a white rim)
    render.roundedRectangle(ASolidBrush { AColor(1, 1, 1, 0.95f * alpha) }, pos - rim * 2.f, size + rim * 4.f, size.x * 0.5f + rim * 2.f);
    render.roundedRectangle(ASolidBrush { AColor(0.16f, 0.16f, 0.18f, alpha) }, pos, size, size.x * 0.5f);
    const float split = size.y * 0.42f, gap = rim;
    const float grey = glm::mix(0.55f, 1.f, press);
    const AColor lit(grey, grey, grey, alpha);
    render.roundedRectangle(ASolidBrush { lit }, pos + gap * 1.5f, glm::vec2(size.x * 0.5f - gap * 2.f, split - gap * 2.f), size.x * 0.28f);
    render.roundedRectangle(ASolidBrush { AColor(0.45f, 0.45f, 0.48f, alpha) },
                            glm::vec2(c.x - size.x * 0.07f, pos.y + split * 0.22f), glm::vec2(size.x * 0.14f, split * 0.5f), size.x * 0.07f);
}

/// The hand of the hint (a finger device), `h` tall at `c`: 👆, the index finger up at the left of the palm, the other
/// three curled on its top, the thumb across. All the rims first, then all the skin: one outline round the whole hand.
void handIcon(IRenderer& render, glm::vec2 c, float h, float press, float alpha) {
    struct Part {
        glm::vec2 pos, size;
        float radius;
    };
    const float f = h * 0.16f, len = h * (0.56f - 0.08f * press);
    std::vector<Part> parts;
    for (int i = 0; i < 3; ++i) {
        parts.push_back({ { c.x - h * 0.06f + float(i) * f * 0.98f, c.y - h * 0.13f }, { f, h * 0.2f }, f * 0.5f });
    }
    parts.push_back({ { c.x - h * 0.36f, c.y + h * 0.02f }, { h * 0.26f, f }, f * 0.5f });            // the thumb
    parts.push_back({ { c.x - h * 0.24f, c.y - h * 0.06f }, { h * 0.48f, h * 0.5f }, h * 0.15f });   // the palm
    parts.push_back({ { c.x - h * 0.24f, c.y - len + h * 0.02f }, { f, len }, f * 0.5f });            // the index finger
    const float rim = glm::max(1.5f, h / 16.f);
    for (const auto& p : parts) {
        render.roundedRectangle(ASolidBrush { AColor(0.08f, 0.08f, 0.1f, 0.9f * alpha) }, p.pos - rim, p.size + rim * 2.f,
                                p.radius + rim);
    }
    for (const auto& p : parts) render.roundedRectangle(ASolidBrush { AColor(1.f, 0.93f, 0.86f, alpha) }, p.pos, p.size, p.radius);
    // the curled fingers and the index finger are told apart by a crease, not lost in one white blob
    for (int i = 0; i < 3; ++i) {
        render.rectangle(ASolidBrush { AColor(0.08f, 0.08f, 0.1f, 0.5f * alpha) },
                         { c.x - h * 0.06f + float(i) * f * 0.98f - rim * 0.5f, c.y - h * 0.13f }, { rim, h * 0.14f });
    }
}

}   // namespace

void GameView::device(IRenderer& render, glm::vec2 c, float h, float press, float alpha) const {
    if (alpha <= 0.01f) return;
    if (mLastTouch) handIcon(render, c, h, press, alpha);
    else mouseIcon(render, c, h, press, alpha);
}

void GameView::setInteraction(AOptional<kn::Interaction> interaction, std::function<void()> onDone) {
    mFocus = { .from = interactFocus(), .to = interaction ? 1.f : 0.f, .start = Clock::now(),
               .panel = interaction ? interaction->panel : mFocus.panel, .zone = mFocus.zone };
    if (interaction && interaction->panel < mCurrent.page.panels.size()) {
        const auto& fog = mCurrent.page.panels[interaction->panel].fog;
        mFocus.zone = kn::match(
            interaction->gesture, [](const kn::gesture::Tap& t) { return t.zone; },
            [](const kn::gesture::Find&) { return kn::Rect { 0, 0, 1, 1 }; },   // the camera must not show where it is
            [](const kn::gesture::Stir& s) { return s.zone; }, [](const kn::gesture::Rub& r) { return r.zone; },
            [](const kn::gesture::Hold& h) { return h.zone; },
            [](const kn::gesture::Drag& d) {   // the whole way, not only where it starts
                const float x0 = glm::min(d.zone.x, d.zone.x + d.along.x), y0 = glm::min(d.zone.y, d.zone.y + d.along.y);
                return kn::Rect { x0, y0, d.zone.w + std::abs(d.along.x), d.zone.h + std::abs(d.along.y) };
            },
            [&](const kn::gesture::Wipe&) { return fog ? fog->zone : kn::Rect { 0, 0, 1, 1 }; });
    }
    if (!interaction) {
        mInteract.reset();
        redraw();
        return;
    }
    // the frames come with the gesture, not with the page: asked for now, so the first move has them
    std::set<AString> keys;
    const auto tone = interaction->panel < mCurrent.page.panels.size() ? mCurrent.page.panels[interaction->panel].tone
                                                                       : kn::Tone::NONE;
    auto ask = [&](const std::vector<kn::Ref<kn::Image>>& frames) {
        for (const auto& f : frames) keys.insert(kn::ImageCache::key(AString(f->id), tone));
    };
    kn::match(
        interaction->gesture, [&](const kn::gesture::Tap& t) { ask(t.frames); }, [](const kn::gesture::Find&) {},
        [&](const kn::gesture::Stir& s) { ask(s.frames); }, [&](const kn::gesture::Rub& r) { ask(r.frames); },
        [&](const kn::gesture::Drag& d) { ask(d.frames); }, [&](const kn::gesture::Hold& h) { ask(h.frames); },
        [](const kn::gesture::Wipe&) {});
    if (!keys.empty()) mImages.request(keys);
    mInteract = InteractState { .what = std::move(*interaction), .onDone = std::move(onDone), .start = Clock::now() };
    redraw();
}

void GameView::completeInteraction() {
    if (!mInteract || mInteract->doneAt) return;
    if (auto* tap = std::get_if<kn::gesture::Tap>(&mInteract->what.gesture)) mInteract->tapAt = center(tap->zone);
    if (auto* find = std::get_if<kn::gesture::Find>(&mInteract->what.gesture)) mInteract->tapAt = center(find->zone);
    mInteract->doneAt = Clock::now();
    redraw();
}

AOptional<GameView::InteractGeom> GameView::interactGeom() const {
    if (!mInteract || mInteract->what.panel >= mCurrent.page.panels.size()) return std::nullopt;
    const auto& p = mCurrent.page.panels[mInteract->what.panel];
    const auto art = artLookup()(kn::ImageCache::key(p.bg, p.tone));
    if (!art) return std::nullopt;
    // the page is laid out at layoutWidth() and drawn scaled to pageRect() (drawPageOnScreen)
    const auto page = pageRect();
    const float lw = layoutWidth(mCurrent);
    const glm::vec2 layout = glm::floor(glm::vec2(lw, lw * kn::layout::PAGE_ASPECT));
    const float k = page.size.x / layout.x;
    const auto r = panelRect({ { 0, 0 }, layout }, p);
    const Rect view { page.pos + r.pos * k, r.size * k };
    return InteractGeom { .panel = view, .fit = kn::layout::coverFit(view.pos, view.size, art->size, p.focus, p.zoom) };
}

AOptional<glm::vec2> GameView::interactPoint(glm::vec2 viewPos) const {
    const auto g = interactGeom();
    if (!g) return std::nullopt;
    if (glm::any(glm::lessThan(viewPos, g->panel.pos)) || glm::any(glm::greaterThan(viewPos, g->panel.pos + g->panel.size))) {
        return std::nullopt;   // off the panel: the finger is somewhere else
    }
    return (viewPos - g->fit.pos) / g->fit.size;
}

void GameView::interactPress(glm::vec2 viewPos) {
    auto& s = *mInteract;
    if (s.handedOver) return;
    const auto at = interactPoint(viewPos);
    if (!at) return;
    if (s.doneAt) {
        tapAgain(*at);   // a Tap with an Overdo: its frames start over
        return;
    }
    s.down = true;
    s.trail = { *at };
    s.angle.reset();
    if (const auto* tap = std::get_if<kn::gesture::Tap>(&s.what.gesture)) {
        // a finger is fat: a little round the thing counts
        const glm::vec2 c = center(tap->zone), half = glm::vec2(tap->zone.w, tap->zone.h) * 0.5f * 1.3f;
        if (glm::all(glm::lessThanEqual(glm::abs(*at - c), half))) {
            s.tapAt = *at;
            s.doneAt = Clock::now();
            ++s.taps;
        }
    }
    if (const auto* drag = std::get_if<kn::gesture::Drag>(&s.what.gesture); drag && onZone(drag->zone, *at)) s.dragFrom = *at;
    if (const auto* hold = std::get_if<kn::gesture::Hold>(&s.what.gesture); hold && onZone(hold->zone, *at)) {
        s.holdSince = Clock::now();
        ++s.presses;
    }
    if (const auto* find = std::get_if<kn::gesture::Find>(&s.what.gesture)) {
        const glm::vec2 c = center(find->zone), half = glm::vec2(find->zone.w, find->zone.h) * 0.5f * 1.3f;
        if (glm::all(glm::lessThanEqual(glm::abs(*at - c), half))) {
            s.tapAt = *at;
            s.doneAt = Clock::now();
            if (find->firstTry && s.misses.empty()) emit achieved(*find->firstTry);
        } else {
            s.misses.push_back({ .at = *at, .when = Clock::now() });
        }
    }
    interactMove(viewPos);
    gestureSounds();
}

void GameView::interactMove(glm::vec2 viewPos) {
    auto& s = *mInteract;
    if (!s.down || s.doneAt) return;
    const auto at = interactPoint(viewPos);
    const auto g = interactGeom();
    // made, but an Overdo keeps it live while the finger is down
    auto made = [&] {
        if (overdoOf(s.what.gesture)) s.waitsForLift = true;
        else s.doneAt = Clock::now();
    };
    auto overdo = [&](float amount) {
        const auto& o = overdoOf(s.what.gesture);
        if (!o || s.overdone || amount < o->at) return;
        s.overdone = true;
        emit achieved(o->achievement);
    };
    if (!at || !g) return;
    const glm::vec2 last = s.trail.empty() ? *at : s.trail.back();
    s.trail.push_back(*at);
    if (s.trail.size() > TRAIL) s.trail.erase(s.trail.begin());
    const glm::vec2 imagePx = g->fit.size;   // fractions → px of the drawn image: round is round on screen

    kn::match(
        s.what.gesture, [](const kn::gesture::Tap&) {}, [](const kn::gesture::Find&) {},
        [&](const kn::gesture::Stir& stir) {
            const glm::vec2 c = center(stir.zone) * imagePx;
            const glm::vec2 d = *at * imagePx - c;
            const float reach = glm::length(glm::vec2(stir.zone.w, stir.zone.h) * imagePx) * 0.9f;
            if (glm::length(d) > reach || glm::length(d) < reach * 0.05f) {
                s.angle.reset();   // off the cup, or on the very spoon: no turn is counted
                return;
            }
            const float a = std::atan2(d.y, d.x);
            if (s.angle) {
                float delta = a - *s.angle;
                if (delta > std::numbers::pi_v<float>) delta -= TWO_PI;
                if (delta < -std::numbers::pi_v<float>) delta += TWO_PI;
                s.turned += delta;
            }
            s.angle = a;
            if (!stir.frames.empty()) {
                // sectors centred on the top, the right, ...: frame 0 holds from -half a sector to +half
                const float n = float(stir.frames.size()), from = a + std::numbers::pi_v<float> * 0.5f + std::numbers::pi_v<float> / n;
                s.frame = size_t(std::fmod(from + TWO_PI * 2.f, TWO_PI) / TWO_PI * n) % stir.frames.size();
            }
            if (std::abs(s.turned) >= float(stir.turns) * TWO_PI) made();
            if (stir.overdo) overdo(std::abs(s.turned) / TWO_PI);
        },
        [&](const kn::gesture::Drag& drag) {
            if (!s.dragFrom) return;
            const glm::vec2 way = glm::vec2(drag.along.x, drag.along.y) * imagePx;
            const float len2 = glm::dot(way, way);
            if (len2 <= 0) return;
            s.dragged = glm::max(s.dragged, glm::clamp(glm::dot((*at - *s.dragFrom) * imagePx, way) / len2, 0.f, 1.f));
            if (s.dragged >= drag.snatchAt) s.doneAt = Clock::now();
        },
        [&](const kn::gesture::Hold& hold) {
            const bool on = onZone(hold.zone, *at);
            if (on && !s.holdSince) {   // back on it: it goes on from what was held
                s.holdSince = Clock::now();
                ++s.presses;
            }
            if (!on && s.holdSince) s.held += secs(Clock::now() - *std::exchange(s.holdSince, std::nullopt));
        },
        [&](const kn::gesture::Rub& rub) {
            // only what is over the thing (a finger is fat: a little round it counts), whichever way it goes
            const glm::vec2 c = center(rub.zone), half = glm::vec2(rub.zone.w, rub.zone.h) * 0.5f * 1.3f;
            if (glm::any(glm::greaterThan(glm::abs(*at - c), half))) return;
            const float size = glm::max(rub.zone.w * imagePx.x, rub.zone.h * imagePx.y);
            s.rubbed += glm::length((*at - last) * imagePx) / size;
            if (s.rubbed >= float(rub.strokes)) made();
            if (rub.overdo) overdo(s.rubbed);
        },
        [&](const kn::gesture::Wipe& wipe) {
            const auto& fog = mCurrent.page.panels[s.what.panel].fog;
            if (!fog) return;
            const auto& z = fog->zone;
            const glm::vec2 zonePx = glm::vec2(z.w, z.h) * imagePx;
            if (s.fog.empty()) {
                s.cells = { FOG_COLUMNS, glm::max(1, int(std::round(FOG_COLUMNS * zonePx.y / zonePx.x))) };
                s.fog.assign(size_t(s.cells.x * s.cells.y), 1.f);
            }
            const float radius = WIPE_RADIUS * imagePx.y;
            if (onZone(z, *at)) s.wiped += glm::length((*at - last) * imagePx) / (zonePx.x * 0.5f);
            const glm::vec2 cellPx = zonePx / glm::vec2(s.cells);
            // along the stroke, not only at its ends: a quick swipe wipes a line, not two dots
            const glm::vec2 from = (last - glm::vec2(z.x, z.y)) * imagePx, to = (*at - glm::vec2(z.x, z.y)) * imagePx;
            const int steps = glm::max(1, int(glm::length(to - from) / (radius * 0.3f)));
            for (int i = 0; i <= steps; ++i) {
                const glm::vec2 f = glm::mix(from, to, float(i) / float(steps));
                const glm::ivec2 lo = glm::max(glm::ivec2((f - radius) / cellPx), 0);
                const glm::ivec2 hi = glm::min(glm::ivec2((f + radius) / cellPx), s.cells - 1);
                for (int y = lo.y; y <= hi.y; ++y) {
                    for (int x = lo.x; x <= hi.x; ++x) {
                        const float d = glm::length((glm::vec2(x, y) + 0.5f) * cellPx - f);
                        auto& cell = s.fog[size_t(y * s.cells.x + x)];
                        cell = glm::max(0.f, cell - (1.f - smoothstep(radius * 0.45f, radius, d)) * 0.35f);
                    }
                }
            }
            float left = 0, total = 0;
            for (int y = 0; y < s.cells.y; ++y) {
                for (int x = 0; x < s.cells.x; ++x) {
                    const float base = fogBase((glm::vec2(x, y) + 0.5f) / glm::vec2(s.cells));
                    left += base * s.fog[size_t(y * s.cells.x + x)];
                    total += base;
                }
            }
            if (total > 0 && 1.f - left / total >= wipe.clear) s.doneAt = Clock::now();
        });
    gestureSounds();
    redraw();
}

void GameView::gestureSounds() {
    if (!mInteract) return;
    auto& s = *mInteract;
    const size_t made = s.doneAt ? 1 : 0;
    struct Steps {
        const kn::gesture::Sound& sound;
        size_t steps;
    };
    const auto [sound, steps] = kn::match(
        s.what.gesture, [&](const kn::gesture::Tap& g) { return Steps { g.sound, size_t(s.taps) }; },
        [&](const kn::gesture::Find& g) { return Steps { g.sound, made }; },
        [&](const kn::gesture::Stir& g) {
            if (g.turns < 1.f) return Steps { g.sound, made };
            return Steps { g.sound, size_t(std::abs(s.turned) / std::numbers::pi_v<float>) };
        },
        [&](const kn::gesture::Rub& g) { return Steps { g.sound, size_t(s.rubbed) }; },
        [&](const kn::gesture::Drag& g) { return Steps { g.sound, made }; },
        [&](const kn::gesture::Hold& g) { return Steps { g.sound, size_t(s.presses) }; },
        [&](const kn::gesture::Wipe& g) { return Steps { g.sound, size_t(s.wiped) }; });
    if (steps <= s.sounded) return;
    s.sounded = steps;
    if (sound.takes.empty()) return;
    const size_t take = nextTake(sound.takes.size(), s.take);
    s.take = take;
    emit soundRequested(sound.takes[take]);
}

size_t GameView::nextTake(size_t takes, AOptional<size_t> last) {
    if (takes < 2) return 0;
    static std::minstd_rand rng(std::random_device {}());
    // one of the others: never the same take twice running
    const size_t step = 1 + std::uniform_int_distribution<size_t>(0, takes - 2)(rng);
    return last ? (*last + step) % takes : step - 1;
}

void GameView::interactRelease() {
    if (!mInteract) return;
    mInteract->down = false;
    mInteract->angle.reset();
    mInteract->dragFrom.reset();
    if (mInteract->holdSince) mInteract->held += secs(Clock::now() - *std::exchange(mInteract->holdSince, std::nullopt));
    if (mInteract->waitsForLift && !mInteract->doneAt) mInteract->doneAt = Clock::now();   // an Overdo's gesture ends with the finger
    redraw();
}

void GameView::tapAgain(glm::vec2 at) {
    auto& s = *mInteract;
    const auto* tap = std::get_if<kn::gesture::Tap>(&s.what.gesture);
    if (!tap || !tap->overdo || !onZone(tap->zone, at)) return;
    s.tapAt = at;
    s.doneAt = Clock::now();   // the frames and the wait after them start over
    ++s.taps;
    if (!s.overdone && float(s.taps) >= tap->overdo->at) {
        s.overdone = true;
        emit achieved(tap->overdo->achievement);
    }
    gestureSounds();
    redraw();
}

void GameView::interactDone() {
    if (!mInteract) return;
    auto onDone = std::exchange(mInteract->onDone, {});
    mSwallowRelease = mInteract->down;
    mInteract.reset();
    if (onDone) onDone();
}

bool GameView::interactAnimating() const {
    return mInteract.hasValue() || Clock::now() - mFocus.start < CAMERA_DURATION;
}

AOptional<AString> GameView::interactFrame() const {
    if (!mInteract) return std::nullopt;
    const auto& s = *mInteract;
    return kn::match(
        s.what.gesture,
        [&](const kn::gesture::Tap& tap) -> AOptional<AString> {
            if (!s.doneAt) return std::nullopt;
            const auto k = size_t((Clock::now() - *s.doneAt) / TAP_FRAME);
            if (k >= tap.frames.size()) return std::nullopt;
            return AString(tap.frames[k]->id);
        },
        [](const kn::gesture::Find&) -> AOptional<AString> { return std::nullopt; },
        [&](const kn::gesture::Stir& stir) -> AOptional<AString> {
            if (stir.turns < 1.f) return frameByProgress(stir.frames, interactProgress());
            if (!s.frame || *s.frame >= stir.frames.size()) return std::nullopt;
            return AString(stir.frames[*s.frame]->id);
        },
        [&](const kn::gesture::Rub& rub) { return frameByProgress(rub.frames, interactProgress()); },
        [&](const kn::gesture::Drag& drag) { return frameByProgress(drag.frames, interactProgress()); },
        [&](const kn::gesture::Hold& hold) { return frameByProgress(hold.frames, interactProgress()); },
        [](const kn::gesture::Wipe&) -> AOptional<AString> { return std::nullopt; });
}

float GameView::interactFocus() const {
    const float t = glm::clamp(secs(Clock::now() - mFocus.start) / secs(CAMERA_DURATION), 0.f, 1.f);
    return glm::mix(mFocus.from, mFocus.to, easeOutCubic(t));
}

AOptional<GameView::Rect> GameView::focusedPage(const Rect& page) const {
    const float f = interactFocus();
    if (f <= 0.001f || mFocus.panel >= mCurrent.page.panels.size() || mCurrent.page.isVn()) return std::nullopt;
    const glm::vec2 view(float(getSize().x), viewHeight());
    const auto& panel = mCurrent.page.panels[mFocus.panel];
    auto r = panelRect(page, panel);
    // what to show: the gesture's zone with room round it (the hint stands beside it), never past the panel
    if (const auto* art = mImages.peek(kn::ImageCache::key(panel.bg, panel.tone)); art && !art->missing) {
        const auto fit = kn::layout::coverFit(r.pos, r.size, glm::vec2(art->size), panel.focus, panel.zoom);
        const auto& z = mFocus.zone;
        const glm::vec2 c = fit.map({ z.x + z.w * 0.5f, z.y + z.h * 0.5f });
        const glm::vec2 half = glm::vec2(z.w, z.h) * fit.size * (FOCUS_ROOM * 0.5f);
        const glm::vec2 lo = glm::max(c - half, r.pos), hi = glm::min(c + half, r.pos + r.size);
        if (glm::all(glm::greaterThan(hi, lo))) r = Rect { lo, hi - lo };
    }
    const glm::vec2 avail = view - viewMargin() * 2.f;
    const float scale = glm::clamp(glm::min(avail.x / r.size.x, avail.y / r.size.y), 1.f, FOCUS_MAX_ZOOM);
    const glm::vec2 size = page.size * scale;
    // the panel's middle in the view's middle, but no desk where there is page to show
    glm::vec2 pos = view * 0.5f - (r.pos + r.size * 0.5f - page.pos) * scale;
    for (int i = 0; i < 2; ++i) {
        if (size[i] > view[i]) pos[i] = glm::clamp(pos[i], view[i] - size[i], 0.f);
    }
    return Rect { glm::floor(glm::mix(page.pos, pos, f)), glm::floor(glm::mix(page.size, size, f)) };
}

void GameView::interactPath(std::span<const glm::vec2> imagePoints, bool release) {
    const auto g = interactGeom();
    if (!g) return;
    if (!imagePoints.empty()) {
        interactPress(g->fit.map(imagePoints.front()));
        for (const auto& p : imagePoints.subspan(1)) interactMove(g->fit.map(p));
    }
    if (release) interactRelease();
}

float GameView::interactProgress() const {
    if (!mInteract) return 0;
    const auto& s = *mInteract;
    if (s.doneAt) return 1;
    return kn::match(
        s.what.gesture, [](const kn::gesture::Tap&) { return 0.f; }, [](const kn::gesture::Find&) { return 0.f; },
        [&](const kn::gesture::Stir& stir) { return std::abs(s.turned) / (float(stir.turns) * TWO_PI); },
        [&](const kn::gesture::Rub& rub) { return glm::min(1.f, s.rubbed / float(rub.strokes)); },
        [&](const kn::gesture::Drag&) { return s.dragged; },
        [&](const kn::gesture::Hold& hold) {
            const float now = s.held + (s.holdSince ? secs(Clock::now() - *s.holdSince) : 0.f);
            return glm::min(1.f, now / glm::max(0.01f, hold.seconds));
        },
        [&](const kn::gesture::Wipe&) {
            if (s.fog.empty()) return 0.f;
            float left = 0;
            for (float c : s.fog) left += c;
            return 1.f - left / float(s.fog.size());
        });
}

void GameView::drawFog(const kn::Panel& p, IRenderer& render, const kn::layout::Fit& fit, bool live) {
    if (!p.fog || p.fog->wiped) return;
    const auto& z = p.fog->zone;
    const glm::vec2 pos = fit.map({ z.x, z.y }), size = glm::vec2(z.w, z.h) * fit.size;
    const InteractState* s = live && mInteract && std::holds_alternative<kn::gesture::Wipe>(mInteract->what.gesture)
                                 ? &*mInteract
                                 : nullptr;
    float fade = 1.f;
    if (s && s->doneAt) fade = 1.f - glm::clamp(secs(Clock::now() - *s->doneAt) / secs(FEEDBACK), 0.f, 1.f);
    const glm::ivec2 cells = s && !s->fog.empty()
                                 ? s->cells
                                 : glm::ivec2(FOG_COLUMNS, glm::max(1, int(std::round(FOG_COLUMNS * size.y / size.x))));
    const glm::vec2 cell = size / glm::vec2(cells);
    for (int y = 0; y < cells.y; ++y) {
        // whole pixels, each edge shared by two cells: no seams, no overlaps (an overlap is a darker grid line)
        const float y0 = std::floor(pos.y + float(y) * cell.y), y1 = std::floor(pos.y + float(y + 1) * cell.y);
        for (int x = 0; x < cells.x; ++x) {
            const glm::vec2 uv = (glm::vec2(x, y) + 0.5f) / glm::vec2(cells);
            float a = fogBase(uv) * fade * fogDensity(uv);
            if (s && !s->fog.empty()) a *= s->fog[size_t(y * cells.x + x)];
            if (a <= 0.01f) continue;
            const float x0 = std::floor(pos.x + float(x) * cell.x), x1 = std::floor(pos.x + float(x + 1) * cell.x);
            render.rectangle(ASolidBrush { AColor(FOG_COLOR.r, FOG_COLOR.g, FOG_COLOR.b, FOG_ALPHA * a) }, { x0, y0 },
                             { x1 - x0, y1 - y0 });
        }
    }
}

void GameView::drawInteraction(IRenderer& render, const kn::layout::Fit& fit) {
    const auto& s = *mInteract;
    const auto now = Clock::now();
    const float t = secs(now - s.start);
    const float width = glm::max(2.5f, fit.size.y / 110.f);
    const float done = s.doneAt ? glm::clamp(secs(now - *s.doneAt) / secs(FEEDBACK), 0.f, 1.f) : 0.f;
    const float appear = smoothstep(0.f, 0.35f, t) * (1.f - done);   // the hint comes in, and goes with the feedback
    const float iconH = glm::clamp(fit.size.y * 0.085f, 24.f, 72.f);
    // the device to do it with, beside the thing: on the side away from the middle of the picture
    auto iconBeside = [&](glm::vec2 c, float r, float side) { return c + glm::vec2(side * (r + iconH * 0.75f), 0); };
    auto sideOf = [](glm::vec2 zoneCenter) { return zoneCenter.x > 0.4f ? -1.f : 1.f; };
    kn::match(
        s.what.gesture,
        [&](const kn::gesture::Tap& tap) {
            const glm::vec2 c = fit.map(center(tap.zone));
            const float rr = glm::min(tap.zone.w * fit.size.x, tap.zone.h * fit.size.y) * 0.5f;
            if (s.doneAt) {
                hintRing(render, fit.map(s.tapAt), rr * (0.3f + 1.1f * easeOutCubic(done)), width * 1.5f, 1.f, HINT, 1.f - done);
                return;
            }
            const float beat = std::fmod(t, 1.2f) / 1.2f;   // a click every 1.2 s
            const float press = beat < 0.12f ? 1.f : 0.f;
            hintRing(render, c, rr * (0.92f + 0.08f * std::sin(t * 3.2f)), width * 1.3f, 1.f, HINT, appear);
            if (beat < 0.6f) hintRing(render, c, rr * (1.f + 0.5f * easeOutCubic(beat / 0.6f)), width, 1.f, HINT, appear * (1.f - beat / 0.6f));
            device(render, iconBeside(c, rr, sideOf(center(tap.zone))), iconH * (1.f - 0.08f * press), press, appear);
        },
        [&](const kn::gesture::Find& find) {
            const float rr = glm::min(find.zone.w * fit.size.x, find.zone.h * fit.size.y) * 0.5f;
            if (s.doneAt) {   // found: the same ring as a Tap's, from where it was tapped
                hintRing(render, fit.map(s.tapAt), rr * (0.3f + 1.1f * easeOutCubic(done)), width * 1.5f, 1.f, HINT, 1.f - done);
                return;
            }
            // nothing tells where it is: a tap past it only ripples, small and grey («не тут»)
            for (const auto& m : s.misses) {
                const float k = secs(now - m.when) / secs(MISS);
                if (k >= 1.f) continue;
                hintRing(render, fit.map(m.at), iconH * (0.15f + 0.35f * easeOutCubic(k)), width, 1.f, HINT_TRACK, 1.f - k);
            }
        },
        [&](const kn::gesture::Stir& stir) {
            const glm::vec2 c = fit.map(center(stir.zone));
            const float rr = glm::min(stir.zone.w * fit.size.x, stir.zone.h * fit.size.y) * 0.5f;
            if (s.doneAt) {
                hintRing(render, c, rr * (1.f + 0.35f * easeOutCubic(done)), width * 1.6f, 1.f, HINT, 1.f - done);
                return;
            }
            const float part = glm::clamp(std::abs(s.turned) / (float(stir.turns) * TWO_PI), 0.f, 1.f);
            // the track, and over it how far round it is (the whole ring while nothing is done: this is the way)
            hintRing(render, c, rr, width * 1.4f, 1.f, part > 0 || s.down ? HINT_TRACK : HINT, appear * 0.9f);
            if (part > 0) hintRing(render, c, rr, width * 2.f, part, HINT, appear);
            // the dot runs round as the hand should; with the finger down it is the finger
            const float a = s.down && s.angle ? *s.angle : -std::numbers::pi_v<float> * 0.5f + t * TWO_PI / 1.6f;
            const glm::vec2 dot = c + glm::vec2(std::cos(a), std::sin(a)) * rr;
            disc(render, AColor(0, 0, 0, 0.35f * appear), dot, width * 2.6f);
            disc(render, AColor(1, 1, 1, appear), dot, width * 1.9f);
            if (s.down) return;
            // the mouse / the hand going round a little circle of its own, the button held
            const glm::vec2 home = iconBeside(c, rr, sideOf(center(stir.zone)));
            const float b = t * TWO_PI / 1.6f;
            device(render, home + glm::vec2(std::cos(b), std::sin(b)) * iconH * 0.18f, iconH, 1.f, appear);
        },
        [&](const kn::gesture::Rub& rub) {
            const glm::vec2 c = fit.map(center(rub.zone));
            const float rr = glm::min(rub.zone.w * fit.size.x, rub.zone.h * fit.size.y) * 0.5f;
            if (s.doneAt) {
                hintRing(render, c, rr * (1.f + 0.35f * easeOutCubic(done)), width * 1.6f, 1.f, HINT, 1.f - done);
                return;
            }
            const float part = glm::min(1.f, s.rubbed / float(rub.strokes));
            // round the thing, how much of it is done: the same ring as the Stir's, so the player reads it the same
            hintRing(render, c, rr, width * 1.4f, 1.f, part > 0 || s.down ? HINT_TRACK : HINT, appear * 0.9f);
            if (part > 0) hintRing(render, c, rr, width * 2.f, part, HINT, appear);
            if (s.down) return;
            // beside it, not on it (the thing is what she reacts with): the mouse / the hand to and fro, the button held
            device(render, iconBeside(c, rr, sideOf(center(rub.zone))) + glm::vec2(std::sin(t * 6.f) * iconH * 0.3f, 0),
                   iconH, 1.f, appear);
        },
        [&](const kn::gesture::Drag& drag) {
            const glm::vec2 from = fit.map(center(drag.zone));
            const glm::vec2 to = fit.map(center(drag.zone) + glm::vec2(drag.along.x, drag.along.y));
            if (s.doneAt) {   // where the finger was when it was done: the end, or the place of the snatch
                hintRing(render, glm::mix(from, to, glm::min(1.f, drag.snatchAt)), iconH * (0.4f + 0.6f * easeOutCubic(done)), width * 1.6f, 1.f, HINT, 1.f - done);
                return;
            }
            // the way: dots from the thing to where it goes, white as far as it has gone
            const float len = glm::length(to - from);
            const int n = glm::max(2, int(len / (width * 3.f)));
            for (int i = 0; i <= n; ++i) {
                const float u = float(i) / float(n);
                const glm::vec2 p = glm::mix(from, to, u);
                disc(render, AColor(0.08f, 0.08f, 0.1f, 0.6f * appear), p, width * 1.1f);
                disc(render, withAlpha(u <= s.dragged ? HINT : HINT_TRACK, appear), p, width * 0.7f);
            }
            // the head of the arrow at the end
            const glm::vec2 dir = len > 0 ? (to - from) / len : glm::vec2(0, 1), side(-dir.y, dir.x);
            for (float k : { -1.f, 1.f }) {
                for (int i = 1; i <= 4; ++i) {
                    const glm::vec2 p = to - dir * float(i) * width * 1.6f + side * k * float(i) * width * 1.3f;
                    disc(render, AColor(0.08f, 0.08f, 0.1f, 0.6f * appear), p, width * 1.1f);
                    disc(render, withAlpha(s.dragged >= 1.f ? HINT : HINT_TRACK, appear), p, width * 0.7f);
                }
            }
            const glm::vec2 knob = glm::mix(from, to, s.dragged);
            disc(render, AColor(0, 0, 0, 0.35f * appear), knob, width * 2.6f);
            disc(render, AColor(1, 1, 1, appear), knob, width * 1.9f);
            if (s.down) return;
            // the mouse / the hand going the way again and again, the button held
            const float k = std::fmod(t, 1.4f) / 1.4f;
            const float a = appear * (1.f - smoothstep(0.75f, 1.f, k));
            device(render, glm::mix(from, to, easeOutCubic(glm::min(1.f, k / 0.8f))) + glm::vec2(iconH * 0.55f, iconH * 0.2f), iconH, 1.f, a);
        },
        [&](const kn::gesture::Hold& hold) {
            const glm::vec2 c = fit.map(center(hold.zone));
            const float rr = glm::min(hold.zone.w * fit.size.x, hold.zone.h * fit.size.y) * 0.5f;
            if (s.doneAt) {
                hintRing(render, c, rr * (1.f + 0.35f * easeOutCubic(done)), width * 1.6f, 1.f, HINT, 1.f - done);
                return;
            }
            const float part = interactProgress();
            hintRing(render, c, rr, width * 1.4f, 1.f, part > 0 || s.down ? HINT_TRACK : HINT, appear * 0.9f);
            if (part > 0) hintRing(render, c, rr, width * 2.f, part, HINT, appear);
            if (s.holdSince && part >= 1.f) mInteract->doneAt = now;   // held long enough: no move needed to tell it
            if (s.down) return;
            // the button pressed and kept down: the icon sinks and stays, the ring breathes
            const float press = smoothstep(0.f, 0.25f, std::fmod(t, 2.f));
            device(render, iconBeside(c, rr, sideOf(center(hold.zone))), iconH * (1.f - 0.08f * press), press, appear);
        },
        [&](const kn::gesture::Wipe&) {
            if (s.down || s.doneAt) return;   // the fog itself shows where it is (drawFog)
            const auto& fog = mCurrent.page.panels[s.what.panel].fog;
            if (!fog) return;
            const glm::vec2 c = fit.map(center(fog->zone)), half = glm::vec2(fog->zone.w, fog->zone.h) * fit.size * 0.5f;
            // to and fro across the steam, a little down each pass: rub here
            const float x = std::sin(t * 4.f), y = std::sin(t * 0.9f);
            device(render, c + glm::vec2(x * half.x * 0.55f, y * half.y * 0.35f), iconH, 1.f, appear);
        });

    if (s.doneAt && now - *s.doneAt >= feedbackOf(s.what.gesture) && !s.handedOver) {
        // not from inside render(): the story goes on and replaces the page
        mInteract->handedOver = true;
        getThread()->enqueue([this] { interactDone(); });
    }
}
