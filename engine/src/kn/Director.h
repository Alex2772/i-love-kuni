#pragma once

#include "Story.h"
#include "Runaway.h"

#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <AUI/Common/AOptional.h>
#include <set>
#include <AUI/Common/AString.h>
#include <vector>

namespace kn {

/// One choice the player made. The text guards replay against story edits.
struct ChoiceRecord {
    uint32_t index = 0;
    AString text;
    bool operator==(const ChoiceRecord&) const = default;
};

/// A real VN choice the replay re-made when a save was loaded, with the context the play statistics need
/// (docs/ANALYTICS.md). The Director records these so a playthrough continued from a save rebuilds the choice history
/// it made in an earlier launch. Kept free of the stats types: GameWindow maps it to kn::stats::ChoiceEvent.
struct ReplayedChoice {
    AString chapter;
    AString prompt;                 // the choice's own prompt, or the last line read before it
    AString option;                 // the option the save picked
    std::vector<AString> options;   // every option, as it was shown
    bool operator==(const ReplayedChoice&) const = default;
};

/// The panel a choice is made on, for the background of its plate on «Глобальная статистика»: its image id (Panel::bg,
/// a path under data/img without the extension) and the crop the panel shows of it.
struct ChoiceArt {
    AString image;
    Point focus;
    float zoom = 1.f;
    bool operator==(const ChoiceArt& o) const {
        return image == o.image && focus.x == o.focus.x && focus.y == o.focus.y && zoom == o.zoom;
    }
};

/// A choice the play statistics count (docs/ANALYTICS.md), as the player sees it now: a VN choice of two options or
/// more (not a minigame, not a gesture on the panel). One source for the live log, the replay and the choice catalog.
struct StatsChoice {
    AString chapter;
    AString prompt;                 // the choice's own prompt, or the last line read before it
    std::vector<AString> options;   // as they are shown
    AOptional<ChoiceArt> art;       // none: the page has no picture
};

/**
 * @brief Position in the story: everything needed to get back there by replaying.
 * @details
 * Coroutine frames can't be serialized, so a save is the input log: choices made and clicks passed since the
 * beginning. Loading replays the story headless (no rendering, no sound) in milliseconds.
 */
struct Position {
    std::vector<ChoiceRecord> choices;
    uint64_t steps = 0;   // clicks passed
    bool operator==(const Position&) const = default;
};

/// A chapter's name without its number («Глава 5. Свадьба» → «Свадьба»): chapters get renumbered, and a chapter save
/// made before that still finds its chapter.
[[nodiscard]] AStringView chapterName(AStringView title);

/// A page as the history log shows it; `start` replays right to its first text box.
struct PageRecord {
    Position start;
    AString chapter;              // the chapter this page belongs to (empty before the first one)
    bool chapterCard = false;     // the page is the chapter title card itself
    Pov pov = Pov::PAPIK;         // whose chapter (Papik's chapter or Kuni's interlude)
    bool minigame = false;        // a minigame page: the history log folds them into one card
    AString minigameTitle;        // its name on that card
    MinigameBy minigameBy = MinigameBy::PLAYER;   // and whose card it is
    std::vector<Bubble> lines;    // text boxes in reading order
};

enum class Wait {
    NONE,
    CLICK,      // a text box or chapter card is shown
    CHOICE,     // options are shown
    ENDING,     // ending card; the story is over
    MENU,       // back to the main menu with no card (kn::toMenu())
    FINISHED,   // the entry scene returned without an ending
};

/// A sound that loops while the reader stays on the panel: `intro` plays once, then `loop` repeats. Both empty = stop.
struct LoopSound {
    AString intro;
    AString loop;
};

/// What the UI has to do after the story advanced.
struct StepResult {
    Wait wait = Wait::NONE;
    bool newPage = false;
    std::vector<AString> toasts;           // "Куни это запомнит."
    AOptional<AString> music;          // changed music; empty string = stop
    bool chapter = false;              // a chapter card came: the music heard before it is not resumed (Audio::forgetParked)
    std::vector<AString> sounds;
    AOptional<LoopSound> loop;         // changed looping sound; empty LoopSound = stop
    std::vector<AString> options;          // for Wait::CHOICE
    EndingArgs ending;                         // for Wait::ENDING
    std::vector<AString> unlocks;              // kn::unlock(): persistent extras to store (idempotent)
    std::vector<Achievement> achievements;     // kn::achievement(): to store and, if new on this machine, to show
};

/**
 * @brief Runs a story coroutine. UI-agnostic: GameView renders `page()`, GameWindow reacts to StepResult.
 * @details
 * The story must be deterministic for replay: no rand(), clocks or files. Exceptions thrown by the story propagate
 * from start/advance/choose.
 */
class Director {
public:
    using Entry = std::function<Scene<>()>;
    static constexpr uint64_t ALL_STEPS = std::numeric_limits<uint64_t>::max();

    Director() = default;
    Director(const Director&) = delete;
    ~Director();

    /// Starts the story from the beginning; with `resume`, replays it up to that position.
    StepResult start(Entry entry, const Position* resume = nullptr);

    /// Replays the choices of `choices` and reads on to the card of `chapter`: a chapter save survives story edits
    /// before it. Its step count is not trusted, a choice dropped since the save is skipped, a new one takes its first
    /// option.
    StepResult startAtChapter(Entry entry, const Position& choices, AString chapter);

    /// The player clicked (only valid in Wait::CLICK).
    StepResult advance();

    /// The player picked option `index` (only valid in Wait::CHOICE).
    StepResult choose(size_t index);

    [[nodiscard]] const Page& page() const noexcept { return mPage; }
    [[nodiscard]] Wait wait() const noexcept { return mWait; }
    /// The ending card the story stopped on (valid in Wait::ENDING): the checks tell real endings from pseudo ones.
    [[nodiscard]] const EndingArgs& ending() const noexcept { return mEnding; }
    [[nodiscard]] const std::vector<AString>& options() const noexcept { return mOptions; }
    /// Options the player may see but not pick (struck through): the roads he closed himself.
    [[nodiscard]] const std::vector<AString>& crossedOutOptions() const noexcept { return mCrossedOut; }
    /// How the current choice is drawn (UI only, not in the save).
    [[nodiscard]] const ChoiceStyle& choiceStyle() const noexcept { return mChoiceStyle; }
    /// How many times the button of shown option `option` still runs away (kn::runaway); 0: a plain button.
    [[nodiscard]] int runawayDodges(size_t option) const;
    [[nodiscard]] const AString& music() const noexcept { return mMusic; }
    /// A page of Kuni's in a horror chapter (ChapterArgs::horror): her POV, not his days of it.
    [[nodiscard]] bool kuniInHorror() const noexcept { return mHorror && mPov == Pov::KUNI; }
    /// She is sure to die on this playthrough (kn::doom()).
    [[nodiscard]] bool doomed() const noexcept { return mDoomed; }
    /// The toasts of the last step («Куни это запомнит.»), as StepResult::toasts gave them: the checks of a walk see them.
    [[nodiscard]] const std::vector<AString>& toasts() const noexcept { return mToasts; }
    [[nodiscard]] Position position() const { return { mChoices, mSteps }; }

    /// Every page shown since the start, the current one last (replay rebuilds it too).
    [[nodiscard]] const std::vector<PageRecord>& pages() const noexcept { return mPages; }

    /// Panels that were added after the last click/choice of their page and so were never on screen: the page turned
    /// right after them (`origin` of each, `file:line`). A panel needs a text box after it to be seen.
    [[nodiscard]] const std::vector<AString>& unseenPanels() const noexcept { return mUnseenPanels; }

    /// Panels that were never the newest one at a wait, and not beside the one that was: a phone held sideways frames
    /// the newest panel, so the camera went straight past them to the next row (`origin` of each). Give such a panel a
    /// click of its own, kn::beat() if it has no text.
    [[nodiscard]] const std::vector<AString>& passedPanels() const noexcept { return mPassedPanels; }
    /// Panels of the current page that were on screen at its last click (an art-only panel before a choice is held for
    /// one: Story.ChoicesHaveSetupBeat).
    [[nodiscard]] size_t clickedPanels() const noexcept { return mClickedPanels; }

    /// Screens (`screen()`) changed after the last click/choice of their page: the page turned before the reader saw the
    /// new text (`screenOrigin` of the panel, `file:line` of its first screen() call). Give the change a text box after it.
    [[nodiscard]] const std::vector<AString>& unseenScreens() const noexcept { return mUnseenScreens; }

    /// Where the random numbers of `roll()` come from: `n` -> a number in [0, n). The game window puts the real RNG here;
    /// the default (also for tests, explore and `--dump`) is deterministic, so replays and branches never diverge.
    using DrawSource = std::function<uint32_t(uint32_t)>;
    void setDrawSource(DrawSource source) { mDrawSource = std::move(source); }

    /// Whether a persistent extra (`kn::unlock`) is already open on this machine. The game window answers from its
    /// global storage; the default (tests, explore, `--dump`) is «no». The answer goes into the save like a draw.
    using UnlockedSource = std::function<bool(const AString&)>;
    void setUnlockedSource(UnlockedSource source) { mUnlockedSource = std::move(source); }

    /// What a broken rule of the story (`kn::invariantBroken`) does. The game window logs it and goes on; the default
    /// (tests, explore, `--dump`) throws, so the walk reports it with the choices that led there.
    using InvariantSink = std::function<void(AString)>;
    void setInvariantSink(InvariantSink sink) { mInvariantSink = std::move(sink); }
    void invariantBroken(AString what);

    /// True if the last replay stopped early because the story changed since the save.
    [[nodiscard]] bool replayDiverged() const noexcept { return mReplayDiverged; }

    /// The real VN choices the last start()/startAtChapter() replayed (a save was loaded), oldest first. A minigame, a
    /// gesture (kn::interact with a single option) and a one-option choice are left out, as noteChoiceShown() leaves
    /// them out of the live log. Empty on a fresh start. Cleared at the start of every start()/startAtChapter().
    [[nodiscard]] const std::vector<ReplayedChoice>& replayedChoices() const noexcept { return mReplayedChoices; }
    /// The choice on screen, if the statistics count it; none when the story waits for anything else.
    [[nodiscard]] AOptional<StatsChoice> statsChoice() const;

    // -----------------------------------------------------------------------------------------------------------------
    // Backend of the authoring API (Story.h). Valid only while the story runs.
    static Director& current();

    void newPage();
    /// A new page with nothing on it (kn::blankPage).
    void blankPage();
    void setTransition(Transition t) { mPage.transition = t; }
    /// Whose eyes the following pages are seen through (a mixed chapter changes it between pages).
    void setPov(Pov p) { mPov = p; mPage.pov = p; }
    Panel& newPanel(Panel p);
    Panel& currentPanel();
    void chapterCard(ChapterArgs args);
    void suspendClick(std::coroutine_handle<> h, AOptional<Bubble> bubble);
    void suspendChoice(std::vector<AString> options, std::vector<AString> crossedOut, ChoiceStyle style,
                       std::coroutine_handle<> h);
    size_t takeChoice();
    /// A line for the side panel of `--edit` (EditorHintLineScope): the pages built from now on carry it, this one too.
    /// Returns the token to take it off.
    uint64_t pushEditorHint(EditorHint hint);
    void setEditorToggles(const void* owner, EditorToggleSource source);
    void clearEditorToggles(const void* owner);
    void popEditorHint(uint64_t token);
    void setRunaway(Runaway button) { mRunawayNext.push_back(std::move(button)); }
    void suspendEnding(EndingArgs args, std::coroutine_handle<> h);
    void suspendMenu();
    void unlock(AString id) { mPending.unlocks.push_back(std::move(id)); }
    void doom() noexcept { mDoomed = true; }
    void achievement(const Achievement& a) { mPending.achievements.push_back(a); }
    /// `origin`: where the story called it; empty for the engine's own sounds (they are not listed by `--edit`).
    void setMusic(AString id, AString origin = {});
    /// kn::wear / kn::retheme: the story's look from now on (both reset with the story).
    void wear(AStringView suffix);
    [[nodiscard]] bool wearing(AStringView suffix) const;
    void retheme(AString from, AString to) { mThemes[std::move(from)] = std::move(to); }
    /// The id a picture is shown as: its fullest worn twin that is declared (kn::wear).
    [[nodiscard]] AString worn(AStringView id) const;
    /// The track music(id) plays (kn::retheme).
    [[nodiscard]] AString themed(AStringView id) const;
    /// A story is running on this thread: the story API may be called (kn::wear does nothing otherwise).
    [[nodiscard]] static bool running() noexcept;
    void playSound(AString id, AString origin = {});
    void setLoopSound(AString intro, AString loop, AString origin = {});
    void stopLoopSound();
    void toast(AString text);

    /// A random number in [0, n) that goes into the save: the story stays deterministic for replay (docs/STORY_API.md).
    /// While replaying, the recorded number is returned instead of a new one.
    uint32_t roll(uint32_t n);
    bool unlocked(const AString& id);
    /// A minigame begins / ends: its pages are flagged (`Page::minigame`). `minigameSeen()`: one has begun before in this
    /// playthrough (a function of the log, so it is the same on replay).
    void setMinigame(bool on, AString title = {}, MinigameBy by = MinigameBy::PLAYER);
    [[nodiscard]] bool minigameSeen() const noexcept { return mMinigames > 0; }

private:
    void recordCue(Cue::Kind kind, AString id, AString origin);

    Entry mEntry;
    AOptional<Scene<>> mRoot;
    detail::PromiseBase* mRunning = nullptr;   // the innermost scene where the story stopped (detail::gRunning)
    std::coroutine_handle<> mResume;

    Page mPage;
    std::vector<std::pair<uint64_t, EditorHint>> mEditorHints;   // the live EditorHintLineScopes, oldest first
    uint64_t mEditorHintToken = 0;
    const void* mEditorTogglesOwner = nullptr;
    EditorToggleSource mEditorToggles;
    [[nodiscard]] EditorToggles activeEditorToggles() const { return mEditorToggles ? mEditorToggles() : EditorToggles {}; }
    [[nodiscard]] std::vector<EditorHint> activeEditorHints() const;
    Wait mWait = Wait::NONE;
    StepResult mPending;
    EndingArgs mEnding;   // the card of Wait::ENDING (mPending gives it away to the UI)
    std::vector<AString> mOptions;
    std::vector<AString> mCrossedOut;
    std::vector<AString> mToasts;
    ChoiceStyle mChoiceStyle;
    std::vector<Runaway> mRunawayNext;   // announced by kn::runaway, taken by the next choice
    std::vector<Runaway> mRunaway;       // of the current choice
    AOptional<size_t> mChosen;
    AString mMusic;
    std::vector<AString> mWorn;                        // kn::wear: as they stand in a twin's name, the latest first
    std::map<AString, AString, std::less<>> mThemes;   // kn::retheme
    bool mLooping = false;   // a looping sound is on; ends with the panel

    std::vector<ChoiceRecord> mChoices;
    uint64_t mSteps = 0;

    std::vector<PageRecord> mPages;
    std::vector<AString> mUnseenPanels;
    std::vector<AString> mPassedPanels;
    size_t mShownPanels = 0;      // panels of the current page that were on screen at its last wait
    std::vector<AString> mUnseenScreens;
    std::vector<AOptional<Screen>> mShownScreens;   // what their screens showed then
    void noteShown();             // the page is on screen as it is now
    /// A panel with no click of its own, on another row than the newest one, would be passed by the landscape camera
    /// (an art-only panel: the author cut its text). Holds the panels after it back and stops on it for one click, as
    /// kn::beat() would; `finish` is the wait the story asked for, done on the next click. False: nothing to hold.
    bool holdPassedPanel(const std::function<void()>& finish);
    /// The page turned (or a chapter card came) while its newest panels had no click: back to it for one click.
    bool holdParkedPage(const std::function<void()>& finish);
    /// A choice right after a panel with no text that had no click: one click on it before the options cover it.
    bool holdArtBeforeChoice(const std::function<void()>& finish);
    /// The story waits: an art-only panel it would skip is held first, then `finish` (its own wait) on the next click.
    /// The hold*() take `finish` by reference and copy it only when they hold: it carries the text box of the click.
    void wait(std::function<void()> finish);
    void recordPageStart();   // the first wait of a page gets its PageRecord
    struct Held {
        AOptional<Page> page;           // the page after a parked one, put up on the next click
        std::vector<Panel> panels;      // the panels after the held one, put back on the next click
        std::function<void()> finish;   // the story's own wait
    };
    void holdHere(Held held);
    AOptional<Held> mHeld;
    /// A page replaced while some of its panels were never on screen (an art-only panel last before page()).
    struct Parked {
        Page page;
        bool recorded = false;
        size_t shown = 0;
    };
    AOptional<Parked> mParked;
    bool parkUnshownPage();
    size_t mClickedPanels = 0;   // panels of the current page that were on screen at its last click
    void noteUnseen();            // the page is about to be replaced: panels shown by no wait are lost
    bool mPageRecorded = false;   // the current page already has its record
    /// A page drawn whole by its art (one full-page panel with a background and no sprites): its text boxes all come up at
    /// once, one click turns the page (author 2026-11-26). The story runs on past each box without a click (mAutoResume);
    /// the one click is taken by whatever comes next (the page turn, a choice, a plain wait), see `wait()`.
    bool mAutoResume = false;
    bool mWholeArtPending = false;        // boxes were put on the current page without a click: the page still needs its one
    std::vector<Bubble> mWholeArtLines;   // ...their lines for the history log, written to the page's record when it has one
    AString mChapter;
    bool mDoomed = false;   // kn::doom()
    bool mHorror = false;   // ChapterArgs::horror of mChapter
    Pov mPov = Pov::PAPIK;

    DrawSource mDrawSource;
    UnlockedSource mUnlockedSource;
    InvariantSink mInvariantSink;
    uint64_t mDraws = 0;      // draws so far in this run: the default source depends on it
    unsigned mMinigames = 0;  // minigames begun so far
    bool mMinigame = false;
    AString mMinigameTitle;
    MinigameBy mMinigameBy = MinigameBy::PLAYER;

    AOptional<Position> mReplay;
    size_t mReplayChoice = 0;
    bool mReplayDiverged = false;
    AOptional<AString> mReplayChapter;   // startAtChapter: the card the replay stops at

    /// The option a recorded choice picks now: the same text wherever it moved; none if it was reworded.
    [[nodiscard]] AOptional<size_t> replayedOption(const ChoiceRecord& rec) const;
    unsigned mReplayGuesses = 0;         // startAtChapter: choices the save has no answer to
    static constexpr unsigned MAX_REPLAY_GUESSES = 64;   // a loop of new choices does not run forever

    std::vector<ReplayedChoice> mReplayedChoices;
    /// The choice the replay just re-made, into mReplayedChoices if it is a real VN choice (the filter of
    /// noteChoiceShown, mirrored); `chosen` is the index among mOptions.
    void noteReplayedChoice(size_t chosen);
    void skipDroppedUnlocks();   // replay: steps over the unlocked() answers no story asks for any more

    /// The option the replay picks at this choice, none to stop and let the player choose.
    [[nodiscard]] AOptional<size_t> replayedChoice();
    /// startAtChapter: the replay is on its card.
    [[nodiscard]] bool atReplayChapter() const;

    StepResult run();
    void reset();
};

/// Result of walking every branch of a story.
struct ExploreReport {
    size_t paths = 0;            // complete paths walked
    size_t truncated = 0;        // paths not walked because of the limit
    std::set<AString> endings;   // "BAD:Удобная"
    size_t fellOffEnd = 0;       // paths that finished without an ending
    std::vector<AString> errors;   // exceptions with the choice path that led to them
};

/// The most choices one walked path takes. A story loop that never ends on choices (a sandbox `for (;;)` around a
/// minigame) is cut here and reported: uncut, every page start copied the ever longer choice path and two test
/// processes ate 30 GB each and took the machine down (2026-11-21, KN_SANDBOX(race)).
inline constexpr size_t MAX_CHOICES_PER_PATH = 2000;

/// Walks all branches by replaying choice prefixes (DFS). Clicks are passed automatically. The paths are replayed on
/// KN_TEST_THREADS threads (half the cores by default); the report is the same as of one thread.
ExploreReport explore(const Director::Entry& entry, size_t maxPaths = 20000, uint64_t maxStepsPerPath = 1'000'000);

/**
 * @brief Walks the story so that every option of every choice is taken at least once, without trying every
 * combination: the number of paths grows with the number of options, not exponentially.
 * @details A choice is identified by its option texts. On a choice, the walk takes the first option nobody took yet
 * (or the first one) and queues the other untaken ones; every walk runs to the end. Combinations that only matter
 * through thresholds are not covered: test them with sandboxes and pure functions. Loops must terminate when the
 * walk keeps picking already-covered first options.
 */
ExploreReport exploreCoverage(const Director::Entry& entry, size_t maxPaths = 20000,
                              uint64_t maxStepsPerPath = 1'000'000);

/// Called by exploreCoverage on every click wait and every choice wait (`Director::wait()` tells which); `path`
/// describes the choices that led there. Returns an error to put into the report, or an empty string. Checks of what
/// the player sees (panel order, a choice without a setup beat, ...) go here.
using ExploreCheck = std::function<AString(const Director&)>;
ExploreReport exploreCoverage(const Director::Entry& entry, const ExploreCheck& check, size_t maxPaths = 20000,
                              uint64_t maxStepsPerPath = 1'000'000);

/// Several checks in ONE walk (the walk is the expensive part, the checks are cheap): report `i` is what
/// `exploreCoverage(entry, checks[i])` would return. The walk is the same for every check; each check reports a given
/// error once, as with a walk of its own.
std::vector<ExploreReport> exploreCoverage(const Director::Entry& entry, const std::vector<ExploreCheck>& checks,
                                           size_t maxPaths = 20000, uint64_t maxStepsPerPath = 1'000'000);

AString toString(EndingKind kind);

/// How Persist::endings remembers an ending: "BAD:Удобная".
inline AString endingKey(const EndingArgs& e) { return toString(e.kind) + ":" + e.title; }

}   // namespace kn
