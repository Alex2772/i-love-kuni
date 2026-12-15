#pragma once
// What the phones and the laptop show in chapters 2, 3 and interlude II. The art has empty screens; the engine draws
// this text over them (docs/STORY_API.md «Экраны»), so it lives next to the dialogue and is translated with it.
// Chats are Kuni's archetypes (docs/CAST.md), never real nicknames.
#include <kn/Story.h>

namespace story::screens::list {

/// His notes: the list of 13. `upTo` — how many items are visible, `at` — the item under her finger (0-based).
inline kn::Screen list13(size_t upTo = 13, int at = -1) {
    static const std::vector<AString> ITEMS = {
        "1. не курит",
        "2. живёт в моём городе",
        "3. домоседка",
        "4. играет (не в телефон)",
        "5. смотрит аниме",
        "6. хорошо готовит",
        "7. чистоплотная",
        "8. не ебёт мозг",
        "9. работает или учится",
        "10. не спрашивает, сколько я зарабатываю",
        "11. пишет первой",
        "12. любит старые машины",
        "13. смотрит еврея Изю",
    };
    std::vector<AString> lines = { "# список", "" };
    lines.insert(lines.end(), ITEMS.begin(), ITEMS.begin() + std::min(upTo, ITEMS.size()));
    return { .kind = kn::ScreenKind::EDITOR, .title = "заметки", .lines = std::move(lines), .rows = 13,
             .cursorLine = at < 0 ? -1 : at + 2 };
}

/// His list after she ran around him with the phone (`listTease`): she typed her own item at the end (her words, asked
/// 2026-11-22), the cursor on it; fewer rows, so it reads on a phone held at arm's length.
inline kn::Screen listWithHers() {
    auto s = list13();
    s.lines.push_back("14. умеет стоять на голове и одновременно жарить яичницу");
    s.cursorLine = -1;
    s.rows = 9;
    return s;
}

/// His notes at the end of a chapter: what he writes down (docs/MECHANICS.md §5).
inline kn::Screen note(AString heading, std::vector<AString> body) {
    std::vector<AString> lines = { "# " + heading, "" };
    lines.insert(lines.end(), body.begin(), body.end());
    return { .kind = kn::ScreenKind::EDITOR, .title = "заметки", .lines = std::move(lines), .rows = 9 };
}

/// A chat on a phone: the time on top, the messages as cards.
inline kn::Screen chat(AString time, std::vector<kn::Notification> messages, AString button = {}) {
    return { .kind = kn::ScreenKind::PHONE, .title = std::move(time), .notifications = std::move(messages),
             .button = std::move(button) };
}

/// The comments under Izya's video on his laptop.
inline kn::Screen comments(std::vector<AString> lines, int rows = 12) {
    std::vector<AString> all = { "# Изя: «опять всё перепутал (нет)»", "" };
    all.insert(all.end(), lines.begin(), lines.end());
    all.push_back("");   // the editor cursor sits on its own empty line, not over the last character
    return { .kind = kn::ScreenKind::EDITOR, .title = "комментарии", .lines = std::move(all), .rows = rows };
}

}   // namespace story::screens::list
