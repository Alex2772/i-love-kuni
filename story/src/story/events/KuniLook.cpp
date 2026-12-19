// Kuni's appearance (docs/MECHANICS.md): the cabinet's pink hair ends and her own look from «Утро».
// Scenes name the plain picture, and the engine shows its worn twin (`<id>_pink`, `<id>_conf`, `<id>_conf_pink`).
#include "story/events/Ch6.h"
#include "story/events/Ch7.h"

namespace story {

namespace {
constexpr AStringView PINK = "_pink";   // the same frame with the pink ends
constexpr AStringView CONF = "_conf";   // the same frame in her own look (06_finale/03_morning/conf_kitchen is the canon)
}   // namespace

// «оставь» / «в следующий раз спроси»: the ends stay pink for the rest of the story
KN_ON(memory::cabinet::HairKeep) { kn::wear(PINK); }
KN_ON(memory::cabinet::HairAskFirst) { kn::wear(PINK); }

// «Утро»: her own clothes from here on.
KN_ON(finale_act::morning::OwnLook) { kn::wear(CONF); }

// the ledger and the pictures agree: a moment set past these events (`L.moments.add`) would leave her blue in a pink story
KN_ON(EndingReached) {
    if (L.moments.has(Moment::KUNI_KEPT_PINK_HAIR) != kn::wearing(PINK)) {
        kn::invariantBroken("KUNI_KEPT_PINK_HAIR in the ledger and the pink pictures disagree: set it with its event");
    }
    if (L.moments.has(Moment::KUNI_SHOWED_HER_OWN_LOOK) != kn::wearing(CONF)) {
        kn::invariantBroken("KUNI_SHOWED_HER_OWN_LOOK in the ledger and her own look disagree: set it with finale_act::morning::OwnLook");
    }
}

}   // namespace story
