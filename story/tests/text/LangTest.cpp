// The English table data/lang/en.txt (kn/Lang.h) against the story: every text the player can read, met on the coverage
// walk (text boxes, names, screens, chapter cards, options, toasts, endings) and every `tr("…")` of the UI sources.
//
// The walk takes every option once, not every combination, and roll() is one fixed sequence there: the tarot readings,
// the oracle and the branches behind accumulated flags are not all met. So the string literals of story/src that the walk
// did not meet are added after its texts (`@ file:line`, no speaker): every written text gets a line in the table, even
// when it is not shown (a ledger key) or is only a part of a text put together at run time.
//
// KN_LANG_WRITE=1 rewrites the table: new texts are added in story order with an empty `en`, the translations are kept,
// a translated text the story no longer has becomes `@!` (stale: kept to be reused for its edited twin, never shown).
// Lang.TableCoversTheStory reports what is missing and untranslated; it fails on it once STRICT is on (the English
// version ships). Lang.EveryLiveEntryIsTranslated fails on an entry of the table with an empty `en` right away.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Lang.h>

#include "infra/SharedWalk.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>

namespace {

namespace fs = std::filesystem;

/// Flip when the English version ships: a text with no translation fails the suite instead of being reported.
constexpr bool STRICT = false;

fs::path repoRoot() {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    return root;
}

/// "…/story/src/story/02_world/02_workshop/Bumps.cpp:70" -> "02_world/02_workshop/Bumps.cpp:70"
AString shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return AString(std::move(s));
}

/// The texts in the order they were first met; the first place and speaker of each.
struct Texts {
    std::vector<kn::LangEntry> list;
    std::set<std::string> known;

    void add(const AString& ru, const AString& where, const AString& who = {}) {
        if (ru.empty() || !known.insert(ru.toStdString()).second) return;
        list.push_back({ .ru = ru, .where = where, .who = who });
    }
};

struct Collector {
    std::shared_ptr<Texts> texts = std::make_shared<Texts>();

    AString operator()(const kn::Director& d) const {
        AString newest;   // the text box the options answer: the translator's context for them
        for (const auto& t : kn::textsOf(d.page())) {
            texts->add(t.text, t.where == "name" || t.where == "chapter" ? t.where : shortOrigin(t.where), t.who);
            if (t.where != "name" && t.where != "chapter") newest = shortOrigin(t.where);
        }
        for (const auto& t : d.toasts()) texts->add(t, "toast");
        if (!d.pages().empty() && d.pages().back().minigame) texts->add(d.pages().back().minigameTitle, "minigame");
        if (d.wait() == kn::Wait::CHOICE) {
            if (d.choiceStyle().from == kn::ChoiceFrom::PLAYER) {
                texts->add(d.choiceStyle().title, newest, "choice");
                texts->add(d.choiceStyle().prompt, newest, "choice");
            }
            for (const auto& o : d.options()) texts->add(o, newest, "choice");
            for (const auto& o : d.crossedOutOptions()) texts->add(o, newest, "choice");
            for (const auto& h : d.choiceStyle().hints) texts->add(h, newest, "choice");
        }
        if (d.wait() == kn::Wait::ENDING) texts->add(d.ending().title, "ending");
        return {};
    }
};

Collector& collector() {
    static Collector c;
    return c;
}

const size_t WALK = walk::add("Lang.TableCoversTheStory", [] { return kn::ExploreCheck(collector()); });

/// The C++ string literal at `s[i]` (`"` ... `"`), unescaped; `i` moves past it.
std::string literal(const std::string& s, size_t& i) {
    std::string out;
    for (++i; i < s.size() && s[i] != '"'; ++i) {
        if (s[i] != '\\' || i + 1 == s.size()) {
            out += s[i];
            continue;
        }
        ++i;
        out += s[i] == 'n' ? '\n' : s[i];
    }
    ++i;
    return out;
}

void skipSpace(const std::string& s, size_t& i) {
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
}

/// `tr("…")` (adjacent literals joined, as the compiler does) in a source file.
std::vector<std::string> trLiterals(const std::string& src) {
    std::vector<std::string> out;
    for (size_t at = src.find("tr("); at != std::string::npos; at = src.find("tr(", at + 3)) {
        if (at > 0 && (std::isalnum(static_cast<unsigned char>(src[at - 1])) || src[at - 1] == '_')) continue;
        size_t i = at + 3;
        skipSpace(src, i);
        if (i >= src.size() || src[i] != '"') continue;
        std::string text;
        while (i < src.size() && src[i] == '"') {
            text += literal(src, i);
            skipSpace(src, i);
        }
        if (i < src.size() && src[i] == ')') out.push_back(std::move(text));
    }
    return out;
}

void appendUtf8(std::string& out, uint32_t cp) {
    if (cp < 0x80) {
        out += char(cp);
    } else if (cp < 0x800) {
        out += char(0xC0 | (cp >> 6));
        out += char(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        out += char(0xE0 | (cp >> 12));
        out += char(0x80 | ((cp >> 6) & 0x3F));
        out += char(0x80 | (cp & 0x3F));
    } else {
        out += char(0xF0 | (cp >> 18));
        out += char(0x80 | ((cp >> 12) & 0x3F));
        out += char(0x80 | ((cp >> 6) & 0x3F));
        out += char(0x80 | (cp & 0x3F));
    }
}

/// A string literal of a C++ source and the line it starts on (adjacent literals joined).
struct SourceLiteral {
    std::string text;
    size_t line = 0;
    size_t offset = 0;   // where it starts in the source
};

/// The literal is the reason of a debug-only continuity assert (KN_RECALLS / KN_RECALLS_BOND, events/Ledger.h): the player
/// never sees it, it is not a text to translate.
bool isRecallReason(const std::string& src, size_t offset) {
    const auto statement = src.find_last_of(";{}", offset);
    const auto recall = src.rfind("KN_RECALLS", offset);
    return recall != std::string::npos && (statement == std::string::npos || recall > statement);
}

/// Every string literal of `src`: comments and character literals skipped, escapes (\n, \", \uXXXX) and raw strings
/// (`R"~(…)~"`) read as the compiler reads them.
std::vector<SourceLiteral> sourceLiterals(const std::string& src) {
    std::vector<SourceLiteral> out;
    size_t line = 1;
    bool joinable = false;   // only whitespace and comments since the last literal: the next one continues it
    auto advance = [&](size_t& i) {
        if (src[i] == '\n') ++line;
        ++i;
    };
    for (size_t i = 0; i < src.size();) {
        if (src.compare(i, 2, "//") == 0) {
            while (i < src.size() && src[i] != '\n') ++i;
            continue;
        }
        if (src.compare(i, 2, "/*") == 0) {
            const auto end = src.find("*/", i + 2);
            const auto stop = end == std::string::npos ? src.size() : end + 2;
            while (i < stop) advance(i);
            continue;
        }
        if (src[i] == '\'') {   // a character literal: '"' is not a string
            for (++i; i < src.size() && src[i] != '\''; ++i) {
                if (src[i] == '\\') ++i;
            }
            ++i;
            joinable = false;
            continue;
        }
        const bool raw = src.compare(i, 2, "R\"") == 0 && (i == 0 || !std::isalnum(static_cast<unsigned char>(src[i - 1])));
        if (raw || src[i] == '"') {
            const size_t start = line;
            const size_t startOffset = i;
            std::string text;
            if (raw) {
                const auto open = src.find('(', i + 2);
                const std::string close = ")" + src.substr(i + 2, open - i - 2) + "\"";
                const auto end = src.find(close, open);
                text = src.substr(open + 1, end - open - 1);
                for (size_t k = i; k < end + close.size(); ++k) line += src[k] == '\n';
                i = end + close.size();
            } else {
                for (++i; i < src.size() && src[i] != '"'; ++i) {
                    if (src[i] != '\\') {
                        text += src[i];
                        continue;
                    }
                    const char e = src[++i];
                    if (e == 'n') text += '\n';
                    else if (e == 't') text += '\t';
                    else if (e == 'u' || e == 'U') {
                        const size_t digits = e == 'u' ? 4 : 8;
                        appendUtf8(text, uint32_t(std::stoul(src.substr(i + 1, digits), nullptr, 16)));
                        i += digits;
                    } else text += e;
                }
                ++i;
            }
            if (joinable && !out.empty()) out.back().text += text;
            else out.push_back({ std::move(text), start, startOffset });
            joinable = true;
            continue;
        }
        if (!std::isspace(static_cast<unsigned char>(src[i]))) joinable = false;
        advance(i);
    }
    return out;
}

bool hasCyrillic(const std::string& s) { return s.find('\xD0') != std::string::npos || s.find('\xD1') != std::string::npos; }

/// The Cyrillic literals of story/src the walk did not meet, file by file.
void addStoryLiterals(Texts& texts, const fs::path& root) {
    const auto dir = root / "story" / "src" / "story";
    std::vector<fs::path> files;
    for (const auto& e : fs::recursive_directory_iterator(dir)) {
        if (e.is_regular_file() && (e.path().extension() == ".cpp" || e.path().extension() == ".h")) files.push_back(e.path());
    }
    std::ranges::sort(files);
    for (const auto& f : files) {
        std::ifstream in(f);
        const std::string src { std::istreambuf_iterator<char>(in), {} };
        const auto name = fs::relative(f, dir).generic_string();
        for (auto& l : sourceLiterals(src)) {
            if (hasCyrillic(l.text) && !isRecallReason(src, l.offset)) texts.add(AString(std::move(l.text)), AString(name + ":" + std::to_string(l.line)));
        }
    }
}

/// The texts of the menus, settings and cards: `tr("…")` of the UI sources, and the game's own labels (src/main.cpp:
/// GameConfig, shown through tr()).
void addUiTexts(Texts& texts, const fs::path& root) {
    std::vector<fs::path> files;
    for (const auto& e : fs::recursive_directory_iterator(root / "engine" / "src" / "kn")) {
        if (e.is_regular_file() && (e.path().extension() == ".cpp" || e.path().extension() == ".h")) files.push_back(e.path());
    }
    std::ranges::sort(files);
    for (const auto& f : files) {
        std::ifstream in(f);
        const std::string src { std::istreambuf_iterator<char>(in), {} };
        for (auto& t : trLiterals(src)) texts.add(AString(std::move(t)), "ui");
    }
    // GameConfig of src/main.cpp: every Cyrillic literal there is a label of the game
    std::ifstream in(root / "src" / "main.cpp");
    const std::string src { std::istreambuf_iterator<char>(in), {} };
    for (auto& l : sourceLiterals(src)) {
        if (hasCyrillic(l.text)) texts.add(AString(std::move(l.text)), "ui");
    }
    texts.add("Назад", "ui");        // ui::ScreenExit default (ui::ScreenArgs::exit)
    texts.add("Сообщение", "ui");    // ChoiceStyle default title
}

}   // namespace

TEST(Lang, TableCoversTheStory) {
    for (const auto& [entry, report] : walk::reports(WALK)) {
        for (const auto& e : report.errors) ADD_FAILURE() << walk::what(entry) << ": " << e;
    }
    const auto root = repoRoot();
    Texts all;
    addUiTexts(all, root);
    for (auto& e : collector().texts->list) all.add(e.ru, e.where, e.who);
    addStoryLiterals(all, root);

    const auto path = root / "data" / "lang" / "en.txt";
    std::vector<kn::LangEntry> table;
    if (std::ifstream in(path); in) {
        const std::string text { std::istreambuf_iterator<char>(in), {} };
        table = kn::parseLangTable(AString(text));
    }
    std::map<std::string, const kn::LangEntry*> byRu;
    for (const auto& e : table) {
        auto& slot = byRu[e.ru.toStdString()];
        if (!slot || (slot->stale && !e.stale)) slot = &e;   // a live entry wins over a stale twin
    }

    std::vector<kn::LangEntry> fresh;
    size_t missing = 0, untranslated = 0;
    std::ostringstream firstMissing;
    for (auto e : all.list) {
        auto it = byRu.find(e.ru.toStdString());
        if (it == byRu.end() || it->second->stale) {
            if (missing++ < 10) firstMissing << "\n  " << e.where.toStdString() << ": " << e.ru.toStdString();
        }
        if (it != byRu.end()) e.en = it->second->en;
        if (e.en.empty()) ++untranslated;
        fresh.push_back(std::move(e));
    }
    size_t stale = 0;
    for (const auto& e : table) {
        if (e.en.empty() || all.known.contains(e.ru.toStdString())) continue;
        auto kept = e;
        kept.stale = true;
        fresh.push_back(std::move(kept));
        ++stale;
    }

    std::cout << "[ lang     ] " << all.list.size() << " texts, " << all.list.size() - untranslated << " translated, "
              << untranslated << " untranslated, " << missing << " not in data/lang/en.txt, " << stale << " stale"
              << std::endl;
    if (std::getenv("KN_LANG_WRITE")) {
        fs::create_directories(path.parent_path());
        std::ofstream(path, std::ios::binary) << kn::writeLangTable(fresh).toStdString();
        std::cout << "[ lang     ] written " << path << std::endl;
        return;
    }
    if (missing > 0) {
        const auto message = std::to_string(missing) + " texts are not in data/lang/en.txt (run the story tests with "
                             "KN_LANG_WRITE=1):" + firstMissing.str();
        if (STRICT) ADD_FAILURE() << message;
        else std::cout << "[ lang     ] " << message << std::endl;
    }
    if (STRICT) EXPECT_EQ(untranslated, 0u) << "texts with no English translation in data/lang/en.txt";
}

namespace {

/// A «)» closing no «(»: the Russian chat smile («дрочил?))»). Emoticons (":)", ";)") and list numbers ("1)") aside.
bool hasChatBracket(std::string_view text) {
    int open = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (c == '(') ++open;
        if (c != ')') continue;
        const char before = i > 0 ? text[i - 1] : ' ';
        if (before == ':' || before == ';' || (before == ')' && i > 1 && (text[i - 2] == ':' || text[i - 2] == ';'))) continue;
        if (open > 0) {
            --open;
            continue;
        }
        if (before >= '0' && before <= '9') continue;
        return true;
    }
    return false;
}

/// The line each entry of parseLangTable starts on (its `@` header), 1-based, in the same order.
std::vector<size_t> headerLines(const std::string& text) {
    std::vector<size_t> out;
    std::istringstream in(text);
    size_t n = 0;
    for (std::string line; std::getline(in, line);) {
        ++n;
        if (line.starts_with('@')) out.push_back(n);
    }
    return out;
}

}   // namespace

/**
 * An entry with an empty `en` shows its Russian text in the English game (letterer w34 d p24: Kuni's «первая. кто
 * молодец? я молодец.» and nitro_dev's «стоп. ты первая??» of 03_memory/03_race/Race.cpp in the English column). Every live entry is
 * translated, by hand (Kuni's lines by Kuni); a text that reads the same in English (a clock) repeats it in `en`.
 * KN_LANG_WRITE=1 adds new texts with an empty `en`: they fail here until translated.
 */
TEST(Lang, EveryLiveEntryIsTranslated) {
    std::ifstream in(repoRoot() / "data" / "lang" / "en.txt");
    const std::string text { std::istreambuf_iterator<char>(in), {} };
    const auto table = kn::parseLangTable(AString(text));
    const auto lines = headerLines(text);
    ASSERT_EQ(lines.size(), table.size()) << "every `@` line of data/lang/en.txt starts an entry";
    for (size_t i = 0; i < table.size(); ++i) {
        const auto& e = table[i];
        if (e.stale || !e.en.empty()) continue;
        ADD_FAILURE() << "data/lang/en.txt:" << lines[i] << " (" << e.where << "): no English for «" << e.ru << "»";
    }
}

/**
 * Russian chats close a line with «)» or «))» for a smile; in English it reads as a stray bracket («jerking off?))»),
 * the author: «в английском так не принято... стоит поставить ":)"». Every English text uses an emoticon instead.
 */
TEST(Lang, EnglishHasNoRussianChatSmile) {
    std::ifstream in(repoRoot() / "data" / "lang" / "en.txt");
    const std::string text { std::istreambuf_iterator<char>(in), {} };
    for (const auto& e : kn::parseLangTable(AString(text))) {
        if (e.stale) continue;
        EXPECT_FALSE(hasChatBracket(e.en.toStdString())) << "«" << e.ru << "»: «" << e.en << "»: write \" :)\" instead of the bracket";
    }
}

TEST(Lang, ChatSmileIsTold) {
    EXPECT_TRUE(hasChatBracket("jerking off?))"));
    EXPECT_TRUE(hasChatBracket("Hi) nothing"));
    EXPECT_FALSE(hasChatBracket("jerking off? :)"));
    EXPECT_FALSE(hasChatBracket("and not just ears ;))"));
    EXPECT_FALSE(hasChatBracket("plays games (not mobile)"));
    EXPECT_FALSE(hasChatBracket("study tips: 1)…"));
    EXPECT_FALSE(hasChatBracket("kuni(\"jerking off? :)\");"));
}

TEST(Lang, UiLiteralsAreFound) {
    const auto found = trLiterals(R"(a(tr("раз"), str("нет"), tr("два "
        "три"), tr(x), tr( "четыре\n" ))))");
    EXPECT_EQ(found, (std::vector<std::string> { "раз", "два три", "четыре\n" }));
}

TEST(Lang, SourceLiteralsAreReadAsTheCompilerReadsThem) {
    const auto found = sourceLiterals("// \"нет\"\n"
                                      "x('\"'); f(\"раз\" /* \"нет\" */ \"\\u00A0два\");\n"
                                      "g(R\"~(три \"в кавычках\")~\", \"\\\"\");");
    ASSERT_EQ(found.size(), 3u);
    EXPECT_EQ(found[0].text, "раз\u00A0два");
    EXPECT_EQ(found[0].line, 2u);
    EXPECT_EQ(found[1].text, "три \"в кавычках\"");
    EXPECT_EQ(found[2].text, "\"");
}

/**
 * A number counted at run time must never reach the table formatted: the key is the template (`Say::args`,
 * kn::formatText), else every number is a new entry and the English version misses the ones nobody walked
 * («инференс изображений, 6372 кадра» next to «…, 1 кадр» and «…, 0 кадров»). So no line of the story that says a text
 * is built with a format call, and no key carries an unformatted "{}".
 */
TEST(Lang, RunTimeValuesDoNotLeakIntoKeys) {
    const auto root = repoRoot();
    for (const auto& file : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (!file.is_regular_file() || (file.path().extension() != ".cpp" && file.path().extension() != ".h")) continue;
        std::ifstream in(file.path());
        size_t n = 0;
        for (std::string line; std::getline(in, line);) {
            ++n;
            const bool says = line.find("Say {") != std::string::npos || line.find("narrate(") != std::string::npos ||
                              line.find("kuni(") != std::string::npos || line.find("papik(") != std::string::npos;
            const bool formats = line.find("_format(") != std::string::npos || line.find("fmt::format(") != std::string::npos ||
                                 line.find("std::format(") != std::string::npos;
            EXPECT_FALSE(says && formats) << file.path().string() << ":" << n << ": a text formatted at run time is a new key per value: "
                                          << "write the template and pass the numbers in Say::args («{0} {0:кадр|кадра|кадров}»)";
        }
    }
    std::ifstream in(root / "data" / "lang" / "en.txt");
    const std::string text { std::istreambuf_iterator<char>(in), {} };
    for (const auto& e : kn::parseLangTable(AString(text))) {
        EXPECT_EQ(e.ru.toStdString().find("{}"), std::string::npos) << "«" << e.ru << "»: an unformatted {} in a key";
    }
}
