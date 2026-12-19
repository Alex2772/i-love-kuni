#pragma once

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include "kn/EditorHint.h"
#include <cmath>
#include <vector>

namespace kn {

/// Whose eyes the reader sees through (docs/MECHANICS.md §1): chapters are Papik's, interludes are Kuni's.
/// Set by `chapter({ .pov = ... })` and kept by every page until the next chapter card.
enum class Pov { PAPIK, KUNI };

/// Who plays a minigame (kn::minigame), as the history log signs its card: the player (the fourth wall, a Windows 95
/// card «(Игрок)», the tarot), Kuni, the player playing for her (her night-blue card «(Куни)», the tic-tac-toe), or Papik
/// (a paper card «(Папик)», the clicker: the point of view stays his).
enum class MinigameBy { PLAYER, KUNI, PAPIK };

/// Kind of text box. Decides the bubble shape and font.
enum class BubbleKind { SPEECH, WHISPER, THOUGHT, SHOUT, NARRATION, SFX };

/**
 * Where the author wants a text box in its panel (a third of the panel by each axis), when the place says something:
 * low in a corner reads as pressed down, high over the head as dominating, a thought at the panel edge as an aside.
 * AUTO lets the placer decide. The reading order is still a hard rule: a spot that breaks it is ignored as much as
 * needed, and Story.BubblesAppearInMangaOrder fails if it can't be kept. See docs/STORY_API.md «Пузыри».
 */
enum class Spot { AUTO, TOP_RIGHT, TOP, TOP_LEFT, RIGHT, CENTER, LEFT, BOTTOM_RIGHT, BOTTOM, BOTTOM_LEFT };

/// Procedural panel effects.
enum class Fx { FOCUS, DOTS, RAIN, SPARKLE, VIGNETTE, DARK, FLASH, HEARTS,
                SWEAT,    // manpu: sweat drops beside the head (the head is taken at the panel's centre)
                VEIN,     // manpu: the anger mark (a red «#») above the head
                GLOOM,    // manpu: dark vertical hatching hanging from the top of the panel (shock, dread, gloom)
                SHAKE,    // VN: the picture jitters and settles (only for the first moments after it appears)
                GLITCH,   // VN: sliced, shifted layers with a red fringe (the same: short, then still)
                CROSSED }; // the frame is struck through, as a locked option (docs/MECHANICS.md §2): what did not happen

/// How a page replaces the previous one. TURN is the manga page turn; the other two are for the VN mode (`vn()`).
enum class Transition {
    TURN,        // page turn left to right
    CUT,         // instantly (a VN line on the same screen, or the manga page cutting into VN)
    SLIDE_DOWN,  // the old page slides down off the screen, the new one is already under it
    FADE,        // the screen goes to black, the new page comes up out of it: time has passed (kn::page(Transition::FADE));
                 // `--dump` puts a black page before it, the readers see the jump
};

/// Colour grading of panel art: MONO for flashbacks, SEPIA for papik's past.
enum class Tone { NONE, MONO, SEPIA };

/// Point in fractions of the parent (panel or image), 0..1.
struct Point {
    float x = 0.5f, y = 0.5f;
};

/// Rectangle in fractions of the page, 0..1. Page is vertical, 1:1.5.
struct Rect {
    float x = 0, y = 0, w = 1, h = 1;
};

/// Corners of a panel inside its rectangle (fractions of the rectangle): a panel can be a quadrilateral, as in manga
/// (a diagonal gutter, a trapezoid). The default is the rectangle itself.
struct Quad {
    Point tl { 0, 0 }, tr { 1, 0 }, br { 1, 1 }, bl { 0, 1 };
    [[nodiscard]] bool isRect() const noexcept {
        auto same = [](Point a, Point b) { return std::abs(a.x - b.x) < 1e-3f && std::abs(a.y - b.y) < 1e-3f; };
        return same(tl, { 0, 0 }) && same(tr, { 1, 0 }) && same(br, { 1, 1 }) && same(bl, { 0, 1 });
    }
    [[nodiscard]] Point operator[](size_t i) const noexcept { return i == 0 ? tl : i == 1 ? tr : i == 2 ? br : bl; }
    Point& at(size_t i) noexcept { return i == 0 ? tl : i == 1 ? tr : i == 2 ? br : bl; }
};

/**
 * The frame the author set by hand in `--edit` where the story computes it (a helper that takes the rect as a parameter,
 * a constant shared by many pages): only the given fields replace what the code gave. `--edit` writes it itself:
 * `meiChat(0.22f, 0.34f, chat); retouch({ .focus = Point { 0.27f, 0.46f }, .zoom = 2.69f });` after a plain call, or
 * `co_await publish(...).retouch({ ... })` on a scene (Scene::retouch). See docs/STORY_API.md «--edit».
 */
struct Retouch {
    int panel = 0;   // Scene::retouch: which panel of the scene, 0 = its first; kn::retouch: always the last panel
    AOptional<Rect> rect;
    AOptional<Quad> quad;
    AOptional<Point> focus;
    AOptional<float> zoom;
};

/// How a panel is framed: what `--edit` writes back.
struct Framing {
    Rect rect;
    Quad quad;
    Point focus;
    float zoom = 1.f;
};

/// `--edit` only: who called the code that made a panel, to write a drag back where the values come from (the call of a
/// helper that takes them as parameters). `frames`: the raw stack of panel() (resolved by kn::edit::callersOf only when
/// a write needs it); `awaits`: where each scene of the running chain was co_awaited, innermost first ("file:line:col").
struct CallStack {
    std::vector<void*> frames;
    std::vector<AString> awaits;
};

// ---------------------------------------------------------------------------------------------------------------------
// What the GameView renders. Built by the Director while the story coroutine runs; UI-agnostic.

struct Bubble {
    BubbleKind kind = BubbleKind::SPEECH;
    AString speaker;   // cast id; empty for narration/sfx
    AString text;
    AOptional<Point> at;   // explicit placement (panel fractions)
    Spot spot = Spot::AUTO;   // preferred region of the panel; the placer keeps the reading order
    AString speakerName;   // shown in the history log
    bool join = false;     // merged into the previous balloon of the panel: one outline, the two read as one cloud
    AOptional<float> width;   // box width in panel widths; empty = fitted to the text
    AString target;        // cast id the tail points to; empty = the speaker
    bool noTail = false;   // no tail at all (a balloon that belongs to nobody in the picture)
    AOptional<Point> tailAt;   // the tail points at this place of the panel (panel fractions) instead of a head
    AString origin;        // "story/src/story/01_meeting/04_dare/Dare.cpp:15": where the line was written (for `--edit`)
    AOptional<Point> storyAt;   // `at` as the story code gave it, before a drag: `--edit` finds the branch of a ternary by it
    size_t seq = 0;        // reading order on the page (across panels): how many text boxes the page had before this one
    AString key;           // a text with numbers counted at run time: the Russian template ("{0} {0:кадр|кадра|кадров}"); `text` is it formatted
    std::vector<long long> args;   // the numbers of `key` (kn::formatText)
};

/// A sound or music call of the story on the page, in the order of the text boxes (`--edit` lists and deletes them).
struct Cue {
    enum class Kind { SOUND, MUSIC, STOP_MUSIC, LOOP } kind = Kind::SOUND;
    AString id;       // sound / track; a loop: "intro + loop"
    size_t seq = 0;   // the number of text boxes the page had when it was called: it plays before the box with this `seq`
    AString origin;   // where it was called (for `--edit`)
};

/// What a monitor or a phone in the panel art shows. The art has an empty screen (`- screen:` in docs/art), the
/// engine draws this on it, so the text can be translated.
/// CARD: the face of a tarot card (the art is an empty card): `lines[0]` the numeral on top, `title` the name,
/// `lines[1..]` the keywords, written on the paper under the card (always upright); `reversed` turns the writing on the
/// card upside down.
/// EDITOR and TERMINAL are opaque monitor screens; NOTEBOOK is handwriting on paper in the art: no plate, no line numbers,
/// ink in the manga font (reader wave 3, full-w3-B #3: the diary page under an opaque dark editor plate); `~~word~~` in a
/// NOTEBOOK line is struck through (ch1 «~~хозяину~~ мне»), so a correction is text and is translated with its line
/// (the art has a blank page, the engine writes)
/// CHAT is a messenger window on a phone or a laptop: `title` the contact in the header bar, `notifications` the
/// messages (the contact's own name is not repeated over them); a message with no `from` that is not `mine` is a grey status line («печатает…», «заблокирован»). A
/// person's chat drawn as a terminal read as a terminal (full-w9 programmer: Mei's chat in monospace with a cursor).
/// VIDEOS is a video site on a laptop: `title` the site in the header bar, `notifications` the videos, one row each:
/// `image` the thumbnail, `text` the title, `from` the channel (ch5 «ютуб на двоих»: the three channels to choose from
/// were three lines of an editor).
enum class ScreenKind { EDITOR, TERMINAL, PHONE, CARD, NOTEBOOK, CHAT, VIDEOS };

/// A message on a PHONE or CHAT screen. `mine`: his own message, on the right, as in every messenger (full-w9
/// programmer: his «приду» to Barsuk sat on the left like an incoming one). `from` is the name line over the text,
/// drawn when not empty («Kuni~»: to whom he wrote).
struct Notification {
    AString from;
    AString text;
    bool mine = false;
    AString image;   // CHAT: a photo message (image id), drawn in a 4:3 card above `text` (empty text = the photo alone)
    AString time;    // when it came («01:12»): small and grey at the right of the name line; empty = not shown
    bool operator==(const Notification&) const = default;
};

/// His own message on a PHONE or CHAT screen.
inline Notification mine(AString text) { return { .text = std::move(text), .mine = true }; }

struct Screen {
    ScreenKind kind = ScreenKind::EDITOR;
    AString title;                            // EDITOR: tab name; PHONE: time on the lock screen; CHAT: the contact
    AString date;                             // PHONE: the date over the clock, small, as on an iPhone lock screen (empty = none)
    std::vector<AString> lines;               // EDITOR, TERMINAL, NOTEBOOK; "#" starts a heading in EDITOR
    std::vector<Notification> notifications;  // PHONE, CHAT; VIDEOS: the videos
    AString button;                           // PHONE: grey template-reply button at the bottom (empty = none)
    bool cursor = true;                       // text cursor
    int rows = 10;                            // text size: this many lines fill the screen
    bool reversed = false;                    // CARD: the card is upside down: the art and the writing on it
    int cursorLine = -1;                      // line with the cursor (at its end); -1 = the last one. The screen
                                              // scrolls so that this line is visible
    bool operator==(const Screen&) const = default;
};

struct Layer {
    AString image;   // image id
    Point pos { 0.5f, 1.f };
    float h = 0.9f;
    bool flip = false;
    bool anchorCenter = false;
    AString as;   // cast id: bubble tails of this character point here
};

/// VN: the game «lags» over this screen (kn::lag()). The timings are the engine's (kn::draw::VN_LAG_*).
struct Lag {
    AString face;   // image id: the distorted face that flashes when the lag ends
    Point facePos;  // where it is drawn instead of the sprite (as Layer::pos / h)
    float faceH = 1.f;
};

/// Fog over a part of the art (kn::fog): steam on a mirror. kn::interact with gesture::Wipe rubs it off.
struct Fog {
    Rect zone;            // fractions of the image
    bool wiped = false;   // the player has rubbed it off
};

/// The optional glossy reward art of a full-page card. Paths are pack-relative stems.
struct DepthCardArt {
    AString resource;   // colour, _depth and _normal
    AString fallback;   // public illustration when the extra pack is absent
};

struct Panel {
    Rect rect;
    Quad quad;   // the shape inside `rect`
    AString bg;   // image id, empty = white
    Tone tone = Tone::NONE;
    Point focus;
    float zoom = 1.f;
    bool border = true;
    bool vn = false;       // VN screen (kn::vn()): full-bleed background, one sprite and a text box at the bottom with the latest line
    bool silent = false;   // a picture beside another panel: bubbles go to the nearest earlier panel that is not silent
    bool clear = false;    // see PanelArgs
    bool ignoreValidationErrors = false;   // see PanelArgs
    std::vector<Layer> layers;
    std::vector<AString> flicker;   // VN: images that replace the first layer for 20..50 ms, now and then (kn::vn())
    int nameDecay = 0;              // VN: how far the speaker's name plate is corrupted (0 intact .. 3 gone), see kn::garbleName
    AOptional<Lag> lag;             // VN: the screen hangs while its first line is typed (kn::lag())
    std::vector<Fx> fx;
    Point head;   // where the head is in the panel (fractions): SWEAT and VEIN are drawn beside it, see `fx(Fx, Point)`
    std::vector<Bubble> bubbles;
    AOptional<Screen> screen;
    AOptional<Rect> screenArea;   // where the screen is in the art (fractions of the image), instead of the art's `- screen:`
    AOptional<Quad> screenCorners;   // its four corners (fractions of the image), in perspective: wins over screenArea
    AString screenOrigin;         // where the first screen() of the panel was called (for `--edit`)
    AOptional<Fog> fog;           // kn::fog
    AOptional<DepthCardArt> depthCard;

    AString origin;   // "story/01_meeting/04_dare/Dare.cpp:15": where panel() was called (for --dump)
    Framing story;    // the frame as the code of the panel() line gave it, before a retouch and a drag (`--edit`)
    AString retouchOrigin;   // where a kn::retouch / Scene::retouch reframed it (`--edit` writes the next drag there)
    int sceneOrdinal = 0;    // how many panels the running scene made before this one (Retouch::panel)
    CallStack callers;       // `--edit` only

    /// The panel is the whole manga page: one picture from edge to edge. A VN screen (`vn`) is full-bleed too, but it is
    /// a screen of the engine, not a page the author laid out.
    [[nodiscard]] bool wholePage() const noexcept {
        return rect.x <= 0.01f && rect.y <= 0.01f && rect.w >= 0.99f && rect.h >= 0.99f && !vn;
    }

    /// The author checked this panel by eye (owner, 2026-11-29): a whole page (wholePage()) or one marked
    /// `.ignoreValidationErrors`. The story checks of layout and art (story/tests) skip it; guard:
    /// CheckedByAuthor.EveryLayoutCheckSkipsThem.
    [[nodiscard]] bool checkedByAuthor() const noexcept { return ignoreValidationErrors || wholePage(); }
};

struct Page {
    std::vector<Panel> panels;
    AOptional<AString> chapterTitle;   // chapter card instead of panels
    AString chapterSubtitle;
    Pov pov = Pov::PAPIK;
    Transition transition = Transition::TURN;   // how the page replaces the previous one
    bool blank = false;      // left empty on purpose (kn::blankPage): a pause the reader turns through
    bool minigame = false;   // a page of a minigame (kn::minigame): not in `--dump`; the history log folds its pages into one card
    std::vector<Cue> cues;   // sounds and music called while the page was built (only ones with a source position)
    EditorToggles toggles;   // `--edit` only: the facts of the story as they stand on this page (kn/EditorHint.h)
    std::vector<EditorHint> hints;   // `--edit` only: why the story is on this road (kn/EditorHint.h); the game never reads them

    /// The classic VN mode (docs/chapters/05n-edge.md): the page is one VN screen, not a manga page.
    [[nodiscard]] bool isVn() const noexcept {
        return !panels.empty() && panels.front().vn && !chapterTitle;
    }
};

}   // namespace kn
