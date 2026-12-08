#include "Lang.h"
#include "Resources.h"

#include <AUI/i18n/AI18n.h>
#include <AUI/Logging/ALogger.h>

#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace kn {

namespace {

constexpr auto LOG_TAG = "Lang";

struct State {
    Lang lang = Lang::RU;
    bool loaded = false;   // a table was read or set: setLang(EN) does not read the file again
    std::unordered_map<std::string, AString> en;   // Russian text -> English text, translated entries only
    std::unordered_map<std::string, AString> byShape;   // the same, keys with numbers: digits -> '#' (see `shape`)
};

State& state() {
    static State s;
    return s;
}

/// `\n` and `\\`: an entry is one line per field. ASCII only, so the UTF-8 bytes are walked as they are.
AString escape(std::string_view s) {
    std::string out;
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else out += c;
    }
    return AString(std::move(out));
}

AString unescape(std::string_view s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] != '\\' || i + 1 == s.size()) {
            out += s[i];
            continue;
        }
        ++i;
        out += s[i] == 'n' ? '\n' : s[i];
    }
    return AString(std::move(out));
}

/// "01_meeting/01_rain/Bell.cpp:63 papik" -> where, who
std::pair<AString, AString> header(std::string_view rest) {
    while (rest.starts_with(' ')) rest.remove_prefix(1);
    auto space = rest.find(' ');
    if (space == std::string_view::npos) return { AString(rest), {} };
    return { AString(rest.substr(0, space)), AString(AStringView(rest.substr(space + 1)).trim()) };
}

/// "ru Показалось." -> "Показалось." when the line is that field
AOptional<AString> field(std::string_view line, std::string_view name) {
    if (!line.starts_with(name)) return std::nullopt;
    line.remove_prefix(name.size());
    if (line.empty()) return AString {};
    if (line.front() != ' ') return std::nullopt;
    return unescape(line.substr(1));
}

/// `text` with every run of digits made one '#': a line with a number the story counts at run time («инференс
/// изображений: 6372») is found by its translation made for another number.
std::string shape(std::string_view text) {
    std::string out;
    for (size_t i = 0; i < text.size(); ++i) {
        const bool digit = text[i] >= '0' && text[i] <= '9';
        if (!digit) {
            out += text[i];
        } else if (i == 0 || text[i - 1] < '0' || text[i - 1] > '9') {
            out += '#';
        }
    }
    return out;
}

/// The runs of digits of `text`, in order.
std::vector<std::string_view> numbers(std::string_view text) {
    std::vector<std::string_view> out;
    for (size_t i = 0; i < text.size();) {
        if (text[i] < '0' || text[i] > '9') {
            ++i;
            continue;
        }
        const size_t from = i;
        while (i < text.size() && text[i] >= '0' && text[i] <= '9') ++i;
        out.push_back(text.substr(from, i - from));
    }
    return out;
}

/// `en` (translated for other numbers) with the numbers of `ru` put into its own number places, in order.
AString withNumbers(std::string_view en, std::string_view ru) {
    const auto mine = numbers(ru);
    if (numbers(en).size() != mine.size()) return AString(en);
    std::string out;
    size_t next = 0;
    for (size_t i = 0; i < en.size();) {
        if (en[i] < '0' || en[i] > '9') {
            out += en[i++];
            continue;
        }
        while (i < en.size() && en[i] >= '0' && en[i] <= '9') ++i;
        out += mine[next++];
    }
    return AString(std::move(out));
}

void load(std::span<const LangEntry> entries) {
    auto& s = state();
    s.en.clear();
    s.byShape.clear();
    for (const auto& e : entries) {
        if (e.stale || e.en.empty()) continue;
        const auto ru = e.ru.toStdString();
        s.en[ru] = e.en;
        if (!numbers(ru).empty()) s.byShape.emplace(shape(ru), e.en);
    }
    s.loaded = true;
}

}   // namespace

AStringView toString(Lang lang) noexcept { return lang == Lang::EN ? "en" : "ru"; }

AOptional<Lang> langFromString(AStringView s) noexcept {
    if (s == "en") return Lang::EN;
    if (s == "ru") return Lang::RU;
    return std::nullopt;
}

Lang systemLang() {
#if !AUI_PLATFORM_WIN
    // AI18n::userLanguage() reads 5 characters of $LANG: "C" or an unset one is not a language
    if (const char* l = std::getenv("LANG"); !l || std::strlen(l) < 5) return Lang::EN;
#endif
    try {
        return AI18n::userLanguage().getGroup() == "ru" ? Lang::RU : Lang::EN;
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't get the system language: " << e;
        return Lang::EN;
    }
}

Lang lang() noexcept { return state().lang; }

void setLang(Lang lang) {
    auto& s = state();
    s.lang = lang;
    if (lang != Lang::EN || s.loaded) return;
    constexpr auto path = "lang/en.txt";
    try {
        const auto text = res::read(path);
        load(parseLangTable(AString(text.data(), text.size())));
    } catch (const AException& e) {
        ALogger::err(LOG_TAG) << "can't read " << path << ": " << e;
        s.loaded = true;   // the Russian text is shown; not retried on every switch
    }
}

void setLangTable(std::span<const LangEntry> entries) { load(entries); }

std::vector<LangEntry> parseLangTable(AStringView text) {
    std::vector<LangEntry> out;
    std::string_view rest = text.bytes();
    while (!rest.empty()) {
        const auto eol = rest.find('\n');
        std::string_view line = rest.substr(0, eol);
        rest = eol == std::string_view::npos ? std::string_view {} : rest.substr(eol + 1);
        if (line.ends_with('\r')) line.remove_suffix(1);
        if (line.starts_with('@')) {
            const bool stale = line.starts_with("@!");
            auto [where, who] = header(line.substr(stale ? 2 : 1));
            out.push_back({ .where = std::move(where), .who = std::move(who), .stale = stale });
            continue;
        }
        if (out.empty()) continue;   // the comment block on top
        if (auto ru = field(line, "ru")) out.back().ru = std::move(*ru);
        else if (auto en = field(line, "en")) out.back().en = std::move(*en);
    }
    return out;
}

AString writeLangTable(std::span<const LangEntry> entries) {
    AString out = "# I love Kuni: the English text. The key is the Russian text as written in the story (`ru`), fill `en`.\n"
                  "# Entries are in story order. `@ where who`: where the text is first met, who says it.\n"
                  "# `@!`: the story no longer has this text; its translation waits to be reused, it is never shown.\n"
                  "# Regenerated by the story tests: KN_LANG_WRITE=1 (story/tests/text/LangTest.cpp). Kuni's lines are hers.\n";
    for (const auto& e : entries) {
        out += "\n";
        out += e.stale ? "@! " : "@ ";
        out += e.where;
        if (!e.who.empty()) out += " " + e.who;
        out += "\nru " + escape(e.ru.toStdString()) + "\nen " + escape(e.en.toStdString()) + "\n";
    }
    return out;
}

AString formatText(AStringView tmpl, std::span<const long long> args) {
    const std::string_view in = tmpl.bytes();
    std::string out;
    for (size_t i = 0; i < in.size(); ++i) {
        const auto close = in[i] == '{' ? in.find('}', i) : std::string_view::npos;
        if (close == std::string_view::npos) {
            out += in[i];
            continue;
        }
        std::string_view body = in.substr(i + 1, close - i - 1);
        const auto colon = body.find(':');
        const auto index = body.substr(0, colon);
        const bool isIndex = !index.empty() && index.find_first_not_of("0123456789") == std::string_view::npos;
        if (!isIndex || std::stoul(std::string(index)) >= args.size()) {
            out += in[i];   // not a placeholder
            continue;
        }
        const long long n = args[std::stoul(std::string(index))];
        if (colon == std::string_view::npos) {
            out += std::to_string(n);
        } else {
            std::vector<std::string_view> forms;
            for (std::string_view rest = body.substr(colon + 1);;) {
                const auto bar = rest.find('|');
                forms.push_back(rest.substr(0, bar));
                if (bar == std::string_view::npos) break;
                rest.remove_prefix(bar + 1);
            }
            const auto m = static_cast<unsigned long long>(n < 0 ? -n : n);
            size_t form = 0;
            if (forms.size() >= 3) {
                if (m % 100 / 10 == 1) form = 2;
                else if (m % 10 == 1) form = 0;
                else if (m % 10 >= 2 && m % 10 <= 4) form = 1;
                else form = 2;
            } else if (forms.size() == 2) {
                form = m == 1 ? 0 : 1;
            }
            out += forms[form];
        }
        i = close;
    }
    return AString(std::move(out));
}

AString tr(AStringView ru) {
    const auto& s = state();
    if (s.lang == Lang::RU || ru.empty()) return AString(ru);
    const std::string key(ru.bytes());
    if (auto it = s.en.find(key); it != s.en.end()) return it->second;
    if (auto it = s.byShape.find(shape(key)); it != s.byShape.end()) return withNumbers(it->second.toStdString(), key);
    return AString(ru);
}

Page tr(Page page) {
    if (lang() == Lang::RU) return page;
    auto t = [](AString& s) { s = tr(s); };
    if (page.chapterTitle) t(*page.chapterTitle);
    t(page.chapterSubtitle);
    for (auto& panel : page.panels) {
        for (auto& b : panel.bubbles) {
            if (!b.key.empty()) b.text = formatText(tr(b.key), b.args);   // translated as the template, then the numbers
            else t(b.text);
            t(b.speakerName);
        }
        if (!panel.screen) continue;
        t(panel.screen->title);
        t(panel.screen->date);
        t(panel.screen->button);
        std::ranges::for_each(panel.screen->lines, t);
        for (auto& n : panel.screen->notifications) {
            t(n.from);
            t(n.text);
        }
    }
    return page;
}

std::vector<PageText> textsOf(const Page& page) {
    std::vector<PageText> out;
    auto add = [&](const AString& text, const AString& where, const AString& who = {}) {
        if (!text.empty()) out.push_back({ .text = text, .where = where, .who = who });
    };
    if (page.chapterTitle) add(*page.chapterTitle, "chapter");
    add(page.chapterSubtitle, "chapter");
    for (const auto& panel : page.panels) {
        if (panel.screen) {
            const auto& sc = *panel.screen;
            const auto& where = panel.screenOrigin.empty() ? panel.origin : panel.screenOrigin;
            add(sc.title, where);
            add(sc.date, where);
            for (const auto& l : sc.lines) add(l, where);
            for (const auto& n : sc.notifications) {
                add(n.from, where);
                add(n.text, where);
            }
            add(sc.button, where);
        }
        for (const auto& b : panel.bubbles) {
            add(b.speakerName, "name", b.speaker);
            add(b.key.empty() ? b.text : b.key, b.origin, b.speaker);
        }
    }
    return out;
}

}   // namespace kn
