#include "DepthCard.h"
#include "kn/ui/GameView.h"
#include "kn/Lang.h"

#include <AUI/Logging/ALogger.h>
#include <AUI/GL/State.h>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <ranges>

#if AUI_PLATFORM_EMSCRIPTEN
#include <emscripten.h>
#endif

using namespace std::chrono_literals;

namespace kn::ui {
namespace {
constexpr auto VS = R"(
attribute vec2 aUv;
uniform mat4 uTransform;
uniform vec2 uCenter;
uniform vec2 uSize;
uniform mat3 uFrameRotation;
varying vec2 vUv;
void main() {
    vUv = aUv;
    vec3 p = uFrameRotation * vec3((aUv - 0.5) * uSize / uSize.y, 0.0);
    float w = 1.0 - p.z * 0.95;
    gl_Position = uTransform * vec4(uCenter * w + p.xy * uSize.y, 0.0, w);
}
)";

constexpr auto FS = R"(
uniform vec2 uSize;
uniform vec2 uTilt;
uniform vec3 uEye;
uniform mat3 uRotation;
uniform sampler2D uColor;
uniform sampler2D uDepth;
uniform sampler2D uNormal;
uniform int uHasDepth;
uniform int uHasNormal;
varying vec2 vUv;

const float perspective = 0.95;
const float imageScale = 0.96;
const float minDepth = -0.05;
const float maxDepth = 0.05;

// Project a depth sample along the virtual eye ray relative to the card plane.
vec2 projectDepth(vec2 uv, float depth, vec2 aspect) {
    vec2 p = (uv - 0.5) * aspect;
    vec2 intersection = p + (p - uEye.xy) * depth / uEye.z;
    return 0.5 + intersection / (aspect * (1.0 + depth * perspective));
}

float surfaceDepth(vec2 uv) {
    return mix(maxDepth, minDepth, texture2D(uDepth, uv).r);
}

vec2 reliefUv(vec2 uv, vec2 aspect) {
    if (uHasDepth == 0) return uv;

    // Reserve more image around distant surfaces even at rest. Use the local
    // average depth for the zoom so it changes smoothly across silhouettes.
    vec2 radius = vec2(0.06) / aspect;
    float averageDepth = 0.0;
    for (int y = -1; y <= 1; ++y) {
        for (int x = -1; x <= 1; ++x) {
            float weight = (2.0 - abs(float(x))) * (2.0 - abs(float(y)));
            averageDepth += weight * texture2D(uDepth, uv + vec2(float(x), float(y)) * radius).r;
        }
    }
    uv = mix(uv, vec2(0.5), 0.08 * (1.0 - averageDepth / 16.0));
    if (dot(uTilt, uTilt) < 0.00001) return uv;

    // Sample at the midpoint of the displacement to keep the warp smooth
    // through steep depth transitions when seen from either side.
    vec2 projected = projectDepth(uv, surfaceDepth(uv), aspect);
    float depth = surfaceDepth(mix(uv, projected, 0.5));
    return projectDepth(uv, depth, aspect);
}

vec3 coatedNormal(vec2 uv) {
    if (uHasNormal == 0) return vec3(0.0, 0.0, 1.0);
    vec3 surface = texture2D(uNormal, uv).rgb * 2.0 - 1.0;
    return normalize(vec3(surface.x, -surface.y, abs(surface.z) + 0.65));
}

void main() {
    float aspect = uSize.x / uSize.y;
    vec2 axes = vec2(aspect, 1.0);
    vec2 p = (vUv - 0.5) * axes;
    vec2 q = abs(p) - vec2(aspect * 0.5, 0.5) + 0.022;
    float edge = length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - 0.022;
    if (edge > 0.0) discard;

    vec2 uv = reliefUv((vUv - 0.5) * imageScale + 0.5, axes);
    vec3 color = texture2D(uColor, uv).rgb;
    vec3 n = coatedNormal(uv);

    vec3 light = normalize(vec3(-0.25, -0.5, 1.0));
    vec3 halfVector = normalize(light + vec3(0.0, 0.0, 1.0));
    vec3 rotatedNormal = normalize(uRotation * n);
    // Change the lighting with the relief while preserving the original
    // painted light at rest.
    float reliefLight = dot(rotatedNormal - n, light);
    color *= 1.0 + reliefLight * 0.15;
    float specular = pow(max(dot(rotatedNormal, halfVector), 0.0), 24.0);
    float sweep = vUv.x * 0.85 + vUv.y * 0.55 - 0.50 + dot(uTilt, vec2(0.50, -0.32));
    float gloss = exp(-sweep * sweep * 38.0) * (0.055 + specular * 0.19);
    color = mix(color, vec3(1.0, 0.98, 0.94), gloss);

    // A narrow bevel catches the same light as the face.
    float rim = smoothstep(-0.009, -0.002, edge);
    vec3 foil = mix(vec3(0.13, 0.10, 0.16), vec3(0.92, 0.83, 0.66),
                    clamp(0.42 + 0.55 * specular + 0.65 * (0.5 - vUv.y), 0.0, 1.0));
    color = mix(color, foil, rim);
    gl_FragColor = vec4(color, 1.0);
}
)";
} // namespace

std::array<AString, DepthCard::TEXTURE_COUNT> DepthCard::keys(AStringView stem) {
    auto key = ImageCache::resourceKey(stem);
    return { key, key + ".depth", key + ".normal" };
}

DepthCard::DepthCard() {
    mProgram.loadBoth(VS, FS);
    mProgram.bindAttribute(0, "aUv");
    mProgram.compile();
    // Program::Uniform uses a process-wide ID with a fixed-size cache.
    // The existing shaders already occupy nearly all of it.
    const auto location = [&](const char* name) { return glGetUniformLocation(mProgram.handle(), name); };
    mUniforms = {
        .transform = location("uTransform"),
        .center = location("uCenter"),
        .size = location("uSize"),
        .rotation = location("uRotation"),
        .frameRotation = location("uFrameRotation"),
        .tilt = location("uTilt"),
        .eye = location("uEye"),
        .hasDepth = location("uHasDepth"),
        .hasNormal = location("uHasNormal"),
    };
    mProgram.use();
    glUniform1i(location("uColor"), COLOR);
    glUniform1i(location("uDepth"), DEPTH);
    glUniform1i(location("uNormal"), NORMAL);
    constexpr std::array<glm::vec2, 4> UV { glm::vec2 { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
    constexpr std::array<uint16_t, 6> INDICES { 0, 1, 2, 0, 2, 3 };
    mQuad.insert(0, AArrayView<glm::vec2>(UV), "uv");
    mQuad.indices(AArrayView<uint16_t>(INDICES));
}

void DepthCard::draw(IRenderer& render, glm::vec2 center, glm::vec2 size, glm::vec2 tilt,
                     bool fixedFrame, const Images& images) {
    for (auto i : std::views::iota(size_t(0), images.size())) {
        if (images[i] && images[i] != mUploaded[i]) {
            mTextures[i].tex2D(*images[i]);
            mTextures[i].setupClampToEdge();
            mTextures[i].setupLinear();
        }
        mUploaded[i] = images[i];
    }
    for (auto i : std::views::iota(size_t(0), images.size())) {
        mTextures[images[i] ? i : 0].bind(uint8_t(i));
    }
    gl::State::activeTexture(0);
    tilt /= std::max(1.f, glm::length(tilt));
    const auto rotation = glm::rotate(glm::mat4(1.f), tilt.x * 0.32f, glm::vec3(0, 1, 0)) *
                          glm::rotate(glm::mat4(1.f), -tilt.y * 0.32f, glm::vec3(1, 0, 0));
    const glm::vec3 eye = glm::transpose(glm::mat3(rotation)) * glm::vec3(0, 0, 1.f / 0.95f);
    mProgram.use();
    glUniformMatrix4fv(mUniforms.transform, 1, GL_FALSE, glm::value_ptr(render.getTransform()));
    glUniform2f(mUniforms.center, center.x, center.y);
    glUniform2f(mUniforms.size, size.x, size.y);
    glUniformMatrix3fv(mUniforms.rotation, 1, GL_FALSE, glm::value_ptr(glm::mat3(rotation)));
    const glm::mat3 frameRotation = fixedFrame ? glm::mat3(1.f) : glm::mat3(rotation);
    glUniformMatrix3fv(mUniforms.frameRotation, 1, GL_FALSE, glm::value_ptr(frameRotation));
    glUniform2f(mUniforms.tilt, tilt.x, tilt.y);
    glUniform3f(mUniforms.eye, eye.x, eye.y, eye.z);
    glUniform1i(mUniforms.hasDepth, int(bool(images[DEPTH])));
    glUniform1i(mUniforms.hasNormal, int(bool(images[NORMAL])));
    mQuad.drawElements();
}

} // namespace kn::ui

#if AUI_PLATFORM_EMSCRIPTEN
EM_JS(void, kn_card_motion, (int enabled, int russian), {
    if (Module.knCardMotion) {
        const previous = Module.knCardMotion;
        window.removeEventListener('deviceorientation', previous.orientation);
        window.removeEventListener('devicemotion', previous.motion);
        if (previous.button) previous.button.remove();
        Module.knCardMotion = null;
    }
    if (!enabled) return;

    const motion = window.DeviceMotionEvent;
    const orientation = window.DeviceOrientationEvent;
    const requestMotion = typeof motion?.requestPermission === 'function';
    const requestOrientation = typeof orientation?.requestPermission === 'function';
    const embedded = window.top !== window.self;
    const state = {
        x: 0, y: 0, source: null, baseline: null, angle: null,
        lastSample: -Infinity, lastOrientation: -Infinity,
        status: requestMotion || requestOrientation ? 'permission' : 'waiting',
        waitSince: performance.now(), button: null
    };
    Module.knCardMotion = state;

    const screenAngle = () => {
        const angle = screen.orientation?.angle;
        return (Number.isFinite(angle) ? angle : window.orientation || 0) * Math.PI / 180;
    };
    const clamp = (v) => Math.max(-1, Math.min(1, v));
    const reset = (source, angle, baseline) => {
        if (state.source === source && state.angle === angle) return;
        state.source = source;
        state.angle = angle;
        state.baseline = baseline;
        state.x = 0;
        state.y = 0;
    };
    const update = (x, y, angle) => {
        const c = Math.cos(angle), s = Math.sin(angle);
        state.x += (clamp(x * c - y * s) - state.x) * 0.25;
        state.y += (clamp(-x * s - y * c) - state.y) * 0.25;
        state.lastSample = performance.now();
        state.status = 'granted';
        if (state.button) state.button.hidden = true;
    };
    const dot = (a, b) => a[0]*b[0] + a[1]*b[1] + a[2]*b[2];

    state.orientation = (event) => {
        if (!Number.isFinite(event.beta) || !Number.isFinite(event.gamma)) return;
        const alpha = (event.alpha || 0) * Math.PI / 180;
        const beta = event.beta * Math.PI / 180;
        const gamma = event.gamma * Math.PI / 180;
        const ca = Math.cos(alpha), sa = Math.sin(alpha);
        const cb = Math.cos(beta), sb = Math.sin(beta);
        const cg = Math.cos(gamma), sg = Math.sin(gamma);
        // Device orientation is an intrinsic Z-X'-Y'' rotation. Its columns
        // are the device's right, up and screen normal in world coordinates.
        const right = [ca*cg-sa*sb*sg, sa*cg+ca*sb*sg, -cb*sg];
        const up = [-sa*cb, ca*cb, sb];
        const normal = [ca*sg+sa*sb*cg, sa*sg-ca*sb*cg, cb*cg];
        const angle = screenAngle();
        reset('orientation', angle, { right, up });
        // Measure the change of the screen normal in its initial frame. This
        // also catches turning an upright phone about gravity (yaw).
        const sensitivity = Math.sin(25 * Math.PI / 180);
        update(dot(state.baseline.right, normal) / sensitivity,
               dot(state.baseline.up, normal) / sensitivity, angle);
        state.lastOrientation = state.lastSample;
    };
    state.motion = (event) => {
        if (performance.now() - state.lastOrientation < 500) return;
        const gravity = event.accelerationIncludingGravity;
        if (!gravity || !Number.isFinite(gravity.x) || !Number.isFinite(gravity.y)) return;
        if (Math.hypot(gravity.x, gravity.y, gravity.z || 0) < 0.1) return;
        const angle = screenAngle();
        reset('motion', angle, { x: gravity.x, y: gravity.y });
        update((gravity.x - state.baseline.x) / 3.5,
               (gravity.y - state.baseline.y) / 3.5, angle);
    };
    window.addEventListener('deviceorientation', state.orientation, { passive: true });
    window.addEventListener('devicemotion', state.motion, { passive: true });

    if (navigator.maxTouchPoints === 0 && !window.matchMedia('(pointer: coarse)').matches) return;
    const button = document.createElement('button');
    state.button = button;
    button.type = 'button';
    button.style.cssText =
        'position:fixed;z-index:3;top:max(12px,env(safe-area-inset-top));left:50%;' +
        'transform:translateX(-50%);max-width:90vw;padding:9px 16px;border:1px solid #aa9372;' +
        'border-radius:8px;background:#201b26ed;color:#f5e8d7;' +
        'font:500 14px/1.3 system-ui,sans-serif;touch-action:manipulation;white-space:normal;';
    // This DOM control receives a genuine click, independent of the canvas's
    // preventDefault touch handlers. Keep the click from turning the page.
    for (const type of ['touchstart','touchend','mousedown','mouseup','pointerdown','pointerup']) {
        button.addEventListener(type, (event) => event.stopPropagation());
    }
    const label = (ru, en) => russian ? ru : en;
    state.refreshButton = (visible) => {
        if (!visible || performance.now() - state.lastSample < 1500) {
            button.hidden = true;
            return;
        }
        const needsPermission = state.status === 'permission';
        if ((state.status === 'waiting' || state.status === 'granted') &&
            performance.now() - state.waitSince < 2500) {
            button.hidden = true;
            return;
        }
        button.hidden = false;
        button.disabled = !needsPermission;
        if (needsPermission) {
            button.textContent = label('Включить гироскоп', 'Enable motion');
        } else if (state.status === 'insecure') {
            button.textContent = label('Датчикам нужен HTTPS • наклон пальцем', 'Motion needs HTTPS • drag to tilt');
        } else if (embedded) {
            button.textContent = label('Датчики недоступны во встроенном окне • наклон пальцем',
                                       'Motion unavailable in the embedded player • drag to tilt');
        } else if (state.status === 'denied') {
            button.textContent = label('Доступ к датчикам закрыт • наклон пальцем', 'Motion access denied • drag to tilt');
        } else {
            button.textContent = label('Нет данных датчиков • наклон пальцем', 'No motion data • drag to tilt');
        }
    };
    button.addEventListener('click', (event) => {
        event.stopPropagation();
        if (state.status !== 'permission') return;
        state.status = 'waiting';
        state.waitSince = performance.now();
        state.refreshButton(true);
        // WebKit grants relative orientation and motion together. Request
        // motion first; it does not require the magnetometer in an iframe.
        try {
            const permission = requestMotion ? motion.requestPermission() : orientation.requestPermission(false);
            Promise.resolve(permission).then((result) => {
                if (Module.knCardMotion !== state) return;
                state.status = result === 'granted' ? 'granted' : 'denied';
                state.waitSince = performance.now();
                state.refreshButton(true);
            }, (error) => {
                console.warn('Depth card motion permission:', error);
                if (Module.knCardMotion !== state) return;
                state.status = 'denied';
                state.refreshButton(true);
            });
        } catch (error) {
            console.warn('Depth card motion permission:', error);
            state.status = 'denied';
            state.refreshButton(true);
        }
    });
    if (!window.isSecureContext) state.status = 'insecure';
    document.body.appendChild(button);
    state.refreshButton(true);
});
EM_JS(int, kn_card_motion_poll, (int visible), {
    const state = Module.knCardMotion;
    if (!state) return 0;
    if (state.refreshButton) state.refreshButton(!!visible);
    return performance.now() - state.lastSample < 1500 ? 1 : 0;
});
EM_JS(float, kn_card_motion_axis, (int y), {
    return y ? Module.knCardMotion.y : Module.knCardMotion.x;
});
#endif

GameView::~GameView() {
    depthCardInput(false);
}

void GameView::depthCardInput(bool enabled) {
    mCardHasMotion = false;
#if AUI_PLATFORM_EMSCRIPTEN
    kn_card_motion(enabled, kn::lang() == kn::Lang::RU);
#endif
    if (mCardMotion) mCardMotion->stop();
    if (!enabled) return;
    mCardIdleSince = Clock::now();
    mCardPointerAt.reset();
    if (!mCardMotion) {
        mCardMotion = _new<ATimer>(33ms);
        connect(mCardMotion->fired, this, [this] {
            const bool visible = kn::ui::DepthCard::isPage(mCurrent.page) && !mInputLocked;
#if AUI_PLATFORM_EMSCRIPTEN
            const bool hadMotion = mCardHasMotion;
            mCardHasMotion = kn_card_motion_poll(visible && !mEdit.on);
            if (visible && mCardHasMotion && !mEdit.on) {
                const auto tilt = -glm::vec2 { kn_card_motion_axis(0), kn_card_motion_axis(1) };
                const bool wasFixed = std::exchange(mCurrent.cardFixedFrame, true);
                mCardPointerAt.reset();
                if (wasFixed && glm::distance(tilt, mCurrent.cardTilt) < 0.003f) return;
                mCurrent.cardTilt = tilt;
                redraw();
                return;
            }
            if (hadMotion && !mCardHasMotion) {
                mCardPointerAt = Clock::now();
                mCardPointerTilt = mCurrent.cardTilt;
            }
#endif
            if (!visible) return;
            const auto now = Clock::now();
            if (mCardPointerAt) {
                const auto elapsed = now - *mCardPointerAt;
                if (elapsed < 2500ms) return;
                if (elapsed < 3500ms) {
                    const float fade = std::chrono::duration<float>(elapsed - 2500ms).count();
                    mCurrent.cardTilt = mCardPointerTilt * (1.f - fade);
                    redraw();
                    return;
                }
                mCardPointerAt.reset();
                mCardIdleSince = now;
            }
            const float t = std::chrono::duration<float>(now - mCardIdleSince).count();
            const float fade = glm::min(t, 1.f);
            mCurrent.cardFixedFrame = false;
            mCurrent.cardTilt = fade * glm::vec2 { 0.38f * std::sin(t * 0.55f), 0.24f * std::sin(t * 0.39f) };
            redraw();
        });
    }
    mCardMotion->start();
}

void GameView::tiltDepthCard(glm::vec2 pos, bool touch) {
    if (mInputLocked || !kn::ui::DepthCard::isPage(mCurrent.page) || mCardHasMotion) return;
    const auto page = pageRect();
    if (page.size.x <= 0 || page.size.y <= 0) return;
    mCurrent.cardFixedFrame = touch;
    mCurrent.cardTilt = glm::clamp((pos - page.pos) / page.size * 2.f - 1.f, glm::vec2(-1), glm::vec2(1));
    mCardPointerTilt = mCurrent.cardTilt;
    mCardPointerAt = Clock::now();
    redraw();
}

void GameView::onMouseLeave() {
    AView::onMouseLeave();
    if (!kn::ui::DepthCard::isPage(mCurrent.page) || mCardHasMotion) return;
    mCardPointerTilt = mCurrent.cardTilt;
    mCardPointerAt = Clock::now() - 2500ms;
    redraw();
}

void GameView::drawDepthCard(PageState& state, IRenderer& render, const Rect& page) {
    render.rectangle(ASolidBrush { AColor(0.075f, 0.064f, 0.11f) }, page.pos, page.size);
    const auto& panel = state.page.panels.front();
    const auto& art = *panel.depthCard;
    auto keys = kn::ui::DepthCard::keys(art.resource);
    std::set<AString> requested(keys.begin(), keys.end());
    mImages.request(requested);
    kn::ui::DepthCard::Images images;
    for (auto i : std::views::iota(size_t(0), keys.size())) {
        if (const auto* entry = mImages.peek(keys[i])) images[i] = entry->image;
    }
    const auto* entry = mImages.peek(keys.front());
    if (!entry) return;
    const glm::vec2 imageSize = entry->size;
    const float scale = std::min(page.size.x * 0.81f / imageSize.x, page.size.y * 0.81f / imageSize.y);
    const glm::vec2 size = imageSize * scale;
    const glm::vec2 center = page.pos + page.size * 0.5f;
    if (!mCardGpuFailed) {
        try {
            if (!mDepthCard) mDepthCard = _new<kn::ui::DepthCard>();
            mDepthCard->draw(render, center, size, state.cardTilt, state.cardFixedFrame, images);
            return;
        } catch (const AException& e) {
            ALogger::warn("DepthCard") << e;
            mCardGpuFailed = true;
        }
    }
    if (auto* texture = mImages.get(keys.front(), render)) {
        render.rectangle(ATexturedBrush { .texture = texture->texture, .imageRendering = ImageRendering::SMOOTH },
                         center - size * 0.5f, size);
    }
}
