#include "kn/ui/EditToolbar.h"

#include <AUI/ASS/ASS.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/AButton.h>
#include <AUI/View/AForEachUI.h>
#include <AUI/View/ALabel.h>

using namespace declarative;
using namespace ass;

namespace kn::ui {

EditToolbar::EditToolbar() {
    setContents(Vertical {
        AUI_DECLARATIVE_FOR(row, *rows, AVerticalLayout) {
            auto line = Horizontal {
                Label { row.title } AUI_OVERRIDE_STYLE { FontSize { 8_pt }, TextColor { AColor::WHITE }, Margin { 0, 6_dp, 0, 0 } },
            } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp }, Padding { 2_dp, 6_dp } };
            for (const auto& tool : row.tools) {
                auto button = _new<AButton>(tool.label) AUI_OVERRIDE_STYLE {
                    FontSize { 8_pt },
                    Padding { 2_dp, 8_dp },
                    TextColor { tool.active ? AColor(0.1f, 0.1f, 0.1f) : tool.enabled ? AColor::WHITE : AColor(0.5f, 0.5f, 0.5f) },
                    BackgroundSolid { tool.active ? AColor(1.f, 0.6f, 0.1f) : AColor(0.2f, 0.2f, 0.24f, 0.95f) },
                };
                button->setEnabled(tool.enabled);
                connect(button->clicked, this, [this, tool] { emit picked(tool); });
                line->addView(button);
            }
            return line;
        },
    } AUI_OVERRIDE_STYLE { BackgroundSolid { AColor(0.08f, 0.08f, 0.1f, 0.82f) } });
}

}   // namespace kn::ui
