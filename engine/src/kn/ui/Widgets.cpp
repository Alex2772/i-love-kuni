#include "Widgets.h"
#include "kn/Lang.h"

#include <AUI/Layout/AStackedLayout.h>
#include <array>
#include <chrono>
#include <random>
#include <AUI/Platform/AWindow.h>
#include <AUI/Render/IRenderer.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/AButton.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AScrollArea.h>
#include <AUI/View/AText.h>
#include <AUI/View/AViewContainer.h>

#include "kn/Resources.h"
#include "kn/layout/BubbleText.h"

using namespace declarative;
using namespace ass;
using namespace std::chrono_literals;

namespace kn::ui {

namespace {

/// The label of a manga button: its text, and under it the hint in small letters when there is one (kn::Option::hint).
_<AView> buttonLabel(const ass::Font& font, AString text, AString hint, AColor color, AColor hintColor) {
    auto label = AText::fromString(std::move(text)) AUI_OVERRIDE_STYLE { font, FontSize { 15_pt }, TextColor { color }, ATextAlign::CENTER, Expanding { 1, 0 } };
    if (hint.empty()) return label;
    return Vertical {
        label,
        AText::fromString(std::move(hint)) AUI_OVERRIDE_STYLE {
            font, FontSize { 11_pt }, TextColor { hintColor }, ATextAlign::CENTER, Expanding { 1, 0 }, Margin { 2_dp, 0, 0, 0 } },
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 } };
}

}   // namespace

_<AView> mangaButton(const ass::Font& font, AString text, std::function<void()> onClick, kn::Pov pov, AString hint) {
    if (pov == kn::Pov::KUNI) {
        return Button { buttonLabel(font, std::move(text), std::move(hint), KUNI_TEXT, KUNI_HINT_TEXT), std::move(onClick) }
            AUI_OVERRIDE_STYLE {
                // AButton's stock style paints a white square (BackgroundSolid) and a shadow under the image: it shows
                // through the transparent rounded corners of the PNG
                BackgroundSolid { AColor::TRANSPARENT_BLACK },
                BoxShadow { nullptr },
                kuniTexture(":img/ui/kuni_button.png"),
                Border { 0 },
                BorderRadius { 0 },
                Padding { 4_dp, 28_dp },
                MinSize { 260_dp, 44_dp },
                Margin { 4_dp },
                on_state::Hovered { BorderRadius { KUNI_RADIUS }, BoxShadow { 0, 0, 12_dp, KUNI_GLOW } },
                // pressed: dimmed, the text sinks by 2dp
                on_state::Activated { BorderRadius { KUNI_RADIUS }, BoxShadow { nullptr }, BoxShadowInner { 0, 2_dp, 12_dp, 2_dp, KUNI_PRESSED_SHADE }, Padding { 6_dp, 28_dp, 2_dp, 28_dp } },
            };
    }
    return Button { buttonLabel(font, std::move(text), std::move(hint), INK, HINT_TEXT), std::move(onClick) }
        AUI_OVERRIDE_STYLE {
            BackgroundSolid { AColor::WHITE },
            Border { 2_dp, INK },
            BorderRadius { 0 },
            Padding { 10_dp, 18_dp },
            MinSize { 260_dp, {} },
            Margin { 4_dp },
            on_state::Hovered { BackgroundSolid { PAPER_HOVER } },
            // pressed: darker screentone, the text sinks by 2dp
            on_state::Activated { BackgroundSolid { PAPER_PRESSED }, Padding { 12_dp, 18_dp, 8_dp, 18_dp } },
        };
}

namespace {

/// The place of a runaway button in the list of choices: as big as the button, empty. Tells the arena when it moves.
class RunawaySlot : public AView {
public:
    explicit RunawaySlot(_<AView> button) : mButton(std::move(button)) {}

    glm::ivec2 onIntrinsicMeasure(AConstraints constraints) override { return mButton->measure(constraints); }
    AMinMaxAxis onComputeIntrinsicMinMaxAxis(int height) override { return mButton->computeMinMaxAxis(height); }
    void onLayout(glm::ivec2 size) override {
        AView::onLayout(size);
        emit laidOut;
    }

    emits<> laidOut;

private:
    _<AView> mButton;
};

/// Transparent, as big as the overlay: the runaway button is placed here by hand, on its slot until the first jump, then
/// wherever it ran. A container takes clicks only through its children, so everything around the button stays clickable.
class RunawayArena : public AViewContainer {
public:
    RunawayArena(_<AView> button, _<RunawaySlot> slot) : mButton(std::move(button)), mSlot(std::move(slot)) {
        addView(mButton);
        AObject::connect(mSlot->laidOut, this, [this] {
            // follow the slot until the first jump; only on a real move, or layouts would chase each other every frame
            if (!mSpot && mButton->getPosition() != slotPosition()) requestLayout();
        });
    }

    /// Out of the way, along both axes: the farthest of a few random spots from where it stands now (the pointer is on it).
    void jump() {
        const glm::vec2 room = glm::vec2(getSize() - mButton->getSize()) - 2.f * EDGE;
        if (room.x <= 0 || room.y <= 0) return;
        const glm::vec2 from = glm::vec2(mButton->getPosition());
        std::uniform_real_distribution<float> unit(0.f, 1.f);
        glm::vec2 best = from;
        for (int i = 0; i < 12; ++i) {
            const glm::vec2 spot = EDGE + glm::vec2 { unit(mRandom), unit(mRandom) } * room;
            if (glm::distance(spot, from) > glm::distance(best, from)) best = spot;
        }
        mSpot = glm::ivec2(best);
        requestLayout();
    }

    void onLayout(glm::ivec2 size) override {
        AViewContainer::onLayout(size);
        const glm::ivec2 buttonSize = mSlot->getSize();
        // on its slot until it runs; afterwards kept inside when the window shrinks
        const glm::ivec2 at = mSpot ? glm::clamp(*mSpot, glm::ivec2(0), glm::max(glm::ivec2(0), size - buttonSize))
                                    : slotPosition();
        mButton->layout(at, buttonSize);
    }

private:
    static constexpr float EDGE = 16.f;   // px off the edges of the overlay
    _<AView> mButton;
    _<RunawaySlot> mSlot;
    AOptional<glm::ivec2> mSpot;
    std::minstd_rand mRandom { std::random_device {}() };

    glm::ivec2 slotPosition() const { return mSlot->getPositionInWindow() - getPositionInWindow(); }
};

}   // namespace

RunawayButton runawayButton(const ass::Font& font, AString text, std::function<void()> onClick, kn::Pov pov, AString hint, int dodges) {
    struct State {
        int left;
        std::chrono::steady_clock::time_point lastJump {};   // a finger tap is «enter», «pressed» and «clicked» at once: one jump
        std::function<void()> onClick;
    };
    auto state = std::make_shared<State>(State { .left = dodges, .onClick = std::move(onClick) });
    // while it still runs a click only makes it jump
    auto button = mangaButton(font, std::move(text), [state] {
        if (state->left <= 0) state->onClick();
    }, pov, std::move(hint));
    auto slot = _new<RunawaySlot>(button) AUI_OVERRIDE_STYLE { Margin { 4_dp } };   // the button's own margin
    auto arena = _new<RunawayArena>(button, slot) AUI_OVERRIDE_STYLE { Expanding() };
    auto run = [state, arenaPtr = arena.get()] {
        if (state->left <= 0) return;
        const auto now = std::chrono::steady_clock::now();
        if (now - state->lastJump < 250ms) return;
        state->lastJump = now;
        --state->left;
        arenaPtr->jump();
    };
    // both, for sure: the hover on a PC, the press of a finger on a phone (and of a mouse that came without a hover)
    AObject::connect(button->mouseEnter, arena, run);
    AObject::connect(button->pressed, arena, [run](APointerIndex) { run(); });
    AObject::connect(button->clicked, arena, run);
    return { .slot = std::move(slot), .arena = std::move(arena) };
}

namespace {

const ass::Font& monoFont() {
    static const ass::Font font { res::url("fonts/" + AString(layout::MONOSPACE_FONT)) };
    return font;
}

/// A Windows 95 bevel: two 1 px frames, `raised` or sunken. All sizes in px of the device.
void drawBevel(IRenderer& r, glm::vec2 size, float u, bool raised) {
    auto strip = [&](const AColor& c, glm::vec2 pos, glm::vec2 s) { r.rectangle(ASolidBrush { c }, pos, s); };
    const AColor& outerTL = raised ? WIN95_LIGHT : WIN95_DARK;
    const AColor& innerTL = raised ? WIN95_LIGHT2 : WIN95_SHADOW;
    const AColor& outerBR = raised ? WIN95_DARK : WIN95_LIGHT;
    const AColor& innerBR = raised ? WIN95_SHADOW : WIN95_LIGHT2;
    // bottom-right strips first: the top-left ones take the shared corner pixels
    strip(outerBR, { 0, size.y - u }, { size.x, u });
    strip(outerBR, { size.x - u, 0 }, { u, size.y });
    strip(innerBR, { u, size.y - 2 * u }, { size.x - 2 * u, u });
    strip(innerBR, { size.x - 2 * u, u }, { u, size.y - 2 * u });
    strip(outerTL, { 0, 0 }, { size.x - u, u });
    strip(outerTL, { 0, 0 }, { u, size.y - u });
    strip(innerTL, { u, u }, { size.x - 3 * u, u });
    strip(innerTL, { u, u }, { u, size.y - 3 * u });
}

/// A gray plate with a bevel, raised or sunken.
class Win95Panel : public AViewContainer {
public:
    explicit Win95Panel(bool sunken) : mSunken(sunken) {}
    void render(ARenderContext ctx) override {
        const float u = std::max(1.f, std::round((1_dp).getValuePx()));
        ctx.render.rectangle(ASolidBrush { WIN95_FACE }, { 0, 0 }, getSize());
        AViewContainer::render(ctx);
        // a card is a button too: pressed in while the pointer holds it
        drawBevel(ctx.render, getSize(), u, !mSunken && !(isPressed() && isMouseHover()));
    }

private:
    bool mSunken;
};

/// A push button of Windows 95: gray face, bevel, a dotted focus rectangle while the pointer is over it.
class Win95Button : public AViewContainer {
public:
    explicit Win95Button(AString text) {
        setLayout(std::make_unique<AStackedLayout>());
        addView(Label { std::move(text) } AUI_OVERRIDE_STYLE {
            monoFont(), FontSize { 12_pt }, TextColor { WIN95_DARK }, ATextAlign::CENTER, Padding { 7_dp, 18_dp } });
    }

    void render(ARenderContext ctx) override {
        const glm::vec2 size = getSize();
        const float u = std::max(1.f, std::round((1_dp).getValuePx()));
        ctx.render.rectangle(ASolidBrush { WIN95_FACE }, { 0, 0 }, size);
        AViewContainer::render(ctx);
        const bool down = isPressed() && isMouseHover();
        drawBevel(ctx.render, size, u, !down);
        if (isMouseHover() || hasFocus()) {
            // the dotted rectangle: 1 px dots every 2 px, three px inside the bevel
            const float in = 4.f * u;
            const AColor c = WIN95_DARK;
            for (float x = in; x < size.x - in; x += 2 * u) {
                ctx.render.rectangle(ASolidBrush { c }, { x, in }, { u, u });
                ctx.render.rectangle(ASolidBrush { c }, { x, size.y - in - u }, { u, u });
            }
            for (float y = in; y < size.y - in; y += 2 * u) {
                ctx.render.rectangle(ASolidBrush { c }, { in, y }, { u, u });
                ctx.render.rectangle(ASolidBrush { c }, { size.x - in - u, y }, { u, u });
            }
        }
    }
};

}   // namespace

_<AView> win95Button(AString text, std::function<void()> onClick) {
    auto b = _new<Win95Button>(std::move(text));
    AObject::connect(b->clicked, b, std::move(onClick));
    b->setExpanding({ 1, 0 });
    b->setMargin({ .left = int(3_dp), .right = int(3_dp) });
    b->setMinSize({ 300_dp, 0 });
    return b;
}

_<AViewContainer> win95Card(AString head, AString body, bool sunken) {
    auto card = _new<Win95Panel>(sunken);
    card->setContents(Vertical {
        Label { std::move(head) } AUI_OVERRIDE_STYLE {
            monoFont(), FontSize { 9_pt }, TextColor { AColor(0.25f, 0.25f, 0.25f) }, Margin { 0, 0, 3_dp, 0 } },
        Label { std::move(body) } AUI_OVERRIDE_STYLE { monoFont(), FontSize { 11_pt }, TextColor { WIN95_DARK } },
    });
    return card;
}

_<AView> win95Dialog(const ass::Font& font, AString title, AString text, std::vector<_<AView>> buttons) {
    // the window itself is the game's own night-blue card with the curls (kuni_card.png, like the history of the
    // interludes); only the player's buttons in it are Windows 95
    _<AViewContainer> row = Vertical {};
    for (auto& b : buttons) row->addView(std::move(b));
    _<AViewContainer> panel = Vertical {
        // the header band of the card holds the title
        AText::fromString(std::move(title)) AUI_OVERRIDE_STYLE {
            font, FontSize { 12_pt }, TextColor { KUNI_TEXT }, ATextAlign::CENTER, Expanding { 1, 0 },
            Padding { 0, 0 }, MinSize { 0, 22_dp }, Margin { 1_dp, 0, 13_dp, 0 } },
        AText::fromString(std::move(text)) AUI_OVERRIDE_STYLE {
            font, FontSize { 14_pt }, TextColor { KUNI_TEXT }, Expanding { 1, 0 }, Margin { 8_dp, 22_dp, 14_dp, 22_dp } },
        row AUI_OVERRIDE_STYLE { Margin { 0, 34_dp, 26_dp, 22_dp } },
    } AUI_OVERRIDE_STYLE {
        kuniTexture(":img/ui/kuni_card.png"),
        Padding { 6_dp, 6_dp },
        // as wide as the screen allows, up to 420dp: a fixed width stuck out of a phone (393pt on iPhone); the text
        // wraps instead
        Expanding { 1, 0 },
        MaxSize { 420_dp, {} },
    };
    return panel;
}

_<AView> vnButton(const ass::Font& font, AString text, std::function<void()> onClick) {
    return Button { AText::fromString(std::move(text)) AUI_OVERRIDE_STYLE { font, FontSize { 14_pt }, TextColor { AColor(0.95f, 0.97f, 1.f) }, ATextAlign::CENTER, Expanding { 1, 0 } },
                    std::move(onClick) }
        AUI_OVERRIDE_STYLE {
            BackgroundSolid { AColor(0.03f, 0.04f, 0.09f, 0.85f) },
            Border { 2_dp, AColor(0.78f, 0.86f, 0.98f) },
            BorderRadius { 0 },
            Padding { 8_dp, 18_dp },
            MinSize { 320_dp, {} },
            Margin { 3_dp },
            // the bar lights up like the selected line of a VN menu; pressed: brighter, the frame turns white
            on_state::Hovered { BackgroundSolid { AColor(0.13f, 0.18f, 0.34f, 0.9f) } },
            on_state::Activated { BackgroundSolid { AColor(0.22f, 0.3f, 0.52f, 0.95f) }, Border { 2_dp, AColor::WHITE } },
        };
}

_<AView> smallButton(const ass::Font& font, AString text, std::function<void()> onClick, bool active) {
    return Button { Label { std::move(text) } AUI_OVERRIDE_STYLE {
                        font, FontSize { 11_pt }, TextColor { active ? INK : AColor::WHITE } },
                    std::move(onClick) }
        AUI_OVERRIDE_STYLE {
            BackgroundSolid { active ? AColor::WHITE : INK },
            Border { 1_dp, AColor(1, 1, 1, 0.7f) },
            BorderRadius { 0 },
            Padding { 3_dp, 10_dp },
            Margin { 2_dp },
            MinSize { 0, 0 },
            on_state::Hovered { BackgroundSolid { active ? PAPER_HOVER : AColor(0.24f, 0.24f, 0.26f) } },
            on_state::Activated { BackgroundSolid { active ? PAPER_PRESSED : AColor(0.38f, 0.38f, 0.4f) } },
        };
}

_<AView> langFlags(Lang current, std::function<void(Lang)> onPick) {
    struct Flag {
        Lang lang;
        const char* image;
    };
    static constexpr std::array FLAGS = { Flag { Lang::EN, ":img/ui/flag_us.svg" }, Flag { Lang::RU, ":img/ui/flag_ru.svg" } };
    auto row = Horizontal {} AUI_OVERRIDE_STYLE { Margin { 12_dp, 0, 4_dp, 0 } };
    for (const auto& f : FLAGS) {
        const bool chosen = f.lang == current;
        auto flag = _new<AView>() AUI_OVERRIDE_STYLE {
            BackgroundImage { AString(f.image), {}, {}, Sizing::FIT },
            FixedSize { 57_dp, 30_dp },   // 19:10, the proportions of the American flag; the Russian one is fitted in
            Border { 3_dp, chosen ? AColor::WHITE : AColor(0, 0, 0, 0) },
            Margin { 0, 8_dp },
            ACursor::POINTER,
            Opacity { chosen ? 1.f : 0.45f },
            on_state::Hovered { Opacity { chosen ? 1.f : 0.75f } },
        };
        AObject::connect(flag->clicked, flag, [lang = f.lang, chosen, onPick] {
            if (!chosen) onPick(lang);
        });
        row->addView(flag);
    }
    return Centered { row };
}

_<AView> mangaCheckBox(const ass::Font& font, AString text, bool checked, std::function<void(bool)> onChange) {
    auto fill = [](bool on) { return BackgroundSolid { on ? AColor::WHITE : AColor(0, 0, 0, 0) }; };
    auto mark = _new<AView>();
    mark->setCustomStyle({ fill(checked), Expanding {} });
    auto row = Horizontal {
        Stacked { mark } AUI_OVERRIDE_STYLE {
            FixedSize { 20_dp, 20_dp }, Border { 2_dp, AColor::WHITE }, Padding { 5_dp }, Margin { 0, 8_dp, 0, 0 } },
        Label { std::move(text) } AUI_OVERRIDE_STYLE { font, FontSize { 14_pt }, TextColor { AColor::WHITE } },
    } AUI_OVERRIDE_STYLE {
        ACursor::POINTER,
        Padding { 3_dp, 6_dp },
        Margin { 7_dp, 0 },
        // a faint white wash on the dark shade under the pointer, stronger while pressed
        on_state::Hovered { BackgroundSolid { AColor(1, 1, 1, 0.08f) } },
        on_state::Activated { BackgroundSolid { AColor(1, 1, 1, 0.16f) } },
    };
    AObject::connect(row->clicked, row, [mark, fill, checked, onChange = std::move(onChange)]() mutable {
        checked = !checked;
        mark->setCustomStyle({ fill(checked), Expanding {} });
        onChange(checked);
    });
    return row;
}

namespace {
/// An AScrollArea that does not hold the window up. AWindow::getMinimumSize measures the contents with an unlimited
/// height, and a scroll area answers that with the full height of what it scrolls: the window (the canvas on iPhone)
/// could not get shorter than the menu, so the menu was laid out taller than the screen and never scrolled.
class FillScroll : public AScrollArea {
public:
    FillScroll() = default;

protected:
    glm::ivec2 onIntrinsicMeasure(AConstraints constraints) override {
        auto size = AScrollArea::onIntrinsicMeasure(constraints);
        if (constraints.isUnlimitedBlock()) size.y = constraints.minBlock;   // it fills what it is given
        return size;
    }
};
}   // namespace

_<AView> centeredScroll(_<AView> content) {
    auto scroll = _new<FillScroll>();
    scroll->setContents(Centered { std::move(content) } AUI_OVERRIDE_STYLE { Expanding(), Padding { 8_dp, 0 } });
    scroll->setExpanding();
    return scroll;
}

_<AView> screen(const ass::Font& font, AString title, _<AView> body, std::function<void()> onBack, ScreenArgs args) {
    // an empty title draws no header: the caller (ui::showOthers) puts its own title inside the scrolled body
    _<AViewContainer> result = Vertical {
        body AUI_OVERRIDE_STYLE { Expanding() },
        Centered { mangaButton(font, tr(args.exit.label), std::move(onBack)) } AUI_OVERRIDE_STYLE {
            Margin { 8_dp, 0, 12_dp, 0 } },
    };
    if (!title.empty()) {
        result->addView(0, AText::fromString(std::move(title)) AUI_OVERRIDE_STYLE {
            font, FontSize { 26_pt }, TextColor { AColor::WHITE }, ATextAlign::CENTER, Margin { 16_dp, 0, 8_dp, 0 } });
    }
    if (!args.exit.footnote.empty()) {
        result->addView(AText::fromString(std::move(args.exit.footnote)) AUI_OVERRIDE_STYLE {
            font, FontSize { 11_pt }, TextColor { DIM_TEXT }, ATextAlign::CENTER, Margin { 0, 0, 12_dp, 0 } });
    }
    // the column grows up to 800_dp wide, not further: a wide monitor does not stretch the lines across it
    const int grow = args.fullscreen ? 1 : 0;
    auto centered = Centered { result AUI_OVERRIDE_STYLE { Padding { 0, 12_dp }, MaxSize { 800_dp, {} }, Expanding { grow, grow } } };
    if (args.transparent) return centered AUI_OVERRIDE_STYLE { Expanding() };
    return centered AUI_OVERRIDE_STYLE { BackgroundSolid { SHADE }, Expanding() };
}

}   // namespace kn::ui
