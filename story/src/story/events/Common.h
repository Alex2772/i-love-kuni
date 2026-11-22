#pragma once

/// Events that repeat through the whole game.
#include "story/Cast.h"
#include "story/events/Ledger.h"

namespace story {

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
// Interludes: she writes ■■■■ into his notes at night (closes the «🚫 БАН» hole, docs/STORY_ARCH.md).
// Scene: common/NameHim.cpp `nameInHisNotes(L)`. At 13 uses — the 🚫 «БАН» pseudo-ending.

struct NameWrite {   // «■■■■» into his notes
    static constexpr int names = 1;
};
struct NameLeave {};   // close the notes
using NameHim = std::variant<NameWrite, NameLeave>;

// Kuni's art from the inv5 cabinet on: the pink hair ends stay if she kept them (Moment::PINK_HAIR, docs QA.md #1 «А»).
// Every image with a `<id>_pink` twin in docs/art is used only through here: ArtContinuity.PinkHairTwinsGoThroughHair.
inline const kn::Image& hair(const Ledger& L, const kn::Image& base, const kn::Image& pink) {
    return L.moments.has(Moment::PINK_HAIR) ? pink : base;
}

// Her art from Глава 9 8.1 on: her own look (Moment::CONFIDENT_LOOK, only at high self) × the cabinet hair. A picture
// without a pink twin passes itself for `pink` (and `conf` for `confPink`). ArtContinuity.ConfidentTwinsGoThroughLook.
inline const kn::Image& look(const Ledger& L, const kn::Image& base, const kn::Image& pink, const kn::Image& conf,
                             const kn::Image& confPink) {
    return L.moments.has(Moment::CONFIDENT_LOOK) ? hair(L, conf, confPink) : hair(L, base, pink);
}

// The music of her own look: where she is self-confident (Moment::CONFIDENT_LOOK), Глава 10 and the epilogue's
// «Выход в IRL» play her cheeky `swagger` (tools/music/aggro.py, on the author's hum) instead of the scene's own track.
inline AStringView confidentMusic(const Ledger& L, AStringView usual) {
    return L.moments.has(Moment::CONFIDENT_LOOK) ? AStringView("swagger") : usual;
}

}   // namespace story
