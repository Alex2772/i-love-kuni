#include "GameWindow.h"

#include <AUI/View/AAbstractTypeable.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ASpacerExpanding.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Image/png/PngImageLoader.h>
#include <AUI/IO/AFileOutputStream.h>
#include <AUI/Platform/AProcess.h>

#include <chrono>
#include <ctime>
#include <random>

#include "kn/Censor.h"
#include "kn/Lang.h"
#include "kn/Paths.h"
#include "kn/Registry.h"
#include "kn/Resources.h"
#include "kn/StatsNet.h"
#include "kn/ui/AchievementLayer.h"
#include "kn/ui/RaceView.h"
#include "kn/ui/ClickerView.h"
#include "kn/ui/CreditsView.h"
#include "kn/ui/RedrawDialog.h"
#include "kn/ui/TicTacToeView.h"
#include "kn/ui/Widgets.h"

using namespace declarative;
using namespace ass;

namespace kn {

static constexpr auto LOG_TAG = "Game";

uint32_t GameWindow::Draws::next(uint32_t n) {
    if (mAhead.empty()) return fresh(n);
    const Kept kept = mAhead.front();
    mAhead.pop_front();
    if (kept.n == n) return kept.value;
    mAhead.clear();   // the story went another way than the scratch did
    return fresh(n);
}

uint32_t GameWindow::Draws::ahead(size_t k, uint32_t n) {
    // the scratch draws in order, k never skips past the kept ones
    if (k < mAhead.size()) {
        if (mAhead[k].n == n) return mAhead[k].value;
        mAhead.resize(k);   // what was kept past a mismatch was for another way
    }
    mAhead.push_back({ .n = n, .value = fresh(n) });
    return mAhead.back().value;
}

GameWindow::GameWindow(GameConfig config)
  : AWindow(config.windowTitle, 540_dp, 810_dp),
    mConfig(std::move(config)),
    mFont { res::url("fonts/" + mConfig.fontFile) } {
    mDirector.setDrawSource([this](uint32_t n) { return mDraws.next(n); });
    mDirector.setUnlockedSource([this](const AString& id) { return mPersist.unlocks.contains(id); });
    mDirector.setInvariantSink([](AString what) { ALogger::warn(LOG_TAG) << "story invariant: " << what; });
    mAudio = _new<Audio>();
    if (!mConfig.audio) mAudio->disable();
    mGame = _new<GameView>(mConfig.fontFile, mConfig.shoutFontFile);
    mPersist = Persist::load();
    if (mPersist.installId.empty()) {
        mPersist.installId = stats::uuid4();
        mPersist.store();
    }
    mStats = _new<StatsClient>(StatsClient::Config {
        .dir = saveDir().file("stats"),
        .installId = mPersist.installId,
        .build = mConfig.build,
        .url = stats::endpoint(),
        .onBoard = [this] {
            if (mState == "menu") showMenu();
            else if (mState == "others") showOthers();
            else if (mState == "endings") showEndings();
        },
        .unlockSnapshot = [this] {
            stats::Unlocks unlocked;
            for (const auto& card : mConfig.endings) {
                if (auto key = endingKey(card.ending); mPersist.endings.contains(key)) {
                    unlocked.endings.push_back(std::move(key));
                }
            }
            for (const auto& achievement : mConfig.achievements) {
                if (mPersist.achievements.contains(AString(achievement.id))) {
                    unlocked.achievements.emplace_back(achievement.id);
                }
            }
            return unlocked;
        },
    });
    applySettings();

    connect(mGame->advanceRequested, [this] {
        if (skipping()) stopSkip();   // a click of the player stops the skip mode, as in Ren'Py
        else advance();
    });
    connect(mGame->menuRequested, me::openGameMenu);
    connect(mGame->stutterChanged, [this](bool on) { mAudio->stutter(on); });
    connect(mGame->soundRequested, [this](const AString& id) { mAudio->sound(id); });
    connect(mGame->pageSettled, [this] {
        playHeldSounds();
        scoutRead();
    });
    connect(mGame->achieved, [this](const Achievement& a) { award(a); });
    connect(mGame->previousPageRequested, [this] {
        if (mEdit && mState == "game" && currentPage() > 0) jumpToPage(currentPage() - 1);
    });
    connect(mGame->pageEdited, me::writeEdit);
    // the mouse has Ctrl to hint on «Пропуск», a finger does not. `pressed` comes before the press goes down to the
    // views, and the strip is laid out at once: the press on the button itself finds the new one in place and clicks
    connect(pressed, [this](APointerIndex index) {
        mStats->log().touch(StatsClient::Clock::now());
        const bool mouse = !index.isFinger();
        if (std::exchange(mMouse, mouse) == mouse) return;
        updateSkipButton();
        mHud->forceUpdateLayoutRecursively();
    });
    connect(keyDown, [this](AInput::Key key) {
        mStats->log().touch(StatsClient::Clock::now());
        if (key == AInput::F9 && mEdit) {
            mStoryBuildJob = rebuildStory();
            return;
        }
        if ((key == AInput::TAB || key == AInput::LCONTROL || key == AInput::RCONTROL) && !skipKeysFree()) return;
        if (key == AInput::TAB) {
            if (mSkipToggled) stopSkip();
            else startSkip(true);
            return;
        }
        if (key == AInput::LCONTROL || key == AInput::RCONTROL) {
            if (!skipping()) startSkip(false);
            return;
        }
        if (key != AInput::ESCAPE) return;
        if (mState == "credits" && mCredits) mCredits->skip();   // no menu over the roll: Esc skips it, like a click
        else if (mState == "game" || mState == "choice" || mState == "minigame") openGameMenu();
        else if (mState == "game_menu") closeGameMenu();
        else if (mState == "confirm" && mConfirmNo) mConfirmNo();
        else if (mState == "others") leaveOthers();
        else if (mState == "history" || mState == "save" || mState == "load" || mState == "settings" ||
                 mState == "endings") back();
    });

    // quick menu: a strip under the page, so it never covers bubbles; off the bottom edge and away from the right
    // one, so the rounded corner of an iPhone screen does not eat the button
    const auto hudHeight = 38_dp;
    mGame->setBottomInset(int(hudHeight.getValuePx()));
    mHud = Vertical {
        SpacerExpanding {},
        Horizontal {
            SpacerExpanding {},
            mSkipSlot = Horizontal {} AUI_OVERRIDE_STYLE { Margin { 0, 8_dp, 0, 0 } },
            mMenuSlot = Horizontal {},
        } AUI_OVERRIDE_STYLE { FixedSize { {}, hudHeight }, Padding { 0, 32_dp, 8_dp, 0 }, ATextAlign::RIGHT },
    } AUI_OVERRIDE_STYLE { Expanding() };

    mOverlay = Centered {} AUI_OVERRIDE_STYLE { Expanding() };
    mAchievements = _new<ui::AchievementLayer>(mFont, hudHeight + 8_dp);
    // data/sound/achievement.ogg (tools/music/render.py): E G A of Kuni's theme on bells
    connect(mAchievements->cardShown, [this] { mAudio->sound("achievement"); });
    mAside = Vertical {} AUI_OVERRIDE_STYLE { Expanding() };
    mAside->setVisibility(Visibility::GONE);
    updateHud();

    // the ⚠ of «На краю контекста»: the code on screen is not the code in the editor
    mSourcesAhead = Vertical {
        Horizontal {
            Label { "⚠" } AUI_OVERRIDE_STYLE { mFont, FontSize { 22_pt }, TextColor { AColor(1.f, 0.78f, 0.2f) } },
            Vertical {
                Label { "Исходники изменены" } AUI_OVERRIDE_STYLE { mFont, FontSize { 11_pt }, TextColor { AColor::WHITE } },
                mSourcesAheadText = Label {} AUI_OVERRIDE_STYLE { mFont, FontSize { 9_pt }, TextColor { AColor(1, 1, 1, 0.75f) } },
            } AUI_OVERRIDE_STYLE { LayoutSpacing { 2_dp } },
        } AUI_OVERRIDE_STYLE {
            LayoutSpacing { 8_dp }, Padding { 6_dp, 12_dp }, BackgroundSolid { AColor(0, 0, 0, 0.72f) }, BorderRadius { 6_dp },
        },
        SpacerExpanding {},
    } AUI_OVERRIDE_STYLE { Expanding(), Padding { 8_dp } };
    mSourcesAhead->setVisibility(Visibility::GONE);

    setContents(Stacked {
        mGameRow = Horizontal {   // `--edit` puts its panels beside the page and its status and toolbar over and under it
            mGameColumn = Vertical { mGame AUI_OVERRIDE_STYLE { Expanding() } } AUI_OVERRIDE_STYLE { Expanding() },
        } AUI_OVERRIDE_STYLE { Expanding() },
        mAside,
        mOverlay,
        mHud,
        mAchievements,   // over the menus too: a card never waits for the player to close them
        mVeil = _new<ui::Veil>(),
        mSourcesAhead,
    } AUI_OVERRIDE_STYLE {
        BackgroundSolid { AColor(0.13f, 0.12f, 0.14f) },
        Padding { 0 },   // setContents gives this style to the window: no default AWindow padding, the page goes up to the edges
    });

    if (mPersist.welcomed) showMenu();
    else showWelcome();

    // after the constructor: `--dump` and `--edit` are set by then, and they send nothing. The window lives as long as
    // the event loop (src/main.cpp), and weak_from_this() is still empty here
    AThread::main()->enqueue([this] {
        if (mState == "dump" || mEdit || !stats::available()) return;
        if (mPersist.settings.sendStats) {
            mStats->queueLeftover();   // a session a crash or a closed tab left unsent
            mStats->flush();
        }
        mStats->prune(playthroughs());
    });
}

void GameWindow::onFocusLost() {
    AWindow::onFocusLost();
    if (mState == "minigame" && mRace) openGameMenu();
}

AOptional<Director::Entry> GameWindow::resolve(const AString& entry) const {
    if (entry.empty()) {
        if (!mConfig.entry) return std::nullopt;
        return Director::Entry(mConfig.entry);
    }
    auto it = sandboxes().find(entry);
    if (it == sandboxes().end()) return std::nullopt;
    return Director::Entry(it->second);
}

void GameWindow::setOverlay(_<AView> content) {
    mOverlay->removeAllViews();
    if (content && mPauseSky) {
        // the menu's see-through sky under all of its screens, over the paused game: the fight or the table, if one is on
        if (auto game = pausedMinigame()) mOverlay->addView(std::move(game));
        mOverlay->addView(mPauseSky);
    } else if (content && !mFromGame && (mState == "menu" || mState == "settings" || mState == "chapters" ||
                                         mState == "endings" || mState == "load" || mState == "confirm")) {
        // the main menu's night stays under the screens that open from it (they darken it with their own shade)
        if (!mMenuSky) mMenuSky = _new<ui::PauseSky>(ui::MENU_SKY);
        mMenuSky->setGain(mState == "menu" ? 1.f : 3.5f);
        mOverlay->addView(mMenuSky);
    }
    mAside->removeAllViews();   // a gesture's buttons go with any screen change; showInteraction puts them back
    mAside->setVisibility(Visibility::GONE);
    if (content) {
        mOverlay->addView(content);
        mOverlay->setVisibility(Visibility::VISIBLE);
    } else {
        mOverlay->setVisibility(Visibility::GONE);
    }
    mGame->setInputLocked(content != nullptr);
    // a race that covers the page keeps it hidden (RaceView::onCovers); anything else shows it again
    mGame->setVisibility(mRace && mRace->covers() ? Visibility::INVISIBLE : Visibility::VISIBLE);
    // a minigame keeps «Меню»: a phone has no Esc to pause it; «Пропуск» has nothing to skip there
    const bool minigame = mState == "minigame";
    mHud->setVisibility(mState == "game" || mState == "choice" || minigame ? Visibility::VISIBLE : Visibility::GONE);
    mSkipSlot->setVisibility(minigame ? Visibility::GONE : Visibility::VISIBLE);
}

_<AView> GameWindow::pausedMinigame() const {
    if (mDirector.wait() != Wait::CHOICE) return nullptr;
    if (mClicker && mDirector.choiceStyle().clicker) return mClicker;
    if (mTicTacToe && mDirector.choiceStyle().ticTacToe) return mTicTacToe;
    return nullptr;
}

void GameWindow::throughBlack(std::function<void()> act) {
    // half of the fade: the page turn of a new chapter (Transition::FADE) is about as long
    static constexpr auto HALF = std::chrono::milliseconds(450);
    if (mState == "dump" || mEdit) {
        act();
        return;
    }
    mAudio->veil(0, HALF);
    mVeil->through(HALF, [this, act = std::move(act)] {
        mAudio->hush();   // the old music is off before the new scene asks for its own: no cross-fade
        mGame->clearPage();   // and the old page does not turn into the new one
        act();
        mAudio->veil(1, HALF);
    });
}

void GameWindow::prepareForDump() {
    mState = "dump";
    setOverlay(nullptr);
    mHud->setVisibility(Visibility::GONE);
    mGame->setBottomInset(0);
}

bool GameWindow::inGame() const {
    return !mDirector.pages().empty() && (mDirector.wait() == Wait::CLICK || mDirector.wait() == Wait::CHOICE) &&
           mState != "menu" && mState != "ending";
}

template <typename F>
void GameWindow::guarded(F&& f) {
    try {
        f();
    } catch (const std::exception& e) {
        // a broken story must not kill the app: log, back to menu, show the error there
        mLastError = e.what();
        ALogger::err(LOG_TAG) << "story error: " << e.what();
        showMenu();
    }
}

bool GameWindow::newGame(const AString& entry) { return load({ .entry = entry, .position = {} }); }

bool GameWindow::load(const SaveSlot& slot, AOptional<AString> chapter) {
    auto fn = resolve(slot.entry);
    if (!fn) {
        ALogger::err(LOG_TAG) << "no such entry: \"" << slot.entry << "\"";
        return false;
    }
    // a new game or another playthrough over the one being played: that one is left
    if (mStats->log().live() && (slot.position == Position {} || mStats->sessionId().valueOr(AString {}) != slot.session)) {
        quitSession();
    }
    mEntry = slot.entry;
    mSafeSave = slot;
    mDraws.clear();
    mScout.reset();   // another story or another place of this one: the scout is started again when the page has settled
    mLastError.clear();
    mFromGame = false;
    mFuture.clear();
    mSeenPages = 0;
    mSkimming = false;   // the chapter did not start under the skip mode here
    mState = "game";
    leavePause();   // loaded from the game menu: whatever the save plays comes in
    dropMinigame();   // a race paused under the game menu must not hide the chapter loaded over it
    setOverlay(nullptr);
    bool fresh = slot.position == Position {};
    const auto now = StatsClient::Clock::now();
    if (recording()) {
        if (fresh) mStats->newSession(now);
        else mStats->enter(slot.session, now);
    }
    mReplaying = !fresh;
    AUI_DEFER { mReplaying = false; };
    guarded([&] {
        auto result = [&] {
            if (chapter && !fresh) {
                auto r = mDirector.startAtChapter(*fn, slot.position, *chapter);
                if (!mDirector.replayDiverged()) return r;
                // not on the saved path any more: as far as the save still matches, not on to wherever choices lead
                ALogger::warn(LOG_TAG) << "no chapter \"" << *chapter << "\" on the saved path";
            }
            return mDirector.start(*fn, fresh ? nullptr : &slot.position);
        }();
        if (mDirector.replayDiverged()) {
            ALogger::warn(LOG_TAG) << "the story changed since the save; resumed at the last matching point";
        }
        handle(std::move(result));
    });
    mReplaying = false;
    if (recording()) {
        if (!fresh) {
            // the replay re-made the earlier choices with mReplaying on, so none of them reached the session: put
            // them back before the load event, so a loaded playthrough carries the whole choice history
            reconstructChoices(now);
            mStats->log().add(stats::LoadEvent { .chapter = statsChapter() }, now);
        }
        if (mDirector.wait() == Wait::CHOICE) noteChoiceShown();   // loaded at a choice: handle() recorded nothing
        mStats->store();
    }
    focusOnTop();
    return true;
}

namespace {
/// The editor: $KN_IDE, else the first VS Code of $PATH. Called as `<ide> --reuse-window --goto <file>:<line>`: the file
/// opens as a tab of the window already there, not in a new one.
AOptional<APath> ideLauncher() {
    if (auto env = std::getenv("KN_IDE"); env && *env) return APath(env);
    auto path = std::getenv("PATH");
    if (!path) return std::nullopt;
    for (AStringView name : { "code", "code-insiders", "codium" }) {
        for (const auto& dir : AString(path).split(':')) {
            if (auto exe = APath(dir) / AString(name); exe.isRegularFileExists()) return exe;
        }
    }
    return std::nullopt;
}

/// `origin` = `story/src/ch7/Bridge.cpp:42` (Panel::origin, Bubble::origin): the IDE opens the file on that line.
void openInIde(AStringView origin) {
#ifndef __EMSCRIPTEN__   // no `--edit` in the browser
    const auto colon = origin.rfind(':');
    if (colon == AStringView::NPOS) return;
    auto ide = ideLauncher();
    if (!ide) {
        ALogger::warn(LOG_TAG) << "edit: no IDE to open " << origin << ": install VS Code or set KN_IDE";
        return;
    }
    auto file = edit::repositoryRoot() / AString(origin.substr(0, colon));
    AProcess::create({ .executable = *ide,
                       .args = AProcess::ArgStringList { { "--reuse-window", "--goto",
                                                           file + ":" + AString(origin.substr(colon + 1)) } } })
        ->run(ASubProcessExecutionFlags::DETACHED);
#endif
}
}   // namespace

/// `--edit` only (Debug): the panels around the page are never built for the game itself.
void GameWindow::buildEditPanels() {
    auto sidebar = _new<ui::EditSidebar>("Page Overview");
    auto moments = _new<ui::EditSidebar>("Moments");
    connect(mGame->editToggleRows.changed, moments, [moments](const AVector<ui::EditRow>& rows) { moments->rows = rows; });
    connect(mGame->editRows.changed, sidebar, [sidebar](const AVector<ui::EditRow>& rows) { sidebar->rows = rows; });
    connect(sidebar->picked, this, [this](const ui::EditRow& row) {
        mGame->editPick(row);
        mGame->focus();   // Del, arrows and the rest keep going to the page
    });
    auto toolbar = _new<ui::EditToolbar>();
    connect(mGame->editToolbarRows.changed, toolbar, [toolbar](const AVector<ui::EditToolRow>& rows) { toolbar->rows = rows; });
    connect(toolbar->picked, this, [this](const ui::EditTool& tool) {
        mGame->editToolPress(tool);
        mGame->focus();
    });
    auto status = Label { AUI_REACT(mGame->editStatusLine) } AUI_OVERRIDE_STYLE {
        FontSize { 8_pt }, TextColor { AColor::WHITE }, Padding { 2_dp, 6_dp }, BackgroundSolid { AColor(0, 0, 0, 0.7f) },
    };
    // two rows of buttons are always there: the page does not jump when a text box is selected
    toolbar AUI_OVERRIDE_STYLE { MinSize { {}, 80_dp } };
    mGameRow->addView(0, moments);
    mGameRow->addView(sidebar);
    connect(mGame->sourceRequested, this, [](const AString& origin) { openInIde(origin); });
    connect(mGame->redrawRequested, this, [this](const GameView::RedrawRequest& r) {
        setOverlay(_new<ui::RedrawDialog>(ui::RedrawDialog::Args {
            .id = r.id,
            .previous = r.previous,
            .aspect = r.aspect,
            .onClose = [this] {
                setOverlay(nullptr);
                mGame->focus();
            },
            .onReplaced = [this](const AString& id) { mGame->reloadImage(id); },
        }));
    });
    mGameColumn->addView(0, status);
    mGameColumn->addView(toolbar);
}

void GameWindow::setEditMode(bool on) {
    if (on) mScout.reset();   // `--edit` reads the page ahead its own way (completePage)
    if (on && !mEdit) buildEditPanels();
    mEdit = on;
    // `--edit` in a hot reload build (CMakeLists.txt): the ⚠ of a source ahead of the code
    mSourcesTimer = nullptr;
    mSourcesAhead->setVisibility(Visibility::GONE);
    if (on && !edit::SourceGuard::registeredObjects().empty()) {
        mSourcesTimer = _new<ATimer>(std::chrono::seconds(1));
        connect(mSourcesTimer->fired, me::checkSources);
        mSourcesTimer->start();
    }
    edit::recordCallers(on);   // the panels built from now on know who called their helper (kn/edit/Callers.h)
    mGame->setEditMode(on);
}

namespace {
/// A kn::interact: a gesture on the panel is the only option (Option::gesture among buttons is a real choice).
bool isGestureOnly(const Director& d) {
    return d.wait() == Wait::CHOICE && d.choiceStyle().interact && d.options().size() == 1;
}
}   // namespace

AOptional<Page> GameWindow::completePage() const {
    auto fn = resolve(mEntry);
    if (!fn) return std::nullopt;
    Director scratch;
    scratch.setDrawSource([this, k = size_t(0)](uint32_t n) mutable { return mDraws.ahead(k++, n); });
    scratch.setUnlockedSource([this](const AString& id) { return mPersist.unlocks.contains(id); });
    scratch.setInvariantSink([](AString) {});   // the real run logs it
    auto position = mDirector.position();
    scratch.start(*fn, &position);
    Page last = scratch.page();
    for (;;) {
        StepResult r;
        if (scratch.wait() == Wait::CLICK) r = scratch.advance();
        else if (isGestureOnly(scratch)) r = scratch.choose(0);   // the gesture is made, the page reads on
        else break;
        if (r.newPage) break;
        last = scratch.page();
    }
    return last;
}

void GameWindow::advance() {
    if (mState != "game" || mDirector.wait() != Wait::CLICK) return;
    if (!mSkipStep) mSkimming = false;   // a click read by hand: the chapter is not skimmed
    guarded([&] {
        if (!mEdit) {
            scout([&] { mScout.willClick(mDirector); });
            auto result = mDirector.advance();
            scout([&] { mScout.stepped(mDirector); });
            handle(std::move(result));
            return;
        }
        // `--edit`: the page is shown complete, a click leaves it: read through to the next page (or choice)
        StepResult result = mDirector.advance();
        while (!result.newPage && result.wait == Wait::CLICK) {
            for (const auto& a : result.achievements) award(a);
            result = mDirector.advance();
        }
        handle(std::move(result));
    });
}

void GameWindow::startSkip(bool toggled) {
    if (!mPersist.skipUnlocked() || mState != "game") return;
    mSkipToggled = mSkipToggled || toggled;
    if (!mSkipTimer) {
        mSkipTimer = _new<ATimer>(std::chrono::milliseconds(60));   // Ren'Py's skip delay is 75 ms
        connect(mSkipTimer->fired, this, [this] { skipTick(); });
        mSkipTimer->start();
    }
    updateSkipButton();
}

void GameWindow::stopSkip() {
    if (auto timer = std::exchange(mSkipTimer, nullptr)) timer->stop();
    mSkipToggled = false;
    updateSkipButton();
}

bool GameWindow::skipKeysFree() const {
    if (mOverlay->getVisibility() == Visibility::VISIBLE) return false;
    return !_cast<AAbstractTypeable>(getFocusedView());
}

void GameWindow::skipTick() {
    const bool held = skipKeysFree() && (AInput::isKeyDown(AInput::LCONTROL) || AInput::isKeyDown(AInput::RCONTROL));
    if (!mSkipToggled && !held) {
        stopSkip();
        return;
    }
    if (mState != "game" || mDirector.wait() != Wait::CLICK) {   // a choice, an ending, a menu
        stopSkip();
        return;
    }
    if (!mGame->pageDrawn()) return;   // every step is seen at least for a frame: the art loads, then the next one
    mSkipStep = true;
    advance();
    mSkipStep = false;
    mGame->skipAnimations();
    // the first new line is shown and read; `--edit` marks only the first click of a page seen and the author knows
    // the text: the skip there runs on to a choice
    if (mState != "game" || (!mClickSeen && !mEdit)) stopSkip();
}

void GameWindow::updateSkipButton() {
    mSkipSlot->removeAllViews();
    if (!mPersist.skipUnlocked()) return;
    mSkipSlot->addView(ui::smallButton(mFont, mMouse ? tr("Пропуск (ctrl)") : tr("Пропуск"), [this] {
        if (mSkipToggled) stopSkip();
        else startSkip(true);
    }, skipping()));
}

void GameWindow::updateHud() {
    mMenuSlot->removeAllViews();
    mMenuSlot->addView(ui::smallButton(mFont, tr("Меню"), [this] { openGameMenu(); }));
    updateSkipButton();
}

void GameWindow::showSkipUnlocked(std::function<void()> next) {
    setOverlay(Centered { ui::win95Dialog(mFont, tr("Автопролистывание"),
                                          tr("Вам доступно автопролистывание: кнопка «Пропуск» под страницей (или Tab, или "
                                             "зажатый Ctrl) листает уже прочитанное до нового текста или выбора."),
                                          { ui::win95Button(tr("ОК"), std::move(next)) }) } AUI_OVERRIDE_STYLE {
        Expanding(), BackgroundSolid { AColor(0, 0, 0, 0.35f) }, Padding { 0, 16_dp } });
}

void GameWindow::chooseOption(size_t index) {
    // the minigame is a choice too: aui-remote (game.choose, game.replay) may decide it without playing
    if (mState != "choice" && mState != "minigame" && mState != "credits") return;
    if (!mDirector.choiceStyle().indexIsValue() && index >= mDirector.options().size()) return;
    recordChoice(index);
    mState = "game";
    if (mConfig.machine.regenerate && !mDirector.choiceStyle().fullScreen() && !mDirector.choiceStyle().interact) {
        // the same choice point again: a load (a slot, the history, a pseudo-ending) took the player back to it
        const auto p = mDirector.position();
        AString key = mEntry + ":" + AString::number(p.steps);
        for (const auto& c : p.choices) key += "," + AString::number(c.index);
        if (++mChoiceMade[key] >= MachineAchievements::REGENERATE_TIMES) award(mConfig.machine.regenerate);
    }
    dropMinigame();
    mGame->setInteraction(std::nullopt);   // made, or decided without it (aui-remote game.choose)
    setOverlay(nullptr);
    guarded([&] {
        scout([&] { mScout.willChoose(mDirector, index); });
        auto result = mDirector.choose(index);
        scout([&] { mScout.stepped(mDirector); });
        handle(std::move(result));
    });
    focusOnTop();
}

void GameWindow::dropMinigame() {
    mTicTacToe = nullptr;
    mRace = nullptr;
    mClicker = nullptr;
    mCredits = nullptr;
}

void GameWindow::focusOnTop() {
    if (mRace) {
        mRace->focus();
        return;
    }
    if (mTicTacToe) {
        mTicTacToe->focus();
        return;
    }
    if (mClicker) {
        mClicker->focus();
        return;
    }
    if (mCredits) {
        mCredits->focus();
        return;
    }
    mGame->focus();
}

bool GameWindow::isExtra() const {
    if (mEntry.empty()) return false;
    for (const auto& x : mConfig.menuExtras) {
        if (x.entry == mEntry) return true;
    }
    return false;
}

void GameWindow::autosave() {
    // a reading from the menu is not the story: «Продолжить» must still lead to it; the clicks seen there are stored
    if (!isExtra()) mPersist.autosave = SaveSlot { .entry = mEntry, .position = mDirector.position(), .session = playthrough() };
    if (recording()) mStats->store();   // before the store: the web build writes the folder out after it
    mPersist.store();
}

/// Every chapter card is a restart point of its own: the player may go back to the start of any chapter reached.
void GameWindow::saveChapterStart() {
    const auto& page = mDirector.page();
    if (!page.chapterTitle || mEntry != AString {}) return;   // sandboxes don't write real saves
    std::pair<AString, SaveSlot> save { *page.chapterTitle, SaveSlot { .entry = mEntry, .position = mDirector.position(), .session = playthrough() } };
    // one save per chapter: a renumbered chapter takes its new title, the copies under its old ones go
    auto& saves = mPersist.chapterSaves;
    const auto same = [name = chapterName(save.first)](const auto& s) { return chapterName(s.first) == name; };
    if (auto it = std::ranges::find_if(saves, same); it != saves.end()) {
        *it = std::move(save);
        saves.erase(std::remove_if(std::next(it), saves.end(), same), saves.end());
    } else {
        saves.push_back(std::move(save));
    }
    mPersist.store();
}

void GameWindow::syncHistory() {
    // pages reached again after a jump back eat the remembered future; a different page means the player took
    // another path, and the future is gone
    const auto& pages = mDirector.pages();
    for (; mSeenPages < pages.size(); ++mSeenPages) {
        if (mFuture.empty()) continue;
        if (mFuture.front().start == pages[mSeenPages].start) mFuture.pop_front();
        else mFuture.clear();
    }
}

std::vector<PageRecord> GameWindow::history() const {
    std::vector<PageRecord> all = mDirector.pages();
    all.insert(all.end(), mFuture.begin(), mFuture.end());
    return all;
}

size_t GameWindow::currentPage() const { return mDirector.pages().empty() ? 0 : mDirector.pages().size() - 1; }

bool GameWindow::jumpToPage(size_t index) {
    auto all = history();
    if (index >= all.size() || !inGame()) return false;
    std::deque<PageRecord> future(all.begin() + std::ptrdiff_t(index) + 1, all.end());
    if (!load({ .entry = mEntry, .position = all[index].start })) return false;
    mFuture = std::move(future);
    mSeenPages = mDirector.pages().size();
    return true;
}

void GameWindow::writeEdit(const edit::PageEdit& e) {
    auto report = edit::apply(edit::repositoryRoot(), e, mSourceGuard);
    for (const auto& warning : report.warnings) ALogger::warn(LOG_TAG) << "edit: " << warning;
    AString status = "written: " + AString::number(int(report.changed)) + " calls";
    if (report.changed == 0 && report.warnings.empty()) status = "up to date";
    if (!report.warnings.empty()) status += ", " + AString::number(int(report.warnings.size())) + " warnings (see log)";
    if (!report.refused.empty()) {
        status += ", " + AString::number(int(report.pending.size())) + " wait for the rebuild (Ctrl+F9): out/edit_pending.txt";
        mRefused.push_back({ .page = editedPage(), .generation = mSourceGuard.generation(), .edit = std::move(report.refused),
                             .pendingBlock = std::move(report.pendingBlock) });
    } else if (!report.pending.empty()) {
        status += ", " + AString::number(int(report.pending.size())) + " NOT written: out/edit_pending.txt";
    }
    ALogger::info(LOG_TAG) << "edit: " << status;
    mGame->setEditStatus(status);
}

GameWindow::EditedPage GameWindow::editedPage() const {
    return { .entry = mEntry, .choices = mDirector.position().choices, .page = currentPage() };
}

void GameWindow::checkSources() {
    if (!mEdit || mCheckingSources) return;
    mSourcesCheck = lookForSourcesAhead();
}

AFuture<> GameWindow::lookForSourcesAhead() {
    mCheckingSources = true;
    auto probe = co_await (AUI_THREADPOOL_X[guard = mSourceGuard] { return guard.probe(); });
    mCheckingSources = false;
    mSourcesAheadNow = probe.ahead;
    mSourceGuard.adopt(std::move(probe));   // the baselines: a source someone edits later is written through a line diff
    showSourcesAhead();
}

void GameWindow::showSourcesAhead() {
    const auto& ahead = mSourcesAheadNow;
    const bool shown = mBuildingStory || !mStoryBuildError.empty() || !ahead.empty();
    mSourcesAhead->setVisibility(shown ? Visibility::UNREACHABLE : Visibility::GONE);   // drawn, never in the way of a click
    if (!shown) return;
    if (mBuildingStory) {
        mSourcesAheadText->setText(mStoryBuildProgress.empty() ? AString("собираю…") : mStoryBuildProgress);
        return;
    }
    if (!mStoryBuildError.empty()) {
        mSourcesAheadText->setText("сборка упала: " + mStoryBuildError + " · F9 — ещё раз");
        return;
    }
    AString files = ahead.front().filename();
    if (ahead.size() > 1) files += " и ещё " + AString::number(int(ahead.size() - 1));
    mSourcesAheadText->setText(files + " · F9 — пересобрать для hot reload");
}

namespace {
/// The last line of the build output as it is: what a terminal would show of it (after the last `\r`), without the
/// other control characters.
AOptional<AString> lastLine(const AString& output) {
    std::string_view s = output.toStdString();
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.remove_suffix(1);
    if (auto nl = s.find_last_of('\n'); nl != std::string_view::npos) s.remove_prefix(nl + 1);
    if (auto cr = s.find_last_of('\r'); cr != std::string_view::npos) s.remove_prefix(cr + 1);
    std::string line;
    std::ranges::copy_if(s, std::back_inserter(line), [](char c) { return static_cast<unsigned char>(c) >= 0x20 && c != 0x7f; });
    if (line.empty()) return std::nullopt;
    return AString(line);
}
}   // namespace

AFuture<> GameWindow::rebuildStory() {
#ifdef __EMSCRIPTEN__
    co_return;
#else
    const auto& build = edit::storyBuild();
    if (!build || mBuildingStory) co_return;
    mBuildingStory = true;
    mStoryBuildError = {};
    mStoryBuildProgress = {};
    showSourcesAhead();
    ALogger::info(LOG_TAG) << "edit: F9, building " << build->target << " in " << build->buildDir;
    // output through a file: no pipe to drain while it compiles; the last run's is gone first, its steps are not these
    const auto log = build->buildDir / "kn_story_build.log";
    if (log.isRegularFileExists()) log.removeFile();
    mStoryBuildTimer = _new<ATimer>(std::chrono::milliseconds(250));
    connect(mStoryBuildTimer->fired, [this, log] {
        if (!log.isRegularFileExists()) return;
        auto progress = lastLine(readTextFile(log));
        if (!progress || *progress == mStoryBuildProgress) return;
        mStoryBuildProgress = std::move(*progress);
        showSourcesAhead();
    });
    mStoryBuildTimer->start();
    struct Run {
        int code = 0;
        AString output;
    };
    const auto run = co_await (AUI_THREADPOOL_X[build = *build, log] {
        auto process = AProcess::create({
            .executable = build.cmake,
            .args = AProcess::ArgStringList { { "--build", build.buildDir, "--target", build.target } },
            .stdOutFile = log,
            .stdErrFile = log,
        });
        process->run();
        const int code = process->waitForExitCode();
        return Run { .code = code, .output = readTextFile(log) };
    });
    mStoryBuildTimer = nullptr;
    mBuildingStory = false;
    if (run.code == 0) {
        ALogger::info(LOG_TAG) << "edit: built, the hot reload links it in";
    } else {
        ALogger::warn(LOG_TAG) << "edit: the build failed (" << run.code << "):\n" << run.output;
        const auto lines = run.output.split('\n');
        const auto error = std::ranges::find_if(lines, [](const AString& l) { return l.contains("error:"); });
        mStoryBuildError = error != lines.end() ? *error : "код " + AString::number(run.code);
        if (auto slash = mStoryBuildError.find("/story/src/story/"); slash != std::string::npos) {
            mStoryBuildError = mStoryBuildError.substr(slash + 17);   // the path from the act folder on
        }
    }
    showSourcesAhead();
#endif
}

void GameWindow::codeReloaded() {
    mSourceGuard.rebase();
    mStoryBuildError = {};
    checkSources();
    replayHere();   // shows the page again, and retries what was refused on it
}

void GameWindow::retryPending() {
    if (!mEdit || mRefused.empty()) return;
    const auto here = editedPage();
    const auto root = edit::repositoryRoot();
    size_t written = 0, waiting = 0, lost = 0;
    std::erase_if(mRefused, [&](RefusedEdit& r) {
        if (r.page != here || r.generation >= mSourceGuard.generation()) return false;
        const auto remapped = edit::remap(r.edit, mGame->editedPage(), root);
        if (!remapped) {
            // the page is not what it was (panels, pictures or texts changed in the code): only by hand now
            ALogger::warn(LOG_TAG) << "edit: the page changed in the code, the drags stay in out/edit_pending.txt: " << r.pendingBlock;
            ++lost;
            return true;
        }
        auto report = edit::apply(root, *remapped, mSourceGuard, { .savePending = false });
        for (const auto& warning : report.warnings) ALogger::warn(LOG_TAG) << "edit (after the reload): " << warning;
        mGame->adoptEdit(*remapped);
        if (!report.refused.empty()) {
            // still ahead of the code (edited again during the build): the next reload
            r.generation = mSourceGuard.generation();
            r.edit = std::move(report.refused);
            ++waiting;
            return false;
        }
        if (report.pending.empty()) {
            edit::removePending(root, r.pendingBlock);
            ++written;
        } else {
            ++lost;
        }
        return true;
    });
    if (written + waiting + lost == 0) return;
    AString status = "after the reload: written " + AString::number(int(written));
    if (waiting) status += ", " + AString::number(int(waiting)) + " still wait for the rebuild";
    if (lost) status += ", " + AString::number(int(lost)) + " NOT written: out/edit_pending.txt";
    ALogger::info(LOG_TAG) << "edit: " << status;
    mGame->setEditStatus(status);
}

bool GameWindow::replayHere() {
    if (!inGame()) return false;
    auto future = std::move(mFuture);   // load() forgets the pages ahead
    if (!load({ .entry = mEntry, .position = mDirector.position(), .session = playthrough() })) return false;
    mFuture = std::move(future);
    mSeenPages = mDirector.pages().size();
    return true;
}

void GameWindow::captureShot() {
    mShot = nullptr;
    mHud->setVisibility(Visibility::GONE);
    AUI_DEFER { mHud->setVisibility(Visibility::VISIBLE); };
    try {
        redraw();
        AImage image = getRenderingContext()->makeScreenshot();
        if (image.width() == 0 || getSize().x == 0) return;
        const float scale = float(image.width()) / float(getSize().x);
        auto page = mGame->pageRect();
        glm::uvec2 pos = glm::max(glm::vec2(0), (glm::vec2(mGame->getPositionInWindow()) + page.pos) * scale);
        glm::uvec2 size = glm::min(glm::uvec2(page.size * scale), image.size() - pos);
        image = image.cropped(pos, size);
        // halve while it's big: a single linear downscale by a large factor skips most pixels
        constexpr unsigned WIDTH = 200;
        while (image.width() > WIDTH * 2) image = image.resizedLinearDownscale(image.size() / 2u);
        image = image.resizedLinearDownscale({ WIDTH, std::max(1u, WIDTH * image.height() / image.width()) });
        mShot = _new<AImage>(std::move(image));
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't capture a save thumbnail: " << e;
    }
}

bool GameWindow::saveTo(unsigned slot) {
    if (!inGame()) return false;
    writeSlot(slot, { .position = mDirector.position(), .pages = mDirector.pages() }, mShot);
    return true;
}

void GameWindow::writeSlot(unsigned slot, const PathEnd& at, const _<AImage>& shot) {
    AString label = tr("стр.") + " " + AString::number(at.pages.size());
    if (!at.pages.empty() && !at.pages.back().chapter.empty()) label = tr(at.pages.back().chapter) + " · " + label;
    mPersist.slots[slot] = SaveSlot {
        .entry = mEntry,
        .position = at.position,
        .time = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch())
                    .count(),
        .label = std::move(label),
        .session = playthrough(),
    };
    mPersist.store();
    auto thumb = Persist::thumbnail(slot);
    try {
        if (shot) PngImageLoader::save(AFileOutputStream(thumb), *shot);
        else if (thumb.isRegularFileExists()) thumb.removeFile();
        persistSaves();
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't write " << thumb << ": " << e;
    }
}

GameWindow::PathEnd GameWindow::pathEnd() const {
    // after a jump back the playthrough goes on past the current page: its far end is the start of its last page
    if (mFuture.empty()) return { .position = mDirector.position(), .pages = mDirector.pages() };
    return { .position = mFuture.back().start, .pages = history() };
}

bool GameWindow::loadFrom(unsigned slot) {
    auto it = mPersist.slots.find(slot);
    if (it == mPersist.slots.end()) return false;
    auto copy = it->second;   // load() may touch mPersist via autosave
    return load(copy);
}

void GameWindow::overrideLang(Lang l) {
    mConfig.lang = l;
    applySettings();
}

void GameWindow::applySettings() {
    mAudio->setVolumes(mPersist.settings.musicVolume, mPersist.settings.soundVolume);
    if (const auto l = mConfig.lang.valueOr(mPersist.settings.lang.valueOr(systemLang())); l != lang()) {
        // the settings opened from the game menu: the story goes on in the other language
        if (mFromGame && !mDirector.pages().empty() && (mDirector.wait() == Wait::CLICK || mDirector.wait() == Wait::CHOICE)) {
            award(mConfig.machine.otherLanguage);
        }
        setLang(l);
        mGame->retext();
        if (mMenuSlot) updateHud();   // not built yet when the constructor applies the settings
    }
    mGame->setCensorProfanity(mPersist.settings.censorProfanity);
    mGame->setCensorNudity(mPersist.settings.censorNudity);
}

AString GameWindow::shown(AStringView text) const {
    AString t = tr(text);
    return mPersist.settings.censorProfanity ? censorProfanity(t) : t;
}

void GameWindow::playHeldSounds() {
    for (const auto& s : std::exchange(mHeldSounds, {})) mAudio->sound(s);
    if (const auto loop = std::exchange(mHeldLoop, {})) mAudio->soundLoop(loop->intro, loop->loop);
}

void GameWindow::scoutRead() {
    if (mEdit || mState == "dump") return;
    scout([&] {
        if (!mScout.started()) {
            // started here, not between a click and its frame: to a saved page far into the story the replay is long
            const auto entry = resolve(mEntry);
            if (!entry) return;
            mScout.start(*entry, mDirector.position());
        }
        mScout.read(mDirector, [this](const kn::Page& page) { mGame->prefetch(page); });
    });
}

void GameWindow::handle(StepResult result) {
    syncHistory();
    if (result.chapter) mAudio->forgetParked();   // a track of an earlier chapter starts over, not from where it was
    // ClickerView cues the music with its title card, including the initial stem levels.
    if (const auto& fight = mDirector.choiceStyle().clicker;
        result.wait == Wait::CHOICE && fight && fight->intro && !fight->music.empty()) {
        result.music.reset();
        result.musicLayers.clear();
    }
    if (result.music) {
        mAudio->music(*result.music, std::move(result.musicLayers));
    } else {
        for (const auto& level : result.musicLayers) mAudio->layer(level.stem, level.level);
    }
    // the sounds of a new page wait until its transition (fade, slide) is over: GameView::pageSettled
    const bool held = result.newPage && !mEdit;
    if (!held) playHeldSounds();
    if (!skipping()) {
        for (const auto& s : result.sounds) {
            if (held) mHeldSounds.push_back(s);
            else mAudio->sound(s);   // a skipped page would be a burst of every sound on it
        }
    }
    if (result.loop) {
        if (held) mHeldLoop = result.loop;
        else mAudio->soundLoop(result.loop->intro, result.loop->loop);
    }
    if (!result.unlocks.empty()) {
        bool added = false;
        for (const auto& id : result.unlocks) added = mPersist.unlocks.insert(id).second || added;
        if (added) mPersist.store();
    }
    if (result.chapter && mDirector.page().chapterTitle) record(stats::ChapterEvent { .chapter = *mDirector.page().chapterTitle });
    for (const auto& a : result.achievements) award(a);
    machineAchievements(result);
    if (mEdit && result.wait == Wait::CHOICE && isGestureOnly(mDirector)) {
        // `--edit`: a gesture on the panel (kn::interact) is not clickable there; it is made, the page reads on
        handle(mDirector.choose(0));
        return;
    }
    // the tic-tac-toe, the race or the credits on a page of their own (kn::ticTacToe, kn::race, kn::credits): the manga
    // page before them stays under
    // the fade to black
    const bool keepPage = result.wait == Wait::CHOICE && mDirector.choiceStyle().fullScreen() && mDirector.page().panels.empty();
    if (keepPage) {
        // the minigame overlay covers it
        playHeldSounds();
    } else if (mEdit && result.wait != Wait::ENDING && result.wait != Wait::MENU && result.wait != Wait::FINISHED &&
        result.wait != Wait::NONE) {
        // no page turn, no bubble pop: the arrow shows the whole page at once
        mGame->showStatic(completePage().valueOr(mDirector.page()));
        mGame->setEditStatus({});
        retryPending();
    } else {
        mGame->showPage(mDirector.page(), result.newPage);
    }
    std::vector<AString> toasts;
    for (const auto& t : result.toasts) toasts.push_back(shown(t));
    mGame->showToasts(toasts);

    switch (result.wait) {
        case Wait::CLICK: {
            const bool fresh = mPersist.seen.insert(seenKey(mDirector.page())).second;
            mClickSeen = !fresh;
            if (result.newPage) {
                autosave();   // stores the click too
                saveChapterStart();
            } else if (fresh) {
                // on the disk at once, not with the next page: «Продолжить» starts this page over, and the skip stopped
                // at its second panel when the clicks read on it before quitting were lost
                mPersist.store();
            }
            break;
        }
        case Wait::CHOICE:
            noteChoiceShown();
            autosave();
            mSafeSave = mPersist.autosave;
            showChoices(result.options);
            break;
        case Wait::ENDING:
            showEnding(result.ending);
            break;
        case Wait::MENU:
            showMenu();   // no card, nothing recorded, the autosave stays
            break;
        case Wait::FINISHED:
        case Wait::NONE:
            showEnding({ .kind = EndingKind::NORMAL, .title = {} });
            break;
    }
    if (mScout.started()) scoutRead();
}

bool GameWindow::showAchievementCard(AStringView id) {
    const auto it = std::ranges::find(mConfig.achievements, id, &Achievement::id);
    if (it == mConfig.achievements.end()) return false;
    mAchievements->show(*it);
    return true;
}

void GameWindow::award(const Achievement& a) {
    // into the statistics once a session, the card the first time on this machine only; `--dump` pages never show it
    if (recording() && mStats->log().live()) {
        const auto& events = mStats->log().session()->events;
        const bool recorded = std::ranges::any_of(events, [&](const stats::Event& e) {
            const auto* got = std::get_if<stats::AchievementEvent>(&e.data);
            return got && got->id == AString(a.id);
        });
        if (!recorded) record(stats::AchievementEvent { .id = AString(a.id) });
    }
    if (!mPersist.achievements.insert(AString(a.id)).second) return;
    mPersist.store();
    if (mState == "dump") return;
    mAchievements->show(a);
}

namespace {
/// The hour of this machine's clock, 0..23.
int localHour() {
    const std::time_t now = std::time(nullptr);
    const std::tm* t = std::localtime(&now);
    return t ? t->tm_hour : -1;
}
}   // namespace

void GameWindow::machineAchievements(const StepResult& result) {
    const auto& machine = mConfig.machine;
    if (mState == "dump" || mEdit) return;
    if (result.chapter) {
        if (mSkimming) award(machine.skim);
        mSkimming = true;   // a new chapter: so far nothing was read by hand
        if (mDirector.page().pov == Pov::KUNI && localHour() == 3) award(machine.night);   // «03:14 · проснись»
    }
    if (machine.idle && result.wait == Wait::CLICK) {
        if (mIdleTimer) mIdleTimer->stop();
        mIdleTimer = _new<ATimer>(std::chrono::duration_cast<std::chrono::milliseconds>(MachineAchievements::IDLE));
        const auto steps = mDirector.position().steps;
        connect(mIdleTimer->fired, this, [this, steps] {
            if (auto timer = std::exchange(mIdleTimer, nullptr)) timer->stop();
            // still on that very click, in the game (a menu over the page is not reading it)
            if (mState == "game" && mDirector.wait() == Wait::CLICK && mDirector.position().steps == steps) award(mConfig.machine.idle);
        });
        mIdleTimer->start();
    }
}

void GameWindow::back() {
    if (mState == "settings") {
        mPersist.welcomed = true;   // the first launch ends here, not on the warning: closed before, it starts again
        mPersist.store();           // once on leaving, not on every slider move
    }
    if (mFromGame && inGame()) showGameMenu();
    else showMenu();
}

}   // namespace kn
