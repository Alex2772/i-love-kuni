// English is never hyphenated (draw::canHyphenate): a box narrower than its widest word grows to that word. A box
// grown exactly to it still cut the word by letters: «INCONVENIE-NT» (prologue/Name, `.width` 0.575, reader review rr3 p30).
#include <gtest/gtest.h>

#include "kn/Lang.h"
#include "kn/layout/BubbleText.h"

using namespace kn;
using namespace kn::layout;

TEST(EnglishNoCut, AFixedNarrowWidthKeepsWordsWhole) {
    const auto fonts = BubbleFonts::load(1000.f);
    const Lang was = lang();
    setLang(Lang::EN);
    for (auto kind : { BubbleKind::THOUGHT, BubbleKind::SPEECH, BubbleKind::NARRATION }) {
        for (float width = 0.05f; width < 0.7f; width += 0.0125f) {
            const Bubble b { .kind = kind, .text = "See? Even the cat's inconvenient. Learn from him.", .width = width };
            for (const auto& line : measureBubble(b, fonts, 450.f, 1000.f).lines) {
                EXPECT_FALSE(line.endsWith("-")) << "width " << width << ": «" << line << "»";
            }
        }
    }
    setLang(was);
}
