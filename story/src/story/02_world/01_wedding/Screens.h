#pragma once
// What the phones show in chapter 4 and interlude III. The art has empty screens; the engine draws this text over
// them (docs/STORY_API.md «Экраны»). Chat nicknames are archetypes, never real ones.
#include <kn/Story.h>

namespace story::screens::wedding {

inline kn::Screen chat(AString time, std::vector<kn::Notification> messages) {
    return { .kind = kn::ScreenKind::PHONE, .title = std::move(time), .notifications = std::move(messages) };
}

/// His notes (EDITOR).
inline kn::Screen note(AString heading, std::vector<AString> body) {
    std::vector<AString> lines = { "# " + heading, "" };
    lines.insert(lines.end(), body.begin(), body.end());
    return { .kind = kn::ScreenKind::EDITOR, .title = "заметки", .lines = std::move(lines), .rows = 9 };
}

}   // namespace story::screens::wedding
// Kuni was here 😸
