#pragma once

/**
 * @file
 * @brief The language of the text on screen: Russian (the story is written in it) or English.
 * @details
 * The story, the Director, the saves and the tests stay Russian: a choice in a save is its Russian text, so switching the
 * language never breaks a save and needs no replay. Translation happens at display time: GameView passes every page
 * through tr(Page), GameWindow passes options, toasts, cards and its own labels through tr(AStringView).
 *
 * The key is the Russian text itself, as written in the story; the table is `data/lang/en.txt` (parseLangTable).
 * A text with no translation yet is shown in Russian. The story tests keep the table in sync with the story
 * (story/tests/text/LangTest.cpp: `KN_LANG_WRITE=1` adds the new texts and marks the ones the story no longer has).
 */

#include "Page.h"

#include <AUI/Common/AString.h>
#include <AUI/Common/AStringView.h>
#include <span>
#include <vector>

namespace kn {

enum class Lang { RU, EN };

/// "ru" / "en": the settings file, `--lang`, aui-remote.
[[nodiscard]] AStringView toString(Lang lang) noexcept;
[[nodiscard]] AOptional<Lang> langFromString(AStringView s) noexcept;

/// The language of the operating system's user: EN for anyone who is not Russian-speaking.
[[nodiscard]] Lang systemLang();

[[nodiscard]] Lang lang() noexcept;
/// Switches the text on screen. The English table is read from `data/lang/en.txt` on the first switch to EN.
void setLang(Lang lang);

/**
 * @brief One text of the story or the UI and its translation.
 * @details In the file:
 * ```
 * @ 01_meeting/01_rain/Bell.cpp:63 papik
 * ru Показалось.
 * en Just hearing things.
 * ```
 * `@` starts an entry: where the text is first met and who says it (empty for narration and UI). `@!` is a stale entry:
 * the story no longer has this text (it was edited); its translation is kept to be reused for the new one, it is never
 * shown. A line break inside a text is `\n`, a backslash is `\\`.
 */
struct LangEntry {
    AString ru;
    AString en;   // empty: not translated yet
    AString where;
    AString who;
    bool stale = false;
    bool operator==(const LangEntry&) const = default;
};

[[nodiscard]] std::vector<LangEntry> parseLangTable(AStringView text);
[[nodiscard]] AString writeLangTable(std::span<const LangEntry> entries);

/// The table in use (tests put their own one here; setLang(EN) reads the file only while none is set).
void setLangTable(std::span<const LangEntry> entries);

/**
 * @brief A text with numbers counted at run time: `{N}` is the N-th number, `{N:one|few|many}` the word that goes with it.
 * @details The template, not the formatted text, is what the story writes and the table translates, so one entry serves
 * every number («{0} {0:кадр|кадра|кадров}» / «{0} {0:frame|frames}»). Three forms follow the Russian rule (1, 21 «кадр»;
 * 2–4 «кадра»; 0, 5–20 «кадров»), two forms the English one (1 is the first, any other number the second), one is as is.
 */
[[nodiscard]] AString formatText(AStringView tmpl, std::span<const long long> args);

/// The text in the current language: the Russian text itself in RU or while it has no translation.
[[nodiscard]] AString tr(AStringView ru);

/// The page with every text the player reads translated: text boxes, speaker names, screens, the chapter card.
[[nodiscard]] Page tr(Page page);

/// Every text of the page tr(Page) translates, in reading order, with who says it: the table is built from these.
struct PageText {
    AString text;
    AString where;   // `origin` of the text box / panel
    AString who;     // cast id; empty for narration, screens and cards
};
[[nodiscard]] std::vector<PageText> textsOf(const Page& page);

}   // namespace kn
