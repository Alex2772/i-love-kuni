#pragma once

/// Manga-styled AUI widgets shared by the menu screens.

#include <AUI/ASS/ASS.h>
#include <AUI/View/AView.h>

#include <functional>

#include "kn/Lang.h"
#include "kn/Page.h"

namespace kn::ui {

inline const AColor INK { 0.07f, 0.07f, 0.08f };
inline const AColor SHADE { 0.05f, 0.05f, 0.06f, 0.9f };   // behind menu screens
inline const AColor DIM_TEXT { 0.75f, 0.75f, 0.75f };

inline const AColor KUNI_TEXT { 0.85f, 0.92f, 1.f };   // pale moonlight on the night-blue Kuni theme
/// The hint under the text of a choice button (kn::Option::hint): a screentone gray on the paper, dimmer moonlight on Kuni's.
inline const AColor HINT_TEXT { 0.38f, 0.38f, 0.4f };
inline const AColor KUNI_HINT_TEXT { 0.66f, 0.74f, 0.86f };

/// The white paper of the buttons, slots and cards under the pointer (on_state::Hovered) and under a press
/// (on_state::Activated): it takes a screentone gray, darker while pressed.
inline const AColor PAPER_HOVER { 0.87f, 0.87f, 0.88f };
inline const AColor PAPER_PRESSED { 0.72f, 0.72f, 0.74f };

/// The night-blue texture (kuni_button.png, kuni_card.png) can't be tinted (SPLIT_2X2 ignores BackgroundImage's
/// overlay color): under the pointer it glows with moonlight around its rounded edge (KUNI_RADIUS), pressed it is
/// pushed in, its edges in shadow (an inner shadow is drawn over the background image).
inline const AColor KUNI_GLOW { 0.72f, 0.84f, 1.f, 0.9f };
inline const AColor KUNI_PRESSED_SHADE { 0.f, 0.f, 0.03f, 0.7f };
inline const AMetric KUNI_RADIUS = 8_dp;

/// The night-blue texture `url` as a background, its ends ornamented (SPLIT_2X2).
inline ass::BackgroundImage kuniTexture(AStringView url) {
    return ass::BackgroundImage { AString(url), {}, {}, ass::Sizing::SPLIT_2X2, {}, 1.5f };
}

/// Big white button with an ink border (menus, choices). In Kuni's POV (interludes) it is the night-blue textured
/// button (assets/img/ui/kuni_button.png, drawn with SPLIT_2X2: only the ends are ornamented). `hint` is a small line
/// under the text (kn::Option::hint): where the road of a choice leads.
_<AView> mangaButton(const ass::Font& font, AString text, std::function<void()> onClick, kn::Pov pov = kn::Pov::PAPIK,
                     AString hint = {});

/// A mangaButton that runs away (kn::runaway), Doki Doki style: it jumps anywhere over the choice overlay, along both
/// axes, when the cursor comes (PC), when a finger presses it (phone) or when it is clicked. `dodges` times; after that
/// it stays where it landed, a plain button, and `onClick` fires. A touch tap is a «pseudo-click»: the button jumps out
/// from under the finger, nothing is picked.
struct RunawayButton {
    _<AView> slot;    // keeps the button's place in the list of choices
    _<AView> arena;   // transparent, over the whole overlay: the button itself lives here; only the button takes clicks
};
RunawayButton runawayButton(const ass::Font& font, AString text, std::function<void()> onClick, kn::Pov pov, AString hint, int dodges);

/// A line of the VN menu (kn::vn() screens): a dark translucent bar with a pale frame, like the VN text box.
_<AView> vnButton(const ass::Font& font, AString text, std::function<void()> onClick);

/// The player's own voice (the fourth wall, kn::ChoiceFrom::PLAYER) is a Windows 95 dialog, all drawn in code: #c0c0c0,
/// square, a 2 px bevel (white / #dfdfdf on the top-left, black / #808080 on the bottom-right; inverted when pressed),
/// a dotted focus rectangle on hover, AdwaitaMono text. The window around the buttons is the game's own card.
inline const AColor WIN95_FACE { 192 / 255.f, 192 / 255.f, 192 / 255.f };
inline const AColor WIN95_LIGHT { 1.f, 1.f, 1.f };
inline const AColor WIN95_LIGHT2 { 223 / 255.f, 223 / 255.f, 223 / 255.f };
inline const AColor WIN95_SHADOW { 128 / 255.f, 128 / 255.f, 128 / 255.f };
inline const AColor WIN95_DARK { 0.f, 0.f, 0.f };

_<AView> win95Button(AString text, std::function<void()> onClick);

/// A card of the history log in the player's voice (a minigame): the Windows 95 plate, the same gray bevel as the buttons;
/// `sunken` (the page the reader is on) is pressed in. The caller sets its Padding and Margin.
_<AViewContainer> win95Card(AString head, AString body, bool sunken);

/// A message window of the game's own style (the night-blue card with the curls, assets/img/ui/kuni_card.png): `title` in
/// its header band, `text`, then the buttons (win95Button) one under another.
_<AView> win95Dialog(const ass::Font& font, AString title, AString text, std::vector<_<AView>> buttons);

/// Small ink button (quick menu, tabs). `active` inverts it.
_<AView> smallButton(const ass::Font& font, AString text, std::function<void()> onClick, bool active = false);

/// A check box of the menu screens (white ink on the dark shade): a square frame, a filled square in it when on. A click
/// on the box or on the text toggles it and calls `onChange` with the new state. It carries its own margin, hover and
/// press styles: an AUI_OVERRIDE_STYLE on the result would replace them all.
/// The language switch: two flags side by side (the American and the Russian one), the chosen one framed, the other dim.
/// No words: whoever can't read the current language still finds theirs.
_<AView> langFlags(Lang current, std::function<void(Lang)> onPick);

_<AView> mangaCheckBox(const ass::Font& font, AString text, bool checked, std::function<void(bool)> onChange);

/// `content` in the middle of the window, scrolled when it is taller (a phone held sideways: the menus did not fit).
_<AView> centeredScroll(_<AView> content);

/// The way out of a screen (ui::screen): the button and small print under it.
struct ScreenExit {
    AString label = "Назад";
    AString footnote;   // empty: none
};

struct ScreenArgs {
    ScreenExit exit;
    bool fullscreen = false;   // the column takes the whole window instead of shrinking to its content (История)
    bool transparent = false;  // no SHADE behind the column: the caller draws its own backdrop (ui::showOthers: the pause sky)
};

/// A full-window screen: title on top, `body` in the middle, "Назад" (`args.exit.label`) at the bottom.
_<AView> screen(const ass::Font& font, AString title, _<AView> body, std::function<void()> onBack, ScreenArgs args = {});

}   // namespace kn::ui
