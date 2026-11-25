#pragma once

/// The rules of the clicker minigame (kn::clicker, docs/STORY_API.md «Миниигры»): a foe with an HP bar that heals itself,
/// beaten down by clicks. No UI here: kn::ui::ClickerView draws it, engine/tests/ClickerTest.cpp checks the pace.
/// Clicker Heroes is the reference: every click is a number off the bar, now and then a crit.

#include <AUI/Common/AOptional.h>

#include <algorithm>

namespace kn::clicks {

/// How the fight ended: the foe is down, or the player let it win (the button under it). With a sequel
/// (kn::ClickerSequel) the foe down is not the end: the one who came after him is fought (FIGHT_ON) or let be
/// (BACK_DOWN). New ones go last: the save keeps the index.
enum class Outcome { WON, GAVE_UP, FIGHT_ON, BACK_DOWN };

/// A hit's damage is the base of the fight times a spread of ±SPREAD; CRIT_CHANCE of the hits are crits, CRIT times that.
inline constexpr float SPREAD = 0.15f;
inline constexpr float CRIT_CHANCE = 0.1f;
inline constexpr float CRIT = 2.5f;

/// Seconds the player has to beat the foe; then he swings and Papik is knocked down (as good as giving up).
inline constexpr float TIME_LIMIT = 60;

/// What a hit of base `damage` takes off on average, crits included.
[[nodiscard]] constexpr float meanHit(float damage) { return damage * (1.f + CRIT_CHANCE * (CRIT - 1.f)); }

/// What the foe is made of.
struct Foe {
    float hp = 1000;
    float regen = 15;   // hp a second, as long as it is not down
};

/// Seconds to beat `foe` clicking `cps` times a second with hits of base `damage`, on average; nothing if its healing
/// outruns the clicks (then only the button under it ends the fight).
[[nodiscard]] constexpr AOptional<float> timeToWin(Foe foe, float damage, float cps) {
    const float net = cps * meanHit(damage) - foe.regen;
    if (net <= 0) return std::nullopt;
    return foe.hp / net;
}

/// One hit as it landed.
struct Hit {
    float amount = 0;
    bool crit = false;
};

/// The fight as it goes: the bar, the clicks and the healing.
class Fight {
public:
    constexpr Fight(Foe foe, float damage) : mFoe(foe), mDamage(damage), mHp(foe.hp) {}

    /// A click. `spread` and `crit` are dice in [0, 1): the first picks the spread, the second whether it is a crit.
    constexpr Hit hit(float spread, float crit) {
        if (down()) return {};
        const bool isCrit = crit < CRIT_CHANCE;
        const float amount = mDamage * (1.f + SPREAD * (spread * 2.f - 1.f)) * (isCrit ? CRIT : 1.f);
        mHp = std::max(0.f, mHp - amount);
        ++mHits;
        return { .amount = amount, .crit = isCrit };
    }

    /// `seconds` go by: the foe heals, never past its full bar, never once it is down.
    constexpr void tick(float seconds) {
        if (down()) return;
        mHp = std::min(mFoe.hp, mHp + mFoe.regen * seconds);
    }

    /// The bar empties at once (aui-remote: `game.clicker { finish }`).
    constexpr void knockOut() { mHp = 0; }

    [[nodiscard]] constexpr bool down() const noexcept { return mHp <= 0; }
    [[nodiscard]] constexpr float hp() const noexcept { return mHp; }
    [[nodiscard]] constexpr float maxHp() const noexcept { return mFoe.hp; }
    [[nodiscard]] constexpr float regen() const noexcept { return mFoe.regen; }
    [[nodiscard]] constexpr unsigned hits() const noexcept { return mHits; }

private:
    Foe mFoe;
    float mDamage;
    float mHp;
    unsigned mHits = 0;
};

}   // namespace kn::clicks
