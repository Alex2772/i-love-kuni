#pragma once

/// The tic-tac-toe minigame on screen (kn::ticTacToe): a full-window overlay over the manga page. The screen fades to
/// black, the table of `TicTacToeArgs::table` comes up with the grid pencilled on its sheet of paper, the opponent's nick
/// over the board and the player's under it (chess.com: the other player on top, you at the bottom), the games are
/// played, the result is shown, the screen fades to black again and `onDone(outcome)` is called. The way back from black is
/// `fadeFromBlack`.

#include <AUI/Font/AFontStyle.h>
#include <AUI/View/AView.h>

#include "kn/ImageCache.h"
#include "kn/Story.h"
#include "kn/TicTacToe.h"
#include "kn/ui/render/Shape.h"

#include <chrono>
#include <functional>
#include <map>
#include <random>

namespace kn::ui {

class TicTacToeView : public AView {
public:
    using Clock = std::chrono::steady_clock;

    TicTacToeView(TicTacToeArgs args, AStringView fontFile, std::function<void(ttt::Outcome)> onDone);

    void render(ARenderContext ctx) override;
    void onPointerPressed(const APointerPressedEvent& event) override;

    /// What a click on cell `cell` (0..8, row by row) does; a negative one presses the button under the finished game.
    /// aui-remote plays the game with it (`game.tictactoe`).
    void press(int cell);
    /// aui-remote: the series ends at once with `won` games won and `lost` lost (fades out as usual).
    void finish(unsigned won, unsigned lost);
    /// The game menu (Esc) is over the table: the bot does not move and the animations wait.
    void setPaused(bool paused);

    [[nodiscard]] const ttt::Board& board() const noexcept { return mBoard; }
    [[nodiscard]] unsigned won() const noexcept { return mWon; }
    [[nodiscard]] unsigned lost() const noexcept { return mLost; }
    [[nodiscard]] unsigned game() const noexcept { return mGame; }
    /// "fade_in", "player", "opponent", "game_over", "result", "fade_out" or "done".
    [[nodiscard]] AString phaseName() const;

private:
    enum class Phase { FADE_IN, PLAY, GAME_OVER, RESULT, FADE_OUT, DONE };

    struct Mark {
        uint8_t cell;
        ttt::Mark mark;
        Clock::time_point at;
    };

    /// Where everything is this frame, in the view's px.
    struct Geometry {
        glm::vec2 paperPos, paperSize;
        glm::vec2 board;   // top left of the board square
        float side = 0;
        glm::vec2 topBar, bottomBar;   // top left of the player rows, each `side` wide
        float barH = 0;
        [[nodiscard]] float cell() const { return side / 3.f; }
        [[nodiscard]] glm::vec2 cellPos(uint8_t i) const { return board + glm::vec2(float(i % 3), float(i / 3)) * cell(); }
    };

    TicTacToeArgs mArgs;
    std::function<void(ttt::Outcome)> mOnDone;
    ImageCache mImages;
    AFontStyle mFont;
    std::mt19937 mRng { std::random_device {}() };

    Phase mPhase = Phase::FADE_IN;
    Clock::time_point mPhaseStart = Clock::now();
    ttt::Board mBoard {};
    ttt::Mark mTurn = ttt::Mark::X;
    std::vector<Mark> mMarks;
    AOptional<Clock::time_point> mBotAt;        // the opponent moves then (he «thinks»)
    AOptional<Clock::time_point> mStruckAt;     // the winning line is struck through since
    Clock::time_point mGridAt = Clock::now();   // the grid is pencilled since
    unsigned mGame = 0, mWon = 0, mLost = 0;
    bool mDoneCalled = false;
    AOptional<Clock::time_point> mPausedAt;   // since when the menu is over the table

    // what the last frame drew where, for the clicks
    Geometry mGeometry;
    glm::vec2 mButtonPos {}, mButtonSize {};

    // finished strokes are rasterized once per size
    float mCachedSide = 0;
    draw::ShapeTexture mGrid;
    std::map<size_t, draw::ShapeTexture> mMarkTextures;

    [[nodiscard]] Geometry geometry(IRenderer& render);
    void startGame();
    void place(uint8_t cell);
    void afterMove();
    void opponentMoves();
    void next();
    void setPhase(Phase p);
    [[nodiscard]] float phaseTime() const;
    [[nodiscard]] uint32_t dice(uint32_t n);

    void drawScene(IRenderer& render, const Geometry& g);
    void drawBar(IRenderer& render, glm::vec2 pos, float width, float h, AStringView name, unsigned score, bool active,
                 bool thinking, AColor avatar, const Ref<Image>& picture = {});
    void drawResult(IRenderer& render, const Geometry& g);
    void text(IRenderer& render, glm::vec2 pos, AStringView s, float size, AColor color, bool centred = false);
};

/// Black over the window, fading out to what is under it (the manga after the minigame); `done` once it is gone.
_<AView> fadeFromBlack(std::function<void()> done);

}   // namespace kn::ui
