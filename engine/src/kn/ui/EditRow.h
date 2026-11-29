#pragma once

#include <AUI/Common/AColor.h>
#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>

#include <cstddef>

namespace kn::ui {

/// A row of the `--edit` side panel.
struct EditRow {
    enum class Kind {
        BUBBLE,   // a text box of the page, in the order of the story; a click selects it
        CUE,      // a sound or music call of the page, among the boxes where it plays
        TOGGLE,   // a fact of the story (a Moment…) and whether it has happened: a tick to look at
        HINT,     // why the story is on this road (kn::EditorHint): a line to read, not to click
    };

    AString label;
    Kind kind = Kind::BUBBLE;
    size_t panel = 0, index = 0;   // BUBBLE: its panel and index in it; CUE: `index` in Page::cues
    bool selected = false;
    bool checked = false;          // TOGGLE: it has happened
    AOptional<AColor> color;       // HINT: its own colour (empty: the dim default)

    bool operator==(const EditRow&) const = default;
};

}   // namespace kn::ui
