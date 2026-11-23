#pragma once
// Text of a box: fonts per kind, line breaks and the box size. No renderer: the story tests measure the boxes with
// the same fonts as the game (kn::layout::layoutPage needs the sizes).

#include <AUI/Font/AFontStyle.h>
#include <AUI/Common/AString.h>

#include <vector>

#include "kn/Page.h"

namespace kn::layout {

/// Fonts of the text boxes in data/fonts (GameConfig defaults to them; the story tests measure with them): Heroika by
/// Namikus, SIL OFL 1.1 (data/fonts/Heroika-LICENSE.txt). A shout is set in the bold.
inline constexpr const char* DEFAULT_BUBBLE_FONT = "Heroika-Regular.otf";
inline constexpr const char* SHOUT_BUBBLE_FONT = "Heroika-Bold.otf";
/// Monospace of the screens and the terminal: Adwaita Mono, SIL OFL 1.1.
/// not MONO_FONT: wingdi.h #defines that one
inline constexpr const char* MONOSPACE_FONT = "AdwaitaMono-Regular.ttf";

/// Lettered SFX are drawn turned by this angle (radians, counter-clockwise on screen). The box of an SFX is the box of
/// the turned word: the left end of a long word goes below its straight box, and a balloon placed under that box hid
/// the foot of the first letter («дзынь… бряк» read «лзынь», ch1/Morning, rr2).
inline constexpr float SFX_TILT = 0.12f;

/// A font of data/fonts by its file name (kn/Resources.h).
[[nodiscard]] _<AFont> loadFont(AStringView file);

struct BubbleFonts {
    AFontStyle speech, whisper, shout, sfx;   // narration and thoughts use `speech`

    /// Sizes for a page `pageWidth` px wide (the same proportions as the game uses).
    void scale(float pageWidth);
    [[nodiscard]] static BubbleFonts make(const _<AFont>& font, const _<AFont>& shoutFont, float pageWidth);
    /// DEFAULT_BUBBLE_FONT and SHOUT_BUBBLE_FONT.
    [[nodiscard]] static BubbleFonts load(float pageWidth);
    [[nodiscard]] const AFontStyle& of(BubbleKind kind) const;
};

struct BubbleText {
    std::vector<AString> lines;
    std::vector<float> widths;
    float lineHeight = 0;
    glm::vec2 size {};   // with the padding of the balloon
};

/// The oval a balloon is drawn as (ui/render/Bubbles.cpp): radii of half its box times `scale`, less `inset` font
/// sizes where the dips between a cloud's bumps cut in. `scale` 0: not an oval (a narration box, an SFX).
struct BalloonOval {
    float scale = 0, inset = 0;
};

[[nodiscard]] constexpr BalloonOval balloonOval(BubbleKind kind) {
    switch (kind) {
        case BubbleKind::THOUGHT: return { .scale = 1.08f, .inset = 0.3f };   // bumps of 0.55 sizes 1.7 bumps apart: the dips are 0.26 in
        case BubbleKind::SHOUT: return { .scale = 1.05f };
        case BubbleKind::SPEECH:
        case BubbleKind::WHISPER: return { .scale = 1.1f };
        default: return {};
    }
}

/// Padding around the text inside a box of `kind`.
[[nodiscard]] glm::vec2 bubblePadding(BubbleKind kind, float fontSize);

/// Breaks the text into balanced lines (manga boxes are narrow columns) and measures the box.
[[nodiscard]] BubbleText measureBubble(const Bubble& b, const BubbleFonts& fonts, float panelWidth, float pageWidth);

/// The same lines in another font size: the size of the box (on screen the fonts may be smaller than the reference).
[[nodiscard]] BubbleText remeasure(const Bubble& b, const std::vector<AString>& lines, const AFontStyle& fs);

}   // namespace kn::layout
