#pragma once

#include "Story.h"

#include <map>
#include <AUI/Common/AString.h>

namespace kn {

/// All KN_SANDBOX entry points by name.
const std::map<AString, SceneFn, std::less<>>& sandboxes();

/// All KN_IMAGE declarations by id (only of images included by some linked TU).
const std::map<AString, const Image*, std::less<>>& images();

}   // namespace kn
// Kuni was here 😸
