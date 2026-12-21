#pragma once
// Where every text box of a page is, without a window: the page is laid out in a fixed reference size (REF_WIDTH px
// wide) with fonts at their reference size, so the result depends only on the page content and the art hints, never
// on the window size, the landscape zoom or which panel is the newest. The GameView scales it to the screen; the
// story tests run the very same code on every click of every branch (story/tests/infra/StoryTest.cpp).

#include <AUI/Common/AString.h>

#include <algorithm>
#include <functional>
#include <map>
#include <vector>

#include "kn/ImageCache.h"
#include "kn/Page.h"
#include "kn/layout/BubblePlacer.h"

namespace kn::layout {

inline constexpr float PAGE_ASPECT = 1.5f;    // page height / width
inline constexpr float OFF_PANEL_TAIL = 0.025f; // the least of a tail from off the frame that shows, of the page width
inline constexpr float REF_WIDTH = 1000.f;    // reference page width the bubbles are placed in

/// Rectangle of a panel in page px (page at the origin): outer margin, gutters between panels, full-bleed.
[[nodiscard]] Box panelBox(glm::vec2 pageSize, const Panel& panel);

/// Where a cover-fitted image lands in a box (same math for drawing art and for mapping its layout hints).
struct Fit {
    glm::vec2 pos, size;
    [[nodiscard]] glm::vec2 map(glm::vec2 frac) const { return pos + frac * size; }
};
[[nodiscard]] Fit coverFit(glm::vec2 boxPos, glm::vec2 boxSize, glm::vec2 imageSize, Point focus, float zoom);

/// What the layout needs to know about an image: its size in px and the hints from `data/img/<id>.json`.
struct ArtView {
    glm::vec2 size {};
    const ImageCache::Layout* layout = nullptr;
};
/// Art by ImageCache::key (id with tone); empty if the image is missing (a placeholder is drawn, no hints).
using ArtLookup = std::function<AOptional<ArtView>(const AString& key)>;

/// Size of a text box in px for a page `pageWidth` px wide; `panelWidth` limits line wrapping.
using Measure = std::function<glm::vec2(const Bubble& bubble, float panelWidth, float pageWidth)>;

/// A tail aimed at the panel border or past it (`Say::tailAt`, prologue's OFF_PANEL): a voice from outside the frame.
[[nodiscard]] constexpr bool tailsOffPanel(const Bubble& b) {
    return b.tailAt && !b.noTail && (b.tailAt->x <= 0.f || b.tailAt->x >= 1.f || b.tailAt->y <= 0.f || b.tailAt->y >= 1.f);
}

/// A tail placed by hand (`Say::tailAt`, the editor's red handle): it ends right there, the author's decision: not cut
/// short at a face (tailStop), not a stub aimed that way (tailShape).
[[nodiscard]] constexpr bool tailByHand(const Bubble& b) { return b.tailAt && !b.noTail; }

/// A thought merged into an earlier balloon of the panel (`Say::join`). It draws no trail at all, whatever says
/// otherwise: not to the speaker's head, not to a `.tailAt` of its own, and it does not take the trail of an earlier
/// balloon of its chain the way a speech balloon does (layoutPanel). A chain of thoughts has one trail, from its first
/// cloud (owner, 2026-12-19). A `.join` on the first balloon of a panel merges nothing and takes no trail away.
[[nodiscard]] inline bool joinedThought(const Panel& p, size_t i) {
    const auto& b = p.bubbles[i];
    return i > 0 && b.join && b.kind == BubbleKind::THOUGHT;
}

/// The balloon never gets a tail: «no tail» (`Say::noTail`) or a joined thought.
[[nodiscard]] inline bool hasNoTail(const Panel& p, size_t i) { return p.bubbles[i].noTail || joinedThought(p, i); }

/// Where the tail of an off-panel voice ends (panel px): on the panel edge nearest to the box `box`, straight out of it,
/// so it leaves the frame and never points into the art or at the figure in it (reader wave 2, full-w2-A #1: the
/// prologue's «Ты меня любишь?» and «А как сделать так…» aimed at the point (1, 0.35) went up into her head). Of two
/// edges equally near, the one the author's point is on. A point past the border (x > 1, y < 0…) names the side
/// itself: the tail leaves on that side, wherever the box is. The end lies on the drawn frame of a slanted panel
/// (`quad`), not on its rectangle: past the frame the tail ran across the gutter into the next panel (rr3 p3, p16).
[[nodiscard]] glm::vec2 offPanelTail(const Box& box, glm::vec2 panelSize, Point aim, const Quad& quad = {});

/// A box of an off-panel voice and the end of its tail.
struct OffPanelVoice {
    Box box;
    glm::vec2 tip {};
};

/// `offPanelTail`, with the balloon kept off the side its tail leaves by: drawn bigger than the box
/// (kn::layout::balloonOval), the oval of a box at the border covered the end of the tail and the tail vanished, so the
/// voice from off the frame read as the girl's alone in it (readers rr4 p10, p13, p14, p20 «Ты меня любишь?»). The box
/// moves inward until at least `tail` px of the tail shows past the oval; a box the author placed (`Say::at`) stays, and
/// its tail reaches past the border instead: moved, it went onto the face beside it (prologue/Iter3 «А как сделать…»).
[[nodiscard]] OffPanelVoice offPanelVoice(Box box, BubbleKind kind, glm::vec2 panelSize, Point aim, float tail, bool placed = false, const Quad& quad = {});

struct BubbleBox {
    Box box;                     // panel px
    AOptional<glm::vec2> tail;   // speaker's head in panel px, if it is in the panel
    bool ordered = true;         // read in order (not SFX)
};

struct PanelLayout {
    Box rect;                         // page px
    std::vector<BubbleBox> bubbles;   // in script order
    std::vector<Box> avoid;           // panel px: faces, screen text, what the art needs visible
    std::map<AString, glm::vec2> heads;   // panel px: where each character's head is (what a tail can point at)
    std::map<AString, Box> faces;         // panel px: each face in the panel (faceOf), what no balloon or tail touches
};

/// The face of a head (FACE_SIDE, FACE_ABOVE): a square of FACE_SIDE of the smaller side of the art's `avoid` rect around
/// the head, the head mark at the eyes, a bit more of it below them (the mouth, the chin) than above. The rect holds the
/// hair, the hands, the torso: the whole of it took them for the face (calibrated by eye on 18 random hits). It grows
/// with the crop's zoom: a fixed share of the panel height missed the eyes of every close-up (ch7/Irina, author
/// 2026-11-21: «всё наслоилось нахуй на лица»).
inline constexpr float FACE_SIDE = 0.75f;
inline constexpr float FACE_ABOVE = 0.4f;
/// A head with no `avoid` rect of its own (a layer, two people in one rect): a square of this half side, of the panel
/// height (the engine's head margin).
inline constexpr float FACE_HALF = 0.08f;
/// A balloon touches a face when its drawn shape lies on more than this share of the face.
inline constexpr float FACE_TOUCH = 0.08f;

/// Share of `face` under the balloon of `box` as drawn: an oval of radii half the box times balloonOval's scale (bigger
/// than the box), a narration plate its box.
[[nodiscard]] float faceShare(const Box& box, BubbleKind kind, const Box& face);

/// Where a tail aimed from `box` at `target` must end so that it stays off the face it is aimed at: the point where the
/// line from the box enters the face of `faces` that holds `target`, or `target` itself when it is on no face. The renderer never
/// draws a tail past its target (ui/render/Bubbles.cpp).
/// The end never comes nearer to the box than its balloon's outline plus `minTail` px (tailShape, MIN_TAIL): a face
/// right by the balloon stopped the tail inside the oval and the tail vanished, a line of the girl in her close-up read
/// as narration (w17 a p51 «Я хочу остаться горничной…», p54 «…двенадцать»; w17 c p54, w17 e p7, p16). Its point
/// rather touches the face edge than goes missing.
/// With `panel` (its size, px) the end rather stays inside the frame too.
[[nodiscard]] glm::vec2 tailStop(const Box& box, BubbleKind kind, glm::vec2 target, const std::map<AString, Box>& faces, float minTail, glm::vec2 panel = {});

/// The least of a tail that shows past its balloon, of the page width: a speech font size. A tail that short ends
/// at the face edge rather than on the eyes (FaceZoneTest TAIL_FACE); a thought's trail gets one full circle there.
/// Half a font size drew a nub the reader did not see: her close-up line read as tailless (w22 a p51 «Я хочу остаться
/// горничной…», p54 «…двенадцать»).
inline constexpr float MIN_TAIL = 0.032f;

/// What a balloon of `kind` with half size `half` draws towards the end of its tail `to` (relative to its centre, px):
/// ui/render/Bubbles.cpp bodyOf draws it, the tests measure it.
struct TailShape {
    struct Circle {
        float at, radius;   // along `dir` from the centre
    };
    glm::vec2 dir {};
    float edge = 0;              // the oval's radius along `dir`
    float outline = 0;           // where the balloon itself ends along `dir` (a shout's spikes reach past its oval)
    float base = 0, tip = 0;     // a speech or shout tail: the triangle from `base` to `tip` along `dir`
    std::vector<Circle> trail;   // a thought: the circles of its trail

    /// How far it shows past the balloon's own outline, px: 0 is a balloon with no tail.
    [[nodiscard]] float shows() const;
};
/// `toTheEnd`: the tail runs all the way to `to` (an off-panel voice, a tail placed by hand: tailByHand); otherwise it
/// is a stub aimed there.
[[nodiscard]] TailShape tailShape(BubbleKind kind, glm::vec2 half, glm::vec2 to, float fontSize, bool toTheEnd);

/// Two clouds of one `.join` chain this far apart (of the font size, between the tips of their bumps) or nearer are
/// one outline: a core across the seam fills the pockets between the bumps. Farther apart they are a chain of clouds
/// bridged by small beads: a core across a real gap was a fat trunk that read as one more, empty cloud (w33 a p5 EN
/// «No energy because I do nothing.» → «Do nothing because no energy.»).
inline constexpr float SEAM_MERGE = 0.35f;
/// The biggest bead between two clouds of a chain, of the font size: the first circle of a trail is 0.35.
inline constexpr float SEAM_BEAD = 0.28f;

/// What joins a cloud of half size `half` to another one of its chain (half size `otherHalf`, centre at `offset` from
/// its own): ui/render/Bubbles.cpp draws it, the tests measure it. Coordinates are relative to the first cloud's centre.
struct CloudSeam {
    struct Ellipse {
        glm::vec2 center, radii;
    };
    float gap = 0;                 // between the outlines along the line of the centres, px; < 0 is an overlap
    AOptional<Ellipse> core;       // (nearly) touching: fills the seam
    std::vector<Ellipse> beads;    // apart: small circles across the gap
};
[[nodiscard]] CloudSeam cloudSeam(glm::vec2 half, glm::vec2 otherHalf, glm::vec2 offset, float fontSize);

/// The other balloons of the join chain of bubble `i` of the panel (Bubble::join: drawn as one outline with it).
[[nodiscard]] std::vector<size_t> joinChain(const Panel& p, size_t i);

/// Bubbles `i` < `j` of the panel are one cloud: every balloon after `i` up to `j` is joined (Bubble::join) to the one before.
[[nodiscard]] inline bool oneCloud(const Panel& p, size_t i, size_t j) {
    return i < j && j < p.bubbles.size() &&
           std::all_of(p.bubbles.begin() + i + 1, p.bubbles.begin() + j + 1, [](const Bubble& b) { return b.join; });
}

/// Is `at` inside the balloon of `box` as drawn (the oval of balloonOval; a narration plate, an SFX: the box)?
[[nodiscard]] bool inBalloon(const Box& box, BubbleKind kind, glm::vec2 at);

/// Does the tail from `box` to `tip`, past the balloon of `box`, run into the balloon of `other`?
[[nodiscard]] bool crosses(const Box& box, BubbleKind kind, glm::vec2 tip, const Box& other, BubbleKind otherKind);

/// The VN text box inside a VN screen of `size` px: a band at the bottom. Every line of a VN screen is shown there in
/// turn (the latest replaces the previous one), so VN bubbles all share this box and are not part of the reading order.
[[nodiscard]] Box vnTextBox(glm::vec2 size);

/// One panel of layoutPage: a panel's layout depends only on the panel itself.
[[nodiscard]] PanelLayout layoutPanel(const Panel& panel, const Measure& measure, const ArtLookup& art,
                                      float pageWidth = REF_WIDTH);

/**
 * Places the bubbles of every panel the way the game does when they appear one by one (kn::layout::append for each
 * line in script order). Deterministic: depends only on `page`, `measure` and `art`.
 */
[[nodiscard]] std::vector<PanelLayout> layoutPage(const Page& page, const Measure& measure, const ArtLookup& art,
                                                  float pageWidth = REF_WIDTH);

/**
 * The manga reading-order rule for text boxes, checked on what is on screen: inside each panel the boxes (SFX aside)
 * must be read in the order they appeared (readingOrder: highest first, level ones right to left). Panels themselves
 * are checked by panelOrderError; a box always stays in its panel, so panel order + this = the order of the page.
 * @return empty if fine, otherwise what is wrong (panel, texts, boxes).
 */
[[nodiscard]] AString bubbleOrderError(const Page& page, const std::vector<PanelLayout>& layout);

/**
 * Text boxes must not lie on top of each other and must stay inside their panel (SFX letters are art: they may cover
 * anything). Two boxes the author placed by hand (`at`) or merged into one cloud (`join`) may overlap: that is the
 * author's composition, not the engine's accident. Checked by story/tests/layout/BubbleOrderTest.cpp on every click of every branch.
 * @return empty if fine, otherwise what is wrong (without the "panel #N" prefix).
 */
[[nodiscard]] AString bubbleOverlapError(const Panel& panel, const PanelLayout& layout);

/**
 * A balloon or a caption lying on the letters of a lettered SFX: empty if none. The letters are turned by SFX_TILT, so
 * a box set under the straight box of the word still covers the low end of it («Куни?» took the foot of «д» and
 * «дзынь… бряк» read «лзынь», ch1/Morning, reader review rr2). Hand-placed boxes too: a word with a letter gone is
 * never the author's composition. Checked by story/tests/layout/BubbleOrderTest.cpp on every click of every branch.
 */
/// `lettered`: the sound is drawn in letters (a picture of the lettering, GameView::onomatopoeiaKey, is not turned).
[[nodiscard]] AString sfxCoverError(const Panel& panel, const PanelLayout& layout,
                                    const std::function<bool(const Bubble&)>& lettered = [](const Bubble&) { return true; });

/// A box of the panel that stands in the passed zone (inPassedZone) of a box shown before it: empty if none.
[[nodiscard]] AString bubbleZoneError(const Panel& panel, const PanelLayout& layout);

/// bubbleOrderError of one panel (without the "panel #N" prefix).
[[nodiscard]] AString bubbleOrderError(const Panel& panel, const PanelLayout& layout);

}   // namespace kn::layout
