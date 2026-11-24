#include "kn/ui/GameWindow.h"
#include "kn/ui/Widgets.h"
#include "kn/Lang.h"
#include "kn/Paths.h"

#include <AUI/Util/AImageDrawable.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ADrawableView.h>
#include <AUI/View/ALabel.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Platform/ADesktop.h>

#include <array>
#include <ctime>

using namespace declarative;
using namespace ass;

namespace kn {

namespace {
/// The local time of `t`: localtime_r on POSIX, localtime_s (its arguments the other way round) on Windows.
std::tm localTime(std::time_t t) {
    std::tm local {};
#ifdef _WIN32
    localtime_s(&local, &t);
#else
    localtime_r(&t, &local);
#endif
    return local;
}

AString formatTime(int64_t seconds) {
    if (seconds == 0) return {};
    const std::tm local = localTime(std::time_t(seconds));
    char buf[32];
    std::strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M", &local);
    return buf;
}

/// "i-love-kuni-2026-11-20.txt": the name an exported file is offered under.
AString exportName() {
    const std::tm local = localTime(std::time(nullptr));
    std::array<char, 16> date {};
    std::strftime(date.data(), date.size(), "%Y-%m-%d", &local);
    return "i-love-kuni-" + AString(date.data()) + ".txt";
}

const AVector<ADesktop::FileExtension> SAVE_FILES = { { "I love Kuni", "txt" }, { "All", "*" } };

/// The file dialog of the system as a future; a system without one (no xdg-desktop-portal) throws right away.
template <typename Open>
AOptional<AFuture<APath>> fileDialog(Open&& open) {
    try {
        return std::forward<Open>(open)();
    } catch (const std::exception& e) {
        ALogger::err("Save") << "no file dialog: " << e.what();
        return std::nullopt;
    }
}

_<AView> thumbnail(unsigned slot, bool occupied, const ass::Font& font) {
    const auto size = FixedSize { 120_dp, 180_dp };
    auto path = Persist::thumbnail(slot);
    if (occupied && path.isRegularFileExists()) {
        try {
            if (auto image = AImage::fromFile(path)) {
                return _new<ADrawableView>(_new<AImageDrawable>(image)) AUI_OVERRIDE_STYLE { size };
            }
        } catch (const AException& e) {
            ALogger::warn("Save") << "can't read " << path << ": " << e;
        }
    }
    return Centered { Label { occupied ? tr("без картинки") : tr("пусто") } AUI_OVERRIDE_STYLE {
        font, FontSize { 11_pt }, TextColor { AColor(0.6f, 0.6f, 0.6f) } } }
        AUI_OVERRIDE_STYLE { size, BackgroundSolid { AColor(0.92f, 0.92f, 0.92f) } };
}
}   // namespace

void GameWindow::showSaveLoad(bool save) {
    mState = save ? "save" : "load";
    mSlotPage = glm::min(mSlotPage, Persist::SLOT_PAGES - 1);

    _<AViewContainer> tabs = Horizontal {};
    for (unsigned p = 0; p < Persist::SLOT_PAGES; ++p) {
        tabs->addView(ui::smallButton(
            mFont, AString::number(p + 1),
            [this, p, save] {
                mSlotPage = p;
                showSaveLoad(save);
            },
            p == mSlotPage));
    }

    constexpr unsigned COLUMNS = 3;
    _<AViewContainer> grid = Vertical {};
    _<AViewContainer> row;
    for (unsigned i = 0; i < Persist::SLOTS_PER_PAGE; ++i) {
        const unsigned slot = mSlotPage * Persist::SLOTS_PER_PAGE + i + 1;
        auto it = mPersist.slots.find(slot);
        const bool occupied = it != mPersist.slots.end();
        if (i % COLUMNS == 0) {
            row = Horizontal {};
            grid->addView(row);
        }
        _<AViewContainer> cell = Vertical {
            thumbnail(slot, occupied, mFont),
            Label { tr("Слот") + " " + AString::number(slot) } AUI_OVERRIDE_STYLE {
                mFont, FontSize { 11_pt }, TextColor { ui::INK }, Margin { 4_dp, 0, 0, 0 } },
            Label { occupied ? it->second.label : AString {} } AUI_OVERRIDE_STYLE {
                mFont, FontSize { 9_pt }, TextColor { AColor(0.3f, 0.3f, 0.3f) }, MaxSize { 120_dp, {} },
                ATextOverflow::ELLIPSIS },
            Label { occupied ? formatTime(it->second.time) : AString {} } AUI_OVERRIDE_STYLE {
                FontSize { 9_pt }, TextColor { AColor(0.4f, 0.4f, 0.4f) } },
        };
        // save/load is not offered where it can't work: such a slot is faded and does not answer the pointer
        const bool enabled = save ? inGame() : occupied;
        if (enabled) {
            cell AUI_OVERRIDE_STYLE {
                BackgroundSolid { AColor::WHITE }, Border { 2_dp, ui::INK }, Padding { 5_dp }, Margin { 5_dp },
                ACursor::POINTER,
                on_state::Hovered { BackgroundSolid { ui::PAPER_HOVER } },
                on_state::Activated { BackgroundSolid { ui::PAPER_PRESSED } },
            };
        } else {
            cell AUI_OVERRIDE_STYLE {
                BackgroundSolid { AColor::WHITE }, Border { 2_dp, ui::INK }, Padding { 5_dp }, Margin { 5_dp },
                Opacity { 0.55f },
            };
        }
        connect(cell->clicked, this, [this, slot, save, occupied, enabled] {
            if (!enabled) return;
            if (!save) {
                throughBlack([this, slot] { loadFrom(slot); });
                return;
            }
            auto doSave = [this, slot] {
                saveTo(slot);
                showSaveLoad(true);
            };
            if (occupied) {
                showConfirm(tr("Перезаписать слот") + " " + AString::number(slot) + "?", doSave, [this] { showSaveLoad(true); });
            } else {
                doSave();
            }
        });
        row->addView(cell);
    }

    setOverlay(ui::screen(mFont, save ? tr("Сохранить") : tr("Загрузить"),
                          Vertical {
                              Centered { tabs } AUI_OVERRIDE_STYLE { Margin { 0, 0, 8_dp, 0 } },
                              Centered { grid },
                          },
                          [this] { back(); }));
}

void GameWindow::exportSaves() {
    const auto text = "# I love Kuni: saves\n" + Persist::serialize(mPersist);
    auto dialog = fileDialog([&] { return ADesktop::saveFile(this, exportName(), AByteBuffer::fromString(text), SAVE_FILES); });
    if (!dialog) {
        showNotice(tr("Не удалось открыть выбор файла."), [this] { showSettings(); });
        return;
    }
    mAsync << std::move(*dialog)
                  .onValue([this](const APath& path) {
                      if (path.empty()) return;   // cancelled
                      getThread()->enqueue([this, path] {
                          showNotice(tr("Сохранения выгружены:"), [this] { showSettings(); }, path);
                      });
                  })
                  .onException([this](const AException& e) {
                      ALogger::err("Save") << "can't export: " << e;
                      getThread()->enqueue([this] {
                          showNotice(tr("Не удалось записать файл."), [this] { showSettings(); });
                      });
                  });
}

void GameWindow::importSaves() {
    auto dialog = fileDialog([&] { return ADesktop::browseForFile(this, {}, SAVE_FILES); });
    if (!dialog) {
        showNotice(tr("Не удалось открыть выбор файла."), [this] { showSettings(); });
        return;
    }
    mAsync << std::move(*dialog).onValue([this](const APath& path) {
        if (path.empty()) return;   // cancelled
        getThread()->enqueue([this, path] {
            AOptional<Persist> next;
            try {
                next = mPersist.imported(readTextFile(path));
            } catch (const AException& e) {
                ALogger::warn("Save") << "can't import " << path << ": " << e;
                showNotice(tr("В этом файле нет сохранений игры."), [this] { showSettings(); });
                return;
            }
            showConfirm(
                tr("Заменить сохранения на этом устройстве сохранениями из файла?"),
                [this, next = std::move(*next)]() mutable {
                    // a slot that is not the same save any more must not show the picture of the old one
                    for (const auto& [n, slot] : mPersist.slots) {
                        auto it = next.slots.find(n);
                        if (it != next.slots.end() && it->second == slot) continue;
                        try {
                            if (auto shot = Persist::thumbnail(n); shot.isRegularFileExists()) shot.removeFile();
                        } catch (const AException& e) {
                            ALogger::warn("Save") << "can't remove the thumbnail of slot " << n << ": " << e;
                        }
                    }
                    mPersist = std::move(next);
                    mPersist.storeReplacing();   // «заменить»: the old endings and seen clicks go too
                    showNotice(tr("Сохранения загружены."), [this] { showSettings(); });
                },
                [this] { showSettings(); });
        });
    });
}

}   // namespace kn
// Kuni was here 😸
