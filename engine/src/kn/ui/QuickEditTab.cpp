#include "kn/ui/QuickEditTab.h"

#include <AUI/ASS/ASS.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/AButton.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AScrollArea.h>
#include <AUI/View/ASpinnerV2.h>
#include <AUI/View/ATextArea.h>

#include <cstdlib>
#include <limits>

using namespace declarative;
using namespace ass;
using namespace kn::ui::redraw;

static constexpr auto LOG_TAG = "Redraw";

namespace kn::ui {

QuickEditTab::QuickEditTab(const RedrawDialog::Args& args) : mArgs(args) {
    mWhat = _new<ATextArea>();
    mWhat->setMaxTextLength(std::numeric_limits<size_t>::max());
    mBefore = Vertical { _new<ASpinnerV2>() };   // until generate.py --entry answers (RedrawDialog::load)
    mAfter = Vertical {};
    mStatus = Label {};
    mStatus->setVisibility(Visibility::GONE);
    mButtons = Horizontal {} AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } };
    setContents(Vertical {
        caption("что поменять (остальное останется как есть: {QUICK_EDIT} в docs/art/README.md)"),
        AScrollArea::Builder().withContents(mWhat).build() AUI_OVERRIDE_STYLE {
            FixedSize { {}, 80_dp }, Border { 1_px, AColor(0.6f, 0.6f, 0.6f) }, Padding { 4_dp },
        },
        Horizontal {
            Vertical { caption("сейчас"), mBefore } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } },
            Vertical { caption("новый"), mAfter } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } },
        } AUI_OVERRIDE_STYLE { LayoutSpacing { 8_dp } },
        SpacerExpanding {},   // the window is as tall as the full redraw: the buttons stay at the bottom
        mStatus,
        mButtons,
    } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp }, Expanding {} });
    updateButtons();
}

void QuickEditTab::loaded(const AJson& entry) {
    mLoading = false;
    mBefore->setContents(Vertical { picture(APath(entry["path"].asString()), PICTURE, showFull(mArgs.id)) });
    if (!std::getenv("OPENROUTER_API_KEY")) setStatus(*mStatus, "нет OPENROUTER_API_KEY в окружении: править нельзя", true);
    updateButtons();
}

void QuickEditTab::failed(AString why) {
    mLoading = false;
    mBefore->removeAllViews();
    setStatus(*mStatus, std::move(why), true);
    updateButtons();
}

AFuture<> QuickEditTab::correct() {
    mBusy = true;
    mTrialWhat = {};
    const AString what = mWhat->text();
    mAfter->setContents(Vertical { _new<ASpinnerV2>() });
    setStatus(*mStatus, "правлю… (полминуты–минута, это стоит денег)");
    updateButtons();
    const auto run = co_await runArtTool({ "--quick", "--try", "--prompt", what, mArgs.id });
    mBusy = false;
    if (run.code != 0) {
        mAfter->setContents(Vertical {});
        setStatus(*mStatus, run.why(), true);
        updateButtons();
        co_return;
    }
    mTrialWhat = what;
    mAfter->setContents(Vertical { picture(repoRoot() / "art/try" / (mArgs.id + ".quick.webp"), PICTURE, showFull(mArgs.id)) });
    setStatus(*mStatus, "готово: «Заменить» поставит на место, старый арт уйдёт в art/base");
    updateButtons();
}

AFuture<> QuickEditTab::replace() {
    mBusy = true;
    updateButtons();
    const auto run = co_await runArtTool({ "--quick", "--accept", "--prompt", mTrialWhat, mArgs.id });
    mBusy = false;
    if (run.code != 0) {
        setStatus(*mStatus, run.why(), true);
        updateButtons();
        co_return;
    }
    ALogger::info(LOG_TAG) << "quick edit of " << mArgs.id << ": " << mTrialWhat;
    mArgs.onReplaced(mArgs.id);
    // closing destroys the window and this coroutine with it: after it has returned
    AThread::current()->enqueue([close = mArgs.onClose] { close(); });
}

void QuickEditTab::updateButtons() {
    mButtons->removeAllViews();
    if (mBusy || mLoading) {
        mButtons->addView(_new<ASpinnerV2>());
        return;
    }
    const bool hasTrial = !mTrialWhat.empty();
    mButtons->addView(Button { .content = Label { hasTrial ? "Ещё раз" : "Поправить" }, .onClick = [this] { keep(mJob, correct()); } } AUI_LET {
        it->setEnabled(std::getenv("OPENROUTER_API_KEY") != nullptr);
    });
    if (hasTrial) mButtons->addView(Button { .content = Label { "Заменить" }, .onClick = [this] { keep(mJob, replace()); } });
    mButtons->addView(SpacerExpanding {});
    mButtons->addView(Button { .content = Label { "Отменить" }, .onClick = [this] { mArgs.onClose(); } });
}

}   // namespace kn::ui
