#include "Race.h"

#include <glm/gtc/constants.hpp>
#include <glm/gtx/rotate_vector.hpp>

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace kn::kart {
namespace {

constexpr float ACCEL = 13;      // m/s² from standstill at full gas (less as the speed nears the top)
constexpr float BRAKE = 28;      // m/s²
constexpr float COAST = 3;       // m/s² lost with no gas
constexpr float TURN = 1.5f;     // rad/s of yaw at full lock, at speed
constexpr float ASSIST = 0.7f;   // the part of a turn of the track the kart follows by itself: casual, not a sim
constexpr float CENTER = 1.2f;   // 1/s: let go of the wheel and the kart straightens up along the track
constexpr float MAX_YAW = glm::pi<float>() * 0.8f;
constexpr float RESTITUTION = 0.4f;
constexpr float TRACK_SCALE = 0.72f;   // spaceTrack() was drawn big: the lap is about 1.45 km
constexpr float SCRUB = 0.8f;   // m/s of speed lost per m/s² asked of the tyres past GRIP, a second
constexpr float SLIDE_LOSS = 0.4f;  // the part of the grip lost in a full slide
constexpr float LINE_WINDOW = 30; // metres of the track a good line spreads a turn over (Track::lineCurvature)

/// The centripetal Catmull-Rom point between p1 and p2 at `t` (0..1): no loops or cusps on uneven spacing.
glm::vec3 catmullRom(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, float t) {
    const auto knot = [](float ti, glm::vec3 a, glm::vec3 b) { return ti + std::sqrt(std::max(glm::distance(a, b), 1e-4f)); };
    const float t0 = 0, t1 = knot(t0, p0, p1), t2 = knot(t1, p1, p2), t3 = knot(t2, p2, p3);
    const float u = glm::mix(t1, t2, t);
    const glm::vec3 a1 = (t1 - u) / (t1 - t0) * p0 + (u - t0) / (t1 - t0) * p1;
    const glm::vec3 a2 = (t2 - u) / (t2 - t1) * p1 + (u - t1) / (t2 - t1) * p2;
    const glm::vec3 a3 = (t3 - u) / (t3 - t2) * p2 + (u - t2) / (t3 - t2) * p3;
    const glm::vec3 b1 = (t2 - u) / (t2 - t0) * a1 + (u - t0) / (t2 - t0) * a2;
    const glm::vec3 b2 = (t3 - u) / (t3 - t1) * a2 + (u - t1) / (t3 - t1) * a3;
    return (t2 - u) / (t2 - t1) * b1 + (u - t1) / (t2 - t1) * b2;
}

/// The uniform Catmull-Rom of four numbers: the bank between control points.
constexpr float catmullRom(float p0, float p1, float p2, float p3, float t) {
    const float t2 = t * t, t3 = t2 * t;
    return 0.5f * (2 * p1 + (p2 - p0) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 + (3 * p1 - p0 - 3 * p2 + p3) * t3);
}

/// `v` without its part along `n` (unit), normalized.
glm::vec3 across(glm::vec3 v, glm::vec3 n) { return glm::normalize(v - n * glm::dot(v, n)); }

/// The signed angle from `a` to `b` around `axis` (all unit, a and b across the axis).
float angleAround(glm::vec3 a, glm::vec3 b, glm::vec3 axis) { return std::atan2(glm::dot(glm::cross(a, b), axis), glm::dot(a, b)); }

/// `d` wrapped into [-length/2, length/2): how far ahead one car is of another on a loop.
float wrapped(float d, float length) { return d - length * std::floor(d / length + 0.5f); }

/// How much faster than the centre line a line `x` metres right of it goes round a turn of curvature `kappa`: the
/// inside is shorter (and tighter), the outside longer.
float lineFactor(float kappa, float x) { return 1.f / std::max(0.5f, 1.f - kappa * x); }

}   // namespace

Track::Track(std::span<const ControlPoint> points, float width, int closingTwist) : mWidth(width) {
    const size_t n = points.size();
    if (n < 4) throw std::invalid_argument("kn::kart::Track: four control points at least");
    const float twist = 360.f * float(closingTwist);
    // the bank of control point `i` of any lap: the closing twist carries over the wrap
    const auto bank = [&](long i) {
        const long laps = i < 0 ? -1 : i / long(n);
        return points[size_t(i - laps * long(n))].bank + twist * float(laps);
    };

    // dense points by the parameter, then evenly by length
    constexpr int DENSE = 64;
    struct Dense {
        glm::vec3 pos;
        float bank;
        float s;
    };
    std::vector<Dense> dense;
    for (size_t i = 0; i < n; ++i) {
        const auto p = [&](long k) { return points[size_t((long(i) + k + long(n)) % long(n))].pos; };
        for (int k = 0; k < DENSE; ++k) {
            const float t = float(k) / DENSE;
            const long li = long(i);
            dense.push_back({ .pos = catmullRom(p(-1), p(0), p(1), p(2), t),
                              .bank = catmullRom(bank(li - 1), bank(li), bank(li + 1), bank(li + 2), t),
                              .s = 0 });
        }
    }
    dense.push_back({ .pos = dense.front().pos, .bank = dense.front().bank + twist, .s = 0 });
    for (size_t i = 1; i < dense.size(); ++i) dense[i].s = dense[i - 1].s + glm::distance(dense[i - 1].pos, dense[i].pos);
    mLength = dense.back().s;

    const size_t count = size_t(std::ceil(mLength));   // about a metre apart
    std::vector<glm::vec3> pos(count);
    std::vector<float> banks(count);
    for (size_t i = 0, d = 0; i < count; ++i) {
        const float s = mLength * float(i) / float(count);
        while (dense[d + 1].s < s) ++d;
        const float t = (s - dense[d].s) / std::max(dense[d + 1].s - dense[d].s, 1e-6f);
        pos[i] = glm::mix(dense[d].pos, dense[d + 1].pos, t);
        banks[i] = glm::mix(dense[d].bank, dense[d + 1].bank, t);
    }

    // the forward of each sample, and an up carried along it without twisting (a rotation minimizing frame): over the
    // hills and through the loop the road keeps its own up, a flat turn stays flat
    mSamples.resize(count);
    for (size_t i = 0; i < count; ++i) mSamples[i].forward = glm::normalize(pos[(i + 1) % count] - pos[(i + count - 1) % count]);
    std::vector<glm::vec3> up(count);
    up[0] = across(glm::vec3(0, 1, 0), mSamples[0].forward);
    for (size_t i = 1; i < count; ++i) up[i] = across(up[i - 1], mSamples[i].forward);
    // the carried up comes back round a little turned (the loop and the hills twist it): spread that over the lap
    const float error = angleAround(across(up[count - 1], mSamples[0].forward), up[0], mSamples[0].forward);
    for (size_t i = 0; i < count; ++i) {
        const auto& f = mSamples[i].forward;
        const float roll = error * float(i) / float(count) + glm::radians(banks[i]);
        // + bank = the right edge down: the up leans to the right (a turn around the forward from up to right)
        up[i] = glm::normalize(glm::rotate(up[i], roll, f));
        mSamples[i].pos = pos[i];
        mSamples[i].up = up[i];
        mSamples[i].right = glm::normalize(glm::cross(f, up[i]));
    }
    for (size_t i = 0; i < count; ++i) {
        const glm::vec3 turn = (mSamples[(i + 1) % count].forward - mSamples[(i + count - 1) % count].forward) / (2.f * step());
        mSamples[i].curvature = glm::dot(turn, mSamples[i].right);
    }
    // a good line cuts a short kink across the road: the turn it sees is the centre line's averaged over LINE_WINDOW
    const size_t half = std::max<size_t>(1, size_t(LINE_WINDOW * 0.5f / step()));
    mLine.resize(count);
    for (size_t i = 0; i < count; ++i) {
        float sum = 0;
        for (size_t d = 0; d <= 2 * half; ++d) sum += mSamples[(i + count + d - half) % count].curvature;
        mLine[i] = sum / float(2 * half + 1);
    }
}

Frame Track::at(float s) const {
    const float wrappedS = s - mLength * std::floor(s / mLength);
    const float k = wrappedS / step();
    const size_t i = size_t(k) % mSamples.size(), j = (i + 1) % mSamples.size();
    const float t = k - std::floor(k);
    const auto& a = mSamples[i];
    const auto& b = mSamples[j];
    Frame f;
    f.pos = glm::mix(a.pos, b.pos, t);
    f.forward = glm::normalize(glm::mix(a.forward, b.forward, t));
    f.up = across(glm::mix(a.up, b.up, t), f.forward);
    f.right = glm::normalize(glm::cross(f.forward, f.up));
    f.curvature = glm::mix(a.curvature, b.curvature, t);
    return f;
}

float Track::lineCurvature(float s) const {
    const float k = (s - mLength * std::floor(s / mLength)) / step();
    const size_t i = size_t(k) % mLine.size();
    return glm::mix(mLine[i], mLine[(i + 1) % mLine.size()], k - std::floor(k));
}

glm::vec3 Track::point(float s, float x, float h) const {
    const auto f = at(s);
    return f.pos + f.right * x + f.up * h;
}

RoadMesh roadMesh(const Track& t) {
    RoadMesh m;
    const size_t n = t.samples().size();
    const float half = t.width() * 0.5f;
    for (size_t i = 0; i <= n; ++i) {
        const float s = t.step() * float(i);
        m.pos.push_back(t.point(s, -half));
        m.pos.push_back(t.point(s, half));
        m.uv.push_back({ 0, s });
        m.uv.push_back({ 1, s });
    }
    for (size_t i = 0; i < n; ++i) {
        // a, c: the left edge here and a step ahead; b, d: the right one. right = forward × up, so a→b→c turns
        // counter-clockwise around up (a→c→b, as it was, faced down: the top was drawn as the dimmed underside)
        const auto a = uint16_t(i * 2), b = uint16_t(a + 1), c = uint16_t(a + 2), d = uint16_t(a + 3);
        m.index.insert(m.index.end(), { a, b, c, b, d, c });
    }
    return m;
}

const Track& spaceTrack() {
    static const Track track = [] {
        std::vector<ControlPoint> p;
        const auto add = [&](float x, float y, float z, float bank = 0, float scale = TRACK_SCALE) { p.push_back({ .pos = glm::vec3(x, y, z) * scale, .bank = bank }); };
        // the start straight along +x, then a long right turn up the hill
        add(0, 0, 0);
        add(160, 0, 0);
        add(260, 8, 30, 18);
        add(310, 20, 110, 24);
        add(300, 34, 210, 26);
        add(240, 44, 280, 22);
        // the crest, and down to the loop
        add(140, 40, 310, 6);
        add(40, 14, 320);
        // the loop: a circle up and over, a little to the side so the way out passes by the way in
        constexpr float R = 30, CX = -30, Z0 = 232, SIDE = 22;
        add(CX, 0, Z0, 0, 1);
        for (int k = 1; k < 8; ++k) {
            const float a = -glm::half_pi<float>() - float(k) * glm::two_pi<float>() / 8.f;
            add(CX + R * std::cos(a), R + R * std::sin(a), Z0 + SIDE * float(k) / 8.f, 0, 1);
        }
        add(CX, 0, Z0 + SIDE, 0, 1);
        // a right turn, the corkscrew (a whole roll on the way down) and the right turn home
        add(-150, 0, 333);
        add(-250, -2, 320, 14);
        add(-320, -6, 250, 20);
        add(-335, -14, 160, 150);
        add(-330, -24, 70, 300);
        add(-300, -22, -10, 378);
        add(-220, -12, -50, 376);
        add(-110, -4, -40, 366);
        return Track(p, 14, 1);
    }();
    return track;
}

// ---------------------------------------------------------------------------------------------------------------------

Race::Race(const Track& track, Setup setup) : mTrack(track), mSetup(setup) {
    const size_t count = size_t(setup.bots) + 1;
    if (setup.playerGrid >= count) throw std::invalid_argument("kn::kart::Race: the player's grid place is past the grid");
    mCars.resize(count);
    // the best bot on the pole, the slowest last; the player in its own slot. «The bots are on hard»: the best one is
    // nearly as fast as the player, a clean drive on its line is only just second (it is pulled along in the
    // player's slipstream), the inside line and the air pockets win; the last ones are there to be passed
    constexpr std::array SKILLS { 0.995f, 0.98f, 0.96f, 0.9f, 0.816f, 0.8f, 0.79f, 0.78f };
    size_t bot = 0;
    for (size_t slot = 0; slot < count; ++slot) {
        const size_t i = slot == setup.playerGrid ? PLAYER : ++bot;
        auto& c = mCars[i];
        c.s = -5.f - float(slot / 2) * 7.f;
        c.x = slot % 2 == 0 ? -3.f : 3.f;
        c.best = c.s;
        if (i != PLAYER) {
            c.skill = SKILLS[std::min(i - 1, SKILLS.size() - 1)];
            c.lane = float(int(i % 3) - 1) * 2.4f;
        }
        c.topSpeed = TOP_SPEED * c.skill;
    }
}

bool Race::finished(size_t i) const { return mCars[i].finishedAt.hasValue(); }

bool Race::over() const noexcept { return mPlayerPlace.hasValue() || mTime >= mSetup.timeLimit; }

unsigned Race::place(size_t i) const {
    if (i == PLAYER && mPlayerPlace) return *mPlayerPlace;
    const auto& me = mCars[i];
    unsigned ahead = 0;
    for (size_t j = 0; j < mCars.size(); ++j) {
        if (j == i) continue;
        const auto& o = mCars[j];
        if (o.finishedAt && (!me.finishedAt || *o.finishedAt < *me.finishedAt)) ++ahead;
        else if (!o.finishedAt && !me.finishedAt && o.s > me.s) ++ahead;
    }
    return ahead + 1;
}

unsigned Race::lap(size_t i) const {
    const float laps = std::floor(mCars[i].s / mTrack.length()) + 1;
    return unsigned(std::clamp(laps, 1.f, float(mSetup.laps)));
}

void Race::rev(float dt, float playerThrottle) {
    for (size_t i = 0; i < mCars.size(); ++i) {
        // the bots blip the throttle on the grid, each in its own rhythm
        const float want = i == PLAYER ? 0.15f + 0.85f * playerThrottle : 0.35f + 0.3f * std::sin(mRevClock * 7.f + float(i) * 2.1f);
        mCars[i].rpm += (want - mCars[i].rpm) * std::min(1.f, dt * 6.f);
    }
    mRevClock = std::fmod(mRevClock + dt, 1000.f);
}

Controls Race::autopilot(size_t i, AOptional<float> line) const {
    const auto& c = mCars[i];
    const float length = mTrack.length();
    const float edge = mTrack.width() * 0.5f - 1.8f;
    // its lane on the straights, the inside of a turn a little (shorter, but tighter: it slows down for it), and around
    // a car right ahead
    const float look = std::max(8.f, c.speed * 0.5f);
    float target = line.valueOr(c.lane + std::clamp(mTrack.lineCurvature(c.s + look) * 300.f, -2.5f, 2.5f));
    for (size_t j = 0; j < mCars.size(); ++j) {
        if (j == i) continue;
        const auto& o = mCars[j];
        const float ahead = wrapped(o.s - c.s, length);
        if (ahead > 0 && ahead < 12 && std::abs(o.x - target) < 2.2f) target = o.x + (o.x > c.x ? -3.2f : 3.2f);
    }
    target = std::clamp(target, -edge, edge);
    const float wantYaw = std::clamp(std::atan2(target - c.x, look), -0.45f, 0.45f);
    const float grip = std::min(1.f, 0.25f + c.speed / 8.f);
    const float kappa = mTrack.lineCurvature(c.s + look * 0.3f);
    // the yaw rate it needs: back to its line, plus the part of the turn the assist does not take
    const float rate = (wantYaw - c.yaw) * 3.f + kappa * lineFactor(kappa, c.x) * c.speed * (1.f - ASSIST);
    return { .steer = std::clamp(rate / (TURN * grip), -1.f, 1.f), .throttle = finished(i) && i == PLAYER ? 0.6f : 1.f };
}

void Race::step(float dt, Controls player) {
    if (dt <= 0) return;
    mTime += dt;
    for (size_t i = 0; i < mCars.size(); ++i) {
        const bool own = i == PLAYER && !finished(PLAYER) && mTime < mSetup.timeLimit;
        const Controls c = own ? player : autopilot(i);
        draft(i, dt);
        drive(i, c, dt);
        walls(i);
        unstick(i, own ? c.throttle : 1.f, dt);
    }
    collide();
    const float line = float(mSetup.laps) * mTrack.length();
    for (size_t i = 0; i < mCars.size(); ++i) {
        auto& c = mCars[i];
        if (c.finishedAt || c.s < line) continue;
        c.finishedAt = mTime;
        if (i == PLAYER && !mPlayerPlace) mPlayerPlace = place(PLAYER);
    }
    if (!mPlayerPlace && mTime >= mSetup.timeLimit) mPlayerPlace = place(PLAYER);   // the time is up: as they stand
}

float slipstream(const Car& behind, const Car& ahead, float trackLength) {
    if (ahead.speed < SLIP_MIN_SPEED || ahead.ghostFor > 0 || behind.ghostFor > 0) return 0;
    const float gap = std::fmod(std::fmod(ahead.s - behind.s, trackLength) + trackLength, trackLength) - 2 * CAR_HALF_LENGTH;
    if (gap < 0 || gap > SLIP_LENGTH) return 0;
    const float side = std::abs(ahead.x - behind.x);
    if (side > SLIP_HALF_WIDTH) return 0;
    return (1.f - gap / SLIP_LENGTH) * (1.f - side / SLIP_HALF_WIDTH * 0.5f);
}

void Race::draft(size_t i, float dt) {
    auto& c = mCars[i];
    float best = 0;
    c.drafting.reset();
    for (size_t j = 0; j < mCars.size(); ++j) {
        if (j == i) continue;
        if (const float d = slipstream(c, mCars[j], mTrack.length()); d > best) {
            best = d;
            c.drafting = j;
        }
    }
    // in quickly, out a little slower: a wobble across its line does not cut the push off at once
    c.draft += (best - c.draft) * std::min(1.f, dt * (best > c.draft ? 6.f : 2.f));
}

void Race::drive(size_t i, Controls in, float dt) {
    auto& c = mCars[i];
    const auto f = mTrack.at(c.s);
    float top = c.topSpeed;
    top *= 1.f + SLIP_BOOST * c.draft;
    if (i != PLAYER && !mPlayerPlace) {
        // a little rubber band: the pack neither runs away from the player nor falls hopelessly behind
        top *= std::clamp(1.f + (mCars[PLAYER].s - c.s) / 3000.f, 0.98f, 1.02f);
    }
    const float throttle = std::clamp(in.throttle, 0.f, 1.f), brake = std::clamp(in.brake, 0.f, 1.f);
    // the pull fades only near the top: a kart that braked for a turn is back up to speed soon
    float accel = throttle * ACCEL * std::max(0.f, 1.f - (c.speed / top) * (c.speed / top)) - brake * BRAKE - (1.f - throttle) * COAST;
    if (c.speed > top) accel -= (c.speed - top) * 1.5f;
    c.speed = std::max(0.f, c.speed + accel * dt);

    c.steer += (std::clamp(in.steer, -1.f, 1.f) - c.steer) * std::min(1.f, dt * 10.f);
    const float grip = std::min(1.f, 0.25f + c.speed / 8.f);   // slow, it turns round on the spot
    // no going back along the track: a kart turned round only slides sideways (and is put back if it stays so); on the
    // inside of a turn the same speed goes further along it
    const float along = std::max(0.f, c.speed * std::cos(c.yaw)) * lineFactor(f.curvature, c.x);
    const float follow = f.curvature * along;   // rad/s the track turns under the kart
    // the heading it asks for, as the world sees it: the wheel and the part of the turn the assist takes
    float wanted = c.steer * TURN * grip + follow * ASSIST;
    if (std::abs(in.steer) < 0.1f) wanted -= c.yaw * CENTER;
    // the tyres hold GRIP (less once sliding): the wheel turns the kart only so fast, and a turn tighter than the grip
    // at this speed and line throws it wide and scrubs speed off
    const float limit = GRIP * (1.f - SLIDE_LOSS * c.slide) / std::max(c.speed, 1.f);
    const float excess = std::max(0.f, std::abs(follow) - limit) * c.speed;   // m/s² past the grip
    c.speed = std::max(0.f, c.speed - excess * SCRUB * dt);
    c.slide += (std::clamp(excess / 6.f, 0.f, 1.f) - c.slide) * std::min(1.f, dt * 8.f);
    const float yawRate = std::clamp(wanted, -limit, limit) - follow;
    c.yaw = std::clamp(c.yaw + yawRate * dt, -MAX_YAW, MAX_YAW);

    c.s += along * dt;
    c.x += c.speed * std::sin(c.yaw) * dt;
    c.wheelTurn = std::fmod(c.wheelTurn + c.speed * dt / WHEEL_RADIUS, glm::two_pi<float>());

    // five gears: the revs climb in each and drop at the shift
    const float gears = 5.f, k = std::clamp(c.speed / TOP_SPEED, 0.f, 1.f) * gears;
    const float inGear = k >= gears ? 1.f : k - std::floor(k);
    const float want = 0.25f + 0.6f * inGear + 0.15f * k / gears + (throttle > 0.1f && c.speed < 3 ? 0.3f : 0.f);
    c.rpm += (want - c.rpm) * std::min(1.f, dt * 8.f);

    c.wrongWayFor = std::abs(c.yaw) > glm::half_pi<float>() ? c.wrongWayFor + dt : 0.f;
    c.ghostFor = std::max(0.f, c.ghostFor - dt);
}

void Race::walls(size_t i) {
    auto& c = mCars[i];
    const float limit = mTrack.width() * 0.5f - CAR_HALF_WIDTH;
    if (std::abs(c.x) <= limit) return;
    const float side = c.x > 0 ? 1.f : -1.f;
    c.x = side * limit;
    float along = c.speed * std::cos(c.yaw), lateral = c.speed * std::sin(c.yaw);
    if (lateral * side <= 0) return;   // already moving away from it
    const float impact = std::abs(lateral);
    lateral = -lateral * 0.35f;
    along *= impact > 4 ? 0.88f : 0.97f;
    c.speed = std::hypot(along, lateral);
    c.yaw = std::atan2(lateral, along);
    if (impact > 2.5f) mHits.push_back({ .car = i, .s = c.s, .x = side * (limit + CAR_HALF_WIDTH), .strength = impact });
}

void Race::collide() {
    // the karts are ellipses: in a space squeezed along the track they are circles
    constexpr float K = CAR_HALF_WIDTH / CAR_HALF_LENGTH;
    constexpr float MIN = 2 * CAR_HALF_WIDTH;
    const float length = mTrack.length();
    for (size_t i = 0; i < mCars.size(); ++i) {
        for (size_t j = i + 1; j < mCars.size(); ++j) {
            auto& a = mCars[i];
            auto& b = mCars[j];
            if (a.ghostFor > 0 || b.ghostFor > 0) continue;
            const glm::vec2 d { wrapped(b.s - a.s, length) * K, b.x - a.x };
            const float dist = glm::length(d);
            if (dist >= MIN || dist < 1e-4f) continue;
            const glm::vec2 n = d / dist;
            const float push = (MIN - dist) * 0.5f;
            a.s -= n.x * push / K;
            a.x -= n.y * push;
            b.s += n.x * push / K;
            b.x += n.y * push;
            // equal masses: the part of the closing speed along the normal is bounced back
            const glm::vec2 nr = glm::normalize(glm::vec2(n.x / K, n.y));
            glm::vec2 va = a.speed * glm::vec2(std::cos(a.yaw), std::sin(a.yaw));
            glm::vec2 vb = b.speed * glm::vec2(std::cos(b.yaw), std::sin(b.yaw));
            const float closing = glm::dot(vb - va, nr);
            if (closing >= 0) continue;
            const float impulse = -(1.f + RESTITUTION) * closing * 0.5f;
            va -= impulse * nr;
            vb += impulse * nr;
            for (auto [car, v] : { std::pair { &a, va }, std::pair { &b, vb } }) {
                car->speed = glm::length(v);
                car->yaw = std::clamp(std::atan2(v.y, v.x), -MAX_YAW, MAX_YAW);
            }
            if (-closing > 1.5f) mHits.push_back({ .car = i, .other = j, .s = a.s + wrapped(b.s - a.s, length) * 0.5f, .x = (a.x + b.x) * 0.5f, .strength = -closing });
        }
    }
}

void Race::unstick(size_t i, float throttle, float dt) {
    auto& c = mCars[i];
    if (c.s > c.best + 0.5f) {
        c.best = c.s;
        c.stuckFor = 0;
    } else if (throttle > 0.1f && !c.finishedAt) {
        c.stuckFor += dt;
    }
    // a wall it pushes into or a backwards heading: put back in the middle of the road, blinking through the others
    if (c.stuckFor < 2.5f && c.wrongWayFor < 3.5f) return;
    c.s = std::max(c.s, c.best);
    c.x *= 0.3f;
    c.yaw = 0;
    c.speed = 8;
    c.stuckFor = 0;
    c.wrongWayFor = 0;
    c.ghostFor = 1.6f;
    if (i == PLAYER) mTeleported = true;
}

}   // namespace kn::kart
