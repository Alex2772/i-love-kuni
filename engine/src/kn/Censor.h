#pragma once

#include "Page.h"

#include <AUI/Common/AString.h>

namespace kn {

/**
 * @brief The text with Russian mat starred out: the letter after the first one of the obscene root becomes `*`
 *        («бля» → «б*я», «нахуй» → «нах*й», «пиздец» → «п*здец», «заебал» → «зае*ал»).
 * @details The roots: хуй (with its prefixes: на-, о-, а-, по-, ни-…), пизд, бля(дь), ёб/еб (заеб-, наеб-, уеб-…),
 *          мудак, сука. Not mat and kept: херня, жопа, говно, дебил, барсук, учебник, требует, небо.
 *          English: fuck (anywhere in a word: motherfucker), cunt, asshole, bitch, dickhead, twat («Fucking» →
 *          «F*cking»). Not obscene and kept, like херня and жопа: shit, damn, hell, crap, ass, dick.
 *          The length is kept, so the text box keeps its size and its line breaks.
 */
[[nodiscard]] AString censorProfanity(AStringView text);

/// The page with every text the player reads (text boxes, screens) passed through censorProfanity(). The art and
/// everything else is untouched.
[[nodiscard]] Page censorProfanity(Page page);

}   // namespace kn
