#include "kn/ui/GameWindow.h"
#include "kn/ui/Widgets.h"
#include "kn/Lang.h"
#include "kn/Resources.h"
#include "kn/StatsNet.h"

#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AProgressBar.h>
#include <AUI/View/ASlider.h>
#include <AUI/Thread/AThread.h>

using namespace declarative;
using namespace ass;

namespace kn {

namespace {
/// Ink-and-paper slider instead of the OS accent color.
_<AView> mangaSlider(_<AProperty<aui::float_within_0_1>> value, std::function<void(float)> apply) {
    _<AView> track = ProgressBar { .progress = AUI_REACT(*value) } AUI_OVERRIDE_STYLE {
        FixedSize { {}, 6_dp }, MinSize { 150_dp, {} }, BackgroundSolid { AColor(1, 1, 1, 0.25f) }, BorderRadius { 0 } };
    if (auto bar = _cast<AProgressBar>(track)) {
        bar->innerView() AUI_OVERRIDE_STYLE { BackgroundSolid { AColor::WHITE }, BorderRadius { 0 } };
    }
    return Slider {
        .value = AUI_REACT(*value),
        .onValueChanged =
            [value, apply = std::move(apply)](aui::float_within_0_1 v) {
                *value = v;
                apply(float(v));
            },
        .track = track,
        .handle = _new<AView>() AUI_OVERRIDE_STYLE {
            BackgroundSolid { AColor::WHITE }, Border { 2_dp, ui::INK }, FixedSize { 14_dp, 18_dp } },
    } AUI_OVERRIDE_STYLE { Expanding { 1, 0 } };
}
}   // namespace

void GameWindow::showSettings() {
    mState = "settings";
    const bool firstRun = !mPersist.welcomed;   // the second screen of the first launch (showWelcome)
    if (firstRun) mAudio->music("menu");         // the warning card was silent: the volume is set to something heard
    auto music = _new<AProperty<aui::float_within_0_1>>(mPersist.settings.musicVolume);
    auto sound = _new<AProperty<aui::float_within_0_1>>(mPersist.settings.soundVolume);

    auto row = [this](AString name, _<AProperty<aui::float_within_0_1>> value, std::function<void(float)> apply) {
        return Vertical {
            Label { std::move(name) } AUI_OVERRIDE_STYLE {
                mFont, FontSize { 14_pt }, TextColor { AColor::WHITE }, Margin { 0, 0, 4_dp, 0 } },
            mangaSlider(std::move(value), std::move(apply)),
        } AUI_OVERRIDE_STYLE { Margin { 10_dp, 0 }, MinSize { 300_dp, {} } };
    };

    setOverlay(ui::screen(mFont, tr("Настройки"),
                          Centered { Vertical {
                              row(tr("Музыка"), music,
                                  [this](float v) {
                                      mPersist.settings.musicVolume = v;
                                      applySettings();
                                  }),
                              row(tr("Звуки"), sound,
                                  [this](float v) {
                                      mPersist.settings.soundVolume = v;
                                      applySettings();
                                  }),
                              ui::mangaCheckBox(mFont, tr("Цензурировать мат"), mPersist.settings.censorProfanity,
                                                [this](bool on) {
                                                    mPersist.settings.censorProfanity = on;
                                                    applySettings();
                                                }),
                              // without extras.zip the art has no nudity to hide (kn/Resources.h)
                              ui::mangaCheckBox(mFont, tr("Цензурировать наготу"), mPersist.settings.censorNudity,
                                                [this](bool on) {
                                                    mPersist.settings.censorNudity = on;
                                                    applySettings();
                                                }) AUI_LET {
                                  if (!res::hasExtras()) it->setVisibility(Visibility::GONE);
                              },
                              // the play statistics (docs/ANALYTICS.md): only a build that has their server
                              ui::mangaCheckBox(mFont, tr("Отправлять анонимную статистику"), mPersist.settings.sendStats,
                                                [this](bool on) {
                                                    mPersist.settings.sendStats = on;
                                                    if (!on) mStats->dropOutbox();   // what waited to go stays here
                                                }) AUI_LET {
                                  if (!stats::available()) it->setVisibility(Visibility::GONE);
                              },
                              ui::langFlags(lang(),
                                            [this](Lang l) {
                                                mPersist.settings.lang = l;
                                                mConfig.lang.reset();   // the player's choice beats `--lang`
                                                applySettings();
                                                // the labels are made again in the new language, after this click is handled
                                                AThread::main()->enqueue([this] { showSettings(); });
                                            }),
                              // a save of another machine or browser; not under a running game, its autosave would win
                              Centered { Horizontal {
                                  ui::smallButton(mFont, tr("Выгрузить сохранения"), [this] { exportSaves(); }),
                                  ui::smallButton(mFont, tr("Загрузить из файла"), [this] { importSaves(); }) AUI_LET {
                                      if (inGame()) it->setVisibility(Visibility::GONE);
                                  },
                              } } AUI_OVERRIDE_STYLE { Margin { 12_dp, 0, 0, 0 } },
                          } },
                          [this] { back(); },
                          { .exit = firstRun ? ui::ScreenExit { .label = tr("Далее"),
                                                                .footnote = tr("Изменить настройки вы сможете в любой момент.") }
                                             : ui::ScreenExit {} }));
}

}   // namespace kn
