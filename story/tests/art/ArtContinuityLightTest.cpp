// Art ↔ text continuity, the light (the rules in ArtContinuity.h): the light changes only after text that says so, the
// time of day in the text matches its picture, every used picture says its time of day.
#include <gtest/gtest.h>

#include "ArtContinuity.h"
#include "infra/ArtDocs.h"
#include "infra/Debt.h"

#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <regex>
#include <set>
#include <string>
#include <vector>

using namespace art_continuity;

TEST(ArtContinuity, LightChangesOnlyAfterTextThatSaysSo) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    const std::regex marker(R"((утр|Утр|вечер|Вечер|ночь|Ночь|ночи|ночью|стемнел|смеркал|рассвел|рассвет|закат|днём|Днём|полдень|через час|Через час|\d\d:\d\d))");
    const auto dark = [](const std::string& t) { return t == "evening" || t == "night"; };
    constexpr size_t CAPTION_REACH = 8;   // lines after the panel() where its first caption may stand
    // known since comments stopped counting, `file picture previous  # why` (story/tests/debt/light_change_debt.txt): say the
    // change in a caption (or tag/wrap the picture) and delete the line; a listed one that passes fails
    const auto storyDir = root / "story" / "src" / "story";
    std::set<std::string> debt, debtSeen;
    for (const auto& l : debts::entries("light_change_debt.txt")) {
        const auto entry = l.substr(0, l.find("  #"));
        if (!entry.empty() && entry[0] != '#') debt.insert(entry);
    }
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        const auto text = literalsOf(lines);
        const auto file = fs::relative(e.path(), storyDir).generic_string();
        const auto helpers = helperTexts(lines, text);
        static const std::regex call(R"((\w+)\()");
        const auto saysIt = [&](size_t j) {
            if (std::regex_search(text[j], marker)) return true;
            const auto code = lines[j].substr(0, lines[j].find("//"));
            for (std::sregex_iterator it(code.begin(), code.end(), call), end; it != end; ++it) {
                if (auto h = helpers.find((*it)[1]); h != helpers.end() && std::regex_search(h->second, marker)) return true;
            }
            return false;
        };
        std::string prevTime, prevName;
        size_t prevLine = 0;
        for (size_t i = 0; i < lines.size(); ++i) {
            if (opensDefinition(lines[i])) prevTime.clear();
            // a branch that ends in co_return is not read before the code under it (held hug_tea_laugh → !held kitchen_door)
            if (lines[i].substr(0, lines[i].find("//")).find("co_return") != std::string::npos) {
                prevTime.clear();
                continue;
            }
            const auto uses = presentUses(lines[i]);
            if (uses.empty()) continue;
            const auto& m = uses.front();
            auto a = art.find(m[1].str() + "::" + m[2].str());
            if (a == art.end() || a->second.time.empty()) continue;
            if (!prevTime.empty() && dark(prevTime) != dark(a->second.time)) {
                bool said = false;
                for (size_t j = prevLine; j <= i && !said; ++j) {
                    said = saysIt(j);
                }
                // …or the first caption on the new picture says it («Утром. Пустая половина кровати.» on the morning
                // bed after the night balcony), or the clock of a phone drawn on it (`screen(phone("14:02", …))`): they
                // are read with the picture, not after it
                for (size_t j = i + 1; j < lines.size() && j <= i + CAPTION_REACH && !said && !std::regex_search(lines[j], use); ++j) {
                    if (lines[j].find("screen(") != std::string::npos) said = std::regex_search(text[j], marker);
                    if (lines[j].find("narrate(") == std::string::npos) continue;
                    said = std::regex_search(text[j], marker);
                    break;
                }
                const auto key = file + " " + m[2].str() + " " + prevName;
                if (!said && debt.contains(key)) {
                    debtSeen.insert(key);
                    said = true;
                }
                EXPECT_TRUE(said) << e.path().string() << ":" << i + 1 << ": «" << m[2] << "» is " << a->second.time << ", the previous picture «"
                                  << prevName << "» (line " << prevLine + 1 << ") is " << prevTime
                                  << ", and no text between them says the time of day changed (docs/art/README.md «Время суток»)";
            }
            prevTime = a->second.time;
            prevName = m[2];
            prevLine = i;
        }
    }
    for (const auto& d : debt) {
        EXPECT_TRUE(debtSeen.contains(d)) << "«" << d << "» passes now: delete it from story/tests/debt/light_change_debt.txt";
    }
}

namespace {

/// What a line of text says about the time of day now: the word, and whether it is the dark half (evening/night).
struct SaidTime {
    std::string word;
    bool dark;
};

/// «Серый пасмурный вечер.», «Мост. Вечер.», «Следующая ночь.», «Ещё одно утро.»: a sentence of a caption that is only
/// the time of day, with adjectives before it. «Одна фраза за вечер», «весь день», «Это его день» are not: they speak
/// of a time, not set it. Words, not a regex: std::regex reads bytes, so a Cyrillic letter class can't be written.
std::optional<SaidTime> nominalTime(const std::string& caption) {
    static const std::vector<std::pair<std::string, bool>> NOUNS = {
        { "утро", false }, { "Утро", false }, { "день", false }, { "День", false }, { "полдень", false }, { "Полдень", false },
        { "вечер", true }, { "Вечер", true }, { "ночь", true }, { "Ночь", true }, { "полночь", true }, { "Полночь", true },
    };
    static const std::vector<std::string> ADJECTIVE_ENDS = { "ый", "ий", "ой", "ая", "яя", "ое", "ее" };
    static const std::set<std::string> LEADS = { "Ещё", "Еще", "одно", "один", "одна" };
    const auto modifier = [](const std::string& w) {
        return LEADS.contains(w) || std::ranges::any_of(ADJECTIVE_ENDS, [&](const std::string& end) { return w.ends_with(end); });
    };
    static const std::regex sentence(R"(([^.!?]+)[.!?])");
    for (std::sregex_iterator it(caption.begin(), caption.end(), sentence), end; it != end; ++it) {
        std::istringstream ss((*it)[1].str());
        std::vector<std::string> words;
        for (std::string w; ss >> w;) words.push_back(w);
        if (words.empty() || !std::all_of(words.begin(), words.end() - 1, modifier)) continue;
        const auto noun = std::ranges::find(NOUNS, words.back(), &std::pair<std::string, bool>::first);
        if (noun != NOUNS.end()) return SaidTime { .word = noun->first, .dark = noun->second };
    }
    return std::nullopt;
}

/// The time of day a line of the story states: a caption that opens with it («Днём он работает», «Ночью…»), a caption
/// sentence that is only it (nominalTime), or a spoken greeting («Доброе утро, мой господин», «Спокойной ночи»).
std::optional<SaidTime> timeSaid(const std::string& line) {
    static const std::regex lightStart(R"(narrate\("(Днём|Утром|Утро|Полдень)[ .,:])");
    static const std::regex darkStart(R"(narrate\("(Ночью|Ночь|Вечером|Вечер)[ .,:])");
    static const std::regex lightGreeting(R"re((?:\.text = |[a-z]\()"(Доброе утро|доброе утро))re");
    static const std::regex darkGreeting(R"re((?:\.text = |[a-z]\()"(Спокойной ночи|спокойной ночи|Добрый вечер|добрый вечер))re");
    static const std::regex caption(R"re(narrate\("((?:[^"\\]|\\.)*)")re");
    std::smatch m;
    if (std::regex_search(line, m, lightStart) || std::regex_search(line, m, lightGreeting)) return SaidTime { .word = m[1], .dark = false };
    if (std::regex_search(line, m, darkStart) || std::regex_search(line, m, darkGreeting)) return SaidTime { .word = m[1], .dark = true };
    if (std::regex_search(line, m, caption)) return nominalTime(m[1]);
    return std::nullopt;
}

}   // namespace

/// A line that states the time of day stands on a picture of that half of the day: ch2 Meow said «Днём» over the night
/// armchair by the fireplace and cut to her in the sunny kitchen (author 2026-11-14). The text may announce what comes
/// next («Вечером он едет на «четыре пары»» on the morning desk, then the party), so it fails only when neither the
/// picture it is on nor the next picture in the file has that light. What counts as stating it: timeSaid().
TEST(ArtContinuity, TimeOfDayInTextMatchesItsPicture) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    const auto isDark = [](const std::string& t) { return t == "evening" || t == "night"; };
    // known before the widened check, `file word`; fix the art or the text and delete the line (a fixed one left here fails)
    const std::set<std::string> debt = {};
    std::set<std::string> debtSeen;
    struct Use {
        size_t line;
        std::string name, time;
    };
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        std::vector<Use> uses;   // the pictures of the file with a time of day, in order
        for (size_t i = 0; i < lines.size(); ++i) {
            std::smatch m;
            if (!std::regex_search(lines[i], m, use)) continue;
            const auto a = art.find(m[1].str() + "::" + m[2].str());
            uses.push_back({ i, m[2], a == art.end() ? "" : a->second.time });
        }
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].find("//") == lines[i].find_first_not_of(' ')) continue;
            const auto said = timeSaid(lines[i]);
            if (!said) continue;
            const auto next = std::find_if(uses.begin(), uses.end(), [&](const Use& u) { return u.line > i; });
            if (next == uses.begin() || std::prev(next)->time.empty()) continue;
            const auto& on = *std::prev(next);
            const auto agrees = [&](const Use& u) { return u.time.empty() || isDark(u.time) == said->dark; };
            if (agrees(on) || (next != uses.end() && agrees(*next))) continue;
            if (const auto key = e.path().filename().string() + " " + said->word; debt.contains(key)) {
                debtSeen.insert(key);
                continue;
            }
            ADD_FAILURE() << e.path().string() << ":" << i + 1 << ": the text says «" << said->word << "», its picture «" << on.name
                          << "» is " << on.time << " and so is the next one; draw the other light (docs/art `- time:`) or change the text";
        }
    }
    for (const auto& d : debt) EXPECT_TRUE(debtSeen.contains(d)) << d << ": fixed, remove it from the debt of TimeOfDayInTextMatchesItsPicture";
}

/// The time checks above skip a picture without `- time:`, and most pictures had none: «Ночью…» over a day picture
/// slipped through every reader wave and every test (author 2026-11-14). So every picture the story uses says its light,
/// `none` when it has no light cue (the white room, a page close-up). Untagged ones are listed in
/// story/tests/debt/untimed_art_debt.txt (`doc::id`, one per line); a new one fails, so does a listed one that got its tag.
/// Fix: look at the picture and write `- time:` in its docs/art entry, then delete its line.
TEST(ArtContinuity, EveryUsedPictureSaysItsTimeOfDay) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::set<std::string> words = { "morning", "day", "evening", "night", "none" };
    const std::regex use(R"(img::(\w+)::(\w+))");
    std::set<std::string> untimed;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp" && e.path().extension() != ".h") continue;
        if (e.path().parent_path().filename() == "images") continue;   // the declarations, not uses
        for (const auto& line : linesOf(e.path())) {
            const auto l = line.substr(0, line.find("//"));   // «img::tarot::card_*» in a comment is no use
            for (std::sregex_iterator m(l.begin(), l.end(), use), end; m != end; ++m) {
                const auto id = (*m)[1].str() + "::" + (*m)[2].str();
                const auto a = art.find(id);
                if (a == art.end() || a->second.timeTag.empty()) {
                    untimed.insert(id);
                    continue;
                }
                EXPECT_TRUE(words.contains(a->second.timeTag))
                    << "docs/art/" << (*m)[1] << ".md «" << (*m)[2] << "»: `- time: " << a->second.timeTag << "`, want morning|day|evening|night|none";
            }
        }
    }
    std::set<std::string> debt;
    for (const auto& l : debts::entries("untimed_art_debt.txt")) debt.insert(l);
    for (const auto& id : untimed) {
        EXPECT_TRUE(debt.contains(id)) << id << ": used by story/src but its docs/art entry has no `- time: morning|day|evening|night|none`; "
                                          "look at the picture and tag it (the time-of-day checks skip untagged pictures)";
    }
    for (const auto& id : debt) {
        EXPECT_TRUE(untimed.contains(id)) << id << ": tagged now (or no longer used), delete it from story/tests/debt/untimed_art_debt.txt";
    }
}
