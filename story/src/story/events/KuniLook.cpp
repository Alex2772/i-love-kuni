// Everything about how Kuni looks from some point on (docs/MECHANICS.md): the cabinet's pink hair ends, her own look from
// «Утро» 8.1, and the music that goes with it. A scene names the plain picture (`.bg = img::one_shirt::easel`) and the plain
// track; the engine shows the twin (`<id>_pink`, `<id>_conf`, `<id>_conf_pink`, docs/art) and plays her track.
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

// «Утро» 8.1 on the road to 🐾: her own clothes from here on, and her cheeky `swagger` (tools/music/aggro.py, on the
// author's hum) where «Утро» and the epilogue's «Выход в IRL» play their calm tracks
KN_ON(finale_act::morning::OwnLook) {
    kn::wear(CONF);
    kn::retheme({ .from = "morning", .to = "swagger" });
    kn::retheme({ .from = "night_code", .to = "swagger" });
}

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
