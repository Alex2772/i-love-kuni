#include "kn/ui/EditSidebar.h"

#include <AUI/ASS/ASS.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/AForEachUI.h>
#include <AUI/View/ACheckBox.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AText.h>

using namespace declarative;
using namespace ass;

namespace kn::ui {

namespace {
const AColor SELECTED { 1.f, 0.6f, 0.1f };   // as the selection on the page
const AColor CUE_TEXT { 0.55f, 0.9f, 1.f };
const AColor HINT_TEXT { 0.65f, 0.65f, 0.7f };
}   // namespace

/// Why the story is here: the whole line, wrapped; the colour tells the answer.
static _<AView> hintLine(const EditRow& row) {
    return AText::fromString(row.label) AUI_OVERRIDE_STYLE {
        FontSize { 7_pt },
        Padding { 2_dp, 6_dp },
        TextColor { row.color.valueOr(HINT_TEXT) },
        FixedSize { 204_dp, {} },
    };
}

/// A fact of the story and whether it has happened: a tick that only shows (the story is not edited from here).
static _<AView> toggleLine(const EditRow& row) {
    auto box = _new<ACheckBox>(Label { row.label } AUI_OVERRIDE_STYLE { FontSize { 7_pt }, ATextOverflow::ELLIPSIS });
    box->checked() = row.checked;
    box->setEnabled(false);
    box AUI_OVERRIDE_STYLE { Padding { 1_dp, 6_dp }, FixedSize { 204_dp, {} } };
    return box;
}

EditSidebar::EditSidebar(AString title) {
    mScroll = AScrollArea::Builder()
                  .withContents(AUI_DECLARATIVE_FOR(row, *rows, AVerticalLayout) {
                      if (row.kind == EditRow::Kind::HINT) return hintLine(row);
                      if (row.kind == EditRow::Kind::TOGGLE) return toggleLine(row);
                      _<AView> label = Label { row.label } AUI_OVERRIDE_STYLE {
                          FontSize { 8_pt },
                          Padding { 3_dp, 6_dp },
                          TextColor { row.selected ? AColor(0.1f, 0.1f, 0.1f) : row.kind == EditRow::Kind::CUE ? CUE_TEXT : AColor::WHITE },
                          BackgroundSolid { row.selected ? SELECTED : AColor(0, 0, 0, 0) },
                          ATextOverflow::ELLIPSIS,
                          FixedSize { 204_dp, {} },   // the panel without its scrollbar: a long line is cut, not scrolled
                      };
                      if (row.selected) mSelected = label;
                      connect(label->clicked, this, [this, row] { emit picked(row); });
                      return label;
                  })
                  .build() AUI_OVERRIDE_STYLE { Expanding() };

    connect(rows.changed, this, [this] { mScrollToSelected = true; });

    setContents(Vertical {
        Label { std::move(title) } AUI_OVERRIDE_STYLE { FontSize { 9_pt }, Padding { 4_dp, 6_dp }, TextColor { AColor::WHITE }, BackgroundSolid { AColor(0.2f, 0.2f, 0.26f) }, FixedSize { 220_dp, {} } },
        mScroll,
    } AUI_OVERRIDE_STYLE {
        BackgroundSolid { AColor(0.08f, 0.08f, 0.1f, 0.82f) },
        Padding { 0 },
        Expanding(),
    });
    setFixedSize({ int(AMetric(220_dp).getValuePx()), 0 });
}

void EditSidebar::onLayout(glm::ivec2 size) {
    AViewContainer::onLayout(size);
    if (!mScrollToSelected) return;
    mScrollToSelected = false;
    if (auto selected = mSelected.lock()) mScroll->scrollTo(selected);
}

}   // namespace kn::ui
