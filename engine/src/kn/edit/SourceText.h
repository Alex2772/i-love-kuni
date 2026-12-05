#pragma once
// Reading the story sources for `--edit` (kn/edit/SourceEdit.cpp).

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/IO/APath.h>

namespace kn::edit {

/// The whole file; empty (with a warning in the log) if it can't be read.
[[nodiscard]] AOptional<AString> readText(const APath& path);

/// The text of 1-based `line`, without its '\n'; empty past the end.
[[nodiscard]] AString lineOf(const AString& text, int line);

}   // namespace kn::edit
