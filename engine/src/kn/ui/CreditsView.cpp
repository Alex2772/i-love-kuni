#include "CreditsView.h"

#include "kn/Lang.h"
#include "kn/ui/render/Draw.h"

#include <AUI/Render/RenderHints.h>
#include <AUI/Thread/AEventLoop.h>

#include <algorithm>

using namespace std::chrono_literals;

namespace kn::ui {
namespace {

constexpr float FADE = 0.7f;   // seconds: black in, black out, as the minigames (TicTacToeView)

// where the rows are seen, in window heights: they come up out of the dark above the bell and go dark under the top
constexpr float ENTER = 0.74f;     // a row is born here (its top)…
constexpr float SHOWN = 0.62f;     // …and is all there from here up…
constexpr float FADING = 0.16f;    // …until here…
constexpr float GONE = 0.04f;      // …and is gone here
/// Of the art as much as the window shows of it: the text stays inside its dark-going sides (EDGE), with room to spare.
constexpr float TEXT_WIDTH = 0.78f;

constexpr float LINE = 1.4f;        // a row's height, in its font sizes
constexpr float TITLE_GAP = 2.4f;   // before a section, in its font sizes
constexpr float HEADING_GAP = 1.f;  // before a part of a section

constexpr float ART_FOCUS = 0.45f;   // a window narrower than the art keeps this column of it (the bell)
constexpr float EDGE = 0.12f;        // the art's sides go dark over this much of its width


float secs(std::chrono::steady_clock::duration d) { return std::chrono::duration<float>(d).count(); }

AColor withAlpha(AColor c, float a) { return { c.r, c.g, c.b, c.a * glm::clamp(a, 0.f, 1.f) }; }

/// How much of a row whose top is at `y` (in window heights) is seen.
float seen(float y) {
    if (y > SHOWN) return (ENTER - y) / (ENTER - SHOWN);
    if (y < FADING) return (y - GONE) / (FADING - GONE);
    return 1.f;
}

}   // namespace

CreditsView::CreditsView(CreditsArgs args, std::chrono::milliseconds length, std::function<void()> onDone)
    : mArgs(std::move(args)), mLength(std::max(length, std::chrono::milliseconds(std::chrono::seconds(5)))),
      mOnDone(std::move(onDone)) {
    // not the lettering of the bubbles: the credits are not a manga page
    mFont.fontRendering = FontRendering::ANTIALIASING;
    mFont.align = ATextAlign::LEFT;
    mImages.onLoaded = [this] { redraw(); };
    if (mArgs.art) mImages.request({ ImageCache::key(AString(mArgs.art->id), Tone::NONE) });
}

float CreditsView::elapsed() const { return secs(Clock::now() - mStart); }

float CreditsView::fadeOutAt() const {
    if (mSkippedAt) return secs(*mSkippedAt - mStart);
    return secs(mLength) - FADE;
}

AString CreditsView::phaseName() const {
    const float t = elapsed();
    if (t >= fadeOutAt() + FADE) return "done";
    if (t >= fadeOutAt()) return "fade_out";
    if (t < FADE * 2) return "fade_in";
    return "roll";
}

void CreditsView::skip() {
    if (elapsed() >= fadeOutAt()) return;
    mSkippedAt = Clock::now();
    redraw();
}

void CreditsView::onPointerPressed(const APointerPressedEvent& event) {
    AView::onPointerPressed(event);
    skip();
}

float CreditsView::size(CreditsKind kind) const {
    const float h = mSetFor.y;
    switch (kind) {
        case CreditsKind::TITLE: return std::max(16.f, h * 0.044f);
        case CreditsKind::HEADING: return std::max(13.f, h * 0.031f);
        case CreditsKind::NAME: return std::max(12.f, h * 0.027f);
    }
    return 12.f;
}

void CreditsView::set(glm::vec2 view) {
    if (mSetFor == view) return;
    mSetFor = view;
    mRows.clear();
    const float width = std::min(view.x, view.y * mArtAspect) * TEXT_WIDTH;
    float y = 0;
    for (const auto& line : mArgs.lines) {
        const AString text = tr(line.text);
        float s = size(line.kind);
        mFont.size = unsigned(s);
        if (line.kind != CreditsKind::NAME) {
            // a title is one row: smaller, not broken («Спасибо / подписчикам на / Boosty» in a wide window)
            s = std::max(10.f, s * std::min(1.f, width / std::max(1.f, draw::textWidth(mFont, text))));
            mFont.size = unsigned(s);
        }
        if (!mRows.empty()) {
            if (line.kind == CreditsKind::TITLE) y += s * TITLE_GAP;
            if (line.kind == CreditsKind::HEADING) y += s * HEADING_GAP;
        }
        // greedy word wrap: a long line (a font and its license) goes on in the rows under it
        AString row;
        const auto flush = [&] {
            mRows.push_back({ .text = std::exchange(row, {}), .kind = line.kind, .size = s, .y = y });
            y += s * LINE;
        };
        if (line.kind != CreditsKind::NAME) {
            row = text;
            flush();
            continue;
        }
        for (const auto& word : text.split(' ')) {
            if (word.empty()) continue;
            const AString longer = row.empty() ? word : row + " " + word;
            if (!row.empty() && draw::textWidth(mFont, longer) > width) flush();
            row = row.empty() ? word : row + " " + word;
        }
        if (!row.empty()) flush();
    }
    mHeight = y;
}

void CreditsView::drawArt(IRenderer& render, glm::vec2 view) {
    render.rectangle(ASolidBrush { AColor::BLACK }, { 0, 0 }, view);
    if (!mArgs.art) return;
    const auto* e = mImages.get(ImageCache::key(AString(mArgs.art->id), Tone::NONE), render);
    if (!e || !e->texture) return;
    if (const float aspect = float(e->size.x) / float(e->size.y); aspect != mArtAspect) {
        mArtAspect = aspect;
        mSetFor = {};   // the rows are set again by the width of the art
    }
    // the art is as tall as the window: a narrower window keeps a column of it, a wider one has it in the middle with
    // its sides going dark into the black around it
    const glm::vec2 artSize = glm::vec2(e->size) * (view.y / float(e->size.y));
    const float x = (view.x - artSize.x) * (artSize.x > view.x ? ART_FOCUS : 0.5f);
    render.rectangle(ATexturedBrush { .texture = e->texture, .imageRendering = ImageRendering::SMOOTH }, { x, 0 }, artSize);
    if (artSize.x >= view.x) return;
    const float edge = artSize.x * EDGE;
    const AColor clear(0, 0, 0, 0);
    render.rectangle(ALinearGradientBrush { .colors = { { 0.f, AColor::BLACK }, { 1.f, clear } }, .rotation = 90_deg },
                     { x, 0 }, { edge, view.y });
    render.rectangle(ALinearGradientBrush { .colors = { { 0.f, clear }, { 1.f, AColor::BLACK } }, .rotation = 90_deg },
                     { x + artSize.x - edge, 0 }, { edge, view.y });
}

void CreditsView::drawRows(IRenderer& render, glm::vec2 view) {
    // the whole roll goes by in one play of the song: from the first row born at ENTER to the last one gone at GONE
    const float distance = (ENTER - GONE) * view.y + mHeight;
    const float top = ENTER * view.y - distance * glm::clamp(elapsed() / secs(mLength), 0.f, 1.f);
    for (const auto& row : mRows) {
        const float y = top + row.y;
        const float alpha = seen(y / view.y);
        if (alpha <= 0) continue;
        mFont.size = unsigned(row.size);
        const glm::vec2 at { (view.x - draw::textWidth(mFont, row.text)) * 0.5f, y + float(mFont.getAscenderHeight()) };
        // setColor multiplies the colour it is given into the current one: each pass gets a fresh one
        const auto pass = [&](glm::vec2 pos, AColor c) {
            RenderHints::PushColor push(render);
            render.setColor(c);
            render.string(pos, row.text, mFont);
        };
        pass(at + glm::vec2(std::max(1.f, float(mFont.size) * 0.08f)), withAlpha(AColor::BLACK, alpha * 0.8f));   // a shadow
        pass(at, withAlpha(AColor::WHITE, alpha));   // all of it white (the author): the kinds differ by size only
    }
}

void CreditsView::render(ARenderContext ctx) {
    AView::render(ctx);
    auto& render = ctx.render;
    const glm::vec2 view = getSize();
    const float t = elapsed();
    const float out = fadeOutAt();
    redraw();   // it moves all the time

    if (t >= out + FADE) {
        render.rectangle(ASolidBrush { AColor::BLACK }, { 0, 0 }, view);
        if (!std::exchange(mDoneCalled, true)) {
            // not from inside our own render: the callback replaces this overlay
            getThread()->enqueue([done = mOnDone] { done(); });
        }
        return;
    }
    if (t < FADE) {
        // the manga page is under this view: it goes dark
        render.rectangle(ASolidBrush { AColor(0, 0, 0, t / FADE) }, { 0, 0 }, view);
        return;
    }
    set(view);
    drawArt(render, view);
    drawRows(render, view);
    const float black = std::max(1.f - (t - FADE) / FADE, (t - out) / FADE);
    if (black > 0) render.rectangle(ASolidBrush { AColor(0, 0, 0, glm::clamp(black, 0.f, 1.f)) }, { 0, 0 }, view);
}

}   // namespace kn::ui
