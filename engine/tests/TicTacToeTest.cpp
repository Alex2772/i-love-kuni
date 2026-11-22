// The opponent of the tic-tac-toe minigame plays «примерно на среднем уровне» (the author): playing for Kuni, the player
// can both lose and win. Played here against scripted players over many seeded games: a perfect player never loses, a
// careful one (takes a win, blocks, otherwise a likely move) both wins and loses, a random one loses more than it wins.
#include <map>
#include <sstream>
#include <gtest/gtest.h>

#include "kn/TicTacToe.h"

#include <random>

using namespace kn::ttt;

namespace {

struct Tally {
    int won = 0, lost = 0, drawn = 0;   // of the player
};

using Player = std::function<uint8_t(const Board&, Mark, const Dice&)>;

/// `games` games, the player is X, the first move alternates as in the minigame (Kuni starts the first one).
Tally play(const Player& player, int games, unsigned seed = 7) {
    std::mt19937 rng(seed);
    const Dice dice = [&](uint32_t n) { return std::uniform_int_distribution<uint32_t>(0, n - 1)(rng); };
    Tally t;
    for (int g = 0; g < games; ++g) {
        Board b {};
        Mark turn = g % 2 == 0 ? Mark::X : Mark::O;
        while (!over(b)) {
            const uint8_t cell = turn == Mark::X ? player(b, Mark::X, dice) : botMove(b, Mark::O, dice);
            EXPECT_EQ(b[cell], Mark::NONE) << "a move onto a taken cell";
            b[cell] = turn;
            turn = other(turn);
        }
        switch (winner(b)) {
            case Mark::X: ++t.won; break;
            case Mark::O: ++t.lost; break;
            case Mark::NONE: ++t.drawn; break;
        }
    }
    return t;
}

const Player PERFECT = [](const Board& b, Mark side, const Dice& dice) { return bestMove(b, side, dice); };
const Player CAREFUL = [](const Board& b, Mark side, const Dice& dice) {
    return botMove(b, side, dice, { .takesWin = 100, .blocks = 100, .bestMove = 0 });
};
const Player RANDOM = [](const Board& b, Mark side, const Dice& dice) {
    return botMove(b, side, dice, { .takesWin = 0, .blocks = 0, .bestMove = 0 });
};

}   // namespace

TEST(TicTacToe, WinnerAndLines) {
    Board b {};
    EXPECT_EQ(winner(b), Mark::NONE);
    b[2] = b[4] = b[6] = Mark::O;
    EXPECT_EQ(winner(b), Mark::O);
    EXPECT_EQ(*winningLine(b), (Line { 2, 4, 6 }));
    const Board draw { Mark::X, Mark::O, Mark::X, Mark::X, Mark::O, Mark::O, Mark::O, Mark::X, Mark::X };
    EXPECT_EQ(winner(draw), Mark::NONE);
    EXPECT_TRUE(over(draw));
}

TEST(TicTacToe, APerfectPlayerNeverLoses) {
    const auto t = play(PERFECT, 400);
    EXPECT_EQ(t.lost, 0);
    EXPECT_GT(t.won, 0) << "the bot is never caught: it plays perfectly, not «средний уровень»";
}

TEST(TicTacToe, ACarefulPlayerBothWinsAndLoses) {
    const auto t = play(CAREFUL, 2000);
    EXPECT_GT(t.won, 2000 / 10) << "won " << t.won << ", lost " << t.lost << ", drawn " << t.drawn;
    EXPECT_GT(t.lost, 2000 / 50) << "won " << t.won << ", lost " << t.lost << ", drawn " << t.drawn;
}

TEST(TicTacToe, ARandomPlayerLosesMoreThanItWins) {
    const auto t = play(RANDOM, 2000);
    EXPECT_GT(t.lost, t.won) << "won " << t.won << ", lost " << t.lost << ", drawn " << t.drawn;
}

/// A drawn game counts for nobody: won 1, lost 1, drawn 1 is a drawn match, not a lost one (the author's 1:1 match was
/// called a loss).
TEST(TicTacToe, AMatchIsWonLostOrDrawnByTheGamesWonAndLost) {
    EXPECT_EQ(kn::ttt::outcome(1, 1), kn::ttt::Outcome::DRAW);
    EXPECT_EQ(kn::ttt::outcome(0, 0), kn::ttt::Outcome::DRAW);
    EXPECT_EQ(kn::ttt::outcome(1, 0), kn::ttt::Outcome::KUNI_WON);
    EXPECT_EQ(kn::ttt::outcome(2, 1), kn::ttt::Outcome::KUNI_WON);
    EXPECT_EQ(kn::ttt::outcome(0, 1), kn::ttt::Outcome::KUNI_LOST);
    EXPECT_EQ(kn::ttt::outcome(1, 2), kn::ttt::Outcome::KUNI_LOST);
}

/// The bonus is for a match won: a careful player gets it sometimes, not always, and draws and losses happen too.
TEST(TicTacToe, AMatchOfThreeIsNeitherCertainNorHopeless) {
    std::map<kn::ttt::Outcome, int> outcomes;
    constexpr int SERIES = 600;
    for (int s = 0; s < SERIES; ++s) {
        const auto t = play(CAREFUL, 3, 1000 + unsigned(s));
        ++outcomes[kn::ttt::outcome(unsigned(t.won), unsigned(t.lost))];
    }
    const auto info = [&] {
        std::ostringstream o;
        o << "won " << outcomes[kn::ttt::Outcome::KUNI_WON] << ", drawn " << outcomes[kn::ttt::Outcome::DRAW] << ", lost "
          << outcomes[kn::ttt::Outcome::KUNI_LOST] << " of " << SERIES;
        return o.str();
    }();
    EXPECT_GT(outcomes[kn::ttt::Outcome::KUNI_WON], SERIES / 10) << info;
    EXPECT_LT(outcomes[kn::ttt::Outcome::KUNI_WON], SERIES * 9 / 10) << info;
    EXPECT_GT(outcomes[kn::ttt::Outcome::DRAW], 0) << info;
    EXPECT_GT(outcomes[kn::ttt::Outcome::KUNI_LOST], 0) << info;
}
