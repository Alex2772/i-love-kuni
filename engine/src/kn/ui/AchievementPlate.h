#pragma once

#include <AUI/ASS/ASS.h>
#include <AUI/Common/AOptional.h>
#include <AUI/View/AView.h>

#include "kn/Story.h"

namespace kn::ui {

/// A left-aligned line of text carrying its whole style: an AUI_OVERRIDE_STYLE on the result would replace it (the text
/// would go black on a dark plate).
_<AView> plateText(const ass::Font& font, AString text, AColor color, AMetric size, AMetric above = 0);

/// Global unlock rate displayed below an ending or achievement.
_<AView> unlockRateText(const ass::Font& font, unsigned percent);

/**
 * @brief A Steam-like achievement plate: the square icon on the left («?» until it is got), the title and the
 * description. The same plate is the «Концовки» screen of the main menu and the in-game «получено достижение» card
 * (AchievementLayer).
 */
_<AView> achievementPlate(const ass::Font& font, const Achievement& a, bool got, AOptional<unsigned> percent = std::nullopt);

}   // namespace kn::ui
