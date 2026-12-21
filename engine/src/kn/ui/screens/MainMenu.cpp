#include "kn/ui/GameWindow.h"
#include "kn/ui/AchievementPlate.h"
#include "kn/ui/CoverView.h"
#include "kn/ui/RaceView.h"
#include "kn/ui/CreditsView.h"
#include "kn/ui/TicTacToeView.h"
#include "kn/ui/ClickerView.h"
#include "kn/ui/Widgets.h"
#include "kn/Lang.h"

#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/Thread/AThread.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AText.h>

#include <algorithm>

using namespace declarative;
using namespace ass;

namespace kn {

namespace {
AString endingKindTitle(EndingKind kind) {
    switch (kind) {
        case EndingKind::BAD: return tr("Плохая концовка");
        case EndingKind::GOOD: return tr("Хорошая концовка");
        case EndingKind::TRUE_END: return tr("Каноничная концовка");
        case EndingKind::NORMAL: break;
    }
    return tr("Концовка");
}

using ui::plateText;

inline const AColor PLATE_TEXT { 1.f, 1.f, 1.f, 0.85f };   // the summary: white, a little through

_<AView> section(const ass::Font& font, AString title, size_t opened, size_t total) {
    return Label { "{} · {}/{}"_format(title, opened, total) } AUI_OVERRIDE_STYLE {
        font, FontSize { 13_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::LEFT, Expanding { 1, 0 },
        Margin { 14_dp, 0, 6_dp, 0 } };
}

/// The plate of an ending: its art under a 50% black veil, the title, the kind and what it was about. One not opened
/// yet is the plain veil with «?» (for the true one, a quote too) and its hint: the way, never the answer.
_<AView> endingPlate(const ass::Font& font, const EndingCard& card, bool opened, AOptional<unsigned> percent) {
    const auto& e = card.ending;
    if (!opened) {
        _<AViewContainer> plate = Vertical { plateText(font, "?", AColor(1.f, 1.f, 1.f, 0.6f), 20_pt) } AUI_OVERRIDE_STYLE {
            Expanding { 1, 0 }, Padding { 10_dp, 14_dp }, Margin { 4_dp, 0 }, BackgroundSolid { AColor::BLACK.transparentize(0.5f) } };
        if (e.kind == EndingKind::TRUE_END) plate->addView(plateText(font, tr("«ну что, проснулся, ■■■■?»"), ui::DIM_TEXT, 11_pt));
        if (!card.hint.empty()) plate->addView(plateText(font, tr(card.hint), AColor(1.f, 1.f, 1.f, 0.4f), 11_pt));
        if (percent) plate->addView(ui::unlockRateText(font, *percent));
        return plate;
    }
    _<AViewContainer> text = Vertical {} AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Padding { 10_dp, 14_dp } };
    text->addView(plateText(font, e.pseudo ? tr("Псевдоконцовка") : endingKindTitle(e.kind), ui::DIM_TEXT, 10_pt));
    text->addView(plateText(font, tr(e.title), AColor::WHITE, 20_pt));
    if (!card.summary.empty()) {
        text->addView(plateText(font, tr(card.summary), PLATE_TEXT, 11_pt, 6_dp));
    }
    if (percent) text->addView(ui::unlockRateText(font, *percent));
    return Stacked {
        _new<ui::CoverView>(card.art, 0.8f) AUI_OVERRIDE_STYLE { Expanding() },
        text,
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Margin { 4_dp, 0 } };
}

}   // namespace

void GameWindow::showMenu() {
    stopSkip();
    mState = "menu";
    mFromGame = false;
    dropMinigame();   // «В главное меню» from a paused race: its engine stops with it, the menu has no way back into it
    leavePause();
    // once per launch (the client remembers). Deferred: the constructor shows the menu before `--dump` and `--edit` are
    // set, and they send nothing; a build without the server, sending off and a test run (no address) check in never
    AThread::main()->enqueue([this] {
        if (mState == "dump" || mEdit || !stats::available() || !mPersist.settings.sendStats) return;
        mStats->checkin(true);
    });
    mAudio->music("menu");
    _<AViewContainer> menu = Vertical {
        Label { mConfig.menuTitle } AUI_OVERRIDE_STYLE { mFont, FontSize { 40_pt }, TextColor { AColor::WHITE },
                                                         ATextAlign::CENTER, Margin { 0, 0, 4_dp, 0 } },
        Label { tr(mConfig.menuSubtitle) } AUI_OVERRIDE_STYLE {
            mFont, FontSize { 13_pt }, TextColor { AColor(0.8f, 0.8f, 0.8f) }, ATextAlign::CENTER,
            Margin { 0, 0, 24_dp, 0 } },
    };
    if (mPersist.autosave) {
        menu->addView(ui::mangaButton(mFont, tr("Продолжить"), [this] {
            throughBlack([this] {
                if (!load(*mPersist.autosave)) newGame();
            });
        }));
    }
    menu->addView(ui::mangaButton(mFont, tr("Новая игра"), [this] { throughBlack([this] { newGame(); }); }));
    if (!mPersist.slots.empty()) menu->addView(ui::mangaButton(mFont, tr("Загрузить"), [this] { showSaveLoad(false); }));
    if (!chaptersOnPath(mPersist.chapterSaves, pathHere()).empty()) menu->addView(ui::mangaButton(mFont, tr("Главы"), [this] { showChapters(); }));
    for (const auto& x : mConfig.menuExtras) {
        if (!mPersist.unlocks.contains(x.unlock)) continue;   // a fresh machine sees none of them
        menu->addView(ui::mangaButton(mFont, tr(x.label), [this, entry = x.entry] { throughBlack([this, entry] { newGame(entry); }); }));
    }
    menu->addView(ui::mangaButton(mFont, tr("Концовки и достижения"), [this] { showEndings(); }));
    // the board the server gave last (others.json): only a player who has sent a playthrough or checked in has one (the
    // deal of docs/ANALYTICS.md)
    if (stats::available() && mStats && mStats->response()) {
        menu->addView(ui::mangaButton(mFont, tr("Глобальная статистика"), [this] { showOthers([this] { showMenu(); }); }));
    }
    menu->addView(ui::mangaButton(mFont, tr("Настройки"), [this] { showSettings(); }));
    if (!mLastError.empty()) {
        menu->addView(AText::fromString(tr("Ошибка в сюжете:") + " " + AString(mLastError)) AUI_OVERRIDE_STYLE {
            TextColor { AColor(1.f, 0.4f, 0.4f) }, Expanding { 1, 0 }, Margin { 12_dp, 0, 0, 0 }, MaxSize { 480_dp, {} } });
    }
    if (!mConfig.menuVersion.empty()) {
        menu->addView(Label { mConfig.menuVersion } AUI_OVERRIDE_STYLE {
            FontSize { 9_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::CENTER, Margin { 18_dp, 0, 0, 0 } });
    }
    setOverlay(Stacked { ui::centeredScroll(menu) } AUI_OVERRIDE_STYLE { Expanding() });
}

void GameWindow::showWelcome() {
    if (mConfig.contentWarning.empty()) {
        showSettings();
        return;
    }
    mState = "welcome";
    mFromGame = false;
    // silent on purpose: the card warns about sudden sounds before the first one
    _<AViewContainer> card = Vertical {
        Label { "18+" } AUI_OVERRIDE_STYLE {
            mFont, FontSize { 64_pt }, TextColor { AColor::WHITE }, ATextAlign::CENTER, Expanding { 1, 0 } },
        AText::fromString(tr(mConfig.contentWarning)) AUI_OVERRIDE_STYLE {
            mFont, FontSize { 16_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::CENTER, Expanding { 1, 0 },
            Margin { 8_dp, 0, 28_dp, 0 } },
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Padding { 0, 24_dp } };
    if (!mConfig.aiDisclosure.empty()) {
        card->addView(Label { tr("Раскрытие использования ИИ") } AUI_OVERRIDE_STYLE {
            mFont, FontSize { 20_pt }, TextColor { AColor::WHITE }, ATextAlign::CENTER, Expanding { 1, 0 } });
        card->addView(AText::fromString(tr(mConfig.aiDisclosure)) AUI_OVERRIDE_STYLE {
            mFont, FontSize { 16_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::CENTER, Expanding { 1, 0 },
            Margin { 8_dp, 0, 28_dp, 0 } });
    }
    card->addView(Centered { ui::mangaButton(mFont, tr("Продолжить"), [this] { showSettings(); }) });
    setOverlay(Centered { card } AUI_OVERRIDE_STYLE {
        Expanding(), BackgroundSolid { AColor(0, 0, 0, 0.95f) } });
}

void GameWindow::showChapters() {
    mState = "chapters";
    _<AViewContainer> list = Vertical {};
    const auto here = pathHere();
    for (const auto& [title, slot] : chaptersOnPath(mPersist.chapterSaves, here)) {
        // the chapters past the current point after a jump back, as the history marks its pages
        const bool ahead = slot.position.steps > here.steps;
        list->addView(ui::mangaButton(mFont, ahead ? tr(title) + " — " + tr("впереди") : tr(title), [this, slot = slot, title = title] {
            confirmRollback(slot.position,
                            [this, slot, title] {
                                throughBlack([this, slot, title] {
                                    if (!load(slot, title)) showMenu();
                                });
                            },
                            [this] { showChapters(); });
        }));
    }
    list->addView(ui::mangaButton(mFont, tr("Назад"), [this] { mFromGame ? showGameMenu() : showMenu(); }));
    setOverlay(Stacked { ui::centeredScroll(list) } AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { ui::SHADE } });
}

Position GameWindow::pathHere() const {
    if (mFromGame && inGame()) return pathEnd().position;
    return mPersist.autosave ? mPersist.autosave->position : Position {};
}

_<AViewContainer> GameWindow::unlockPlates(const AOptional<stats::Response>& response, bool openedOnly) {
    _<AViewContainer> list = Vertical {} AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, MaxSize { 560_dp, {} } };

    const auto opened = [this](const EndingCard& c) { return mPersist.endings.contains(endingKey(c.ending)); };
    list->addView(section(mFont, openedOnly ? tr("Открытые концовки") : tr("Концовки"),
                          std::ranges::count_if(mConfig.endings, opened), mConfig.endings.size()));
    for (const auto& card : mConfig.endings) {
        const bool got = opened(card);
        if (openedOnly && !got) continue;
        const auto percent = response ? response->endingPercent(endingKey(card.ending)) : std::nullopt;
        list->addView(endingPlate(mFont, card, got, percent));
    }

    if (!mConfig.achievements.empty()) {
        const auto got = [this](const Achievement& a) { return mPersist.achievements.contains(AString(a.id)); };
        list->addView(section(mFont, openedOnly ? tr("Открытые достижения") : tr("Достижения"),
                              std::ranges::count_if(mConfig.achievements, got), mConfig.achievements.size()));
        for (const auto& a : mConfig.achievements) {
            const bool unlocked = got(a);
            if (openedOnly && !unlocked) continue;
            const auto percent = response ? response->achievementPercent(a.id) : std::nullopt;
            list->addView(ui::achievementPlate(mFont, a, unlocked, percent));
        }
    }
    return list;
}

void GameWindow::showEndings() {
    mState = "endings";
    if (stats::available() && mStats && mPersist.settings.sendStats) mStats->checkin(!mEdit);
    const auto response = stats::available() && mStats ? mStats->response() : std::nullopt;
    auto list = unlockPlates(response, false);
    setOverlay(ui::screen(mFont, tr("Концовки и достижения"), ui::centeredScroll(list), [this] { back(); }, { .fullscreen = true }));
}

AString GameWindow::hintOf(size_t option) const {
    const auto& hints = mDirector.choiceStyle().hints;
    if (option >= hints.size() || hints[option].empty()) return {};
    return shown(hints[option]);
}

void GameWindow::showChoices(const std::vector<AString>& options) {
    mState = "choice";
    // the player's own voice (the fourth wall): Windows 95 buttons; with a `prompt` they sit in a message window
    if (const auto& game = mDirector.choiceStyle().ticTacToe) {
        showTicTacToe(*game);
        return;
    }
    if (const auto& race = mDirector.choiceStyle().race) {
        showRace(*race);
        return;
    }
    if (const auto& fight = mDirector.choiceStyle().clicker) {
        showClicker(*fight);
        return;
    }
    if (const auto& credits = mDirector.choiceStyle().credits) {
        showCredits(*credits);
        return;
    }
    if (const auto& gesture = mDirector.choiceStyle().interact) {
        showInteraction(*gesture);
        return;
    }
    const bool player = mDirector.choiceStyle().from == ChoiceFrom::PLAYER;
    const bool playerDialog = player && !mDirector.choiceStyle().prompt.empty();
    const bool vn = mDirector.page().isVn();   // the VN mode of the interlude «На краю контекста»: another menu
    _<AViewContainer> overlay = Stacked {} AUI_OVERRIDE_STYLE {
        Expanding(), BackgroundSolid { AColor(0, 0, 0, vn && !playerDialog ? 0.15f : 0.35f) } };
    if (const auto& background = mDirector.choiceStyle().background; background) {
        if (auto view = background()) {
            view->setExpanding();
            overlay->addView(std::move(view));
        }
    }
    if (playerDialog) {
        overlay->addView(playerChoiceDialog(options));
        setOverlay(std::move(overlay));
        return;
    }
    _<AViewContainer> list = Vertical {};
    _<AView> runawayArena;   // the runaway button lives over the whole overlay (ui::RunawayButton)
    for (size_t i = 0; i < options.size(); ++i) {
        if (player) {
            list->addView(ui::win95Button(shown(options[i]), [this, i] { chooseOption(i); }));
            continue;
        }
        if (vn) {
            list->addView(ui::vnButton(mFont, shown(options[i]), [this, i] { chooseOption(i); }));
            continue;
        }
        const auto from = mDirector.choiceStyle().from;
        const kn::Pov pov = from == ChoiceFrom::KUNI    ? kn::Pov::KUNI
                            : from == ChoiceFrom::PAPIK ? kn::Pov::PAPIK
                            : mDirector.pages().empty() ? kn::Pov::PAPIK
                                                        : mDirector.pages().back().pov;
        if (const int dodges = mDirector.runawayDodges(i); dodges > 0) {
            auto runaway = ui::runawayButton(mFont, shown(options[i]), [this, i] { chooseOption(i); }, pov, hintOf(i), dodges);
            list->addView(std::move(runaway.slot));
            runawayArena = std::move(runaway.arena);
            continue;
        }
        list->addView(ui::mangaButton(mFont, shown(options[i]), [this, i] { chooseOption(i); }, pov, hintOf(i)));
    }
    for (const auto& text : mDirector.crossedOutOptions()) {
        // struck through with U+0336 after every letter: a road the player can see and no longer take
        std::string src = shown(text).toStdString(), out;
        for (size_t k = 0; k < src.size();) {
            unsigned char c = static_cast<unsigned char>(src[k]);
            size_t n = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
            out.append(src, k, n);
            if (c != ' ') out += "\xCC\xB6";
            k += n;
        }
        list->addView(AText::fromString(AString(out)) AUI_OVERRIDE_STYLE {
            mFont, FontSize { 15_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::CENTER, Expanding { 1, 0 },
            Margin { 8_dp, 0, 4_dp, 0 } });
    }
    overlay->addView(ui::centeredScroll(list));
    if (runawayArena) overlay->addView(std::move(runawayArena));
    setOverlay(std::move(overlay));
}

_<AView> GameWindow::playerChoiceDialog(const std::vector<AString>& options) {
    std::vector<_<AView>> buttons;
    for (size_t i = 0; i < options.size(); ++i) {
        buttons.push_back(ui::win95Button(shown(options[i]), [this, i] { chooseOption(i); }));
    }
    return Centered { ui::win95Dialog(mFont, tr(mDirector.choiceStyle().title), shown(mDirector.choiceStyle().prompt), std::move(buttons)) }
           AUI_OVERRIDE_STYLE { Expanding(), Padding { 0, 16_dp } };
}

void GameWindow::showInteraction(const Interaction& interaction) {
    stopSkip();
    setOverlay(nullptr);   // nothing over the page: the gesture is made on it (the HUD and the Esc menu stay)
    mGame->setInteraction(interaction, [this, option = interaction.option] { chooseOption(option); });
    mGame->focus();
    const auto& options = mDirector.options();
    if (options.size() < 2 && mDirector.choiceStyle().prompt.empty()) return;
    // the other options (Option::gesture): buttons under the page, the prompt over them; nothing covers the art
    _<AViewContainer> strip = Vertical {};
    if (const auto& prompt = mDirector.choiceStyle().prompt; !prompt.empty()) {
        strip->addView(AText::fromString(shown(prompt)) AUI_OVERRIDE_STYLE {
            mFont, FontSize { 15_pt }, TextColor { AColor::WHITE }, ATextAlign::CENTER, Expanding { 1, 0 },
            Margin { 0, 0, 6_dp, 0 } });
    }
    const kn::Pov pov = mDirector.pages().empty() ? kn::Pov::PAPIK : mDirector.pages().back().pov;
    for (size_t i = 0; i < options.size(); ++i) {
        if (i == interaction.option && !mEdit) continue;   // `--edit`: the gesture can't be made, it is a button
        strip->addView(Centered { ui::mangaButton(mFont, shown(options[i]), [this, i] { chooseOption(i); }, pov, hintOf(i)) });
    }
    mAside->addView(SpacerExpanding {});
    mAside->addView(Centered { strip AUI_OVERRIDE_STYLE {
        BackgroundSolid { AColor(0, 0, 0, 0.6f) }, BorderRadius { 10_dp }, Padding { 8_dp, 12_dp }, MaxSize { 520_dp, {} } } }
                    AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Margin { 0, 12_dp, 46_dp, 12_dp } });
    mAside->setVisibility(Visibility::VISIBLE);
}

void GameWindow::showTicTacToe(const TicTacToeArgs& args) {
    stopSkip();
    mState = "minigame";   // no HUD: the table is the whole screen; Esc opens the game menu over it (paused)
    TicTacToeArgs shownArgs = args;
    shownArgs.opponent = shown(args.opponent);
    shownArgs.player = shown(args.player);
    auto view = _new<ui::TicTacToeView>(std::move(shownArgs), mConfig.fontFile, [this](ttt::Outcome outcome) {
        mState = "choice";
        recordMinigame("tictactoe", outcome == ttt::Outcome::KUNI_WON    ? "win"
                                    : outcome == ttt::Outcome::KUNI_LOST ? "lose"
                                                                         : "draw");
        chooseOption(size_t(outcome));   // the options of kn::ticTacToe are in the order of the enum
        if (mState != "game" || mOverlay->getViews().size() != 0) return;   // the story asked for something else at once
        // the manga comes back out of the black
        setOverlay(ui::fadeFromBlack([this] {
            if (mState == "game") setOverlay(nullptr);
        }));
    });
    view->setExpanding();
    mTicTacToe = view;
    setOverlay(Stacked { view } AUI_OVERRIDE_STYLE { Expanding() });
    view->focus();
}

void GameWindow::showRace(const RaceArgs& args) {
    stopSkip();
    mState = "minigame";   // no HUD: the race is the whole screen; Esc opens the game menu over it (paused)
    auto view = _new<ui::RaceView>(args, mConfig.fontFile, mAudio, mGame->lastTouch(), [this](kart::Result result) {
        mState = "choice";
        const AOptional<unsigned> place = mRace ? AOptional<unsigned>(mRace->race().place(kart::Race::PLAYER)) : std::nullopt;
        recordMinigame("race", result.first ? "win" : "lose", place);
        chooseOption(kart::encode(result));   // the index is the result (kn::race)
        if (mState != "game" || mOverlay->getViews().size() != 0) return;   // the story asked for something else at once
        setOverlay(ui::fadeFromBlack([this] {
            if (mState == "game") setOverlay(nullptr);
        }));
    });
    view->setExpanding();
    // the card the moment the speedometer shows 200, not at the finish
    view->onFast = [this, id = args.fastAchievement] {
        if (const auto it = std::ranges::find(mConfig.achievements, id, [](const Achievement& a) { return AString(a.id); });
            it != mConfig.achievements.end()) award(*it);
    };
    // the page under a race is never seen: not drawn either (it was a third of the frame, docs/STORY_API.md «Миниигры»)
    view->onCovers = [this](bool covers) { mGame->setVisibility(covers && mRace ? Visibility::INVISIBLE : Visibility::VISIBLE); };
    mRace = view;
    setOverlay(Stacked { view } AUI_OVERRIDE_STYLE { Expanding() });
    view->focus();
}

void GameWindow::showClicker(const ClickerArgs& args) {
    stopSkip();
    mState = "minigame";   // no HUD: the fight is the whole screen; Esc opens the game menu over it (paused)
    ClickerArgs shownArgs = args;
    shownArgs.name = shown(args.name);
    shownArgs.giveUp = shown(args.giveUp);
    shownArgs.beaten = shown(args.beaten);
    for (auto& bonus : shownArgs.hpBonuses) bonus.label = shown(bonus.label);
    for (auto& taunt : shownArgs.taunts) {
        taunt.losing = shown(taunt.losing);
        taunt.winning = shown(taunt.winning);
    }
    if (shownArgs.intro) {
        shownArgs.intro->over = shown(args.intro->over);
        shownArgs.intro->title = shown(args.intro->title);
    }
    ui::ClickerView::Chrome chrome {
        .button = [this](AString text, std::function<void()> onClick) { return ui::mangaButton(mFont, std::move(text), std::move(onClick)); },
        .shown = [this](AStringView text) { return shown(text); },   // the sequel's lines and buttons, as it says them
    };
    auto view = _new<ui::ClickerView>(std::move(shownArgs), mConfig.fontFile, mAudio, std::move(chrome), [this](clicks::Outcome outcome) {
        mState = "choice";
        if (mClicker && mClicker->beatenLeftHanded()) award(mConfig.machine.leftHandOnly);
        // a sequel's answer (fight on, back down) comes after the foe is down
        recordMinigame("clicker", outcome == clicks::Outcome::GAVE_UP ? "lose" : "win");
        chooseOption(size_t(outcome));   // the options of kn::clicker are in the order of the enum
        if (mState != "game" || mOverlay->getViews().size() != 0) return;   // the story asked for something else at once
        setOverlay(ui::fadeFromBlack([this] {
            if (mState == "game") setOverlay(nullptr);
        }));
    });
    view->setExpanding();
    mClicker = view;
    setOverlay(Stacked { view } AUI_OVERRIDE_STYLE { Expanding() });
    view->focus();
}

void GameWindow::showCredits(const CreditsArgs& args) {
    stopSkip();
    mState = "credits";   // no HUD, no game menu: the roll is the whole screen, a click or Esc skips it
    // the roll lasts one play of its song; no file (yet): about the length of a song
    const auto length = musicLength(args.music).valueOr(std::chrono::milliseconds(std::chrono::minutes(1)));
    auto view = _new<ui::CreditsView>(args, length, [this] {
        mState = "choice";
        chooseOption(0);
        if (mState != "game" || mOverlay->getViews().size() != 0) return;   // the story asked for something else at once
        setOverlay(ui::fadeFromBlack([this] {
            if (mState == "game") setOverlay(nullptr);
        }));
    });
    view->setExpanding();
    mCredits = view;
    setOverlay(Stacked { view } AUI_OVERRIDE_STYLE { Expanding() });
    view->focus();
}

void GameWindow::showEnding(const EndingArgs& ending) {
    const bool dump = mState == "dump";
    mState = "ending";
    stopSkip();
    const bool skipWasOpen = mPersist.skipUnlocked();
    if (!ending.title.empty() && mEntry.empty()) {   // sandboxes don't unlock endings
        mPersist.endings.insert(endingKey(ending));
        const bool all = std::ranges::all_of(mConfig.endings, [this](const EndingCard& c) { return mPersist.endings.contains(endingKey(c.ending)); });
        if (all && !mConfig.endings.empty()) award(mConfig.machine.allEndings);
        for (const auto& set : mConfig.machine.opened) {
            if (std::ranges::none_of(set.endings, [&](const EndingArgs& e) { return endingKey(e) == endingKey(ending); })) continue;
            if (!std::ranges::all_of(set.endings, [this](const EndingArgs& e) { return mPersist.endings.contains(endingKey(e)); })) continue;
            award(set.achievement);
        }
    }
    if (ending.pseudo && mSafeSave && mSafeSave->entry == mEntry) {
        mPersist.autosave = mSafeSave;   // «хм, ну ладно»: back to the last choice, the save survives
    } else if (mEntry.empty() || (mPersist.autosave && mPersist.autosave->entry == mEntry)) {
        mPersist.autosave.reset();
    }
    // Pseudo endings are unlocked too, although the player can resume the same session from the last choice.
    const bool counted = recording() && mStats->log().live() && !ending.title.empty() &&
                         (!ending.pseudo || mEntry.empty());
    if (counted) {
        record(stats::EndingEvent { .ending = endingKey(ending) });
        if (!ending.pseudo) mStats->log().finish();
        mStats->store();
    }
    mPersist.store();
    updateSkipButton();
    mEndingCard = EndingCardArgs { .ending = ending, .firstEnding = !skipWasOpen && mPersist.skipUnlocked() };

    // the play statistics (docs/ANALYTICS.md): a real ending finishes the session; a pseudo one goes back to a choice
    if (!counted || ending.pseudo) {
        // `--edit`, a sandbox, the extras: nothing is sent, but the board the server gave last (others.json) is still
        // there to look at — the whole of it, there is no session of this playthrough to filter by
        mEndingCard->others = !dump && !ending.pseudo && !ending.title.empty() && stats::available() && mStats &&
                              mStats->response().hasValue();
        showEndingCard();
        return;
    }
    const auto send = [this] {
        mEndingCard->others = true;
        mStats->send([this] {
            if (mState == "others" && mStats->answer() == StatsClient::Answer::FAILED) showOthers();
        }, mPersist.settings.sendStats);
        mStats->close();
    };
    if (mPersist.settings.sendStats) {
        send();
        showEndingCard();
        return;
    }
    // the deal: this one playthrough for what the others chose
    showStatsOffer([this, send](bool yes) {
        if (yes) send();
        else mStats->close();
        showEndingCard();
    });
}

void GameWindow::showEndingCard() {
    if (!mEndingCard) return;
    mState = "ending";
    const auto& [ending, firstEnding, others] = *mEndingCard;
    // the title is AText: a long one wraps on a phone instead of running off the screen
    _<AViewContainer> card = Vertical {
        Label { endingKindTitle(ending.kind) } AUI_OVERRIDE_STYLE {
            mFont, FontSize { 14_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::CENTER, Expanding { 1, 0 } },
        AText::fromString(ending.title.empty() ? tr("Конец") : tr(ending.title)) AUI_OVERRIDE_STYLE {
            mFont, FontSize { 32_pt }, TextColor { AColor::WHITE }, ATextAlign::CENTER, Expanding { 1, 0 },
            Margin { 4_dp, 0, 24_dp, 0 } },
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Padding { 0, 24_dp } };
    if (others) card->addView(Centered { ui::mangaButton(mFont, tr("Глобальная статистика"), [this] {
        showOthers([this] { showEndingCard(); });
    }) });
    card->addView(Centered { ui::mangaButton(mFont, tr("В меню"), [this, firstEnding] {
        if (firstEnding) showSkipUnlocked([this] { showMenu(); });
        else showMenu();
    }) });
    setOverlay(Centered { card } AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { AColor(0, 0, 0, 0.85f) } });
}

namespace {
/// The question of a confirm/notice: AText, so a long one («Replace the saves on this device…») wraps on a phone
/// instead of running off the screen.
_<AView> dialogText(const ass::Font& font, AString text) {
    return AText::fromString(std::move(text)) AUI_OVERRIDE_STYLE {
        font, FontSize { 16_pt }, TextColor { AColor::WHITE }, ATextAlign::CENTER, Expanding { 1, 0 },
        Margin { 0, 0, 16_dp, 0 } };
}
}   // namespace

void GameWindow::showConfirm(AString question, std::function<void()> onYes, std::function<void()> onNo) {
    mState = "confirm";
    mConfirmNo = onNo;
    setOverlay(Centered { Vertical {
        dialogText(mFont, std::move(question)),
        Centered { ui::mangaButton(mFont, tr("Да"), std::move(onYes)) },
        Centered { ui::mangaButton(mFont, tr("Нет"), std::move(onNo)) },
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Padding { 0, 24_dp } } } AUI_OVERRIDE_STYLE {
        Expanding(), BackgroundSolid { ui::SHADE } });
}

void GameWindow::confirmRollback(const Position& to, std::function<void()> go, std::function<void()> stay) {
    if (!inGame()) {
        go();
        return;
    }
    const auto end = pathEnd();
    // forward along the path, or back past no choice: the same pages come again, nothing to lose
    const bool back = to.steps < mDirector.position().steps && to.choices.size() < end.position.choices.size();
    if (!back || savedAtOrBeyond(mPersist.slots, mEntry, end.position)) {
        go();
        return;
    }
    mState = "confirm";
    mConfirmNo = stay;
    _<AViewContainer> body = Vertical {
        dialogText(mFont, tr("Это прохождение не сохранено. Если изменить выборы, его главы пропадут из «Глав» и "
                             "истории. Сохранить его?")),
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Padding { 0, 24_dp } };
    if (const auto slot = mPersist.freeSlot()) {
        // the far end of the path, not the page the menu is open on: a jump back before this one left pages ahead
        const auto shot = mFuture.empty() ? mShot : nullptr;
        body->addView(Centered { ui::mangaButton(mFont, tr("Сохранить в слот") + " " + AString::number(*slot), [this, slot = *slot, end, shot, go] {
            writeSlot(slot, end, shot);
            go();
        }) });
    } else {
        body->addView(Centered { ui::mangaButton(mFont, tr("Сохранить…"), [this] { showSaveLoad(true); }) });
    }
    body->addView(Centered { ui::mangaButton(mFont, tr("Вернуться без сохранения"), std::move(go)) });
    body->addView(Centered { ui::mangaButton(mFont, tr("Отмена"), std::move(stay)) });
    setOverlay(Centered { body } AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { ui::SHADE } });
}

void GameWindow::showNotice(AString text, std::function<void()> onOk, AString path) {
    mState = "confirm";
    mConfirmNo = onOk;
    _<AViewContainer> body = Vertical { dialogText(mFont, std::move(text)) } AUI_OVERRIDE_STYLE {
        Expanding { 1, 0 }, Padding { 0, 24_dp } };
    if (!path.empty()) {
        body->addView(AText::fromString(std::move(path), { WordBreak::BREAK_ALL }) AUI_OVERRIDE_STYLE {
            mFont, FontSize { 12_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::CENTER, Expanding { 1, 0 },
            Margin { 0, 0, 16_dp, 0 } });
    }
    body->addView(Centered { ui::mangaButton(mFont, "OK", std::move(onOk)) });
    setOverlay(Centered { body } AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { ui::SHADE } });
}

}   // namespace kn
