#pragma once

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/IO/APath.h>
#include <AUI/Json/AJson.h>
#include <AUI/Thread/AFuture.h>
#include <AUI/View/AViewContainer.h>

#include <functional>
#include <glm/vec2.hpp>

class ALabel;
class IDrawable;

namespace kn::ui {

/// A tab of RedrawDialog: waits for the entry (`generate.py --entry`), then works on it.
class RedrawTab : public AViewContainer {
public:
    virtual void loaded(const AJson& entry) = 0;
    virtual void failed(AString why) = 0;
    /// The window of a picture it is drawn from closed over this tab (RedrawDialog::editInput): the picture may have
    /// been replaced since.
    virtual void inputClosed() {}
};

/**
 * @brief `--edit` (Debug): the window that redraws the art of a panel, opened by Shift+click on it
 * (GameView::redrawRequested).
 * @details
 * Two tabs over one entry of docs/art/<act>.md:
 * - «Полная перерисовка» (here): the entry in fields (gen, refs, prompt), the pictures it is drawn from and the art as
 *   it is. «Перерисовать» draws a trial from what is typed, nothing else changes; «Заменить» writes the fields into the
 *   doc and puts the trial in place of the art.
 * - «Быстрая правка» (QuickEditTab): the art as it is, changed only where asked (the colour of the socks).
 *
 * After «Заменить» the page shows the new art at once. A click on any picture opens it in a window of its own,
 * maximized; a click, ✕ or Esc closes it.
 *
 * Ctrl+click on a picture it is drawn from opens this window for that picture over the current one (editInput); its
 * «Отменить» or «Заменить» returns here, the thumbnails loaded anew. A file reference (docs/characters,
 * docs/locations) has no entry to edit: the status line says so.
 *
 * The work is tools/art/generate.py run as a child process: a picture is made exactly as the batch run makes it
 * (references, edits, close-ups, sizes, the spec that marks it up to date), from one place. It needs
 * OPENROUTER_API_KEY in the environment.
 */
class RedrawDialog : public AViewContainer {
public:
    struct Args {
        AString id;         // "05_beforeparty/05_one_shirt/guest_shirt_him"
        AString previous;   // the art of the panel before it: «+ предыдущая панель» puts it first into refs
        float aspect = 1.f; // the panel's w / h: the frame of a close-up keeps it
        std::function<void()> onClose;
        std::function<void(const AString& id)> onReplaced;   // the art file changed: the page draws it again
    };

    explicit RedrawDialog(Args args);

private:
    Args mArgs;
    AVector<_<RedrawTab>> mTabs;
    _<AViewContainer> mPages;   // this window's page, and over it the window of a picture it is drawn from
    _<RedrawDialog> mInput;     // that window, while it is open
    AOptional<AFuture<>> mLoad;   // dropped with the window: the coroutine stops at its next co_await

    /// Ctrl+click on the picture `id` this one is drawn from (FullRedrawTab): its window over this one.
    void editInput(AString id);
    /// «Отменить» or «Заменить» there: the window goes away, the thumbnails of the pictures it is drawn from load anew.
    void closeInput();

    AFuture<> load();
};

namespace redraw {

/// What `generate.py` printed and how it ended.
struct ToolRun {
    int code = -1;
    AString out;
    AString err;

    /// The last line of the error output: generate.py ends with what went wrong (an HTTP 402 of OpenRouter, a bad
    /// field), the traceback above it is for the terminal.
    [[nodiscard]] AString why() const;
};

/// `python3 -I tools/art/generate.py <args>` on the thread pool.
AFuture<ToolRun> runArtTool(AStringVector args);

/// The last line of `text` that is not blank (the JSON `--entry` prints after the engine's log).
AString lastLine(AStringView text);

/// The source tree: data/ is in it in a Debug build (kn::dataDir), tools/ and art/ next to it.
APath repoRoot();

/// A picture file in its own proportions, at most `box` dp; a click hands it to `open`, with Ctrl held to `edit`
/// instead. A grey note if there is none.
_<AView> picture(const APath& path, glm::vec2 box, std::function<void(_<IDrawable>)> open,
                 std::function<void()> edit = {});

/// A small grey label above a field or a picture.
_<AView> caption(AString text);

/// What a click on a picture does: opens it in its own maximized window titled `title`; a click, ✕ or Esc closes it.
std::function<void(_<IDrawable>)> showFull(AString title);

/// Keeps a job of a tab alive (the tab owns it) and logs what it throws.
void keep(AOptional<AFuture<>>& slot, AFuture<> job);

/// The status line of a tab: grey, or red for an error.
void setStatus(ALabel& label, AString text, bool error = false);

inline constexpr glm::vec2 PICTURE { 240, 240 };   // dp: the art as it is and the trial, side by side
inline constexpr glm::vec2 THUMB { 96, 64 };       // dp: a picture it is drawn from

}   // namespace redraw

}   // namespace kn::ui
