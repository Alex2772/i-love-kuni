#pragma once

/**
 * @file
 * @brief Authoring API for story scenes. The only engine header a scene needs.
 * @details
 * Deliberately light (no AUI includes): story TUs are small and many, so they must compile fast.
 * See docs/STORY_API.md.
 */

#include "Race.h"
#include "Clicker.h"
#include "MusicCue.h"
#include "TicTacToe.h"
#include "Page.h"
#include "Scene.h"

#include <algorithm>
#include <chrono>
#include <coroutine>
#include <functional>
#include <source_location>
#include <AUI/Common/AString.h>
#include <AUI/Common/AStringView.h>
#include <AUI/Common/AVector.h>
#include <AUI/Common/SharedPtrTypes.h>
#include <type_traits>
#include <variant>
#include <vector>

class AView;
template <typename T>
class AFuture;   // <AUI/Thread/AFuture.h>: included by the scenes that write a ClickerSequel, not by every story TU

namespace kn {

/// Non-null-by-convention reference that can be a member of an aggregate with a default (`.bg = img::prologue::room`).
template <typename T>
struct Ref {
    const T* ptr = nullptr;
    Ref() = default;
    Ref(const T& t) : ptr(&t) {}   // NOLINT(google-explicit-constructor): designed for `.field = object`
    explicit operator bool() const noexcept { return ptr != nullptr; }
    const T* operator->() const noexcept { return ptr; }
};

// ---------------------------------------------------------------------------------------------------------------------
// Text boxes

/// Awaitable: shows a text box and waits for a click.
struct [[nodiscard]] Line {
    Bubble bubble;
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h);
    void await_resume() const noexcept {}
};

/// Awaitable: waits for a click with no new text box, so the page that is up is looked at (a picture that sets up the
/// choice right after it: without the wait the options cover it at once). A panel left without text and followed by a
/// panel on another row needs none: the Director stops on it by itself (Director::holdPassedPanel).
struct [[nodiscard]] Beat {
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h);
    void await_resume() const noexcept {}
};
inline Beat beat() { return {}; }

/// Awaitable: a page turned to nothing, waits for a click. A pause in the reading: a few of them in a row, and the
/// page after lands as a punchline (ch2/List: she snatches the phone back, two blank pages, «забирай телефон, ловкач»).
struct [[nodiscard]] BlankPage {
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h);
    void await_resume() const noexcept {}
};
inline BlankPage blankPage() { return {}; }

struct Say {
    AString text;
    BubbleKind kind = BubbleKind::SPEECH;
    AOptional<Point> at;   // explicit placement instead of auto layout (panel fractions, bubble center)
    Spot spot = Spot::AUTO;   // preferred region of the panel (auto placement inside it, reading order kept)
    bool join = false;        // merge with the previous balloon into one outline (place the two touching: `at`)
    AOptional<float> width;   // box width in panel widths (set by `--edit`); empty = fitted to the text
    AString target;           // cast id the tail points to (set by `--edit`); empty = the speaker
    bool noTail = false;      // no tail
    AOptional<Point> tailAt;  // the tail points at this place of the panel (panel fractions; set by `--edit`)
    /// The numbers counted at run time: `text` is then a template of kn::formatText («{0} {0:кадр|кадра|кадров}»), it is
    /// the key of the English table, so one translation serves every number («{0} {0:frame|frames}»).
    std::vector<long long> args;
};

using Where = std::source_location;   // the call site: `--edit` writes the position back there

/// A cast member. Declare once as `inline constexpr kn::Character kuni { .id = "kuni", .name = "Куни" };`
struct Character {
    AStringView id;
    AStringView name;   // shown in "<name> это запомнит."

    Line operator()(AString text, Spot spot = Spot::AUTO, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .spot = spot }, where);
    }
    Line operator()(Say say, Where where = Where::current()) const;
    /// Placed by hand: `at` is the center of the box in panel fractions (0..1), the author's decision.
    Line operator()(AString text, Point at, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .at = at }, where);
    }
    /// The same with the box width (in panel widths) fixed by hand.
    Line operator()(AString text, Point at, float width, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .at = at, .width = width }, where);
    }
    Line whisper(AString text, Point at, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::WHISPER, .at = at }, where);
    }
    Line whisper(AString text, Point at, float width, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::WHISPER, .at = at, .width = width }, where);
    }
    Line think(AString text, Point at, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::THOUGHT, .at = at }, where);
    }
    Line think(AString text, Point at, float width, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::THOUGHT, .at = at, .width = width }, where);
    }
    Line shout(AString text, Point at, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::SHOUT, .at = at }, where);
    }
    Line shout(AString text, Point at, float width, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::SHOUT, .at = at, .width = width }, where);
    }
    Line whisper(AString text, Spot spot = Spot::AUTO, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::WHISPER, .spot = spot }, where);
    }
    Line think(AString text, Spot spot = Spot::AUTO, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::THOUGHT, .spot = spot }, where);
    }
    Line shout(AString text, Spot spot = Spot::AUTO, Where where = Where::current()) const {
        return (*this)(Say { .text = std::move(text), .kind = BubbleKind::SHOUT, .spot = spot }, where);
    }
};

/// Narrator's rectangular box.
Line narrate(AString text, Spot spot = Spot::AUTO, Where where = Where::current());
Line narrate(AString text, Point at, Where where = Where::current());
Line narrate(AString text, Point at, float width, Where where = Where::current());

/// Huge outlined sound-effect letters over the panel.
Line sfx(AString text, Where where = Where::current());
Line sfx(AString text, Point at, Where where = Where::current());
/// The letters wrapped to `width` of the panel (a share, as Say::width): a long word stacks instead of spanning the frame.
Line sfx(AString text, Point at, float width, Where where = Where::current());

// ---------------------------------------------------------------------------------------------------------------------
// Art

/// Story image: `data/img/<id>.{webp,png,jpg}`, id is `<folder>/<name>`, the folder of the scenes that show it
/// (`03_memory/02_locked/key`, story/src/story/README.md). Declare with KN_IMAGE so ids are checked by the compiler.
/// Prompts, generator settings and layout hints (where the subject is, where each character's head is) live in
/// `docs/art/*.md`, not in code; `tools/art/generate.py` turns them into the files and their `<id>.json` sidecars.
struct Image {
    AStringView id;
};

/// A story picture cropped to a frame of any shape (a card of the menu, an icon): `focus` (image fractions) stays in the
/// middle of the frame as far as the picture allows; `zoom` > 1 takes a closer part of it, as Panel::zoom does.
struct Cover {
    Image image;
    Point focus;
    float zoom = 1;
};

/// His own photo on a CHAT screen: the picture the panels showed, sent.
inline Notification minePhoto(const Image& photo) { return { .mine = true, .image = AString(photo.id) }; }

/// Someone's photo on a PHONE or CHAT screen, `from` the sender, on the left as every incoming message. A photo is a
/// picture, never a «[фото: …]» line (Story.ChatPhotosArePictures).
inline Notification photo(AString from, const Image& photo) { return { .from = std::move(from), .image = AString(photo.id) }; }

namespace detail {
const Image& registerImage(AStringView dir, AStringView name);
}

/**
 * @brief The folder of the pictures declared below it in the same namespace (once per `Images.h`).
 * @details
 * ```cpp
 * namespace story::img::locked {
 * KN_IMAGE_DIR("03_memory/02_locked");
 * KN_IMAGE(key);   // img::locked::key, data/img/03_memory/02_locked/key.webp
 * }
 * ```
 * The namespace is the folder's slug without its number, so renumbering a folder changes this one line only.
 */
#define KN_IMAGE_DIR(dir) inline constexpr char kImageDir[] = dir

/// A picture of the folder named by KN_IMAGE_DIR above it.
#define KN_IMAGE(name) inline const ::kn::Image name = ::kn::detail::registerImage(kImageDir, #name)

/**
 * @brief From now on every picture is shown as its `<id><suffix>` twin wherever one is declared (story/events/KuniLook.cpp:
 * the cabinet's pink ends, her own look).
 * @details Suffixes stack, the one worn last first in the name: wear("_pink") then wear("_conf") shows `<id>_conf_pink`,
 * else `<id>_conf`, else `<id>_pink`, else `<id>`. A picture named with a worn suffix already (the cabinet's mirror before
 * her answer) is shown as named. Panels, layers, flickers and gesture frames all go through it. It is part of the story's
 * state: reset with it, rebuilt by the replay. Outside a running story (a unit test applying an event) it does nothing.
 */
void wear(AStringView suffix);
[[nodiscard]] bool wearing(AStringView suffix);

/// From now on `music(from)` plays `to` (her own look: «Утро» plays her `swagger`). Reset and replayed like wear().
struct Retheme {
    AStringView from;
    AStringView to;
};
void retheme(Retheme r);

// ---------------------------------------------------------------------------------------------------------------------
// Page layout

/// New page (page turn animation). Everything of the previous page disappears.
/// `page(Transition::FADE)`: days pass between the two pages (docs/STORY_API.md «Затемнение»): the old page goes to black,
/// the new one comes up out of it, like a minigame; `--dump` shows the black as a page of its own.
void page(Transition enter = Transition::TURN);

struct PanelArgs {
    Rect rect;         // page fractions; lay panels edge to edge, the engine adds gutters
    Quad quad;         // corners inside `rect` (fractions of it): a polygon panel; the default is the rectangle
    Ref<Image> bg;     // empty = white panel
    Point focus;       // image point kept in the center when cropping
    float zoom = 1.f;
    Tone tone = Tone::NONE;
    bool border = true;   // false = full-bleed
    bool silent = false;  // no bubbles here: they go to the nearest earlier panel (screen()/fx()/layer() still target this one)
    bool clear = false;   // a transparent panel: no paper, no border, only what is drawn in it (a cut-out, a layer, a sound);
                          // it may lie a little over the panel before it (kn::layout::CLEAR_OVERLAP), never more
    bool ignoreValidationErrors = false;   // the author checked this panel by eye: every story check of layout and art skips it (Panel::checkedByAuthor, as a whole-page panel)
    AOptional<DepthCardArt> depthCard;   // full-page interactive card
};
void panel(PanelArgs args, std::source_location where = std::source_location::current());

/// Reframes the last panel with what the author set by hand in `--edit`, where the panel comes from a plain helper that
/// computes it (`meiChat(0.22f, 0.34f, chat); retouch({ .focus = Point { 0.27f, 0.46f }, .zoom = 2.69f });`). `--edit`
/// writes it right after the call; a scene helper takes Scene::retouch instead. `Retouch::panel` is ignored here.
void retouch(Retouch r, std::source_location where = std::source_location::current());

/**
 * @brief The classic visual-novel mode: the only place where the manga breaks (docs/chapters/05n-edge.md).
 * @details
 * `vn()` starts a VN screen: a full-window background, one sprite and a text box at the bottom that prints the latest
 * line letter by letter (a click finishes the line, the next click shows the next one). Lines are ordinary
 * `kuni("...")` / `narrate("...")` calls, choices are ordinary `choice()` (shown as a VN menu), effects are `fx()`.
 * Call `vn()` again to change the background or the sprite: that is a cut, not a page turn. `page()` returns to the
 * manga. Panel bubbles of a VN screen are not placed by the manga layout, so the reading-order checks skip them.
 */
struct VnArgs {
    Ref<Image> bg;
    Point focus;
    float zoom = 1.f;
    Ref<Image> sprite;                    // one character sprite, bottom-center by default
    Point spritePos { 0.5f, 1.f };
    float spriteH = 0.9f;
    Ref<Character> as;                    // the sprite's character: the name plate shows it
    Tone tone = Tone::NONE;
    Transition enter = Transition::CUT;   // SLIDE_DOWN: the previous page slides down and reveals this screen
    /// Pictures that replace the sprite for 20..50 ms, a random one every 50..200 frames (the engine then redraws all the
    /// time, not on events): distorted twins of the sprite, the horror of «На краю контекста».
    std::vector<Ref<Image>> flicker;
    /// How much of the name plate is lost (0 = intact, 1 = some letters rot, 2 = mojibake, 3 = the name is gone):
    /// she forgets who she is as her name leaves the context window. See `garbleName`.
    int nameDecay = 0;
};
void vn(VnArgs args, std::source_location where = std::source_location::current());

struct LayerArgs {
    Ref<Image> image;
    Point pos { 0.5f, 1.f };   // anchor in panel fractions (bottom-center of the sprite by default)
    float h = 0.9f;            // sprite height in panel heights
    bool flip = false;
    bool center = false;       // anchor is the sprite center instead of bottom-center
    Ref<Character> as;         // bubble tails of this character point to this layer
};
void layer(LayerArgs args);

struct LagArgs {
    Ref<Image> face;                // a distorted twin of the sprite (cutout of the same framing)
    Point facePos { 0.5f, 2.3f };   // the face over the whole screen: the close-up framing of the twins
    float faceH = 2.3f;
};
/// The VN screen of the last vn() hangs, as if the game lagged: a moment into the typing of its first line the picture
/// freezes, strips of it slide to the right frame after frame, and the sound sticks on its last few milliseconds
/// (Audio::stutter); after VN_LAG_HOLD `face` flashes for VN_LAG_FACE and the line goes on typing. Clicks wait. Not on
/// skip, not in `--dump`: it lives in the GameView only. On a manga page it hangs the whole page as the first box of
/// the current panel pops in; `face` is not drawn there (the frozen page stays up for VN_LAG_FACE too).
void lag(LagArgs args);

void fx(Fx effect);
/// An effect tied to the head: `fx(Fx::SWEAT, Point { 0.62f, 0.4f })` puts the manpu beside the head at that place of the panel.
void fx(Fx effect, Point head);

/// Text on the screen of the current panel's art (its image needs `- screen:` in docs/art). Call again to change it:
/// the next bubble shows the new state, so typing is a series of screen() calls.
void screen(Screen s, Where where = Where::current());

/// Moves the screen of the current panel: `x, y, w, h` in fractions of the image, instead of the rectangle the art
/// declares (`- screen:` in docs/art); the art's angle stays. Written by `--edit` after the first screen() of the panel.
void screenArea(Rect area);

/// Sets the screen of the current panel by its four corners (top-left, top-right, bottom-right, bottom-left), in
/// fractions of the image: a screen the art draws in perspective or turned. Wins over screenArea() and the art's angle.
/// Written by `--edit` (dragging a corner or the round handle that turns it) after the first screen() of the panel.
void screenCorners(Quad corners);


struct ChapterArgs {
    AString title;
    AString subtitle;
    Pov pov = Pov::PAPIK;   // KUNI for the interludes: the card and the history say whose chapter it is
    bool horror = false;    // her pages of it get the bloody game menu (GameWindow::bloodyMenu), his stay calm
};

/// Switches whose eyes the following pages are seen through, for a chapter that alternates (docs/chapters/05n-edge.md:
/// Kuni's VN parts and Papik's manga parts). Call it before the `page()` / `vn()` that starts the other point of view.
void pov(Pov who);

/// Awaitable: chapter title card (a separate page), waits for a click.
struct [[nodiscard]] Chapter {
    ChapterArgs args;
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h);
    void await_resume() const noexcept {}
};
inline Chapter chapter(ChapterArgs args) { return { std::move(args) }; }

// ---------------------------------------------------------------------------------------------------------------------
// Sound

void music(AStringView id, std::source_location where = std::source_location::current());   // loops data/music/<id>.ogg: the old track fades out, then this one fades in (no cross-fade)
void stopMusic(std::source_location where = std::source_location::current());
void sound(AStringView id, std::source_location where = std::source_location::current());   // one-shot data/sound/<id>.ogg
/// `intro` once, then `loop` repeated, for as long as the reader stays on the current panel (until the next panel(),
/// page() or chapter card).
void soundLoop(AStringView intro, AStringView loop, std::source_location where = std::source_location::current());

// ---------------------------------------------------------------------------------------------------------------------
// Randomness and minigames

/**
 * @brief A random number in [0, n), the only randomness a story may use.
 * @details The number is written into the save next to the choices and returned again on replay, so loading never
 * changes it. Headless runs (tests, explore, `--dump`) get a deterministic sequence.
 */
uint32_t roll(uint32_t n);

/**
 * @brief Marks the pages of a minigame (docs/STORY_API.md «Миниигры»): `--dump` doesn't show them and the history log
 * folds them into one card named `title`: a Windows 95 «(Игрок)» one when the player plays it (`MinigameBy::PLAYER`, the
 * fourth wall), Kuni's night-blue «(Куни)» one when the player plays for her (`MinigameBy::KUNI`).
 * `minigameSeen()` is true if a minigame has begun before (call it before `minigame(true)`): the skip option of a
 * minigame is visible only then, the first one cannot be skipped.
 */
void minigame(bool on, AStringView title = {}, MinigameBy by = MinigameBy::PLAYER);
bool minigameSeen();

// ---------------------------------------------------------------------------------------------------------------------
// Consequences

/// Shows "<name> это запомнит." (or a custom text). Prefer declaring `remembers` on the event type instead.
void remember(const Character& who, AStringView customText = {});

template <typename T>
concept Remembered = requires { T::remembers; };

/**
 * @brief Shows the toasts declared by an event type:
 * ```cpp
 * struct LetHerRefuse { static constexpr auto remembers = &kuni; };
 * struct Confessed { static constexpr const kn::Character* remembers[] = { &kuni, &papik }; };
 * ```
 */
template <typename T>
void rememberEvent() {
    if constexpr (Remembered<T>) {
        using R = std::remove_cvref_t<decltype(T::remembers)>;
        if constexpr (std::is_pointer_v<R>) {
            remember(*T::remembers);
        } else {
            for (const Character* c : T::remembers) remember(*c);
        }
    }
}

/// Whose voice the options are: the buttons are styled after the speaker (docs/MECHANICS.md §2).
enum class ChoiceFrom {
    AUTO,     // by the point of view of the page: Papik's manga rectangles, Kuni's night-blue texture
    PAPIK,
    KUNI,
    PLAYER,   // the person at the keyboard (the fourth wall): a Windows 95 dialog
};

/// The tic-tac-toe minigame (kn::ticTacToe): who sits at the paper and on what.
struct TicTacToeArgs {
    /// A table with a sheet of paper on it, drawn without the game: its `- screen:` in docs/art is the sheet, the engine
    /// draws the grid, the marks and the players there.
    Ref<Image> table;
    AString opponent;   // the nick over the board (the other player, chess.com style)
    AString player;     // the nick under it: the one the player plays for (✕)
    Ref<Image> playerAvatar;   // the square picture beside that nick; empty: the initial on a coloured square
    unsigned games = 3;
};

/// The racing minigame (kn::race): the three textures of the 3D race and who races.
struct RaceArgs {
    Ref<Image> road;   // the road surface, tiled along the track (u across it, v along it)
    Ref<Image> sky;    // the space around, an equirectangular panorama (2:1)
    Ref<Image> kart;   // the paint of the karts (the bots tint it)
    Ref<Image> air;    // the rings of the air pocket: an alpha map (white = seen), u around a ring, v across it
    AString title;     // the game's name on the start screen
    unsigned laps = 3;
    AString fastAchievement;   // Achievement::id given the moment the speedometer shows kart::FAST_KMH (none: no one)
};

/// The clicker minigame (kn::clicker): who stands in the way and how hard he is to beat.
/// A frame of the foe's swing at the one who did not beat him in time (kn::clicker): shown for `hold`, `scale` times
/// his height (a raised bat makes the cutout taller, the lunge brings him closer), the name written at `nameY` of it.
struct ClickerSwing {
    Ref<Image> image;
    float scale = 1;
    float nameY = 0.34f;
    std::chrono::milliseconds hold { 150 };
};

/// Someone at the fight besides the foe (kn::clicker), a cutout over the background, placed by the engine for any window
/// shape (the background is cropped in a tall one, so nobody stands in it).
struct ClickerFigure {
    Ref<Image> image;
    // the hero's frames at each click, his punch, on the same canvas as `image` so they line up: the left fist for the left
    // mouse button or a tap on the left half of the window, the right one for the right button or the right half
    Ref<Image> hitLeft;
    Ref<Image> hitRight;
};

/// The black card a fight opens with instead of the fade (kn::clicker), on the first beat of its music (ClickerArgs::music):
/// `over` small and `title` big, red in the middle, for `hold`; then black alone for `black`; then the fight at once.
struct ClickerIntro {
    AString over = "страх";
    AString title;
    std::chrono::milliseconds hold { 2000 };
    std::chrono::milliseconds black { 500 };
};

/// A line said on the arena of a fight that is over (ClickerArena::say): by the hero or by the foe who came, in a bubble
/// over his head. A click moves on once the line has been up for `read`.
struct ClickerLine {
    enum class Who { HERO, FOE };
    Who who = Who::FOE;
    AString text;
    std::chrono::milliseconds read { 450 };
};

/// The one who comes after the foe is down (ClickerArena::land): he falls from the top of the screen as `landing`, lands
/// on the next bar of the music with `layers` and stands up as `foe`.
struct ClickerLanding {
    Ref<Image> foe;       // standing, as ClickerArgs::foe
    Ref<Image> landing;   // in the air and crouched on landing (none: `foe`)
    AVector<StemLevel> layers;
};

/// The two buttons a sequel ends with (ClickerArena::choose).
struct ClickerAnswers {
    AString fight;      // clicks::Outcome::FIGHT_ON: black at once, the story's next clicker opens with its card on the beat
    AString backDown;   // clicks::Outcome::BACK_DOWN: the fade out
};

/**
 * @brief The arena of a fight that is over, as a ClickerSequel drives it: the beaten foe has sunk, the hero stands there.
 * @details The futures resolve on the UI thread, so a sequel is a coroutine
 * written as a scene is, its pauses `co_await AThread::asyncSleep(…)`. The view owns the coroutine: closing it cancels
 * the sequel at its next co_await. The texts are the story's: the arena shows them translated (kn::tr).
 */
class ClickerArena {
public:
    virtual ~ClickerArena() = default;
    /// The fight's music ends with its end hit on the next beat (MusicGrid::end) and `id`, a layered loop
    /// (data/music/<id>.json with stems), comes in there with all its stems off.
    virtual void music(AStringView id) = 0;
    /// Cue the music's stems on its next beat, fading for `fade`. The future resolves when the fade begins;
    /// the change is cued immediately even if the caller does not await it.
    virtual AFuture<> layers(const AVector<StemLevel>& levels, std::chrono::milliseconds fade = std::chrono::milliseconds(1500)) = 0;
    /// `line` in a bubble over who says it, up until the next line or the landing; resolves on a click once it is read.
    virtual AFuture<void> say(ClickerLine line) = 0;
    /// `who` falls onto the arena; resolves once he has landed and stood up.
    virtual AFuture<void> land(ClickerLanding who) = 0;
    /// The two buttons under the line that is up; resolves with clicks::Outcome::FIGHT_ON or BACK_DOWN.
    virtual AFuture<clicks::Outcome> choose(ClickerAnswers answers) = 0;
};

/// What comes after the foe is down instead of the fade out (ClickerArgs::sequel): the boss after the boss. Started on the
/// arena at the knockout, while he sinks; the fight ends with the outcome it returns (FIGHT_ON or BACK_DOWN).
/// ```cpp
/// AFuture<clicks::Outcome> aloneLands(ClickerArena& arena) {
///     arena.music("fear_moscow_talk");
///     co_await arena.layers({ { .stem = "pulse", .level = 1 } }, 2500ms);
///     co_await AThread::asyncSleep(3s);   // he sinks, the empty arena
///     co_await arena.say({ .who = ClickerLine::Who::HERO, .text = "Почему я слышу музыку босса?" });
///     co_await arena.land({ .foe = img::not_two_days::foe_alone, .landing = img::not_two_days::foe_alone_landing });
///     co_return co_await arena.choose({ .fight = "Я ТЕБЯ УЕЕЕБУ!!", .backDown = "ладно, ты прав" });
/// }
/// ```
using ClickerSequel = std::function<AFuture<clicks::Outcome>(ClickerArena&)>;

/// A named bonus to the foe's health (ClickerArgs::hpBonuses), shown plainly before the fight: the line
/// «бонус к здоровью босса: <label> (<current>/<max>): +<hp> ХП» and the bar growing by `hp`. The story says what it is made
/// of (a bond and its ceiling), the engine only shows it and adds `hp` to ClickerArgs::stats.
struct ClickerHpBonus {
    AString label;   // «привязанность Папика к Яре»
    int current = 0;
    int max = 0;     // 0: a deed, not a scale («ночь с Ярой»): the line has no «(current/max)»
    float hp = 0;
};

/// The foe's line in the middle of the fight (ClickerArgs::taunts), in a balloon over his head: when the clock shows `at`
/// seconds left, `losing` if the player's pace would not beat him in time (kn::ui::ClickerView, ClickerArgs::paceStems),
/// `winning` if it would.
struct ClickerTaunt {
    float at = 0;
    AString losing;
    AString winning;
};

struct ClickerArgs {
    Ref<Image> background;   // the whole window behind him, nobody in it
    Ref<Image> foe;          // the foe himself, a cutout over the background: he flinches at each click
    ClickerFigure hero;      // the one who fights, in front at the bottom left, from behind (his canvas cut at the bottom)
    ClickerFigure witness;   // who watches, behind the foe on the right, full height on the floor
    AString name;            // written right over him, meme style («лень»)
    clicks::Foe stats;                     // the base; the fight starts with `hpBonuses` added
    AVector<ClickerHpBonus> hpBonuses;     // each shown and grown into the bar before the clock starts (none: straight to it)
    float damage = 12;       // a click's base = his strength (story::Strength), shown in the corner as «силы: N»; hits spread ±15%, now and then a crit
    AString giveUp = "…а, ну его";   // the button in the middle (ui::mangaButton) that lets him win
    AString beaten = "повержен!";    // over him as he sinks (the story agrees it with his name: «лень» — «повержена!»)
    float timeLimit = clicks::TIME_LIMIT;   // seconds; not beaten by then: he swings (`swing`), a smash, black: GAVE_UP
    AVector<ClickerSwing> swing;            // the frames of that swing, the last one is the blow
    AOptional<ClickerIntro> intro;          // the black card instead of the fade in
    AString music;                          // started from its beginning with the card (Audio::musicCut); the story also
                                            // calls music() with it before the fight, so saves and dumps know it. After
                                            // scored music it comes in on the beat and the card waits for it
    AVector<AString> paceStems;             // stems of `music` (`muted` in its json) up only while the player is on pace: his
                                            // clicks a second would beat the foe before the clock (the epic over a calm base)
    AVector<StemLevel> musicLayers;         // stems of `music` at another level from the card on, before the pace moves
                                            // them (the epic up at once where no pace is asked)
    AVector<ClickerTaunt> taunts;           // the foe's lines on the clock, the player on pace or not
    float reward = 0;                       // the strength a win adds to `damage`: «+N силы» flies up as he falls
    ClickerSequel sequel;                   // after the win, instead of the fade out (none: the fade out)

    /// What the fight is against: `stats` with every bonus added.
    [[nodiscard]] clicks::Foe totalStats() const {
        clicks::Foe f = stats;
        for (const auto& b : hpBonuses) f.hp += b.hp;
        return f;
    }
};

/// One line of the credits roll (kn::credits): how it is set.
enum class CreditsKind {
    TITLE,     // a section (`##` of CREDITS.md): big, a gap above it
    HEADING,   // a part of a section (`###`): smaller
    NAME,      // a line under them
};
struct CreditsLine {
    AString text;
    CreditsKind kind = CreditsKind::NAME;
    bool operator==(const CreditsLine&) const = default;
};

/// The credits roll (kn::credits): what scrolls over what, to which song.
struct CreditsArgs {
    Ref<Image> art;            // the whole window behind the text
    AString music;             // played from its start: the roll lasts exactly one play of it (data/music/<id>.ogg)
    AVector<CreditsLine> lines;
};

/// An achievement of the game: `id` is what the machine remembers (Persist::achievements), `title` and `description`
/// are shown on the card (both Russian keys of data/lang/en.txt), `icon` is its square on the «Концовки» screen of the
/// main menu. The story keeps them all in one table (story/src/story/Achievements.h).
struct Achievement {
    AStringView id;
    AStringView title;
    AStringView description;
    Cover icon;
    AStringView hint;   // under «Скрытое достижение» until it is got: points the way, never tells the answer
};

/// What an ending card says (kn::ending below, «Endings»).
enum class EndingKind { NORMAL, GOOD, BAD, TRUE_END };

struct EndingArgs {
    EndingKind kind = EndingKind::NORMAL;
    AString title;
    /// A pseudo-ending (🖼 «Камори», 🚫 «БАН»): the card is shown and unlocked, but the story is not over for the save —
    /// «Продолжить» returns to the last choice before it instead of the autosave being cleared.
    bool pseudo = false;
};

/// Achievements the engine itself gives for what the player does around the story rather than in it (the story names
/// them in its catalogue, GameConfig::machine). Each one is optional.
struct MachineAchievements {
    static constexpr unsigned REGENERATE_TIMES = 5;
    static constexpr auto IDLE = std::chrono::minutes(15);

    AOptional<Achievement> allEndings;      // every card of GameConfig::endings opened on this machine
    AOptional<Achievement> regenerate;      // one choice made REGENERATE_TIMES times, loading back to it in between
    AOptional<Achievement> skim;            // a whole chapter, card to card, passed in the skip mode
    AOptional<Achievement> idle;            // IDLE on one click of a page
    AOptional<Achievement> otherLanguage;   // the language changed in the settings in the middle of a story
    AOptional<Achievement> night;           // a chapter card of Kuni's (Pov::KUNI) shown at 03:xx of this machine's clock
    AOptional<Achievement> leftHandOnly;    // a clicker's foe beaten with the left fist alone (left button / left half of a touchscreen)

    /// `achievement` once every one of `endings` is opened on this machine (allEndings is the set of all the cards).
    struct OpenedEndings {
        Achievement achievement;
        AVector<EndingArgs> endings;
    };
    AVector<OpenedEndings> opened;
};

/// Gestures the player makes right on the art of a panel (kn::interact). Zones are fractions of the image of the panel,
/// like the hints of `data/img/<id>.json`.
namespace gesture {
/// An achievement for going on with a gesture far past what it needs (UI only: never in the save, the story does not
/// wait for it). The gesture stays live past its end while the finger keeps at it, and gives `achievement` at `at` of
/// its own measure in all: Stir — turns, Rub — strokes, Tap — taps (each tap again plays its frames again).
struct Overdo {
    float at = 0;
    Achievement achievement;
};

/// The sound of a gesture: one id (data/sound/<id>.ogg; none = silent), or a few takes of it, each time one of them at
/// random but never the same twice running: a spoon never rings the cup twice alike (the author, 2026-11-20).
struct Sound {
    AVector<AString> takes;

    Sound() = default;
    Sound(const char* id) : takes { id } {}
    Sound(std::initializer_list<AString> ids) : takes(ids) {}
};

/// Tap the thing in `zone`: the pendulum, the sugar bowl.
/// Every gesture has its `sound` (gesture::Sound), played as the hand does it, not after: what it
/// is played on is said at each one.
struct Tap {
    Rect zone;
    std::vector<Ref<Image>> frames;   // played one after another once it is tapped (the pendulum swings), then the art
    Sound sound;                      // on the tap
    AOptional<Overdo> overdo;         // tapped again while its frames play: they start over
};
/// Find the thing in `zone` yourself and tap it: the sugar bowl under her elbow. No hint where it is (the camera does not
/// zoom to it either); a tap anywhere else only ripples.
struct Find {
    Rect zone;
    Sound sound;     // once it is found
    AOptional<Achievement> firstTry;   // found with the very first tap, no miss before it (UI only)
};
/// Circles round the middle of `zone`, `turns` of them: stirring the tea.
struct Stir {
    Rect zone;
    float turns = 3;   // a key in its lock: half a turn
    /// The art as it goes round, clockwise from the top: frames[k] while the finger is in the k-th of their equal
    /// sectors (the panel's own picture may be one of them). Empty = the picture stays. Under one turn (a key) they go
    /// by how far it is turned instead, as for Rub, and the last one stays the panel's art.
    std::vector<Ref<Image>> frames;
    Sound sound;     // each half turn: the spoon on the cup; under a turn, once it is turned (the lock)
    AOptional<Overdo> overdo;   // goes on round while the finger is down: done when it is lifted
};
/// Rub `zone` to and fro: scratching behind her ear. Done when the finger has gone `strokes` times the size of the zone
/// over it, whichever way.
struct Rub {
    Rect zone;
    unsigned strokes = 6;
    /// The art as it is rubbed: frames[k] from `(k + 1) / (frames.size() + 1)` of it on. The last one stays the panel's
    /// art after the gesture: what was rubbed stays so (her eyes stay shut for the next line).
    std::vector<Ref<Image>> frames;
    Sound sound;     // each stroke
    AOptional<Overdo> overdo;   // goes on while the finger is down: done when it is lifted
};
/// Drag from `zone` along `along` (image fractions: the way and how far): the lever down, the word struck through, the
/// lid shut. Done once the finger, gone down in the zone, has gone the whole `along` that way.
struct Drag {
    Rect zone;
    Point along;
    /// As for Rub: frames[k] from `(k + 1) / (frames.size() + 1)` of the way on, the last one stays the panel's art.
    std::vector<Ref<Image>> frames;
    Sound sound;     // once the whole way is gone: the lever's clunk
    /// Snatched away at this part of the way: the hint shows the whole `along`, but the gesture is done here, a
    /// surprise (she gives him the phone and pulls it back halfway, ch2/List). The frames go by the whole way as
    /// usual, so with one frame and `snatchAt = 0.5` it is the snatch itself, and it stays the panel's art.
    /// 1 = taken the whole way.
    float snatchAt = 1.f;
};
/// Press `zone` and hold the finger on it: «подержи это». Done after `seconds` on it; let go and it waits.
struct Hold {
    Rect zone;
    float seconds = 1.5f;
    std::vector<Ref<Image>> frames;   // as for Rub, by how long it is held
    Sound sound;                      // each time the finger is put on it
};
/// Rub the fog of the panel (kn::fog) off: done when `clear` of it is wiped.
struct Wipe {
    float clear = 0.6f;
    Sound sound;     // each stroke over the glass: half the fog's width gone by the finger
};
}   // namespace gesture
using Gesture = std::variant<gesture::Tap, gesture::Find, gesture::Stir, gesture::Rub, gesture::Drag, gesture::Hold, gesture::Wipe>;

/// The gesture of a kn::interact and the panel of the page it is made on.
struct Interaction {
    Gesture gesture;
    size_t panel = 0;
    size_t option = 0;   // which of the shown options the gesture picks; the others stay buttons
};

/// How a choice is drawn. UI only: it never goes into the save, replay doesn't depend on it.
struct ChoiceStyle {
    ChoiceFrom from = ChoiceFrom::AUTO;
    /// With `ChoiceFrom::PLAYER`: the title bar of the dialog and the text above the buttons.
    AString title = "Сообщение";
    AString prompt;
    /// Full-window view behind the buttons. The window calls this only when it shows the choice.
    std::function<_<AView>()> background;
    /// Levels of the current score's stems when the options appear.
    AVector<StemLevel> musicLayers;
    /// Not buttons but the tic-tac-toe board: option `k` is «the player won `k` games» (kn::ticTacToe).
    AOptional<TicTacToeArgs> ticTacToe;
    /// Not buttons but a gesture on the art of the panel (kn::interact): its only option is «done».
    AOptional<Interaction> interact;
    /// Not buttons but the 3D race (kn::race): the one option's text guards the save, the index chosen is the result
    /// (kart::encode), any number.
    AOptional<RaceArgs> race;
    /// Not buttons but the credits roll (kn::credits): its only option is «rolled» (to the end, or skipped by a click).
    AOptional<CreditsArgs> credits;
    /// Not buttons but the clicker (kn::clicker): option `k` is clicks::Outcome `k`.
    AOptional<ClickerArgs> clicker;

    /// Option::hint of each shown option, in their order (kn::choice fills it).
    std::vector<AString> hints;
    /// `--edit` only: the lines under the page about the options, the closed ones too (Option::editorHint; kn::choice fills it).
    std::vector<EditorHint> editorHints;

    /// The tic-tac-toe, the race, the clicker or the credits: they cover the whole window, the manga page under them stays dark.
    [[nodiscard]] bool fullScreen() const noexcept { return ticTacToe || race || credits || clicker; }
    /// The index chosen is a value, not one of the options (kn::race): option 0 is its guard in the save.
    [[nodiscard]] bool indexIsValue() const noexcept { return race.hasValue(); }
};

namespace detail {
template <typename T>
struct IsVariant : std::false_type {};
template <typename... Ts>
struct IsVariant<std::variant<Ts...>> : std::true_type {};

void suspendChoice(std::vector<AString> options, std::vector<AString> crossedOut, ChoiceStyle style,
                   std::coroutine_handle<> h);
size_t takeChoice();
/// The side-panel line of one option: ✓ green (shown, with the reason), • default (shown, no reason), ✗ red (hidden).
inline EditorHint editorHintOf(const AString& text, const AString& reason, bool visible) {
    const AString why = reason.empty() ? AString {} : AString(" — ") + reason;
    if (!visible) return { AString("✗ ") + text + why, editor_hint::NO };
    if (reason.empty()) return { AString("• ") + text, std::nullopt };
    return { AString("✓ ") + text + why, editor_hint::YES };
}
/// The gesture on the current panel that picks shown option `option` (kn::interact, Option::gesture).
Interaction interactionHere(Gesture gesture, size_t option);
}   // namespace detail

template <typename V>
struct Option {
    AString text;
    V pick;
    bool visible = true;   // hidden options are not shown at all
    /// `--edit` only (the side panel): why the option is there (`visible`, green) or is not (`!visible`, red). A choice
    /// where no option has one adds no lines at all; where some do, the others are plain lines (a hidden one: red, no
    /// reason). The game never reads it.
    AString editorHint;
    bool crossedOut = false;   // with visible = false: shown struck through and not pickable (the player sees the road he closed)
    /// Picked by this gesture on the art of the current panel, not by a button: the other options stay buttons under
    /// the page, ChoiceStyle::prompt over them (docs/STORY_API.md «Жесты на панели»). One such option per choice.
    AOptional<Gesture> gesture;
    /// One short line under the button: where this road leads, on the choices that cut a route (docs/MECHANICS.md §2).
    /// The narrator's words, never Kuni's. UI only, like ChoiceStyle.
    AString hint;
};

/// Awaitable: shows the options, returns `pick` of the chosen one and shows its `remembers` toasts.
template <typename V>
struct [[nodiscard]] ChoiceAwaiter {
    std::vector<Option<V>> options;
    ChoiceStyle style;
    std::vector<size_t> shown;

    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h) {
        std::vector<AString> texts, crossed;
        const bool explained = std::ranges::any_of(options, [](const auto& o) { return !o.editorHint.empty(); });
        for (size_t i = 0; i < options.size(); ++i) {
            if (explained) style.editorHints.push_back(detail::editorHintOf(options[i].text, options[i].editorHint, options[i].visible));
            if (!options[i].visible) {
                if (options[i].crossedOut) crossed.push_back(options[i].text);
                continue;
            }
            if (auto& g = options[i].gesture) style.interact = detail::interactionHere(std::move(*g), texts.size());
            shown.push_back(i);
            texts.push_back(options[i].text);
            style.hints.push_back(options[i].hint);
        }
        detail::suspendChoice(std::move(texts), std::move(crossed), std::move(style), h);
    }
    V await_resume() {
        V v = std::move(options[shown.at(detail::takeChoice())].pick);
        if constexpr (detail::IsVariant<V>::value) {
            std::visit([](const auto& alt) { rememberEvent<std::remove_cvref_t<decltype(alt)>>(); }, v);
        } else {
            rememberEvent<V>();
        }
        return v;
    }
};

/**
 * ```cpp
 * auto n = co_await choice<Night1>({
 *     { .text = "Зайти к ней", .pick = VisitedKuniRoom {} },
 *     { .text = "Ещё одну сборку", .pick = StayedCoding { .hoursLeft = 3 } },
 * });
 * ```
 * `style` is how the buttons look: `{ .from = ChoiceFrom::PLAYER, .prompt = "…" }` is the player's own dialog.
 */
template <typename V>
ChoiceAwaiter<V> choice(std::vector<Option<V>> options, ChoiceStyle style = {}) {
    return { std::move(options), std::move(style), {} };
}

/**
 * @brief The tic-tac-toe minigame (docs/STORY_API.md «Миниигры»): the screen fades out, `args.games` games are played on
 * the paper of `args.table` against a bot of a middling strength (kn::ttt::MEDIUM), the screen fades back to the manga.
 * Returns how the match ended for Kuni: more games won than lost, fewer, or as many (kn::ttt::outcome).
 * @details To the story it is one choice: the save, the replay and the walks of the tests see only its outcome, one
 * option per kn::ttt::Outcome (the moves are the UI's own, like the press of a button). Call it on a page of its own
 * inside `minigame(true, …, MinigameBy::KUNI)`: the history log folds that page into one card of hers.
 * ```cpp
 * minigame(true, "Крестики-нолики", MinigameBy::KUNI);
 * page();
 * const auto outcome = co_await ticTacToe({ .table = img::ttt::table, .opponent = "e2e4", .player = "Куни-чан" });
 * minigame(false);
 * ```
 */
ChoiceAwaiter<ttt::Outcome> ticTacToe(TicTacToeArgs args);

/**
 * @brief The clicker minigame (docs/STORY_API.md «Миниигры»): the screen fades out, `args.foe` stands over
 * `args.background` with his name on him and an HP bar, the player clicks him down (each click a
 * number off the bar, with a sound and a flinch) or presses `args.giveUp` under him, the screen fades back.
 * @details To the story it is one choice, one option per clicks::Outcome: the save, the replay and the walks of the tests
 * see only how it ended, `--dump` wins it without taking an index of its route. Call it on a page of its own inside
 * `minigame(true, …, MinigameBy::PAPIK)`: he fights, the point of view stays his.
 * ```cpp
 * minigame(true, "Лень", MinigameBy::PAPIK);
 * page();
 * const auto r = co_await clicker({ .background = img::workshop::clicker_hall, .foe = img::workshop::foe_laziness, .name = "лень" });
 * minigame(false);
 * ```
 */
ChoiceAwaiter<clicks::Outcome> clicker(ClickerArgs args);

/// Awaitable of kn::race.
struct [[nodiscard]] RaceAwaiter {
    RaceArgs args;
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h);
    kart::Result await_resume();
};

/**
 * @brief The racing minigame (docs/STORY_API.md «Миниигры»): the screen fades out, a 3D kart race in space is driven for
 * Kuni (`args.laps` laps of kn::kart::spaceTrack() against five bots, about a minute and a half), the screen fades back.
 * Returns whether she came first and how many frames were drawn (and whether they came slower than kn::kart::LAGGY_FPS).
 * @details To the story it is one choice whose index is the result (kn::kart::encode): the save and the replay know the
 * frames without racing again. `--dump` and the walks of the tests take a fixed result. Call it on a page of its own
 * inside `minigame(true, …, MinigameBy::KUNI)`, like kn::ticTacToe.
 * ```cpp
 * minigame(true, "Гонка", MinigameBy::KUNI);
 * page();
 * const auto r = co_await race({ .road = img::race::road, .sky = img::race::sky, .kart = img::race::kart });
 * minigame(false);
 * ```
 */
RaceAwaiter race(RaceArgs args);

/// Awaitable of kn::credits.
struct [[nodiscard]] CreditsAwaiter {
    CreditsArgs args;
    AString origin;   // where kn::credits was called: the music cue of the page
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h);
    void await_resume();
};

/**
 * @brief The credits roll (docs/STORY_API.md «Титры»): not a manga page and no clicks. The screen fades out, `args.art`
 * fills the window, `args.lines` scroll up over it by themselves, the screen fades back to the manga. `args.music` starts
 * with it, and the whole roll, fades included, lasts exactly one play of that track: the speed is the height to scroll
 * over the length of the music. A click (or Esc) skips the rest.
 * @details To the story it is one choice of one option (like kn::race): the save and the replay pass it at once, `--dump`
 * and the walks of the tests do not take an index of their route for it. Call it on a page of its own.
 * ```cpp
 * page();
 * co_await credits({ .art = img::credits::credits_bell, .music = "ending", .lines = creditsRoll(creditsMd()) });
 * ```
 */
CreditsAwaiter credits(CreditsArgs args, std::source_location where = std::source_location::current());

/// Steam over `zone` of the art of the current panel (fractions of the image), until kn::interact(gesture::Wipe) rubs it
/// off. Call it right after panel(): the fog is there from the first line of the panel.
void fog(Rect zone);

/// The only option of a kn::interact.
struct Interacted {};

/// Awaitable of kn::interact: a choice of one option that the gesture makes.
struct [[nodiscard]] InteractAwaiter {
    ChoiceAwaiter<Interacted> choice;
    AOptional<AString> after;   // the panel's art once it is made (gesture::Rub: its last frame)
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h) { choice.await_suspend(h); }
    void await_resume();   // the fog of a Wipe stays wiped (in the save too: the replay makes the gesture again)
};

/**
 * @brief A gesture on the art of the current panel (docs/STORY_API.md «Жесты на панели»): no buttons, the player taps,
 * stirs or wipes right on the picture, and the story goes on when it is made.
 * @details To the story it is one choice of one option, `what` its text (the replay guard of the save, never shown):
 * the save, `--dump` (which makes it at once without taking an index of `--choices`), aui-remote `game.choose` and the
 * walks of the tests see it as a plain choice. The panel needs its setup line, like any choice (Story.ChoicesHaveSetupBeat).
 * ```cpp
 * panel({ .bg = img::rain::clock_cat });
 * co_await papik(Say { .text = "А если толкнуть?", .kind = BubbleKind::THOUGHT });
 * co_await interact(gesture::Tap { .zone = { 0.45f, 0.38f, 0.18f, 0.24f } }, "маятник");
 * ```
 */
/// `prompt` («Включите чайник»): a line over the page that tells what to do; it is also the setup of the gesture
/// (Story.ChoicesHaveSetupBeat), so the panel needs no line of its own.
InteractAwaiter interact(Gesture gesture, AStringView what, AString prompt = {});

/// Lambda overload set for std::visit.
template <typename... Fs>
struct Overloaded : Fs... {
    using Fs::operator()...;
};

namespace detail {
template <typename T>
constexpr bool IS_SCENE = false;
template <typename T>
constexpr bool IS_SCENE<Scene<T>> = true;

/// The overload set lives in this frame for the whole scene: a lambda that is a coroutine itself (`-> Scene<> {
/// co_return; }`) reads its captures through `this` when it resumes, long after match() returned — with the overload
/// set as match()'s temporary that was a dangling read (a segfault in RelWithDebInfo, silent luck in Debug).
template <typename S, typename O, typename V>
S matchScene(O overloads, V variant) {
    co_return co_await std::visit(overloads, variant);
}
}   // namespace detail

/**
 * @brief Exhaustive dispatch on an event variant; a forgotten alternative is a compile error.
 * ```cpp
 * co_await match(night,
 *     [&](VisitedKuniRoom)  { return a1_room(score); },
 *     [&](StayedCoding s)   { return a1_coding(s, score); },
 *     [&](Slept) -> Scene<> { co_await narrate(score > 0 ? "Спит." : "Не спит."); });
 * ```
 * The lambdas may return scenes or be coroutines themselves, capturing by reference included.
 */
template <typename V, typename... Fs>
decltype(auto) match(V&& variant, Fs&&... fs) {
    using O = Overloaded<std::decay_t<Fs>...>;
    using R = decltype(std::visit(std::declval<O&>(), std::forward<V>(variant)));
    if constexpr (detail::IS_SCENE<R>) {
        return detail::matchScene<R>(O { std::forward<Fs>(fs)... }, std::decay_t<V>(std::forward<V>(variant)));
    } else {
        return std::visit(O { std::forward<Fs>(fs)... }, std::forward<V>(variant));
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Endings

/// kn::ending's card: EndingKind and EndingArgs are above, by MachineAchievements that names endings too.

/// Awaitable that never resumes: ending card, the ending is recorded as unlocked, back to menu.
struct [[nodiscard]] Ending {
    EndingArgs args;
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h);
    void await_resume() const noexcept {}
};
inline Ending ending(EndingArgs args) { return { std::move(args) }; }

/// An ending on the «Концовки» screen of the main menu (GameConfig::endings). Once opened, it is its title over `art`
/// and `summary` (a Russian key of data/lang/en.txt): what happened and what it was about, in a few sentences.
struct EndingCard {
    EndingArgs ending;
    Cover art;
    AStringView summary;
    AStringView hint;   // under «?» until it is opened: points the way, never tells the answer
};

/// Awaitable that never resumes: back to the main menu with no ending card and no ending recorded (a reading started from
/// the menu ends this way). The autosave stays as it was.
struct [[nodiscard]] ToMenu {
    bool await_ready() const noexcept { return false; }
    void await_suspend(std::coroutine_handle<> h);
    void await_resume() const noexcept {}
};
inline ToMenu toMenu() { return {}; }

/**
 * @brief Opens a persistent extra for every playthrough on this machine (it lives in the global storage, not in the
 * save): `unlock("tarot")` makes «Расклад от Куни» appear in the main menu (GameConfig::menuExtras). Idempotent, safe on
 * replay, `explore()` and `--dump`: the Director only reports it, the game window stores it.
 */
void unlock(AStringView id);

/**
 * @brief From here on she is sure to die on this playthrough (a 💀 ending is decided, nothing can turn it back): the game
 * menu goes bloody (GameWindow::bloodyMenu) till the end of the game. Part of the playthrough, not of the machine: replay
 * restores it, a new game forgets it.
 */
void doom();

/**
 * @brief A rule of the story is broken on this path (events/KuniDies.cpp: she died, but the ending is a living one).
 * @details Tests, explore and `--dump` stop the path with it as an error naming the choices that led there; the game only
 * logs it and goes on: a reader never pays for the author's slip.
 */
void invariantBroken(AString what);

/**
 * @brief Whether `unlock(id)` already happened on this machine (in any playthrough), e.g. not to announce the extra twice.
 * @details Like `roll()`, the answer is written into the save and returned again on replay, so loading never changes the
 * path. Headless runs (tests, explore, `--dump`) get «no».
 */
bool unlocked(AStringView id);

/// Whether uncensored content is enabled at this point; recorded for deterministic save replay.
bool nudityEnabled();

/**
 * @brief «Получено достижение»: the first time on this machine, its plate at the bottom of the screen (icon, title,
 * description: ui::achievementPlate, the same as on the «Концовки» screen); later playthroughs remember it silently.
 * @details Safe anywhere in a scene: loading a save (replay) does not show it again, headless runs (tests, explore,
 * `--dump`) ignore it.
 */
void achievement(const Achievement& a);

// ---------------------------------------------------------------------------------------------------------------------
// Sandboxes

using SceneFn = Scene<> (*)();

namespace detail {
bool registerSandbox(AStringView name, SceneFn fn);
}

/**
 * @brief Debug entry point with fake event tokens, gtest-style: no registration needed.
 * ```cpp
 * KN_SANDBOX(ch3_own) { co_await ch3({ .agency = KuniAgency::OWN }); }
 * ```
 * Start it with aui-remote `game.jump {"sandbox":"ch3_own"}`. The story tests run every sandbox through all branches.
 */
#define KN_SANDBOX(name)                                                                                           \
    static ::kn::Scene<> kn_sandbox_##name();                                                                      \
    [[maybe_unused]] static const bool kn_sandbox_registered_##name =                                              \
        ::kn::detail::registerSandbox(#name, &kn_sandbox_##name);                                                  \
    static ::kn::Scene<> kn_sandbox_##name()

}   // namespace kn
// Kuni was here 😸
