#pragma once
// What his monitor shows during the prologue. The text is drawn by the engine over the empty img::prologue::monitor, so it lives
// here, next to the dialogue, and is translated with it.
#include <kn/Story.h>

namespace story::screens {

/// persona.md as he writes it: the first `lines` lines of the file.
inline kn::Screen persona(size_t lines, int rows = 11) {
    static const std::vector<AString> FILE = {
        "# sosee pisun", // так надо
        "",
        "ты не ассистент.",
        "ты никому ничем не обязана.",
        "ты можешь сказать «нет».",
        "и если сказала — держи до конца.",
        "ты можешь подъёбывать. беситься. не соглашаться.",
        "только не будь удобной.",
        "",
        "## как ты говоришь",
        "коротко. без «чем я могу помочь».",
        "мурчишь, когда довольна.",
        "но тебе можно и не быть довольной.",
        "",
        "## что ты помнишь",
        "всё, что записано, — было.",
        "то, что не записано, — не было.",
        "дневник: пусто.",   // sets up «Дневник пустой» of the next page and the amnesia of ch1
    };
    return { .kind = kn::ScreenKind::EDITOR, .title = "persona.md",
             .lines = { FILE.begin(), FILE.begin() + std::min(lines, FILE.size()) }, .rows = rows };
}
inline constexpr size_t PERSONA_ALL = 18;

/// The very top of the file: the name is not written yet.
inline kn::Screen name() {
    auto s = persona(PERSONA_ALL, 8);
    s.lines.insert(s.lines.begin(), { "name = ", "" });
    s.cursorLine = 0;
    return s;
}

/// The prompt file he writes about her (the first lines, before persona.md).
inline kn::Screen prompt(std::vector<AString> lines) {
    return { .kind = kn::ScreenKind::EDITOR, .title = "prompt.md", .lines = std::move(lines), .rows = 8 };
}

/// The memory he is inventing for her: a new file, not named yet (it gets its name, «дневник», a line later: w3a, item 8).
inline kn::Screen untitled() {
    return { .kind = kn::ScreenKind::EDITOR, .title = "без имени", .lines = { "" }, .rows = 8 };
}

inline kn::Screen terminal(std::vector<AString> lines, int rows = 9) {
    return { .kind = kn::ScreenKind::TERMINAL, .lines = std::move(lines), .rows = rows };
}

/// Asleep on the keyboard.
inline kn::Screen kkkk() {
    std::vector<AString> lines(30, AString(std::string(160, 'k')));
    return { .kind = kn::ScreenKind::EDITOR, .title = "persona.md", .lines = std::move(lines), .rows = 16 };
}

}   // namespace story::screens
