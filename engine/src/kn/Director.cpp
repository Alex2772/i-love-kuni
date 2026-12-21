#include "Director.h"
#include "Registry.h"

#include <algorithm>
#include <condition_variable>
#include <cstdlib>
#include <mutex>
#include <stdexcept>
#include <thread>

namespace kn {

namespace {
thread_local Director* gCurrent = nullptr;

struct CurrentGuard {
    Director* previous;
    explicit CurrentGuard(Director* d) : previous(std::exchange(gCurrent, d)) {}
    ~CurrentGuard() { gCurrent = previous; }
};

/// The innermost scene of this Director's story is the running one while it is resumed (detail::gRunning), and is kept
/// where the story stopped, for the next resume.
struct RunningSceneGuard {
    detail::PromiseBase*& mine;
    detail::PromiseBase* previous;
    explicit RunningSceneGuard(detail::PromiseBase*& running) : mine(running), previous(std::exchange(detail::gRunning, running)) {}
    ~RunningSceneGuard() { mine = std::exchange(detail::gRunning, previous); }
};
}   // namespace

bool Director::running() noexcept { return gCurrent != nullptr; }

Director& Director::current() {
    if (!gCurrent) throw std::logic_error("kn story API is called outside of a running story");
    return *gCurrent;
}

Director::~Director() { reset(); }

uint64_t Director::pushEditorHint(EditorHint hint) {
    mPage.hints.push_back(hint);
    mEditorHints.emplace_back(++mEditorHintToken, std::move(hint));
    return mEditorHintToken;
}

void Director::popEditorHint(uint64_t token) {
    std::erase_if(mEditorHints, [&](const auto& h) { return h.first == token; });
}

void Director::setEditorToggles(const void* owner, EditorToggleSource source) {
    mEditorTogglesOwner = owner;
    mEditorToggles = std::move(source);
    mPage.toggles = activeEditorToggles();
}

void Director::clearEditorToggles(const void* owner) {
    if (mEditorTogglesOwner != owner) return;
    mEditorTogglesOwner = nullptr;
    mEditorToggles = {};
}

std::vector<EditorHint> Director::activeEditorHints() const {
    std::vector<EditorHint> hints;
    for (const auto& [token, hint] : mEditorHints) hints.push_back(hint);
    return hints;
}

namespace detail {
void setEditorToggles(const void* owner, EditorToggleSource source) {
    if (gCurrent) gCurrent->setEditorToggles(owner, std::move(source));
}
void clearEditorToggles(const void* owner) {
    if (gCurrent) gCurrent->clearEditorToggles(owner);
}
// a scope dies with its coroutine frame, maybe after the Director (or with none running): then there is nothing to take it off
uint64_t pushEditorHint(EditorHint hint) { return gCurrent ? gCurrent->pushEditorHint(std::move(hint)) : 0; }
void popEditorHint(uint64_t token) {
    if (token && gCurrent) gCurrent->popEditorHint(token);
}
}   // namespace detail

void Director::reset() {
    mRoot.reset();   // destroys the whole chain of suspended scenes
    mRunning = nullptr;
    mEditorHints.clear();
    mWorn.clear();
    mThemes.clear();
    mEditorToggles = {};
    mEditorTogglesOwner = nullptr;
    mResume = {};
    mPage = {};
    mWait = Wait::NONE;
    mPending = {};
    mOptions.clear();
    mCrossedOut.clear();
    mChoiceStyle = {};
    mChosen.reset();
    mMusic.clear();
    mMusicLayers.clear();
    mLooping = false;
    mChoices.clear();
    mSteps = 0;
    mPages.clear();
    mPageRecorded = false;
    mUnseenPanels.clear();
    mPassedPanels.clear();
    mHeld.reset();
    mParked.clear();
    mAutoResume = false;
    mWholeArtPending = false;
    mWholeArtLines.clear();
    mClickedPanels = 0;
    mUnseenScreens.clear();
    mShownPanels = 0;
    mShownScreens.clear();
    mChapter.clear();
    mDoomed = false;
    mHorror = false;
    mReplay.reset();
    mReplayChoice = 0;
    mReplayDiverged = false;
    mReplayChapter.reset();
    mReplayGuesses = 0;
    mReplayedChoices.clear();
    mDraws = 0;
    mMinigames = 0;
    mMinigame = false;
    mMinigameTitle.clear();
}

AStringView chapterName(AStringView title) {
    if (!title.startsWith("Глава ")) return title;
    const auto dot = title.find(". ");
    return dot == AStringView::NPOS ? title : title.substr(dot + 2);
}

StepResult Director::start(Entry entry, const Position* resume) {
    reset();
    mEntry = std::move(entry);
    {
        CurrentGuard guard(this);
        mRoot.emplace(mEntry());   // lazy: the body runs on the first resume
    }
    mResume = mRoot->handle();
    mRunning = &mRoot->handle().promise();
    if (resume) mReplay = *resume;
    mPending.newPage = true;
    return run();
}

StepResult Director::startAtChapter(Entry entry, const Position& choices, AString chapter) {
    Position replay { .choices = choices.choices, .steps = ALL_STEPS };
    reset();
    mEntry = std::move(entry);
    {
        CurrentGuard guard(this);
        mRoot.emplace(mEntry());
    }
    mResume = mRoot->handle();
    mRunning = &mRoot->handle().promise();
    mReplay = std::move(replay);
    mReplayChapter = std::move(chapter);
    mPending.newPage = true;
    return run();
}

AOptional<size_t> Director::replayedOption(const ChoiceRecord& rec) const {
    if (mChoiceStyle.indexIsValue()) {
        // a race result: any number, guarded by the one option
        if (!mOptions.empty() && mOptions[0] == rec.text) return size_t(rec.index);
        return std::nullopt;
    }
    if (rec.index < mOptions.size() && mOptions[rec.index] == rec.text) return size_t(rec.index);
    if (const auto it = std::ranges::find(mOptions, rec.text); it != mOptions.end()) return size_t(it - mOptions.begin());
    return std::nullopt;   // reworded: the player chooses again
}

void Director::skipDroppedUnlocks() {
    // an `unlocked()` answer the story no longer asks for (story::died() asked a few, events/KuniDies.cpp asks none): no
    // real option starts with 🔓, so one standing where a choice or the end of the log is expected is stale
    const auto& log = mReplay->choices;
    while (mReplayChoice < log.size() && log[mReplayChoice].text.startsWith("🔓")) ++mReplayChoice;
}

AOptional<size_t> Director::replayedChoice() {
    skipDroppedUnlocks();
    const auto& log = mReplay->choices;
    if (mReplayChoice < log.size()) {
        if (auto option = replayedOption(log[mReplayChoice])) {
            ++mReplayChoice;
            return option;
        }
    }
    if (!mReplayChapter) return std::nullopt;
    // the jump to a chapter goes on through a story edited since the save: a choice dropped since then is skipped...
    for (size_t i = mReplayChoice + 1; i < log.size(); ++i) {
        if (auto option = replayedOption(log[i])) {
            mReplayChoice = i + 1;
            return option;
        }
    }
    // ...and a new one the save has no answer to takes its first option
    if (++mReplayGuesses > MAX_REPLAY_GUESSES) return std::nullopt;
    return size_t(0);
}

bool Director::atReplayChapter() const {
    return mReplayChapter && mPage.chapterTitle && chapterName(*mPage.chapterTitle) == chapterName(*mReplayChapter);
}

namespace {
/// The line the reader saw last on the page: what a choice without a prompt of its own answers.
AString lastLineOf(const Page& page) {
    const Bubble* newest = nullptr;
    for (const auto& panel : page.panels) {
        for (const auto& b : panel.bubbles) {
            if (!newest || b.seq >= newest->seq) newest = &b;
        }
    }
    return newest ? newest->text : AString {};
}

/// The art of the panel the choice answers: the one with the newest text box, else the last one with a picture.
AOptional<ChoiceArt> choiceArtOf(const Page& page) {
    const Panel* spoken = nullptr;
    size_t newest = 0;
    for (const auto& panel : page.panels) {
        for (const auto& b : panel.bubbles) {
            if (!panel.bg.empty() && (!spoken || b.seq >= newest)) {
                spoken = &panel;
                newest = b.seq;
            }
        }
    }
    if (!spoken) {
        const auto drawn = std::ranges::find_if(page.panels.rbegin(), page.panels.rend(), [](const Panel& p) { return !p.bg.empty(); });
        if (drawn == page.panels.rend()) return std::nullopt;
        spoken = &*drawn;
    }
    return ChoiceArt { .image = spoken->bg, .focus = spoken->focus, .zoom = spoken->zoom };
}
}   // namespace

AOptional<StatsChoice> Director::statsChoice() const {
    if (mWait != Wait::CHOICE) return std::nullopt;
    // a minigame, a gesture on the panel and a one-option choice are not a VN choice the statistics count
    if (mChoiceStyle.fullScreen()) return std::nullopt;
    if (mOptions.size() < 2) return std::nullopt;
    return StatsChoice {
        .chapter = mPages.empty() ? mChapter : mPages.back().chapter,
        .prompt = mChoiceStyle.prompt.empty() ? lastLineOf(mPage) : mChoiceStyle.prompt,
        .options = mOptions,
        .art = choiceArtOf(mPage),
    };
}

void Director::noteReplayedChoice(size_t chosen) {
    const auto choice = statsChoice();
    if (!choice || chosen >= mOptions.size()) return;
    mReplayedChoices.push_back({
        .chapter = choice->chapter,
        .prompt = choice->prompt,
        .option = mOptions[chosen],
        .options = choice->options,
    });
}

StepResult Director::advance() {
    if (mWait != Wait::CLICK) throw std::logic_error("Director::advance: the story does not wait for a click");
    ++mSteps;
    return run();
}

StepResult Director::choose(size_t index) {
    if (mWait != Wait::CHOICE) throw std::logic_error("Director::choose: the story does not wait for a choice");
    // a race (kn::race) chooses its result: any number, guarded in the save by its one option
    const bool value = mChoiceStyle.indexIsValue();
    if (!value && index >= mOptions.size()) throw std::out_of_range("Director::choose: no such option");
    if (index > std::numeric_limits<uint32_t>::max()) throw std::out_of_range("Director::choose: the index does not fit the save");
    mChoices.push_back({ .index = uint32_t(index), .text = mOptions[value ? 0 : index] });
    mChosen = index;
    return run();
}

StepResult Director::run() {
    CurrentGuard guard(this);
    for (;;) {
        mWait = Wait::NONE;
        if (mHeld) {
            // the click on a held art-only panel: the rest of the page (or the next page), then the wait the story
            // asked for
            auto held = std::move(*mHeld);
            mHeld.reset();
            for (auto& p : held.panels) mPage.panels.push_back(std::move(p));
            held.finish();
        } else {
            RunningSceneGuard running(mRunning);
            std::exchange(mResume, {}).resume();
        }

        auto root = mRoot->handle();
        if (root.done()) {
            if (auto e = root.promise().exception) {
                mReplay.reset();
                std::rethrow_exception(e);
            }
            if (mWait == Wait::NONE) finishAfterArt([this] { mWait = Wait::FINISHED; });
        }
        if (mAutoResume) {
            mAutoResume = false;   // a text box of a whole-art page: no click, the story reads on
            continue;
        }
        if (mWait == Wait::NONE) {
            throw std::logic_error("the story suspended on something that is not a kn awaitable");
        }
        if (!mReplay) break;

        // replaying a save: pass recorded inputs without showing anything
        if (mWait == Wait::CLICK && atReplayChapter()) break;
        if (mWait == Wait::CLICK && mSteps < mReplay->steps) {
            ++mSteps;
            continue;
        }
        if (mWait == Wait::CHOICE) {
            if (const auto option = replayedChoice()) {
                const size_t chosen = mChoiceStyle.indexIsValue() ? 0 : *option;
                mChoices.push_back({ .index = uint32_t(*option), .text = mOptions[chosen] });
                noteReplayedChoice(chosen);
                mChosen = *option;
                continue;
            }
        }
        break;
    }

    if (mReplay) {
        skipDroppedUnlocks();
        // Stopped before consuming the whole log: the story was edited since the save. Stay where we are.
        mReplayDiverged = mReplayChapter ? !atReplayChapter()
                                         : mReplayChoice < mReplay->choices.size() || (mWait == Wait::CLICK && mSteps < mReplay->steps);
        mReplay.reset();
        mReplayChapter.reset();
        mPending.toasts.clear();   // already seen before the save
        mPending.achievements.clear();   // stored when it was got, before the save
        mPending.sounds.clear();
        mPending.loop.reset();
        mLooping = false;
        mPending.newPage = true;
        mPending.music = mMusic;
        mPending.musicLayers = mMusicLayers;
    }

    StepResult result = std::exchange(mPending, {});
    mToasts = result.toasts;
    result.wait = mWait;
    if (mWait == Wait::CHOICE) result.options = mOptions;
    return result;
}

namespace {
size_t bubblesOn(const Page& page) {
    size_t n = 0;
    for (const auto& p : page.panels) n += p.bubbles.size();
    return n;
}
}   // namespace

namespace {
constexpr bool sideBySide(const Rect& a, const Rect& b) {
    constexpr float tolerance = 0.0001f;
    return a.x + a.w <= b.x + tolerance || b.x + b.w <= a.x + tolerance;
}

/// The landscape camera can zoom to the focused panel's height.
constexpr bool fitsReadingFrame(const Rect& panel, const Rect& focus) {
    constexpr float tolerance = 0.0001f;
    return sideBySide(panel, focus) && panel.y >= focus.y - tolerance && panel.y + panel.h <= focus.y + focus.h + tolerance;
}
}   // namespace

void Director::noteShown() {
    if (!mPage.chapterTitle && !mPage.isVn() && !mPage.panels.empty()) {
        const auto& newest = mPage.panels.back();
        for (size_t i = mShownPanels; i + 1 < mPage.panels.size(); ++i) {
            const auto& p = mPage.panels[i];
            if (!fitsReadingFrame(p.rect, newest.rect)) mPassedPanels.push_back(p.origin.empty() ? AString("?") : p.origin);
        }
    }
    mShownPanels = mPage.panels.size();
    mShownScreens.clear();
    for (const auto& p : mPage.panels) mShownScreens.push_back(p.screen);
}

void Director::noteUnseen() {
    if (!mPage.chapterTitle && !mPage.isVn()) {
        for (size_t i = mShownPanels; i < mPage.panels.size(); ++i) {
            mUnseenPanels.push_back(mPage.panels[i].origin.empty() ? AString("?") : mPage.panels[i].origin);
        }
        for (size_t i = 0; i < std::min(mShownPanels, mShownScreens.size()); ++i) {
            const auto& p = mPage.panels[i];
            if (p.screen != mShownScreens[i]) mUnseenScreens.push_back(p.screenOrigin.empty() ? AString("?") : p.screenOrigin);
        }
    }
    mShownPanels = 0;
    mShownScreens.clear();
}

bool Director::hasUnshownArt() const {
    if (mPage.chapterTitle || mPage.isVn()) return false;
    if (mWholeArtPending || mShownPanels < mPage.panels.size()) return true;
    return !std::ranges::equal(mPage.panels, mShownScreens, {}, &Panel::screen);
}

Director::Parked Director::takePage() {
    return {
        .page = std::move(mPage),
        .pending = std::exchange(mPending, {}),
        .chapter = mChapter,
        .music = mMusic,
        .musicLayers = mMusicLayers,
        .minigameTitle = mMinigameTitle,
        .minigameBy = mMinigameBy,
        .recorded = mPageRecorded,
        .shown = std::exchange(mShownPanels, 0),
        .clicked = mClickedPanels,
        .shownScreens = std::exchange(mShownScreens, {}),
        .wholeArtPending = std::exchange(mWholeArtPending, false),
        .wholeArtLines = std::exchange(mWholeArtLines, {}),
    };
}

void Director::restorePage(Parked page) {
    mPage = std::move(page.page);
    mPending = std::move(page.pending);
    mChapter = std::move(page.chapter);
    mMusic = std::move(page.music);
    mMusicLayers = std::move(page.musicLayers);
    mMinigameTitle = std::move(page.minigameTitle);
    mMinigameBy = page.minigameBy;
    mPageRecorded = page.recorded;
    mShownPanels = page.shown;
    mClickedPanels = page.clicked;
    mShownScreens = std::move(page.shownScreens);
    mWholeArtPending = page.wholeArtPending;
    mWholeArtLines = std::move(page.wholeArtLines);
}

bool Director::parkUnshownPage() {
    if (!hasUnshownArt()) return false;
    mParked.push_back(takePage());
    return true;
}

void Director::newPage() {
    if (!parkUnshownPage()) noteUnseen();
    stopLoopSound();
    mPage = { .pov = mPov, .minigame = mMinigame, .toggles = activeEditorToggles(), .hints = activeEditorHints() };
    mPending.newPage = true;
    mPageRecorded = false;
    mClickedPanels = 0;
}

void Director::blankPage() {
    newPage();
    mPage.blank = true;
}

Panel& Director::newPanel(Panel p) {
    stopLoopSound();
    if (mPage.chapterTitle) newPage();   // panels right after a chapter card start a fresh page
    mPage.panels.push_back(std::move(p));
    return mPage.panels.back();
}

Panel& Director::currentPanel() {
    if (mPage.panels.empty() || mPage.chapterTitle) return newPanel({});
    return mPage.panels.back();
}

void Director::chapterCard(ChapterArgs args) {
    if (!parkUnshownPage()) noteUnseen();
    stopLoopSound();
    mChapter = args.title;
    mPov = args.pov;
    mHorror = args.horror;
    mPending.chapter = true;
    mPage = { .chapterTitle = std::move(args.title), .chapterSubtitle = std::move(args.subtitle), .pov = args.pov, .minigame = mMinigame, .toggles = activeEditorToggles(), .hints = activeEditorHints() };
    mPending.newPage = true;
    mPageRecorded = false;
    mClickedPanels = 0;
}

void Director::wait(std::function<void()> finish) {
    if (holdParkedPage(finish)) return;
    waitOnPanels([this, finish = std::move(finish)] {
        if (mWholeArtPending) holdHere({ .finish = finish });
        else finish();
    });
}

void Director::waitOnPanels(const std::function<void()>& finish) {
    if (!holdPassedPanel(finish)) finish();
}

void Director::finishAfterArt(std::function<void()> finish) {
    wait([this, finish = std::move(finish)] {
        if (hasUnshownArt()) holdHere({ .finish = finish });
        else finish();
    });
}

void Director::holdHere(Held held) {
    mHeld = std::move(held);
    mWholeArtPending = false;
    recordPageStart();
    noteShown();
    mClickedPanels = mPage.panels.size();
    mWait = Wait::CLICK;
}

bool Director::holdParkedPage(const std::function<void()>& finish) {
    if (mParked.empty()) return false;
    auto next = std::make_shared<Parked>(takePage());
    restorePage(std::move(mParked.front()));
    mParked.pop_front();
    waitOnPanels([this, next, finish] {
        holdHere({ .finish = [this, next, finish] {
            restorePage(std::move(*next));
            wait(finish);
        } });
    });
    return true;
}

bool Director::holdArtBeforeChoice(const std::function<void()>& finish) {
    if (mPage.chapterTitle || mPage.isVn() || mPage.panels.empty()) return false;
    // the panel the text would be on (a silent one beside it has none of its own), as Story.ChoicesHaveSetupBeat
    const auto it = std::find_if(mPage.panels.rbegin(), mPage.panels.rend(), [](const Panel& p) { return !p.silent; });
    const auto index = it == mPage.panels.rend() ? mPage.panels.size() - 1 : size_t(mPage.panels.rend() - it) - 1;
    if (!mPage.panels[index].bubbles.empty() || index < mClickedPanels) return false;
    holdHere({ .finish = finish });
    return true;
}

bool Director::holdPassedPanel(const std::function<void()>& finish) {
    if (mPage.chapterTitle || mPage.isVn() || mPage.panels.empty()) return false;
    const auto newest = mPage.panels.size() - 1;
    if (mShownPanels >= newest) return false;
    const auto first = mPage.panels.begin() + mShownPanels;
    const auto fits = [&](size_t focus) {
        const auto end = mPage.panels.begin() + focus;
        for (auto panel = first; panel != end; ++panel) {
            if (!fitsReadingFrame(panel->rect, end->rect)) return false;
            if (!std::all_of(first, panel, [&](const Panel& previous) {
                return sideBySide(previous.rect, panel->rect);
            })) return false;
        }
        return true;
    };
    if (fits(newest)) return false;

    size_t focus = mShownPanels;
    while (focus + 1 < newest && fits(focus + 1)) ++focus;
    Held held { .finish = [this, finish] { waitOnPanels(finish); } };
    const auto suffix = mPage.panels.begin() + focus + 1;
    std::move(suffix, mPage.panels.end(), std::back_inserter(held.panels));
    mPage.panels.erase(suffix, mPage.panels.end());
    holdHere(std::move(held));
    return true;
}

void Director::recordPageStart() {
    // the first wait of a page: replaying to this position shows the page from its first text box
    if (!mPageRecorded) {
        mPages.push_back({ .start = position(), .chapter = mChapter, .chapterCard = mPage.chapterTitle.hasValue(), .pov = mPage.pov, .minigame = mPage.minigame, .minigameTitle = mPage.minigame ? mMinigameTitle : AString {}, .minigameBy = mMinigameBy });
        mPageRecorded = true;
    }
    for (auto& line : std::exchange(mWholeArtLines, {})) mPages.back().lines.push_back(std::move(line));
}

namespace {
/// A page that is one picture (a full-page panel with art, no sprites, no screen): see Director::mAutoResume.
bool isWholeArtPage(const Page& page) {
    if (page.chapterTitle || page.isVn() || page.blank || page.panels.size() != 1) return false;
    const auto& p = page.panels.front();
    return p.wholePage() && !p.bg.empty() && p.layers.empty() && !p.screen && !p.fog;
}
}   // namespace

void Director::suspendClick(std::coroutine_handle<> h, AOptional<Bubble> bubble) {
    mResume = h;
    if (bubble) bubble->storyAt = bubble->at;   // before any drag: `--edit` tells the branches of a ternary by it
    if (bubble && isWholeArtPage(mPage)) {
        // all the text boxes of this picture at once: put it on the page and read on, the click comes later
        bubble->seq = bubblesOn(mPage);
        mWholeArtLines.push_back(*bubble);
        mPage.panels.back().bubbles.push_back(std::move(*bubble));
        mWholeArtPending = true;
        mAutoResume = true;
        mWait = Wait::CLICK;   // overwritten by the next wait; keeps run() from calling this a foreign suspension
        return;
    }
    auto finish = [this, bubble = std::move(bubble)]() mutable {
        recordPageStart();
        if (bubble) {
            mPages.back().lines.push_back(*bubble);
            bubble->seq = bubblesOn(mPage);
            currentPanel();   // a page always has a panel for the bubble
            auto it = std::find_if(mPage.panels.rbegin(), mPage.panels.rend(), [](const Panel& p) { return !p.silent; });
            (it == mPage.panels.rend() ? mPage.panels.back() : *it).bubbles.push_back(std::move(*bubble));
        }
        noteShown();
        mClickedPanels = mPage.panels.size();
        mWait = Wait::CLICK;
    };
    wait(std::move(finish));
}

void Director::suspendChoice(std::vector<AString> options, std::vector<AString> crossedOut, ChoiceStyle style,
                             std::coroutine_handle<> h) {
    if (options.empty()) throw std::logic_error("choice has no visible options");
    mOptions = std::move(options);
    mCrossedOut = std::move(crossedOut);
    mChoiceStyle = std::move(style);
    mPage.hints.insert(mPage.hints.end(), mChoiceStyle.editorHints.begin(), mChoiceStyle.editorHints.end());
    mRunaway = std::exchange(mRunawayNext, {});
    mResume = h;
    auto show = [this] {
        // the tic-tac-toe has a page of its own with no text: its choice is that page's first wait, or the history
        // log would have no page (and no Windows 95 card) for it
        if (mChoiceStyle.fullScreen()) recordPageStart();
        for (const auto& level : mChoiceStyle.musicLayers) {
            auto it = std::ranges::find(mMusicLayers, level.stem, &StemLevel::stem);
            if (it == mMusicLayers.end()) mMusicLayers << level;
            else *it = level;
            mPending.musicLayers << level;
        }
        noteShown();
        mWait = Wait::CHOICE;
    };
    // a picture that sets up the choice is looked at before the options cover it (what kn::beat() does by hand)
    wait([this, show] {
        if (!holdArtBeforeChoice(show)) show();
    });
}

int Director::runawayDodges(size_t option) const {
    if (option >= mOptions.size()) return 0;
    for (const auto& r : mRunaway) {
        if (r.text == mOptions[option]) return r.dodges;
    }
    return 0;
}

size_t Director::takeChoice() {
    if (!mChosen) throw std::logic_error("Director::takeChoice: nothing was chosen");
    return *std::exchange(mChosen, std::nullopt);
}

void Director::suspendEnding(EndingArgs args, std::coroutine_handle<>) {
    finishAfterArt([this, args = std::move(args)] {
        mEnding = args;
        mPending.ending = args;
        mWait = Wait::ENDING;
    });
}

void Director::suspendMenu() {
    finishAfterArt([this] { mWait = Wait::MENU; });
}

void Director::recordCue(Cue::Kind kind, AString id, AString origin) {
    if (origin.empty()) return;
    mPage.cues.push_back({ kind, std::move(id), bubblesOn(mPage), std::move(origin) });
}

void Director::wear(AStringView suffix) {
    if (!wearing(suffix)) mWorn.insert(mWorn.begin(), AString(suffix));
}

bool Director::wearing(AStringView suffix) const {
    return std::ranges::any_of(mWorn, [&](const AString& s) { return s == suffix; });
}

AString Director::worn(AStringView id) const {
    if (mWorn.empty()) return AString(id);   // nothing worn: every picture is itself
    if (std::ranges::any_of(mWorn, [&](const AString& s) { return id.endsWith(s); })) return AString(id);   // named on purpose
    const auto n = mWorn.size();
    // the subsets of the worn suffixes, fullest first; between two single ones the later worn (mWorn[0], the high bit) wins
    for (unsigned mask = 1u << n; mask-- > 0;) {
        const auto twin = [&] {
            AString name(id);
            for (size_t i = 0; i < n; ++i) {
                if (mask & (1u << (n - 1 - i))) name += mWorn[i];
            }
            return name;
        }();
        if (images().contains(twin)) return twin;
    }
    return AString(id);
}

AString Director::themed(AStringView id) const {
    if (auto it = mThemes.find(id); it != mThemes.end()) return it->second;
    return AString(id);
}

void Director::setMusic(AString id, AString origin) {
    recordCue(id.empty() ? Cue::Kind::STOP_MUSIC : Cue::Kind::MUSIC, id, std::move(origin));
    mMusic = id;
    mMusicLayers.clear();
    mPending.music = std::move(id);
    mPending.musicLayers.clear();
}

void Director::playSound(AString id, AString origin) {
    recordCue(Cue::Kind::SOUND, id, std::move(origin));
    mPending.sounds.push_back(std::move(id));
}

void Director::setLoopSound(AString intro, AString loop, AString origin) {
    recordCue(Cue::Kind::LOOP, intro.empty() ? loop : intro + " + " + loop, std::move(origin));
    mLooping = true;
    mPending.loop = LoopSound { std::move(intro), std::move(loop) };
}

void Director::stopLoopSound() {
    if (!mLooping) return;
    mLooping = false;
    mPending.loop = LoopSound {};
}

void Director::toast(AString text) { mPending.toasts.push_back(std::move(text)); }

void Director::setMinigame(bool on, AString title, MinigameBy by) {
    if (on && !mMinigame) ++mMinigames;
    if (on) {
        mMinigameTitle = std::move(title);
        mMinigameBy = by;
    }
    mMinigame = on;   // the pages that begin from now on; the page being built keeps its own flag
}

void Director::invariantBroken(AString what) {
    if (!mInvariantSink) throw std::logic_error("broken story invariant: " + what.toStdString());
    mInvariantSink(std::move(what));
}

bool Director::unlocked(const AString& id) {
    return recordedCondition(id, mUnlockedSource && mUnlockedSource(id));
}

bool Director::recordedCondition(const AString& id, bool value) {
    const AString text = "🔓" + id;
    // replaying a save: the answer it got then (the extra may have been opened since, the path must not change)
    if (mReplay && mReplayChoice < mReplay->choices.size()) {
        const auto& rec = mReplay->choices[mReplayChoice];
        if (rec.text == text && rec.index < 2) {
            ++mReplayChoice;
            mChoices.push_back(rec);
            return rec.index == 1;
        }
    }
    mChoices.push_back({ .index = value ? 1u : 0u, .text = text });
    return value;
}

uint32_t Director::roll(uint32_t n) {
    if (n == 0) throw std::logic_error("Director::roll: n is zero");
    const AString text = AString("🎴") + AString::number(int(n));
    ++mDraws;
    // replaying a save: the number that was drawn then
    if (mReplay && mReplayChoice < mReplay->choices.size()) {
        const auto& rec = mReplay->choices[mReplayChoice];
        if (rec.text == text && rec.index < n) {
            ++mReplayChoice;
            mChoices.push_back(rec);
            return rec.index;
        }
    }
    uint32_t value;
    if (mDrawSource) {
        value = mDrawSource(n) % n;
    } else {
        // deterministic: splitmix64 of the draw number
        uint64_t z = mDraws * 0x9E3779B97F4A7C15ull;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        value = uint32_t((z ^ (z >> 31)) % n);
    }
    mChoices.push_back({ .index = value, .text = text });
    return value;
}

ExploreReport exploreCoverage(const Director::Entry& entry, size_t maxPaths, uint64_t maxStepsPerPath) {
    return std::move(exploreCoverage(entry, std::vector<ExploreCheck> {}, maxPaths, maxStepsPerPath).front());
}

ExploreReport exploreCoverage(const Director::Entry& entry, const ExploreCheck& check, size_t maxPaths,
                              uint64_t maxStepsPerPath) {
    std::vector<ExploreCheck> checks;
    if (check) checks.push_back(check);
    return std::move(exploreCoverage(entry, checks, maxPaths, maxStepsPerPath).front());
}

std::vector<ExploreReport> exploreCoverage(const Director::Entry& entry, const std::vector<ExploreCheck>& checks,
                                           size_t maxPaths, uint64_t maxStepsPerPath) {
    ExploreReport report;   // the walk itself: what every check's report shares
    // the same page is reached by many paths: each check reports an error once
    std::vector<std::set<AString>> reported(checks.size());
    std::vector<std::vector<AString>> checkErrors(checks.size());
    // a check must see every page: walk live instead of replaying headless
    const bool check = std::any_of(checks.begin(), checks.end(), [](const ExploreCheck& c) { return bool(c); });
    auto runChecks = [&](const Director& director, const auto& describe) {
        for (size_t c = 0; c < checks.size(); ++c) {
            if (!checks[c]) continue;
            if (auto e = checks[c](director); !e.empty() && reported[c].insert(e).second) {
                checkErrors[c].push_back(e + " after" + describe());
            }
        }
    };
    std::set<AString> covered;   // "<options joined>\x1f<index>"
    auto key = [](const std::vector<AString>& options, size_t i) {
        AString k;
        for (const auto& o : options) k += o + "\x1e";
        return k + "\x1f" + AString::number(i);
    };
    std::vector<ChoiceLog> stack { {} };
    while (!stack.empty()) {
        if (report.paths >= maxPaths) {
            report.truncated += stack.size();
            break;
        }
        auto prefix = std::move(stack.back());
        stack.pop_back();
        ChoiceLog path = prefix;
        auto describe = [&] {
            AString s;
            for (const auto& r : path) s += " → «" + r.text + "»";
            return s.empty() ? AString(" (start)") : s;
        };

        Director director;
        Position pos { .choices = prefix, .steps = maxStepsPerPath };
        // a check must see every page: walk the prefix live instead of replaying it headless
        size_t live = 0;   // choices of the prefix taken live
        try {
            auto r = check ? director.start(entry) : director.start(entry, &pos);
            if (director.replayDiverged() && r.wait != Wait::CLICK) {
                report.errors.push_back("non-deterministic story: replay diverged after" + describe());
                ++report.paths;
                continue;
            }
            uint64_t steps = 0;
            for (bool done = false; !done;) {
                switch (r.wait) {
                    case Wait::CHOICE: {
                        runChecks(director, describe);
                        if (path.size() >= MAX_CHOICES_PER_PATH) {
                            report.errors.push_back("more than " + AString::number(MAX_CHOICES_PER_PATH) +
                                                    " choices on one path (an endless loop?) after" + describe());
                            done = true;
                            break;
                        }
                        if (check && live < prefix.size()) {
                            const auto& rec = prefix[live++];
                            if (rec.index >= r.options.size() || r.options[rec.index] != rec.text) {
                                report.errors.push_back("non-deterministic story: live walk diverged after" +
                                                        describe());
                                done = true;
                                break;
                            }
                            r = director.choose(rec.index);
                            break;
                        }
                        AOptional<size_t> take;
                        for (size_t i = 0; i < r.options.size(); ++i) {
                            if (!covered.insert(key(r.options, i)).second) continue;
                            if (!take) {
                                take = i;
                                continue;
                            }
                            auto next = path;
                            next.push_back({ .index = uint32_t(i), .text = r.options[i] });
                            stack.push_back(std::move(next));
                        }
                        size_t i = take.valueOr(0);
                        path.push_back({ .index = uint32_t(i), .text = r.options[i] });
                        r = director.choose(i);
                        break;
                    }
                    case Wait::CLICK:
                        runChecks(director, describe);
                        if (++steps > maxStepsPerPath) {
                            report.errors.push_back("more than " + AString::number(maxStepsPerPath) +
                                                    " clicks without a choice (infinite loop?) after" + describe());
                            done = true;
                            break;
                        }
                        r = director.advance();
                        break;
                    case Wait::ENDING:
                        report.endings.insert(toString(r.ending.kind) + ":" + r.ending.title);
                        done = true;
                        break;
                    case Wait::MENU:   // a clean exit to the menu is not falling off the end
                        done = true;
                        break;
                    case Wait::FINISHED:
                        ++report.fellOffEnd;
                        done = true;
                        break;
                    case Wait::NONE:
                        report.errors.push_back("the story stopped without waiting after" + describe());
                        done = true;
                        break;
                }
            }
        } catch (const std::exception& e) {
            report.errors.push_back(AString(e.what()) + " after" + describe());
        }
        ++report.paths;
    }
    std::vector<ExploreReport> r(std::max<size_t>(checks.size(), 1), report);
    for (size_t c = 0; c < checks.size(); ++c) {
        r[c].errors.insert(r[c].errors.end(), checkErrors[c].begin(), checkErrors[c].end());
    }
    return r;
}

AString toString(EndingKind kind) {
    switch (kind) {
        case EndingKind::GOOD: return "GOOD";
        case EndingKind::BAD: return "BAD";
        case EndingKind::TRUE_END: return "TRUE";
        case EndingKind::NORMAL: break;
    }
    return "NORMAL";
}

namespace {

/// How one prefix of `explore` ends: a choice to branch on, or a complete path (an ending, an error...).
struct PathEnd {
    bool choice = false;   // not a path yet: `branches` go on
    std::vector<ChoiceLog> branches;   // the prefixes after the choice, the first option last
    AOptional<AString> ending;
    bool fellOff = false;
    AOptional<AString> error;
};

PathEnd explorePath(const Director::Entry& entry, const ChoiceLog& prefix, uint64_t maxStepsPerPath) {
    auto describe = [&] {
        AString s;
        for (const auto& r : prefix) s += " → «" + r.text + "»";
        return s.empty() ? AString(" (start)") : s;
    };
    PathEnd end;
    Director director;
    Position pos { .choices = prefix, .steps = maxStepsPerPath };
    try {
        auto r = director.start(entry, &pos);
        if (director.replayDiverged() && r.wait != Wait::CLICK) {
            end.error = "non-deterministic story: replay diverged after" + describe();
            return end;
        }
        switch (r.wait) {
            case Wait::CHOICE:
                if (prefix.size() >= MAX_CHOICES_PER_PATH) {
                    end.error = "more than " + AString::number(MAX_CHOICES_PER_PATH) +
                                " choices on one path (an endless loop?) after" + describe();
                    break;
                }
                end.choice = true;
                for (size_t i = r.options.size(); i-- > 0;) {
                    auto next = prefix;
                    next.push_back({ .index = uint32_t(i), .text = r.options[i] });
                    end.branches.push_back(std::move(next));
                }
                break;
            case Wait::ENDING:
                end.ending = toString(r.ending.kind) + ":" + r.ending.title;
                break;
            case Wait::MENU:
                break;
            case Wait::FINISHED:
                end.fellOff = true;
                break;
            case Wait::CLICK:
            case Wait::NONE:
                end.error = "more than " + AString::number(maxStepsPerPath) +
                            " clicks without a choice (infinite loop?) after" + describe();
                break;
        }
    } catch (const std::exception& e) {
        end.error = AString(e.what()) + " after" + describe();
    }
    return end;
}

/// KN_TEST_THREADS, or half the cores: the test suite runs other processes beside.
size_t exploreThreads() {
    if (const char* t = std::getenv("KN_TEST_THREADS")) return std::max(1, std::atoi(t));
    return std::max(1u, std::thread::hardware_concurrency() / 2);
}

}   // namespace

ExploreReport explore(const Director::Entry& entry, size_t maxPaths, uint64_t maxStepsPerPath) {
    // every path is replayed from the start by a Director of its own: the paths go to threads, the report is the same
    // as walked one by one (the errors are put back in the depth-first order, by their choice path)
    std::mutex mutex;
    std::condition_variable changed;
    std::vector<ChoiceLog> stack { {} };
    size_t walking = 0;
    ExploreReport report;
    std::vector<std::pair<std::vector<uint32_t>, AString>> errors;
    auto work = [&] {
        std::unique_lock lock(mutex);
        for (;;) {
            changed.wait(lock, [&] { return !stack.empty() || walking == 0; });
            if (stack.empty()) return;
            auto prefix = std::move(stack.back());
            stack.pop_back();
            if (report.paths + walking >= maxPaths) {
                ++report.truncated;
                changed.notify_all();
                continue;
            }
            ++walking;
            lock.unlock();
            auto end = explorePath(entry, prefix, maxStepsPerPath);
            lock.lock();
            --walking;
            if (!end.choice) ++report.paths;
            if (end.ending) report.endings.insert(std::move(*end.ending));
            if (end.fellOff) ++report.fellOffEnd;
            if (end.error) {
                std::vector<uint32_t> at;
                for (const auto& r : prefix) at.push_back(r.index);
                errors.emplace_back(std::move(at), std::move(*end.error));
            }
            for (auto& b : end.branches) stack.push_back(std::move(b));
            changed.notify_all();
        }
    };
    {
        std::vector<std::jthread> helpers;
        for (size_t i = 1; i < exploreThreads(); ++i) helpers.emplace_back(work);
        work();
    }   // joined
    std::ranges::sort(errors, {}, &std::pair<std::vector<uint32_t>, AString>::first);
    for (auto& [at, e] : errors) report.errors.push_back(std::move(e));
    return report;
}

}   // namespace kn
