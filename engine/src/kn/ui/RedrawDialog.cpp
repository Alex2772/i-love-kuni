#include "kn/ui/RedrawDialog.h"

#include <AUI/ASS/ASS.h>
#include <AUI/Image/AImage.h>
#include <AUI/Json/AJson.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Platform/AInput.h>
#include <AUI/Platform/AProcess.h>
#include <AUI/Platform/AWindow.h>
#include <AUI/Util/AImageDrawable.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/AButton.h>
#include <AUI/View/ADrawableView.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AScrollArea.h>
#include <AUI/View/ASpinnerV2.h>
#include <AUI/View/ATabView.h>
#include <AUI/View/ATextArea.h>
#include <AUI/View/ATextField.h>

#include <cctype>
#include <cstdlib>
#include <limits>
#include <ranges>
#include <string_view>

#include "kn/Paths.h"
#include "kn/Registry.h"
#include "kn/ui/GenEditor.h"
#include "kn/ui/QuickEditTab.h"

using namespace declarative;
using namespace ass;

static constexpr auto LOG_TAG = "Redraw";

namespace kn::ui {

// ------------------------------------------------------------------------------------------------------ redraw::

namespace redraw {

APath repoRoot() { return kn::dataDir().parent(); }

AString lastLine(AStringView text) {
    std::string_view s(text.data(), text.size());
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.remove_suffix(1);
    const auto nl = s.rfind('\n');
    return AString(nl == std::string_view::npos ? s : s.substr(nl + 1));
}

AString ToolRun::why() const {
    auto line = lastLine(err.empty() ? out : err);
    return line.empty() ? AString("код {}"_format(code)) : line;
}

AFuture<ToolRun> runArtTool(AStringVector args) {
    // output through files: no pipes to drain while it draws for a minute
    return AUI_THREADPOOL_X[args = std::move(args)] {
        const auto root = repoRoot();
        const auto out = root / "art/try/.redraw.out", err = root / "art/try/.redraw.err";
        out.parent().makeDirs();
        // the ids of the game's KN_IMAGEs, what `--dump-images` prints, given to the tool: it would start the game
        // for them otherwise, half a second in a Debug build at every opening of the window
        AJson::Array ids;
        for (const auto& id : kn::images() | std::views::keys) ids.push_back(id);
        const auto idsFile = root / "art/try/.redraw.ids";
        kn::writeTextFile(idsFile, AJson::toString(ids));
        AStringVector list { "python3", "-I", root / "tools/art/generate.py", "--binary",
                             AProcess::self()->getPathToExecutable(), "--ids-file", idsFile };
        list.insertAll(args);
        auto process = AProcess::create({
            .executable = "/usr/bin/env",
            .args = AProcess::ArgStringList { std::move(list) },
            .workDir = root,
            .stdOutFile = out,
            .stdErrFile = err,
        });
        process->run();
        const int code = process->waitForExitCode();
        return ToolRun { .code = code, .out = kn::readTextFile(out), .err = kn::readTextFile(err) };
    };
}

namespace {

/// Ctrl held (Cmd on Apple), as a click on a picture reads it.
bool ctrlDown() { return AInput::isKeyDown(AInput::CMD_CTRL) || AInput::isKeyDown(AInput::RCMD_CTRL); }

}   // namespace

_<AView> picture(const APath& path, glm::vec2 box, std::function<void(_<IDrawable>)> open, std::function<void()> edit) {
    auto image = path.isRegularFileExists() ? AImage::fromFile(path) : nullptr;
    if (!image) return Label { "нет файла" } AUI_OVERRIDE_STYLE { TextColor { AColor(0.5f, 0.5f, 0.5f) } };
    const glm::vec2 size(image->width(), image->height());
    const auto fit = size * glm::min(box.x / size.x, box.y / size.y);
    auto drawable = _new<AImageDrawable>(image);
    auto view = _new<ADrawableView>(drawable) AUI_OVERRIDE_STYLE {
        FixedSize { AMetric(fit.x, AMetric::T_DP), AMetric(fit.y, AMetric::T_DP) },
        ACursor::POINTER,
    };
    AObject::connect(view->clicked, view, [open = std::move(open), edit = std::move(edit), drawable] {
        if (ctrlDown() && edit) return edit();
        open(drawable);
    });
    return view;
}

_<AView> caption(AString text) {
    return Label { std::move(text) } AUI_OVERRIDE_STYLE { FontSize { 8_pt }, TextColor { AColor(0.35f, 0.35f, 0.35f) } };
}

std::function<void(_<IDrawable>)> showFull(AString title) {
    return [title = std::move(title)](_<IDrawable> drawable) {
        // borderless over the whole screen, dark (AUI has no translucent windows), ✕ in the top-right corner
        auto window = _new<AWindow>(AWindow::Init {
            .title = title,
            .decoration = AWindow::Init::DecorationBorderless { .shadow = false },
        });
        auto close = [w = window.get()] { w->close(); };
        auto picture = _new<AView>() AUI_OVERRIDE_STYLE {
            Expanding {},
            ACursor::POINTER,
            BackgroundImage { std::move(drawable), {}, {}, Sizing::CONTAIN },
        };
        AObject::connect(window->keyDown, window, [close](AInput::Key key) {
            if (key == AInput::ESCAPE) close();
        });
        window->setContents(Stacked {
            picture,
            Vertical {
                Horizontal {
                    SpacerExpanding {},
                    Button { .content = Label { "✕" } AUI_OVERRIDE_STYLE { FontSize { 16_pt } }, .onClick = close },
                },
                SpacerExpanding {},
            } AUI_OVERRIDE_STYLE { Expanding {}, Padding { 12_dp }, ACursor::POINTER } AUI_LET {
                // the layer of the ✕ lies over the picture: a click past the button closes too
                AObject::connect(it->clicked, it, close);
            },
        } AUI_OVERRIDE_STYLE {
            Expanding {},
            BackgroundSolid { AColor(0.06f, 0.06f, 0.07f) },
        });
        window->show();
        window->maximize();
    };
}

void keep(AOptional<AFuture<>>& slot, AFuture<> job) {
    job.onException([](const AException& e) { ALogger::err(LOG_TAG) << e; });
    slot = std::move(job);
}

void setStatus(ALabel& label, AString text, bool error) {
    // the red line under the dialog goes to the log too: the author missed one that was only on screen (2026-12-07)
    if (error) ALogger::err(LOG_TAG) << text;
    label.setText(std::move(text));
    label.setCustomStyle({ FontSize { 9_pt }, TextColor { error ? AColor(0.75f, 0.1f, 0.1f) : AColor(0.2f, 0.2f, 0.2f) } });
    label.setVisibility(Visibility::VISIBLE);
}

}   // namespace redraw

// ------------------------------------------------------------------------------------------------------ full redraw

namespace {

using namespace redraw;

/// «Полная перерисовка»: the entry's gen, refs and prompt in fields, drawn anew from what is typed.
class FullRedrawTab : public RedrawTab {
public:
    /// `editInput`: Ctrl+click on a picture it is drawn from opens the window of that picture (RedrawDialog::editInput).
    FullRedrawTab(const RedrawDialog::Args& args, std::function<void(AString id)> editInput)
          : mArgs(args), mEditInput(std::move(editInput)) {
        mDocShort = mArgs.id.substr(0, mArgs.id.rfind('/'));
        mPrompt->setMaxTextLength(std::numeric_limits<size_t>::max());   // AUI caps it at 512, and prompts are longer
        mStatus->setVisibility(Visibility::GONE);
        mGen = _new<GenEditor>(GenEditor::Args { .doc = mDocShort, .previous = mArgs.previous, .aspect = mArgs.aspect });
        // everything above the buttons scrolls: a close-up's frame makes it taller than the window
        auto fields = Vertical {
            caption("что рисуем (gen)"),
            mGen,
            Horizontal {
                caption("refs"),
                SpacerExpanding {},
                Button { .content = Label { "+ предыдущая панель" }, .onClick = [this] { addPrevious(); } } AUI_LET {
                    it->setEnabled(!mArgs.previous.empty());
                },
            } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } },
            mRefs,
            AScrollArea::Builder().withContents(mInputs).build() AUI_OVERRIDE_STYLE {
                FixedSize { {}, AMetric(THUMB.y + 20, AMetric::T_DP) },
            },
            caption("prompt"),
            AScrollArea::Builder().withContents(mPrompt).build() AUI_OVERRIDE_STYLE {
                FixedSize { {}, 150_dp }, Border { 1_px, AColor(0.6f, 0.6f, 0.6f) }, Padding { 4_dp },
            },
            Horizontal {
                Vertical { caption("сейчас"), mBefore } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } },
                Vertical { caption("новый"), mAfter } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } },
            } AUI_OVERRIDE_STYLE { LayoutSpacing { 8_dp } },
        } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp }, Padding { 0, 8_dp, 0, 0 } };
        setContents(Vertical {
            AScrollArea::Builder().withContents(std::move(fields)).build() AUI_OVERRIDE_STYLE { Expanding {} },
            mStatus,
            mButtons,
        } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp }, Expanding {} });
        updateButtons();
    }

    void loaded(const AJson& entry) override {
        mLoading = false;
        const APath art(entry["path"].asString());
        const auto image = art.isRegularFileExists() ? AImage::fromFile(art) : nullptr;
        mGen->setGen(entry["gen"].asString(), image ? glm::ivec2(image->width(), image->height()) : glm::ivec2(1216, 832));
        mRefs->setText(entry["refs"].asString());
        mPrompt->setText(entry["prompt"].asString());
        mBefore->setContents(Vertical { picture(APath(entry["path"].asString()), PICTURE, showFull(mArgs.id)) });
        mInputList = entry["inputs"].asArray();
        showInputs();
        if (const auto frozen = entry["frozen"].asString(); !frozen.empty()) {
            mFrozen = true;
            setStatus(*mStatus, "frozen: " + frozen + " (поправить можно во вкладке «Быстрая правка»)", true);
        } else if (!std::getenv("OPENROUTER_API_KEY")) {
            setStatus(*mStatus, "нет OPENROUTER_API_KEY в окружении: перерисовать нельзя", true);
        }
        updateButtons();
    }

    void failed(AString why) override {
        mLoading = false;
        mInputs->removeAllViews();
        mBefore->removeAllViews();
        setStatus(*mStatus, std::move(why), true);
        updateButtons();
    }

    void inputClosed() override { showInputs(); }   // that window may have replaced its picture

private:
    const RedrawDialog::Args& mArgs;   // the window's, it outlives its tabs
    std::function<void(AString id)> mEditInput;   // the window's too (RedrawDialog::editInput)
    _<GenEditor> mGen;
    _<ATextField> mRefs = _new<ATextField>();
    _<ATextArea> mPrompt = _new<ATextArea>();
    // spinners until generate.py --entry answers (RedrawDialog::load)
    _<AViewContainer> mInputs = Horizontal { _new<ASpinnerV2>() } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } };
    AJson::Array mInputList;   // the entry's `inputs`, the pictures it is drawn from: shown anew once one is replaced
    _<AViewContainer> mBefore = Vertical { _new<ASpinnerV2>() };
    _<AViewContainer> mAfter = Vertical {};
    _<ALabel> mStatus = Label {};
    _<AViewContainer> mButtons = Horizontal {} AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } };
    AString mDocShort;   // "03_memory/02_locked": refs of the same doc are written by their short name
    bool mLoading = true;
    bool mBusy = false;
    bool mFrozen = false;
    bool mHasTrial = false;
    AOptional<AFuture<>> mJob;   // dropped with the tab: the coroutine stops at its next co_await

    /// The fields as generate.py takes them instead of the doc's, then `what` and the id.
    AStringVector toolArgs(AString what) const {
        return { "--gen", mGen->text(), "--refs", mRefs->text(), "--prompt", mPrompt->text(), std::move(what), mArgs.id };
    }

    /// The thumbnails of the pictures it is drawn from. Ctrl+click: the window of one that is an entry of docs/art.
    void showInputs() {
        mInputs->removeAllViews();
        for (const auto& input : mInputList) {
            const auto name = input["name"].asString();
            // a file reference (docs/characters, docs/locations) has no entry to edit
            std::function<void()> edit = [this] {
                setStatus(*mStatus, "файл-референс: у него нет записи в docs/art, перерисовать его из игры нельзя", true);
            };
            if (input["entry"].asBool()) edit = [this, name] { mEditInput(name); };
            mInputs->addView(Vertical {
                picture(APath(input["path"].asString()), THUMB, showFull(name), std::move(edit)),
                caption(name.substr(name.rfind('/') + 1)),
            } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } });
        }
    }

    AFuture<> redraw() {
        mBusy = true;
        mHasTrial = false;
        mAfter->setContents(Vertical { _new<ASpinnerV2>() });
        setStatus(*mStatus, "рисую… (полминуты–минута, это стоит денег)");
        updateButtons();
        const auto run = co_await runArtTool(toolArgs("--try"));
        mBusy = false;
        if (run.code != 0) {
            mAfter->setContents(Vertical {});
            setStatus(*mStatus, run.why(), true);
            updateButtons();
            co_return;
        }
        mHasTrial = true;
        mAfter->setContents(Vertical { picture(repoRoot() / "art/try" / (mArgs.id + ".webp"), PICTURE, showFull(mArgs.id)) });
        setStatus(*mStatus, "готово: «Заменить» поставит его на место, промпт и refs уйдут в docs/art");
        updateButtons();
    }

    AFuture<> replace() {
        mBusy = true;
        updateButtons();
        const auto run = co_await runArtTool(toolArgs("--accept"));
        mBusy = false;
        if (run.code != 0) {
            setStatus(*mStatus, run.why(), true);
            updateButtons();
            co_return;
        }
        ALogger::info(LOG_TAG) << "replaced " << mArgs.id;
        mArgs.onReplaced(mArgs.id);
        // closing destroys the window and this coroutine with it: after it has returned
        AThread::current()->enqueue([close = mArgs.onClose] { close(); });
    }

    void addPrevious() {
        if (mArgs.previous.empty()) return;
        // same doc: by its short name, as the docs write it
        const auto slash = mArgs.previous.rfind('/');
        const auto name = mArgs.previous.substr(0, slash) == mDocShort ? AString(mArgs.previous.substr(slash + 1)) : mArgs.previous;
        auto refs = AString(mRefs->text()).split(' ');
        refs.removeIf([&](const AString& r) { return r.empty() || r == name || r == mArgs.previous; });
        refs.insert(refs.begin(), name);
        mRefs->setText(refs.join(' '));
    }

    void updateButtons() {
        mButtons->removeAllViews();
        if (mBusy || mLoading) {
            mButtons->addView(_new<ASpinnerV2>());
            return;
        }
        mButtons->addView(Button { .content = Label { mHasTrial ? "Ещё раз" : "Перерисовать" }, .onClick = [this] { keep(mJob, redraw()); } } AUI_LET {
            it->setEnabled(!mFrozen && std::getenv("OPENROUTER_API_KEY") != nullptr);
        });
        if (mHasTrial) mButtons->addView(Button { .content = Label { "Заменить" }, .onClick = [this] { keep(mJob, replace()); } });
        mButtons->addView(SpacerExpanding {});
        mButtons->addView(Button { .content = Label { "Отменить" }, .onClick = [this] { mArgs.onClose(); } });
    }
};

}   // namespace

// ------------------------------------------------------------------------------------------------------ the window

RedrawDialog::RedrawDialog(Args args) : mArgs(std::move(args)) {
    auto full = _new<FullRedrawTab>(mArgs, [this](AString id) { editInput(std::move(id)); });
    auto quick = _new<QuickEditTab>(mArgs);
    auto tabs = _new<ATabView>();
    tabs->addTab(full, "Полная перерисовка");
    tabs->addTab(quick, "Быстрая правка");
    // the height of the game window: the tabs do not jump on a switch, a tall one scrolls inside
    tabs->setCustomStyle({ Expanding {} });
    mTabs = AVector<_<RedrawTab>> { full, quick };
    // Stacked is this window's own layout: the window of a picture it is drawn from goes over the page (editInput)
    setContents(Stacked {
        Horizontal {
            SpacerExpanding {},
            Vertical {
                Label { mArgs.id } AUI_OVERRIDE_STYLE { FontSize { 12_pt } },
                tabs,
            } AUI_OVERRIDE_STYLE {
                LayoutSpacing { 4_dp },
                BackgroundSolid { AColor::WHITE },
                Border { 1_px, AColor::BLACK },
                Padding { 10_dp },
                FixedSize { 520_dp, {} },
                Expanding { 0, 1 },
            },
            SpacerExpanding {},
        } AUI_OVERRIDE_STYLE { Padding { 24_dp, 0 }, Expanding {} },
    });
    setExpanding();
    redraw::keep(mLoad, load());
}

void RedrawDialog::editInput(AString id) {
    // over this window: «Отменить» or «Заменить» there brings this one back
    mInput = _new<RedrawDialog>(Args {
        .id = std::move(id),
        .onClose = [this] { closeInput(); },
        .onReplaced = mArgs.onReplaced,   // the page draws that picture again too
    });
    addView(mInput);
}

void RedrawDialog::closeInput() {
    removeView(mInput);
    mInput = nullptr;
    for (const auto& tab : mTabs) tab->inputClosed();
}

AFuture<> RedrawDialog::load() {
    const auto run = co_await redraw::runArtTool({ "--entry", mArgs.id });
    if (run.code != 0) {
        for (const auto& tab : mTabs) tab->failed(run.why());
        co_return;
    }
    const auto line = redraw::lastLine(run.out);   // the JSON
    const auto entry = AJson::fromBuffer(AByteBufferView(line.data(), line.size()));
    for (const auto& tab : mTabs) tab->loaded(entry);
}

}   // namespace kn::ui
