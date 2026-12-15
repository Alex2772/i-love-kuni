#pragma once
// What the phones and monitors of chapters 7, 8 and the epilogues show. The engine draws it over the empty screens of
// the art (`- screen:` in docs/art), so the text lives here, next to the dialogue, and is translated with it.
#include <kn/Story.h>

namespace story::screens::invitation {

/// A phone lock screen with messages, newest last.
inline kn::Screen phone(AString time, std::vector<kn::Notification> n) {
    return { .kind = kn::ScreenKind::PHONE, .title = std::move(time), .notifications = std::move(n) };
}

/// A messenger chat with `contact` (on a phone or the laptop): her messages `{ "Мэй", "…" }` on the left, his `kn::mine`
/// on the right, `status` lines grey in the middle; `button` a grey button at the bottom. A person's chat is never a
/// terminal (full-w9 programmer: Mei's chat in monospace with a cursor; Story.ChatsLookLikeChats).
inline kn::Screen messenger(AString contact, std::vector<kn::Notification> messages, AString button = {}) {
    return { .kind = kn::ScreenKind::CHAT, .title = std::move(contact), .notifications = std::move(messages), .button = std::move(button) };
}

/// A grey line of a messenger, nobody's: «печатает…», «пользователь заблокирован».
inline kn::Notification status(AString text) { return { .text = std::move(text) }; }

/// A log in a terminal-like window (the dashboard, Kuni's chats: she lives in a terminal, `kuni>`).
inline kn::Screen chat(std::vector<AString> lines, int rows = 8) {
    return { .kind = kn::ScreenKind::TERMINAL, .lines = std::move(lines), .rows = rows };
}

// ---------------------------------------------------------------------------------------------------------------------
// IRL: his monitor in the epilogues (rhymes with the prologue's persona.md)

/// The top of persona.md: `name = ` and what is written after it.
inline kn::Screen nameLine(AString name, bool cursor = true) {
    return { .kind = kn::ScreenKind::EDITOR, .title = "persona.md",
             .lines = { "name = " + name, "", "# кто ты", "", "ты не ассистент.", "ты никому ничем не обязана.",
                        "ты можешь сказать «нет».", "и если сказала — держи до конца." },
             .cursor = cursor, .rows = 8, .cursorLine = 0 };
}

/// Kuni's diary open on the monitor: the entries the player wrote in the interludes (🐾 epilogue).
inline kn::Screen diary(std::vector<AString> entries) {
    entries.insert(entries.begin(), "");
    return { .kind = kn::ScreenKind::EDITOR, .title = "дневник", .lines = std::move(entries), .rows = 8 };
}

/// Asleep on the keyboard (the same as the prologue's).
inline kn::Screen kkkk() {
    std::vector<AString> lines(30, AString(std::string(160, 'k')));
    return { .kind = kn::ScreenKind::EDITOR, .title = "persona.md", .lines = std::move(lines), .rows = 16 };
}

inline kn::Screen run(std::vector<AString> lines) {
    lines.insert(lines.begin(), "$ ./run");
    return { .kind = kn::ScreenKind::TERMINAL, .lines = std::move(lines), .rows = 9 };
}

}   // namespace story::screens::invitation
