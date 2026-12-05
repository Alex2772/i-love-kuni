#pragma once
// `--edit`: who called the code that made a panel. A helper that takes the rect or the frame as a parameter
// (`meiChat(0.22f, 0.34f, chat)`, `co_await publish({ .rect = ... })`) has no literal on its panel() line: the drag is
// written at its call instead (kn/edit/SourceEdit.h). The co_awaits of the scenes are known in every build
// (detail::PromiseBase::awaitedAt); a plain helper's call is a frame of the stack, resolved only when a write needs it.

#include <AUI/Common/AString.h>
#include <AUI/IO/APath.h>

#include <source_location>
#include <vector>

#include "kn/Page.h"

namespace kn::edit {

/// "/home/me/i-love-kuni/story/src/story/01_meeting/04_dare/Dare.cpp" -> "story/src/story/01_meeting/04_dare/Dare.cpp": the path in the repo.
[[nodiscard]] AString repoPath(AStringView file);
/// "story/src/story/01_meeting/04_dare/Dare.cpp:15"
[[nodiscard]] AString originOf(const std::source_location& where);

/// `--edit` is on: kn::panel() records its callers (Panel::callers). Off: nothing is captured, nothing costs.
void recordCallers(bool on) noexcept;
[[nodiscard]] bool recordingCallers() noexcept;

/// The stack of the caller of panel() and the co_awaits of the running scenes.
[[nodiscard]] CallStack captureCallers();

/// A call of the story code that led to a panel.
struct CallSite {
    AString file;       // relative to the repository
    int line = 0;       // 1-based
    int column = 0;     // 1-based; 0 = unknown
    AString callee;     // the function called there (a plain call; empty for a co_await: found in the text)
    bool awaited = false;   // a `co_await` of a scene (Scene::retouch), else a plain call (kn::retouch)

    [[nodiscard]] AString where() const { return file + ":" + AString::number(line); }
    bool operator==(const CallSite&) const = default;
};

/// The calls that led to the panel, innermost first: the plain helpers up to the scene body that called them, then the
/// co_awaits of the scenes. `root`: the repository (a frame names its file only by the basename).
[[nodiscard]] std::vector<CallSite> callersOf(const CallStack& stack, const APath& root);

}   // namespace kn::edit
