#pragma once

#include <AUI/Common/AProperty.h>
#include <AUI/Common/AVector.h>
#include <AUI/View/AViewContainer.h>

#include "kn/ui/EditTool.h"

namespace kn::ui {

/**
 * @brief The strip of `--edit` under the page (Debug): the buttons of the selected text box.
 * @details
 * `rows` is all it shows (empty: no height at all); a click comes back as `picked`.
 */
class EditToolbar : public AViewContainer {
public:
    EditToolbar();

    AProperty<AVector<EditToolRow>> rows;
    emits<EditTool> picked;
};

}   // namespace kn::ui
