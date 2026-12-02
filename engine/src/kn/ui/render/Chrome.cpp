#include "kn/Lang.h"
#include "kn/ui/GameView.h"
#include "Draw.h"
#include "kn/layout/Plaque.h"

#include <AUI/Render/RenderHints.h>

#include <algorithm>
#include <cmath>
#include <numbers>

using namespace kn::draw;

AOptional<AString> GameView::chapterCoverKey(const kn::Page& page) {
    if (!page.chapterTitle || page.pov != kn::Pov::KUNI) return std::nullopt;
    return kn::ImageCache::key("ui/kuni_cover", {});
}

void GameView::drawChapter(const kn::Page& page, IRenderer& render, const Rect& r) {
    if (auto cover = chapterCoverKey(page)) {
        // Kuni's interlude cover: a portrait night picture over the whole page (data/img/ui/kuni_cover.webp) and the title
        // plaque as a separate layer drawn here, so it always fits the title, whatever its length
        if (auto* img = mImages.get(*cover, render)) {
            const auto fit = kn::draw::coverFit(r.pos, r.size, glm::vec2(img->size), { 0.5f, 0.5f }, 1.f);
            RenderHints::PushMask mask(render, [&] { render.rectangle(ASolidBrush {}, r.pos, r.size); });
            render.rectangle(ATexturedBrush { .texture = img->texture, .imageRendering = ImageRendering::SMOOTH }, fit.pos,
                             fit.size);

            const AColor moon(0.85f, 0.92f, 1.f);
            const AColor silver(0.72f, 0.8f, 0.92f);
            auto lines = wrap(AString(*page.chapterTitle), mTitleFont, r.size.x * 0.55f);
            const float lh = mTitleFont.size * 1.2f;
            const AString who = "(" + kn::tr("Куни") + ")";
            float textW = float(mSpeechFont.getWidth(who));
            for (const auto& line : lines) textW = std::max(textW, float(mTitleFont.getWidth(line)));
            const float padX = mTitleFont.size * 1.1f, padY = mTitleFont.size * 0.7f;
            const float whoH = mSpeechFont.size * 1.5f;
            const glm::vec2 size { textW + padX * 2.f, lh * float(lines.size()) + whoH + padY * 2.f };
            const glm::vec2 pos { r.pos.x + r.size.x * 0.08f, r.pos.y + r.size.y * 0.07f };

            render.rectangle(ASolidBrush { AColor(0.03f, 0.05f, 0.12f, 0.82f) }, pos, size);
            for (const auto& f : kn::layout::kuniPlaqueFrames({ pos, size })) {
                strokeRect(render, ASolidBrush { AColor(silver.r, silver.g, silver.b, f.alpha) }, f.box.pos, f.box.size, f.width);
            }
            float y = pos.y + padY + mTitleFont.getAscenderHeight();
            for (const auto& line : lines) {
                float w = float(mTitleFont.getWidth(line));
                RenderHints::PushColor c(render);
                render.setColor(moon);
                render.string({ pos.x + (size.x - w) * 0.5f, y }, line, mTitleFont);
                y += lh;
            }
            float w = float(mSpeechFont.getWidth(who));
            RenderHints::PushColor c(render);
            render.setColor(AColor(0.65f, 0.8f, 1.f));
            render.string({ pos.x + (size.x - w) * 0.5f, y - lh + whoH + mSpeechFont.getAscenderHeight() * 0.1f }, who, mSpeechFont);
            return;
        }
    }
    render.rectangle(ASolidBrush { INK }, r.pos, r.size);
    Rect inner { r.pos + r.size * glm::vec2(0.06f, 0.3f), r.size * glm::vec2(0.88f, 0.4f) };
    {
        // focus lines run to the page diagonal: keep them on the page (the desk around a fitted card shows)
        RenderHints::PushMask mask(render, [&] { render.rectangle(ASolidBrush {}, r.pos, r.size); });
        drawFx(kn::Fx::FOCUS, render, { r.pos, r.size }, 7);
    }
    render.rectangle(ASolidBrush { INK }, inner.pos, inner.size);
    strokeRect(render, ASolidBrush { PAPER }, inner.pos, inner.size, 3);
    auto lines = wrap(AString(*page.chapterTitle), mTitleFont, inner.size.x * 0.9f);
    float lh = mTitleFont.size * 1.2f;
    float y = inner.pos.y + inner.size.y * 0.5f - lh * float(lines.size()) * 0.5f + mTitleFont.getAscenderHeight();
    for (const auto& line : lines) {
        float w = float(mTitleFont.getWidth(line));
        RenderHints::PushColor c(render);
        render.setColor(PAPER);
        render.string({ inner.pos.x + (inner.size.x - w) * 0.5f, y }, line, mTitleFont);
        y += lh;
    }
    {
        // whose chapter it is: «(Папик)» or «(Куни)» right under the title
        const bool kuni = page.pov == kn::Pov::KUNI;
        const AString who = kuni ? "(" + kn::tr("Куни") + ")" : "(" + kn::tr("Папик") + ")";
        float w = float(mSpeechFont.getWidth(who));
        RenderHints::PushColor c(render);
        render.setColor(kuni ? AColor(0.55f, 0.8f, 1.f) : AColor(0.8f, 0.8f, 0.8f));
        render.string({ inner.pos.x + (inner.size.x - w) * 0.5f, y + mSpeechFont.getAscenderHeight() * 0.2f }, who, mSpeechFont);
    }
    if (!page.chapterSubtitle.empty()) {
        AString sub(page.chapterSubtitle);
        float w = float(mSpeechFont.getWidth(sub));
        RenderHints::PushColor c(render);
        render.setColor(AColor(0.8f, 0.8f, 0.8f));
        render.string({ inner.pos.x + (inner.size.x - w) * 0.5f, inner.pos.y + inner.size.y + mSpeechFont.size * 2.f },
                      sub, mSpeechFont);
    }
}

void GameView::drawToasts(IRenderer& render) {
    // "<Name> это запомнит." — Telltale/Naughty Dog-like notice in the top-left corner.
    auto now = Clock::now();
    float y = getSize().y * 0.04f;
    for (auto& t : mToasts) {
        auto age = now - t.start;
        if (age < 0ms) continue;
        float in = easeOutCubic(secs(age) / secs(TOAST_IN));
        float out = age > TOAST_IN + TOAST_HOLD ? easeOutCubic(secs(age - TOAST_IN - TOAST_HOLD) / secs(TOAST_OUT)) : 0.f;
        float alpha = in * (1.f - out);
        if (!t.prerendered) {
            t.prerendered = render.prerenderString({ 0, 0 }, t.text, mToastFont);
            t.width = float(mToastFont.getWidth(t.text));
        }
        float h = mToastFont.size * 2.2f;
        float iconW = h * 0.6f;
        float w = t.width + iconW + mToastFont.size * 2.f;
        float x = getSize().x * 0.03f - (1.f - in) * w * 0.4f + out * -w * 0.2f;

        RenderHints::PushState s(render);
        render.setColor(AColor(1, 1, 1, alpha));
        ALinearGradientBrush grad { .rotation = 90_deg };
        grad.colors.push_back({ 0.f, AColor(0, 0, 0, 0.82f) });
        grad.colors.push_back({ 1.f, AColor(0, 0, 0, 0.0f) });
        render.rectangle(grad, { x, y }, { w + h, h });
        // small "memory" mark: ring with a dot
        glm::vec2 ic(x + mToastFont.size * 0.6f + iconW * 0.5f, y + h * 0.5f);
        fillEllipse(render, ASolidBrush { AColor::WHITE }, ic, glm::vec2(iconW * 0.42f));
        fillEllipse(render, ASolidBrush { AColor(0.1f, 0.1f, 0.1f) }, ic, glm::vec2(iconW * 0.32f));
        fillEllipse(render, ASolidBrush { AColor::WHITE }, ic, glm::vec2(iconW * 0.14f));
        render.translate({ x + mToastFont.size * 1.2f + iconW,
                           y + (h - mToastFont.size) * 0.5f + mToastFont.getAscenderHeight() * 0.95f });
        render.setColor(AColor::WHITE);
        t.prerendered->draw();
        y += h * 1.15f;
    }
}

namespace {
bool hasFx(const kn::Panel& p, kn::Fx fx) { return std::find(p.fx.begin(), p.fx.end(), fx) != p.fx.end(); }
}   // namespace

bool GameView::vnFxMoving(const PageState& state) const {
    if (!state.page.isVn()) return false;
    const auto& p = state.page.panels.front();
    // a rotting name plate and a flickering sprite never rest: the engine redraws all the time, not on events
    if (!p.flicker.empty() || p.nameDecay > 0 || lagging(state)) return true;
    return (hasFx(p, kn::Fx::SHAKE) || hasFx(p, kn::Fx::GLITCH)) && Clock::now() - state.fxStart < VN_FX_TIME;
}

void GameView::drawVn(PageState& state, IRenderer& render, const Rect& r) {
    const auto now = Clock::now();
    if (!lagging(state)) {
        drawVnFrame(state, render, r, now, true);
        return;
    }
    if (now < *state.lagStart + VN_LAG_HOLD) {
        drawLagStrips(state, render, r, [&] { drawVnFrame(state, render, r, *state.lagStart, false); });
        return;
    }
    // the hang ends with her distorted face over the whole screen, for a blink
    const auto& lag = *state.page.panels.front().lag;
    kn::Panel face = state.page.panels.front();
    face.layers.resize(1);
    face.layers.front() = { .image = lag.face, .pos = lag.facePos, .h = lag.faceH };
    RenderHints::PushMask mask(render, [&] { render.rectangle(ASolidBrush {}, r.pos, r.size); });
    drawPanelArt(face, render, r, 0);
}

void GameView::drawLagStrips(PageState& state, IRenderer& render, const Rect& r, const std::function<void()>& frozen) {
    // every frame (of VN_LAG_FPS: the game runs without vsync) a few runs of strips slide one step more. A frame that
    // never got drawn over: what slid away on the left shows the step before, so a strip far gone is its own left edge
    auto& shifts = state.lagShifts;
    const size_t maxShift = size_t(std::ceil(1.f / VN_LAG_SHIFT));
    for (const auto due = size_t(secs(Clock::now() - *state.lagStart) * VN_LAG_FPS); state.lagFrame < due;) {
        const size_t frame = state.lagFrame++;
        for (size_t run = 0, runs = 1 + size_t(rnd(frame, 90) * 2.f); run < runs; ++run) {
            const size_t from = size_t(rnd(frame, 91 + run) * float(shifts.size()));
            const size_t len = 1 + size_t(rnd(frame, 95 + run) * 3.f);
            for (size_t i = from; i < std::min(shifts.size(), from + len); ++i) {
                shifts[i] = uint8_t(std::min<size_t>(shifts[i] + 1, maxShift));
            }
        }
    }
    const float stripH = r.size.y / float(shifts.size());
    frozen();
    for (size_t step = 1; step <= maxShift; ++step) {
        if (std::none_of(shifts.begin(), shifts.end(), [&](uint8_t s) { return s >= step; })) break;
        RenderHints::PushMask mask(render, [&] {
            for (size_t i = 0; i < shifts.size(); ++i) {
                if (shifts[i] >= step) render.rectangle(ASolidBrush {}, { r.pos.x, r.pos.y + stripH * float(i) }, { r.size.x, stripH + 1.f });
            }
        });
        RenderHints::PushState s(render);
        render.translate({ r.size.x * VN_LAG_SHIFT * float(step), 0 });
        frozen();
    }
}

void GameView::drawVnFrame(PageState& state, IRenderer& render, const Rect& r, Clock::time_point now, bool live) {
    const auto& p = state.page.panels.front();
    const float fxAge = secs(now - state.fxStart), fxLen = secs(VN_FX_TIME);
    const float left = glm::clamp(1.f - fxAge / fxLen, 0.f, 1.f);   // 1 when the effect starts, 0 when the picture is still
    const size_t tick = size_t(fxAge * 24.f);                       // jitter changes ~24 times a second
    const bool shake = hasFx(p, kn::Fx::SHAKE) && left > 0.f;
    const bool glitch = hasFx(p, kn::Fx::GLITCH) && left > 0.f;

    // every 50..200 frames the sprite is replaced by one of its distorted twins for 20..50 ms (the time, not frames: the
    // flash must be as long as the eye can catch on a 60 and on a 144 Hz screen alike)
    kn::Panel twin;
    const kn::Panel* drawn = &p;
    if (live && !p.flicker.empty() && !p.layers.empty()) {
        ++state.vnFrame;
        if (state.vnNextFlicker == 0) state.vnNextFlicker = state.vnFrame + 50 + size_t(rnd(state.vnFrame, 77) * 150.f);
        if (state.vnFrame >= state.vnNextFlicker) {
            state.vnFlashImage = p.flicker[size_t(rnd(state.vnFrame, 78) * float(p.flicker.size())) % p.flicker.size()];
            state.vnFlashUntil = now + std::chrono::milliseconds(20 + int(rnd(state.vnFrame, 80) * 30.f));
            state.vnNextFlicker = state.vnFrame + 50 + size_t(rnd(state.vnFrame, 79) * 150.f);
        }
        if (now < state.vnFlashUntil) {
            twin = p;
            twin.layers.front().image = state.vnFlashImage;
            drawn = &twin;
        }
    }

    {
        RenderHints::PushMask mask(render, [&] { render.rectangle(ASolidBrush {}, r.pos, r.size); });
        RenderHints::PushState s(render);
        Rect art = r;
        if (shake) {
            // a bit bigger than the view, so the jitter never shows the edge
            art = { r.pos - r.size * 0.025f, r.size * 1.05f };
            render.translate({ (rnd(tick, 1) - 0.5f) * r.size.x * 0.04f * left, (rnd(tick, 2) - 0.5f) * r.size.y * 0.04f * left });
        }
        drawPanelArt(*drawn, render, art, 0);
    }
    if (glitch) {
        // sliced layers: strips of the same picture shifted sideways, with a red fringe
        for (size_t i = 0; i < 6; ++i) {
            const float y = r.pos.y + rnd(tick, 10 + i) * r.size.y * 0.9f, h = (0.02f + rnd(tick, 20 + i) * 0.07f) * r.size.y;
            const float dx = (rnd(tick, 30 + i) - 0.5f) * r.size.x * 0.16f * left;
            RenderHints::PushMask mask(render, [&] { render.rectangle(ASolidBrush {}, { r.pos.x, y }, { r.size.x, h }); });
            {
                RenderHints::PushState s(render);
                render.translate({ dx, 0 });
                drawPanelArt(p, render, r, 0);
            }
            render.rectangle(ASolidBrush { AColor(1.f, 0.1f, 0.1f, 0.18f * left) }, { r.pos.x, y }, { r.size.x, h });
        }
    }

    if (p.bubbles.empty()) return;

    // the text box: the latest line, typed letter by letter
    const size_t bi = p.bubbles.size() - 1;
    const auto& b = p.bubbles[bi];
    const auto box = kn::layout::vnTextBox(r.size);
    const glm::vec2 pos = r.pos + box.pos;
    float typed = 1.f;
    for (const auto& a : mBubbleAnims) {
        if (a.panel == 0 && a.bubble == bi) typed = glm::clamp(secs(now - a.start) / secs(a.duration), 0.f, 1.f);
    }

    AFontStyle fs = mSpeechFont;
    fs.size = unsigned(glm::max(13.f, r.size.y * 0.04f));
    fs.lineSpacing = 0.2f;
    const bool thought = b.kind == kn::BubbleKind::THOUGHT || b.kind == kn::BubbleKind::WHISPER;
    const bool narration = b.speaker.empty();
    render.rectangle(ASolidBrush { AColor(0.03f, 0.04f, 0.09f, 0.82f) }, pos, box.size);
    strokeRect(render, ASolidBrush { AColor(0.78f, 0.86f, 0.98f) }, pos, box.size, 2.f);

    if (!narration && !b.speakerName.empty()) {
        // the name plate over the box's top-left corner; a name that is leaving the context window rots (~8 times a second)
        const AString shownName = kn::garbleName(b.speakerName, p.nameDecay, size_t(secs(now - state.fxStart) * 8.f));
        const float w = float(fs.getWidth(shownName)) + fs.size * 1.6f, h = fs.size * 1.7f;
        const glm::vec2 plate { pos.x + fs.size, pos.y - h * 0.6f };
        render.rectangle(ASolidBrush { AColor(0.12f, 0.16f, 0.32f, 0.95f) }, plate, { w, h });
        strokeRect(render, ASolidBrush { AColor(0.78f, 0.86f, 0.98f) }, plate, { w, h }, 2.f);
        RenderHints::PushColor c(render);
        render.setColor(AColor(0.95f, 0.97f, 1.f));
        render.string({ plate.x + fs.size * 0.8f, plate.y + (h - float(fs.size)) * 0.5f + fs.getAscenderHeight() * 0.9f },
                      shownName, fs);
    }

    auto lines = wrap(b.text, fs, box.size.x - fs.size * 2.f);
    size_t total = 0;
    for (const auto& line : lines) total += line.toUtf32().size();
    size_t shown = size_t(std::ceil(typed * float(total)));
    const float lh = float(fs.size) * 1.35f;
    float y = pos.y + fs.size * 0.9f + fs.getAscenderHeight();
    RenderHints::PushColor c(render);
    render.setColor(narration ? AColor(0.8f, 0.85f, 0.92f) : thought ? AColor(0.82f, 0.9f, 1.f) : AColor::WHITE);
    for (const auto& line : lines) {
        if (shown == 0) break;
        // by characters, not bytes: a Cyrillic letter cut in half is drawn as a replacement sign
        const std::u32string chars = line.toUtf32();
        const size_t take = std::min(shown, chars.size());
        const AString part = AString::fromUtf32(std::u32string_view(chars).substr(0, take));
        shown -= take;
        render.string({ pos.x + fs.size, y }, part, fs);
        y += lh;
    }
}
