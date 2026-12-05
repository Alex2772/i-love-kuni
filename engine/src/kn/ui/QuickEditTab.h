#pragma once

#include "kn/ui/RedrawDialog.h"

class ATextArea;

namespace kn::ui {

/**
 * @brief «Быстрая правка» of RedrawDialog: a small correction of the art as it is («носки красные»).
 * @details
 * What is typed goes to gemini after the {QUICK_EDIT} macro of docs/art/README.md: the picture is the first image,
 * everything in it stays as it is, only the asked thing changes. «Поправить» draws a trial (art/try/<id>.quick.webp)
 * from the art file, nothing else changes; «Заменить» keeps the art as it was as the base `<id>_eN` in art/base and turns
 * the entry into `gen: edit <id>_eN` with the prompt `{QUICK_EDIT} <what>` (`generate.py --quick --try/--accept`), so
 * a later run makes the same picture.
 */
class QuickEditTab : public RedrawTab {
public:
    explicit QuickEditTab(const RedrawDialog::Args& args);

    void loaded(const AJson& entry) override;
    void failed(AString why) override;

private:
    const RedrawDialog::Args& mArgs;   // the window's, it outlives its tabs
    _<ATextArea> mWhat;
    _<AViewContainer> mBefore;
    _<AViewContainer> mAfter;
    _<ALabel> mStatus;
    _<AViewContainer> mButtons;
    AString mTrialWhat;   // what the trial was drawn from: «Заменить» writes it into the doc, not what is typed since
    bool mLoading = true;
    bool mBusy = false;
    AOptional<AFuture<>> mJob;   // dropped with the tab: the coroutine stops at its next co_await

    AFuture<> correct();
    AFuture<> replace();
    void updateButtons();
};

}   // namespace kn::ui
