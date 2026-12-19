#pragma once

/// Drawing helpers shared by the GameView translation units.

#include <AUI/Common/AOptional.h>
#include <AUI/Font/AFontStyle.h>
#include <AUI/Render/IRenderer.h>

#include <array>
#include <chrono>
#include <span>
#include <string_view>
#include <vector>

#include "kn/Page.h"
#include "kn/layout/PageLayout.h"
#include "kn/ui/render/Shape.h"

namespace kn::draw {

using namespace std::chrono_literals;

inline constexpr float PAGE_ASPECT = kn::layout::PAGE_ASPECT;   // height / width
inline constexpr auto TURN_DURATION = 380ms;
inline constexpr auto BUBBLE_DURATION = 180ms;
inline constexpr auto SLIDE_DURATION = 750ms;   // the manga page slides down off a VN screen
inline constexpr auto FADE_DURATION = 1500ms;   // Transition::FADE: to black, a held black, out of it
inline constexpr float FADE_OUT_PART = 0.4f;    // of FADE_DURATION going to black; as much coming out, the rest held
inline constexpr auto VN_CHAR_TIME = 14ms;      // a VN line is typed at this pace (28 ms read slow, the author halved it)
inline constexpr auto VN_FX_TIME = 700ms;       // SHAKE and GLITCH last this long, then the picture is still
inline constexpr auto VN_LAG_AFTER = 1000ms;   // kn::lag(): the line has been typed this long when the screen hangs
inline constexpr float VN_LAG_AFTER_MAX = 0.6f; // ...or this part of it, if it is shorter: it hangs mid-word, not after
inline constexpr auto VN_LAG_HOLD = 3500ms;     // the hang itself
inline constexpr auto VN_LAG_FACE = 100ms;      // then her distorted face
inline constexpr float VN_LAG_SHIFT = 0.2f;     // each frame of the hang slides a few strips right by this part of the width
inline constexpr size_t VN_LAG_STRIPS = 90;     // the hung frame is cut into this many rows of strips
inline constexpr float VN_LAG_FPS = 60.f;       // ...and they slide at this frame rate, whatever the screen's
inline constexpr auto CAMERA_DURATION = 450ms;   // landscape: glide to the next panel
inline constexpr auto TOAST_IN = 350ms;
inline constexpr auto TOAST_HOLD = 2600ms;
inline constexpr auto TOAST_OUT = 450ms;

inline const AColor INK { 0.07f, 0.07f, 0.08f };
inline const AColor PAPER { 0.98f, 0.97f, 0.95f };
inline const AColor DESK { 0.13f, 0.12f, 0.14f };

float secs(std::chrono::steady_clock::duration d);
float easeOutCubic(float t);
float easeOutBack(float t);
float rnd(size_t seed, size_t i);
std::vector<AString> wrap(const AString& text, const AFontStyle& fs, float maxWidth);

/// The width the renderer gives `text`. AFontStyle::getWidth counts a space as size·10/23 px while the renderer
/// (AFontStyle::walkString) advances by the font's own space: for Adwaita Mono 0.6 of the size, so a terminal row with
/// eight spaces was drawn ~25 px wider than measured and ran past the screen (reader wave 2, full-w2-E #9).
/// Never less than getWidth: what fits by this width fits as drawn, and layouts measured by getWidth stay as they are.
[[nodiscard]] float textWidth(const AFontStyle& fs, AStringView text);

/// A broken word keeps at least this many letters on the line and carries at least this many to the next one.
inline constexpr size_t MIN_HYPHEN_HEAD = 2;
inline constexpr size_t MIN_HYPHEN_TAIL = 3;
/// May `word` be broken with a hyphen before its character `at` (head = [0, at))? Between syllables (a consonant stays
/// with the vowel after it, «й», «ь», «ъ» stay with the letter before), each part a syllable of
/// MIN_HYPHEN_HEAD/MIN_HYPHEN_TAIL letters at least.
[[nodiscard]] bool canHyphenate(std::u32string_view word, size_t at);
/// How good a break of `word` before `at` is, best first; wrap() takes the best kind that fits. Empty: never there.
enum class Break {
    OWN_HYPHEN,       // «крепко-|крепко»: the word's own hyphen
    SYLLABLE,         // canHyphenate: «креп-ко», «рас-скажу»
    BEFORE_CLUSTER,   // canHyphenate, but a vowel before two consonants: «кре-пко»
    LETTERS,          // no syllable fits: cut by letters, two or more carried
    LAST_LETTER,      // one letter carried, never punctuation alone («было-» / «?»)
};
[[nodiscard]] AOptional<Break> breakKind(std::u32string_view word, size_t at);
/// Lines of wrap() and the worst break it had to make (empty: no word was broken).
struct Wrapped {
    std::vector<AString> lines;
    AOptional<Break> worst;
};
[[nodiscard]] Wrapped wrapRated(const AString& text, const AFontStyle& fs, float maxWidth);
std::vector<glm::vec2> ellipse(glm::vec2 c, glm::vec2 r, int n = 48, float wobble = 0.f, size_t seed = 0);
void fillEllipse(IRenderer& render, const ABrush& brush, glm::vec2 c, glm::vec2 r);
void fillTriangle(IRenderer& render, const ABrush& brush, glm::vec2 a, glm::vec2 b, glm::vec2 c);
bool isBackgroundFx(kn::Fx fx);
/// Rectangle outline of `width` px drawn inside the rect. IRenderer::rectangleBorder of the GL renderer draws only the
/// top and the right edges (GL_LINES over the quad's index buffer), so this fills four strips instead.
/// Fills a quadrilateral (a polygon panel); used as the mask of its art.
void fillQuad(IRenderer& render, const ABrush& brush, const std::array<glm::vec2, 4>& q);
/// Outline of a convex quadrilateral, `width` px drawn inside it (like strokeRect).
void strokeQuad(IRenderer& render, const ABrush& brush, const std::array<glm::vec2, 4>& q, float width);
/// Corners of a panel on screen: `r` is its rectangle on screen, the quad is in fractions of it.
std::array<glm::vec2, 4> quadPoints(glm::vec2 pos, glm::vec2 size, const kn::Quad& q);
void strokeRect(IRenderer& render, const ABrush& brush, glm::vec2 pos, glm::vec2 size, float width);

/// The set lines of a text box (GameView::BubbleLayout) as bubbleText draws them.
struct TextLines {
    std::span<const _<IRenderer::IPrerenderedString>> lines;
    std::span<const float> widths;
    float lineHeight = 0;
    const AFontStyle& font;
    glm::vec2 size {};   // the box: narration starts its lines at its left edge
};
/// The lines of a box of `kind`, centred on the current origin. A lettered SFX is turned by kn::layout::SFX_TILT and gets
/// a white stroke under its black letters, every line the same: the ink colour of a line must not leak into the stroke
/// of the next one (IRenderer::setColor multiplies), or the 2nd line of the English «KNOCK KNOCK» came out dark on the
/// dark arch (w24 b p. 114).
void bubbleText(IRenderer& render, kn::BubbleKind kind, const TextLines& text);

/// The ink of a balloon's outline for its font size.
[[nodiscard]] constexpr float balloonStroke(float fontSize) { return fontSize * 0.09f < 1.5f ? 1.5f : fontSize * 0.09f; }
/// The outline and the fill of a box of `b`'s kind, `half` its half size around the origin, the tail to `tailTo`
/// (relative to the centre, px; none: no tail): the balloons of the pages (GameView::drawBubble), for a box that stands
/// alone (the arena of the clicker, kn::ui::ClickerView). Draw it with drawShape, its lines with bubbleText.
[[nodiscard]] ShapeTexture balloon(IRenderer& render, const kn::Bubble& b, float fontSize, glm::vec2 half, AOptional<glm::vec2> tailTo);
/// A box comes up as the pages' do: drops in from a little above it and grows, `appear` 0..1 (of BUBBLE_DURATION). The
/// origin is moved to its `center`, the transform and the colour set: draw it around {0, 0} under a RenderHints::PushState.
void popIn(IRenderer& render, glm::vec2 center, glm::vec2 size, float appear);

/// Where a cover-fitted image lands in a box (shared with the bubble layout, kn/layout/PageLayout.h).
using kn::layout::Fit;
using kn::layout::coverFit;

}   // namespace kn::draw
