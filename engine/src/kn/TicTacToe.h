#pragma once

/// The rules of the tic-tac-toe minigame (kn::ticTacToe, docs/STORY_API.md «Миниигры») and its opponent. No UI here:
/// the board is drawn by kn::ui::TicTacToeView, the tests play the bot against scripted players
/// (engine/tests/TicTacToeTest.cpp).

#include <AUI/Common/AOptional.h>

#include <array>
#include <cstdint>
#include <functional>

namespace kn::ttt {

enum class Mark : uint8_t { NONE, X, O };

/// Cells row by row, top left first.
using Board = std::array<Mark, 9>;

/// The three cells of a line.
using Line = std::array<uint8_t, 3>;

inline constexpr std::array<Line, 8> LINES = { {
    { 0, 1, 2 }, { 3, 4, 5 }, { 6, 7, 8 },   // rows
    { 0, 3, 6 }, { 1, 4, 7 }, { 2, 5, 8 },   // columns
    { 0, 4, 8 }, { 2, 4, 6 },                // diagonals
} };

[[nodiscard]] constexpr Mark other(Mark m) { return m == Mark::X ? Mark::O : Mark::X; }

/// The line three of one mark stand on, if any.
[[nodiscard]] constexpr AOptional<Line> winningLine(const Board& b) {
    for (const auto& l : LINES) {
        if (b[l[0]] != Mark::NONE && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]]) return l;
    }
    return std::nullopt;
}

/// The mark that has three in a line; NONE while nobody has.
[[nodiscard]] constexpr Mark winner(const Board& b) {
    if (const auto l = winningLine(b)) return b[(*l)[0]];
    return Mark::NONE;
}

[[nodiscard]] constexpr bool full(const Board& b) {
    for (auto m : b) {
        if (m == Mark::NONE) return false;
    }
    return true;
}

[[nodiscard]] constexpr bool over(const Board& b) { return winner(b) != Mark::NONE || full(b); }

/// How a match ended for Kuni (the player plays for her): more games won than lost, fewer, or as many. A drawn game counts
/// for nobody: won 1, lost 1, drawn 1 is a draw.
enum class Outcome { KUNI_WON, KUNI_LOST, DRAW };

[[nodiscard]] constexpr Outcome outcome(unsigned won, unsigned lost) {
    if (won > lost) return Outcome::KUNI_WON;
    if (won < lost) return Outcome::KUNI_LOST;
    return Outcome::DRAW;
}

/// A number in [0, n): the bot's dice (the game window gives it a real RNG, the tests a seeded one).
using Dice = std::function<uint32_t(uint32_t)>;

/// How strong the opponent is: the chance (percent) of each move a careful player makes. All 100 is a perfect player
/// (it never loses), all 0 is random.
struct Strength {
    unsigned takesWin = 90;    // three in a line is one move away: takes it
    unsigned blocks = 70;      // the other one is a move away from three: blocks it
    unsigned bestMove = 35;    // otherwise the minimax move instead of a likely one (the centre, a corner, any)
};

/// «Примерно средний уровень» (the author): a player who is careful can win, a careless one loses.
inline constexpr Strength MEDIUM {};

/// The cell `side` plays on `b` (a free one; `b` is not over).
[[nodiscard]] uint8_t botMove(const Board& b, Mark side, const Dice& dice, Strength s = MEDIUM);

/// The minimax move: never loses, wins when it can (ties broken by `dice`).
[[nodiscard]] uint8_t bestMove(const Board& b, Mark side, const Dice& dice);

}   // namespace kn::ttt
