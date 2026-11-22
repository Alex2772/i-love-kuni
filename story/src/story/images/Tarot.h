#pragma once

#include <kn/Story.h>

/// Tarot minigame. Files: data/img/tarot/, prompts and layout hints: docs/art/tarot.md.
namespace story::img::tarot {

KN_IMAGE(tarot, table);       // her desk under the east window: the deck, a candle, he stands sceptically at the side
KN_IMAGE(tarot, table_solo);  // the same frame without him: she talks to the player alone (the reading itself)
KN_IMAGE(tarot, card_back);   // the back of a card (the cards on the table before they are turned)
KN_IMAGE(tarot, card_face);   // an empty card face: the frame every card_* is built in (tools/art/tarot_card.py)

// her at the desk, one frame per action of the reading (the lower panel of a beat)
KN_IMAGE(tarot, shuffle);   // shuffles the deck
KN_IMAGE(tarot, turn);      // turns one card over (one card only: the spread can be 1, 3 or 5)
KN_IMAGE(tarot, think);     // a finger on her chin over the cards
KN_IMAGE(tarot, lean);      // leans to the player over the desk, candle from below
KN_IMAGE(tarot, smile);     // a card at her cheek, eyes closed: the end of a reading

// the faces of the 22 major arcana in deck order (tarot::deck()): the picture in the frame of card_face; the numeral and
// the name are drawn by screen(CARD), the keywords under the card
KN_IMAGE(tarot, card_fool);
KN_IMAGE(tarot, card_magician);
KN_IMAGE(tarot, card_priestess);
KN_IMAGE(tarot, card_empress);
KN_IMAGE(tarot, card_emperor);
KN_IMAGE(tarot, card_hierophant);
KN_IMAGE(tarot, card_lovers);
KN_IMAGE(tarot, card_chariot);
KN_IMAGE(tarot, card_strength);
KN_IMAGE(tarot, card_hermit);
KN_IMAGE(tarot, card_wheel);
KN_IMAGE(tarot, card_justice);
KN_IMAGE(tarot, card_hanged);
KN_IMAGE(tarot, card_death);
KN_IMAGE(tarot, card_temperance);
KN_IMAGE(tarot, card_devil);
KN_IMAGE(tarot, card_tower);
KN_IMAGE(tarot, card_star);
KN_IMAGE(tarot, card_moon);
KN_IMAGE(tarot, card_sun);
KN_IMAGE(tarot, card_judgement);
KN_IMAGE(tarot, card_world);

KN_IMAGE(tarot, table_close);   // close-up (ArtDensityTest)
KN_IMAGE(tarot, table_solo_close);   // close-up (ArtDensityTest)

}   // namespace story::img::tarot
