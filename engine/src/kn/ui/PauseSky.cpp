#include "PauseSky.h"

#include <AUI/GL/Framebuffer.h>
#include <AUI/GL/Program.h>
#include <AUI/GL/RenderTarget/TextureRenderTarget.h>
#include <AUI/GL/Texture2D.h>
#include <AUI/GL/Vao.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Render/IRenderer.h>

#include <array>
#include <chrono>
#include <cmath>

using namespace std::chrono_literals;

namespace kn::ui {

namespace {
constexpr auto LOG_TAG = "PauseSky";
constexpr unsigned DOWNSCALE = 4;   // the smooth part of the sky is drawn at 1/4 of the size (1/16 of the pixels) and stretched
constexpr unsigned MENU_SPARKS = 200;
constexpr unsigned PAUSE_DOTS = 110;
constexpr auto FRAME = 50ms;   // ~20 fps: everything in it moves over seconds
/// The sky's time runs from the start of the game, not of the view: the next pause goes on with the same sky, like its
/// music does (Audio::pause), instead of the same first second every time.
const auto EPOCH = std::chrono::steady_clock::now();

const gl::Program::Uniform U_TRANSFORM("uTransform");
const gl::Program::Uniform U_RES("uRes");
const gl::Program::Uniform U_TIME("uTime");
const gl::Program::Uniform U_DEEP("uDeep");
const gl::Program::Uniform U_MID("uMid");
const gl::Program::Uniform U_HAZE("uHaze");
const gl::Program::Uniform U_TINT("uTint");
const gl::Program::Uniform U_ACCENT("uAccent");
const gl::Program::Uniform U_SPARK("uSpark");
const gl::Program::Uniform U_WARM("uWarm");
const gl::Program::Uniform U_SHAFTS("uShafts");
const gl::Program::Uniform U_TEX("uTex");
const gl::Program::Uniform U_MENU("uMenu");
const gl::Program::Uniform U_GAIN("uGain");

// GLSL 100: WebGL 1 and 2, GLES, desktop GL. vUv: 0..1 over the view, y down.
// Three passes: the smooth sky (BG_*) into a small framebuffer; that framebuffer stretched over the view (BLIT_*); the sharp
// sparks and dots (SPRITE_*) as one batch of quads over it, each one's place computed in the vertex shader. A pixel never
// loops over hundreds of sparks: it only runs the fragment shader of the few quads that cover it.
constexpr auto BG_VS = R"(
attribute vec2 aPos;
uniform vec2 uRes;
varying vec2 vUv;
void main() { vUv = aPos / uRes; gl_Position = vec4(vUv.x * 2.0 - 1.0, 1.0 - vUv.y * 2.0, 0.0, 1.0); }
)";
constexpr auto BLIT_VS = R"(
attribute vec2 aPos;
uniform mat4 uTransform;
uniform vec2 uRes;
varying vec2 vUv;
void main() { vUv = aPos / uRes; gl_Position = uTransform * vec4(aPos, 0.0, 1.0); }
)";
constexpr auto BLIT_FS = R"(
uniform sampler2D uTex;
varying vec2 vUv;
void main() { gl_FragColor = texture2D(uTex, vec2(vUv.x, 1.0 - vUv.y)); }
)";

// Layers are laid over each other with their own alphas (premultiplied inside and out): the page under the menu shows
// through the thin ones
constexpr auto BG_FS = R"(
uniform vec2 uRes;
uniform float uTime;
uniform vec4 uDeep;
uniform vec4 uMid;
uniform vec4 uHaze;
uniform vec4 uTint;
uniform vec4 uAccent;
uniform float uShafts;
uniform float uMenu;
uniform float uGain;
varying vec2 vUv;

float hash(float n) { return fract(sin(n * 127.1) * 43758.5453); }

// Interleaved gradient noise, -1..1: static per screen pixel, so it does not shimmer. Added at ~1 level of 8 bits to break up
// the visible bands of the smooth gradients.
float dither() {
    float n = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
    return n * 2.0 - 1.0;
}

// `c` (straight colour) over `dst` (premultiplied) with alpha `a`
vec4 over(vec4 dst, vec3 c, float a) { return vec4(c * a + dst.rgb * (1.0 - a), a + dst.a * (1.0 - a)); }

// The main menu, after the reference: a deep night navy going to black at the bottom and in the corners, a hot white-lavender
// glow at the middle of the top edge (no rays), big faint out-of-focus discs above the middle. Fully opaque. (The dense
// cluster of tiny sharp sparks is the sprites'.)
vec3 menuSky(vec2 q, float aspect, float t) {
    float x = q.x / aspect;   // 0..1 across
    float y = q.y;
    // the night: lighter up and across, black at the bottom, darker towards the sides
    float v = smoothstep(1.05, 0.05, y);
    vec3 col = mix(uDeep.rgb, uMid.rgb, v * v * (3.0 - 2.0 * v));
    float side = abs(x - 0.5) * 2.0;
    col *= 1.0 - 0.55 * side * side * smoothstep(0.2, 1.0, y + 0.3);
    col += uMid.rgb * 0.25 * exp(-pow((y - 0.35) * 2.2, 2.0)) * (1.0 - side * 0.7);

    // the glow: a hot spot at the very top edge pulling down the centre as a soft column that fades out about half way
    // (no rays); it breathes in brightness and length, and sways a little sideways
    float sway = 0.012 * sin(t * 0.31) * aspect;
    float breathe = 0.82 + 0.13 * sin(t * 0.9) + 0.07 * sin(t * 2.3 + 1.3);   // ~7 s breath, a faint shimmer on it
    float reach = 1.0 + 0.18 * sin(t * 0.6 + 0.8);                             // the column's length breathes too
    float dx = (x - 0.5) * aspect + sway;
    float dy = y + 0.02;
    float hot = exp(-(dx * dx / 0.016 + dy * dy / 0.01));
    float halo = exp(-(dx * dx / 0.08 + dy * dy / (0.16 * reach * reach)));
    float column = exp(-dx * dx / (0.05 + 0.03 * dy)) * exp(-dy * 1.5 / reach) * smoothstep(0.0, 0.08, dy);
    col += uHaze.rgb * (hot * 1.3 + halo * 0.55 + column * 0.75) * breathe;

    // big soft discs, mostly above the middle, drifting; a lighter rim
    for (int i = 0; i < 16; i++) {
        float f = float(i);
        float h1 = hash(f + 101.0), h2 = hash(f + 111.0), h3 = hash(f + 121.0), h4 = hash(f + 131.0);
        vec2 c = vec2(aspect * (0.35 + 0.55 * h1 + 0.01 * sin(t * 0.05 + f)),
                      0.1 + 0.5 * h2 + 0.012 * sin(t * (0.04 + 0.03 * h3) + f * 2.0));
        float r = 0.04 + 0.05 * h3;
        float l = length(q - c);
        float disc = smoothstep(r, r * 0.82, l) * (0.7 + 0.3 * smoothstep(r * 0.5, r, l));
        col += uTint.rgb * disc * (0.07 + 0.05 * h4);
    }
    return clamp(col * uGain, 0.0, 1.0);
}

void main() {
    float aspect = uRes.x / uRes.y;
    vec2 q = vec2(vUv.x * aspect, vUv.y);   // square units, the height is 1
    float t = uTime;
    if (uMenu > 0.5) {
        gl_FragColor = vec4(clamp(menuSky(q, aspect, t) + dither() / 255.0, 0.0, 1.0), 1.0);
        return;
    }

    // the gradient: the almost opaque deep at the bottom and the corners, the thinner mid up and across
    float up = smoothstep(1.1, 0.0, vUv.y + 0.25 * sin(t * 0.04 + vUv.x * 2.1));
    vec4 g = mix(uDeep, uMid, up);
    vec4 col = vec4(g.rgb * g.a, g.a);

    // slow clouds of colour drifting through it, each as see-through as its colour: two of each of the four
    for (int i = 0; i < 8; i++) {
        float f = float(i);
        float h = hash(f + 1.0), k = hash(f + 11.0);
        vec2 c = vec2(aspect * (0.5 + 0.5 * sin(t * (0.017 + 0.013 * h) + h * 6.283)),
                      0.5 + 0.45 * cos(t * (0.013 + 0.011 * k) + k * 6.283));
        float r = 0.25 + 0.3 * hash(f + 21.0);
        vec2 d = q - c;
        float w = exp(-dot(d, d) / (r * r));
        float m = mod(f, 4.0);
        vec4 cl = m < 0.5 ? uMid : m < 1.5 ? uTint : m < 2.5 ? uHaze : uAccent;
        col = over(col, cl.rgb, cl.a * w * (0.55 + 0.3 * h));
    }

    // shafts of light from beyond the upper left corner: wide and soft, a faint grain of streaks inside, swaying
    if (uShafts > 0.0) {
        vec2 src = vec2(-0.25, -0.35);
        vec2 v = q - src;
        float ang = atan(v.x, v.y);
        float dist = length(v);
        float light = 0.0;
        for (int i = 0; i < 3; i++) {
            float f = float(i);
            float a = 0.42 + 0.28 * f + 0.05 * sin(t * (0.023 + 0.009 * f) + f * 2.1);
            float w = 0.13 - 0.03 * f;
            float x = (ang - a) / w;
            float breathe = 0.7 + 0.3 * sin(t * (0.05 + 0.02 * f) + f * 1.7);
            light += exp(-x * x) * breathe * (1.0 - 0.3 * f);
        }
        light *= 0.85 + 0.15 * sin(ang * 47.0 + t * 0.08) * sin(ang * 23.0 - t * 0.05);
        light *= exp(-dist * 0.75) * smoothstep(0.0, 0.25, dist);
        col = over(col, uHaze.rgb, clamp(light * uHaze.a * uShafts, 0.0, 1.0));
    }
    col.rgb = clamp(col.rgb + dither() * col.a / 255.0, 0.0, 1.0);   // premultiplied, so the noise scales with the alpha
    gl_FragColor = col;   // premultiplied
}
)";

// The sparks (menu) and the floating dots (pause): quad `i` of the batch is sprite `aId`; its place, size and colour are
// worked out here from the hash of the id, the same as the fragment shader used to for every pixel. aCorner is -1..1.
constexpr auto SPRITE_VS = R"(
attribute vec2 aCorner;
attribute float aId;
uniform mat4 uTransform;
uniform vec2 uRes;
uniform float uTime;
uniform float uMenu;
uniform float uGain;
uniform vec3 uSpark;
uniform vec3 uWarm;
varying vec2 vLocal;   // in radii of the sprite
varying vec4 vColor;   // rgb; a: how strong
varying float vKind;   // 0: menu spark (added), 1: dot's spark, 2: dot's soft disc

float hash(float n) { return fract(sin(n * 127.1) * 43758.5453); }

void main() {
    float aspect = uRes.x / uRes.y;
    float t = uTime;
    float f = aId;
    vec2 c;
    float r, ext;
    if (uMenu > 0.5) {
        float h1 = hash(f + 201.0), h2 = hash(f + 211.0), h3 = hash(f + 221.0), h4 = hash(f + 231.0), h5 = hash(f + 241.0);
        float stray = h5 < 0.12 ? 1.0 : 0.0;
        float px = stray > 0.5 ? h1 : 0.5 + (h1 + h2 + h3 - 1.5) * 0.32;
        float py = stray > 0.5 ? h2 : 0.45 + (h2 + h4 + h5 - 1.5) * 0.26;
        c = vec2(px * aspect + 0.01 * sin(t * (0.2 + 0.3 * h3) + f),
                 py + 0.012 * sin(t * (0.15 + 0.3 * h1) + f * 1.7));
        r = 0.0016 + 0.0034 * h4 * h4;
        ext = 8.0;
        float tw = 0.7 + 0.3 * sin(t * (0.6 + 1.4 * h3) + f * 3.1);
        vec3 c3 = hash(f + 251.0) < 0.1 ? uWarm : uSpark;
        vColor = vec4(c3 * tw * (stray > 0.5 ? 0.6 : 1.0) * (0.6 + 0.4 * h2) * uGain, 1.0);
        vKind = 0.0;
    } else {
        float h1 = hash(f + 41.0), h2 = hash(f + 51.0), h3 = hash(f + 61.0), h4 = hash(f + 71.0), h5 = hash(f + 81.0);
        float span = aspect + 0.5;
        float x = fract(h1 + t * (0.003 + 0.009 * h2) / span) * span - 0.25;
        float river = 0.4 + 0.22 * (x / aspect) + 0.06 * sin(x * 2.3 + t * 0.04);
        float spread = h5 < 0.8 ? 0.13 : 0.9;   // most along the river, some anywhere
        float y = river + (h3 + h4 - 1.0) * spread + 0.012 * sin(t * (0.3 + 0.4 * h2) + f);
        c = vec2(x, y);
        vec3 col = hash(f + 91.0) < 0.14 ? uWarm : uSpark;
        float edge = smoothstep(-0.25, -0.05, x) * smoothstep(aspect + 0.25, aspect + 0.05, x);
        if (h2 < 0.3) {
            // a bokeh disc: small, soft-edged, see-through, a little brighter in its middle
            r = 0.006 + 0.014 * h4;
            ext = 1.05;
            vColor = vec4(col, (0.16 + 0.22 * h3) * edge);
            vKind = 2.0;
        } else {
            // a spark: a sharp core and a small glow, twinkling
            r = 0.0015 + 0.004 * h4 * h4;
            ext = 9.0;
            float twinkle = 0.6 + 0.4 * sin(t * (0.7 + 1.5 * h3) + f * 3.1);
            vColor = vec4(col, twinkle * (0.65 + 0.35 * h1) * edge);
            vKind = 1.0;
        }
    }
    vLocal = aCorner * ext;
    vec2 q = c + aCorner * ext * r;
    gl_Position = uTransform * vec4(q * uRes.y, 0.0, 1.0);
}
)";
constexpr auto SPRITE_FS = R"(
varying vec2 vLocal;
varying vec4 vColor;
varying float vKind;
void main() {
    float k = length(vLocal);
    if (vKind < 0.5) {
        // added to the night
        float core = smoothstep(1.0, 0.25, k) + exp(-k * k / 14.0) * 0.35;
        gl_FragColor = vec4(vColor.rgb * core, 0.0);
    } else if (vKind < 1.5) {
        float core = smoothstep(1.0, 0.3, k);
        float glow = exp(-k * k / 18.0) * 0.5;
        gl_FragColor = vec4(vColor.rgb, clamp((core + glow) * vColor.a, 0.0, 1.0));
    } else {
        float disc = smoothstep(1.0, 0.55, k) * (0.75 + 0.25 * smoothstep(0.6, 0.0, k));
        gl_FragColor = vec4(vColor.rgb, disc * vColor.a);
    }
}
)";

using ColorTarget = gl::TextureRenderTarget<gl::InternalFormat::RGBA8, gl::Type::UNSIGNED_BYTE, gl::Format::RGBA>;

}   // namespace


struct PauseSky::Gpu {
    gl::Program bg, blit, sprites;
    gl::Vao quad, batch;
    gl::Framebuffer fb;
    _<ColorTarget> color;

    Gpu(const SkyPalette& palette) {
        const auto build = [](gl::Program& p, const char* vs, const char* fs, std::initializer_list<const char*> attributes) {
            p.loadBoth(vs, fs);
            GLuint i = 0;
            for (const auto name : attributes) p.bindAttribute(i++, name);
            p.compile();
        };
        build(bg, BG_VS, BG_FS, { "aPos" });
        build(blit, BLIT_VS, BLIT_FS, { "aPos" });
        build(sprites, SPRITE_VS, SPRITE_FS, { "aCorner", "aId" });

        fb.setSupersamplingRatio(1);
        fb.resize({ 1, 1 });
        color = _new<ColorTarget>();
        fb.attach(color, GL_COLOR_ATTACHMENT0);
        color->texture().setupClampToEdge();
        color->texture().setupLinear();   // stretched: that is what makes it cheap and soft
        fb.bind();
        if (const auto status = glCheckFramebufferStatus(GL_FRAMEBUFFER); status != GL_FRAMEBUFFER_COMPLETE) {
            throw AException("pause sky framebuffer: status {:#x}"_format(status));
        }

        // one batch: four corners per sprite, the sprite's number on each of them
        const unsigned count = palette.menu ? MENU_SPARKS : palette.dots > 0 ? PAUSE_DOTS : 0;
        std::vector<glm::vec2> corners;
        std::vector<float> ids;
        std::vector<uint16_t> indices;
        for (unsigned i = 0; i < count; ++i) {
            const auto base = uint16_t(corners.size());
            for (const glm::vec2 corner : { glm::vec2 { -1, -1 }, glm::vec2 { 1, -1 }, glm::vec2 { 1, 1 }, glm::vec2 { -1, 1 } }) {
                corners.push_back(corner);
                ids.push_back(float(i));
            }
            for (const uint16_t k : { 0, 1, 2, 0, 2, 3 }) indices.push_back(uint16_t(base + k));
        }
        batchSize = count;
        if (count == 0) return;
        batch.insert(0, AArrayView<glm::vec2>(corners), "corner");
        batch.insert(1, AArrayView<float>(ids), "id");
        batch.indices(AArrayView<uint16_t>(indices));
    }

    unsigned batchSize = 0;
};

PauseSky::PauseSky(const SkyPalette& palette) : mPalette(palette), mTimer(_new<ATimer>(FRAME)) {
    setExpanding();
    connect(mTimer->fired, this, [this] { redraw(); });
    mTimer->start();
}

PauseSky::~PauseSky() = default;

void PauseSky::render(ARenderContext ctx) {
    AView::render(ctx);
    const glm::vec2 size(getSize());
    if (size.x < 1 || size.y < 1) return;
    const auto flat = [&] {
        ctx.render.rectangle(ASolidBrush { AColor(mPalette.deep.r, mPalette.deep.g, mPalette.deep.b, mPalette.deep.a) }, { 0, 0 }, size);
    };
    if (mGpuFailed) return flat();

    // whatever the renderer had bound comes back after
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
        ctx.render.setBlending(Blending::NORMAL);
    };
    if (!mGpu) {
        try {
            mGpu = std::make_unique<Gpu>(mPalette);
        } catch (const AException& e) {
            ALogger::err(LOG_TAG) << "no shader for the pause sky: " << e;
            mGpuFailed = true;
            mGpu.reset();
            return flat();
        }
    }
    auto& g = *mGpu;
    const std::array<glm::vec2, 4> pos { glm::vec2 { 0, 0 }, glm::vec2 { size.x, 0 }, size, glm::vec2 { 0, size.y } };
    constexpr std::array<uint16_t, 6> QUAD { 0, 1, 2, 0, 2, 3 };
    g.quad.insert(0, AArrayView<glm::vec2>(pos), "pos");
    g.quad.indices(AArrayView<uint16_t>(QUAD));
    // seconds of the game, not of the clock's epoch: a float of the uptime steps by tens of milliseconds
    const float time = std::fmod(std::chrono::duration<float>(std::chrono::steady_clock::now() - EPOCH).count(), 3600.f);

    // 1. the smooth sky into the small framebuffer (premultiplied; every texel is written)
    const glm::uvec2 small = glm::max(glm::uvec2(glm::round(size / float(DOWNSCALE))), glm::uvec2(1));
    if (g.fb.size() != small) g.fb.resize(small);
    g.fb.bind();
    glViewport(0, 0, GLsizei(small.x), GLsizei(small.y));
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_BLEND);
    {
        auto& p = g.bg;
        p.use();
        p.set(U_RES, size);
        p.set(U_TIME, time);
        p.set(U_DEEP, mPalette.deep);
        p.set(U_MID, mPalette.mid);
        p.set(U_HAZE, mPalette.haze);
        p.set(U_TINT, mPalette.tint);
        p.set(U_ACCENT, mPalette.accent);
        p.set(U_SHAFTS, mPalette.shafts);
        p.set(U_MENU, mPalette.menu ? 1.f : 0.f);
        p.set(U_GAIN, mGain);
        g.quad.drawElements();
    }

    // 2. back to the window: the small sky stretched over the view (see-through where it is thin)
    if (previous) previous->bind();
    else gl::Framebuffer::unbind();
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    if (stencil) glEnable(GL_STENCIL_TEST);
    if (scissor) glEnable(GL_SCISSOR_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    {
        auto& p = g.blit;
        p.use();
        p.set(U_TRANSFORM, ctx.render.getTransform());
        p.set(U_RES, size);
        p.set(U_TEX, 0);
        g.color->texture().bind(0);
        g.quad.drawElements();
    }

    // 3. the sharp sparks or dots at full size, all in one draw
    if (g.batchSize > 0) {
        if (mPalette.menu) glBlendFunc(GL_ONE, GL_ONE);   // light added to the night
        else glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        auto& p = g.sprites;
        p.use();
        p.set(U_TRANSFORM, ctx.render.getTransform());
        p.set(U_RES, size);
        p.set(U_TIME, time);
        p.set(U_MENU, mPalette.menu ? 1.f : 0.f);
        p.set(U_GAIN, mGain);
        p.set(U_SPARK, mPalette.spark);
        p.set(U_WARM, mPalette.warm);
        g.batch.drawElements();
    }
}

}   // namespace kn::ui
