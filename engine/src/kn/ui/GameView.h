#pragma once

#include <AUI/Common/AProperty.h>
#include <functional>
#include <AUI/Common/AVector.h>
#include <AUI/View/AView.h>
#include <AUI/Common/ATimer.h>
#include <AUI/Font/AFontStyle.h>
#include <AUI/Render/IRenderer.h>
#include <AUI/IO/APath.h>

#include <array>
#include <chrono>
#include <map>
#include <set>
#include <span>

#include "kn/ImageCache.h"
#include "kn/NameDecay.h"
#include "kn/layout/BubbleText.h"
#include "kn/layout/PageLayout.h"
#include "kn/edit/SourceEdit.h"
#include "kn/Page.h"
#include "kn/Story.h"
#include "kn/ui/EditRow.h"
#include "kn/ui/EditTool.h"
#include "kn/ui/render/Shape.h"

namespace kn::layout { struct Fit; }
namespace kn::ui { class DepthCard; }

/**
 * @brief Renders the story as a manga page: panels with layered art, procedural fx, speech bubbles that appear
 * top-to-bottom / right-to-left, page turns left-to-right and "<Name> это запомнит." toasts.
 * @details
 * Battery friendly: frames are produced only while something animates (page turn, bubble pop, toast slide). When the
 * picture is static the view requests nothing; the next frame is caused by input or by a one-shot timer that wakes the
 * view up exactly when a toast has to leave.
 */
class GameView : public AView {
public:
    using Clock = std::chrono::steady_clock;

    /// Fonts of data/fonts by their file names.
    GameView(AStringView fontFile, AStringView shoutFontFile);
    ~GameView() override;

    /// Shows the current state of the runner page. `newPage` triggers page turn; new bubbles pop in. Takes effect
    /// when the art of the page is decoded: at once if it is loaded already (prefetch reads ahead), otherwise a
    /// few frames later.
    void showPage(const kn::Page& page, bool newPage);

    /// Starts decoding the art of a page the story has not shown yet (kn::Scout): when it comes, showPage finds it
    /// loaded and the page turns at once. Returns at once; nothing is shown.
    void prefetch(const kn::Page& page);

    /// The page as it is when the reader has read it to the end: every bubble shown, no page turn, camera in place.
    /// Waits for the art to load. Used by `--dump` (kn/ui/PageDump.h).
    void showStatic(const kn::Page& page);

    /// Forgets the page on the screen: the next showPage comes up as is, without a page turn from the old one. Under the
    /// black of GameWindow::throughBlack (a load, a jump in the history), where the old page is another place in the story.
    void clearPage() {
        mCurrent = {};
        mPrevious.reset();
        mTurning = false;
        mBubbleAnims.clear();
        depthCardInput(false);
    }

    /// The lettering picture of an SFX bubble (ImageCache key), if its word has one.
    static AOptional<AString> onomatopoeiaKey(const kn::Bubble& b);
    /// The picture of a chapter page, if it has one.
    static AOptional<AString> chapterCoverKey(const kn::Page& page);

    void showToasts(const std::vector<AString>& toasts);

    /// Mat in the text boxes and screens is starred out (kn::censorProfanity, the «Цензурировать мат» setting). Applies
    /// to the page on screen at once.
    void setCensorProfanity(bool on);
    /// The text of the page is made again (kn::setLang() was called): the language switches on the page as it is.
    void retext();

    /// «Цензурировать наготу»: the art is read without the extras pack, from data/ where the `censor` boxes of docs/art
    /// are painted black (tools/art/split_extras.py). The pictures on screen are loaded again.
    void setCensorNudity(bool on);

    /// Keeps a strip of `px` at the bottom free of the page (for the quick menu).
    void setBottomInset(int px) {
        mBottomInset = px;
        redraw();
    }

    struct Rect {
        glm::vec2 pos, size;
    };
    /// The current page in view coordinates. In landscape it is wider than the view is tall: the page fills the
    /// width and a camera scrolls it to the panel being read.
    [[nodiscard]] Rect pageRect() const { return pageRect(mCurrent); }

    /// The page width the letters of the page are set for: the width the page is laid out at, in any window and
    /// orientation. A text box and its letters are the same part of the page everywhere, as on the 1000 px reference
    /// page the boxes are placed in (a landscape phone used to cap it at the view height: small letters on a big page).
    [[nodiscard]] float fontPageWidth() const { return layoutWidth(mCurrent); }

    /// The ESC menu over a VN screen with distorted twins (kn::VnArgs::flicker): the id of one of them (empty: no face).
    [[nodiscard]] AString menuFaceId() const;
    /// Draws image `id` (already preloaded with the page) full height at the right edge of a view of `size`.
    void drawFace(IRenderer& render, const AString& id, glm::vec2 size);

    /// The skip mode: the page is put up as it ends (no page turn, no bubble pop), the camera still glides.
    void skipAnimations() {
        finishAnimations();
        redraw();
    }

    /// A VN screen with kn::lag() hangs right now: no input, no menu.
    [[nodiscard]] bool hung() const noexcept { return lagging(mCurrent); }

    /// Blocks input (i.e., while AUI choice overlay is shown).
    void setInputLocked(bool locked) { mInputLocked = locked; }
    /// kn::interact: the player makes `interaction` on the page on screen; `onDone` once it is made and its feedback has
    /// played. Taps no longer turn the page meanwhile. Empty: no gesture (it is dropped unmade).
    void setInteraction(AOptional<kn::Interaction> interaction, std::function<void()> onDone = {});
    [[nodiscard]] bool interacting() const noexcept { return mInteract.hasValue(); }
    /// The last press on the page was a finger (a phone): the race steers by halves of the screen then.
    [[nodiscard]] bool lastTouch() const noexcept { return mLastTouch; }
    /// The gesture is made at once: its feedback plays, then `onDone`.
    void completeInteraction();
    /// aui-remote `game.interact`: the finger goes down at the first point, through the others and up (fractions of the
    /// image of the gesture's panel), as a player's would.
    /// `release` = false keeps the finger down at the last point (a Hold); a later call with no points lets it go.
    void interactPath(std::span<const glm::vec2> imagePoints, bool release = true);
    /// How much of the gesture is made, 0..1 (1: made).
    [[nodiscard]] float interactProgress() const;

    /// True while any animation runs (used by tests/remote to know if the view idles).
    [[nodiscard]] bool isAnimating() const;

    /// Total frames rendered; exposed via remote debug to prove the view idles.
    [[nodiscard]] size_t framesRendered() const noexcept { return mFrames; }

    /// The last showPage() (or showStatic()) is on screen: its art is loaded and at least one frame of it was drawn (the skip mode waits
    /// for that before the next step, or it outruns the art decoding and the screen freezes on an old page).
    [[nodiscard]] bool pageDrawn() const noexcept { return mPageDrawn; }

    // ---- `--edit` (Debug builds, kn/ui/Editor.cpp): drag panels and text boxes, the page is written into the sources
    /// Panels and text boxes can be moved and resized with the pointer; clicks no longer turn the page.
    void setEditMode(bool on);
    [[nodiscard]] bool editMode() const noexcept { return mEdit.on; }
    /// A line under the page: what was written into the sources (or why it could not be).
    void setEditStatus(AString status);

    /// `--edit`: the page on screen, as the author has it now (drags included).
    [[nodiscard]] const kn::Page& editedPage() const noexcept { return mCurrent.page; }

    /// `--edit`: a drag written after a hot reload (GameWindow::retryPending): the page on screen shows it, as it showed
    /// it before the reload replayed the page from the code that does not have it yet.
    void adoptEdit(const kn::edit::PageEdit& edit);
    /// An item of the page as the editor sees it, in view coordinates.
    struct EditItem {
        bool bubble = false;
        size_t panel = 0, bubbleIndex = 0;
        AString origin, text;
        glm::vec2 pos, size;
        bool selected = false;
        bool screen = false;   // the screen of the panel's art
    };
    [[nodiscard]] std::vector<EditItem> editItems() const;
    /// `--edit`: the call that made what is under the pointer (`file:line`): a text box over its panel's screen over the panel.
    [[nodiscard]] AOptional<AString> editOriginAt(glm::vec2 pos) const;
    /// The buttons of the selected text box (kind, tail target): the strip under the page (ui::EditToolbar shows them).
    AProperty<AVector<kn::ui::EditToolRow>> editToolbarRows;
    /// A click on a button of the strip.
    void editToolPress(const kn::ui::EditTool& tool);
    /// The line over the page: what is selected and what was written.
    AProperty<AString> editStatusLine;
    /// The rows of the side panel (ui::EditSidebar shows them): the text boxes and sounds of the page in story order.
    AProperty<AVector<kn::ui::EditRow>> editRows;
    /// The facts of the story as they stand on this page (the left panel, read-only).
    AProperty<AVector<kn::ui::EditRow>> editToggleRows;
    /// A click on a row of the side panel: selects its text box or sound.
    void editPick(const kn::ui::EditRow& row);
    /// The handle of the selected text box's tail (view coordinates), if it has one.
    [[nodiscard]] auto editTailPoint() const { return editTailHandle(); }

    /// `--edit`: Shift+click on a panel asks to redraw its art (ui::RedrawDialog).
    struct RedrawRequest {
        AString id;         // the panel's art: "05_beforeparty/05_one_shirt/guest_shirt_him"
        AString previous;   // the art of the panel before it on the page (the first reference), empty if none
        float aspect = 1.f; // the panel's w / h on the page: the frame of a close-up keeps it
    };
    /// Drops the art `id` from the cache and draws the page again: its file was replaced.
    void reloadImage(const AString& id);

    void render(ARenderContext ctx) override;
    void onPointerPressed(const APointerPressedEvent& event) override;
    void onPointerMove(glm::vec2 pos, const APointerMoveEvent& event) override;
    void onMouseLeave() override;
    void onPointerReleased(const APointerReleasedEvent& event) override;
    void onKeyDown(AInput::Key key) override;
    void onKeyUp(AInput::Key key) override;
    void onScroll(const AScrollEvent& event) override;
    bool capturesFocus() override { return true; }

signals:
    /// The player wants the next line.
    emits<> advanceRequested;

    /// Right click: the player wants the game menu.
    emits<> menuRequested;

    /// `--edit`: the reader let go of a dragged item. Carries the whole page (any change hardcodes all of it).
    emits<kn::edit::PageEdit> pageEdited;

    /// `--edit`: Left arrow.
    emits<> previousPageRequested;

    /// `--edit`: Shift+click on a panel.
    emits<RedrawRequest> redrawRequested;

    /// `--edit`: middle click on a panel or a text box: the IDE should open its call (`file:line`, repo-relative).
    emits<AString> sourceRequested;

    /// A VN screen with kn::lag() hangs (true) and comes back (false): the sound sticks meanwhile (Audio::stutter).
    emits<bool> stutterChanged;

    /// A gesture of kn::interact sounds as it is made (gesture::Stir::sound and alike): Audio::sound of this id.
    emits<AString> soundRequested;

    /// The page turn (fade, slide) is over, or there was none: the page is on screen as it is. GameWindow plays the sounds
    /// of a new page now, not at the start of the transition.
    emits<> pageSettled;

    /// A gesture gave its achievement (gesture::Overdo, gesture::Find::firstTry): GameWindow stores it and shows the card.
    emits<kn::Achievement> achieved;

private:
    struct BubbleLayout {
        glm::vec2 pos {}, size {};     // in panel px
        std::vector<_<IRenderer::IPrerenderedString>> lines;
        std::vector<float> lineWidths;
        float lineHeight = 0;
        // a copy, not the screen font itself: updateFonts resizes that for the newest page, and the page being turned
        // away keeps its text set in the letters it had (no rebuild of its balloons for the last frames it is seen)
        AOptional<AFontStyle> font;
        kn::draw::ShapeTexture shape;   // balloon outline + fill, rasterized on first draw
        AOptional<glm::vec2> tail;      // in panel px: the speaker's head, if visible in the panel
        AOptional<glm::vec2> drawnTail;  // the tail the shape was made for
        glm::vec2 drawnAt { -1 };        // pos the shape was made for (the tail direction depends on it)
        AVector<glm::vec2> drawnJoin;    // offsets of the merged balloons the shape was made with
        glm::vec2 drawnSize { -1 };      // box size the shape was made for
        Clock::time_point shapeBuilt {};
    };
    /// An earlier balloon of the panel this one is joined to (directly or through the ones between them).
    struct JoinedBalloon {
        const kn::Bubble& bubble;
        const BubbleLayout& layout;
    };
    struct PageState {
        kn::Page page;
        glm::vec2 cardTilt {};
        bool cardFixedFrame = false;
        std::map<std::pair<size_t, size_t>, BubbleLayout> layouts;   // what is drawn, in the current size
        glm::vec2 layoutForSize {};
        // where the bubbles are, in the reference page (kn::layout::layoutPage): independent of the window size
        std::vector<kn::layout::PanelLayout> reference;
        size_t referenceFor = size_t(-1);   // number of panels and bubbles it was built for
        float camY = 0;    // landscape: how far the page is scrolled up, screen px
        float width = 0;   // landscape: page width on screen (animated zoom); 0 = the layout width
        Clock::time_point fxStart {};   // VN: when its SHAKE / GLITCH began (they die out within VN_FX_TIME)
        size_t vnFrame = 0;             // VN with `flicker`: frames drawn so far, and the frame when the next twin flashes
        size_t vnNextFlicker = 0;
        Clock::time_point vnFlashUntil {};   // the twin on the screen stays until then (20..50 ms)
        AString vnFlashImage;
        AOptional<Clock::time_point> lagStart;   // kn::lag(): the moment the screen hung (the frame frozen at it)
        bool lagOver = false;                    // the line went on typing
        std::vector<uint8_t> lagShifts;          // each strip of the hung frame: how many times it slid right
        size_t lagFrame = 0;                     // steps of the slide done so far (VN_LAG_FPS)
    };
    /// The VN screen or the manga page hangs (kn::lag()): from its freeze to the end of the face.
    [[nodiscard]] static bool lagging(const PageState& s) noexcept { return s.lagStart && !s.lagOver; }
    /// Starts the hang when the first line has been typed long enough, ends it after VN_LAG_HOLD + VN_LAG_FACE.
    void updateLag(Clock::time_point now);
    bool mStutter = false;   // what stutterChanged said last
    struct BubbleAnim {
        size_t panel, bubble;
        Clock::time_point start;
        Clock::duration duration;   // a bubble pops in; a VN line is typed letter by letter
    };
    struct ToastState {
        AString text;
        Clock::time_point start;
        _<IRenderer::IPrerenderedString> prerendered;
        float width = 0;
    };

    // `--edit`
    struct EditState {
        bool on = false;
        int panel = -1, bubble = -1;   // selected item; bubble -1 = the panel itself
        int cue = -1;                  // selected sound / music call of the page (instead of a panel and a bubble)
        glm::vec2 pointer {};
        std::vector<kn::edit::Deletion> deletions;   // removed since the last write, sent with the next one
        // CORNER and TURN: the screen by its corners (sCorners at the press)
        enum class Drag { NONE, MOVE, RESIZE, VERTEX, TAIL, PAN, CORNER, TURN } drag = Drag::NONE;
        int edges = 0;                 // RESIZE: 1 left, 2 right, 4 top, 8 bottom
        glm::vec2 press {};
        bool moved = false;
        kn::Rect startRect;
        kn::Quad startQuad;
        kn::Point startFocus;          // PAN: the frame of the picture at the press
        float startZoom = 1.f;
        bool panCursor = false;        // the cursor is the MOVE one (Alt over movable art)
        kn::edit::Touched touched;     // panels moved, resized or reframed since the last write: only they go to the sources
        int vertex = 0;                // VERTEX: 0 top-left, 1 top-right, 2 bottom-right, 3 bottom-left
        kn::Point startAt;
        bool screen = false;           // the screen on the art of the selected panel is the selected item
        glm::vec2 sCenter {}, sSize {};   // the screen at the press, view px
        float sAngle = 0;              // degrees, clockwise
        std::array<glm::vec2, 4> sCorners {};   // the screen's corners at the press, view px
        bool sByCorners = false;       // it was set by its corners at the press
        int sCorner = 0;               // CORNER: 0 top-left, 1 top-right, 2 bottom-right, 3 bottom-left
        AOptional<float> startWidth;
        glm::vec2 startBox {};         // bubble size at the press, view px
        std::vector<float> guideX, guideY;   // snap guides, view px
        AString status;
    } mEdit;
    [[nodiscard]] AVector<kn::ui::EditToolRow> editToolbar() const;
    [[nodiscard]] AString editStatusText() const;
    [[nodiscard]] AVector<kn::ui::EditRow> editList() const;
    [[nodiscard]] AVector<kn::ui::EditRow> editToggleList() const;
    void editDelete();
    /// Where the tail of the selected text box ends, view px (the handle that is dragged); empty if it has no tail.
    [[nodiscard]] AOptional<glm::vec2> editTailHandle() const;
    /// Where the text of the panel's screen is on the view (the rectangle may be turned by `angle`).
    struct ScreenGeom {
        glm::vec2 center, size;
        float angle = 0;
        kn::layout::Fit fit;
        std::array<glm::vec2, 4> corners;   // view px, top-left clockwise: of the rectangle, or the hand-set ones
        bool byCorners = false;              // set by its corners (Panel::screenCorners): no edges to resize
        /// The round handle that turns the screen: over the middle of its top edge, outwards.
        [[nodiscard]] glm::vec2 turnHandle() const;
    };
    [[nodiscard]] AOptional<ScreenGeom> editScreenGeom(size_t panel) const;
    [[nodiscard]] bool editable() const;
    [[nodiscard]] glm::vec2 editInner() const;   // size of the area panel rects are fractions of, view px
    [[nodiscard]] Rect editBubbleRect(size_t panel, size_t bubble) const;
    void editFreeze();
    /// The panel whose picture Alt + drag / Alt + wheel moves at `pos` (view px): the bare art, not a text box or the screen on it. -1: none.
    [[nodiscard]] int editPanTarget(glm::vec2 pos) const;
    /// The topmost panel under `pos` (view coordinates).
    [[nodiscard]] AOptional<size_t> panelUnder(glm::vec2 pos) const;
    /// What a Shift+click at `pos` asks to redraw.
    [[nodiscard]] AOptional<RedrawRequest> redrawAt(glm::vec2 pos) const;
    /// Sets `.focus` / `.zoom` of the panel: the picture moves, the panel stays. The art is kept covering the panel.
    void editSetFrame(size_t panel, kn::Point focus, float zoom);
    /// The cursor of the view: MOVE while Alt is down over art that can be moved.
    void editUpdateCursor();
    /// `onlyBubble`: -1 all text of the panel is set again, -2 none (it only moved), else that bubble
    void editInvalidate(size_t panel, int onlyBubble);
    void editCommit();
    void editDrag(glm::vec2 pos, bool snap);
    void drawEditOverlay(IRenderer& render);

    // ---- kn::interact (render/Gesture.cpp)
    struct InteractState {
        kn::Interaction what;
        std::function<void()> onDone;
        Clock::time_point start;
        bool down = false;
        std::vector<glm::vec2> trail;    // Stir / Wipe: the latest points of the finger, image fractions
        float turned = 0;                // Stir: radians gone round the middle of the zone
        AOptional<float> angle;          // Stir: the angle of the finger round the middle at the last move
        AOptional<size_t> frame;         // Stir: which of its frames the finger is on
        float rubbed = 0;                // Rub: how far the finger has gone over the zone, in zone sizes
        AOptional<glm::vec2> dragFrom;   // Drag: where the finger went down in the zone
        float dragged = 0;               // Drag: the most of the way gone, 0..1
        float held = 0;                  // Hold: seconds on the thing before the finger went up or off it
        AOptional<Clock::time_point> holdSince;   // Hold: the finger is on the thing since
        std::vector<float> fog;          // Wipe: what is left of the fog in each cell, 0..1
        glm::ivec2 cells {};             // Wipe: the grid of `fog`
        glm::vec2 tapAt { 0.5f };        // Tap / Find: where it landed, image fractions
        struct Miss {
            glm::vec2 at;                // image fractions
            Clock::time_point when;
        };
        std::vector<Miss> misses;        // Find: taps past the thing, each ripples once
        float wiped = 0;                 // Wipe: how far the finger has gone over the fog, in half its widths
        unsigned presses = 0;            // Hold: how many times the finger was put on the thing
        unsigned taps = 0;               // Tap: how many times the thing was tapped
        bool waitsForLift = false;       // Stir / Rub with an Overdo: made, done when the finger goes up
        bool overdone = false;           // its Overdo was given
        size_t sounded = 0;              // the gesture's sound has played this many times (gestureSounds)
        AOptional<size_t> take;          // which of the sound's takes played last (nextTake)
        AOptional<Clock::time_point> doneAt;   // made: the feedback plays, then onDone
        bool handedOver = false;               // onDone is on its way (enqueued once)
    };
    AOptional<InteractState> mInteract;
    /// Where the art of the gesture's panel is on the view: the panel and the cover-fitted image, view px.
    struct InteractGeom {
        Rect panel;
        kn::layout::Fit fit;
    };
    [[nodiscard]] AOptional<InteractGeom> interactGeom() const;
    /// The view point as a fraction of the image of the gesture's panel.
    [[nodiscard]] AOptional<glm::vec2> interactPoint(glm::vec2 viewPos) const;
    void interactPress(glm::vec2 viewPos);
    void interactMove(glm::vec2 viewPos);
    void interactRelease();
    /// A tap after a Tap is made: with an Overdo it is tapped again (its frames start over), otherwise nothing.
    void tapAgain(glm::vec2 at);
    void interactDone();
    /// The gesture's `sound`, once for each step of it made since the last call (soundRequested).
    void gestureSounds();
    /// A take of `takes` at random, not `last` again.
    static size_t nextTake(size_t takes, AOptional<size_t> last);
    /// The fog of a panel (kn::fog) and the gesture's feedback, drawn over its art (`fit`: the image, layout px).
    void drawFog(const kn::Panel& p, IRenderer& render, const kn::layout::Fit& fit, bool live);
    void drawInteraction(IRenderer& render, const kn::layout::Fit& fit);
    /// The hint's icon of what the reader holds: a mouse, or a hand if the last press was a finger.
    void device(IRenderer& render, glm::vec2 c, float h, float press, float alpha) const;
    [[nodiscard]] bool interactAnimating() const;
    /// The picture the gesture's panel shows instead of its own now (gesture::Tap/Stir `frames`).
    [[nodiscard]] AOptional<AString> interactFrame() const;
    /// Portrait: the camera comes up to the gesture's panel (landscape reads panel by panel anyway) and goes back.
    struct InteractFocus {
        float from = 0, to = 0;   // 0 = the whole page, 1 = the panel fills the view
        Clock::time_point start {};
        size_t panel = 0;
        kn::Rect zone { 0, 0, 1, 1 };   // where the gesture is made, image fractions: the camera comes up to it
    } mFocus;
    [[nodiscard]] float interactFocus() const;
    /// `page` (the whole page, portrait) as it is drawn while the camera is on the gesture's panel.
    [[nodiscard]] AOptional<Rect> focusedPage(const Rect& page) const;
    bool mSwallowRelease = false;   // the finger made the gesture and is still down: lifting it is not a click
    bool mLastTouch = false;        // the last press was a finger: the hint shows a hand, not a mouse

    PageState mCurrent;
    kn::Page mSource;           // the page as the story gave it (mCurrent.page is it, censored or not)
    bool mCensorProfanity = false;
    bool mCensorNudity = false;
    [[nodiscard]] kn::Page shown(const kn::Page& source) const;
    AOptional<PageState> mPrevious;   // drawn during page turn
    struct Staged {
        kn::Page source;
        bool newPage = false;
    };
    AOptional<Staged> mStaged;   // shown when its art is loaded (showPage)
    Clock::time_point mStagedAt {};   // asked for when: how long the page waited for its art (KN_IMG_LOG=1 tells)
    std::set<AString> mPrefetched;   // asked for by prefetch() since the last page turn: that turn keeps it (applyPage)
    void applyStagedIfReady();
    void applyPage(const kn::Page& source, bool newPage);
    Clock::time_point mTurnStart {};
    Clock::duration mTurnLength {};
    bool mTurning = false;

    // landscape camera
    bool mCamSnap = true;   // jump to the target on the next frame (new page, first frame)
    bool mCamMoving = false;
    bool mCamRefocus = false;   // the story moved on: glide back even if the target is the same (manual scroll)
    float mCamFrom = 0, mCamTo = 0;
    float mWidthFrom = 0, mWidthTo = 0;
    glm::ivec2 mCamForSize {};
    Clock::time_point mCamStart {};

    std::vector<BubbleAnim> mBubbleAnims;
    std::vector<ToastState> mToasts;

    kn::ImageCache mImages;
    _<kn::ui::DepthCard> mDepthCard;
    _<ATimer> mCardMotion;
    bool mCardHasMotion = false;
    bool mCardGpuFailed = false;
    Clock::time_point mCardIdleSince {};
    AOptional<Clock::time_point> mCardPointerAt;
    glm::vec2 mCardPointerTilt {};
    void depthCardInput(bool enabled);
    void tiltDepthCard(glm::vec2 pos, bool touch);
    void drawDepthCard(PageState& state, IRenderer& render, const Rect& page);

    AFontStyle mSpeechFont, mWhisperFont, mShoutFont, mSfxFont, mTitleFont, mToastFont, mPlaceholderFont;
    kn::layout::BubbleFonts mBubbleFonts;      // on screen
    kn::layout::BubbleFonts mReferenceFonts;   // for the reference page the bubbles are placed in
    _<AFont> mMonoFont;   // screens: data/fonts/AdwaitaMono-Regular.ttf
    float mFontScaleFor = 0;
    float mToastScaleFor = 0;

    bool mInputLocked = false;
    int mBottomInset = 0;
    size_t mFrames = 0;
    bool mPageDrawn = true;   // pageDrawn()
    _<ATimer> mWakeup;

    // geometry
    [[nodiscard]] bool landscape() const;
    [[nodiscard]] float viewHeight() const;
    float viewMargin() const;
    /// Page width the layout is built for. Landscape: the view width, or less, so the newest panel fits in height.
    float layoutWidth(const PageState& state) const;
    /// The page on screen (may be scaled relative to the layout while the zoom animates).
    Rect pageRect(const PageState& state) const;
    Rect panelRect(const Rect& page, const kn::Panel& p) const;
    struct CamTarget {
        float y, width;
    };
    CamTarget cameraTarget(const PageState& state) const;
    float maxScroll(const PageState& state) const;
    void updateCamera();

    void updateFonts();
    /// The reference layout (PageState::reference) for what the page shows now.
    void ensureReference(PageState& state) const;
    void ensureLayout(PageState& state, IRenderer& render, const Rect& page);
    /// What the landscape camera shows of the panel being read, in px of the REF_WIDTH page: the panel and the boxes of
    /// its text, which may stick out past its border on purpose (a narration above the panel).
    [[nodiscard]] kn::layout::Box readingBox(const PageState& state) const;
    [[nodiscard]] kn::layout::ArtLookup artLookup() const;

    /// Draws the page at `screen`: the layout is built for layoutWidth() and scaled to the screen rect.
    void drawPageOnScreen(PageState& state, IRenderer& render, const Rect& screen, bool animateBubbles);
    void drawPage(PageState& state, IRenderer& render, const Rect& page, bool animateBubbles);
    void drawPanelArt(const kn::Panel& p, IRenderer& render, const Rect& r, size_t panelIndex);
    void drawFx(kn::Fx fx, IRenderer& render, const Rect& r, size_t seed, kn::Point head = { 0.5f, 0.5f });
    void drawCardCaption(const kn::Screen& s, IRenderer& render, const Rect& card, const Rect& page);
    /// A photo message of a chat screen: `image` cover-fitted into `box` (screen-local px), rounded corners.
    void drawPhoto(const AString& image, const kn::layout::Box& box, float corner, IRenderer& render);
    void drawScreen(const kn::Screen& s, const kn::ImageCache::Layout& layout, const kn::layout::Fit& fit,
                    const Rect& panel, IRenderer& render, kn::Tone tone, AOptional<kn::Rect> area,
                    AOptional<kn::Quad> corners);
    /// SFX as a hand-lettered picture (data/img/onomatopoeia/<word>_<n>) drawn with MULTIPLY. False: no picture for it.
    bool drawOnomatopoeia(const kn::Bubble& b, const BubbleLayout& l, IRenderer& render, glm::vec2 panelSize);
    void drawBubble(const kn::Panel& p, const kn::Bubble& b, BubbleLayout& l, IRenderer& render, const Rect& r,
                    float appear, std::span<const JoinedBalloon> joined = {});
    /// A VN screen (kn::vn()): the whole view is the picture, the latest line is typed into the text box at the bottom.
    void drawVn(PageState& state, IRenderer& render, const Rect& r);
    /// The VN screen as it is at `now` (a hung screen: at the moment it hung). `live`: the twins may flash.
    void drawVnFrame(PageState& state, IRenderer& render, const Rect& r, Clock::time_point now, bool live);
    /// The hung screen: the `frozen` frame, strips of it slid right a step more every frame (a stale framebuffer).
    void drawLagStrips(PageState& state, IRenderer& render, const Rect& r, const std::function<void()>& frozen);
    [[nodiscard]] bool vnFxMoving(const PageState& state) const;
    void drawChapter(const kn::Page& page, IRenderer& render, const Rect& r);
    void drawToasts(IRenderer& render);

    float bubbleAppear(size_t panel, size_t bubble) const;
    bool finishAnimations();
    void scheduleWakeup();
};
