#pragma once

#include <kn/Story.h>

/// The pictures of `99_endings/credits`: data/img/99_endings/credits/, prompts and layout hints: docs/art/99_endings/credits.md.
namespace story::img::credits {

KN_IMAGE_DIR("99_endings/credits");

KN_IMAGE(credits_bell);            // the credits roll of every ending (Credits.cpp, kn::credits): a small golden bell in the dark, the whole window
KN_IMAGE(itd_night);               // the stinger: the fox-girl at night types a message
KN_IMAGE(stinger_blush);           // the stinger: Kuni on his phone, blushing, ears up, hiding her phone; the ИТД banner
KN_IMAGE(stinger_blush_pink);      // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(stinger_blush_conf);      // CONFIDENT_LOOK twin
KN_IMAGE(stinger_blush_conf_pink);

}   // namespace story::img::credits
