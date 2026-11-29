#pragma once

#include <AUI/Common/AString.h>
#include <AUI/Common/AVector.h>

namespace kn::ui {

/// A button of the `--edit` toolbar under the page.
struct EditTool {
    enum class Action { KIND, TARGET, NO_TAIL, JOIN };

    AString label;
    bool active = false;
    bool enabled = true;
    Action action = Action::KIND;
    AString id;   // KIND: the bubble kind, TARGET: who the tail points at

    bool operator==(const EditTool&) const = default;
};

/// A line of the toolbar: «тип:» and its buttons.
struct EditToolRow {
    AString title;
    AVector<EditTool> tools;

    bool operator==(const EditToolRow&) const = default;
};

}   // namespace kn::ui
