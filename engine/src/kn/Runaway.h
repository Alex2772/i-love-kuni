#pragma once

/**
 * @file
 * @brief A button that runs away from the cursor (the author 2026-11-22: «Уезжай/Переехать убегает от курсора»).
 * @details UI only, like kn::ChoiceStyle: the save and the replay know nothing of it, the option is picked as any other
 * once the button lets itself be caught. Not a field of kn::Option (Story.h): the story names the buttons right
 * before the choice they belong to.
 * ```cpp
 * auto m = co_await chooseRunaway<beforeparty::not_two_days::MoveTalk>(L, { { .text = "«Переехать»", .pick = beforeparty::not_two_days::MoveStep {} }, … },
 *                                                 { .text = "«Переехать»", .dodges = 3 });
 * ```
 */

#include <AUI/Common/AString.h>

namespace kn {

/// The option with this text (as the story wrote it, before the translation) jumps away `dodges` times: when the
/// cursor comes to it and when it is clicked or tapped (a finger touch is a «pseudo-click»: it jumps, nothing is picked).
struct Runaway {
    AString text;
    int dodges = 3;
};

/// Announces the runaway buttons of the NEXT choice of the story (kn::choice); a choice after it has none.
void runaway(Runaway button);

}   // namespace kn
