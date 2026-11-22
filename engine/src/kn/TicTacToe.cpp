#include "TicTacToe.h"

#include <AUI/Common/AVector.h>

#include <climits>
#include <stdexcept>

namespace kn::ttt {
namespace {

AVector<uint8_t> freeCells(const Board& b) {
    AVector<uint8_t> cells;
    for (uint8_t i = 0; i < b.size(); ++i) {
        if (b[i] == Mark::NONE) cells.push_back(i);
    }
    return cells;
}

/// The cells where `m` makes three in a line with its next move.
AVector<uint8_t> threats(const Board& b, Mark m) {
    AVector<uint8_t> cells;
    for (uint8_t i : freeCells(b)) {
        Board next = b;
        next[i] = m;
        if (winner(next) == m) cells.push_back(i);
    }
    return cells;
}

uint8_t any(const AVector<uint8_t>& cells, const Dice& dice) { return cells[dice(uint32_t(cells.size()))]; }

bool chance(unsigned percent, const Dice& dice) { return dice(100) < percent; }

/// +1: `side` wins with best play from here, 0: a draw, -1: loses; `turn` moves next.
int score(Board& b, Mark side, Mark turn) {
    if (const auto w = winner(b); w != Mark::NONE) return w == side ? 1 : -1;
    if (full(b)) return 0;
    // 3^9 boards × whose move × whose score: each is solved once per process
    constexpr size_t BOARDS = 19683;
    thread_local std::array<int8_t, BOARDS * 4> memo = [] {
        std::array<int8_t, BOARDS * 4> m;
        m.fill(INT8_MIN);
        return m;
    }();
    size_t key = 0;
    for (auto m : b) key = key * 3 + size_t(m);
    key = key * 4 + (side == Mark::X ? 0 : 2) + (turn == Mark::X ? 0 : 1);
    if (memo[key] != INT8_MIN) return memo[key];
    int best = turn == side ? -2 : 2;
    for (uint8_t i = 0; i < b.size(); ++i) {
        if (b[i] != Mark::NONE) continue;
        b[i] = turn;
        const int s = score(b, side, other(turn));
        b[i] = Mark::NONE;
        best = turn == side ? std::max(best, s) : std::min(best, s);
    }
    memo[key] = int8_t(best);
    return best;
}

/// What a person plays without thinking: the centre, a corner, anything.
uint8_t likelyMove(const Board& b, const Dice& dice) {
    if (b[4] == Mark::NONE && chance(50, dice)) return 4;
    AVector<uint8_t> corners;
    for (uint8_t i : { 0, 2, 6, 8 }) {
        if (b[i] == Mark::NONE) corners.push_back(i);
    }
    if (!corners.empty() && chance(50, dice)) return any(corners, dice);
    return any(freeCells(b), dice);
}

}   // namespace

uint8_t bestMove(const Board& b, Mark side, const Dice& dice) {
    const auto cells = freeCells(b);
    if (cells.empty()) throw std::logic_error("ttt::bestMove: the board is full");
    AVector<uint8_t> best;
    int top = -2;
    Board scratch = b;
    for (uint8_t i : cells) {
        scratch[i] = side;
        const int s = score(scratch, side, other(side));
        scratch[i] = Mark::NONE;
        if (s > top) {
            top = s;
            best.clear();
        }
        if (s == top) best.push_back(i);
    }
    return any(best, dice);
}

uint8_t botMove(const Board& b, Mark side, const Dice& dice, Strength s) {
    if (over(b)) throw std::logic_error("ttt::botMove: the game is over");
    if (const auto wins = threats(b, side); !wins.empty() && chance(s.takesWin, dice)) return any(wins, dice);
    if (const auto blocks = threats(b, other(side)); !blocks.empty() && chance(s.blocks, dice)) return any(blocks, dice);
    if (chance(s.bestMove, dice)) return bestMove(b, side, dice);
    return likelyMove(b, dice);
}

}   // namespace kn::ttt
