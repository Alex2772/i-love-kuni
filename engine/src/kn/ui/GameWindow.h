#pragma once

#include <AUI/Platform/AProcess.h>
#include <AUI/Platform/AWindow.h>
#include <AUI/ASS/ASS.h>
#include <AUI/Image/AImage.h>
#include <AUI/Common/ATimer.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Thread/AAsyncHolder.h>

#include <chrono>
#include <deque>
#include <map>
#include <random>

#include "kn/Audio.h"
#include "kn/Director.h"
#include "kn/edit/SourceEdit.h"
#include "kn/Save.h"
#include "kn/Scout.h"
#include "kn/StatsClient.h"
#include "kn/ui/EditSidebar.h"
#include "kn/ui/EditToolbar.h"
#include "kn/ui/GameView.h"
#include "kn/ui/PauseSky.h"
#include "kn/ui/Veil.h"

namespace kn {

namespace ui {
class TicTacToeView;
class RaceView;
class ClickerView;
class CreditsView;
class AchievementLayer;
}

/// A button of the main menu that starts a sandbox-like scene; it shows only after `kn::unlock(unlock)` was called in some
/// playthrough (Persist::unlocks), so a fresh machine doesn't see it. Its run never touches the autosave.
struct MenuExtra {
    AString unlock;   // id given to kn::unlock()
    AString label;    // the button
    AString entry;    // a registered sandbox (KN_SANDBOX) that the button starts; it ends with kn::toMenu()
};

/// What the game supplies to the engine.
struct GameConfig {
    AString windowTitle = "Visual novel";
    AString menuTitle;
    AString menuSubtitle;
    AString menuVersion;                              // small print at the bottom of the main menu
    AString build;                                    // `build` of the play statistics (docs/ANALYTICS.md): the version
    AString fontFile = layout::DEFAULT_BUBBLE_FONT;   // in data/fonts
    AString shoutFontFile = layout::SHOUT_BUBBLE_FONT;   // in data/fonts
    SceneFn entry = nullptr;                          // the story
    std::vector<MenuExtra> menuExtras;
    /// Every ending and every achievement of the game, in the order of the «Концовки» screen of the main menu: the ones
    /// this machine has not opened yet (Persist::endings, Persist::achievements) are «?».
    std::vector<EndingCard> endings;
    std::vector<Achievement> achievements;
    MachineAchievements machine;
    /// The first launch opens with it (an age rating card: "18+" and this text), then with the settings; empty: no card,
    /// the first launch starts with the settings.
    AString contentWarning;
    /// Under the content warning on the same card: an "AI usage disclosure" heading and this text; empty: none.
    AString aiDisclosure;
    bool audio = true;                                // false: no music or sounds at all (`--dump`)
    /// The language for this run, over the one of the settings (`--lang en`); not stored.
    AOptional<Lang> lang;
};

/**
 * @brief Window: GameView for the story, plain AUI views for everything else (menus, choices, ending card).
 * @details
 * In game, the quick menu strip under the page has a "Меню" button (also Esc / right click): history (jump to any
 * page seen), save, load, settings. Every jump is a replay of the story to the position recorded for that page.
 *
 * After the first ending (any) the skip mode opens, as in Ren'Py: the «Пропуск» button of the strip or Tab turns it on,
 * a held Ctrl skips while held. It passes only clicks this machine has already shown (Persist::seen, in any playthrough)
 * and stops on the first new one, on a choice, an ending, a menu or a click of the player.
 */
class GameWindow : public AWindow {
public:
    explicit GameWindow(GameConfig config);

    /// Starts a new game: main story (empty name) or a sandbox. Returns false if there is no such sandbox.
    bool newGame(const AString& entry = {});

    /// Starts `slot.entry` and replays it to `slot.position`.
    /// With `chapter` (a chapter save), the replay reads on to that chapter's card whatever the slot's click count.
    bool load(const SaveSlot& slot, AOptional<AString> chapter = std::nullopt);

    /// Only the page on the window: no menu, no quick menu strip, the page gets the whole window (`--dump`).
    void prepareForDump();

    /// `--edit` (Debug): panels and text boxes of every page can be dragged; the page is shown complete (all text boxes
    /// at once) and a click moves on to the next page. The changes are written into the story sources.
    void setEditMode(bool on);
    /// The language for this run, over the one of the settings (not stored): `--lang`, aui-remote `game.lang`.
    void overrideLang(Lang lang);
    [[nodiscard]] bool editMode() const noexcept { return mEdit; }

    /// The window is closed while a session is played: its «quit» goes into the statistics (docs/ANALYTICS.md).
    void onCloseButtonClicked() override;

    /// The window went to the background (another window, a hidden tab, the phone's home screen): a race stops under the
    /// game menu, it does not drive on unseen.
    void onFocusLost() override;

    void advance();
    void chooseOption(size_t index);
    /// The tic-tac-toe being played, null when none is (aui-remote).
    [[nodiscard]] const _<ui::TicTacToeView>& ticTacToe() const noexcept { return mTicTacToe; }
    [[nodiscard]] const _<ui::RaceView>& raceView() const noexcept { return mRace; }
    [[nodiscard]] const _<ui::ClickerView>& clicker() const noexcept { return mClicker; }
    /// Shows the «получено достижение» card of the achievement `id` of GameConfig without storing it (aui-remote);
    /// false if there is no such achievement.
    bool showAchievementCard(AStringView id);
    /// The credits rolling, null when they are not (aui-remote `game.choose 0` skips them).
    [[nodiscard]] const _<ui::CreditsView>& creditsView() const noexcept { return mCredits; }

    /// The skip mode on (`toggled`: until turned off; otherwise while Ctrl is held). Nothing before the first ending.
    void startSkip(bool toggled);
    void stopSkip();
    [[nodiscard]] bool skipping() const noexcept { return mSkipTimer != nullptr; }
    void showMenu();
    /// The first launch (Persist::welcomed is false): the content warning, then the settings, then the main menu.
    void showWelcome();

    // game menu (in game only)
    void openGameMenu();
    /// The keys go to what is on top: the minigame the story has just opened (kn::race, kn::ticTacToe), else the page.
    /// After handle(): a focus on the page there would take the race's controls away (it is under the race).
    void focusOnTop();
    void closeGameMenu();
    /// Out of the game menu, wherever to: its loop and its sky go, the story's music comes back.
    void leavePause();
    /// The game menu goes bloody (ui::BLOODY_PAUSE): her disfigured face is under it (the horror rounds of «На краю
    /// контекста»), a page of hers in a horror chapter (Director::kuniInHorror), or she is sure to die on this playthrough
    /// (kn::doom()).
    [[nodiscard]] bool bloodyMenu() const;
    /// The minigame waiting under the game menu (a fight, the table), shown under its sky; the race has no sky.
    [[nodiscard]] _<AView> pausedMinigame() const;
    void showHistory();
    /// A page of the history clicked: back to it (confirmRollback first).
    void rollbackToPage(size_t index, const Position& at);
    void showSaveLoad(bool save);
    void showChapters();   // the saves the game makes itself at the start of every chapter, of this playthrough
    /// The point of the playthrough «Главы» are of: the far end of the one played, or the autosave from the main menu.
    [[nodiscard]] Position pathHere() const;
    /// The endings and achievements of GameConfig: the opened ones by name, the rest «?».
    void showEndings();
    void saveChapterStart();
    void showSettings();
    /// All the saves (Persist) as one text file, where the player picks (a download in the browser).
    void exportSaves();
    /// The saves of a file the player picks in place of this machine's, after a confirmation (Persist::imported).
    void importSaves();

    /// Pages of the history: seen ones, then the ones after the current page if the player jumped back.
    [[nodiscard]] std::vector<PageRecord> history() const;
    /// Index of the current page in history().
    [[nodiscard]] size_t currentPage() const;
    bool jumpToPage(size_t index);
    /// Replays the story to where the reader is (the same click, the same choices), with the pages ahead kept: the code
    /// of the scenes changed under the running game (hot code reload, src/main.cpp). False outside a game.
    bool replayHere();
    /// A hot reload linked rebuilt scenes in (src/main.cpp): `--edit` may write their sources again (SourceGuard::rebase),
    /// the page is replayed with the new code, and the drags refused before the reload are written (retryPending).
    void codeReloaded();
    /// Back to `to` by `go`: when that passes a choice and the playthrough is in no manual slot, asks first whether to
    /// save it (another choice there would leave it nowhere); `stay` is the «Отмена».
    void confirmRollback(const Position& to, std::function<void()> go, std::function<void()> stay);

    bool saveTo(unsigned slot);
    bool loadFrom(unsigned slot);

    // also used by aui-remote debug functions
    [[nodiscard]] const AString& state() const noexcept { return mState; }
    [[nodiscard]] const _<GameView>& gameView() const noexcept { return mGame; }
    [[nodiscard]] const Director& director() const noexcept { return mDirector; }
    [[nodiscard]] const AString& entry() const noexcept { return mEntry; }
    [[nodiscard]] const AString& lastError() const noexcept { return mLastError; }
    [[nodiscard]] const Persist& persist() const noexcept { return mPersist; }
    /// The play statistics (docs/ANALYTICS.md): the session being played and the answers of the server.
    [[nodiscard]] const _<StatsClient>& stats() const noexcept { return mStats; }
    /// «Глобальная статистика»: the choices of the last session and how the other players chose there.
    /// `back`: where «Назад» and Esc go (the ending card, the main menu); kept for the re-entries of the screen.
    void showOthers(std::function<void()> back);
    void showOthers() { showOthers(mOthersBack); }
    /// «Назад» of the screen (and Esc): the sound and the sky back as they were, then where it was opened from.
    void leaveOthers();
    /// data/stats/catalog.json: the choices the board may show, read once.
    [[nodiscard]] const stats::Catalog& choiceCatalog();
    /// The running entry is a menu extra: it must not write the autosave.
    [[nodiscard]] bool isExtra() const;

private:
    /// The only real randomness of the game (`roll()`; the numbers go into the save). `--edit` completes the page ahead
    /// on a scratch director (completePage): the numbers it draws past the position are kept and given to the game when
    /// it gets there, so the page shown is the page played. Without it the scratch drew from the deterministic default
    /// and showed the same tarot greeting every time.
    class Draws {
    public:
        /// The game's draw: a number the scratch already drew for this place, or a new one.
        uint32_t next(uint32_t n);
        /// The scratch's `k`-th draw past the position.
        uint32_t ahead(size_t k, uint32_t n);
        /// A new start or a load: nothing drawn ahead is valid any more.
        void clear() noexcept { mAhead.clear(); }

    private:
        struct Kept {
            uint32_t n;
            uint32_t value;
        };
        std::deque<Kept> mAhead;
        std::mt19937 mRng { std::random_device {}() };

        uint32_t fresh(uint32_t n) { return std::uniform_int_distribution<uint32_t>(0, n - 1)(mRng); }
    };

    GameConfig mConfig;
    ass::Font mFont;
    mutable Draws mDraws;   // completePage() is const and draws ahead
    Director mDirector;
    /// The story one page ahead of the player (kn/Scout.h): the art of the next page is loaded while this one is read.
    /// Its rolls are the game's own (Draws::ahead), the unlocks too.
    Scout mScout { [this](size_t k, uint32_t n) { return mDraws.ahead(k, n); },
                   [this](const AString& id) { return mPersist.unlocks.contains(id); } };
    AString mEntry;
    Persist mPersist;
    AOptional<SaveSlot> mSafeSave;   // the last choice (or the loaded save): where a pseudo-ending returns to
    _<Audio> mAudio;
    std::vector<AString> mHeldSounds;   // of a new page: played when its transition ends (playHeldSounds)
    AOptional<kn::LoopSound> mHeldLoop;
    void playHeldSounds();
    /// The scout reads the page the next click opens (kn/Scout.h) and GameView loads its art. Started when a page has
    /// settled, never between a click and its frame: to a saved page far into the story its replay is long.
    void scoutRead();
    /// Runs `f`, a step of the scout: what fails there must not fail the game. The scout knows nothing then, until the
    /// page has settled and scoutRead() starts it again.
    template <typename F>
    void scout(F&& f) {
        try {
            f();
        } catch (const std::exception& e) {
            ALogger::warn("Game") << "scout: " << e.what();
            mScout.reset();
        }
    }
    _<GameView> mGame;
    _<ui::TicTacToeView> mTicTacToe;   // the minigame being played (aui-remote `game.tictactoe`)
    _<ui::RaceView> mRace;             // the race being driven (aui-remote `game.race`)
    _<ui::ClickerView> mClicker;       // the clicker being fought (aui-remote `game.clicker`)
    _<ui::CreditsView> mCredits;       // the credits rolling (kn::credits)
    _<AViewContainer> mOverlay;   // menus / choices / ending card
    _<AView> mHud;                // quick menu strip
    _<AViewContainer> mGameRow, mGameColumn;   // the page and, with `--edit`, what is built around it (buildEditPanels)
    _<ui::AchievementLayer> mAchievements;   // «получено достижение» cards at the bottom (kn::achievement)
    _<ui::PauseSky> mMenuSky;    // under every screen opened from the main menu (its own sky, ui::MENU_SKY); the screens only darken it
    _<ui::PauseSky> mPauseSky;   // under every screen of the game menu while its loop plays (Audio::pause)
    _<ui::Veil> mVeil;            // the black of throughBlack, over everything
    _<AView> mSourcesAhead;       // `--edit`: ⚠ in the corner, a story source changed under the running game (hot reload builds)
    _<ALabel> mSourcesAheadText;
    _<ATimer> mSourcesTimer;
    bool mCheckingSources = false;     // a check is on the thread pool: ~250 stats, too long for the UI thread
    AOptional<AFuture<>> mSourcesCheck;
    AOptional<AFuture<>> mStoryBuildJob;
    bool mBuildingStory = false;
    AString mStoryBuildProgress;       // the last line of the build output: «[3/7] Building CXX object …»
    _<ATimer> mStoryBuildTimer;        // reads the build log while it runs
    AString mStoryBuildError;          // the first error of the last failed F9 build; empty = none
    std::vector<APath> mSourcesAheadNow;
    /// Shows ⚠ while a story source is ahead of the running code (SourceGuard::ahead): rebuild for the hot reload.
    _<AViewContainer> mAside;     // the buttons beside a gesture (Option::gesture): under the page, the page stays live
    _<AViewContainer> mSkipSlot;  // the «Пропуск» button of the strip (empty before the first ending)
    _<AViewContainer> mMenuSlot;  // the «Меню» button of the strip: made again when the language changes

    /// Stores `a` and, the first time on this machine, shows its card (kn::achievement, the gestures, `machine`).
    void award(const Achievement& a);
    void award(const AOptional<Achievement>& a) {
        if (a) award(*a);
    }
    /// The machine achievements (GameConfig::machine) that follow a step of the story.
    void machineAchievements(const StepResult& result);
    std::map<AString, unsigned> mChoiceMade;   // `regenerate`: how many times each choice point was chosen at
    bool mSkimming = false;       // `skim`: every click since the last chapter card was passed by the skip mode
    bool mSkipStep = false;       // the advance on the way is the skip mode's, not the player's
    _<ATimer> mIdleTimer;         // `idle`: started again on every click

    _<ATimer> mSkipTimer;         // runs while skipping
    bool mSkipToggled = false;    // on until turned off (button, Tab); otherwise only while Ctrl is held
    bool mClickSeen = false;      // the click on screen had been shown before it came now
    bool mMouse = false;          // the last press was a mouse click, not a tap: «Пропуск (ctrl)»
    void skipTick();
    /// Ctrl and Tab skip only when they are not someone else's: no overlay over the page (the redraw window, a menu)
    /// and no text box with the caret, where Ctrl moves by words and Tab is typed.
    [[nodiscard]] bool skipKeysFree() const;
    void updateSkipButton();
    /// The buttons of the quick menu strip in the current language.
    void updateHud();
    void buildEditPanels();
    /// The first ending opened the skip mode: the dialog that says so, then `next`.
    void showSkipUnlocked(std::function<void()> next);
    AString mState = "menu";
    AString mLastError;

    bool mEdit = false;
    /// `--edit` writes only sources whose lines are still the ones of this binary
    /// (the web has no process: AProcess::self() is null there, and no `--edit` either)
    edit::SourceGuard mSourceGuard { [] {
        auto self = AProcess::self();
        return self ? self->getPathToExecutable().fileModifyTime() : time_t {};
    }() };
    /// Which page of which playthrough a refused drag was made on: it is retried on that page only.
    struct EditedPage {
        AString entry;
        std::vector<ChoiceRecord> choices;
        size_t page = 0;
        bool operator==(const EditedPage&) const = default;
    };
    [[nodiscard]] EditedPage editedPage() const;
    /// A drag the guard refused (the source was ahead of the running code): saved in out/edit_pending.txt at once (a
    /// crash after the reload loses nothing) and written after the next reload, then its block is removed from there.
    struct RefusedEdit {
        EditedPage page;
        size_t generation = 0;   // SourceGuard::generation() when it was refused: retried after a later one
        edit::PageEdit edit;
        AString pendingBlock;
    };
    std::vector<RefusedEdit> mRefused;
    void writeEdit(const edit::PageEdit& e);
    /// Writes the refused drags of the page on screen, if a reload came after them.
    void retryPending();
    void checkSources();
    AFuture<> lookForSourcesAhead();
    void showSourcesAhead();
    /// `--edit`: F9 rebuilds the story (edit::storyBuild), the hot reload links it in (codeReloaded).
    AFuture<> rebuildStory();
    /// The page the reader is on as it is when read to the end (a scratch replay): what `--edit` shows.
    [[nodiscard]] AOptional<Page> completePage() const;

    bool mFromGame = false;        // the current screen was opened from the game menu
    std::deque<PageRecord> mFuture;   // pages after the current one, kept after jumping back in history
    size_t mSeenPages = 0;
    /// The furthest point of the playthrough: the current one, or the last page ahead after a jump back.
    struct PathEnd {
        Position position;
        std::vector<PageRecord> pages;   // the history up to it
    };
    [[nodiscard]] PathEnd pathEnd() const;
    /// A manual save of `at` into `slot`, with `shot` (may be null) as its thumbnail.
    void writeSlot(unsigned slot, const PathEnd& at, const _<AImage>& shot);
    _<AImage> mShot;               // the page as it was when the game menu opened; becomes a save thumbnail
    unsigned mSlotPage = 0;        // page of the save/load grid
    std::function<void()> mConfirmNo;   // Esc on a confirmation
    AAsyncHolder mAsync;               // the file dialogs of exportSaves/importSaves

    [[nodiscard]] AOptional<Director::Entry> resolve(const AString& entry) const;
    void handle(StepResult result);
    template <typename F>
    void guarded(F&& f);
    void showChoices(const std::vector<AString>& options);
    _<AView> playerChoiceDialog(const std::vector<AString>& options);
    void showInteraction(const Interaction& interaction);   // kn::interact: a gesture on the panel, no buttons
    void showRace(const RaceArgs& args);   // kn::race: the 3D race over the whole window
    void showClicker(const ClickerArgs& args);   // kn::clicker: the fight over the whole window
    void showCredits(const CreditsArgs& args);   // kn::credits: the roll over the whole window, no HUD
    /// Forget the minigame on screen (kn::race, kn::ticTacToe): decided, or left for another chapter / the menu. A race
    /// left behind kept the page hidden under it (setOverlay: `mRace->covers()`), the next chapter came up black.
    void dropMinigame();
    void restartRace();   // the game menu over a race: «Перезапустить заезд»
    void showTicTacToe(const TicTacToeArgs& args);   // kn::ticTacToe: the minigame over the whole window   // kn::ChoiceFrom::PLAYER: a Windows 95 dialog
    void showEnding(const EndingArgs& ending);
    /// The ending card itself (showEnding stores the ending first): «Глобальная статистика» on it once the session went.
    void showEndingCard();
    struct EndingCardArgs {
        EndingArgs ending;
        bool firstEnding = false;   // it opened the skip mode: «В меню» says so first
        bool others = false;        // the session went to the server: its stats screen can be opened
    };
    AOptional<EndingCardArgs> mEndingCard;
    std::function<void()> mOthersBack;
    AOptional<stats::Catalog> mCatalog;
    bool mOthersFromEnding = false;
    bool mOthersShowAll = false;   // «Глобальная статистика»: false = only the choices this playthrough met (default, no spoilers), true = the whole board
    /// Endings and achievements with global unlock rates. At an ending, only the unlocked cards are shown.
    [[nodiscard]] _<AViewContainer> unlockPlates(const AOptional<stats::Response>& response, bool openedOnly);
    void fillOthersChoices(const _<AViewContainer>& list);
    /// sendStats is off: the ending asks to send this one playthrough, `then` with the answer.
    void showStatsOffer(std::function<void(bool)> then);

    // the play statistics (docs/ANALYTICS.md)
    _<StatsClient> mStats;
    /// The session of this run is recorded: the story or a sandbox, not a menu extra, `--dump` or `--edit`.
    [[nodiscard]] bool recording() const;
    void record(stats::EventData data);
    /// The chapter of the page on screen, in Russian.
    [[nodiscard]] AString statsChapter() const;
    /// A choice is on screen: when it came and what it asked, for its event when it is made.
    struct ShownChoice {
        double at = 0;   // PlayLog::unpausedSeconds
        AString prompt;
    };
    AOptional<ShownChoice> mShownChoice;
    /// A load plays the story up to the save: the playthrough is entered already (the chapter saves made on the way
    /// carry its id), but nothing of that is recorded.
    bool mReplaying = false;
    void noteChoiceShown();
    void recordChoice(size_t index);
    /// After a load replayed the save: the choices the replay re-made (Director::replayedChoices), into the session, so
    /// a playthrough continued from a save has the full choice history. Only when the session carries no choice event
    /// yet — a save already played in a stats session keeps its own events — so nothing is ever double-counted.
    void reconstructChoices(StatsClient::Clock::time_point now);
    /// A minigame is decided: `game` "race" | "clicker" | "tictactoe", `result` "win" | "lose" | "draw".
    void recordMinigame(AString game, AString result, AOptional<unsigned> place = std::nullopt);
    double mMinigameAt = 0;        // when the minigame on screen began (PlayLog::unpausedSeconds)
    unsigned mMinigameAttempts = 1;   // the race restarted from the game menu counts again
    /// The playthrough is left unfinished (a new game over it, the window closed): its «quit», sent if allowed.
    void quitSession();
    /// The session id for a save made now (SaveSlot::session); empty without the statistics.
    [[nodiscard]] AString playthrough() const;
    /// The sessions the saves refer to: their logs are kept (StatsClient::prune).
    [[nodiscard]] std::set<AString> playthroughs() const;
    void showConfirm(AString question, std::function<void()> onYes, std::function<void()> onNo);
    /// A message with one button «OK»; `onOk` also on Esc. `path` goes on its own line, broken at any letter: a path
    /// has no spaces to wrap at and stuck out of a phone.
    void showNotice(AString text, std::function<void()> onOk, AString path = {});
    void setOverlay(_<AView> content);
    /// «Продолжить», «Загрузить», a chapter, a page of the history, a new game: the screen and the sound fade to black
    /// and silence, `act` changes the scene there, then both fade in again. One after the other, never a cross-fade
    /// (author, 2026-11-23). In `--dump` and `--edit` `act` runs at once.
    void throughBlack(std::function<void()> act);
    void showGameMenu();
    void back();   // from a screen: to the game menu or the main menu
    void autosave();
    void syncHistory();
    void captureShot();
    void applySettings();
    /// `text` as the player sees it: starred out with the «Цензурировать мат» setting (kn::censorProfanity).
    [[nodiscard]] AString shown(AStringView text) const;
    /// The hint under shown option `option` (kn::Option::hint) as the player sees it; empty when it has none.
    [[nodiscard]] AString hintOf(size_t option) const;
    [[nodiscard]] bool inGame() const;
};

}   // namespace kn
