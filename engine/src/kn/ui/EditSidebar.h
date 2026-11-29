#pragma once

#include <AUI/Common/AProperty.h>
#include <AUI/Common/AVector.h>
#include <AUI/Common/AString.h>
#include <AUI/View/AScrollArea.h>
#include <AUI/View/AViewContainer.h>

#include "kn/ui/EditRow.h"

namespace kn::ui {

/**
 * @brief A side panel of `--edit` (Debug) under a title: «Page Overview» (the text boxes and sounds of the page in the order
 * of the story, the hints) at the right, «Moments» (the ticks of the story's facts) at the left.
 * @details
 * `rows` is all it shows: whoever owns the page assigns it, a click comes back as `picked`. The selected row stays in
 * sight.
 */
class EditSidebar : public AViewContainer {
public:
    explicit EditSidebar(AString title);

    AProperty<AVector<EditRow>> rows;
    emits<EditRow> picked;

    void onLayout(glm::ivec2 size) override;

private:
    _<AScrollArea> mScroll;
    _weak<AView> mSelected;
    bool mScrollToSelected = false;
};

}   // namespace kn::ui
