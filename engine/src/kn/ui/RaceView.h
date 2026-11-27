#pragma once

/// The racing minigame on screen (kn::race): a full-window overlay over the manga page, like kn::ui::TicTacToeView. The
/// screen fades to black, the 3D race of kn::kart comes up (3, 2, 1, «Старт!»), the laps are driven, the finish card is
/// shown, the screen fades to black again and `onDone(result)` is called. The way back from black is `fadeFromBlack`.
///
/// Simple graphics for phones and the web: one offscreen colour+depth framebuffer, no G-buffer; the sky is an
/// equirectangular panorama, the road is one textured strip, the karts are a few boxes and wheels painted with one
/// texture, the sparks of the knocks are instanced billboards. «Frames: N  FPS: N» in the bottom left counts the frames drawn.
/// The motion blur: a second pass draws the same road, rails and karts into a velocity buffer (each mesh against its own
/// matrix of the last frame, so her kart, which the camera follows, stays sharp and the wheels smear), and the picture is
/// smeared along it on the way to the window. No MRT (GLSL 100 has none without an extension), so it works on WebGL 1
/// too; if its framebuffer or shaders fail, the race is drawn without it. KN_MOTION_BLUR=0 turns it off.
///
/// Controls: on a phone the kart accelerates by itself after the start and a finger on the left or right half of the
/// screen steers; on a computer W/↑ is the gas, S/↓ the brake, A/D or ←/→ steer. The first finger or key decides which.

#include <AUI/Font/AFontStyle.h>
#include <AUI/Render/IRenderer.h>
#include <AUI/View/AView.h>

#include "kn/ImageCache.h"
#include "kn/Race.h"
#include "kn/Story.h"
#include "kn/ui/RaceSound.h"

#include <chrono>
#include <functional>
#include <map>
#include <memory>
#include <random>
#include <set>

namespace kn {
class Audio;
}

namespace kn::ui {

class RaceView : public AView {
public:
    using Clock = std::chrono::steady_clock;

    /// `touch`: the player came with a finger (a phone): the kart accelerates by itself.
    RaceView(RaceArgs args, AStringView fontFile, _<Audio> audio, bool touch, std::function<void(kart::Result)> onDone);
    ~RaceView() override;

    void render(ARenderContext ctx) override;
    void onPointerPressed(const APointerPressedEvent& event) override;
    void onPointerReleased(const APointerReleasedEvent& event) override;
    void onPointerMove(glm::vec2 pos, const APointerMoveEvent& event) override;
    void onKeyDown(AInput::Key key) override;
    void onKeyUp(AInput::Key key) override;
    void onFocusLost() override;

    /// The game menu (Esc) is over the race: nothing moves, the engine is silent.
    void setPaused(bool paused);
    /// aui-remote: the race ends at once with this result (fades out as usual).
    void finish(kart::Result result);

    /// The view hides everything under it (black or the race): the manga page under it need not be drawn.
    [[nodiscard]] bool covers() const;
    /// Called when covers() changes, after the frame it changed on.
    std::function<void(bool covers)> onCovers;
    /// Called once, the moment the speedometer shows kart::FAST_KMH (args().fastAchievement).
    std::function<void()> onFast;

    /// "fade_in", "countdown", "race", "finish", "fade_out" or "done".
    [[nodiscard]] AString phaseName() const;
    [[nodiscard]] const kart::Race& race() const noexcept { return mRace; }
    [[nodiscard]] const RaceArgs& args() const noexcept { return mArgs; }
    [[nodiscard]] unsigned frames() const noexcept { return mFrames; }
    [[nodiscard]] bool touchControls() const noexcept { return mTouch; }

private:
    enum class Phase { FADE_IN, COUNTDOWN, RACE, FINISH, FADE_OUT, DONE };

    struct Particle {
        glm::vec3 pos, vel;
        glm::vec4 color;
        float size = 0, grow = 0;
        float life = 0, maxLife = 1;
        bool spark = false;   // additive, falls; otherwise smoke: alpha, grows
    };

    /// A streak of air rushing past over 140 km/h: a speck in the world, ahead of the camera and around its axis, that
    /// the kart flies through; drawn stretched along the way it moves on screen (motion blur).
    struct Streak {
        glm::vec3 pos;     // world, metres
        glm::vec3 wind;    // m/s of its own, against the kart: the air seems to rush past faster than the road
        float width = 0;   // metres
    };

    /// A ring of air shed by the car whose pocket the player is in (kn::kart::slipstream): left in the air at its tail,
    /// it widens and fades as the player drives through it, a hint of where the pocket is.
    struct Ring {
        float s = 0, x = 0;   // on the track, where it was shed
        float age = 0;        // seconds
        float phase = 0;      // where its alpha map starts round it: no two rings alike
    };

    struct Finger {
        APointerIndex index;
        float x = 0;
    };

    struct Gpu;

    RaceArgs mArgs;
    _<Audio> mAudio;
    std::function<void(kart::Result)> mOnDone;
    ImageCache mImages;
    AFontStyle mFont;
    AFontStyle mMono;   // «Frames: N»: a debug counter of his engine, not the game's lettering (that font is all caps)
    std::mt19937 mRng { std::random_device {}() };
    std::unique_ptr<Gpu> mGpu;
    bool mGpuFailed = false;

    kart::Race mRace;
    Phase mPhase = Phase::FADE_IN;
    const Clock::time_point mBorn = Clock::now();   // the clock of the animations (the shaders' uTime, the shake)
    Clock::time_point mPhaseStart = Clock::now();
    Clock::time_point mLastFrame = Clock::now();
    Clock::time_point mFrameLogLast = Clock::now(), mFrameLogEnd = Clock::now(), mFrameLogPosted = Clock::now();   // KN_FRAME_LOG
    AOptional<Clock::time_point> mPausedAt;
    float mStepDebt = 0;     // race seconds not stepped yet (the race steps by kart::Race::STEP)
    std::vector<kart::Car> mStepBefore;   // the cars before the last step: what is drawn is between it and now (shown)
    int mCountdownShown = 4;   // the last «3, 2, 1» beeped
    unsigned mFrames = 0;    // drawn with the race on screen: the «Frames: N» counter
    float mSeconds = 0;      // wall-clock seconds of those frames (the pauses not counted)
    float mTopSpeed = 0;     // m/s, the player's fastest from the start to the finish (kart::Result::fast)
    float mFrameSeconds = 0;   // the wall clock of this frame: the motion blur is the same length at any frame rate
    struct FpsMeter {
        unsigned frames = 0;   // since the last reading
        float seconds = 0;
        unsigned shown = 0;    // «FPS: N» next to «Frames: N», refreshed twice a second like a dev's debug overlay
    } mFps;
    AOptional<kart::Result> mForced;   // aui-remote finish()
    bool mDoneCalled = false;
    bool mCovers = false;    // what onCovers was told last
    float mSoundCooldown = 0;
    float mTeleportFlash = 0;

    bool mTouch;
    std::vector<Finger> mFingers;
    std::set<AInput::Key> mHeld;   // the keys down now (onKeyDown/onKeyUp)
    std::vector<Particle> mParticles;
    std::vector<Streak> mStreaks;
    std::vector<Ring> mRings;
    float mRingClock = 0;   // seconds to the next ring

    struct Camera {
        glm::vec3 pos {}, target {}, up { 0, 1, 0 };
        glm::vec3 offset {}, aim {};   // pos and target from the kart: smoothed there, so the lag does not grow with speed
        bool placed = false;
    } mCamera;

    _<EngineVoice> mEngine;   // the parameters the engine sound reads on the audio thread

    /// A point of the world as the camera hears it.
    struct Heard {
        float pan = 0;       // −1 left … 1 right
        float gain = 0;      // 0..1 by the distance
        float behind = 0;    // 0 in front … 1 right behind
        float distance = 0;  // metres
    };
    [[nodiscard]] Heard heard(glm::vec3 at) const;
    /// Every kart's engine put where the camera hears it, with the Doppler shift of its speed relative to hers
    /// (EngineVoice::karts).
    void updateEars();

    /// The next frame, every frame: asked for after this one is drawn (see render).
    void keepDrawing();
    void setPhase(Phase p);
    [[nodiscard]] float phaseTime() const;
    [[nodiscard]] float random(float from, float to);

    void update(float dt);
    void stepRace(float dt);
    /// Car `i` as drawn: between the last two steps of the race by the part of a step not stepped yet. The race steps
    /// 120 times a second, the screen 60 or 144 with a jitter: a frame of 0 steps and a frame of 2 would jerk the karts.
    [[nodiscard]] kart::Car shown(size_t i) const;
    [[nodiscard]] kart::Controls controls() const;
    [[nodiscard]] float steerInput() const;
    [[nodiscard]] bool held(AInput::Key key) const;
    void spawnSmoke(const kart::Car& car, float amount);
    void spawnSparks(const kart::Hit& hit);
    void updateParticles(float dt);
    void updateStreaks(float dt);
    void updateRings(float dt);
    /// 0 under 140 km/h, 1 from 200 km/h: how much air rushes past.
    [[nodiscard]] float rush() const;
    void updateCamera(float dt);
    /// The tremble of the camera at a high speed (view space), at `time` seconds of the view.
    [[nodiscard]] glm::mat4 shake(float time) const;
    [[nodiscard]] kart::Result result() const;

    void drawScene(IRenderer& render, glm::vec2 view);
    /// The framebuffer (the last frame drawScene made) over the view.
    void blitScene(IRenderer& render, glm::vec2 view);
    void drawHud(IRenderer& render, glm::vec2 view);
    enum class Face { LETTERING, MONO };
    enum class Align { LEFT, CENTRE, RIGHT };   // of `pos.x`
    /// A line of the HUD, laid out once and drawn from the cache while it says the same (mHudText); `scale` grows it
    /// without a new font size (the 3-2-1 pop: a new size every frame would rasterize new glyphs every frame).
    void text(IRenderer& render, glm::vec2 pos, AStringView s, float size, AColor color, Align align = Align::LEFT,
              Face face = Face::LETTERING, float scale = 1);

    struct HudText {
        _<IRenderer::IPrerenderedString> string;
        float width = 0, ascender = 0;
        uint64_t used = 0;   // mHudTick it was last drawn on: the ones not drawn this frame go
    };
    std::map<std::tuple<AString, unsigned, Face>, HudText> mHudText;
    uint64_t mHudTick = 0;
};

}   // namespace kn::ui
