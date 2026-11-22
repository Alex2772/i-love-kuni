#pragma once

/// The rules of the racing minigame (kn::race, docs/STORY_API.md «Миниигры»): the track, the karts and their physics, the
/// bots. No UI here: kn::ui::RaceView draws it in 3D and feeds it the controls, the tests drive it headless
/// (engine/tests/RaceTest.cpp).
///
/// The karts never leave the track: a car is where it is *along* the track (`s`, metres from the start line, growing lap
/// after lap) and *across* it (`x`, metres from the centre line), and heads `yaw` off the track's own direction. The track
/// twists in all three planes (banked turns, a loop, a corkscrew), the cars stick to it like magnets: an arcade racer in
/// space.

#include <AUI/Common/AOptional.h>

#include <glm/glm.hpp>

#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace kn::kart {

/// A point of the track's centre line as it is designed: the spline goes through these.
struct ControlPoint {
    glm::vec3 pos;      // metres, y up
    float bank = 0;     // degrees the road is rolled around its direction, + = the right edge down (a right turn)
};

/// The centre line at one place: where it is and which way the road looks there.
struct Frame {
    glm::vec3 pos;
    glm::vec3 forward;   // along the track
    glm::vec3 right;     // across it, on the road surface
    glm::vec3 up;        // out of the road surface
    float curvature = 0;   // 1/m, how fast `forward` turns towards `right` (+ = a right turn): the steering it takes
};

/// The closed track: a centripetal Catmull-Rom spline through the control points, sampled evenly by length.
class Track {
public:
    /// `closingTwist`: the full turns of roll the track makes over one lap (a corkscrew makes one), so the bank of the
    /// last control point goes on into the first one smoothly.
    Track(std::span<const ControlPoint> points, float width, int closingTwist = 0);

    [[nodiscard]] float length() const noexcept { return mLength; }
    [[nodiscard]] float width() const noexcept { return mWidth; }
    [[nodiscard]] const std::vector<Frame>& samples() const noexcept { return mSamples; }
    /// Metres between two samples.
    [[nodiscard]] float step() const noexcept { return mLength / float(mSamples.size()); }

    /// The centre line at `s` metres from the start line (any `s`: it wraps).
    [[nodiscard]] Frame at(float s) const;
    /// The curvature a good line takes at `s` (1/m, + = a right turn): the centre line's, a short kink spread over the
    /// metres around it (cut across the road). The bots steer and brake by it.
    [[nodiscard]] float lineCurvature(float s) const;
    /// A point `x` metres right of the centre line at `s`, `h` metres over the road.
    [[nodiscard]] glm::vec3 point(float s, float x, float h = 0) const;

private:
    float mWidth;
    float mLength = 0;
    std::vector<Frame> mSamples;
    std::vector<float> mLine;   // lineCurvature() at each sample
};

/// The track of the game: a start straight, a long banked right turn up, a crest, a loop, a corkscrew down and the way
/// back. About 1.45 km a lap.
[[nodiscard]] const Track& spaceTrack();

/// The road surface as triangles: a strip along the samples, `uv.x` across it (0..1), `uv.y` the metres along. Every
/// triangle winds counter-clockwise seen from above (its normal is the road's up), so the top is the front face and
/// the underside, seen in the loop, is the back one (RaceView's road shader dims back faces).
struct RoadMesh {
    std::vector<glm::vec3> pos;
    std::vector<glm::vec2> uv;
    std::vector<uint16_t> index;
};
[[nodiscard]] RoadMesh roadMesh(const Track& t);

/// What the driver does this moment: -1..1 left/right, 0..1 gas and brake.
struct Controls {
    float steer = 0;
    float throttle = 0;
    float brake = 0;
};

struct Car {
    float s = 0;       // metres from the start line, growing lap after lap (negative on the starting grid)
    float x = 0;       // metres right of the centre line
    float yaw = 0;     // radians off the track direction, + = to the right
    float speed = 0;   // m/s along the heading
    float topSpeed = 0;   // m/s
    float steer = 0;      // the front wheels as they are turned now, -1..1 (smoothed)
    float wheelTurn = 0;  // radians the wheels have rolled
    float rpm = 0;        // 0..1 the engine (the pitch of its sound)
    float best = 0;       // the furthest `s` reached: the stuck check
    float stuckFor = 0;   // seconds with no progress
    float ghostFor = 0;   // seconds left of the blink after a teleport: it goes through the others
    float wrongWayFor = 0;   // seconds it has been heading backwards
    AOptional<float> finishedAt;   // race seconds when it crossed the line the last time
    float lane = 0;         // the bots: metres off the centre line they keep on the straights
    float skill = 1;        // the bots: the part of the top speed they drive at
    float slide = 0;        // 0..1 the tyres sliding sideways (smoothed): the squeal and the smoke
    float draft = 0;        // 0..1 in the air pocket of the car ahead (smoothed): faster, see kn::kart::slipstream
    AOptional<size_t> drafting;   // the car whose pocket it is in
};

/// A knock: a car into a wall or two cars into each other.
struct Hit {
    size_t car;
    AOptional<size_t> other;   // empty: the wall
    float s = 0, x = 0;        // where, along and across the track
    float strength = 0;        // m/s of the blow
};

/// How a race is set up.
struct Setup {
    unsigned laps = 3;
    unsigned bots = 5;
    size_t playerGrid = 4;     // the player's place on the grid, 0 = pole: the player starts among the last
    float timeLimit = 108;     // race seconds, then over wherever the cars are: + fades, 3-2-1 and the finish card < game.ogg (121 s)
};

inline constexpr float CAR_HALF_WIDTH = 0.8f;
inline constexpr float CAR_HALF_LENGTH = 1.25f;
inline constexpr float WHEEL_RADIUS = 0.34f;
inline constexpr float TOP_SPEED = 52;   // m/s, the player's kart
/// m/s² the tyres hold sideways. There is no brake on a phone, so no turn asks for one: on a good line every turn is
/// taken at full speed (Race.NoTurnNeedsTheBrake). The inside of a turn is shorter but tighter: in the sharpest ones,
/// faster in an air pocket, past the grip the kart runs wide and scrubs speed off (Car::slide); the wheel turns it no
/// faster than the grip lets.
inline constexpr float GRIP = 42;

/// The air pocket behind a car: right behind it (across the track within SLIP_HALF_WIDTH, along it within
/// SLIP_LENGTH) the air does not hold a kart back, it goes faster. 1 at its tail, 0 at its end and off to the sides.
inline constexpr float SLIP_LENGTH = 28;       // metres behind the tail
inline constexpr float SLIP_HALF_WIDTH = 1.1f;   // metres either side of its line
inline constexpr float SLIP_BOOST = 0.12f;     // the part of the top speed it adds at full draft (~210 km/h)
inline constexpr float SLIP_MIN_SPEED = 15;    // m/s the car ahead must go to leave a pocket

/// How deep `behind` is in the pocket of `ahead` on a track of `trackLength` metres (laps wrap), 0..1.
[[nodiscard]] float slipstream(const Car& behind, const Car& ahead, float trackLength);

class Race {
public:
    Race(const Track& track, Setup setup);

    /// `dt` seconds of the race (the countdown is the UI's: the race begins at the first step). Call it with small steps
    /// (kn::kart::STEP); the bots drive themselves.
    void step(float dt, Controls player);
    /// The engines rev on the grid before the start (the countdown): the cars stand still.
    void rev(float dt, float playerThrottle);

    [[nodiscard]] const Track& track() const noexcept { return mTrack; }
    [[nodiscard]] const Setup& setup() const noexcept { return mSetup; }
    [[nodiscard]] const std::vector<Car>& cars() const noexcept { return mCars; }
    [[nodiscard]] const Car& player() const noexcept { return mCars[PLAYER]; }
    [[nodiscard]] float time() const noexcept { return mTime; }
    /// 1 = first. A finished car keeps its place; the others go by how far they are.
    [[nodiscard]] unsigned place(size_t car) const;
    /// The lap a car is on, 1-based, `laps` at most.
    [[nodiscard]] unsigned lap(size_t car) const;
    /// The player crossed the line the last time, or the time is up.
    [[nodiscard]] bool over() const noexcept;
    [[nodiscard]] bool wrongWay() const noexcept { return mCars[PLAYER].wrongWayFor > 0.6f; }
    /// The knocks since the last call.
    [[nodiscard]] std::vector<Hit> takeHits() { return std::exchange(mHits, {}); }
    /// The player was put back on the track since the last call (stuck or backwards).
    [[nodiscard]] bool takeTeleport() { return std::exchange(mTeleported, false); }

    /// The controls a bot gives `car` (the player's car drives itself so after the finish): full gas, its own line, or
    /// `line` metres right of the centre if given.
    [[nodiscard]] Controls autopilot(size_t car, AOptional<float> line = {}) const;

    static constexpr size_t PLAYER = 0;
    static constexpr float STEP = 1.f / 120.f;

private:
    const Track& mTrack;
    Setup mSetup;
    std::vector<Car> mCars;
    float mTime = 0;
    float mRevClock = 0;   // the rhythm of the bots' revs on the grid
    std::vector<Hit> mHits;
    bool mTeleported = false;
    AOptional<unsigned> mPlayerPlace;   // fixed when the player finishes

    void draft(size_t i, float dt);
    void drive(size_t i, Controls c, float dt);
    void walls(size_t i);
    void collide();
    void unstick(size_t i, float throttle, float dt);
    [[nodiscard]] bool finished(size_t i) const;
};

/// What the race gives the story: the place and the frames the player saw. kn::race returns it; in the save it is the
/// index of the one option of the race (`encode`), so a replay knows it without racing again.
struct Result {
    bool first = false;       // Kuni came first
    bool last = false;        // Kuni came last: every bot is ahead of her
    unsigned frames = 0;      // frames drawn from the countdown to the finish (the «Frames: N» counter)
    bool laggy = false;       // frames / seconds was under LAGGY_FPS

    bool operator==(const Result&) const = default;
};

/// Under this average a race «lags» (Kuni may say so).
inline constexpr float LAGGY_FPS = 45;

/// What `--dump` takes for a race it does not drive: she came first, a minute and a half at 60 fps.
inline constexpr Result DUMP_RESULT { .first = true, .frames = 6372 };

/// `last` is the top bit: the saves made before it was there never have it (no race draws 2^29 frames).
inline constexpr uint32_t LAST_BIT = 1u << 31;

[[nodiscard]] constexpr uint32_t encode(Result r) {
    return (r.last ? LAST_BIT : 0u) | (std::min(r.frames, 0x1FFFFFFFu) << 2) | (r.first ? 2u : 0u) | (r.laggy ? 1u : 0u);
}
[[nodiscard]] constexpr Result decode(uint32_t index) {
    return { .first = (index & 2u) != 0, .last = (index & LAST_BIT) != 0, .frames = (index & ~LAST_BIT) >> 2, .laggy = (index & 1u) != 0 };
}

/// The result of a race of `frames` frames in `seconds` (the countdown included) finished in `place` of `racers`.
[[nodiscard]] constexpr Result result(unsigned place, unsigned racers, unsigned frames, float seconds) {
    return { .first = place == 1, .last = place == racers, .frames = frames, .laggy = seconds > 0 && float(frames) / seconds < LAGGY_FPS };
}

}   // namespace kn::kart
