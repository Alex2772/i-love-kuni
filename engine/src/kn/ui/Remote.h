#pragma once

#include <AUI/Common/SharedPtr.h>

namespace kn {

class GameWindow;

/**
 * @brief In Debug builds with aui::dev_extras: starts ARemoteDebug and registers `game.*` functions, so aui-remote
 * (and agents) can drive the story without guessing from pixels. No-op otherwise.
 */
void startRemoteDebug(const _<GameWindow>& window);

}   // namespace kn
