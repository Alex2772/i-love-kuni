#pragma once

/// Folder `common/`: scenes shared by several folders. Owned by the architecture (docs/STORY_ARCH.md); change only
/// with care, every interlude may call these.
#include "story/events/Common.h"

namespace story {

/**
 * @brief Interludes: Kuni opens his notes at night and may write ■■■■ there, again and again.
 * @details Every write counts one use of the name (`L.name.count`). At `Thresholds::banNameCount` — the 🚫 «БАН»
 * pseudo-ending, it never returns then. Call it from any interlude where she is near his phone, at most once per
 * interlude. Needs a panel on the page for her first thought; every write is a page of its own: what she typed on the
 * screen of his floating phone (inv3/phone_air, she is invisible there).
 */
kn::Scene<> nameInHisNotes(Ledger& L);

}   // namespace story
