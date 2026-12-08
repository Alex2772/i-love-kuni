// Static lint of the story text (string literals in story/src/story/**/*.cpp), the same way ArtContinuityTest reads
// the art docs: it covers every branch, including those no test walks (docs/art/README.md «Опыт», EDITS.md).
//  - «Он» after a sentence whose subject is a masculine thing or the cat («Провод так и висит в воздухе. Он встаёт.»):
//    the reader takes «он» for the cable. Name the person («Папик встаёт»).
//  - words of the design docs leaked into the text of the game («Кошки видят: в сне это канон»).
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <regex>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;

fs::path storyRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "story" / "src" / "story")) return p / "story" / "src" / "story";
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src/story not found above " << fs::current_path();
    return {};
}

struct Literal {
    fs::path file;
    size_t line;
    std::string text;
};

/// Every "..." literal of the story sources outside of `//` comments.
std::vector<Literal> literals() {
    std::vector<Literal> r;
    const std::regex str(R"re("((?:[^"\\]|\\.)*)")re");
    for (const auto& e : fs::recursive_directory_iterator(storyRoot())) {
        if (e.path().extension() != ".cpp" || e.path().string().find("/images/") != std::string::npos) continue;
        std::ifstream f(e.path());
        size_t n = 0;
        for (std::string l; std::getline(f, l);) {
            ++n;
            if (const auto c = l.find("//"); c != std::string::npos && l.find('"') > c) continue;   // comment only
            for (std::sregex_iterator it(l.begin(), l.end(), str), end; it != end; ++it) {
                r.push_back({ e.path(), n, (*it)[1] });
            }
        }
    }
    return r;
}

}   // namespace

TEST(TextLint, HeAfterAMasculineThingNamesThePerson) {
    // subject of the previous sentence is a masculine object / the cat, and the next sentence starts with «Он»
    const std::regex bad(R"re((Провод|Кот|Телефон|Стул|Стол|Экран|Свет|Ветер|Дождь|Чай|Ноутбук|Чат|Звук|Голос|Плед)\b[^.!?]*[.!?] +Он )re");
    // the same «он» all along: «Кот не отвечает. Он смотрит.»
    const std::vector<std::string> sameSubject = { "Кот не отвечает. Он смотрит" };
    for (const auto& l : literals()) {
        bool ok = false;
        for (const auto& s : sameSubject) ok |= l.text.find(s) != std::string::npos;
        if (ok) continue;
        std::smatch m;
        if (std::regex_search(l.text, m, bad)) {
            ADD_FAILURE() << l.file.string() << ":" << l.line << ": «Он» right after «" << m[1]
                          << "…»: the reader takes it for the object; write the name (Папик/Куня) instead: " << l.text;
        }
    }
}

TEST(TextLint, NoDesignDocWordsInTheText) {
    const std::regex meta(R"re(в сне|это канон|\bканон\b|\bPOV\b|docs/|механик)re", std::regex::icase);
    for (const auto& l : literals()) {
        std::smatch m;
        if (std::regex_search(l.text, m, meta)) {
            ADD_FAILURE() << l.file.string() << ":" << l.line << ": «" << m.str() << "» sounds like the design docs, not like the story: " << l.text;
        }
    }
}

/// The bell is Kuni's (docs/STORY.md): a «динь» onomatopoeia rings only on a panel where her bell sounds (sound("bell…"))
/// or the text names it («Колокольчик звякает»). A phone notification is «вжжж» (the brush «БЗЗ» read as «Б333», w10 c) (sound("buzz")): her «мяу» on the
/// Moscow bridge had no sound word, and «динь» there would give her bell to a phone (wave s).
TEST(TextLint, BellSoundWordOnlyWithHerBell) {
    const std::regex bellWord(R"re(sfx\("[^"]*(динь|тинь|дзинь|звяк))re");
    for (const auto& e : fs::recursive_directory_iterator(storyRoot())) {
        if (e.path().extension() != ".cpp") continue;
        std::ifstream f(e.path());
        std::vector<std::string> lines;
        for (std::string l; std::getline(f, l);) lines.push_back(l);
        for (size_t i = 0; i < lines.size(); ++i) {
            if (!std::regex_search(lines[i], bellWord)) continue;
            bool bell = false, buzz = false, authorChecked = false;
            for (size_t j = i + 1; j-- > 0;) {   // back to the panel the word is drawn on
                const auto& l = lines[j];
                bell |= l.find("sound(\"bell") != std::string::npos || l.find("олокольчик") != std::string::npos;
                buzz |= l.find("sound(\"buzz\")") != std::string::npos;
                if (l.find("panel(") != std::string::npos) {
                    // the author checked it by eye (Panel::checkedByAuthor): marked, or one picture on the whole page
                    authorChecked = l.find(".ignoreValidationErrors = true") != std::string::npos ||
                                    l.find(".rect = { 0, 0, 1, 1 }") != std::string::npos;
                    break;
                }
                if (l.find("page();") != std::string::npos || l.find("page(Transition::") != std::string::npos) break;
            }
            if (authorChecked) continue;
            EXPECT_TRUE(bell && !buzz) << e.path().string() << ":" << i + 1 << ": a bell word with no bell of hers on the panel"
                                       << (buzz ? " (and the phone buzzes: write «вжжж»)" : "") << ": " << lines[i];
        }
    }
}

/// A cut line must not leave a hole: a line commented out (`// co_await narrate("Капля из открытого окна…")`) and a later
/// live line of the same scene function that points back at what only the cut line introduced («Он смотрит прямо на
/// эту каплю») — the reader gets «эту» with nothing before it (reader review w1-C, Inv3Centimetre). Restore the line or
/// rewrite the pointer.
TEST(TextLint, NoLineLeansOnACutOne) {
    const std::regex cut(R"re(^\s*//\s*co_await\s+\w+(?:\.\w+)?\(.*"((?:[^"\\]|\\.)*)")re");
    const std::regex str(R"re("((?:[^"\\]|\\.)*)")re");
    const std::regex pointer(R"re((?:^|[ «(])(эту|этот|эта|это|эти|этой|этим|этого|тот самый|та самая|ту самую)\s+([^\s.,!?:;»)]+))re");
    // letters 2..4 of a word (UTF-8 Cyrillic is 2 bytes a letter): «каплю» and «Капля» share «апл», the case of the first doesn't matter
    const auto stem = [](const std::string& w) { return w.size() >= 8 ? w.substr(2, 6) : std::string(); };
    for (const auto& e : fs::recursive_directory_iterator(storyRoot())) {
        if (e.path().extension() != ".cpp") continue;
        std::ifstream f(e.path());
        std::vector<std::string> lines;
        for (std::string l; std::getline(f, l);) lines.push_back(l);
        std::string cutText, liveText;   // of the current scene function
        bool authorChecked = false;   // the current panel: the author checked it by eye (Panel::checkedByAuthor)
        for (size_t i = 0; i < lines.size(); ++i) {
            const auto& l = lines[i];
            if (!l.empty() && l[0] != ' ' && l[0] != '}' && l[0] != '/' && l[0] != '#' && l.back() == '{') {
                cutText.clear();   // a new function at column 0
                liveText.clear();
                authorChecked = false;
            }
            if (l.find("panel(") != std::string::npos && l.find("//") > l.find("panel(")) {
                authorChecked = l.find(".ignoreValidationErrors = true") != std::string::npos ||
                                l.find(".rect = { 0, 0, 1, 1 }") != std::string::npos;
            }
            std::smatch m;
            if (std::regex_search(l, m, cut)) {
                cutText += " " + m[1].str();
                continue;
            }
            if (const auto c = l.find("//"); c != std::string::npos && l.find('"') > c) continue;
            for (std::sregex_iterator it(l.begin(), l.end(), str), end; it != end; ++it) {
                const std::string text = (*it)[1];
                for (std::sregex_iterator p(text.begin(), text.end(), pointer); p != end; ++p) {
                    const auto s = stem((*p)[2]);
                    if (s.empty() || cutText.find(s) == std::string::npos || liveText.find(s) != std::string::npos) continue;
                    if (authorChecked) continue;
                    // «Греть — это вставать»: the copula «— это», not a pointer at anything
                    if (const auto before = text.substr(0, p->position(1)); before.ends_with("— ") || before.ends_with("- ")) continue;
                    ADD_FAILURE() << e.path().string() << ":" << i + 1 << ": «" << (*p)[0].str()
                                  << "» points at what only a commented-out line introduced: " << text;
                }
                liveText += " " + text;
            }
        }
    }
}

/// No „low-9“ quotes in the text: the manga font draws „ as two commas, so «ну хоть не „дочка“» read as a typo
/// (reader review full-w6-G p61). Nested quotes are rephrased, as «ну хоть не «дочка»».
TEST(TextLint, NoLowNineQuotes) {
    for (const auto& l : literals()) {
        EXPECT_EQ(l.text.find("„"), std::string::npos) << l.file.string() << ":" << l.line << ": „ draws as two commas: " << l.text;
    }
}
