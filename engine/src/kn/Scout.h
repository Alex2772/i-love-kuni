#pragma once

#include "Director.h"

#include <AUI/Common/AString.h>

#include <functional>

namespace kn {

/**
 * @brief The story read one page ahead of the player (GameWindow).
 *
 * The same story run a second time, always one step or more ahead of the game. What it reads is the page the next
 * click opens, so the art of that page is loaded while this one is read (GameView::prefetch) and the page turns at
 * once. A choice is not guessed: the scout makes the one the player made, a moment before the game does, and reads on
 * from there.
 *
 * Every roll() is the scout's: the numbers go to `ahead`, and the game takes them from there when it makes the same
 * step (GameWindow::Draws). So the page the scout read is the page played, tarot cards included. The story is
 * deterministic (a save is its log of choices), so when the game has made the clicks the scout made ahead of it the
 * two are on one page. The steps of the two positions are compared then: on a difference the scout knows nothing
 * until it is started again.
 */
class Scout {
public:
    /// Where the rolls of the scout go: the `k`-th number it drew since it began a read (0 first) for a roll of `n`
    /// (GameWindow::Draws::ahead).
    using Ahead = std::function<uint32_t(size_t k, uint32_t n)>;

    Scout(Ahead ahead, Director::UnlockedSource unlocked);

    /// True once start() was called: the scout leads the game, and read() reads.
    [[nodiscard]] bool started() const noexcept { return mDirector != nullptr; }

    /// The game is at `position` of `entry` (Director::start was called): the scout replays the story up to there.
    void start(const Director::Entry& entry, const Position& position);
    /// The scout knows nothing: before the game is at a page, after the game left it, or when it lost step.
    void reset();

    /// The game is about to click. The scout made that click ahead of it, or makes it now: its rolls are the game's.
    void willClick(const Director& game);
    /// The game is about to choose `index`. The scout never reads past a choice, so it makes it now, first.
    void willChoose(const Director& game, size_t index);
    /// The game made its step. When it caught up with the scout the two must be on one page.
    void stepped(const Director& game);

    /// Reads on to the page the next click of the game opens and through the rest of the page the game is on, giving
    /// every page it shows to `shown`, until the page after it opens (which it shows too) or a choice is asked. Nothing
    /// unless the scout is in step with the game and the game waits for a click.
    void read(const Director& game, const std::function<void(const Page&)>& shown);

    /// The page the scout is on: the game's own when the two are in step.
    [[nodiscard]] const Page& page() const noexcept { return mDirector->page(); }

private:
    const Ahead mAhead;
    const Director::UnlockedSource mUnlocked;
    _unique<Director> mDirector;
    size_t mClicksAhead = 0;   // the steps the scout made that the game has not made yet
    size_t mRolls = 0;         // since the scout began to read (Ahead's k)

    /// Before steps of the scout whose numbers the game will take: its next roll is the first of them.
    void restartRolls();
    /// True if the scout waits for what the game waits for.
    [[nodiscard]] bool inStep(const Director& game) const noexcept;
    /// The game caught up: they must be at the same step of the story.
    void caughtUp(const Director& game);
};

}   // namespace kn
// Kuni was here 😸
