// A lettered SFX is drawn turned (kn::layout::SFX_TILT): the left end of a long word goes below its straight box. The
// box must hold the turned word, or the placement and the overlap checks put a balloon under it: «Куни?» hid the
// foot of the first letter of «дзынь… бряк», and it read «лзынь» (ch1/Morning, reader review rr2 p52).
#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>

#include "kn/layout/BubbleText.h"

using namespace kn;
using namespace kn::layout;

TEST(SfxTilt, TheBoxHoldsTheTurnedWord) {
    const auto fonts = BubbleFonts::load(1000.f);
    for (const AString& word : { AString("дзынь… бряк"), AString("динь"), AString("шшшшшш") }) {
        const Bubble b { .kind = BubbleKind::SFX, .text = word };
        const auto t = measureBubble(b, fonts, 900.f, 1000.f);
        ASSERT_FALSE(t.widths.empty()) << word;
        const float wordWidth = *std::max_element(t.widths.begin(), t.widths.end());
        const float straight = t.lineHeight * float(t.lines.size());
        // the bounding box of the turned text: h·cos + w·sin
        const float turned = straight * std::cos(SFX_TILT) + wordWidth * std::sin(SFX_TILT);
        EXPECT_GE(t.size.y, turned) << word << ": a balloon under the box covers the turned letters";
    }
}
