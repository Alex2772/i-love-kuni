#include "Scout.h"

namespace kn {

Scout::Scout(Ahead ahead, Director::UnlockedSource unlocked) : mAhead(std::move(ahead)), mUnlocked(std::move(unlocked)) {}

void Scout::start(const Director::Entry& entry, const Position& position) {
    reset();
    mDirector = std::make_unique<Director>();
    mDirector->setDrawSource([this](uint32_t n) { return mAhead(mRolls++, n); });
    mDirector->setUnlockedSource(mUnlocked);
    mDirector->setInvariantSink([](AString) {});   // the game logs it
    const bool fresh = position == Position {};   // as the game started: a new story has no log to replay
    mDirector->start(entry, fresh ? nullptr : &position);
}

void Scout::reset() {
    mDirector = nullptr;
    mClicksAhead = 0;
}

void Scout::willClick(const Director& game) {
    if (!mDirector) return;
    if (inStep(game) && mClicksAhead == 0) {
        restartRolls();
        mDirector->advance();
        mClicksAhead = 1;
    }
}

void Scout::willChoose(const Director& game, size_t index) {
    if (!mDirector) return;
    // the scout never reads past a choice: it is in step with the game here, or what it read is not what is played
    if (mClicksAhead > 0 || !inStep(game)) {
        reset();
        return;
    }
    restartRolls();
    mDirector->choose(index);
    mClicksAhead = 1;
}

void Scout::stepped(const Director& game) {
    if (!mDirector) return;
    if (mClicksAhead == 0) {
        reset();   // a step the scout did not make first: it is not ahead of the game any more
        return;
    }
    if (--mClicksAhead == 0) caughtUp(game);
}

void Scout::read(const Director& game, const std::function<void(const Page&)>& shown) {
    if (!mDirector || mClicksAhead > 0 || game.wait() != Wait::CLICK) return;
    if (!inStep(game)) {
        reset();
        return;
    }
    restartRolls();
    while (mDirector->wait() == Wait::CLICK) {
        ++mClicksAhead;
        const bool opened = mDirector->advance().newPage;
        shown(mDirector->page());
        if (opened) return;   // the page after the one the game is on: what its next click opens
    }
}

void Scout::restartRolls() {
    // the game took every number of the scout's last read: the next one it draws is the first of the next
    mRolls = 0;
}

/// True if the scout waits for what the game waits for: else it is not the story the game plays, and a step of it
/// would throw (Director::advance outside a click).
bool Scout::inStep(const Director& game) const noexcept { return mDirector->wait() == game.wait(); }

void Scout::caughtUp(const Director& game) {
    if (mDirector->position().steps != game.position().steps) reset();
}

}   // namespace kn
// Kuni was here 😸
