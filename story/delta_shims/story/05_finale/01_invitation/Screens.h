#pragma once
// The old path of story/src/story/04_crisis/03_delta/Delta.cpp only: the author keeps that file as it is, so its include of
// the act 05_finale (split into 05_beforeparty and 06_finale) lands here. Nobody else includes this.
#include "story/05_beforeparty/01_invitation/Screens.h"

namespace story {
// The old name of the same file: Delta.cpp says `screens7::…` for the screens of 05_beforeparty/01_invitation. The
// namespace is `screens::invitation` since 2026-12-11; nobody else uses the old one.
namespace screens7 = screens::invitation;
}   // namespace story
