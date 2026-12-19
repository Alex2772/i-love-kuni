#include "kn/ui/GameView.h"
#include "Draw.h"

#include <AUI/Render/RenderHints.h>

#include <array>
#include <cmath>
#include <numbers>

using namespace kn::draw;

void GameView::drawPanelArt(const kn::Panel& p, IRenderer& render, const Rect& r, size_t panelIndex) {
    if (!p.clear) render.rectangle(ASolidBrush { AColor::WHITE }, r.pos, r.size);   // a clear panel shows the page under it
    size_t seed = std::hash<AString> {}(p.bg) + panelIndex * 31;

    if (!p.bg.empty()) {
        if (auto* img = mImages.get(kn::ImageCache::key(p.bg, p.tone), render)) {
            // cover-fit with focus point and zoom
            auto fit = coverFit(r.pos, r.size, glm::vec2(img->size), p.focus, p.zoom);
            ATexturedBrush brush { .texture = img->texture, .imageRendering = ImageRendering::SMOOTH };
            if (p.screen && p.screen->kind == kn::ScreenKind::CARD && p.screen->reversed) {
                // a reversed tarot card: the whole face is upside down, its picture too (drawScreen turns the writing)
                brush.uv1 = glm::vec2(1, 1);
                brush.uv2 = glm::vec2(0, 0);
            }
            // kn::interact: only the panel of the page on screen plays the gesture (not the one turned away)
            const bool live = mInteract && mInteract->what.panel < mCurrent.page.panels.size() &&
                              &p == &mCurrent.page.panels[mInteract->what.panel];
            if (auto frame = live ? interactFrame() : std::nullopt) {
                // a frame of the gesture (the same picture, one thing moved): in the place of the art, not over it
                if (auto* f = mImages.get(kn::ImageCache::key(*frame, p.tone), render)) brush.texture = f->texture;
            }
            render.rectangle(brush, fit.pos, fit.size);
            if (p.screen) drawScreen(*p.screen, img->layout, fit, r, render, p.tone, p.screenArea, p.screenCorners);
            drawFog(p, render, fit, live);
            if (live) drawInteraction(render, fit);
        } else {
            // placeholder: screentone + id, so the script can be played before the art exists
            render.rectangle(ASolidBrush { AColor(0.86f, 0.86f, 0.88f) }, r.pos, r.size);
            drawFx(kn::Fx::DOTS, render, r, seed);
            render.string(r.pos + glm::vec2(8, 8 + mPlaceholderFont.size), "[" + AString(p.bg) + "]",
                          mPlaceholderFont);
        }
    }

    for (const auto& fx : p.fx) {
        if (isBackgroundFx(fx)) drawFx(fx, render, r, seed);
    }

    for (const auto& l : p.layers) {
        float h = r.size.y * l.h;
        auto* img = mImages.get(kn::ImageCache::key(l.image, p.tone), render);
        glm::vec2 size = img ? glm::vec2(h * float(img->size.x) / float(img->size.y), h) : glm::vec2(h * 0.55f, h);
        glm::vec2 anchor = r.pos + glm::vec2(l.pos.x, l.pos.y) * r.size;
        glm::vec2 pos = l.anchorCenter ? anchor - size * 0.5f : anchor - glm::vec2(size.x * 0.5f, size.y);
        if (img) {
            ATexturedBrush brush { .texture = img->texture, .imageRendering = ImageRendering::SMOOTH };
            if (l.flip) {
                brush.uv1 = glm::vec2(1, 0);
                brush.uv2 = glm::vec2(0, 1);
            }
            render.rectangle(brush, pos, size);
        } else {
            render.rectangle(ASolidBrush { AColor(0.6f, 0.6f, 0.65f, 0.6f) }, pos, size);
            render.string(pos + glm::vec2(4, 4 + mPlaceholderFont.size), "[" + AString(l.image) + "]", mPlaceholderFont);
        }
    }

    for (const auto& fx : p.fx) {
        if (!isBackgroundFx(fx)) drawFx(fx, render, r, seed, p.head);
    }
}

void GameView::drawFx(kn::Fx fx, IRenderer& render, const Rect& r, size_t seed, kn::Point headAt) {
    glm::vec2 c = r.pos + r.size * 0.5f;
    glm::vec2 head = r.pos + glm::vec2(headAt.x, headAt.y) * r.size;   // SWEAT / VEIN: where the head is
    float diag = glm::length(r.size);
    if (fx == kn::Fx::DARK) {
        render.rectangle(ASolidBrush { AColor(0, 0, 0.03f, 0.55f) }, r.pos, r.size);
    } else if (fx == kn::Fx::FLASH) {
        render.rectangle(ASolidBrush { AColor(1, 1, 1, 0.65f) }, r.pos, r.size);
    } else if (fx == kn::Fx::VIGNETTE) {
        render.boxShadowInner(r.pos, r.size, diag * 0.12f, diag * 0.02f, 0, AColor(0, 0, 0, 0.55f), {});
    } else if (fx == kn::Fx::DOTS) {
        // screentone
        float step = glm::max(5.f, r.size.x / 70.f);
        std::vector<glm::vec2> pts;
        for (float y = r.pos.y + step * 0.5f; y < r.pos.y + r.size.y; y += step) {
            bool odd = int((y - r.pos.y) / step) % 2;
            for (float x = r.pos.x + (odd ? step : step * 0.5f); x < r.pos.x + r.size.x; x += step) pts.emplace_back(x, y);
        }
        render.points(ASolidBrush { AColor(0, 0, 0, 0.22f) }, pts, AMetric(step * 0.35f, AMetric::T_PX));
    } else if (fx == kn::Fx::FOCUS) {
        // focus lines converge to the center, leaving it clean
        std::vector<std::pair<glm::vec2, glm::vec2>> lines;
        for (int i = 0; i < 90; ++i) {
            float a = rnd(seed, i) * 2.f * std::numbers::pi_v<float>;
            glm::vec2 dir(std::cos(a), std::sin(a));
            float inner = diag * (0.22f + rnd(seed, i + 500) * 0.12f);
            lines.emplace_back(c + dir * inner, c + dir * diag);
        }
        render.lines(ASolidBrush { AColor(0, 0, 0, 0.75f) }, lines, ABorderStyle::Solid {},
                     AMetric(glm::max(1.f, r.size.x / 400.f), AMetric::T_PX));
    } else if (fx == kn::Fx::RAIN) {
        std::vector<std::pair<glm::vec2, glm::vec2>> lines;
        for (int i = 0; i < 140; ++i) {
            glm::vec2 p = r.pos + glm::vec2(rnd(seed, i), rnd(seed, i + 1000)) * r.size;
            float len = r.size.y * (0.04f + rnd(seed, i + 2000) * 0.05f);
            lines.emplace_back(p, p + glm::vec2(-len * 0.25f, len));
        }
        render.lines(ASolidBrush { AColor(1, 1, 1, 0.6f) }, lines, ABorderStyle::Solid {},
                     AMetric(glm::max(1.f, r.size.x / 500.f), AMetric::T_PX));
    } else if (fx == kn::Fx::SPARKLE) {
        std::vector<std::pair<glm::vec2, glm::vec2>> lines;
        for (int i = 0; i < 18; ++i) {
            glm::vec2 p = r.pos + glm::vec2(rnd(seed, i), rnd(seed, i + 77)) * r.size;
            float s = r.size.x * (0.01f + rnd(seed, i + 9) * 0.02f);
            lines.emplace_back(p - glm::vec2(s, 0), p + glm::vec2(s, 0));
            lines.emplace_back(p - glm::vec2(0, s * 1.6f), p + glm::vec2(0, s * 1.6f));
        }
        render.lines(ASolidBrush { AColor(1, 1, 1, 0.95f) }, lines, ABorderStyle::Solid {},
                     AMetric(glm::max(1.5f, r.size.x / 350.f), AMetric::T_PX));
    } else if (fx == kn::Fx::SWEAT) {
        // three drops: a circle with a pointed top, light blue with a dark outline
        const glm::vec2 spots[3] = { { 0.2f, -0.2f }, { 0.27f, -0.1f }, { 0.16f, -0.08f } };
        for (int i = 0; i < 3; ++i) {
            glm::vec2 sp = spots[i];
            if (headAt.x > 0.6f) sp.x = -sp.x;   // the head is at the right edge: the drops go to its left
            glm::vec2 p = head + sp * r.size;
            float s = r.size.x * (0.02f - float(i) * 0.003f);
            fillEllipse(render, ASolidBrush { AColor(0.1f, 0.15f, 0.3f, 0.9f) }, p + glm::vec2(0, s * 0.2f), glm::vec2(s * 1.15f));
            fillTriangle(render, ASolidBrush { AColor(0.1f, 0.15f, 0.3f, 0.9f) }, p + glm::vec2(-s * 1.05f, 0), p + glm::vec2(s * 1.05f, 0), p + glm::vec2(0, -s * 2.4f));
            fillEllipse(render, ASolidBrush { AColor(0.75f, 0.9f, 1.f, 0.95f) }, p + glm::vec2(0, s * 0.2f), glm::vec2(s * 0.85f));
            fillTriangle(render, ASolidBrush { AColor(0.75f, 0.9f, 1.f, 0.95f) }, p + glm::vec2(-s * 0.75f, 0), p + glm::vec2(s * 0.75f, 0), p + glm::vec2(0, -s * 2.f));
        }
    } else if (fx == kn::Fx::VEIN) {
        // the anger mark: four short bars around a hollow centre, like a «#» with its gaps cut
        glm::vec2 p = head + glm::vec2(-0.14f, -0.2f) * r.size;
        float s = r.size.x * 0.055f, g = s * 0.35f;
        std::vector<std::pair<glm::vec2, glm::vec2>> lines {
            { p + glm::vec2(-s, -g), p + glm::vec2(-g * 0.4f, -g) }, { p + glm::vec2(g * 0.4f, -g), p + glm::vec2(s, -g) },
            { p + glm::vec2(-s, g), p + glm::vec2(-g * 0.4f, g) }, { p + glm::vec2(g * 0.4f, g), p + glm::vec2(s, g) },
            { p + glm::vec2(-g, -s), p + glm::vec2(-g, -g * 0.4f) }, { p + glm::vec2(-g, g * 0.4f), p + glm::vec2(-g, s) },
            { p + glm::vec2(g, -s), p + glm::vec2(g, -g * 0.4f) }, { p + glm::vec2(g, g * 0.4f), p + glm::vec2(g, s) },
        };
        render.lines(ASolidBrush { AColor(0.85f, 0.1f, 0.12f, 0.95f) }, lines, ABorderStyle::Solid {},
                     AMetric(glm::max(3.f, r.size.x / 90.f), AMetric::T_PX));
    } else if (fx == kn::Fx::GLOOM) {
        // dark vertical strokes of uneven length hanging from the top edge
        std::vector<std::pair<glm::vec2, glm::vec2>> lines;
        for (int i = 0; i < 46; ++i) {
            float x = r.pos.x + (float(i) + rnd(seed, i) * 0.8f) / 46.f * r.size.x;
            float len = r.size.y * (0.12f + rnd(seed, i + 300) * 0.28f);
            lines.emplace_back(glm::vec2(x, r.pos.y), glm::vec2(x, r.pos.y + len));
        }
        render.lines(ASolidBrush { AColor(0, 0, 0.02f, 0.92f) }, lines, ABorderStyle::Solid {},
                     AMetric(glm::max(2.f, r.size.x / 130.f), AMetric::T_PX));
    } else if (fx == kn::Fx::CROSSED) {
        // two pen strokes corner to corner, the way a struck-through choice button reads: a road that was not taken. Each
        // is a filled quad (a wide line is drawn thin by some renderers), dark ink on a white edge: it reads on any art
        const glm::vec2 inset = r.size * 0.05f;
        auto stroke = [&](glm::vec2 a, glm::vec2 b, float width, const AColor& color) {
            const glm::vec2 dir = glm::normalize(b - a);
            const glm::vec2 side = glm::vec2(-dir.y, dir.x) * (width * 0.5f);
            fillTriangle(render, ASolidBrush { color }, a - side, a + side, b + side);
            fillTriangle(render, ASolidBrush { color }, a - side, b + side, b - side);
        };
        const float w = glm::max(4.f, r.size.x / 60.f);
        const std::array<std::pair<glm::vec2, glm::vec2>, 2> strokes { {
            { r.pos + glm::vec2(inset.x, r.size.y - inset.y), r.pos + glm::vec2(r.size.x - inset.x, inset.y) },
            { r.pos + inset, r.pos + r.size - inset },
        } };
        for (const auto& [a, b] : strokes) stroke(a, b, w * 1.8f, AColor(1, 1, 1, 0.8f));
        for (const auto& [a, b] : strokes) stroke(a, b, w, AColor(0.05f, 0.04f, 0.06f, 0.92f));
    } else if (fx == kn::Fx::HEARTS) {
        for (int i = 0; i < 9; ++i) {
            glm::vec2 p = r.pos + glm::vec2(rnd(seed, i), rnd(seed, i + 55)) * r.size;
            float s = r.size.x * (0.015f + rnd(seed, i + 3) * 0.02f);
            ASolidBrush pink { AColor(1.f, 0.55f, 0.7f, 0.85f) };
            fillEllipse(render, pink, p + glm::vec2(-s * 0.5f, 0), glm::vec2(s * 0.55f));
            fillEllipse(render, pink, p + glm::vec2(s * 0.5f, 0), glm::vec2(s * 0.55f));
            fillTriangle(render, pink, p + glm::vec2(-s * 1.05f, s * 0.15f), p + glm::vec2(s * 1.05f, s * 0.15f),
                         p + glm::vec2(0, s * 1.3f));
        }
    }
}
