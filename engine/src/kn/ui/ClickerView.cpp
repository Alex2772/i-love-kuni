#include "ClickerView.h"

#include "kn/Audio.h"
#include "kn/Lang.h"
#include "kn/Resources.h"
#include "kn/Score.h"
#include "kn/layout/BubbleText.h"
#include "kn/layout/PageLayout.h"
#include "kn/ui/render/Draw.h"

#include <AUI/Render/RenderHints.h>
#include <AUI/Thread/AEventLoop.h>
#include <AUI/Thread/AThread.h>
#include <AUI/Util/Assert.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/AText.h>

#include <algorithm>
#include <functional>
#include <limits>
#include <array>
#include <cmath>
#include <numbers>

using namespace std::chrono_literals;

namespace kn::ui {
namespace {

constexpr auto FADE = 700ms;           // black in, black out: each half of a crossing
constexpr auto FLINCH = 140ms;         // he squashes and shakes after a hit
constexpr auto FLASH = 90ms;           // and goes red this long
constexpr auto POPUP = 850ms;          // a number flies up this long
constexpr auto BURST = 220ms;          // the ink burst of a hit
constexpr auto DOWN = 1400ms;          // he sinks and fades, «повержен»
constexpr auto PUNCH = 150ms;          // the hero's punch frame, and his body back in his stance
constexpr glm::vec2 HERO_LUNGE { 0.05f, 0.025f };   // how far his body goes forward and up into a punch, of his size
constexpr auto SMASH = 450ms;          // the blow lands: white, shake
constexpr auto BLACKOUT = 1200ms;      // and then nothing (the ringing in the ears)
constexpr int TICKING = 10;            // the clock goes red and ticks for its last seconds
constexpr auto HINT = 2500ms;          // «жми на него» under the bar, until the first hit or this long into the fight
constexpr unsigned ONE_BUTTON = 8;     // left mouse clicks with no right one, and the hint asks for the right one too
constexpr auto IDLE_STEP = 600ms;      // his stance: from one foot to the other this long (a beat of 100 bpm)
constexpr glm::vec2 IDLE_HOP { 0.014f, 0.01f };   // how far aside and up, of his size
constexpr auto FALL = 650ms;           // the one who came falls from the top this long, onto a bar of the music
constexpr auto CROUCH = 260ms;         // and stays down on his knees this long
constexpr auto SETTLE = 700ms;         // then stands, and says his first line after this
constexpr auto BONUS_LINE = 700ms;     // a bonus line comes up, then the bar grows by it
constexpr auto BONUS_GROW = 1300ms;
constexpr auto BONUS_READ = 1500ms;    // grown, its line read before the next one comes (one at a time: the author's)
constexpr auto BONUS_HOLD = 1800ms;    // the bar full, the lines still up: then the clock starts
constexpr auto BONUS_STEP = BONUS_LINE + BONUS_GROW + BONUS_READ;
constexpr auto PACE_HOLD = 800ms;      // the clicks on the other side of the pace this long, and the pace stems follow
constexpr float PACE_KEEP = 0.85f;     // once on pace, he stays on it down to this part of what the foe wants (no flicker)
constexpr auto PACE_UP = 300ms;        // the epic comes in on a beat, at once
constexpr auto PACE_DOWN = 1500ms;     // and goes slower
constexpr auto TAUNT = 2800ms;         // a taunt of the foe is up this long
constexpr float BALLOON_PAGE = 1.f;    // the arena's balloons are set as on a page this many short sides of the view wide
constexpr std::array HIT_SOUNDS = { "clicker_hit_1", "clicker_hit_2", "clicker_hit_3" };

const AColor BACKDROP { 0.13f, 0.12f, 0.14f };     // no picture yet
const AColor BAR_BACK { 0.08f, 0.07f, 0.08f, 0.85f };
const AColor HP_RED { 0.86f, 0.16f, 0.14f };
const AColor GHOST { 1.f, 0.86f, 0.55f };          // the part of the bar just taken: Clicker Heroes' light trail
const AColor CRIT_INK { 1.f, 0.62f, 0.1f };
const AColor INTRO_INK { 0.86f, 0.06f, 0.06f };   // the red of the fight's title card
const AColor CPS_INK { 1.f, 0.82f, 0.2f };
const AColor STRENGTH_INK { 0.55f, 0.95f, 0.45f };   // his strength in the corner, «+N силы» of a win
const AColor BONUS_INK { 1.f, 0.55f, 0.85f };        // a bonus to his health (ClickerArgs::hpBonuses) and its part of the bar
constexpr auto CPS_WINDOW = 2s;   // the clicks a second are counted over the last of these

float secs(std::chrono::steady_clock::duration d) { return std::chrono::duration<float>(d).count(); }
float since(ClickerView::Clock::time_point t) { return secs(ClickerView::Clock::now() - t); }
float ease(float t) { return 1.f - std::pow(1.f - glm::clamp(t, 0.f, 1.f), 3.f); }

}   // namespace

ClickerView::ClickerView(ClickerArgs args, AStringView fontFile, _<Audio> audio, Chrome chrome, std::function<void(clicks::Outcome)> onDone)
    : mArgs(std::move(args)), mFontFile(fontFile), mAudio(std::move(audio)), mChrome(std::move(chrome)), mOnDone(std::move(onDone)),
      mFight(mArgs.totalStats(), mArgs.damage) {
    mFont.font = layout::loadFont(fontFile);
    mFont.fontRendering = FontRendering::ANTIALIASING;
    mFont.align = ATextAlign::LEFT;
    mGhost = mFight.hp();
    mBubbleFonts = layout::BubbleFonts::load(1000.f);
    std::ranges::sort(mArgs.taunts, std::greater {}, &ClickerTaunt::at);   // in the order the clock comes to them
    mImages.onLoaded = [this] { redraw(); };
    std::set<AString> keys;
    for (const auto& image : { mArgs.background, mArgs.foe, mArgs.hero.image, mArgs.hero.hitLeft, mArgs.hero.hitRight, mArgs.witness.image }) {
        if (image) keys.insert(ImageCache::key(AString(image->id), Tone::NONE));
    }
    for (const auto& frame : mArgs.swing) {
        if (frame.image) keys.insert(ImageCache::key(AString(frame.image->id), Tone::NONE));
    }
    mImages.request(keys);
    // the way out («…а, ну его»): in the middle under him while the fight is on; its click is not a hit
    mGiveUp = mChrome.button(mArgs.giveUp, [this] { giveUp(); });
    mGiveUp->setVisibility(Visibility::GONE);
    addViewCustomLayout(mGiveUp);
    if (mArgs.intro) {
        // the card comes at once, on the music's first beat
        mPhase = Phase::INTRO;
        // after scored music it comes in on its beat (the boss after the boss): the card waits on black for it
        if (mAudio && !mArgs.music.empty()) {
            MusicCue how { .on = Quantize::BEAT, .layers = mArgs.musicLayers };
            for (const auto& stem : mArgs.paceStems) how.layers << StemLevel { .stem = stem, .level = 0 };   // nobody is on pace yet
            mIntroAt = mAudio->cue(mArgs.music, how);
        }
    }
}

AString ClickerView::phaseName() const {
    switch (mPhase) {
        case Phase::INTRO: return "intro";
        case Phase::FADE_IN: return "fade_in";
        case Phase::BONUS: return "bonus";
        case Phase::FIGHT: return "fight";
        case Phase::DOWN: return "down";
        case Phase::SWING: return "swing";
        case Phase::SMASH: return "smash";
        case Phase::BLACKOUT: return "blackout";
        case Phase::SEQUEL:
            if (mAnswer) return "choose";
            if (mLanding && mLanding->settled) return "fall";
            if (mSpeech && mSpeech->read) return "talk";
            return "sequel";
        case Phase::FADE_OUT: return "fade_out";
        case Phase::DONE: return "done";
    }
    return {};
}

void ClickerView::setPhase(Phase p) {
    mPhase = p;
    mPhaseStart = Clock::now();
    if (mGiveUp && p != Phase::FIGHT) mGiveUp->setVisibility(Visibility::GONE);   // the fight is over: no way out to press
    if (mIntro && p != Phase::INTRO) mIntro->setVisibility(Visibility::GONE);
    for (const auto& b : { mFightButton, mBackDownButton }) {
        if (b && p != Phase::SEQUEL) b->setVisibility(Visibility::GONE);
    }
    redraw();
}

float ClickerView::phaseTime() const { return since(mPhaseStart); }

float ClickerView::cps() {
    const auto now = mPausedAt ? *mPausedAt : Clock::now();
    std::erase_if(mClicks, [&](Clock::time_point t) { return now - t > CPS_WINDOW; });
    // over the whole window, or over the time the fight has been on if it is shorter
    const float window = std::min(secs(CPS_WINDOW), mPhase == Phase::FIGHT ? std::max(0.5f, phaseTime()) : secs(CPS_WINDOW));
    return float(mClicks.size()) / window;
}

float ClickerView::paceNeeded() const {
    const float left = timeLeft();
    if (left <= 0) return std::numeric_limits<float>::infinity();
    return mFight.hp() / (clicks::meanHit(mArgs.damage) * left);
}

AOptional<AString> ClickerView::taunt() const {
    if (!mSaid || mPhase != Phase::FIGHT) return std::nullopt;
    if ((mPausedAt ? *mPausedAt : Clock::now()) - mSaid->since >= TAUNT) return std::nullopt;
    return mSaid->text;
}

void ClickerView::pace() {
    if (mPhase != Phase::FIGHT || mPausedAt) return;
    const bool on = cps() >= paceNeeded() * (mOnPace ? PACE_KEEP : 1.f);
    if (on == mOnPace) {
        mPaceTurn.reset();
    } else if (!mPaceTurn) {
        mPaceTurn = Clock::now();
    } else if (Clock::now() - *mPaceTurn >= PACE_HOLD) {
        mOnPace = on;
        mPaceTurn.reset();
        if (mAudio && !mArgs.paceStems.empty()) {
            const auto beat = mAudio->nextBeat(Quantize::BEAT);
            for (const auto& stem : mArgs.paceStems) mAudio->layer(stem, on ? 1.f : 0.f, on ? PACE_UP : PACE_DOWN, beat);
        }
    }
    // the clock came to a taunt: the line of the pace he is at
    const float left = timeLeft();
    while (mTaunt < mArgs.taunts.size() && left <= mArgs.taunts[mTaunt].at) {
        const auto& t = mArgs.taunts[mTaunt++];
        mSaid = Said { .text = mOnPace ? t.winning : t.losing, .since = Clock::now() };
    }
}

float ClickerView::timeLeft() const {
    if (mPhase < Phase::FIGHT) return mArgs.timeLimit;
    if (mPhase != Phase::FIGHT) return 0;
    return std::max(0.f, mArgs.timeLimit - (mPausedAt ? secs(*mPausedAt - mPhaseStart) : phaseTime()));
}

const ClickerSwing* ClickerView::swingFrame() const {
    if (mArgs.swing.empty()) return nullptr;
    if (mPhase == Phase::SMASH) return &mArgs.swing.back();
    if (mPhase != Phase::SWING) return nullptr;
    auto t = std::chrono::duration_cast<std::chrono::milliseconds>((mPausedAt ? *mPausedAt : Clock::now()) - mPhaseStart);
    for (const auto& f : mArgs.swing) {
        if (t < f.hold) return &f;
        t -= f.hold;
    }
    return &mArgs.swing.back();
}

void ClickerView::done() {
    mPhase = Phase::DONE;
    if (std::exchange(mDoneCalled, true)) return;
    // not from inside our own render: the callback replaces this overlay
    getThread()->enqueue([done = mOnDone, outcome = mOutcome] { done(outcome); });
}

float ClickerView::dice() { return std::uniform_real_distribution<float>(0.f, 1.f)(mRng); }

void ClickerView::setPaused(bool paused) {
    if (paused) {
        if (!mPausedAt) mPausedAt = Clock::now();
        return;
    }
    if (!mPausedAt) return;
    // every clock of the fight moves on by the time the menu was open: the clocks of the fight stand still under it
    const auto away = Clock::now() - *std::exchange(mPausedAt, {});
    mPhaseStart += away;
    mLastTick += away;
    mIntroAt += away;
    mStance += away;
    if (mLanding) mLanding->at += away;
    if (mSpeech) mSpeech->since += away;
    if (mLastHit) *mLastHit += away;
    if (mPaceTurn) *mPaceTurn += away;
    if (mSaid) mSaid->since += away;
    if (mBalloon) mBalloon->since += away;
    for (auto& p : mPopups) p.since += away;
    for (auto& b : mBursts) b.since += away;
    redraw();
}

void ClickerView::strike(glm::vec2 at, Hand hand) {
    if (mPhase != Phase::FIGHT || mPausedAt) return;
    tick();
    const auto hit = mFight.hit(dice(), dice());
    mLastHit = Clock::now();
    mLastHand = hand;
    if (hand == Hand::RIGHT) mRightHandUsed = true;
    mClicks.push_back(*mLastHit);
    const AString number = "-" + AString::number(int(std::lround(hit.amount)));
    mPopups.push_back({ .text = hit.crit ? number + "!" : number, .at = at, .crit = hit.crit, .since = Clock::now(),
                        .drift = (dice() - 0.5f) * 0.06f });
    mBursts.push_back({ .at = at, .crit = hit.crit, .since = Clock::now(), .seed = ++mBurstSeed });
    if (mAudio) mAudio->sound(hit.crit ? "clicker_crit" : HIT_SOUNDS[size_t(dice() * float(std::size(HIT_SOUNDS))) % std::size(HIT_SOUNDS)]);
    if (mFight.down()) {
        if (mAudio) mAudio->sound("clicker_down");
        knockedDown();
    }
    redraw();
}

void ClickerView::knockedDown() {
    mOutcome = clicks::Outcome::WON;
    setPhase(Phase::DOWN);
    if (!mArgs.sequel) {
        endMusic({});
        return;
    }
    // the story's coroutine from here on, on the arena: it runs up to its first co_await right now
    mSequel = mArgs.sequel(*this);
    mSequel->onValue([this](clicks::Outcome outcome) { sequelEnded(outcome); });   // dropped with the view: never called then
    mSequel->onException([this](const AException& e) {
        ALogger::err("ClickerView") << "the sequel failed: " << e;
        sequelEnded(clicks::Outcome::BACK_DOWN);
    });
}

void ClickerView::sequelEnded(clicks::Outcome outcome) {
    mOutcome = outcome;
    mSpeech.reset();
    mAnswer.reset();
    if (outcome != clicks::Outcome::FIGHT_ON) {
        setPhase(Phase::FADE_OUT);
        return;
    }
    // black at once: the next fight's card comes on the beat
    mCut = true;
    setPhase(Phase::DONE);
    done();
}

void ClickerView::endMusic(AStringView next) {
    if (!mAudio || mArgs.music.empty() || std::exchange(mFightMusicEnded, true)) return;
    const auto grid = musicGrid(mArgs.music);
    if (!grid || !grid->end) return;   // a fight music with no end hit plays on, the story moves on from it
    // the end hit on the next bar; `next` comes in there, silent, its grid going from that beat on
    MusicCue how { .on = Quantize::BAR, .endHit = true };   // on a downbeat: the bar it was in played out
    if (const auto talk = musicGrid(next)) {
        for (const auto& stem : talk->stems) how.layers << StemLevel { .stem = stem, .level = 0 };
    }
    mAudio->cue(AString(next), how);
}

void ClickerView::music(AStringView id) {
    if (!mFightMusicEnded) {
        endMusic(id);
        return;
    }
    if (!mAudio) return;
    // later in the sequel: on the beat, its stems off as well
    MusicCue how { .on = Quantize::BEAT };
    if (const auto grid = musicGrid(id)) {
        for (const auto& stem : grid->stems) how.layers << StemLevel { .stem = stem, .level = 0 };
    }
    mAudio->cue(AString(id), how);
}

AFuture<> ClickerView::layers(const AVector<StemLevel>& levels, std::chrono::milliseconds fade) {
    if (!mAudio || levels.empty()) return AFuture<>::fromValue();
    const auto beat = mAudio->nextBeat(Quantize::BEAT);
    for (const auto& l : levels) mAudio->layer(l.stem, l.level, fade, beat);
    return AThread::asyncSleep(std::chrono::ceil<std::chrono::milliseconds>(std::max(Clock::duration::zero(), beat.heard - Clock::now())));
}

AFuture<> ClickerView::say(ClickerLine line) {
    AUI_ASSERT(!line.text.empty());
    line.text = mChrome.shown(line.text);
    return AFuture<>::create([&](AFuture<>::Resolver read) {
        mSpeech = Speech { .line = std::move(line), .since = Clock::now(), .read = std::move(read) };
        redraw();
    });
}

AFuture<> ClickerView::land(ClickerLanding who) {
    mSpeech.reset();   // the line before him is over
    std::set<AString> keys;
    for (const auto& image : { who.foe, who.landing }) {
        if (image) keys.insert(ImageCache::key(AString(image->id), Tone::NONE));
    }
    mImages.request(keys);
    // he lands on the next bar he can fall onto, his layers with him
    const auto beat = mAudio ? mAudio->nextBeat(Quantize::BAR, FALL) : Audio::Beat { .heard = Clock::now() + FALL };
    if (mAudio) {
        for (const auto& l : who.layers) mAudio->layer(l.stem, l.level, 30ms, beat);
    }
    return AFuture<>::create([&](AFuture<>::Resolver settled) {
        mLanding = Landing { .who = std::move(who), .at = beat.heard, .settled = std::move(settled) };
        redraw();
    });
}

AFuture<clicks::Outcome> ClickerView::choose(ClickerAnswers answers) {
    for (const auto& b : { mFightButton, mBackDownButton }) {
        if (b) removeView(b);
    }
    mFightButton = mChrome.button(mChrome.shown(answers.fight), [this] { answer(true); });
    mBackDownButton = mChrome.button(mChrome.shown(answers.backDown), [this] { answer(false); });
    for (const auto& b : { mFightButton, mBackDownButton }) {
        b->setVisibility(Visibility::GONE);
        addViewCustomLayout(b);
    }
    return AFuture<clicks::Outcome>::create([&](AFuture<clicks::Outcome>::Resolver answer) {
        mAnswer = std::move(answer);
        redraw();
    });
}

void ClickerView::advance() {
    if (mPausedAt || !mSpeech || !mSpeech->read || Clock::now() - mSpeech->since < mSpeech->line.read) return;
    // the line stays up until the next one, the landing or the end
    std::exchange(mSpeech->read, {})->supplyValue();
}

void ClickerView::answer(bool fight) {
    if (!mAnswer || mPausedAt) return;
    std::exchange(mAnswer, {})->supplyValue(fight ? clicks::Outcome::FIGHT_ON : clicks::Outcome::BACK_DOWN);
}

void ClickerView::tickLanding() {
    if (!mLanding) return;
    const auto now = Clock::now();
    if (!mLanding->landed && now >= mLanding->at) {
        mLanding->landed = true;
        if (mAudio) mAudio->sound("clicker_smash");
    }
    if (mLanding->settled && mLanding->landed && now - mLanding->at >= CROUCH + SETTLE) std::exchange(mLanding->settled, {})->supplyValue();
}

void ClickerView::placeGiveUp(ARenderContext ctx) {
    if (!mGiveUp) return;
    const bool shown = mPhase == Phase::FIGHT && !mPausedAt;
    mGiveUp->setVisibility(shown ? Visibility::VISIBLE : Visibility::GONE);
    if (!shown) return;
    // in the middle, over his shins: in sight, out of the way of his chest the clicks go to
    const glm::vec2 view = getSize();
    mGiveUp->pack();   // as small as its text lets
    const glm::vec2 size = mGiveUp->getSize();
    mGiveUp->setPosition({ int((view.x - size.x) * 0.5f), int(view.y * 0.9f - size.y * 0.5f) });
    renderChildren(ctx);
}

void ClickerView::hitMiddle(Hand hand) { strike(mGeometry.foePos + mGeometry.foeSize * glm::vec2(0.5f, 0.45f), hand); }

void ClickerView::giveUp() {
    if (!open()) return;
    mOutcome = clicks::Outcome::GAVE_UP;
    setPhase(Phase::FADE_OUT);
}

void ClickerView::finish(clicks::Outcome outcome) {
    if (outcome == clicks::Outcome::GAVE_UP) {
        giveUp();
        return;
    }
    if (!open()) return;
    mFight.knockOut();
    knockedDown();
}

void ClickerView::timeOut() {
    if (!open()) return;
    mOutcome = clicks::Outcome::GAVE_UP;   // knocked down = as good as giving up (author 2026-11-24)
    mLastHit.reset();
    if (mAudio) mAudio->sound("clicker_whoosh");
    setPhase(mArgs.swing.empty() ? Phase::SMASH : Phase::SWING);
    if (mArgs.swing.empty() && mAudio) mAudio->sound("clicker_smash");
}

void ClickerView::onPointerPressed(const APointerPressedEvent& event) {
    AViewContainerBase::onPointerPressed(event);   // the button gets its own press
    const auto on = [&](const _<AView>& v) {
        return v && v->getVisibility() == Visibility::VISIBLE && glm::all(glm::greaterThanEqual(event.position, glm::vec2(v->getPosition()))) &&
               glm::all(glm::lessThan(event.position, glm::vec2(v->getPosition() + v->getSize())));
    };
    if (on(mGiveUp) || on(mFightButton) || on(mBackDownButton)) return;
    if (inSequel()) {
        advance();
        return;
    }
    strike(event.position, handOf(event));
}

ClickerView::Hand ClickerView::handOf(const APointerPressedEvent& event) {
    // a finger: the half of the window it tapped (four fingers on a phone, two per fist)
    if (event.pointerIndex.isFinger()) return event.position.x < float(getSize().x) * 0.5f ? Hand::LEFT : Hand::RIGHT;
    // a mouse: its button. Both are clicked hard (the author's ~13 a second, story/tests/mechanics/ClickerTest.cpp), and the one
    // who clicks only the left one is told about the right
    if (event.asButton == AInput::RBUTTON) return Hand::RIGHT;
    if (mPhase == Phase::FIGHT && !mPausedAt) ++mLeftButtonHits;
    return Hand::LEFT;
}

void ClickerView::tick() {
    const auto now = Clock::now();
    const float dt = std::min(0.25f, secs(now - std::exchange(mLastTick, now)));   // a long frame (a drag of the window) moves the trail no more than that
    // the light trail runs after the bar a beat late, then catches up fast
    if (mFight.hp() > mGhost) mGhost = mFight.hp();
    else if (!mLastHit || since(*mLastHit) > 0.25f) mGhost += (mFight.hp() - mGhost) * std::min(1.f, dt * 6.f);
}

glm::vec2 ClickerView::imageSize(IRenderer& render, const Ref<Image>& image, glm::vec2 fallback) {
    if (!image) return fallback;
    const auto* e = mImages.get(ImageCache::key(AString(image->id), Tone::NONE), render);
    return e ? glm::vec2(e->size) : fallback;
}

void ClickerView::image(IRenderer& render, const Ref<Image>& image, glm::vec2 pos, glm::vec2 size) {
    if (!image) return;
    const auto* e = mImages.get(ImageCache::key(AString(image->id), Tone::NONE), render);
    if (!e || !e->texture) return;
    render.rectangle(ATexturedBrush { .texture = e->texture, .imageRendering = ImageRendering::SMOOTH }, pos, size);
}

ClickerView::Geometry ClickerView::geometry(IRenderer& render) {
    Geometry g;
    const glm::vec2 view = getSize();
    // he stands in the middle, as tall as the window lets: his feet near the bottom, his head under the bar
    const glm::vec2 image = imageSize(render, mArgs.foe, { 2.f, 3.f });
    // (no wider than two thirds of a tall window: the witness behind him on the right must still be seen)
    const float h = std::min(view.y * 0.76f, view.x * (mArgs.witness.image ? 0.66f : 0.9f) * image.y / image.x);
    g.foeSize = { h * image.x / image.y, h };
    g.foePos = { (view.x - g.foeSize.x) * 0.5f, view.y * 0.965f - h };
    g.barSize = { std::min(view.x * 0.7f, 760.f), std::max(14.f, view.y * 0.034f) };
    g.barPos = { (view.x - g.barSize.x) * 0.5f, view.y * 0.075f };

    // the hero in front, close to the camera, from behind: the bottom left corner, his canvas cut by the window's bottom
    const glm::vec2 hero = imageSize(render, mArgs.hero.image, { 3.f, 4.f });
    const float heroH = std::min(view.y * 0.7f, view.x * 0.52f * hero.y / hero.x);
    g.heroSize = { heroH * hero.x / hero.y, heroH };
    // sunk below the window's edge by more than his punch lifts him (HERO_LUNGE, with easeOutBack's overshoot), so the cut
    // bottom of his canvas never shows
    g.heroPos = { -g.heroSize.x * 0.14f, view.y - heroH * (1.f - HERO_LUNGE.y * 1.4f) };

    // the witness further back, on the floor behind him to the right, inside the window whatever its shape
    const glm::vec2 witness = imageSize(render, mArgs.witness.image, { 2.f, 5.f });
    const float witnessH = h * 0.5f;
    g.witnessSize = { witnessH * witness.x / witness.y, witnessH };
    const float feet = g.foePos.y + h * 0.86f;
    const float x = std::min(view.x * 0.5f + g.foeSize.x * 0.42f, view.x * 0.97f - g.witnessSize.x);
    g.witnessPos = { x, feet - witnessH };
    return g;
}

void ClickerView::text(IRenderer& render, glm::vec2 pos, AStringView s, float size, AColor color, bool centred,
                       AOptional<AColor> outline) {
    mFont.size = unsigned(std::max(9.f, size));
    const float w = draw::textWidth(mFont, s);
    const glm::vec2 at { centred ? pos.x - w * 0.5f : pos.x, pos.y + float(mFont.getAscenderHeight()) };
    RenderHints::PushColor c(render);
    const AColor base = render.getColor();   // setColor multiplies: the rim and the letters each set from the base
    if (outline) {
        // the meme caption's thick rim: the text drawn around itself
        const float r = std::max(1.5f, size * 0.07f);
        render.setColorForced(base * *outline);
        for (int k = 0; k < 12; ++k) {
            const float a = float(k) / 12.f * 2.f * std::numbers::pi_v<float>;
            render.string(at + glm::vec2(std::cos(a), std::sin(a)) * r, AString(s), mFont);
        }
    }
    render.setColorForced(base * color);
    render.string(at, AString(s), mFont);
}

void ClickerView::drawFoe(IRenderer& render, const Geometry& g) {
    glm::vec2 pos = g.foePos, size = g.foeSize;
    float alpha = 1.f;
    if (mLastHit) {
        // the flinch: squashed into the floor and shaken, back to his stance in FLINCH
        const float k = 1.f - glm::clamp(since(*mLastHit) / secs(FLINCH), 0.f, 1.f);
        const glm::vec2 squash { 1.f + 0.045f * k, 1.f - 0.04f * k };
        const glm::vec2 foot = pos + size * glm::vec2(0.5f, 1.f);
        size *= squash;
        pos = foot - size * glm::vec2(0.5f, 1.f);
        pos.x += (dice() - 0.5f) * size.x * 0.03f * k;
    }
    if (mPhase == Phase::DOWN || (mPhase == Phase::FADE_OUT && mOutcome == clicks::Outcome::WON) || mPhase == Phase::DONE) {
        // down: he sinks and is gone
        const float t = mPhase == Phase::DOWN ? ease(phaseTime() / secs(DOWN)) : 1.f;
        pos.y += size.y * 0.12f * t;
        alpha = 1.f - t;
    }
    if (alpha <= 0) return;
    const bool flash = mLastHit && since(*mLastHit) < secs(FLASH) && mPhase == Phase::FIGHT;
    // a faint pink for a blink: a strong one at 5+ clicks a second strobes white-red and hurts the eyes (author 2026-11-24)
    const AColor tint = flash ? AColor(1.f, 0.88f, 0.88f, alpha) : AColor(1.f, 1.f, 1.f, alpha);
    RenderHints::PushColor c(render);
    render.setColor(tint);
    const auto* frame = swingFrame();
    const auto& image = frame ? frame->image : mArgs.foe;
    float nameY = 0.34f;
    if (frame) {
        // his swing, frame by frame, standing where he stood; the blow grows at you as it lands
        float scale = frame->scale;
        if (mPhase == Phase::SMASH) scale *= 1.f + 0.35f * ease(phaseTime() / secs(SMASH) * 3.f);
        const glm::vec2 foot = pos + size * glm::vec2(0.5f, 1.f);
        if (const auto* fe = mImages.get(ImageCache::key(AString(image->id), Tone::NONE), render)) {
            size = glm::vec2(size.y * scale * float(fe->size.x) / float(fe->size.y), size.y * scale);
        } else {
            size *= scale;
        }
        pos = foot - size * glm::vec2(0.5f, mPhase == Phase::SMASH ? 0.85f : 1.f);
        nameY = frame->nameY;
    }
    const auto* e = image ? mImages.get(ImageCache::key(AString(image->id), Tone::NONE), render) : nullptr;
    if (e && e->texture) {
        render.rectangle(ATexturedBrush { .texture = e->texture, .imageRendering = ImageRendering::SMOOTH }, pos, size);
    } else {
        render.rectangle(ASolidBrush { AColor(0.92f, 0.92f, 0.92f) }, pos + size * glm::vec2(0.2f, 0.05f), size * glm::vec2(0.6f, 0.95f));
    }
    // his name right on his chest, black with a white rim, as the meme labels its brutes
    text(render, pos + size * glm::vec2(0.5f, nameY), mArgs.name, size.y * 0.1f, AColor(0.05f, 0.05f, 0.05f, alpha), true,
         AColor(1.f, 1.f, 1.f, alpha));
}

void ClickerView::drawHero(IRenderer& render, const Geometry& g) {
    // a click is his punch: the punch frame for a blink, his body thrown into it, back to his stance in PUNCH
    const auto& punch = mLastHand == Hand::LEFT ? mArgs.hero.hitLeft : mArgs.hero.hitRight;
    const bool punching = mLastHit && since(*mLastHit) < secs(PUNCH) && punch;
    glm::vec2 pos = g.heroPos;
    float lunge = 0;
    if (mLastHit) {
        // forward and up, at him: both fists go at him
        lunge = 1.f - glm::clamp(since(*mLastHit) / secs(PUNCH), 0.f, 1.f);
        pos += glm::vec2(HERO_LUNGE.x, -HERO_LUNGE.y) * g.heroSize * draw::easeOutBack(lunge);
    }
    if (!mPausedAt && mPhase != Phase::BLACKOUT) {
        // his stance: from the left foot to the right one and back, light, a little up between them (a boxer's bounce);
        // gone into a punch
        const float a = since(mStance) / secs(IDLE_STEP) * std::numbers::pi_v<float>;
        const float side = std::sin(a);
        pos += glm::vec2(side * IDLE_HOP.x, -(1.f - side * side) * IDLE_HOP.y) * g.heroSize * (1.f - lunge);
    }
    image(render, punching ? punch : mArgs.hero.image, pos, g.heroSize);
}

namespace {
/// BONUS: the last of `n` bonuses grown and read, then the hold.
float bonusesTime(size_t n) { return float(n - 1) * secs(BONUS_STEP) + secs(BONUS_LINE + BONUS_GROW + BONUS_HOLD); }
}   // namespace

void ClickerView::begin() { setPhase(mArgs.hpBonuses.empty() ? Phase::FIGHT : Phase::BONUS); }

ClickerView::BarHp ClickerView::barHp() const {
    if (mPhase > Phase::BONUS) return { mFight.hp(), mFight.maxHp() };
    // the base first; in BONUS the bonuses one by one, each grows in after its line came up
    float hp = mArgs.stats.hp;
    if (mPhase == Phase::BONUS) {
        for (size_t k = 0; k < mArgs.hpBonuses.size(); ++k) {
            const float from = float(k) * secs(BONUS_STEP) + secs(BONUS_LINE);
            hp += mArgs.hpBonuses[k].hp * ease((phaseTime() - from) / secs(BONUS_GROW));
        }
    }
    hp = std::round(hp);   // whole: the two numbers over the bar agree
    return { hp, hp };
}

void ClickerView::drawBar(IRenderer& render, const Geometry& g) {
    const float border = std::max(2.f, g.barSize.y * 0.12f);
    const auto [hp, max] = barHp();
    // growing by a bonus, the bar grows to the right: its full width is the fight's whole health
    const float full = mFight.maxHp();
    const float width = g.barSize.x * glm::clamp(max / full, 0.f, 1.f);
    render.rectangle(ASolidBrush { BAR_BACK }, g.barPos - border, glm::vec2(width, g.barSize.y) + border * 2.f);
    const glm::vec2 inner { width, g.barSize.y };
    if (mPhase == Phase::BONUS) {
        // the base red, the bonus in its own colour after it
        const float base = g.barSize.x * glm::clamp(mArgs.stats.hp / full, 0.f, 1.f);
        render.rectangle(ASolidBrush { HP_RED }, g.barPos, { base, inner.y });
        render.rectangle(ASolidBrush { BONUS_INK }, g.barPos + glm::vec2(base, 0), { std::max(0.f, width - base), inner.y });
        render.rectangle(ASolidBrush { AColor(1.f, 1.f, 1.f, 0.14f) }, g.barPos, { width, inner.y * 0.33f });
    } else {
        render.rectangle(ASolidBrush { GHOST }, g.barPos, { inner.x * glm::clamp(mGhost / max, 0.f, 1.f), inner.y });
        render.rectangle(ASolidBrush { HP_RED }, g.barPos, { inner.x * glm::clamp(hp / max, 0.f, 1.f), inner.y });
        // the shine on its top third
        render.rectangle(ASolidBrush { AColor(1.f, 1.f, 1.f, 0.14f) }, g.barPos, { inner.x * glm::clamp(hp / max, 0.f, 1.f), inner.y * 0.33f });
    }
    const float size = inner.y * 0.78f;
    text(render, g.barPos + glm::vec2(g.barSize.x * 0.5f, (inner.y - size) * 0.35f - inner.y * 0.08f),
         "{} / {}"_format(int(std::ceil(hp)), int(std::lround(max))), size, AColor::WHITE, true, AColor(0, 0, 0, 0.8f));
    // over it: who he is
    const float label = inner.y * 1.05f;
    text(render, g.barPos + glm::vec2(0, -label * 1.45f), mArgs.name, label, AColor::WHITE, false, AColor(0, 0, 0, 0.85f));
}

void ClickerView::drawBonuses(IRenderer& render) {
    // under the clock, where the hint comes later: what the bonus is made of, said plainly, then the bar grows by it
    const float u = std::min(getSize().x, getSize().y);
    const float size = u * 0.036f;
    glm::vec2 at = mGeometry.barPos + glm::vec2(mGeometry.barSize.x * 0.5f, mGeometry.barSize.y * 3.9f);
    // each line pops up in its own step, the title with the first
    const auto line = [&](AStringView s, size_t k) {
        const float t = glm::clamp((phaseTime() - float(k) * secs(BONUS_STEP)) / secs(BONUS_LINE), 0.f, 1.f);
        if (t <= 0) return;
        AColor ink = BONUS_INK;
        ink.a = t;
        text(render, at, s, size * draw::easeOutBack(t), ink, true, AColor(0, 0, 0, 0.9f * t));
    };
    // two lines at least, so a phone held upright fits them: what it is, then what it is made of
    line("{}:"_format(tr("бонус к здоровью босса")), 0);
    for (size_t k = 0; k < mArgs.hpBonuses.size(); ++k) {
        const auto& b = mArgs.hpBonuses[k];
        at.y += size * 1.35f;
        const AString what = b.max > 0 ? "{} ({}/{})"_format(b.label, b.current, b.max) : b.label;   // a deed has no scale
        line("{}: +{} {}"_format(what, int(std::lround(b.hp)), tr("ХП")), k);
    }
}

void ClickerView::drawEffects(IRenderer& render) {
    const float vh = getSize().y;
    std::erase_if(mBursts, [](const Burst& b) { return since(b.since) >= secs(BURST); });
    for (const auto& b : mBursts) {
        // a comic impact star: spikes thrown out from the hit, thinning as they fly
        const float t = since(b.since) / secs(BURST);
        const float reach = vh * (b.crit ? 0.11f : 0.07f) * ease(t);
        const AColor ink = b.crit ? AColor(CRIT_INK.r, CRIT_INK.g, CRIT_INK.b, 1.f - t) : AColor(0.05f, 0.05f, 0.05f, 1.f - t);
        constexpr int SPIKES = 9;
        for (int k = 0; k < SPIKES; ++k) {
            const float a = (float(k) + draw::rnd(b.seed, size_t(k)) * 0.6f) / SPIKES * 2.f * std::numbers::pi_v<float>;
            const glm::vec2 dir { std::cos(a), std::sin(a) }, side { -dir.y, dir.x };
            const float len = reach * (0.6f + 0.4f * draw::rnd(b.seed, size_t(k) + 31));
            const glm::vec2 base = b.at + dir * len * 0.35f;
            const float w = vh * 0.006f * (1.f - t) * (b.crit ? 1.6f : 1.f);
            draw::fillTriangle(render, ASolidBrush { ink }, base + side * w, base - side * w, b.at + dir * len);
        }
    }
    std::erase_if(mPopups, [](const Popup& p) { return since(p.since) >= secs(POPUP); });
    for (const auto& p : mPopups) {
        const float t = since(p.since) / secs(POPUP);
        const float rise = vh * 0.1f * ease(t);
        const float alpha = t < 0.6f ? 1.f : 1.f - (t - 0.6f) / 0.4f;
        const float pop = t < 0.18f ? draw::easeOutBack(t / 0.18f) : 1.f;   // it jumps out of the hit, then floats
        const float size = vh * (p.crit ? 0.085f : 0.058f) * std::max(0.3f, pop);
        const AColor ink = p.crit ? AColor(CRIT_INK.r, CRIT_INK.g, CRIT_INK.b, alpha) : AColor(1.f, 1.f, 1.f, alpha);
        text(render, p.at + glm::vec2(p.drift * vh * t, -rise - size * 0.9f), p.text, size, ink, true, AColor(0, 0, 0, alpha * 0.9f));
    }
}

void ClickerView::drawHud(IRenderer& render) {
    const glm::vec2 view = getSize();
    const float u = std::min(view.x, view.y);
    // how fast he clicks, in the corner: what the player can change
    const float size = u * 0.042f;
    text(render, { u * 0.04f, view.y - u * 0.05f - size }, "CPS: {:.1f}"_format(cps()), size, CPS_INK, false,
         AColor(0, 0, 0, 0.85f));
    // and his strength over it, the base of a hit (what the wins give, story::Strength)
    text(render, { u * 0.04f, view.y - u * 0.05f - size * 2.25f }, "{}: {}"_format(tr("силы"), int(std::lround(mArgs.damage + rewardShown() * mArgs.reward))),
         size, STRENGTH_INK, false, AColor(0, 0, 0, 0.85f));
    if (inSequel()) return;

    if (mPhase == Phase::FADE_IN || mPhase == Phase::BONUS || mPhase == Phase::FIGHT) drawClock(render);
    if (mPhase == Phase::BONUS) drawBonuses(render);
    if (mPhase != Phase::FIGHT) return;
    if ((mFight.hits() == 0 && phaseTime() < secs(HINT) * 4.f) || phaseTime() < secs(HINT)) {
        // what to do, once: under the clock, blinking softly
        const float a = 0.65f + 0.35f * std::sin(phaseTime() * 5.f);
        text(render, mGeometry.barPos + glm::vec2(mGeometry.barSize.x * 0.5f, mGeometry.barSize.y * 3.9f), tr("жми на него!"),
             u * 0.04f, AColor(1.f, 1.f, 1.f, a), true, AColor(0, 0, 0, 0.85f * a));
        return;
    }
    if (mLeftButtonHits >= ONE_BUTTON && !mRightHandUsed) {
        // a mouse player on the left button alone: the right one is the other fist, until he clicks it
        const float a = 0.65f + 0.35f * std::sin(phaseTime() * 5.f);
        AColor ink = CPS_INK;
        ink.a = a;
        text(render, mGeometry.barPos + glm::vec2(mGeometry.barSize.x * 0.5f, mGeometry.barSize.y * 3.9f),
             tr("Используй правую кнопку тоже!"), u * 0.04f, ink, true, AColor(0, 0, 0, 0.85f * a));
    }
}

void ClickerView::drawClock(IRenderer& render) {
    // under the bar: how long he has, «0:42»; red, ticking and throbbing for its last seconds
    const float left = timeLeft();
    const int whole = int(std::ceil(left));
    const bool late = whole <= TICKING && mPhase == Phase::FIGHT;
    if (late && whole != mLastSecond && whole > 0 && !mPausedAt && mAudio) mAudio->sound(whole % 2 ? "clock_tick_1" : "clock_tick_2");   // tick, tock
    mLastSecond = whole;
    const float u = std::min(getSize().x, getSize().y);
    const float beat = late ? 1.f + 0.18f * std::pow(1.f - (float(whole) - left), 4.f) : 1.f;   // a jump on each second
    text(render, mGeometry.barPos + glm::vec2(mGeometry.barSize.x * 0.5f, mGeometry.barSize.y * 1.5f),
         "{}:{:02}"_format(whole / 60, whole % 60), u * 0.055f * beat, late ? HP_RED : AColor::WHITE, true,
         AColor(0, 0, 0, 0.9f));
}

void ClickerView::placeIntro(ARenderContext ctx, bool shown) {
    if (mIntro) mIntro->setVisibility(shown ? Visibility::VISIBLE : Visibility::GONE);
    if (!shown) return;
    const glm::vec2 view = getSize();
    const float u = std::min(view.x, view.y);
    if (!mIntro || u != mIntroUnit) {
        // styled once per window size (a second AUI_OVERRIDE_STYLE would wipe the first): the sizes are of the view
        mIntroUnit = u;
        using namespace declarative;
        using namespace ass;
        const auto line = [&](AString text, float size, float below) {
            return AText::fromString(std::move(text)) AUI_OVERRIDE_STYLE {
                Font { res::url("fonts/" + mFontFile) }, FontSize { AMetric(size, AMetric::T_PX) }, TextColor { INTRO_INK },
                ATextAlign::CENTER, Expanding { 1, 0 }, Margin { 0, 0, AMetric(below, AMetric::T_PX), 0 } };
        };
        // the longest word must fit the width (a word is never broken: «НЕЛОВКОСТЬ» used to run off the screen);
        // measured with the game's own font at 100 px and scaled, so the title stays as big as it can be
        const auto fitted = [&](const AString& text, float size) {
            constexpr unsigned REFERENCE = 100;
            AFontStyle fs = mFont;
            fs.size = REFERENCE;
            float widest = 1.f;
            AString word;
            const auto flush = [&] {
                if (!word.empty()) widest = std::max(widest, draw::textWidth(fs, word));
                word.clear();
            };
            for (const auto c : text) {
                if (c == U' ') flush(); else word += c;
            }
            flush();
            return std::min(size, view.x * 0.88f * float(REFERENCE) / widest);
        };
        if (mIntro) removeView(mIntro);
        mIntro = Vertical {
            SpacerExpanding {},
            line(mArgs.intro->over, fitted(mArgs.intro->over, u * 0.06f), u * 0.015f),
            line(mArgs.intro->title, fitted(mArgs.intro->title, u * 0.17f), 0),
            SpacerExpanding {},
        } AUI_OVERRIDE_STYLE { Padding { 0, AMetric(view.x * 0.05f, AMetric::T_PX) } };
        addViewCustomLayout(mIntro);
    }
    mIntro->layout({ 0, 0 }, glm::ivec2(view));   // the whole view, its two lines laid out in the middle
    renderChildren(ctx);
}

void ClickerView::drawScene(IRenderer& render, const Geometry& g, bool live) {
    const glm::vec2 view = getSize();
    render.rectangle(ASolidBrush { BACKDROP }, { 0, 0 }, view);
    if (mArgs.background) {
        if (const auto* e = mImages.get(ImageCache::key(AString(mArgs.background->id), Tone::NONE), render); e && e->texture) {
            const auto fit = layout::coverFit({ 0, 0 }, view, glm::vec2(e->size), { 0.5f, 0.5f }, 1.f);
            render.rectangle(ATexturedBrush { .texture = e->texture, .imageRendering = ImageRendering::SMOOTH }, fit.pos, fit.size);
        }
    }
    image(render, mArgs.witness.image, g.witnessPos, g.witnessSize);
    // the hall goes a step darker behind him (she is in it), so the white brute stands out
    render.rectangle(ASolidBrush { AColor(0, 0, 0, 0.32f) }, { 0, 0 }, view);
    const bool sequel = inSequel() || (mArgs.sequel && mOutcome != clicks::Outcome::GAVE_UP && mPhase >= Phase::FADE_OUT);
    if (sequel) drawSequelFoe(render, g);
    else drawFoe(render, g);
    drawHero(render, g);
    if (!sequel) drawBar(render, g);
    if (live) drawEffects(render);
    drawHud(render);
    if (sequel) drawSequelText(render, g);
    else drawTaunt(render, g);
    if (mPhase == Phase::DOWN) {
        const float t = phaseTime() / secs(DOWN);
        const float pop = draw::easeOutBack(std::min(1.f, t * 3.f));
        const float u = std::min(view.x, view.y);
        text(render, view * glm::vec2(0.5f, 0.42f), mArgs.beaten, u * 0.09f * pop, CRIT_INK, true, AColor(0, 0, 0, 0.9f));
        if (mArgs.reward > 0) {
            // what the win gave him, rising from under the word a moment later
            const float r = rewardShown();
            const AColor ink(STRENGTH_INK.r, STRENGTH_INK.g, STRENGTH_INK.b, r);
            text(render, view * glm::vec2(0.5f, 0.56f) - glm::vec2(0, u * 0.04f * ease(r)),
                 "+{} {}"_format(int(std::lround(mArgs.reward)), tr("силы")), u * 0.065f * draw::easeOutBack(r), ink, true,
                 AColor(0, 0, 0, 0.9f * r));
        }
    }
}

float ClickerView::rewardShown() const {
    if (mOutcome == clicks::Outcome::GAVE_UP || mPhase < Phase::DOWN) return 0;
    if (mPhase != Phase::DOWN) return 1;
    // rising from under «повержено» a moment after it, the corner counting up with it
    return glm::clamp((phaseTime() / secs(DOWN) - 0.2f) * 2.5f, 0.f, 1.f);
}

std::pair<glm::vec2, glm::vec2> ClickerView::sequelFoeBox(IRenderer& render) {
    const glm::vec2 view = getSize();
    const glm::vec2 image = imageSize(render, mLanding ? mLanding->who.foe : Ref<Image> {}, { 2.f, 3.f });
    const float h = std::min(view.y * 0.8f, view.x * 0.9f * image.y / image.x);
    const glm::vec2 size { h * image.x / image.y, h };
    return { { (view.x - size.x) * 0.5f, view.y * 0.965f - h }, size };
}

void ClickerView::drawSequelFoe(IRenderer& render, const Geometry& g) {
    if (!mLanding) return;   // the arena is empty
    const auto [stand, size] = sequelFoeBox(render);
    const auto now = mPausedAt ? *mPausedAt : Clock::now();
    const float toLand = secs(mLanding->at - now);
    if (toLand > secs(FALL)) return;   // not yet: he lands on the bar
    const bool air = toLand > 0;
    const bool crouch = !air && -toLand < secs(CROUCH);
    const auto& who = mLanding->who;
    const auto& picture = (air || crouch) && who.landing ? who.landing : who.foe;
    const glm::vec2 pictureSize = [&] {
        const glm::vec2 p = imageSize(render, picture, size);
        return glm::vec2(size.y * p.x / p.y, size.y);
    }();
    glm::vec2 pos { (getSize().x - pictureSize.x) * 0.5f, stand.y };
    if (air) {
        // he falls as things fall: slow at the top, fastest as he hits the floor
        const float t = 1.f - toLand / secs(FALL);
        pos.y = glm::mix(-pictureSize.y * 1.05f, stand.y, t * t);
    }
    if (crouch) {
        // squashed into the floor by the landing, then up
        const float k = 1.f + toLand / secs(CROUCH);
        const glm::vec2 squash { 1.f + 0.05f * k, 1.f - 0.06f * k };
        const glm::vec2 foot = pos + pictureSize * glm::vec2(0.5f, 1.f);
        const glm::vec2 s = pictureSize * squash;
        image(render, picture, foot - s * glm::vec2(0.5f, 1.f), s);
        return;
    }
    // no name on him yet: the card of the fight with him says it (the boss's teaser)
    image(render, picture, pos, pictureSize);
}

void ClickerView::speech(IRenderer& render, glm::vec2 at, glm::vec2 tip, AStringView s) {
    const glm::vec2 view = getSize();
    const float u = std::min(view.x, view.y);
    if (!mBalloon || mBalloon->text != s || mBalloon->unit != u) {
        // set as a page sets its boxes: the same fonts, the narrow column, the line breaks (kn::layout::measureBubble)
        const kn::Bubble bubble { .text = AString(s) };
        mBubbleFonts.scale(u * BALLOON_PAGE);
        const auto set = layout::measureBubble(bubble, mBubbleFonts, u, u * BALLOON_PAGE);
        Balloon b {
            .text = bubble.text,
            .unit = u,
            .size = set.size,
            .widths = set.widths,
            .lineHeight = set.lineHeight,
            .since = mBalloon && mBalloon->text == s ? mBalloon->since : Clock::now(),   // a resize does not pop it again
        };
        for (const auto& line : set.lines) b.lines.push_back(render.prerenderString({ 0, 0 }, line, mBubbleFonts.speech));
        mBalloon = std::move(b);
    }
    auto& b = *mBalloon;
    const glm::vec2 half = b.size * 0.5f;
    const glm::vec2 margin(u * 0.02f);
    const glm::vec2 center = glm::clamp(at, half + margin, glm::max(half + margin, view - half - margin));
    const glm::vec2 tailTo = tip - center;
    // the outline again only when the tail turned visibly (the one who talks sways from foot to foot)
    if (!b.shape.texture || glm::distance(tailTo, b.tailTo) > u * 0.02f) {
        b.tailTo = tailTo;
        b.shape = draw::balloon(render, kn::Bubble { .text = b.text }, float(mBubbleFonts.speech.size), half, tailTo);
    }
    RenderHints::PushState state(render);
    draw::popIn(render, center, b.size, std::min(1.f, since(b.since) / secs(draw::BUBBLE_DURATION)));
    draw::drawShape(render, b.shape);
    draw::bubbleText(render, BubbleKind::SPEECH,
                     { .lines = b.lines, .widths = b.widths, .lineHeight = b.lineHeight, .font = mBubbleFonts.speech, .size = b.size });
}

void ClickerView::foeSays(IRenderer& render, glm::vec2 pos, glm::vec2 size, AStringView s) {
    // up to the left of his head, clear of the fist that holds the bat over his shoulder (mangaka §3: not on the gesture)
    const glm::vec2 head = pos + size * glm::vec2(0.42f, 0.12f);
    speech(render, { pos.x - size.x * 0.16f, pos.y + size.y * 0.04f }, head, s);
}

void ClickerView::drawTaunt(IRenderer& render, const Geometry& g) {
    const auto said = taunt();
    if (!said) return;
    foeSays(render, g.foePos, g.foeSize, *said);
}

void ClickerView::drawSequelText(IRenderer& render, const Geometry& g) {
    if (!mSpeech || mPhase != Phase::SEQUEL) return;
    const auto& line = mSpeech->line;
    if (line.who == ClickerLine::Who::HERO) {
        // the hero from behind: his bubble up to the right of his head
        const glm::vec2 heroHead = g.heroPos + g.heroSize * glm::vec2(0.5f, 0.1f);
        const glm::vec2 heroAt = g.heroPos + g.heroSize * glm::vec2(1.05f, -0.05f);
        speech(render, heroAt, heroHead, line.text);
        return;
    }
    const auto [pos, size] = sequelFoeBox(render);
    foeSays(render, pos, size, line.text);
}

void ClickerView::placeSequelButtons(ARenderContext ctx) {
    if (!mFightButton || !mBackDownButton) return;
    const bool shown = mAnswer && mPhase == Phase::SEQUEL && !mPausedAt;
    for (const auto& b : { mFightButton, mBackDownButton }) b->setVisibility(shown ? Visibility::VISIBLE : Visibility::GONE);
    if (!shown) return;
    // one over the other in the middle low, the fight first
    const glm::vec2 view = getSize();
    float y = view.y * 0.62f;
    for (const auto& b : { mFightButton, mBackDownButton }) {
        b->pack();
        const glm::vec2 size = b->getSize();
        b->setPosition({ int((view.x - size.x) * 0.5f), int(y) });
        y += size.y + view.y * 0.025f;
    }
    renderChildren(ctx);
}

void ClickerView::render(ARenderContext ctx) {
    AView::render(ctx);
    auto& render = ctx.render;
    const glm::vec2 view = getSize();
    const float fade = secs(FADE);

    if (mPausedAt) {
        // under the game menu: the fight as it was, nothing moves (the clocks are moved on by setPaused(false))
        if (mPhase == Phase::INTRO || mPhase == Phase::FADE_IN || mPhase == Phase::FADE_OUT || mPhase == Phase::DONE ||
            mPhase == Phase::BLACKOUT) {
            render.rectangle(ASolidBrush { AColor::BLACK }, { 0, 0 }, view);
            placeIntro(ctx, false);
            return;
        }
        mGeometry = geometry(render);
        drawScene(render, mGeometry, false);
        placeGiveUp(ctx);   // hidden under the menu
        return;
    }

    if (mPhase == Phase::INTRO) {
        // black, the red title on it; then black alone; then the fight, cut in with no fade
        const auto& intro = *mArgs.intro;
        const float t = since(mIntroAt);   // < 0: black, waiting for the beat
        if (t < secs(intro.hold + intro.black)) {
            render.rectangle(ASolidBrush { AColor::BLACK }, { 0, 0 }, view);
            placeIntro(ctx, t >= 0 && t < secs(intro.hold));
            mLastTick = Clock::now();
            redraw();
            return;
        }
        begin();
        mLastTick = Clock::now();
    }
    if (mPhase == Phase::FADE_IN && phaseTime() < fade) {
        // the manga page is under this view: it goes dark
        render.rectangle(ASolidBrush { AColor(0, 0, 0, phaseTime() / fade) }, { 0, 0 }, view);
        mLastTick = Clock::now();
        redraw();
        return;
    }
    if (mPhase == Phase::FADE_IN && phaseTime() >= fade * 2.f) begin();
    if (mPhase == Phase::BONUS && phaseTime() >= bonusesTime(mArgs.hpBonuses.size())) setPhase(Phase::FIGHT);
    if (mPhase == Phase::DOWN && phaseTime() >= secs(DOWN)) setPhase(mSequel ? Phase::SEQUEL : Phase::FADE_OUT);
    tickLanding();
    if (mPhase == Phase::FIGHT && phaseTime() >= mArgs.timeLimit) timeOut();
    if (mPhase == Phase::SWING) {
        std::chrono::milliseconds total {};
        for (const auto& f : mArgs.swing) total += f.hold;
        if (phaseTime() >= secs(total)) {
            if (mAudio) mAudio->sound("clicker_smash");
            setPhase(Phase::SMASH);
        }
    }
    if (mPhase == Phase::SMASH && phaseTime() >= secs(SMASH)) {
        if (mAudio) mAudio->sound("tinnitus");   // knocked out: only the ringing is left
        setPhase(Phase::BLACKOUT);
    }
    if (mPhase == Phase::BLACKOUT) {
        // no fade: the blow cuts it to black
        render.rectangle(ASolidBrush { AColor::BLACK }, { 0, 0 }, view);
        if (phaseTime() >= secs(BLACKOUT)) {
            done();
            return;
        }
        redraw();
        return;
    }

    tick();
    pace();
    mGeometry = geometry(render);
    {
        RenderHints::PushState s(render);
        if (mPhase == Phase::SMASH) {
            // the blow shakes the whole screen, hard, then less
            const float k = 1.f - glm::clamp(phaseTime() / secs(SMASH), 0.f, 1.f);
            render.translate(glm::vec2(dice() - 0.5f, dice() - 0.5f) * std::min(view.x, view.y) * 0.08f * k);
        }
        if (mLanding && mLanding->landed) {
            // the floor shakes under the one who landed
            const float k = 1.f - glm::clamp(secs(Clock::now() - mLanding->at) / 0.4f, 0.f, 1.f);
            render.translate(glm::vec2(0, dice() - 0.5f) * std::min(view.x, view.y) * 0.05f * k);
        }
        drawScene(render, mGeometry, true);
    }
    if (mPhase == Phase::SMASH) {
        // white the moment it lands, then red, as the eyes go
        const float t = phaseTime() / secs(SMASH);
        const AColor flash = t < 0.25f ? AColor(1.f, 1.f, 1.f, 1.f - t * 2.f) : AColor(0.6f, 0.f, 0.f, std::min(0.7f, (t - 0.25f) * 1.5f));
        render.rectangle(ASolidBrush { flash }, { 0, 0 }, view);
    }
    placeGiveUp(ctx);
    placeSequelButtons(ctx);

    float black = 0;
    if (mPhase == Phase::FADE_IN) black = 1.f - (phaseTime() - fade) / fade;
    if (mPhase == Phase::FADE_OUT || mPhase == Phase::DONE) black = mCut ? 1.f : phaseTime() / fade;
    if (black > 0) render.rectangle(ASolidBrush { AColor(0, 0, 0, glm::clamp(black, 0.f, 1.f)) }, { 0, 0 }, view);

    if (mPhase == Phase::FADE_OUT && phaseTime() >= fade) done();
    if (mPhase != Phase::DONE) redraw();
}

}   // namespace kn::ui
