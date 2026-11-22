#include "AchievementLayer.h"

#include <AUI/Layout/AVerticalLayout.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ASpacerExpanding.h>

#include "kn/ui/AchievementPlate.h"

using namespace declarative;
using namespace ass;

namespace kn::ui {

AchievementLayer::AchievementLayer(ass::Font font, AMetric bottom) : mFont(std::move(font)), mBottom(bottom) {
    setLayout(std::make_unique<AVerticalLayout>());
    setExpanding();
}

void AchievementLayer::show(Achievement achievement) {
    mQueue.push_back(achievement);
    if (!mCurrent) next();
}

void AchievementLayer::next() {
    removeAllViews();
    mCard = nullptr;
    if (mQueue.empty()) {
        mCurrent.reset();
        if (auto timer = std::exchange(mTimer, nullptr)) timer->stop();
        return;
    }
    mCurrent = std::move(mQueue.front());
    mQueue.pop_front();

    mCard = Centered {
        // as wide as the screen allows, up to 380dp (a phone held upright is narrower)
        Vertical { achievementPlate(mFont, *mCurrent, true) } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, MaxSize { 380_dp, {} } },
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Padding { 0, 16_dp, mBottom, 16_dp } };
    mCard->setOpacity(0);

    addView(_new<ASpacerExpanding>());
    addView(mCard);

    mStart = Clock::now();
    emit cardShown;
    if (!mTimer) {
        mTimer = _new<ATimer>(std::chrono::milliseconds(16));
        connect(mTimer->fired, this, [this] { tick(); });
        mTimer->start();
    }
}

void AchievementLayer::tick() {
    const auto age = Clock::now() - mStart;
    if (age >= FADE + HOLD + FADE) {
        next();
        return;
    }
    const auto fraction = [](Clock::duration d) { return std::chrono::duration<float>(d) / std::chrono::duration<float>(FADE); };
    float opacity = 1;
    if (age < FADE) opacity = fraction(age);
    else if (age >= FADE + HOLD) opacity = 1 - fraction(age - FADE - HOLD);
    mCard->setOpacity(std::clamp(opacity, 0.f, 1.f));
    redraw();
}

}   // namespace kn::ui
