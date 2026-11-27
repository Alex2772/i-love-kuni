#include "RaceView.h"

#include "kn/Audio.h"
#include "kn/Lang.h"
#include "kn/layout/BubbleText.h"
#include "kn/ui/RaceSound.h"
#include "kn/ui/render/Draw.h"

#include <AUI/GL/Framebuffer.h>
#include <AUI/GL/Program.h>
#include <AUI/GL/RenderTarget/RenderbufferRenderTarget.h>
#include <AUI/GL/RenderTarget/TextureRenderTarget.h>
#include <AUI/GL/Texture2D.h>
#include <AUI/GL/Vao.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Platform/AInput.h>
#include <AUI/Render/RenderHints.h>
#include <AUI/Thread/AEventLoop.h>
#include <AUI/Util/kAUI.h>

#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <set>

using namespace std::chrono_literals;

namespace kn::ui {
namespace {

constexpr auto LOG_TAG = "RaceView";
constexpr float FADE = 0.7f;            // seconds: black in, black out, each half of a crossing
constexpr float COUNTDOWN = 3.f;        // 3, 2, 1
constexpr float FINISH_CARD = 3.5f;     // the place is shown, the karts drive on
constexpr float MAX_FRAME = 0.1f;       // a longer frame is a hitch: the race slows down rather than jumps
constexpr size_t MAX_PARTICLES = 700;
using kart::KMH;
// km/h: the air streaks and the shake come in and are all there; full at the top in an air pocket, as the camera
// (cameraShare)
constexpr float RUSH_FROM = 140, RUSH_FULL = kart::TOP_SPEED_WITH_BONUSES * KMH;
constexpr size_t MAX_STREAKS = 160;
constexpr float AIR_BASE = 0.8f;
// the air (updateStreaks): metres ahead it comes from, the hole around the camera axis and the tube it fills; its wind
// against the kart (×speed: past the camera it goes 1 + AIR_WIND times as fast as the road), the seconds of its blur
// (the length of its triangle: ~1.2 m at the top speed; 0.03 s drew 4 m needles, read as lines) and how much wider than
// the speck its base is (AIR_BASE)
constexpr float AIR_NEAR = 12, AIR_FAR = 80, AIR_HOLE = 5, AIR_RADIUS = 15, AIR_WIND = 1.5f, AIR_BLUR = 0.01f;
// the rings of the air pocket (updateRings): shed every RING_EVERY s while the player's draft is over RING_FROM_DRAFT,
// RING_LIFE s each, growing from RING_RADIUS.x to .y metres, RING_ALPHA at most (the author: 10..20%)
// RING_ALPHA where the alpha map (air.webp) is white; RING_TILES times the map goes round a ring
constexpr float RING_EVERY = 0.1f, RING_LIFE = 0.9f, RING_FROM_DRAFT = 0.15f, RING_HEIGHT = 0.6f, RING_THICKNESS = 0.4f, RING_ALPHA = 0.2f;
constexpr float RING_TILES = 3;
constexpr glm::vec2 RING_RADIUS { 0.9f, 1.9f };
// the camera shake at full rush: metres of the nudge, radians of roll per metre of it
constexpr float SHAKE = 0.045f, SHAKE_ROLL = 0.14f;
constexpr float AIR_SPREAD = 0.6f;   // radians either side of the left, the right and the top: the air goes by around, not at the eyes
const bool FRAME_LOG = [] {
    const char* v = std::getenv("KN_FRAME_LOG");
    return v && *v == '1';
}();   // the time of every frame into the log (render)
// how the bots are heard from the camera (RaceView::updateEars): full up to HEAR_NEAR metres, then falling as 1/distance,
// gone at HEAR_FAR, a little under her own engine (which is always full and in the middle: she sits in it)
constexpr float HEAR_NEAR = 5, HEAR_FAR = 90, BOT_GAIN = 0.75f;
// the Doppler shift: the karts go only a few m/s against each other, so the speed of sound is far slower than the real one
// (343 m/s): 5 m/s closer is ~3 semitones up; DOPPLER_PITCH bounds it (a bot rammed from behind, a teleport)
constexpr float DOPPLER_SOUND_SPEED = 25;
constexpr std::pair DOPPLER_PITCH { 0.6f, 1.6f };

const AColor HUD_TEXT { 1, 1, 1 };
const AColor HUD_DIM { 1, 1, 1, 0.7f };
const AColor HUD_WARN { 1.f, 0.33f, 0.4f };
const glm::vec3 SPACE { 0.03f, 0.02f, 0.09f };   // the fog of the distance, the sky until its picture comes

/// The tints of the bots' karts over the one texture: the player's kart is as drawn.
constexpr std::array BOT_TINTS {
    glm::vec3 { 1.0f, 0.45f, 0.45f }, glm::vec3 { 0.45f, 0.75f, 1.0f }, glm::vec3 { 0.55f, 1.0f, 0.55f },
    glm::vec3 { 1.0f, 0.85f, 0.35f }, glm::vec3 { 0.8f, 0.55f, 1.0f },  glm::vec3 { 0.4f, 1.0f, 0.95f },
    glm::vec3 { 1.0f, 0.6f, 0.2f },   glm::vec3 { 0.7f, 0.7f, 0.75f },
};

float secs(std::chrono::steady_clock::duration d) { return std::chrono::duration<float>(d).count(); }

// --- shaders (GLSL 100: WebGL 1 and 2, GLES, desktop GL) -----------------------------------------------------------------

constexpr auto SKY_VS = R"(
attribute vec2 aPos;
varying vec2 vNdc;
void main() { vNdc = aPos; gl_Position = vec4(aPos, 0.9999, 1.0); }
)";
constexpr auto SKY_FS = R"(
uniform mat4 uInvViewProj;
uniform sampler2D uTex;
varying vec2 vNdc;
void main() {
    vec4 p = uInvViewProj * vec4(vNdc, 1.0, 1.0);
    vec3 d = normalize(p.xyz / p.w);
    vec2 uv = vec2(atan(d.z, d.x) / 6.2831853 + 0.5, acos(clamp(d.y, -1.0, 1.0)) / 3.1415927);
    gl_FragColor = vec4(texture2D(uTex, uv).rgb, 1.0);
}
)";

constexpr auto ROAD_VS = R"(
attribute vec3 aPos;
attribute vec2 aUv;
uniform mat4 uViewProj;
uniform vec3 uEye;
varying vec2 vUv;
varying float vDist;
void main() { vUv = aUv; vDist = distance(aPos, uEye); gl_Position = uViewProj * vec4(aPos, 1.0); }
)";
constexpr auto ROAD_FS = R"(
uniform sampler2D uTex;
uniform float uLength;
uniform vec3 uFog;
varying vec2 vUv;
varying float vDist;
void main() {
    vec3 c = texture2D(uTex, vec2(vUv.x, -vUv.y / 14.0)).rgb;   // road.webp flipped vertically (repeat: v < 0 is fine)
    float s = mod(vUv.y, uLength);
    if (s < 3.0) {   // the start and finish line: a chequered band
        float k = mod(floor(vUv.x * 10.0) + floor(s / 1.5), 2.0);
        c = mix(c, vec3(k), 0.85);
    }
    if (!gl_FrontFacing) c *= 0.3;   // the underside of the road, seen in the loop
    c = mix(c, uFog, clamp(vDist / 900.0, 0.0, 1.0) * 0.6);
    gl_FragColor = vec4(c, 1.0);
}
)";

constexpr auto FLAT_VS = R"(
attribute vec3 aPos;
attribute vec4 aColor;
attribute float aS;
uniform mat4 uMvp;
varying vec4 vColor;
varying float vS;
void main() { vColor = aColor; vS = aS; gl_Position = uMvp * vec4(aPos, 1.0); }
)";
constexpr auto FLAT_FS = R"(
uniform float uTime;
varying vec4 vColor;
varying float vS;
void main() {
    // the neon rails: light running along them; a negative s: a plain colour
    float pulse = vS < 0.0 ? 1.0 : 0.55 + 0.45 * step(0.5, fract(vS / 8.0 - uTime * 1.5));
    gl_FragColor = vec4(vColor.rgb * pulse, vColor.a);
}
)";

// the rings of the air pocket: the alpha map (air.webp, white = seen) turning slowly round the ring, its wisps
// breathing across it
constexpr auto RING_VS = R"(
attribute vec3 aPos;
attribute vec2 aUv;
attribute vec4 aColor;
uniform mat4 uMvp;
varying vec2 vUv;
varying vec4 vColor;
void main() { vUv = aUv; vColor = aColor; gl_Position = uMvp * vec4(aPos, 1.0); }
)";
constexpr auto RING_FS = R"(
uniform sampler2D uTex;
uniform float uTime;
varying vec2 vUv;
varying vec4 vColor;
void main() {
    float u = vUv.x + uTime * 0.3;
    float v = clamp(vUv.y + 0.06 * sin(vUv.x * 18.85 + uTime * 2.3), 0.0, 1.0);
    float mask = texture2D(uTex, vec2(u, v)).r;
    gl_FragColor = vec4(vColor.rgb, vColor.a * mask);
}
)";

constexpr auto LIT_VS = R"(
attribute vec3 aPos;
attribute vec3 aNormal;
attribute vec2 aUv;
attribute vec4 aColor;
uniform mat4 uMvp;
uniform mat4 uModel;
varying vec3 vNormal;
varying vec2 vUv;
varying vec4 vColor;
void main() {
    vNormal = mat3(uModel) * aNormal;
    vUv = aUv;
    vColor = aColor;
    gl_Position = uMvp * vec4(aPos, 1.0);
}
)";
constexpr auto LIT_FS = R"(
uniform sampler2D uTex;
uniform vec3 uTint;
uniform vec3 uLight;
varying vec3 vNormal;
varying vec2 vUv;
varying vec4 vColor;
void main() {
    vec3 base = vColor.rgb;
    if (vUv.x >= 0.0) base *= texture2D(uTex, vUv).rgb * uTint;   // the painted parts; negative u: vertex colour only
    float light = 0.45 + 0.65 * max(dot(normalize(vNormal), uLight), 0.0);
    gl_FragColor = vec4(base * light, 1.0);
}
)";

constexpr auto PARTICLE_VS = R"(
attribute vec2 aCorner;
attribute vec4 aCenter;
attribute vec4 aColor;
uniform mat4 uViewProj;
uniform vec3 uRight;
uniform vec3 uUp;
varying vec2 vCorner;
varying vec4 vColor;
void main() {
    vCorner = aCorner;
    vColor = aColor;
    vec3 p = aCenter.xyz + (uRight * aCorner.x + uUp * aCorner.y) * aCenter.w;
    gl_Position = uViewProj * vec4(p, 1.0);
}
)";
constexpr auto PARTICLE_FS = R"(
varying vec2 vCorner;
varying vec4 vColor;
void main() {
    float a = vColor.a * smoothstep(1.0, 0.15, length(vCorner));
    gl_FragColor = vec4(vColor.rgb, a);
}
)";

constexpr auto BLIT_VS = R"(
attribute vec2 aPos;
attribute vec2 aUv;
uniform mat4 uTransform;
varying vec2 vUv;
void main() { vUv = aUv; gl_Position = uTransform * vec4(aPos, 0.0, 1.0); }
)";
constexpr auto BLIT_FS = R"(
uniform sampler2D uTex;
varying vec2 vUv;
void main() { gl_FragColor = vec4(texture2D(uTex, vUv).rgb, 1.0); }
)";

// --- the motion blur (Gpu::Blur): a velocity buffer drawn by the objects, then the picture smeared along it ------------------

// how far each pixel moved since the last frame, in texture units (half of NDC), stretched to the shutter (uScale) and
// packed into RGBA8 as 16 bits a component (WebGL 1 has no float targets). A teleport is no motion, but that is seen
// on the CPU (Gpu::velocities, TELEPORT): here a jump of a quarter of the screen was taken for one, and at the top
// speed with a wide lens the road near the camera goes faster: its blur was cut off along a line across the screen
const std::string VELOCITY_ENCODE = R"(
uniform float uScale;
uniform float uMax;
vec4 encode(vec2 perFrame) {
    vec2 v = perFrame * uScale;
    v = clamp(v / uMax, -1.0, 1.0) * 0.5 + 0.5;
    vec2 hi = floor(v * 255.0) / 255.0;
    return vec4(hi, (v - hi) * 255.0);
}
)";
constexpr auto VELOCITY_VS = R"(
attribute vec3 aPos;
uniform mat4 uMvp;
uniform mat4 uPrevMvp;
varying vec4 vNow;
varying vec4 vPrev;
void main() { vNow = uMvp * vec4(aPos, 1.0); vPrev = uPrevMvp * vec4(aPos, 1.0); gl_Position = vNow; }
)";
constexpr auto VELOCITY_FS = R"(
varying vec4 vNow;
varying vec4 vPrev;
void main() {
    // behind the last frame's camera: no motion to speak of
    vec2 v = vPrev.w > 0.01 ? (vNow.xy / vNow.w - vPrev.xy / vPrev.w) * 0.5 : vec2(0.0);
    gl_FragColor = encode(v);
}
)";
// the sky turns with the camera only (it is at infinity)
constexpr auto VELOCITY_SKY_FS = R"(
uniform mat4 uInvViewProj;
uniform mat4 uPrevMvp;
varying vec2 vNdc;
void main() {
    vec4 p = uInvViewProj * vec4(vNdc, 1.0, 1.0);
    vec4 q = uPrevMvp * vec4(p.xyz / p.w, 1.0);
    gl_FragColor = encode(q.w > 0.0001 ? (vNdc - q.xy / q.w) * 0.5 : vec2(0.0));
}
)";
// the picture smeared along the velocity of each pixel; a sample counts as much as it moves itself, so what stands
// still on screen (her own kart, the camera follows it) does not smear into what rushes past behind it
constexpr auto BLUR_FS = R"(
uniform sampler2D uTex;
uniform sampler2D uVel;
uniform float uMax;
varying vec2 vUv;
vec2 velocity(vec2 uv) {
    vec4 e = texture2D(uVel, uv);
    return ((e.rg + e.ba / 255.0) * 2.0 - 1.0) * uMax;
}
void main() {
    vec2 v = velocity(vUv);
    float len = length(v);
    vec3 sum = texture2D(uTex, vUv).rgb;
    if (len < 0.0004) { gl_FragColor = vec4(sum, 1.0); return; }
    float weight = 1.0;
    // a different start for neighbouring pixels: noise instead of steps
    float jitter = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
    for (int i = 0; i < 10; ++i) {
        vec2 uv = vUv + v * ((float(i) + jitter) / 10.0 - 0.5);
        float w = clamp(length(velocity(uv)) / len, 0.0, 1.0);
        sum += texture2D(uTex, uv).rgb * w;
        weight += w;
    }
    gl_FragColor = vec4(sum / weight, 1.0);
}
)";

const gl::Program::Uniform U_MVP("uMvp");
const gl::Program::Uniform U_MODEL("uModel");
const gl::Program::Uniform U_VIEW_PROJ("uViewProj");
const gl::Program::Uniform U_INV_VIEW_PROJ("uInvViewProj");
const gl::Program::Uniform U_TEX("uTex");
const gl::Program::Uniform U_EYE("uEye");
const gl::Program::Uniform U_LENGTH("uLength");
const gl::Program::Uniform U_FOG("uFog");
const gl::Program::Uniform U_TIME("uTime");
const gl::Program::Uniform U_TINT("uTint");
const gl::Program::Uniform U_LIGHT("uLight");
const gl::Program::Uniform U_RIGHT("uRight");
const gl::Program::Uniform U_UP("uUp");
const gl::Program::Uniform U_TRANSFORM("uTransform");
const gl::Program::Uniform U_PREV_MVP("uPrevMvp");
const gl::Program::Uniform U_SCALE("uScale");
const gl::Program::Uniform U_MAX("uMax");
const gl::Program::Uniform U_VEL("uVel");

// the shutter of the motion blur: the smear is the way a pixel goes in this many seconds, whatever the frame rate;
// no longer than BLUR_MAX of the screen (texture units) either way
constexpr float SHUTTER = 1.f / 90.f, BLUR_MAX = 0.1f;
/// Metres the camera or a kart may go in a frame and still be moving: past it they were put somewhere (a teleport back
/// onto the track), no motion. The fastest goes TOP_SPEED_WITH_BONUSES × MAX_FRAME ≈ 6 m.
constexpr float TELEPORT = 15;
bool jumped(glm::vec3 from, glm::vec3 to) { return glm::distance(from, to) > TELEPORT; }
const bool MOTION_BLUR = [] {
    const char* v = std::getenv("KN_MOTION_BLUR");
    return !v || *v != '0';
}();   // KN_MOTION_BLUR=0: the picture as it is (to compare)

void build(gl::Program& p, const char* vs, const char* fs, std::initializer_list<const char*> attributes) {
    p.loadBoth(vs, fs);
    uint32_t i = 0;
    for (const char* a : attributes) p.bindAttribute(i++, a);
    p.compile();
}

// --- meshes ---------------------------------------------------------------------------------------------------------------

/// A mesh being built: one array per attribute (gl::Vao keeps a buffer per attribute).
struct Mesh {
    std::vector<glm::vec3> pos, normal;
    std::vector<glm::vec2> uv;
    std::vector<glm::vec4> color;
    std::vector<uint16_t> index;

    /// The vertex at `p`; `textured`: its u,v from the top view of the kart (the livery), else no texture.
    uint16_t vertex(glm::vec3 p, glm::vec3 n, glm::vec4 c, bool textured) {
        pos.push_back(p);
        normal.push_back(n);
        uv.push_back(textured ? glm::vec2(p.x / 1.7f + 0.5f, 0.5f - p.z / 2.9f) : glm::vec2(-1));
        color.push_back(c);
        return uint16_t(pos.size() - 1);
    }
    void quad(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, glm::vec4 col, bool textured) {
        const glm::vec3 n = glm::normalize(glm::cross(b - a, d - a));
        const auto ia = vertex(a, n, col, textured), ib = vertex(b, n, col, textured), ic = vertex(c, n, col, textured),
                   id = vertex(d, n, col, textured);
        index.insert(index.end(), { ia, ib, ic, ia, ic, id });
    }
    void box(glm::vec3 c, glm::vec3 h, glm::vec4 col, bool textured, float taper = 1) {
        // `taper`: the top face is this much narrower (a wedge-ish body)
        const glm::vec3 t { h.x * taper, h.y, h.z };
        const glm::vec3 p[8] = {
            c + glm::vec3(-h.x, -h.y, -h.z), c + glm::vec3(h.x, -h.y, -h.z), c + glm::vec3(h.x, -h.y, h.z), c + glm::vec3(-h.x, -h.y, h.z),
            c + glm::vec3(-t.x, t.y, -t.z),  c + glm::vec3(t.x, t.y, -t.z),  c + glm::vec3(t.x, t.y, t.z),  c + glm::vec3(-t.x, t.y, t.z),
        };
        quad(p[4], p[7], p[6], p[5], col, textured);                // top
        quad(p[0], p[1], p[2], p[3], col * glm::vec4(0.5f, 0.5f, 0.5f, 1), false);   // bottom
        quad(p[3], p[2], p[6], p[7], col, textured);                // front
        quad(p[1], p[0], p[4], p[5], col, textured);                // back
        quad(p[0], p[3], p[7], p[4], col, textured);                // left
        quad(p[2], p[1], p[5], p[6], col, textured);                // right
    }
    /// A low-poly ball (the helmet).
    void ball(glm::vec3 c, float r, glm::vec4 col, int seg = 8, int rings = 5) {
        const auto first = uint16_t(pos.size());
        for (int i = 0; i <= rings; ++i) {
            const float v = glm::pi<float>() * float(i) / float(rings);
            for (int j = 0; j <= seg; ++j) {
                const float u = glm::two_pi<float>() * float(j) / float(seg);
                const glm::vec3 n { std::sin(v) * std::cos(u), std::cos(v), std::sin(v) * std::sin(u) };
                vertex(c + n * r, n, col, false);
            }
        }
        for (int i = 0; i < rings; ++i) {
            for (int j = 0; j < seg; ++j) {
                const auto a = uint16_t(first + i * (seg + 1) + j), b = uint16_t(a + seg + 1);
                index.insert(index.end(), { a, b, uint16_t(a + 1), uint16_t(a + 1), b, uint16_t(b + 1) });
            }
        }
    }
    /// A pyramid on its base at `c` (a cat ear on the helmet).
    void ear(glm::vec3 c, float w, float h, glm::vec4 col) {
        const glm::vec3 tip = c + glm::vec3(0, h, 0);
        const glm::vec3 b[4] = { c + glm::vec3(-w, 0, -w), c + glm::vec3(w, 0, -w), c + glm::vec3(w, 0, w), c + glm::vec3(-w, 0, w) };
        for (int i = 0; i < 4; ++i) {
            const glm::vec3 a = b[i], d = b[(i + 1) % 4];
            const glm::vec3 n = glm::normalize(glm::cross(d - a, tip - a));
            const auto ia = vertex(a, n, col, false), id = vertex(d, n, col, false), it = vertex(tip, n, col, false);
            index.insert(index.end(), { ia, id, it });
        }
    }
    /// A wheel along x: the tread and the two sides, the sides in alternating shades so the turning shows.
    void wheel(float r, float halfWidth, int seg = 12) {
        const glm::vec4 tread { 0.12f, 0.12f, 0.14f, 1 }, light { 0.85f, 0.85f, 0.9f, 1 }, dark { 0.25f, 0.25f, 0.3f, 1 };
        for (int j = 0; j < seg; ++j) {
            const float a0 = glm::two_pi<float>() * float(j) / float(seg), a1 = glm::two_pi<float>() * float(j + 1) / float(seg);
            const glm::vec3 d0 { 0, std::cos(a0), std::sin(a0) }, d1 { 0, std::cos(a1), std::sin(a1) };
            const glm::vec3 l { -halfWidth, 0, 0 }, rr { halfWidth, 0, 0 };
            quad(l + d0 * r, rr + d0 * r, rr + d1 * r, l + d1 * r, tread, false);
            const glm::vec4 side = j % 2 == 0 ? light : dark;
            for (const glm::vec3 o : { l, rr }) {
                const glm::vec3 n { o.x > 0 ? 1.f : -1.f, 0, 0 };
                const auto c = vertex(o, n, side, false), p0 = vertex(o + d0 * r, n, side, false), p1 = vertex(o + d1 * r, n, side, false);
                index.insert(index.end(), { c, p0, p1 });
            }
        }
    }
};

/// A mesh on the GPU.
struct GpuMesh {
    gl::Vao vao;
    bool lit = false;

    void upload(const Mesh& m) {
        vao.insert(0, AArrayView<glm::vec3>(m.pos), "pos");
        vao.insert(1, AArrayView<glm::vec3>(m.normal), "normal");
        vao.insert(2, AArrayView<glm::vec2>(m.uv), "uv");
        vao.insert(3, AArrayView<glm::vec4>(m.color), "color");
        vao.indices(AArrayView<uint16_t>(m.index));
        lit = true;
    }
};

/// The vertex of a flat (unlit, vertex-coloured) mesh.
struct FlatMesh {
    std::vector<glm::vec3> pos;
    std::vector<glm::vec4> color;
    std::vector<float> s;
    std::vector<uint16_t> index;

    void triangle(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec4 col) {
        const auto first = uint16_t(pos.size());
        for (const glm::vec3 p : { a, b, c }) pos.push_back(p);
        for (int i = 0; i < 3; ++i) color.push_back(col);
        s.insert(s.end(), { -1.f, -1.f, -1.f });
        index.insert(index.end(), { first, uint16_t(first + 1), uint16_t(first + 2) });
    }

    void quad(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, glm::vec4 col, std::array<float, 4> ss = { -1, -1, -1, -1 }) {
        const auto first = uint16_t(pos.size());
        for (const glm::vec3 p : { a, b, c, d }) pos.push_back(p);
        for (int i = 0; i < 4; ++i) color.push_back(col);
        s.insert(s.end(), ss.begin(), ss.end());
        index.insert(index.end(), { first, uint16_t(first + 1), uint16_t(first + 2), first, uint16_t(first + 2), uint16_t(first + 3) });
    }
    void upload(gl::Vao& vao) const {
        vao.insert(0, AArrayView<glm::vec3>(pos), "pos");
        vao.insert(1, AArrayView<glm::vec4>(color), "color");
        vao.insert(2, AArrayView<float>(s), "s");
        vao.indices(AArrayView<uint16_t>(index));
    }
};

/// A kart, wheels aside: the body painted with the texture, the cockpit, the spoiler. Model space: x right, y up, z
/// forward, the origin on the road under the middle of the kart.
Mesh kartBody() {
    Mesh m;
    const glm::vec4 white { 1, 1, 1, 1 }, black { 0.1f, 0.1f, 0.12f, 1 }, metal { 0.55f, 0.58f, 0.65f, 1 };
    m.box({ 0, 0.36f, 0.05f }, { 0.62f, 0.15f, 1.15f }, white, true, 0.85f);    // the body
    m.box({ 0, 0.3f, 1.3f }, { 0.42f, 0.09f, 0.22f }, white, true, 0.8f);       // the nose
    m.box({ 0, 0.22f, 1.55f }, { 0.8f, 0.04f, 0.12f }, white, true);            // the front wing
    m.box({ -0.72f, 0.3f, 0.0f }, { 0.12f, 0.11f, 0.45f }, white, true);       // the side pods
    m.box({ 0.72f, 0.3f, 0.0f }, { 0.12f, 0.11f, 0.45f }, white, true);
    m.box({ 0, 0.55f, -0.25f }, { 0.34f, 0.07f, 0.42f }, black, false);         // the seat
    m.box({ 0, 0.62f, 0.3f }, { 0.2f, 0.08f, 0.08f }, black, false);            // the steering column
    m.box({ -0.4f, 0.68f, -1.05f }, { 0.04f, 0.18f, 0.06f }, metal, false);     // the spoiler on two struts
    m.box({ 0.4f, 0.68f, -1.05f }, { 0.04f, 0.18f, 0.06f }, metal, false);
    m.box({ 0, 0.9f, -1.1f }, { 0.78f, 0.04f, 0.2f }, white, true);
    m.box({ -0.3f, 0.4f, -1.25f }, { 0.09f, 0.09f, 0.08f }, metal, false);      // the exhausts
    m.box({ 0.3f, 0.4f, -1.25f }, { 0.09f, 0.09f, 0.08f }, metal, false);
    return m;
}

/// The driver's helmet; Kuni's has cat ears.
Mesh helmet(bool ears) {
    Mesh m;
    const glm::vec4 shell = ears ? glm::vec4 { 0.97f, 0.96f, 1.0f, 1 } : glm::vec4 { 0.85f, 0.85f, 0.88f, 1 };
    m.ball({ 0, 0.92f, -0.2f }, 0.27f, shell);
    m.box({ 0, 0.94f, 0.03f }, { 0.2f, 0.07f, 0.06f }, { 0.08f, 0.1f, 0.2f, 1 }, false);   // the visor
    if (ears) {
        m.ear({ -0.15f, 1.12f, -0.22f }, 0.08f, 0.17f, { 0.3f, 0.32f, 0.6f, 1 });
        m.ear({ 0.15f, 1.12f, -0.22f }, 0.08f, 0.17f, { 0.3f, 0.32f, 0.6f, 1 });
    }
    return m;
}

constexpr std::array WHEELS {
    glm::vec3 { -0.74f, kart::WHEEL_RADIUS, 0.88f }, glm::vec3 { 0.74f, kart::WHEEL_RADIUS, 0.88f },     // front
    glm::vec3 { -0.76f, kart::WHEEL_RADIUS, -0.86f }, glm::vec3 { 0.76f, kart::WHEEL_RADIUS, -0.86f },   // rear
};

/// The road (kart::roadMesh): its top is the front face.
void roadMesh(const kart::Track& t, gl::Vao& vao) {
    const auto m = kart::roadMesh(t);
    vao.insert(0, AArrayView<glm::vec3>(m.pos), "pos");
    vao.insert(1, AArrayView<glm::vec2>(m.uv), "uv");
    vao.indices(AArrayView<uint16_t>(m.index));
}

/// The neon rails along both edges: a low wall each, its top glowing.
void railsMesh(const kart::Track& t, gl::Vao& vao) {
    FlatMesh m;
    const size_t n = t.samples().size();
    const float half = t.width() * 0.5f;
    constexpr float H = 0.55f, W = 0.25f;
    const glm::vec4 cyan { 0.2f, 0.95f, 1.0f, 1 }, magenta { 1.0f, 0.25f, 0.85f, 1 };
    for (size_t i = 0; i < n; ++i) {
        const float s0 = t.step() * float(i), s1 = t.step() * float(i + 1);
        for (const float side : { -1.f, 1.f }) {
            const auto col = side < 0 ? cyan : magenta;
            const float x = side * half, xo = side * (half + W);
            const std::array<float, 4> ss { s0, s1, s1, s0 };
            m.quad(t.point(s0, x, 0), t.point(s1, x, 0), t.point(s1, x, H), t.point(s0, x, H), col * glm::vec4(0.55f, 0.55f, 0.55f, 1), ss);
            m.quad(t.point(s0, x, H), t.point(s1, x, H), t.point(s1, xo, H), t.point(s0, xo, H), col, ss);
            m.quad(t.point(s0, xo, H), t.point(s1, xo, H), t.point(s1, xo, -0.4f), t.point(s0, xo, -0.4f), col * glm::vec4(0.3f, 0.3f, 0.3f, 1));
        }
    }
    m.upload(vao);
}

// --- textures ---------------------------------------------------------------------------------------------------------------

bool powerOfTwo(unsigned v) { return v != 0 && (v & (v - 1)) == 0; }

constexpr GLenum TEXTURE_MAX_ANISOTROPY = 0x84FE, MAX_TEXTURE_MAX_ANISOTROPY = 0x84FF;   // EXT_texture_filter_anisotropic
constexpr float ANISOTROPY = 16;

/// The anisotropy the textures are filtered with, 1 = none (EXT_texture_filter_anisotropic: nearly every GPU, WebGL
/// too). Without it the road far ahead, seen at a grazing angle, takes a mip level too small for its length and goes
/// soap.
float anisotropy() {
    static const float value = [] {
        if (const char* v = std::getenv("KN_ANISOTROPY"); v && std::string_view(v) == "0") return 1.f;   // to compare
        while (glGetError() != GL_NO_ERROR) {}
        GLfloat most = 1;
        glGetFloatv(MAX_TEXTURE_MAX_ANISOTROPY, &most);
        return glGetError() == GL_NO_ERROR ? std::clamp(most, 1.f, ANISOTROPY) : 1.f;
    }();
    return value;
}

/// Uploads `image` (or the plain `fallback` pixels, `side`×`side`, if there is no picture yet) and sets it up.
void upload(gl::Texture2D& tex, const _<AImage>& image, std::span<const uint32_t> fallback, unsigned side, bool repeat, bool mipmaps) {
    glm::uvec2 size { side, side };
    if (image) {
        tex.tex2D(*image);
        size = image->size();
    } else {
        tex.tex2D(AImageView(AByteBufferView(reinterpret_cast<const char*>(fallback.data()), fallback.size_bytes()), size, APixelFormat::RGBA_BYTE));
    }
    const bool pot = powerOfTwo(size.x) && powerOfTwo(size.y);   // WebGL 1: no mipmaps and no repeat otherwise
    tex.bind();
    if (repeat && pot) tex.setupRepeat();
    else tex.setupClampToEdge();
    if (mipmaps && pot) {
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        if (const float a = anisotropy(); a > 1) glTexParameterf(GL_TEXTURE_2D, TEXTURE_MAX_ANISOTROPY, a);
    } else {
        tex.setupLinear();
    }
}

/// Instanced drawing is there (WebGL 2, GLES 3, desktop GL 3.3): the sparks are one draw of one quad.
bool instancingSupported() {
    if (!glVertexAttribDivisor || !glDrawElementsInstanced) return false;
    const auto* version = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    if (!version) return false;
    return !std::strstr(version, "OpenGL ES 2") && !std::strstr(version, "WebGL 1");
}

}   // namespace

// --- GPU resources ------------------------------------------------------------------------------------------------------------

namespace {

using ColorTarget = gl::TextureRenderTarget<gl::InternalFormat::RGBA8, gl::Type::UNSIGNED_BYTE, gl::Format::RGBA>;

/// A colour texture (texel to pixel) and a depth buffer to draw into, `size` big.
struct Target {
    gl::Framebuffer fb;
    _<ColorTarget> color;

    explicit Target(glm::uvec2 size) {
        fb.setSupersamplingRatio(1);
        fb.resize(size);
        color = _new<ColorTarget>();
        fb.attach(color, GL_COLOR_ATTACHMENT0);
        color->texture().setupClampToEdge();
        color->texture().setupNearest();   // one texel to one pixel: no blur; the velocities are packed, never mixed
        fb.attach(_new<gl::RenderbufferRenderTarget<gl::InternalFormat::DEPTH_COMPONENT16>>(), GL_DEPTH_ATTACHMENT);
    }
};

/// Where a kart and its wheels are this frame (its meshes are drawn there, and the velocity pass compares it with the last).
struct KartPose {
    glm::mat4 model;
    std::array<glm::mat4, WHEELS.size()> wheels;
    bool kuni = false;
};

/// What moved, as the velocity pass needs it: the camera and the karts of a frame.
struct Motion {
    glm::mat4 vp, skyVp;
    glm::vec3 eye;
    std::vector<AOptional<KartPose>> karts;   // none: not drawn (blinking after a teleport)
    AOptional<glm::mat4> overlay;              // the turn arrows (a finger): drawn still
    bool air = false;                          // the air streaks (Gpu::air) are drawn: still too, the blur keeps them sharp
};

}   // namespace

struct RaceView::Gpu {
    /// The motion blur: none if the GPU can't (the race is drawn without it then).
    struct Blur {
        gl::Program velocity, sky, resolve;
        Target target;
        AOptional<Motion> last;

        explicit Blur(glm::uvec2 size) : target(size) {
            build(velocity, VELOCITY_VS, (VELOCITY_ENCODE + VELOCITY_FS).c_str(), { "aPos" });
            build(sky, SKY_VS, (VELOCITY_ENCODE + VELOCITY_SKY_FS).c_str(), { "aPos" });
            build(resolve, BLIT_VS, BLUR_FS, { "aPos", "aUv" });
            target.fb.bind();
            if (const auto status = glCheckFramebufferStatus(GL_FRAMEBUFFER); status != GL_FRAMEBUFFER_COMPLETE) {
                throw AException("velocity framebuffer: status {:#x}"_format(status));
            }
        }
    };


    gl::Program sky, road, flat, lit, particles, blit, ring;
    gl::Vao skyQuad, roadStrip, rails, quadVao /* the blob shadow */, arrows, air, rings, blitQuad;
    glm::uvec2 drawn {};   // the size of the frame in `fb` (a paused race shows it again, if the window is the same)
    GpuMesh body, wheel, helmetBot, helmetKuni;
    gl::Vao particleInstanced, particleExpanded;
    gl::Texture2D roadTex, skyTex, kartTex, airTex;
    std::set<AString> uploaded;   // the pictures in the textures (the rest are placeholders until they come)
    AOptional<Target> scene;
    std::unique_ptr<Blur> blur;
    bool blurTried = false;
    bool instancing = false;
    bool divisorSet = false;

    explicit Gpu(const kart::Track& track) {
        build(sky, SKY_VS, SKY_FS, { "aPos" });
        build(road, ROAD_VS, ROAD_FS, { "aPos", "aUv" });
        build(flat, FLAT_VS, FLAT_FS, { "aPos", "aColor", "aS" });
        build(lit, LIT_VS, LIT_FS, { "aPos", "aNormal", "aUv", "aColor" });
        build(particles, PARTICLE_VS, PARTICLE_FS, { "aCorner", "aCenter", "aColor" });
        build(blit, BLIT_VS, BLIT_FS, { "aPos", "aUv" });
        build(ring, RING_VS, RING_FS, { "aPos", "aUv", "aColor" });

        constexpr std::array<glm::vec2, 4> corners { glm::vec2 { -1, -1 }, glm::vec2 { 1, -1 }, glm::vec2 { 1, 1 }, glm::vec2 { -1, 1 } };
        constexpr std::array<uint16_t, 6> quadIndex { 0, 1, 2, 0, 2, 3 };
        skyQuad.insert(0, AArrayView<glm::vec2>(corners), "pos");
        skyQuad.indices(AArrayView<uint16_t>(quadIndex));
        roadMesh(track, roadStrip);
        railsMesh(track, rails);
        body.upload(kartBody());
        Mesh w;
        w.wheel(kart::WHEEL_RADIUS, 0.17f);
        wheel.upload(w);
        helmetBot.upload(helmet(false));
        helmetKuni.upload(helmet(true));
        FlatMesh shadow;
        shadow.quad({ -0.95f, 0.01f, -1.4f }, { 0.95f, 0.01f, -1.4f }, { 0.95f, 0.01f, 1.6f }, { -0.95f, 0.01f, 1.6f }, { 0, 0, 0, 0.45f });
        shadow.upload(quadVao);
        particleInstanced.insert(0, AArrayView<glm::vec2>(corners), "corner");
        particleInstanced.indices(AArrayView<uint16_t>(quadIndex));
        instancing = instancingSupported();

        // placeholders until the pictures come: a dark road with stripes, the night, a white kart
        std::vector<uint32_t> stripes(16 * 16);
        for (size_t i = 0; i < stripes.size(); ++i) stripes[i] = (i / 16) % 8 < 1 ? 0xFFFFE070u : 0xFF402018u;
        const std::array<uint32_t, 1> night { 0xFF180806u }, white { 0xFFFFFFFFu };
        upload(roadTex, nullptr, stripes, 16, true, true);
        upload(skyTex, nullptr, night, 1, false, false);
        upload(kartTex, nullptr, white, 1, false, false);
        upload(airTex, nullptr, white, 1, true, false);
    }

    /// The pictures that have come since: into the textures.
    void refresh(const ImageCache& images, const RaceArgs& args) {
        const auto take = [&](const Ref<Image>& ref, gl::Texture2D& tex, bool repeat, bool mipmaps) {
            if (!ref) return;
            const auto key = ImageCache::key(AString(ref->id), Tone::NONE);
            if (uploaded.contains(key)) return;
            const auto* e = images.peek(key);
            if (!e || !e->image) return;
            upload(tex, e->image, {}, 0, repeat, mipmaps);
            uploaded.insert(key);
        };
        take(args.road, roadTex, true, true);
        take(args.sky, skyTex, false, false);
        take(args.kart, kartTex, false, true);
        take(args.air, airTex, true, true);
    }

    /// The offscreen targets `size` big; created on the first call. The motion blur is tried once: if its framebuffer or
    /// shaders fail, the race goes on without it.
    void target(glm::uvec2 size) {
        if (!scene) scene.emplace(size);
        else scene->fb.resize(size);
        if (blur) {
            blur->target.fb.resize(size);
            return;
        }
        if (!MOTION_BLUR || std::exchange(blurTried, true)) return;
        try {
            blur = std::make_unique<Blur>(size);
        } catch (const AException& e) {
            ALogger::warn(LOG_TAG) << "no motion blur: " << e;
        }
    }

    /// The velocity of every pixel of `now` against the last frame (`seconds` ago) into the blur's target; the
    /// viewport is the scene's.
    void velocities(const Motion& now, float seconds) {
        auto& b = *blur;
        // after a hitch (or the first frame) there is no last frame to compare with: nothing moved
        // a teleport of the camera (hers): the whole picture jumped, nothing moved either
        const Motion& was = b.last && seconds <= MAX_FRAME && !jumped(b.last->eye, now.eye) ? *b.last : now;
        b.target.fb.bind();
        glDisable(GL_BLEND);   // the velocities are written as they are
        glDepthMask(GL_TRUE);
        glClearColor(127.f / 255, 127.f / 255, 0.5f, 0.5f);   // encode(0)
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        const float scale = SHUTTER / std::max(seconds, 0.001f);

        glDisable(GL_DEPTH_TEST);
        b.sky.use();
        b.sky.set(U_SCALE, scale);
        b.sky.set(U_MAX, BLUR_MAX);
        b.sky.set(U_INV_VIEW_PROJ, glm::inverse(now.skyVp));
        b.sky.set(U_PREV_MVP, was.skyVp);
        skyQuad.drawElements();

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        b.velocity.use();
        b.velocity.set(U_SCALE, scale);
        b.velocity.set(U_MAX, BLUR_MAX);
        const auto draw = [&](gl::Vao& vao, const glm::mat4& m, const glm::mat4& was) {
            b.velocity.set(U_MVP, m);
            b.velocity.set(U_PREV_MVP, was);
            vao.drawElements();
        };
        draw(roadStrip, now.vp, was.vp);
        draw(rails, now.vp, was.vp);
        for (size_t i = 0; i < now.karts.size(); ++i) {
            if (!now.karts[i]) continue;
            const auto& k = *now.karts[i];
            const bool moved = i < was.karts.size() && was.karts[i] && !jumped(glm::vec3(was.karts[i]->model[3]), glm::vec3(k.model[3]));
            const auto& p = moved ? *was.karts[i] : k;
            draw(body.vao, now.vp * k.model, was.vp * p.model);
            draw((k.kuni ? helmetKuni : helmetBot).vao, now.vp * k.model, was.vp * p.model);
            for (size_t w = 0; w < k.wheels.size(); ++w) draw(wheel.vao, now.vp * k.wheels[w], was.vp * p.wheels[w]);
        }
        // the air streaks stand still for the blur: it neither smears them nor drags them over what is around (a sample
        // counts as much as it moves): sharp as if laid over the blurred picture, but still behind the walls and the
        // karts (author, 2026-11-24: the blur smeared them)
        if (now.air) {
            glDepthMask(GL_FALSE);
            draw(air, now.vp, now.vp);
            glDepthMask(GL_TRUE);
        }
        if (now.overlay) {
            glDisable(GL_DEPTH_TEST);
            draw(arrows, *now.overlay, *now.overlay);
        }
        glEnable(GL_BLEND);
        b.last = now;
    }
};

// --- the view -------------------------------------------------------------------------------------------------------------------

RaceView::RaceView(RaceArgs args, AStringView fontFile, _<Audio> audio, bool touch, std::function<void(kart::Result)> onDone)
    : mArgs(std::move(args)), mAudio(std::move(audio)), mOnDone(std::move(onDone)),
      mRace(kart::spaceTrack(), { .laps = mArgs.laps }), mTouch(touch), mEngine(_new<EngineVoice>()) {
    mFont.font = layout::loadFont(fontFile);
    mFont.fontRendering = FontRendering::ANTIALIASING;
    mFont.align = ATextAlign::LEFT;
    mMono = mFont;
    mMono.font = layout::loadFont(layout::MONOSPACE_FONT);
    mImages.onLoaded = [this] { redraw(); };
    std::set<AString> keys;
    for (const auto& image : { mArgs.road, mArgs.sky, mArgs.kart, mArgs.air }) {
        if (image) keys.insert(ImageCache::key(AString(image->id), Tone::NONE));
    }
    mImages.request(keys);
}

RaceView::~RaceView() {
    if (mAudio) mAudio->stream(nullptr);
}

AString RaceView::phaseName() const {
    switch (mPhase) {
        case Phase::FADE_IN: return "fade_in";
        case Phase::COUNTDOWN: return "countdown";
        case Phase::RACE: return "race";
        case Phase::FINISH: return "finish";
        case Phase::FADE_OUT: return "fade_out";
        case Phase::DONE: return "done";
    }
    return {};
}

bool RaceView::covers() const {
    // the first half of the fade-in darkens the page under the view; from black on, nothing of it is seen
    return mPhase != Phase::FADE_IN || phaseTime() >= FADE;
}

void RaceView::setPhase(Phase p) {
    mPhase = p;
    mPhaseStart = Clock::now();
    redraw();
}

float RaceView::phaseTime() const { return secs(Clock::now() - mPhaseStart); }

float RaceView::random(float from, float to) { return std::uniform_real_distribution<float>(from, to)(mRng); }

void RaceView::setPaused(bool paused) {
    if (paused) {
        if (!mPausedAt) mPausedAt = Clock::now();
        mEngine->volume = 0;
        return;
    }
    if (!mPausedAt) return;
    const auto away = Clock::now() - *std::exchange(mPausedAt, {});
    mPhaseStart += away;
    mLastFrame = Clock::now();
    redraw();
}

void RaceView::finish(kart::Result result) {
    if (mPhase == Phase::FADE_OUT || mPhase == Phase::DONE) return;
    mForced = result;
    setPhase(Phase::FADE_OUT);
}

kart::Result RaceView::result() const {
    if (mForced) return *mForced;
    return kart::result(mRace.place(kart::Race::PLAYER), unsigned(mRace.cars().size()), mFrames, mSeconds, mTopSpeed);
}

// --- input -------------------------------------------------------------------------------------------------------------------

void RaceView::onPointerPressed(const APointerPressedEvent& event) {
    AView::onPointerPressed(event);
    focus();
    if (!event.pointerIndex.isFinger()) {
        mTouch = false;   // a mouse: a computer, the keys drive
        return;
    }
    mTouch = true;
    std::erase_if(mFingers, [&](const Finger& f) { return f.index == event.pointerIndex; });
    mFingers.push_back({ .index = event.pointerIndex, .x = event.position.x });
}

void RaceView::onPointerReleased(const APointerReleasedEvent& event) {
    AView::onPointerReleased(event);
    std::erase_if(mFingers, [&](const Finger& f) { return f.index == event.pointerIndex; });
}

void RaceView::onPointerMove(glm::vec2 pos, const APointerMoveEvent& event) {
    AView::onPointerMove(pos, event);
    for (auto& f : mFingers) {
        if (f.index == event.pointerIndex) f.x = pos.x;
    }
}

// the keys come from the view's own events: AInput::isKeyDown asks the X server (XQueryKeymap, a round trip to
// XWayland) every time, 8+ times a frame
bool RaceView::held(AInput::Key key) const { return mHeld.contains(key); }

void RaceView::onKeyUp(AInput::Key key) {
    AView::onKeyUp(key);
    mHeld.erase(key);
}

void RaceView::onFocusLost() {
    AView::onFocusLost();
    mHeld.clear();   // the key-up goes elsewhere (the game menu): no gas stuck on
}

void RaceView::onKeyDown(AInput::Key key) {
    AView::onKeyDown(key);
    mHeld.insert(key);
    if (key != AInput::ESCAPE) mTouch = false;
}

float RaceView::steerInput() const {
    if (mTouch) {
        // a finger on the left half steers left, on the right half right; both: straight
        const float half = getSize().x * 0.5f;
        const bool left = std::ranges::any_of(mFingers, [&](const Finger& f) { return f.x < half; });
        const bool right = std::ranges::any_of(mFingers, [&](const Finger& f) { return f.x >= half; });
        return float(right) - float(left);
    }
    const bool left = held(AInput::A) || held(AInput::LEFT);
    const bool right = held(AInput::D) || held(AInput::RIGHT);
    return float(right) - float(left);
}

kart::Controls RaceView::controls() const {
    if (mTouch) return { .steer = steerInput(), .throttle = 1 };   // a phone: the kart drives on by itself
    const bool gas = held(AInput::W) || held(AInput::UP);
    const bool brake = held(AInput::S) || held(AInput::DOWN);
    return { .steer = steerInput(), .throttle = gas ? 1.f : 0.f, .brake = brake ? 1.f : 0.f };
}

// --- the game -------------------------------------------------------------------------------------------------------------------

void RaceView::update(float dt) {
    mSoundCooldown = std::max(0.f, mSoundCooldown - dt);
    mTeleportFlash = std::max(0.f, mTeleportFlash - dt);
    switch (mPhase) {
        case Phase::FADE_IN:
            if (phaseTime() >= FADE * 2) {
                setPhase(Phase::COUNTDOWN);
                mCountdownShown = 4;
                if (mAudio) mAudio->stream(makeEngineStream(mEngine));
            }
            break;
        case Phase::COUNTDOWN: {
            const int left = int(std::ceil(COUNTDOWN - phaseTime()));
            if (left < mCountdownShown && left > 0) {
                mCountdownShown = left;
                if (mAudio) mAudio->sound("race_beep");
            }
            const float gas = mTouch ? 0.f : controls().throttle;
            mRace.rev(dt, gas);
            for (const auto& c : mRace.cars()) spawnSmoke(c, c.rpm * 0.15f);
            if (phaseTime() >= COUNTDOWN) {
                setPhase(Phase::RACE);
                if (mAudio) mAudio->sound("race_go");
            }
            break;
        }
        case Phase::RACE:
            stepRace(dt);
            if (mRace.over()) {
                setPhase(Phase::FINISH);
                if (mAudio) mAudio->sound("race_finish");
            }
            break;
        case Phase::FINISH:
            stepRace(dt);
            if (phaseTime() >= FINISH_CARD) setPhase(Phase::FADE_OUT);
            break;
        case Phase::FADE_OUT:
            stepRace(dt);
            mEngine->volume = std::max(0.f, 1.f - phaseTime() / FADE);
            break;
        case Phase::DONE: break;
    }
    // what the speedometer showed counts, the seconds after the line too (she drives on under the finish card)
    if (mPhase == Phase::RACE || mPhase == Phase::FINISH || mPhase == Phase::FADE_OUT)
        mTopSpeed = std::max(mTopSpeed, mRace.player().speed);
    if (onFast && std::round(mRace.player().speed * KMH) >= kart::FAST_KMH) {
        // not from inside our own step: the card is a view of the window
        getThread()->enqueue([fast = std::exchange(onFast, nullptr)] { fast(); });
    }
    updateParticles(dt);
    updateStreaks(dt);
    updateRings(dt);
    updateCamera(dt);

    const auto& p = mRace.player();
    mEngine->slide = mPhase == Phase::RACE ? p.slide : 0.f;
    mEngine->wind = rush();
    if (mPhase != Phase::FADE_OUT && mPhase != Phase::DONE) mEngine->volume = 1;
    updateEars();
}

RaceView::Heard RaceView::heard(glm::vec3 at) const {
    const glm::vec3 forward = glm::normalize(mCamera.target - mCamera.pos);
    const glm::vec3 right = glm::normalize(glm::cross(forward, mCamera.up));
    const glm::vec3 to = at - mCamera.pos;
    const float distance = glm::length(to);
    if (distance < 1e-3f) return { .distance = distance };
    const glm::vec3 dir = to / distance;
    const float fade = std::clamp((HEAR_FAR - distance) / (HEAR_FAR * 0.3f), 0.f, 1.f);   // the last 30 %: out
    return {
        .pan = std::clamp(glm::dot(dir, right), -1.f, 1.f),
        .gain = std::min(1.f, HEAR_NEAR / distance) * fade,
        .behind = std::clamp(-glm::dot(dir, forward), 0.f, 1.f),
        .distance = distance,
    };
}

void RaceView::updateEars() {
    const auto& cars = mRace.cars();
    const auto& t = mRace.track();
    // where a car is and how fast it goes in the world: its speed along its heading, the track's way turned by its yaw
    const auto motion = [&](const kart::Car& car) {
        const auto f = t.at(car.s);
        const glm::vec3 heading = f.forward * std::cos(car.yaw) + f.right * std::sin(car.yaw);
        return std::pair { t.point(car.s, car.x, 0.4f), heading * car.speed };
    };
    const auto [her, herVelocity] = motion(shown(kart::Race::PLAYER));
    for (size_t i = 0; i < mEngine->karts.size(); ++i) {
        auto& ear = mEngine->karts[i];
        if (i >= cars.size()) {
            ear.gain = 0;
            continue;
        }
        const auto car = shown(i);
        ear.rpm = car.rpm;
        if (i == kart::Race::PLAYER) {
            // her own engine: she sits in it, so it is full, in the middle and never shifted; the camera lagging in a turn
            // must not swing it (and its tyres) from ear to ear
            ear.gas = mPhase == Phase::RACE ? controls().throttle : car.rpm;
            ear.gain = 1;
            ear.pan = 0;
            ear.behind = 0;
            ear.pitch = 1;
            continue;
        }
        const auto [at, velocity] = motion(car);
        const auto h = heard(at);
        // the Doppler shift by how fast it comes closer to her, not by its own speed: a bot going as fast as she does is
        // heard at its own pitch, one overtaking her goes up, then down as it pulls away (the camera rides with her)
        const glm::vec3 toHer = her - at;
        const float apart = glm::length(toHer);
        const float approach = apart > 1e-3f ? glm::dot(velocity - herVelocity, toHer / apart) : 0.f;
        ear.gas = car.rpm;
        ear.gain = h.gain * BOT_GAIN;
        ear.pan = h.pan;
        ear.behind = h.behind;
        ear.pitch = std::clamp(DOPPLER_SOUND_SPEED / std::max(1.f, DOPPLER_SOUND_SPEED - approach), DOPPLER_PITCH.first, DOPPLER_PITCH.second);
    }
}

void RaceView::stepRace(float dt) {
    mStepDebt += dt;
    const auto in = controls();
    while (mStepDebt >= kart::Race::STEP) {
        mStepDebt -= kart::Race::STEP;
        mStepBefore = mRace.cars();
        mRace.step(kart::Race::STEP, in);
    }
    // the smoke of the start: from under the rear wheels while the karts are slow and the gas is down
    for (const auto& c : mRace.cars()) {
        if (c.speed < 18) spawnSmoke(c, (1.f - c.speed / 18.f) * (mPhase == Phase::RACE && phaseTime() < 2.5f ? 1.f : 0.25f));
        spawnSmoke(c, c.slide);   // and from sliding tyres, run wide in a turn
    }
    for (const auto& hit : mRace.takeHits()) {
        spawnSparks(hit);
        if (mSoundCooldown > 0 || !mAudio) continue;
        // heard from where it was: her kart into the left wall in the left ear, the bots knocking ahead quieter
        const bool mine = hit.car == kart::Race::PLAYER || hit.other == kart::Race::PLAYER;
        const auto h = heard(mRace.track().point(hit.s, hit.x, 0.4f));
        const float gain = mine ? 1.f : h.gain * BOT_GAIN;
        if (gain < 0.08f) continue;
        mAudio->sound(hit.strength > 7 ? "race_crash" : "race_bump", { .pan = h.pan, .gain = gain });
        mSoundCooldown = 0.18f;
    }
    if (mRace.takeTeleport()) {
        mTeleportFlash = 0.5f;
        if (mAudio) mAudio->sound("race_warp");
    }
}

kart::Car RaceView::shown(size_t i) const {
    auto c = mRace.cars()[i];
    if (i >= mStepBefore.size()) return c;   // not stepped yet: on the grid
    const auto& b = mStepBefore[i];
    if (std::abs(c.s - b.s) > 5) return c;   // put back on the track: no sliding there
    const float k = std::clamp(mStepDebt / kart::Race::STEP, 0.f, 1.f);
    // one step behind the race at most (8 ms): the price of a smooth picture
    c.s = glm::mix(b.s, c.s, k);
    c.x = glm::mix(b.x, c.x, k);
    c.yaw = glm::mix(b.yaw, c.yaw, k);
    c.speed = glm::mix(b.speed, c.speed, k);
    c.steer = glm::mix(b.steer, c.steer, k);
    c.wheelTurn = glm::mix(b.wheelTurn, c.wheelTurn, k);
    return c;
}

void RaceView::spawnSmoke(const kart::Car& car, float amount) {
    if (amount <= 0.02f || mParticles.size() >= MAX_PARTICLES) return;
    if (random(0, 1) > amount) return;
    const auto& t = mRace.track();
    const auto f = t.at(car.s);
    const float side = random(0, 1) < 0.5f ? -0.75f : 0.75f;
    const glm::vec3 heading = f.forward * std::cos(car.yaw) + f.right * std::sin(car.yaw);
    const glm::vec3 right = glm::cross(heading, f.up);
    const glm::vec3 at = t.point(car.s, car.x, 0.2f) - heading * 0.95f + right * side;
    const float shade = random(0.55f, 0.8f);
    mParticles.push_back({ .pos = at,
                           .vel = f.up * random(0.6f, 1.6f) - heading * random(1.f, 3.f) + right * random(-0.8f, 0.8f),
                           .color = { shade, shade, shade * 1.05f, 0.42f },
                           .size = random(0.3f, 0.5f),
                           .grow = random(0.9f, 1.6f),
                           .maxLife = random(0.8f, 1.4f),
                           .spark = false });
}

void RaceView::spawnSparks(const kart::Hit& hit) {
    const auto& t = mRace.track();
    const auto f = t.at(hit.s);
    const glm::vec3 at = t.point(hit.s, hit.x, 0.45f);
    const int count = std::clamp(int(hit.strength * 3.f), 8, 40);
    for (int i = 0; i < count && mParticles.size() < MAX_PARTICLES; ++i) {
        const glm::vec3 dir = glm::normalize(f.forward * random(-0.4f, 1.f) + f.right * random(-1.f, 1.f) + f.up * random(0.2f, 1.2f));
        const float warm = random(0.f, 1.f);
        mParticles.push_back({ .pos = at,
                               .vel = dir * random(4.f, 6.f + hit.strength) + f.forward * mRace.cars()[hit.car].speed * 0.6f,
                               .color = { 1.f, 0.55f + 0.4f * warm, 0.15f + 0.5f * warm, 1.f },
                               .size = random(0.06f, 0.14f),
                               .grow = 0,
                               .maxLife = random(0.25f, 0.6f),
                               .spark = true });
    }
}

float RaceView::rush() const {
    if (mPhase != Phase::RACE && mPhase != Phase::FINISH) return 0;
    return glm::clamp((mRace.player().speed * KMH - RUSH_FROM) / (RUSH_FULL - RUSH_FROM), 0.f, 1.f);
}

void RaceView::updateStreaks(float dt) {
    const glm::vec3 eye = mCamera.pos;
    const glm::vec3 ahead = glm::normalize(mCamera.target - mCamera.pos);
    for (auto& st : mStreaks) st.pos += st.wind * dt;
    // gone behind the camera
    std::erase_if(mStreaks, [&](const Streak& st) { return glm::dot(st.pos - eye, ahead) < -1.f; });
    const auto wanted = size_t(rush() * float(MAX_STREAKS));
    if (mStreaks.size() >= wanted) return;
    const glm::vec3 right = glm::normalize(glm::cross(ahead, mCamera.up));
    const glm::vec3 up = glm::cross(right, ahead);
    const float speed = mRace.player().speed;
    // a few a frame, far ahead: they come at the camera out of the distance, not appear around it
    for (int i = 0; i < 6 && mStreaks.size() < wanted; ++i) {
        // left, right or above the camera (below it is the road), not into its face
        constexpr std::array SIDES { 0.f, glm::pi<float>(), glm::half_pi<float>() };
        const float a = SIDES[size_t(random(0, float(SIDES.size()))) % SIDES.size()] + random(-AIR_SPREAD, AIR_SPREAD);
        const float r = random(AIR_HOLE, AIR_RADIUS);
        mStreaks.push_back({ .pos = eye + ahead * random(AIR_NEAR, AIR_FAR) + (right * std::cos(a) + up * std::sin(a)) * r,
                             .wind = -ahead * speed * AIR_WIND,
                             .width = random(0.015f, 0.04f) });
    }
}

void RaceView::updateRings(float dt) {
    for (auto& r : mRings) r.age += dt;
    std::erase_if(mRings, [](const Ring& r) { return r.age > RING_LIFE; });
    const auto& p = mRace.player();
    if (!p.drafting || p.draft < RING_FROM_DRAFT || (mPhase != Phase::RACE && mPhase != Phase::FINISH)) {
        mRingClock = 0;
        return;
    }
    if ((mRingClock -= dt) > 0) return;
    mRingClock = RING_EVERY;
    const auto& ahead = mRace.cars()[*p.drafting];
    mRings.push_back({ .s = ahead.s - kart::CAR_HALF_LENGTH, .x = ahead.x, .phase = random(0, 1) });
}

void RaceView::updateParticles(float dt) {
    const auto& t = mRace.track();
    for (auto& p : mParticles) {
        p.life += dt;
        p.pos += p.vel * dt;
        if (p.spark) {
            // they fall towards the road, wherever its «down» is (the loop)
            p.vel -= t.at(mRace.player().s).up * 14.f * dt;
            p.vel *= 1.f - 1.5f * dt;
        } else {
            p.vel *= 1.f - 2.f * dt;
            p.size += p.grow * dt;
        }
    }
    std::erase_if(mParticles, [](const Particle& p) { return p.life >= p.maxLife; });
}

namespace {
/// The camera by speed: standing it sits close behind the kart with a narrow lens, the faster the further back it
/// falls and the wider the lens gets: the speed is felt (0..1 of kart::TOP_SPEED). The lens as wide as the first
/// version and then some (52° → 115°), the pull-back a little past it (4.3 → 7.35 m, 1.8 → 2.7 m); a dolly zoom
/// (closer, 92°) lost the pull-back, half of the first one was too little (author, 2026-11-24).
struct CameraBySpeed {
    float back, height, fovY;   // metres behind the kart and over the road; degrees, vertical
};
constexpr CameraBySpeed CAMERA_STILL { .back = 4.3f, .height = 1.8f, .fovY = 52.f };
constexpr CameraBySpeed CAMERA_TOP { .back = 7.35f, .height = 2.7f, .fovY = 125.f };

/// 0..1 of the way from CAMERA_STILL to CAMERA_TOP at `speed` m/s: the top is the speed in an air pocket. One for the
/// lens and the distance alike: the lens went by kart::TOP_SPEED, the distance by this, and the two parted.
constexpr float cameraShare(float speed) { return std::clamp(speed / kart::TOP_SPEED_WITH_BONUSES, 0.f, 1.f); }

constexpr CameraBySpeed cameraBySpeed(float speed) {
    const float k = cameraShare(speed);
    const auto mix = [k](float a, float b) { return a + (b - a) * k; };
    return { .back = mix(CAMERA_STILL.back, CAMERA_TOP.back),
             .height = mix(CAMERA_STILL.height, CAMERA_TOP.height),
             .fovY = mix(CAMERA_STILL.fovY, CAMERA_TOP.fovY) };
}
}   // namespace

void RaceView::updateCamera(float dt) {
    const auto car = shown(kart::Race::PLAYER);
    const auto cam = cameraBySpeed(mRace.player().speed);
    const auto& t = mRace.track();
    const auto f = t.at(car.s);
    // the camera looks the way the track goes, a little the way the kart is turned
    const float look = std::clamp(car.yaw, -0.5f, 0.5f) * 0.6f;
    const glm::vec3 heading = f.forward * std::cos(look) + f.right * std::sin(look);
    const glm::vec3 at = t.point(car.s, car.x);
    const glm::vec3 pos = at - heading * cam.back + f.up * cam.height;
    const glm::vec3 target = at + heading * 4.f + f.up * 0.9f;
    // smoothed relative to the kart, not in the world: a world lag of 1/9 s put the camera v/9 further back (5-6 m at
    // the top speed), and the speed was felt as the camera falling behind, not as speed (author, 2026-11-23)
    const float k = mCamera.placed ? 1.f - std::exp(-dt * 9.f) : 1.f;
    mCamera.offset = glm::mix(mCamera.offset, pos - at, k);
    mCamera.aim = glm::mix(mCamera.aim, target - at, k);
    mCamera.pos = at + mCamera.offset;
    mCamera.target = at + mCamera.aim;
    mCamera.up = glm::normalize(glm::mix(mCamera.up, f.up, mCamera.placed ? 1.f - std::exp(-dt * 6.f) : 1.f));
    mCamera.placed = true;
}

glm::mat4 RaceView::shake(float time) const {
    // over 140 km/h (rush) the camera trembles a little: a sum of sines out of step, smooth noise, no random jumps;
    // still on pause (the time is not looked at then: the frame is frozen)
    const float on = rush();
    if (on <= 0) return glm::mat4(1);
    const auto wave = [&](float a, float b, float c) { return std::sin(time * a) * 0.5f + std::sin(time * b + 1.3f) * 0.3f + std::sin(time * c + 2.1f) * 0.2f; };
    const float amount = on * SHAKE;
    const glm::vec3 offset { wave(31, 47, 73), wave(37, 53, 89), 0 };
    // a view-space nudge: up/down, left/right, a hint of roll
    return glm::translate(glm::mat4(1), offset * amount) * glm::rotate(glm::mat4(1), wave(23, 41, 67) * amount * SHAKE_ROLL, glm::vec3(0, 0, 1));
}

// --- drawing --------------------------------------------------------------------------------------------------------------------

void RaceView::keepDrawing() {
    // a redraw() from inside render() is lost: the containers above are still drawing this frame and clear their flag
    // after us, so it only came through while something else (the manga page under the race) kept the window busy.
    // Asked for after the frame, it always comes: the minigame draws every frame, paused or not.
    getThread()->enqueue([self = weak_from_this()] {
        if (auto v = std::static_pointer_cast<RaceView>(self.lock())) {
            v->mFrameLogPosted = Clock::now();   // KN_FRAME_LOG: the window is through with the frame (swapped)
            v->redraw();
        }
    });
}

void RaceView::render(ARenderContext ctx) {
    AView::render(ctx);
    // on pause nothing moves: no next frame is asked for, a redraw of the window shows the last picture (drawScene)
    if (!mPausedAt) keepDrawing();
    if (const bool c = covers(); c != mCovers) {
        mCovers = c;
        // not from inside the render: it changes what the window draws
        getThread()->enqueue([self = weak_from_this(), c] {
            if (auto v = std::static_pointer_cast<RaceView>(self.lock()); v && v->onCovers) v->onCovers(c);
        });
    }
    auto& render = ctx.render;
    const glm::vec2 view = getSize();
    const auto now = Clock::now();
    const float real = secs(now - mLastFrame);
    mLastFrame = now;

    if (!mPausedAt) {
        if (!mCamera.placed) updateCamera(0);
        update(std::min(real, MAX_FRAME));
    }
    const auto updated = Clock::now();
    if (mPhase == Phase::FADE_IN && phaseTime() < FADE) {
        // the manga page is under this view: it goes dark
        render.rectangle(ASolidBrush { AColor(0, 0, 0, phaseTime() / FADE) }, { 0, 0 }, view);
        return;
    }
    if (!mPausedAt && mPhase != Phase::DONE) {
        ++mFrames;
        mSeconds += real;
        ++mFps.frames;
        mFps.seconds += real;
        if (mFps.seconds >= 0.5f) {
            mFps.shown = unsigned(std::lround(float(mFps.frames) / mFps.seconds));
            mFps = { .shown = mFps.shown };
        }
    }

    mFrameSeconds = real;
    drawScene(render, view);
    const auto drawn = Clock::now();
    drawHud(render, view);
    if (FRAME_LOG) {
        // KN_FRAME_LOG=1: one line a frame, µs. `since` is the wall clock from the start of the last frame of the race
        // to this one: what it took is ours (update + scene + hud, CPU only: the GPU runs behind), the rest is the
        // window's (the views around, the swap, the wait for the display)
        const auto us = [](Clock::duration d) { return std::chrono::duration_cast<std::chrono::microseconds>(d).count(); };
        // `swap`: from the end of our last render to the window being done with that frame; `loop`: from then to this
        // render (the event loop, the other views before us)
        ALogger::info(LOG_TAG) << "frame {} since {} update {} scene {} hud {} swap {} loop {}"_format(
            mFrames, us(now - mFrameLogLast), us(updated - now), us(drawn - updated), us(Clock::now() - drawn),
            us(mFrameLogPosted - mFrameLogEnd), us(now - mFrameLogPosted));
        mFrameLogLast = now;
        mFrameLogEnd = Clock::now();
    }

    float black = 0;
    if (mPhase == Phase::FADE_IN) black = 1.f - (phaseTime() - FADE) / FADE;
    if (mPhase == Phase::FADE_OUT || mPhase == Phase::DONE) black = phaseTime() / FADE;
    if (black > 0) render.rectangle(ASolidBrush { AColor(0, 0, 0, glm::clamp(black, 0.f, 1.f)) }, { 0, 0 }, view);

    if (mPhase == Phase::FADE_OUT && !mPausedAt && phaseTime() >= FADE) {
        mPhase = Phase::DONE;
        if (mAudio) mAudio->stream(nullptr);
        if (!std::exchange(mDoneCalled, true)) {
            // not from inside our own render: the callback replaces this overlay
            getThread()->enqueue([done = mOnDone, r = result()] { done(r); });
        }
    }
}

void RaceView::drawScene(IRenderer& render, glm::vec2 view) {
    if (mGpuFailed || view.x < 1 || view.y < 1) {
        render.rectangle(ASolidBrush { AColor(SPACE.r, SPACE.g, SPACE.b) }, { 0, 0 }, view);
        return;
    }
    // pixel for pixel with the window (getSize() is in pixels): the picture is copied, never stretched
    const glm::uvec2 size = glm::max(glm::uvec2(glm::round(view)), glm::uvec2(1));

    // the 3D goes into our own framebuffer; whatever the renderer had bound comes back after
    auto* previous = gl::Framebuffer::current();
    std::array<GLint, 4> viewport {};
    glGetIntegerv(GL_VIEWPORT, viewport.data());
    const bool scissor = glIsEnabled(GL_SCISSOR_TEST);
    const bool stencil = glIsEnabled(GL_STENCIL_TEST);
    AUI_DEFER {
        if (previous) previous->bind();
        else gl::Framebuffer::unbind();
        glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
        if (scissor) glEnable(GL_SCISSOR_TEST);
        if (stencil) glEnable(GL_STENCIL_TEST);
        glDisable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);
        render.setBlending(Blending::NORMAL);
    };
    try {
        if (!mGpu) mGpu = std::make_unique<Gpu>(mRace.track());
        mGpu->target(size);
    } catch (const AException& e) {
        ALogger::err(LOG_TAG) << "no 3D for the race: " << e;
        mGpuFailed = true;
        mGpu.reset();
        return;
    }
    auto& g = *mGpu;
    if (mPausedAt && g.drawn == size) {
        // frozen under the game menu: the framebuffer keeps the frame the pause came on
        blitScene(render, view);
        return;
    }
    g.refresh(mImages, mArgs);
    g.drawn = size;
    g.scene->fb.bind();
    glViewport(0, 0, GLsizei(size.x), GLsizei(size.y));
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_STENCIL_TEST);
    glDepthMask(GL_TRUE);
    glClearColor(SPACE.r, SPACE.g, SPACE.b, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // the camera: wider when fast (cameraBySpeed); on a tall phone screen at least 65° across standing, 85° at the top
    // speed: it widens there too. At most MAX_FOV_Y: 180° is no lens at all
    constexpr float MAX_FOV_Y = 170;
    const float aspect = float(size.x) / float(size.y);
    const float speed = mRace.player().speed;
    const float minAcross = glm::radians(65.f + 20.f * cameraShare(speed));
    float fovY = glm::radians(cameraBySpeed(speed).fovY);
    fovY = std::min(std::max(fovY, 2.f * std::atan(std::tan(minAcross * 0.5f) / aspect)), glm::radians(MAX_FOV_Y));
    const glm::mat4 proj = glm::perspective(fovY, aspect, 0.3f, 3000.f);
    // seconds of this view, not of the clock's epoch: a float of the uptime (days) steps by tens of milliseconds
    const float time = secs(Clock::now() - mBorn);
    const glm::mat4 viewM = shake(time) * glm::lookAt(mCamera.pos, mCamera.target, mCamera.up);
    const glm::mat4 vp = proj * viewM;

    // the sky: behind everything
    glDisable(GL_DEPTH_TEST);
    render.setBlending(Blending::NORMAL);
    g.sky.use();
    g.sky.set(U_INV_VIEW_PROJ, glm::inverse(proj * glm::mat4(glm::mat3(viewM))));
    g.sky.set(U_TEX, 0);
    g.skyTex.bind(0);
    g.skyQuad.drawElements();

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    g.road.use();
    g.road.set(U_VIEW_PROJ, vp);
    g.road.set(U_EYE, mCamera.pos);
    g.road.set(U_LENGTH, mRace.track().length());
    g.road.set(U_FOG, SPACE);
    g.road.set(U_TEX, 0);
    g.roadTex.bind(0);
    g.roadStrip.drawElements();

    g.flat.use();
    g.flat.set(U_MVP, vp);
    g.flat.set(U_TIME, std::fmod(time, 1000.f));
    g.rails.drawElements();

    // the karts
    const auto& t = mRace.track();
    Motion motion { .vp = vp, .skyVp = proj * glm::mat4(glm::mat3(viewM)), .eye = mCamera.pos, .karts = std::vector<AOptional<KartPose>>(mRace.cars().size()) };
    for (size_t i = 0; i < mRace.cars().size(); ++i) {
        const auto c = shown(i);
        if (c.ghostFor > 0 && std::fmod(c.ghostFor, 0.2f) < 0.1f) continue;   // blinking after a teleport
        const auto f = t.at(c.s);
        const glm::vec3 heading = f.forward * std::cos(c.yaw) + f.right * std::sin(c.yaw);
        const glm::vec3 right = glm::cross(heading, f.up);
        glm::mat4 model(1);
        model[0] = glm::vec4(right, 0);
        model[1] = glm::vec4(f.up, 0);
        model[2] = glm::vec4(heading, 0);
        model[3] = glm::vec4(t.point(c.s, c.x, 0.02f), 1);
        // a little body roll into the turn
        model = model * glm::rotate(glm::mat4(1), c.steer * 0.06f * std::min(1.f, c.speed / 20.f), glm::vec3(0, 0, 1));

        // the blob shadow
        glDepthMask(GL_FALSE);
        g.flat.use();
        g.flat.set(U_MVP, vp * model);
        g.quadVao.drawElements();
        glDepthMask(GL_TRUE);

        g.lit.use();
        g.lit.set(U_TEX, 0);
        g.kartTex.bind(0);
        g.lit.set(U_LIGHT, glm::normalize(f.up + heading * 0.3f + f.right * 0.45f));
        g.lit.set(U_TINT, i == kart::Race::PLAYER ? glm::vec3(1) : BOT_TINTS[(i - 1) % BOT_TINTS.size()]);
        const auto draw = [&](GpuMesh& mesh, const glm::mat4& m) {
            g.lit.set(U_MVP, vp * m);
            g.lit.set(U_MODEL, m);
            mesh.vao.drawElements();
        };
        auto& pose = *(motion.karts[i] = KartPose { .model = model, .kuni = i == kart::Race::PLAYER });
        draw(g.body, model);
        draw(pose.kuni ? g.helmetKuni : g.helmetBot, model);
        g.lit.set(U_TINT, glm::vec3(1));
        for (size_t w = 0; w < WHEELS.size(); ++w) {
            glm::mat4 m = glm::translate(model, WHEELS[w]);
            if (w < 2) m = glm::rotate(m, c.steer * 0.45f, glm::vec3(0, 1, 0));
            m = glm::rotate(m, c.wheelTurn, glm::vec3(1, 0, 0));
            pose.wheels[w] = m;
            draw(g.wheel, m);
        }
    }

    // the rings of the air pocket: faint (they hang right in front of the camera; brighter would flicker in the eyes),
    // their texture an alpha map that turns round them
    if (!mRings.empty()) {
        const auto& t = mRace.track();
        std::vector<glm::vec3> pos;
        std::vector<glm::vec2> uv;
        std::vector<glm::vec4> color;
        std::vector<uint16_t> index;
        constexpr int SEGMENTS = 40;
        for (const auto& r : mRings) {
            const float k = r.age / RING_LIFE;
            const auto f = t.at(r.s);
            const glm::vec3 c = t.point(r.s, r.x, RING_HEIGHT);
            const float outer = glm::mix(RING_RADIUS.x, RING_RADIUS.y, std::sqrt(k)), inner = outer - RING_THICKNESS;
            // in quickly, out slowly: no pop when one is shed
            const glm::vec4 col { 0.8f, 0.92f, 1, RING_ALPHA * std::min(1.f, k * 8.f) * (1.f - k) };
            const auto first = uint16_t(pos.size());
            for (int i = 0; i <= SEGMENTS; ++i) {
                const float a = glm::two_pi<float>() * float(i) / SEGMENTS;
                const glm::vec3 dir = f.right * std::cos(a) + f.up * std::sin(a);
                const float u = r.phase + RING_TILES * float(i) / SEGMENTS;
                for (const auto [radius, v] : { std::pair { inner, 0.f }, std::pair { outer, 1.f } }) {
                    pos.push_back(c + dir * radius);
                    uv.emplace_back(u, v);
                    color.push_back(col);
                }
            }
            for (int i = 0; i < SEGMENTS; ++i) {
                const auto a = uint16_t(first + i * 2);
                index.insert(index.end(), { a, uint16_t(a + 1), uint16_t(a + 3), a, uint16_t(a + 3), uint16_t(a + 2) });
            }
        }
        glDepthMask(GL_FALSE);
        render.setBlending(Blending::NORMAL);
        g.rings.insert(0, AArrayView<glm::vec3>(pos), "pos");
        g.rings.insert(1, AArrayView<glm::vec2>(uv), "uv");
        g.rings.insert(2, AArrayView<glm::vec4>(color), "color");
        g.rings.indices(AArrayView<uint16_t>(index));
        g.ring.use();
        g.ring.set(U_MVP, vp);
        g.ring.set(U_TIME, std::fmod(time, 1000.f));
        g.ring.set(U_TEX, 0);
        g.airTex.bind(0);
        g.rings.drawElements();
        glDepthMask(GL_TRUE);
    }

    // the air rushing past over 140 km/h: specks in the world the kart flies through, stretched along the way they move
    // past the camera (motion blur), lit brighter the closer they are. Each is a thin triangle pointed forward, at the
    // vanishing point: the way the kart goes, its wide base at the camera end (author, 2026-11-23; before, a line)
    if (const float on = rush(); on > 0 && !mStreaks.empty()) {
        const glm::vec3 camVel = glm::normalize(mCamera.target - mCamera.pos) * mRace.player().speed;
        FlatMesh air;
        for (const auto& st : mStreaks) {
            const glm::vec3 seen = st.wind - camVel;   // how it moves against the camera
            const glm::vec3 tail = st.pos - seen * AIR_BLUR;
            const glm::vec3 toEye = mCamera.pos - st.pos;
            const float dist = glm::length(toEye);
            const glm::vec3 side = glm::normalize(glm::cross(seen, toEye)) * st.width;
            const float fade = glm::clamp((AIR_FAR - dist) / (AIR_FAR - AIR_NEAR), 0.f, 1.f) * glm::clamp(dist / 3.f, 0.f, 1.f);
            const glm::vec4 col { 0.85f, 0.93f, 1, on * fade * 0.9f };
            air.triangle(tail, st.pos - side * AIR_BASE, st.pos + side * AIR_BASE, col);   // the tip is ahead: it is where the air comes from
        }
        glDepthMask(GL_FALSE);
        render.setBlending(Blending::ADDITIVE);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        air.upload(g.air);
        g.flat.use();
        g.flat.set(U_MVP, vp);
        g.air.drawElements();
        motion.air = true;
        render.setBlending(Blending::NORMAL);
        glDepthMask(GL_TRUE);
    }

    // the particles: smoke over the road, sparks glowing
    if (!mParticles.empty()) {
        glDepthMask(GL_FALSE);
        const glm::mat4 inv = glm::inverse(viewM);
        g.particles.use();
        g.particles.set(U_VIEW_PROJ, vp);
        g.particles.set(U_RIGHT, glm::vec3(inv[0]));
        g.particles.set(U_UP, glm::vec3(inv[1]));
        for (const bool sparks : { false, true }) {
            std::vector<glm::vec4> centers, colors;
            for (const auto& p : mParticles) {
                if (p.spark != sparks) continue;
                const float k = p.life / p.maxLife;
                centers.emplace_back(p.pos, p.size);
                colors.push_back(sparks ? glm::vec4(glm::vec3(p.color) * (1.f - k * 0.5f), 1.f - k) : glm::vec4(glm::vec3(p.color), p.color.a * (1.f - k)));
            }
            if (centers.empty()) continue;
            render.setBlending(sparks ? Blending::ADDITIVE : Blending::NORMAL);
            if (sparks) glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            if (g.instancing) {
                // one quad, one instance per particle
                g.particleInstanced.insert(1, AArrayView<glm::vec4>(centers), "center");
                g.particleInstanced.insert(2, AArrayView<glm::vec4>(colors), "color");
                if (!std::exchange(g.divisorSet, true)) {
                    glVertexAttribDivisor(1, 1);
                    glVertexAttribDivisor(2, 1);
                }
                g.particleInstanced.bind();
                glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, nullptr, GLsizei(centers.size()));
            } else {
                // WebGL 1: the same quads written out, four vertices each
                std::vector<glm::vec2> corners;
                std::vector<glm::vec4> c4, col4;
                std::vector<uint16_t> index;
                constexpr std::array<glm::vec2, 4> CORNERS { glm::vec2 { -1, -1 }, glm::vec2 { 1, -1 }, glm::vec2 { 1, 1 }, glm::vec2 { -1, 1 } };
                for (size_t k = 0; k < centers.size(); ++k) {
                    const auto first = uint16_t(k * 4);
                    for (int v = 0; v < 4; ++v) {
                        corners.push_back(CORNERS[size_t(v)]);
                        c4.push_back(centers[k]);
                        col4.push_back(colors[k]);
                    }
                    index.insert(index.end(), { first, uint16_t(first + 1), uint16_t(first + 2), first, uint16_t(first + 2), uint16_t(first + 3) });
                }
                g.particleExpanded.insert(0, AArrayView<glm::vec2>(corners), "corner");
                g.particleExpanded.insert(1, AArrayView<glm::vec4>(c4), "center");
                g.particleExpanded.insert(2, AArrayView<glm::vec4>(col4), "color");
                g.particleExpanded.indices(AArrayView<uint16_t>(index));
                g.particleExpanded.drawElements();
            }
        }
        render.setBlending(Blending::NORMAL);
        glDepthMask(GL_TRUE);
    }

    // the turn arrows at the bottom: small, lit while steering that way (the touch zones are the halves of the screen);
    // a finger only: with the keyboard they say nothing
    glDisable(GL_DEPTH_TEST);
    if (mTouch) {
        const glm::vec2 fb = size;
        const float a = std::min(fb.x, fb.y) * 0.055f;
        // above the strip of «Меню» under them (GameWindow keeps it over a minigame: a phone has no Esc)
        const float y = fb.y - a * 4.5f;
        const float steer = steerInput();
        FlatMesh arrows;
        for (const float side : { -1.f, 1.f }) {
            const float x = fb.x * 0.5f + side * fb.x * 0.36f;
            const float on = steer * side > 0 ? 1.f : 0.f;
            const glm::vec4 col { 1, 1, 1, 0.35f + 0.5f * on };
            // a chevron: the point outwards
            const glm::vec3 tip { x + side * a, y, 0 }, top { x - side * a * 0.2f, y - a, 0 }, bottom { x - side * a * 0.2f, y + a, 0 };
            const glm::vec3 mid { x + side * a * 0.25f, y, 0 };
            arrows.quad(top, tip, mid, top, col);
            arrows.quad(mid, tip, bottom, bottom, col);
        }
        arrows.upload(g.arrows);
        motion.overlay = glm::ortho(0.f, fb.x, fb.y, 0.f, -1.f, 1.f);
        g.flat.use();
        g.flat.set(U_MVP, *motion.overlay);
        g.arrows.drawElements();
    }

    // what moved since the last frame: the velocity buffer of the motion blur (blitScene smears the picture along it)
    if (g.blur) g.velocities(motion, mFrameSeconds);

    // back to the window
    if (previous) previous->bind();
    else gl::Framebuffer::unbind();
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    if (stencil) glEnable(GL_STENCIL_TEST);
    if (scissor) glEnable(GL_SCISSOR_TEST);
    blitScene(render, view);
}

void RaceView::blitScene(IRenderer& render, glm::vec2 view) {
    // the picture of the framebuffer over the view, texel to pixel (GL_NEAREST), smeared by the motion blur if there is one
    auto& g = *mGpu;
    const std::array<glm::vec2, 4> pos { glm::vec2 { 0, 0 }, glm::vec2 { view.x, 0 }, glm::vec2 { view.x, view.y }, glm::vec2 { 0, view.y } };
    const std::array<glm::vec2, 4> uv { glm::vec2 { 0, 1 }, glm::vec2 { 1, 1 }, glm::vec2 { 1, 0 }, glm::vec2 { 0, 0 } };
    constexpr std::array<uint16_t, 6> quadIndex { 0, 1, 2, 0, 2, 3 };
    g.blitQuad.insert(0, AArrayView<glm::vec2>(pos), "pos");
    g.blitQuad.insert(1, AArrayView<glm::vec2>(uv), "uv");
    g.blitQuad.indices(AArrayView<uint16_t>(quadIndex));
    auto& program = g.blur ? g.blur->resolve : g.blit;
    program.use();
    program.set(U_TRANSFORM, render.getTransform());
    program.set(U_TEX, 0);
    if (g.blur) {
        program.set(U_VEL, 1);
        program.set(U_MAX, BLUR_MAX);
        g.blur->target.color->texture().bind(1);
    }
    g.scene->color->texture().bind(0);
    g.blitQuad.drawElements();
}

void RaceView::text(IRenderer& render, glm::vec2 pos, AStringView s, float size, AColor color, Align align, Face face, float scale) {
    auto& font = face == Face::MONO ? mMono : mFont;
    font.size = unsigned(std::max(9.f, size));
    // the words are laid out whole, every digit on its own: a counter that changes every frame («Frames: 6372», the
    // speed) is put together from ten cached digits instead of a new string every frame
    std::vector<HudText*> pieces;
    float width = 0, ascender = 0;
    const AString all(s);
    for (auto it = all.begin(); it != all.end();) {
        auto end = std::next(it);
        if (!AChar(*it).digit()) {
            while (end != all.end() && !AChar(*end).digit()) ++end;
        }
        auto& t = mHudText[{ AString(it, end), font.size, face }];
        if (!t.string) {
            t.string = render.prerenderString({ 0, 0 }, AString(it, end), font);
            t.width = float(t.string->getWidth());
            t.ascender = float(font.getAscenderHeight());
        }
        t.used = mHudTick;
        width += t.width;
        ascender = t.ascender;
        pieces.push_back(&t);
        it = end;
    }
    const float w = width * scale;
    const float x = align == Align::CENTRE ? pos.x - w * 0.5f : align == Align::RIGHT ? pos.x - w : pos.x;
    const glm::vec2 at { x, pos.y + ascender * scale };
    const auto draw = [&](glm::vec2 where, AColor c) {
        RenderHints::PushMatrix m(render);
        RenderHints::PushColor pc(render);
        render.translate(where);
        if (scale != 1) render.setTransformForced(glm::scale(render.getTransform(), glm::vec3(scale, scale, 1)));
        render.setColor(c);
        for (auto* t : pieces) {
            t->string->draw();
            render.translate({ t->width, 0 });
        }
    };
    draw(at + glm::vec2(size * 0.06f * scale), AColor(0, 0, 0, color.a * 0.6f));   // a shadow: readable over the bright sky
    draw(at, color);
}

void RaceView::drawHud(IRenderer& render, glm::vec2 view) {
    ++mHudTick;
    AUI_DEFER { std::erase_if(mHudText, [&](const auto& e) { return e.second.used != mHudTick; }); };
    const float u = std::min(view.x, view.y) / 24.f;   // the HUD scales with the smaller side
    const float pad = u * 0.8f;
    const auto& p = mRace.player();
    const unsigned cars = unsigned(mRace.cars().size());

    // the frames drawn: always in English, as in the game the guy made
    text(render, { pad, view.y - pad - u * 0.9f }, "Frames: {}   FPS: {}"_format(mFrames, mFps.shown), u * 0.7f, HUD_DIM, Align::LEFT, Face::MONO);

    if (mPhase != Phase::FADE_IN) {
        text(render, { pad, pad }, "{} {}/{}"_format(tr("Место"), mRace.place(kart::Race::PLAYER), cars), u * 1.1f, HUD_TEXT);
        text(render, { pad, pad + u * 1.5f }, "{} {}/{}"_format(tr("Круг"), mRace.lap(kart::Race::PLAYER), mRace.setup().laps), u * 0.8f, HUD_DIM);
        // the top right corner, across from the place: the bottom one has «Меню» of the game
        const auto speed = "{} {}"_format(int(std::round(p.speed * KMH)), tr("км/ч"));
        text(render, { view.x - pad, pad }, speed, u * 1.1f, HUD_TEXT, Align::RIGHT);
    }

    if (mPhase == Phase::FADE_IN || mPhase == Phase::COUNTDOWN) {
        text(render, { view.x * 0.5f, view.y * 0.16f }, mArgs.title, u * 1.3f, HUD_TEXT, Align::CENTRE);
        const auto hint = mTouch ? tr("Касайся слева или справа, чтобы рулить") : tr("Газ — W или ↑, руль — A и D или ← и →");
        text(render, { view.x * 0.5f, view.y * 0.16f + u * 1.8f }, hint, u * 0.7f, HUD_DIM, Align::CENTRE);
    }
    if (mPhase == Phase::COUNTDOWN) {
        const float left = COUNTDOWN - phaseTime();
        const int n = int(std::ceil(left));
        constexpr float POP = 1.4f;   // the digit comes in this much bigger and shrinks: drawn at the biggest, scaled down
        const float pop = 1.f + (POP - 1.f) * (left - std::floor(left));
        text(render, { view.x * 0.5f, view.y * 0.36f }, "{}"_format(std::max(n, 1)), u * 3.f * POP, HUD_TEXT, Align::CENTRE, Face::LETTERING, pop / POP);
    }
    if (mPhase == Phase::RACE && phaseTime() < 1.f) {
        text(render, { view.x * 0.5f, view.y * 0.36f }, tr("Старт!"), u * 2.6f, AColor(0.5f, 1.f, 0.6f, 1.f - phaseTime()), Align::CENTRE);
    }
    if (mPhase == Phase::RACE && mRace.wrongWay() && std::fmod(phaseTime(), 0.6f) < 0.4f) {
        text(render, { view.x * 0.5f, view.y * 0.3f }, tr("Не туда!"), u * 2.f, HUD_WARN, Align::CENTRE);
    }
    if (mPhase == Phase::RACE && mRace.lap(kart::Race::PLAYER) == mRace.setup().laps && mRace.player().s < mRace.track().length() * float(mRace.setup().laps) - mRace.track().length() + 60) {
        text(render, { view.x * 0.5f, view.y * 0.22f }, tr("Последний круг!"), u * 1.4f, HUD_TEXT, Align::CENTRE);
    }
    if (mTeleportFlash > 0) {
        render.rectangle(ASolidBrush { AColor(0.6f, 0.9f, 1.f, mTeleportFlash * 0.6f) }, { 0, 0 }, view);
    }
    if (mPhase == Phase::FINISH || mPhase == Phase::FADE_OUT || mPhase == Phase::DONE) {
        const unsigned place = mRace.place(kart::Race::PLAYER);
        const bool timeUp = !p.finishedAt;
        const glm::vec2 card { view.x * 0.7f, u * 5.f };
        const glm::vec2 at { (view.x - card.x) * 0.5f, view.y * 0.3f };
        render.rectangle(ASolidBrush { AColor(0.04f, 0.03f, 0.12f, 0.75f) }, at, card);
        text(render, { view.x * 0.5f, at.y + u * 0.5f }, timeUp ? tr("Время вышло") : tr("Финиш!"), u * 1.6f, HUD_TEXT, Align::CENTRE);
        text(render, { view.x * 0.5f, at.y + u * 2.7f }, "{} {}/{}"_format(tr("Место"), place, cars), u * 1.3f,
             place == 1 ? AColor(1.f, 0.85f, 0.3f) : HUD_TEXT, Align::CENTRE);
    }
}

}   // namespace kn::ui
