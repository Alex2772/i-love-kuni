#pragma once

#include <AUI/View/AView.h>

#include <chrono>
#include <functional>

namespace kn::ui {

/**
 * Black over the whole window for a fade through black (GameWindow::throughBlack): it darkens over `half`, calls
 * `onBlack` when the screen is all black (the scene changes there, unseen), then clears over `half` again. Never a
 * cross-fade: the old screen is gone before the new one shows (author, 2026-11-23). Gone when idle; while it runs it
 * takes the pointer, so nothing under it is clicked twice.
 */
class Veil : public AView {
public:
    using Clock = std::chrono::steady_clock;

    Veil();
    void through(std::chrono::milliseconds half, std::function<void()> onBlack);
    [[nodiscard]] bool running() const noexcept { return mRunning; }

    void render(ARenderContext ctx) override;
    bool consumesClick(const glm::ivec2&) override { return mRunning; }

private:
    std::function<void()> mOnBlack;
    Clock::time_point mStart {};
    std::chrono::milliseconds mHalf {};
    bool mRunning = false;
};

}   // namespace kn::ui
