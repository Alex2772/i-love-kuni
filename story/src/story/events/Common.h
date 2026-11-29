#pragma once

/// Events that repeat through the whole game.
#include "story/Cast.h"
#include "story/events/Ledger.h"

namespace story {

// ---------------------------------------------------------------------------------------------------------------------
// Kuni's death is decided: `L.apply(KuniDied {})` the moment it is (a pick, a threshold, his notes read), long before the
// ending that shows it. What it does and which endings need it: events/KuniDies.cpp.

struct KuniDied {
    static constexpr bool dead = true;
};

// ---------------------------------------------------------------------------------------------------------------------
// His reaction to ■■■■ (docs/MECHANICS.md §6). One per chapter 2–7, only while `L.name.playing()`.
// Each reaction counts one use of the name. Two silences in a row — she stops.

struct NameExplode {   // «НЕ НАЗЫВАЙ МЕНЯ ТАК»
    static constexpr NameStyle nameStyle = NameStyle::EXPLODE;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct NamePlay {   // «окей, кошатина»
    static constexpr NameStyle nameStyle = NameStyle::PLAY;
    static constexpr Delta delta { .papikBondToKuni = +1, .kunisCharacterDevelopment = +1 };
};
struct NameSilent {   // «…ты чё, не бесишься? заболел?»
    static constexpr NameStyle nameStyle = NameStyle::SILENT;
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
using NameReaction = std::variant<NameExplode, NamePlay, NameSilent>;

// ---------------------------------------------------------------------------------------------------------------------
// Her jab and his three answers (EDITS «Романтическая ветка», «Дополнение от Куни»: the flirt is held by the player). Jabbing back
// counts for the night of chapter 9 (`flirt`, Thresholds::nightFlirts), waving it off gives nothing, the «как папаша» answer
// («не выражайся», «иди спать») is where `papikPerceivesKuniAsDaughter` comes from. Scenes: ch2/Banter.cpp.

struct BanterBack {   // jabs back
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct BanterWave {};   // waves it off
struct BanterDad {      // «не выражайся», «иди спать»
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = +1 };
};
using Banter = std::variant<BanterBack, BanterWave, BanterDad>;

// ---------------------------------------------------------------------------------------------------------------------
// Interludes: she writes ■■■■ into his notes at night (closes the «🚫 БАН» hole, docs/STORY_ARCH.md).
// Scene: common/NameHim.cpp `nameInHisNotes(L)`. At 13 uses — the 🚫 «БАН» pseudo-ending.

struct NameWrite {   // «■■■■» into his notes
    static constexpr int names = 1;
};
struct NameLeave {};   // close the notes
using NameHim = std::variant<NameWrite, NameLeave>;

// Kuni's art from the inv5 cabinet on: the pink hair ends stay if she kept them (Moment::KUNI_KEPT_PINK_HAIR, docs QA.md #1 «А»).
// Every image with a `<id>_pink` twin in docs/art is used only through here: ArtContinuity.PinkHairTwinsGoThroughHair.
inline const kn::Image& hair(const Ledger& L, const kn::Image& base, const kn::Image& pink) {
    return L.moments.has(Moment::KUNI_KEPT_PINK_HAIR) ? pink : base;
}

// A frame out of the scene's time: a memory (the «Помнишь?» montage, a sepia flashback), a fate of the epilogue. Its light
// is its own moment, not the scene's, so ArtContinuity.LightChangesOnlyAfterTextThatSaysSo skips it. Wrap the picture
// where it is named: `.bg = montage(img::…)`.
constexpr const kn::Image& montage(const kn::Image& frame) noexcept {
    return frame;
}

// The far end of a video call in another time zone (Mei's Singapore evening on his day): it keeps the light of its own
// clock, so the same check skips it like a montage() frame.
constexpr const kn::Image& farSide(const kn::Image& frame) noexcept {
    return frame;
}

// Her art from «Утро» 8.1 on: her own look (Moment::KUNI_SHOWED_HER_OWN_LOOK, only at high self) × the cabinet hair. A picture
// without a pink twin passes itself for `pink` (and `conf` for `confPink`). ArtContinuity.ConfidentTwinsGoThroughLook.
inline const kn::Image& look(const Ledger& L, const kn::Image& base, const kn::Image& pink, const kn::Image& conf,
                             const kn::Image& confPink) {
    return L.moments.has(Moment::KUNI_SHOWED_HER_OWN_LOOK) ? hair(L, conf, confPink) : hair(L, base, pink);
}

// The music of her own look: where she is self-confident (Moment::KUNI_SHOWED_HER_OWN_LOOK), «Утро» and the epilogue's
// «Выход в IRL» play her cheeky `swagger` (tools/music/aggro.py, on the author's hum) instead of the scene's own track.
inline AStringView confidentMusic(const Ledger& L, AStringView usual) {
    return L.moments.has(Moment::KUNI_SHOWED_HER_OWN_LOOK) ? AStringView("swagger") : usual;
}

}   // namespace story
