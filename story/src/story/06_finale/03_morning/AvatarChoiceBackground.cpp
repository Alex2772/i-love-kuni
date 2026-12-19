#include "AvatarChoiceBackground.h"
#include "kn/ui/SkyShafts.h"

#include <AUI/Common/ATimer.h>
#include <AUI/GL/OpenGLRenderer.h>
#include <AUI/GL/Program.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/View/AView.h>

#include <chrono>

using namespace std::chrono_literals;

namespace story {
namespace {

const gl::Program::Uniform U_SIZE("uSize");
const gl::Program::Uniform U_TIME("uTime");
const gl::Program::Uniform U_FADE("uFade");
const gl::Program::Uniform U_PINK_HAIR("uPinkHair");

constexpr auto VERTEX = R"(
attribute vec2 aPos;
uniform mat4 SL_uniform_transform;
uniform vec2 uSize;
varying vec2 vPosition, vUv;
void main() {
    vPosition = aPos / uSize.x;
    vUv = aPos / uSize;
    gl_Position = SL_uniform_transform * vec4(aPos, 0.0, 1.0);
}
)";

constexpr auto FRAGMENT_UNIFORMS = R"(
varying vec2 vPosition, vUv;
uniform float uTime, uFade;
uniform bool uPinkHair;
)";
constexpr auto FRAGMENT = R"(
float valueNoise(vec2 p) {
    vec2 cell = floor(p);
    vec2 u = smoothstep(0.0, 1.0, fract(p));
    vec4 keys = cell.x + vec4(0.0, 1.0, 0.0, 1.0) + (cell.y + vec4(0.0, 0.0, 1.0, 1.0)) * 57.0;
    vec4 h = fract(keys * 0.1031);
    h = fract(h * (h + 33.33) * (h + h));
    float value = mix(mix(h.x, h.y, u.x), mix(h.z, h.w, u.x), u.y);
    return value * value;
}

float fbm(vec2 p, float t) {
    const mat2 rotation = mat2(0.80, 0.60, -0.60, 0.80);
    float value = 0.5 * valueNoise(p + t);
    p = rotation * p * 2.02;
    value += 0.03125 * valueNoise(p);
    p = rotation * p * 2.01;
    value += 0.25 * valueNoise(p);
    p = rotation * p * 2.03;
    value += 0.125 * valueNoise(p);
    p = rotation * p * 2.01;
    value += 0.0625 * valueNoise(p);
    p = rotation * p * 2.04;
    value += 0.015625 * valueNoise(p + sin(t));
    return value / 0.96875;
}

void main() {
    float rays = skyShafts(vUv, uTime) / 0.46;
    float mask = mix(0.30, 1.0, smoothstep(0.20, 1.10, rays));
    float t = uTime * 0.05;
    float shade = fbm(vPosition + fbm(vPosition + fbm(vPosition, t), t), t);
    // Sampled from the bangs in m_serious_name and the ends in m_serious_name_pink.
    vec3 highlight = vec3(89.0, 100.0, 125.0);
    if (uPinkHair) {
        float pink = valueNoise(vUv * 2.5 + vec2(3.2, 1.3) + t * vec2(0.34, -0.23));
        highlight = mix(highlight, vec3(226.0, 123.0, 160.0), smoothstep(0.19, 0.42, pink));
    }
    vec3 color = mix(vec3(49.0, 57.0, 83.0), highlight, smoothstep(0.08, 0.65, shade)) / 255.0;
    gl_FragColor = vec4(color, uFade * mask * shade);
}
)";

class AvatarChoiceBackground : public AView {
public:
    explicit AvatarChoiceBackground(bool pinkHair) : mPinkHair(pinkHair) {
        connect(mTimer->fired, this, [this] { redraw(); });
    }

    void render(ARenderContext ctx) override {
        AView::render(ctx);
        const auto size = getSize();
        if (size.x <= 0 || size.y <= 0 || mFailed || !dynamic_cast<OpenGLRenderer*>(&ctx.render)) return;
        if (!mProgram) {
            try {
                mProgram.emplace()->load(VERTEX, AString(FRAGMENT_UNIFORMS) + kn::ui::SKY_SHAFTS_GLSL + FRAGMENT,
                                         { "aPos" });
            } catch (const AException& e) {
                ALogger::warn("AvatarChoiceBackground") << e;
                mProgram.reset();
                mFailed = true;
                return;
            }
            mStarted = Clock::now();
            mTimer->start();
            return;
        }
        const float elapsed = std::chrono::duration<float>(Clock::now() - mStarted).count();
        mProgram->use();
        mProgram->set(U_SIZE, glm::vec2(size));
        mProgram->set(U_TIME, elapsed);
        mProgram->set(U_FADE, glm::smoothstep(0.f, 3.f, elapsed));
        mProgram->set(U_PINK_HAIR, int(mPinkHair));
        ctx.render.rectangle(ACustomShaderBrush {}, { 0, 0 }, size);
    }

private:
    using Clock = std::chrono::steady_clock;
    bool mPinkHair;
    Clock::time_point mStarted;
    AOptional<gl::Program> mProgram;
    bool mFailed = false;
    _<ATimer> mTimer = _new<ATimer>(33ms);
};

}   // namespace

_<AView> avatarChoiceBackground(bool pinkHair) {
    return _new<AvatarChoiceBackground>(pinkHair);
}

}   // namespace story
