#pragma once

#include <AUI/Common/AString.h>
#include <AUI/Common/ATimer.h>
#include <AUI/View/AView.h>

#include <glm/glm.hpp>

#include <memory>

namespace kn::ui {

/// The colours of a PauseSky. `a` of each is how much of the page under the menu it hides: the sky is see-through in
/// places, almost opaque in its darkest colour.
struct SkyPalette {
    glm::vec4 deep;    // the darkest, almost opaque: where the gradient goes down to
    glm::vec4 mid;     // the gradient's top and the slow clouds of colour drifting through it
    glm::vec4 haze;    // the lightest clouds and the shafts of light from the corner
    glm::vec4 tint;    // clouds of a stronger colour between mid and haze
    glm::vec4 accent;  // a few faint clouds of the brightest colour
    glm::vec3 spark;   // the cores of the floating dots
    glm::vec3 warm;    // the few warm dots among them
    float shafts = 1;  // 0: no light from the corner
    float dots = 1;    // 0: no floating dots
    bool menu = false;  // the main menu's own opaque sky (PauseSky.cpp: menuSky), the colours are used as its palette
};

/// A dusty night indigo, a pale haze of light from the upper corner and a river of bokeh: the heaven of `pause`.
inline constexpr SkyPalette KUNI_SKY {
    .deep = { 0.055f, 0.06f, 0.15f, 0.96f },
    .mid = { 0.04f, 0.05f, 0.15f, 0.5f },
    .haze = { 0.40f, 0.43f, 0.64f, 0.42f },
    .tint = { 0.20f, 0.33f, 0.66f, 0.5f },     // Kuni's blue
    .accent = { 0.56f, 0.78f, 1.f, 0.24f },    // a light sky blue
    .spark = { 1.f, 1.f, 1.f },
    .warm = { 1.f, 0.93f, 0.66f },
    .shafts = 1.f,
};
/// The main menu, after the reference: deep night navy, black below; `haze` is the glow at the top edge, `tint` the big
/// out-of-focus discs, `mid` the lit navy, `spark`/`warm` the sparks.
inline constexpr SkyPalette MENU_SKY {
    .deep = { 0.008f, 0.012f, 0.05f, 1.f },
    .mid = { 0.078f, 0.106f, 0.212f, 1.f },   // #141b36
    .haze = { 0.56f, 0.56f, 0.92f, 1.f },
    .tint = { 0.72f, 0.74f, 0.92f, 1.f },
    .accent = { 0.f, 0.f, 0.f, 0.f },
    .spark = { 1.f, 1.f, 1.f },
    .warm = { 1.f, 0.93f, 0.7f },
    .menu = true,
};
/// Black and blood with slow bright-red clouds, no light and no dots: the sky of `pause_dark` («На краю контекста»).
inline constexpr SkyPalette BLOOD_SKY {
    .deep = { 0.f, 0.f, 0.f, 0.94f },
    .mid = { 0.20f, 0.f, 0.015f, 0.7f },
    .haze = { 0.62f, 0.02f, 0.03f, 0.26f },
    .tint = { 0.30f, 0.f, 0.05f, 0.45f },      // dark wine
    .accent = { 1.f, 0.16f, 0.08f, 0.12f },    // a bright scarlet
    .spark = { 1.f, 0.2f, 0.15f },
    .warm = { 1.f, 0.2f, 0.15f },
    .shafts = 0,
    .dots = 0,
};

/// The look of the game menu: its quiet loop (Audio::pause) and the sky behind its buttons.
struct PauseTheme {
    const char* music;
    const SkyPalette& sky;
};
/// The heaven: Kuni's blues and the calm loop.
inline constexpr PauseTheme CALM_PAUSE { .music = "pause", .sky = KUNI_SKY };
/// The bloody one: her disfigured face is under the menu, or she is sure to die (GameWindow::bloodyMenu).
inline constexpr PauseTheme BLOODY_PAUSE { .music = "pause_dark", .sky = BLOOD_SKY };

/**
 * The backdrop of the game menu, the whole screen, over the paused page: a gradient of see-through colours with soft
 * clouds drifting through it, shafts of light from the upper corner and a river of floating dots (sharp bright cores,
 * soft out-of-focus discs, a few warm ones). Three cheap passes (PauseSky.cpp): the smooth sky into a quarter-size framebuffer, stretched; the sparks and dots as one batch of quads. The view asks for a frame itself every 50 ms (~20 fps,
 * enough for something this slow). Without OpenGL: the darkest colour, flat.
 */
class PauseSky : public AView {
public:
    explicit PauseSky(const SkyPalette& palette);
    ~PauseSky() override;
    void render(ARenderContext ctx) override;
    /// The main menu sky only: its brightness (the screens opened from the menu shade it with their own dark layer, a
    /// gain keeps the sky visible through that)
    void setGain(float gain) { mGain = gain; redraw(); }

private:
    struct Gpu;
    SkyPalette mPalette;
    std::unique_ptr<Gpu> mGpu;
    bool mGpuFailed = false;
    float mGain = 1.f;
    _<ATimer> mTimer;
};

}   // namespace kn::ui
