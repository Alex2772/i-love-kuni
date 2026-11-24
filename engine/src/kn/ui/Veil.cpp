#include "Veil.h"

#include <AUI/Platform/AWindow.h>
#include <AUI/Thread/AThread.h>
#include <glm/glm.hpp>

namespace kn::ui {

Veil::Veil() {
    setExpanding();
    setVisibility(Visibility::GONE);
}

void Veil::through(std::chrono::milliseconds half, std::function<void()> onBlack) {
    if (mRunning && mOnBlack) {
        // a second jump during the first: the scene of the first is skipped, its black goes on into the second one
        mOnBlack = std::move(onBlack);
        return;
    }
    mOnBlack = std::move(onBlack);
    mHalf = half;
    mStart = Clock::now();
    mRunning = true;
    setVisibility(Visibility::VISIBLE);
    redraw();
}

void Veil::render(ARenderContext ctx) {
    AView::render(ctx);
    if (!mRunning) return;
    const float t = std::chrono::duration<float>(Clock::now() - mStart).count() / std::chrono::duration<float>(mHalf).count();
    const float black = t < 1.f ? t : glm::clamp(2.f - t, 0.f, 1.f);
    ctx.render.rectangle(ASolidBrush { AColor(0, 0, 0, black) }, { 0, 0 }, getSize());
    if (t >= 1.f && mOnBlack) {
        // the change itself goes after this frame: the frame drawn now is the black one
        getThread()->enqueue([this, act = std::exchange(mOnBlack, {})] { act(); });
    }
    if (t >= 2.f) {
        mRunning = false;
        getThread()->enqueue([this] {
            if (!mRunning) setVisibility(Visibility::GONE);
        });
        return;
    }
    redraw();
}

}   // namespace kn::ui
