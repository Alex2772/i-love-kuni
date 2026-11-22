#pragma once

#include <AUI/IO/APath.h>
#include <AUI/Common/AString.h>

namespace kn {

/// The folder data/ of the source tree (or `bin/data`): for the editor and the tests that look at the files themselves.
/// The game reads its files through the packs, kn/Resources.h.
const APath& dataDir();

/// Per-user directory for saves and unlocked endings (`KN_SAVE_DIR` overrides it).
const APath& saveDir();

/// The web build keeps saveDir() in memory: writes it out to IndexedDB (asynchronously). No-op elsewhere.
void persistSaves();

AString readTextFile(const APath& path);
void writeTextFile(const APath& path, const AString& text);

}   // namespace kn
