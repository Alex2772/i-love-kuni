#include "AchievementPlate.h"

#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AText.h>

#include "kn/Lang.h"
#include "kn/ui/CoverView.h"

#include <array>

using namespace declarative;
using namespace ass;

namespace kn::ui {

_<AView> plateText(const ass::Font& font, AString text, AColor color, AMetric size, AMetric above) {
    return AText::fromString(std::move(text)) AUI_OVERRIDE_STYLE {
        font, FontSize { size }, TextColor { color }, ATextAlign::LEFT, Expanding { 1, 0 }, Margin { above, 0, 0, 0 } };
}

_<AView> unlockRateText(const ass::Font& font, unsigned percent) {
    return plateText(font, formatText(tr("Открыто у {0}% игроков"), std::array<long long, 1> { percent }),
                     AColor(0.7f, 0.76f, 0.84f), 11_pt, 4_dp);
}

_<AView> achievementPlate(const ass::Font& font, const Achievement& a, bool got, AOptional<unsigned> percent) {
    constexpr auto ICON = 64_dp;
    _<AView> icon = got ? _<AView>(_new<CoverView>(a.icon, 0.f) AUI_OVERRIDE_STYLE { FixedSize { ICON, ICON } })
                        : Centered { Label { "?" } AUI_OVERRIDE_STYLE { font, FontSize { 26_pt }, TextColor { AColor(1.f, 1.f, 1.f, 0.6f) } } }
                              AUI_OVERRIDE_STYLE { FixedSize { ICON, ICON }, BackgroundSolid { AColor(0.22f, 0.24f, 0.27f) } };
    _<AViewContainer> text = Vertical {
        plateText(font, got ? tr(a.title) : tr("Скрытое достижение"), got ? AColor::WHITE : AColor(1.f, 1.f, 1.f, 0.6f), 14_pt),
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Margin { 0, 0, 0, 12_dp } };
    if (got) {
        text->addView(plateText(font, tr(a.description), AColor(0.7f, 0.76f, 0.84f), 11_pt));
    } else if (!a.hint.empty()) {
        text->addView(plateText(font, tr(a.hint), AColor(1.f, 1.f, 1.f, 0.4f), 11_pt));
    }
    if (percent) text->addView(unlockRateText(font, *percent));
    // a 1px frame around the icon: CoverView paints all of itself, so the frame is the background of a 1px padding
    _<AView> framed = Vertical { icon } AUI_OVERRIDE_STYLE { Padding { 1_px }, BackgroundSolid { AColor(1.f, 1.f, 1.f, 0.35f) } };
    return Horizontal {
        Centered { framed },
        Centered { text } AUI_OVERRIDE_STYLE { Expanding { 1, 0 } },
    } AUI_OVERRIDE_STYLE {
        Expanding { 1, 0 }, Padding { 8_dp }, Margin { 3_dp, 0 },
        BackgroundSolid { got ? AColor(0.16f, 0.2f, 0.26f) : AColor(0.12f, 0.13f, 0.15f) } };
}

}   // namespace kn::ui
