#pragma once

/// Folder `tarot/`: the tarot minigame («Расклад»). It is cosmetic: once in the story (chapter 2, it cannot be skipped) and
/// then from the main menu; its pages are not in `--dump` and the history log folds them into one card. Randomness: only `kn::roll`, the cards are written into
/// the save (docs/STORY_API.md «Миниигры»).
#include "story/events/Tarot.h"

#include <kn/Story.h>

#include <span>

namespace story {

/// Where the minigame plays: «after» is the music to return to when it ends (empty: silence, the next scene sets its own).
struct TarotArgs {
    AString after;
    /// A reading started from the main menu («Расклад от Куни»): no Papik, one reading and no «ещё расклад».
    bool solo = false;
    /// After a reading, before the music returns: the player's dialog «расклад можно получить в главном меню». Only the
    /// first reading of the story (tarotCh2) asks.
    bool offerMenu = false;
};

/// 2.4б: she found the deck in her room, he doesn't believe in it. The only reading in the story, it cannot be skipped.
kn::Scene<tarot::Result> tarotCh2(TarotArgs args);

/// The reading from the main menu (the button appears after the first one in the story, `kn::unlock("tarot")`): just
/// Kuni and the player, one spread, then back to the menu. Sandbox `tarot_menu`.
kn::Scene<> tarotMenu();

/// Kuni's first line in `tarotMenu`: one of these, a new one (`kn::roll`) every time the reading is opened (TarotTest).
std::span<const AStringView> tarotMenuGreetings();

/// The player's dialog after the first story reading: the reading is always in the main menu from now on.
kn::Scene<> tarotOfferMenu();

/// The minigame itself: the question, the spread, the reading.
kn::Scene<tarot::Result> tarotPlay(TarotArgs args);

}   // namespace story
