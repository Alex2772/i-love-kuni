// The play statistics in the game window (docs/ANALYTICS.md): what is recorded and when, the offer at an ending, the
// «Глобальная статистика» screen.
#include "kn/ui/GameWindow.h"
#include "kn/ui/AchievementPlate.h"
#include "kn/ui/CoverView.h"
#include "kn/ui/ClickerView.h"
#include "kn/ui/RaceView.h"
#include "kn/ui/PauseSky.h"
#include "kn/ui/Widgets.h"
#include "kn/Audio.h"
#include "kn/Lang.h"
#include "kn/Resources.h"
#include "kn/StatsNet.h"

#include <AUI/Logging/ALogger.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AText.h>

using namespace declarative;
using namespace ass;

namespace kn {

namespace {
using Clock = StatsClient::Clock;

/// The bar of one option: `percent` of the width filled.
_<AView> percentBar(unsigned percent) {
    const AColor fill = AColor(1.f, 1.f, 1.f, 0.45f);
    return Horizontal {
        _new<AView>() AUI_OVERRIDE_STYLE { Expanding { int(percent), 0 }, FixedSize { {}, 6_dp }, BackgroundSolid { fill } },
        _new<AView>() AUI_OVERRIDE_STYLE { Expanding { int(100 - std::min(percent, 100u)), 0 }, FixedSize { {}, 6_dp },
                                           BackgroundSolid { AColor(1.f, 1.f, 1.f, 0.12f) } },
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Margin { 2_dp, 0, 6_dp, 0 } };
}
}   // namespace

bool GameWindow::recording() const {
    return stats::available() && mStats && mState != "dump" && !mEdit && !isExtra() && !mReplaying;
}

AString GameWindow::playthrough() const {
    if (!mStats) return {};
    return mStats->sessionId().valueOr(AString {});   // none outside the story: the extras, `--dump`, `--edit`
}

std::set<AString> GameWindow::playthroughs() const {
    std::set<AString> result;
    const auto keep = [&](const SaveSlot& s) {
        if (!s.session.empty()) result.insert(s.session);
    };
    if (mPersist.autosave) keep(*mPersist.autosave);
    for (const auto& [_, s] : mPersist.slots) keep(s);
    for (const auto& [_, s] : mPersist.chapterSaves) keep(s);
    return result;
}

void GameWindow::record(stats::EventData data) {
    if (recording()) mStats->log().add(std::move(data), Clock::now());
}

AString GameWindow::statsChapter() const {
    const auto& pages = mDirector.pages();
    return pages.empty() ? AString {} : pages.back().chapter;
}

void GameWindow::noteChoiceShown() {
    mShownChoice.reset();
    if (!recording() || !mStats->log().live()) return;
    const auto& style = mDirector.choiceStyle();
    const double now = mStats->log().unpausedSeconds(Clock::now());
    if (style.fullScreen()) {
        // a minigame: its event comes with its result (recordMinigame); a race restarted from the menu is not here
        mMinigameAt = now;
        mMinigameAttempts = 1;
        return;
    }
    if (const auto choice = mDirector.statsChoice()) mShownChoice = ShownChoice { .at = now, .prompt = choice->prompt };
}

void GameWindow::recordChoice(size_t index) {
    const auto shown = std::exchange(mShownChoice, std::nullopt);
    if (!shown || !recording() || index >= mDirector.options().size()) return;
    const auto now = Clock::now();
    record(stats::ChoiceEvent {
        .chapter = statsChapter(),
        .prompt = shown->prompt,
        .option = mDirector.options()[index],
        .options = { mDirector.options().begin(), mDirector.options().end() },
        .decideS = float(mStats->log().unpausedSeconds(now) - shown->at),
    });
}

void GameWindow::reconstructChoices(Clock::time_point now) {
    if (!recording()) return;
    // the replay made each earlier choice again; map them to the statistics and let the client add them under its
    // dedup (it never doubles a save already played in a stats session)
    AVector<stats::ChoiceEvent> choices;
    for (const auto& c : mDirector.replayedChoices()) {
        choices.push_back(stats::ChoiceEvent {
            .chapter = c.chapter,
            .prompt = c.prompt,
            .option = c.option,
            .options = { c.options.begin(), c.options.end() },
            .decideS = 0,
        });
    }
    mStats->reconstructChoices(choices, now);
}

void GameWindow::recordMinigame(AString game, AString result, AOptional<unsigned> place) {
    if (!recording() || !mStats->log().live()) return;
    record(stats::MinigameEvent {
        .game = std::move(game),
        .chapter = statsChapter(),
        .result = std::move(result),
        .place = place,
        .attempts = mMinigameAttempts,
        .durationS = float(mStats->log().unpausedSeconds(Clock::now()) - mMinigameAt),
    });
}

void GameWindow::quitSession() {
    if (!recording() || !mStats->log().live()) return;
    const auto& pages = mDirector.pages();
    AString page = "стр. " + AString::number(pages.size());   // Russian, as every text of the statistics
    if (!statsChapter().empty()) page = statsChapter() + " · " + page;
    record(stats::QuitEvent { .chapter = statsChapter(), .page = std::move(page) });
    mStats->store();
    if (mPersist.settings.sendStats) mStats->send();
    mStats->close();   // the file stays: «Продолжить» or any save of this playthrough goes on with it
}

void GameWindow::onCloseButtonClicked() {
    if (inGame()) quitSession();
    AWindow::onCloseButtonClicked();
}

void GameWindow::showStatsOffer(std::function<void(bool)> then) {
    mState = "confirm";
    mConfirmNo = [then] { then(false); };
    setOverlay(Centered { ui::win95Dialog(mFont, tr("Статистика"),
                                          tr("Отправить анонимную информацию об этом прохождении? Взамен увидишь, что "
                                             "выбирали другие игроки"),
                                          {
                                              ui::win95Button(tr("Да"), [then] { then(true); }),
                                              ui::win95Button(tr("Нет"), [then] { then(false); }),
                                          }) } AUI_OVERRIDE_STYLE {
        Expanding(), BackgroundSolid { AColor(0, 0, 0, 0.85f) }, Padding { 0, 16_dp } });
}

const stats::Catalog& GameWindow::choiceCatalog() {
    if (!mCatalog) {
        constexpr auto path = "stats/catalog.json";
        try {
            const auto bytes = res::read(path);
            mCatalog = stats::parseCatalog(AString(bytes.data(), bytes.size()));
        } catch (const AException& e) {
            ALogger::err("Stats") << "can't read " << path << ": " << e;
            mCatalog = stats::Catalog {};   // the board is empty, «Мои» still shows the player's own choices
        }
    }
    return *mCatalog;
}

void GameWindow::leaveOthers() {
    mAudio->resume();
    mPauseSky = nullptr;
    if (auto to = std::exchange(mOthersBack, {})) to();
    else showEndingCard();
}

void GameWindow::showOthers(std::function<void()> to) {
    if (mState != "others") {   // entering from the ending card or the menu: the quiet loop and the see-through sky of the pause
        mAudio->pause(PauseBed { ui::CALM_PAUSE.music });
        mPauseSky = _new<ui::PauseSky>(ui::CALM_PAUSE.sky);
        mOthersShowAll = false;   // always open on the player's own choices: no spoilers until the player asks for «Все»
        mOthersBack = std::move(to);
    }
    mState = "others";
    const auto back = [this] { leaveOthers(); };
    // the sky under the screen, the content over it (setOverlay replaces the whole stack on each re-entry)
    const auto present = [this](_<AView> frame) {
        setOverlay(Stacked { mPauseSky, std::move(frame) } AUI_OVERRIDE_STYLE { Expanding() });
    };
    const auto message = [&](AString text) {
        present(ui::screen(mFont, tr("Глобальная статистика"),
                           Centered { AText::fromString(std::move(text)) AUI_OVERRIDE_STYLE {
                               mFont, FontSize { 16_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::CENTER, Expanding { 1, 0 } } },
                           back, { .transparent = true }));
    };
    const auto response = mStats->response();
    const auto& session = mStats->lastSession();
    if (!response && mStats->answer() == StatsClient::Answer::WAITING) {
        message(tr("Спрашиваем сервер…"));   // the answer shows this screen again (showEnding)
        return;
    }
    if (!response) {
        message(tr("Не удалось связаться с сервером. Попробуйте позже."));
        return;
    }
    // no session of this playthrough (`--edit`, a sandbox): only the whole board, nothing to mark as the player's own
    const bool mine = session.hasValue();
    if (!mine) mOthersShowAll = true;
    // «Мои» = the choices this playthrough met (no spoilers); «Все» = the whole board the server knows (other branches too)
    const auto& catalog = choiceCatalog();
    const auto choices = mOthersShowAll ? stats::allChoices(*response, session.valueOr(stats::Session {}), catalog)
                                        : stats::seenChoices(*session, *response, catalog);

    _<AViewContainer> list = Vertical {} AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, MaxSize { 560_dp, {} } };
    // the title and the tabs scroll together with the plates: they live inside the scroll area, only "Назад" stays outside
    list->addView(AText::fromString(tr("Глобальная статистика")) AUI_OVERRIDE_STYLE {
        mFont, FontSize { 26_pt }, TextColor { AColor::WHITE }, ATextAlign::CENTER, Margin { 16_dp, 0, 8_dp, 0 } });
    if (mine) {
        list->addView(Centered { Horizontal {
            ui::smallButton(mFont, tr("Мои"), [this] { mOthersShowAll = false; showOthers(); }, !mOthersShowAll),
            ui::smallButton(mFont, tr("Все"), [this] { mOthersShowAll = true; showOthers(); }, mOthersShowAll),
        } } AUI_OVERRIDE_STYLE { Margin { 0, 0, 6_dp, 0 } });
    }
    if (mOthersShowAll) {
        list->addView(ui::plateText(mFont, tr("Осторожно: спойлеры — тут ветки и главы, которые вы могли не видеть."),
                                    ui::DIM_TEXT, 11_pt));
    }
    list->addView(ui::plateText(mFont, tr("Прохождений") + ": " +
                                           AString::number(response->sessions),
                                ui::DIM_TEXT, 11_pt));
    if (choices.empty()) {
        list->addView(ui::plateText(mFont,
                                    mOthersShowAll ? tr("На сервере пока нет данных о выборах.")
                                                   : tr("Вы пока не сделали выборов в этом прохождении. Нажмите «Все», чтобы "
                                                        "увидеть весь борд."),
                                    ui::DIM_TEXT, 13_pt));
    }
    for (const auto& c : choices) {
        _<AViewContainer> plate = Vertical {} AUI_OVERRIDE_STYLE { Expanding { 1, 0 }, Padding { 10_dp, 14_dp } };
        if (!c.chapter.empty()) plate->addView(ui::plateText(mFont, shown(c.chapter), ui::DIM_TEXT, 10_pt));
        if (!c.prompt.empty()) plate->addView(ui::plateText(mFont, shown(c.prompt), AColor::WHITE, 13_pt, 2_dp));
        for (size_t i = 0; i < c.options.size(); ++i) {
            // every option looks the same: a brighter one read as «the most picked». The player's own gets a word, not a
            // colour: a framed «ваш выбор» between the text and the percent
            _<AViewContainer> row = Horizontal { ui::plateText(mFont, shown(c.options[i]), ui::DIM_TEXT, 12_pt, 6_dp) }
                AUI_OVERRIDE_STYLE { Expanding { 1, 0 } };
            if (c.options[i] == c.picked) {
                row->addView(Centered { Label { tr("ваш выбор") } AUI_OVERRIDE_STYLE {
                    mFont, FontSize { 9_pt }, TextColor { AColor::WHITE }, Border { 1_dp, AColor::WHITE },
                    Padding { 1_dp, 5_dp }, Margin { 6_dp, 0, 0, 8_dp } } });
            }
            row->addView(Label { AString::number(c.percent[i]) + "%" } AUI_OVERRIDE_STYLE {
                mFont, FontSize { 12_pt }, TextColor { ui::DIM_TEXT }, Margin { 6_dp, 0, 0, 8_dp } });
            plate->addView(row);
            plate->addView(percentBar(c.percent[i]));
        }
        // the panel the choice was made on under the veil of the ending plates (screens/MainMenu.cpp, endingPlate)
        _<AView> under = c.art ? _<AView>(_new<ui::CoverView>(Cover { .image = { c.art->image }, .focus = { c.art->x, c.art->y },
                                                                     .zoom = c.art->zoom }, 0.8f))
                              : _new<AView>() AUI_OVERRIDE_STYLE { BackgroundSolid { AColor::BLACK.transparentize(0.1f) } };
        list->addView(Stacked { under AUI_OVERRIDE_STYLE { Expanding() }, plate } AUI_OVERRIDE_STYLE {
            Expanding { 1, 0 }, Margin { 4_dp, 0 } });
    }
    present(ui::screen(mFont, {}, ui::centeredScroll(list), back, { .fullscreen = true, .transparent = true }));
}

}   // namespace kn
