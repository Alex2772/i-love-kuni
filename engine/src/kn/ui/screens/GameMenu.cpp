#include "kn/ui/GameWindow.h"
#include "kn/ui/RaceView.h"
#include "kn/ui/ClickerView.h"
#include "kn/ui/TicTacToeView.h"
#include "kn/ui/Widgets.h"
#include "kn/Lang.h"

#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ALabel.h>

using namespace declarative;
using namespace ass;

namespace kn {

namespace {
/// The distorted twin of a VN screen looks out of the pause menu: a dim picture drawn behind the buttons, on the right.
class MenuFace : public AView {
public:
    MenuFace(_<GameView> game, AString id) : mGame(std::move(game)), mId(std::move(id)) {}
    void render(ARenderContext ctx) override {
        AView::render(ctx);
        if (mGame) mGame->drawFace(ctx.render, mId, glm::vec2(getSize()));
    }

private:
    _<GameView> mGame;
    AString mId;
};
}   // namespace

void GameWindow::openGameMenu() {
    if (mState != "game" && mState != "choice" && mState != "minigame") return;
    if (mGame->hung()) return;   // a hung game (kn::lag()) does not open its menu either
    stopSkip();
    if (mState == "minigame" && mTicTacToe) mTicTacToe->setPaused(true);   // the table waits under the menu
    if (mState == "minigame" && mRace) mRace->setPaused(true);
    if (mState == "minigame" && mClicker) mClicker->setPaused(true);
    captureShot();   // before the menu covers the page
    // the story's music waits under the menu, a quiet loop in its place; the race goes on under it, only quieter
    mAudio->pause(mState == "minigame" && mRace ? MenuSound { PauseDuck {} } : MenuSound { PauseBed { mDirector.pauseMusic() } });
    mFromGame = true;
    showGameMenu();
}

void GameWindow::showGameMenu() {
    mState = "game_menu";
    const AString face = mGame->menuFaceId();   // empty outside the horror rounds of «На краю контекста»
    const auto title = [&](AString text) {
        return Label { std::move(text) } AUI_OVERRIDE_STYLE {
            mFont, FontSize { 30_pt }, TextColor { AColor::WHITE }, ATextAlign::CENTER, Margin { 0, 0, 16_dp, 0 } };
    };
    const bool race = mRace && mDirector.wait() == Wait::CHOICE && mDirector.choiceStyle().race;
    _<AViewContainer> items = Vertical {
        title(tr("Меню")),
        ui::mangaButton(mFont, tr("Продолжить"), [this] { closeGameMenu(); }),
        ui::mangaButton(mFont, tr("История"), [this] { showHistory(); }),
        ui::mangaButton(mFont, tr("Сохранить"), [this] { showSaveLoad(true); }),
        ui::mangaButton(mFont, tr("Загрузить"), [this] { showSaveLoad(false); }),
        ui::mangaButton(mFont, tr("К началу главы…"), [this] { showChapters(); }),
        ui::mangaButton(mFont, tr("Настройки"), [this] { showSettings(); }),
        ui::mangaButton(mFont, tr("Главное меню"), [this] {
            autosave();   // "Продолжить" in the main menu brings the player right here
            showMenu();
        }),
    };
    if (race) {
        // the race's own part of the menu, under a line: nitro_dev's game, so Kuni's night-blue button
        items->addView(_new<AView>() AUI_OVERRIDE_STYLE {
            FixedSize { {}, 2_dp }, Expanding { 1, 0 }, BackgroundSolid { AColor::WHITE.transparentize(0.6f) }, Margin { 20_dp, 4_dp } });
        items->addView(title("Star Drift"));
        items->addView(ui::mangaButton(mFont, tr("Перезапустить заезд"), [this] { restartRace(); }, Pov::KUNI));
    }
    auto menu = ui::centeredScroll(std::move(items));
    // the shade is the background of the whole stack, so the twin's face is lit above it and the buttons above the face
    if (race) {
        // the paused race stays under the menu
        setOverlay(Stacked { mRace, Stacked { std::move(menu) } AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { ui::SHADE } } }
                       AUI_OVERRIDE_STYLE { Expanding() });
        return;
    }
    if (mClicker && mDirector.wait() == Wait::CHOICE && mDirector.choiceStyle().clicker) {
        // the paused fight stays under the menu
        setOverlay(Stacked { mClicker, Stacked { std::move(menu) } AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { ui::SHADE } } }
                       AUI_OVERRIDE_STYLE { Expanding() });
        return;
    }
    if (mTicTacToe && mDirector.wait() == Wait::CHOICE && mDirector.choiceStyle().ticTacToe) {
        // the paused table stays under the menu, not the manga page under the minigame
        setOverlay(Stacked { mTicTacToe, Stacked { std::move(menu) } AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { ui::SHADE } } }
                       AUI_OVERRIDE_STYLE { Expanding() });
        return;
    }
    if (face.empty()) {
        setOverlay(Stacked { std::move(menu) } AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { ui::SHADE } });
    } else {
        setOverlay(Stacked { _new<MenuFace>(mGame, face) AUI_OVERRIDE_STYLE { Expanding() }, std::move(menu) }
                       AUI_OVERRIDE_STYLE { Expanding(), BackgroundSolid { ui::SHADE } });
    }
}

void GameWindow::restartRace() {
    mFromGame = false;
    mAudio->resume();
    const RaceArgs args = mRace->args();
    showRace(args);   // a new race from the black, the old one goes with its view
}

void GameWindow::closeGameMenu() {
    mFromGame = false;
    mAudio->resume();
    if (mRace && mDirector.wait() == Wait::CHOICE && mDirector.choiceStyle().race) {
        // back to the same race, where it stopped
        mState = "minigame";
        setOverlay(Stacked { mRace } AUI_OVERRIDE_STYLE { Expanding() });
        mRace->setPaused(false);
        mRace->focus();
        return;
    }
    if (mClicker && mDirector.wait() == Wait::CHOICE && mDirector.choiceStyle().clicker) {
        // back to the same fight, where it stopped
        mState = "minigame";
        setOverlay(Stacked { mClicker } AUI_OVERRIDE_STYLE { Expanding() });
        mClicker->setPaused(false);
        mClicker->focus();
        return;
    }
    if (mTicTacToe && mDirector.wait() == Wait::CHOICE && mDirector.choiceStyle().ticTacToe) {
        // back to the same match, not a new one
        mState = "minigame";
        setOverlay(Stacked { mTicTacToe } AUI_OVERRIDE_STYLE { Expanding() });
        mTicTacToe->setPaused(false);
        mTicTacToe->focus();
        return;
    }
    if (mDirector.wait() == Wait::CHOICE) {
        showChoices(mDirector.options());
        return;
    }
    mState = "game";
    setOverlay(nullptr);
    mGame->focus();
}

}   // namespace kn
