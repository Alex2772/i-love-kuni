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
 * screen of his floating phone (02_world/03_interlude3/phone_air, she is invisible there).
 */
kn::Scene<> nameInHisNotes(Ledger& L);

/// Irina's kitchen at night, the resignation she does not send (common/IrinaNights.cpp): chapter 8 after «Пять минут»
/// (types, erases, the report wins) and chapter 10 after the pie (stability against Saturdays). The night she sends it
/// is chapter 11 (05_beforeparty/02_irina/Irina.cpp). Workshop route only: elsewhere her job and her dream are never set up.
kn::Scene<> irinaNightDraft();
kn::Scene<> irinaNightStability();

}   // namespace story
