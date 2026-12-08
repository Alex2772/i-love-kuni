#pragma once

/// The clicker minigame on screen (kn::clicker): a full-window overlay over the manga page, like kn::ui::TicTacToeView.
/// The screen fades to black, the foe comes up over the background with his name written on him and his HP bar over the
/// top. Every click on the screen is a hit: the number it took flies up from the finger, an ink burst,
/// a thwack, the foe flinches and goes red for a blink (Clicker Heroes), and the hero in front (ClickerArgs::hero, from
/// behind) throws a punch at him: the left mouse button or a tap on the left half is his left fist, the right button or
/// the right half his right one (a mouse player clicking only the left button is told to use the right one too); the witness (ClickerArgs::witness) watches from behind the foe. Down, he sinks and fades; the game's white button in the middle (setGiveUpButton)
/// lets him win at any moment. A minute on the clock (ClickerArgs::timeLimit) under the bar, red and ticking in its last
/// ten seconds: not beaten by then, he swings at you (ClickerArgs::swing, frame by frame), a smash that shakes the screen
/// white, and black at once: GAVE_UP, as the button. Then the screen fades to black and `onDone(outcome)` is called; the
/// way back is `fadeFromBlack`.

#include <AUI/Font/AFontStyle.h>
#include <AUI/View/AViewContainerBase.h>

#include "kn/Clicker.h"
#include "kn/ImageCache.h"
#include "kn/Story.h"

#include <chrono>
#include <functional>
#include <random>
#include <AUI/Common/AVector.h>

namespace kn {
class Audio;
}

namespace kn::ui {

class ClickerView : public AViewContainerBase {
public:
    using Clock = std::chrono::steady_clock;

    ClickerView(ClickerArgs args, AStringView fontFile, _<Audio> audio, std::function<void(clicks::Outcome)> onDone);

    void render(ARenderContext ctx) override;
    void onPointerPressed(const APointerPressedEvent& event) override;
    /// The whole window is the fight: a click anywhere is a hit (a container without a background passes it on).
    bool consumesClick(const glm::ivec2&) override { return true; }

    /// The way out («…а, ну его»), the game's own button (ui::mangaButton, made by the window with its font): shown in the
    /// middle under him while the fight is on; its click is not a hit.
    void setGiveUpButton(_<AView> button);
    /// Which fist a click throws.
    enum class Hand { LEFT, RIGHT };

    /// aui-remote: a hit on the middle of him, as a click there with `hand`.
    void hitMiddle(Hand hand = Hand::LEFT);
    /// The give-up button pressed (it and aui-remote call it).
    void giveUp();
    /// aui-remote: ends at once with `outcome` (WON knocks him out first, then he sinks as usual).
    void finish(clicks::Outcome outcome);
    /// aui-remote: the clock runs out now: he swings.
    void timeOut();
    /// The two buttons of the sequel's end (ClickerSequel::fight, ::backDown), the game's own; shown at its end.
    void setSequelButtons(_<AView> fight, _<AView> backDown);
    /// The sequel's next line (a click anywhere does it; aui-remote calls it): once the line now has been up long enough.
    void advance();
    /// The sequel's end: fight the one who came (FIGHT_ON, black at once) or let him be (BACK_DOWN, the fade out).
    void answer(bool fight);
    /// The game menu (Esc) is over the fight: the animations wait.
    void setPaused(bool paused);

    [[nodiscard]] const clicks::Fight& fight() const noexcept { return mFight; }
    [[nodiscard]] const ClickerArgs& args() const noexcept { return mArgs; }
    /// The foe is down and the right fist never hit him (MachineAchievements::leftHandOnly).
    [[nodiscard]] bool beatenLeftHanded() const noexcept { return mFight.down() && !mRightHandUsed; }
    /// Seconds left on the clock of the fight.
    [[nodiscard]] float timeLeft() const;
    /// "intro", "fade_in", "bonus", "fight", "down", "swing", "smash", "blackout", "after", "hero_line", "fall", "talk", "choose",
    /// "fade_out" or "done".
    [[nodiscard]] AString phaseName() const;

private:
    enum class Phase {
        INTRO, FADE_IN,
        BONUS,   // ClickerArgs::hpBonuses grow into the bar, the clock waits
        FIGHT, DOWN, SWING, SMASH, BLACKOUT,
        AFTER, HERO_LINE, FALL, TALK, CHOOSE,   // the sequel (ClickerArgs::sequel), after DOWN
        FADE_OUT, DONE,
    };

    /// The number a hit took, flying up from where it landed.
    struct Popup {
        AString text;
        glm::vec2 at;
        bool crit = false;
        Clock::time_point since;
        float drift = 0;   // sideways, a fraction of the view's height over its flight
    };
    /// The ink burst of a hit.
    struct Burst {
        glm::vec2 at;
        bool crit = false;
        Clock::time_point since;
        size_t seed = 0;
    };

    /// Where he stands this frame, before the flinch.
    struct Geometry {
        glm::vec2 foePos, foeSize;
        glm::vec2 barPos, barSize;
        glm::vec2 heroPos, heroSize;
        glm::vec2 witnessPos, witnessSize;
    };

    ClickerArgs mArgs;
    _<Audio> mAudio;
    std::function<void(clicks::Outcome)> mOnDone;
    ImageCache mImages;
    AFontStyle mFont;
    AString mFontFile;   // of the game, for the intro card's AText (ass::Font wants it by url)
    std::mt19937 mRng { std::random_device {}() };

    clicks::Fight mFight;
    clicks::Outcome mOutcome = clicks::Outcome::WON;
    Phase mPhase = Phase::FADE_IN;
    Clock::time_point mPhaseStart = Clock::now();
    Clock::time_point mLastTick = Clock::now();
    AOptional<Clock::time_point> mLastHit;   // he flinches since
    Hand mLastHand = Hand::LEFT;             // of that hit: the hero's punch frame
    unsigned mLeftButtonHits = 0;            // mouse clicks of the left button, with no right one yet: the hint asks for it
    bool mRightHandUsed = false;             // a hit of the right fist in this fight: the hint is off, no left-hand-only win
    float mGhost = 0;                        // the light part of the bar that runs after the hp
    AVector<Popup> mPopups;
    AVector<Clock::time_point> mClicks;   // the hits of the last CPS_WINDOW
    AVector<Burst> mBursts;
    size_t mBurstSeed = 0;
    bool mDoneCalled = false;
    int mLastSecond = -1;   // of the clock, for its ticks
    AOptional<Clock::time_point> mPausedAt;

    // what the last frame drew where, for the clicks
    Geometry mGeometry;
    _<AView> mGiveUp;
    _<AView> mIntro;        // the card's two lines, AText so a long title wraps («ПОДНЯТЬ ЖОПУ С ДИВАНА»)
    float mIntroUnit = 0;   // the view's short side the card was styled for
    Clock::time_point mIntroAt = Clock::now();
    Clock::time_point mStance = Clock::now();   // his stance goes from foot to foot since   // the card comes up then: on the beat its music comes in on

    // the sequel
    size_t mLine = 0;                       // of ClickerSequel::lines, in TALK
    Clock::time_point mLandAt;              // the one who came lands then, on a bar of the music
    bool mLanded = false;
    bool mCut = false;                      // FIGHT_ON: black at once, no fade
    _<AView> mFightButton, mBackDownButton;

    [[nodiscard]] Geometry geometry(IRenderer& render);
    void setPhase(Phase p);
    [[nodiscard]] float phaseTime() const;
    /// Clicks a second, of the last two seconds.
    [[nodiscard]] float cps();
    [[nodiscard]] float dice();
    /// The fist of a press, counting the mouse player's left-button clicks for the hint.
    [[nodiscard]] Hand handOf(const APointerPressedEvent& event);
    void strike(glm::vec2 at, Hand hand);
    void tick();
    /// The swing frame shown now (SWING, SMASH), if any.
    [[nodiscard]] const ClickerSwing* swingFrame() const;
    void done();
    [[nodiscard]] bool inSequel() const noexcept { return mPhase >= Phase::AFTER && mPhase <= Phase::CHOOSE; }
    /// The music of the win: its end hit on the beat, the sequel's music coming in there with its stems off.
    void endMusic();
    /// The sequel's music: `layers` on its next beat.
    void layers(const AVector<StemLevel>& layers, std::chrono::milliseconds fade);
    void land();
    /// How much of the win's strength (ClickerArgs::reward) is shown: 0 before it, rising in DOWN, 1 after.
    [[nodiscard]] float rewardShown() const;

    void drawScene(IRenderer& render, const Geometry& g, bool live);
    void drawFoe(IRenderer& render, const Geometry& g);
    void drawHero(IRenderer& render, const Geometry& g);
    /// The one who came (ClickerSequel): falling, landing, standing.
    void drawSequelFoe(IRenderer& render, const Geometry& g);
    /// Where the one who came stands: as the foe did, by his own picture.
    [[nodiscard]] std::pair<glm::vec2, glm::vec2> sequelFoeBox(IRenderer& render);
    /// A speech bubble with `s` in it, its tail to `tip`, centred near `at` and kept inside the view.
    void speech(IRenderer& render, glm::vec2 at, glm::vec2 tip, AStringView s);
    void drawSequelText(IRenderer& render, const Geometry& g);
    void placeSequelButtons(ARenderContext ctx);
    void image(IRenderer& render, const Ref<Image>& image, glm::vec2 pos, glm::vec2 size);
    [[nodiscard]] glm::vec2 imageSize(IRenderer& render, const Ref<Image>& image, glm::vec2 fallback);
    void drawBar(IRenderer& render, const Geometry& g);
    void drawEffects(IRenderer& render);
    void drawHud(IRenderer& render);
    /// The give-up button where it is now, shown only while the fight is on; drawn over the scene.
    void placeGiveUp(ARenderContext ctx);
    void drawClock(IRenderer& render);
    /// The intro card (over and title, red in the middle) laid out for the view now and drawn; hidden with `shown` false.
    void placeIntro(ARenderContext ctx, bool shown);
    /// The fight has not ended yet (it may not have begun): the button, the clock and aui-remote can still end it.
    [[nodiscard]] bool open() const noexcept { return mPhase <= Phase::FIGHT; }
    /// The fade or the card is over: the bonuses first, if any, then the fight.
    void begin();
    /// The bar's hp and max as shown now: in BONUS the bonuses still growing into it.
    struct BarHp {
        float hp, max;
    };
    [[nodiscard]] BarHp barHp() const;
    /// The bonus lines under the clock (BONUS).
    void drawBonuses(IRenderer& render);
    void text(IRenderer& render, glm::vec2 pos, AStringView s, float size, AColor color, bool centred = false,
              AOptional<AColor> outline = std::nullopt);
};

}   // namespace kn::ui
