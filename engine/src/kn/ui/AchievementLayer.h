#pragma once

#include <AUI/ASS/ASS.h>
#include <AUI/Common/ATimer.h>
#include <AUI/View/AViewContainer.h>

#include <chrono>
#include <deque>

#include "kn/Story.h"

namespace kn::ui {

/**
 * @brief The «получено достижение» cards (kn::achievement): the achievement's plate at the bottom of the screen, the
 * same achievementPlate as on the «Концовки» screen of the main menu (icon, title, description). It fades in, stays a
 * few seconds and fades out; cards that come together are shown one after another.
 * @details A layer over the whole window that never takes a click: the page under the card still turns.
 */
class AchievementLayer : public AViewContainer {
public:
    static constexpr std::chrono::milliseconds FADE { 300 };
    static constexpr std::chrono::milliseconds HOLD { 4500 };

    /// `bottom`: how high above the window's bottom edge the card stands (the quick menu strip is under it).
    AchievementLayer(ass::Font font, AMetric bottom);

    void show(Achievement achievement);

    /// The card on screen now, if any (tests, aui-remote).
    [[nodiscard]] const AOptional<Achievement>& current() const noexcept { return mCurrent; }

    bool consumesClick(const glm::ivec2& pos) override { return false; }

    /// A card begins to fade in: its sound goes with it, not with the call (queued cards wait for their turn).
    emits<> cardShown;

private:
    using Clock = std::chrono::steady_clock;

    ass::Font mFont;
    AMetric mBottom;
    std::deque<Achievement> mQueue;
    AOptional<Achievement> mCurrent;
    Clock::time_point mStart;
    _<AView> mCard;
    _<ATimer> mTimer;   // runs only while a card is on screen

    void next();
    void tick();
};

}   // namespace kn::ui
