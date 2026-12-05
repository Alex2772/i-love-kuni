// A message the text quotes is on the phone it is written on: a narration box that says someone writes or answers
// «…» on a panel with a phone screen has those words in the chat. Reader review w2a
// (reports/reader-review/full-w2-A.md, item 8): «Он пишет Нике. «Не спишь?»» stood over a chat with no «не спишь?».
// Known offenders of other chapters: story/tests/quoted_message_debt.txt (one «file:line: «quote»» per line).
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "SharedWalk.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <cctype>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

constexpr std::array WRITES = { "пишет", "пишу", "отвечает", "отвечаю", "отправляет" };

/// UTF-8 Cyrillic and Latin to lower case (AString::lowercase() leaves Cyrillic capitals as they are)
std::string lower(std::string_view s) {
    std::string r;
    r.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        const auto c = static_cast<unsigned char>(s[i]);
        const auto next = i + 1 < s.size() ? static_cast<unsigned char>(s[i + 1]) : 0;
        if (c == 0xD0 && next >= 0x90 && next <= 0x9F) { r += '\xD0'; r += static_cast<char>(next + 0x20); ++i; continue; }   // А..П
        if (c == 0xD0 && next >= 0xA0 && next <= 0xAF) { r += '\xD1'; r += static_cast<char>(next - 0x20); ++i; continue; }   // Р..Я
        if (c == 0xD0 && next == 0x81) { r += "\xD1\x91"; ++i; continue; }                                                     // Ё
        r += static_cast<char>(std::tolower(c));
    }
    return r;
}

/// «a» «b» -> {a, b}, without the closing punctuation of each quote
std::vector<std::string> quotes(std::string_view s) {
    constexpr std::string_view OPEN = "«", CLOSE = "»";
    std::vector<std::string> r;
    for (size_t at = 0; (at = s.find(OPEN, at)) != std::string_view::npos;) {
        const size_t from = at + OPEN.size();
        const size_t to = s.find(CLOSE, from);
        if (to == std::string_view::npos) break;
        std::string q(s.substr(from, to - from));
        while (!q.empty() && std::string_view("?!.,… ").find(q.back()) != std::string_view::npos) q.pop_back();
        if (q.ends_with("\xE2\x80\xA6")) q.resize(q.size() - 3);   // …
        if (!q.empty()) r.push_back(lower(q));
        at = to + CLOSE.size();
    }
    return r;
}

bool writes(const std::string& text) {
    return std::ranges::any_of(WRITES, [&](const char* w) { return text.find(w) != std::string::npos; });
}

/// "…/story/src/story/01_meeting/02_interlude1/Pubert.cpp:24" -> "01_meeting/02_interlude1/Pubert.cpp:24"
std::string shortOrigin(std::string s) {
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

struct Offenders {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (!p.screen || p.screen->kind != kn::ScreenKind::PHONE) continue;
            std::string chat;
            for (const auto& n : p.screen->notifications) chat += lower(n.text.toStdString()) + "\n";
            for (const auto& b : p.bubbles) {
                if (b.kind != kn::BubbleKind::NARRATION) continue;
                const auto text = lower(b.text.toStdString());
                if (!writes(text)) continue;
                for (const auto& q : quotes(b.text.toStdString())) {
                    if (chat.find(q) == std::string::npos) found->insert(shortOrigin(b.origin.toStdString()) + ": «" + q + "»");
                }
            }
        }
        return {};
    }
};

Offenders& offenders() {
    static Offenders o;
    return o;
}

/// The words a box may be made of besides the quote and still say nothing the screen beside it doesn't: «Он пишет: «…».»
constexpr std::array ATTRIBUTION = { "он", "она", "я", "пишет", "пишу", "отвечает", "отвечаю", "отправляет" };

/// The words of `s` outside «…», lower case, punctuation dropped.
std::vector<std::string> wordsOutsideQuotes(std::string_view s) {
    std::string bare;
    for (size_t at = 0; at < s.size();) {
        const size_t open = s.find("«", at);
        bare += s.substr(at, open == std::string_view::npos ? std::string_view::npos : open - at);
        if (open == std::string_view::npos) break;
        const size_t close = s.find("»", open);
        if (close == std::string_view::npos) break;
        at = close + std::string_view("»").size();
    }
    std::vector<std::string> r;
    std::string word;
    for (const auto c : lower(bare)) {
        if (std::string_view(" .,:;!?-\n").find(c) != std::string_view::npos) {   // ASCII only: a byte of «—» is inside «р»
            if (!word.empty()) r.push_back(std::exchange(word, {}));
            continue;
        }
        word += c;
    }
    if (!word.empty()) r.push_back(word);
    std::erase_if(r, [](const std::string& w) { return w == "—" || w == "–" || w == "…"; });
    return r;
}

/// A box that only repeats the message written on its panel's screen, word for word: «Он пишет: «а как вывести?»» over a
/// chat that shows «я: а как вывести?» (full-w8-H p15, both readers: «подпись повторяет экран слово в слово»).
struct Echoes {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (!p.screen) continue;
            std::string shown;
            for (const auto& l : p.screen->lines) shown += lower(l.toStdString()) + "\n";
            for (const auto& n : p.screen->notifications) shown += lower(n.text.toStdString()) + "\n";
            for (const auto& b : p.bubbles) {
                if (b.kind != kn::BubbleKind::NARRATION) continue;
                const auto qs = quotes(b.text.toStdString());
                if (qs.empty() || !std::ranges::all_of(qs, [&](const auto& q) { return shown.find(q) != std::string::npos; })) continue;
                const auto words = wordsOutsideQuotes(b.text.toStdString());
                const bool bare = std::ranges::all_of(words, [](const auto& w) {
                    return std::ranges::any_of(ATTRIBUTION, [&](const char* a) { return w == a; });
                });
                if (bare && writes(lower(b.text.toStdString()))) found->insert(shortOrigin(b.origin.toStdString()));
            }
        }
        return {};
    }
};

Echoes& echoes() {
    static Echoes e;
    return e;
}

/// Her chat window («Kuni~» on top), her persona.md terminal in 🐾/🍼 («persona.md» on top), or a crop of either (any line
/// signed `kuni>`) with a line opened by a bare `>`: that is the user's prompt, his, so her own words read as his
/// (full-w8-F programmer, full-w8-I1 p21, both readers; QA w8 #17 for the terminals). Hers are signed `kuni>`.
bool isHerChat(const std::vector<AString>& lines) {
    if (lines.empty()) return false;
    if (lines.front() == "Kuni~" || lines.front() == "persona.md") return true;
    return std::ranges::any_of(lines, [](const AString& l) { return l.toStdString().starts_with("kuni>"); });
}

struct UnsignedKuniLines {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (!p.screen || !isHerChat(p.screen->lines)) continue;
            for (const auto& l : p.screen->lines) {
                if (l.toStdString().starts_with(">")) found->insert(shortOrigin(p.origin.toStdString()) + ": " + l.toStdString());
            }
        }
        return {};
    }
};

UnsignedKuniLines& unsignedKuniLines() {
    static UnsignedKuniLines u;
    return u;
}

std::set<std::string> debt() {
    namespace fs = std::filesystem;
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::set<std::string> r;
    std::ifstream f(root / "story" / "tests" / "quoted_message_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') r.insert(l);
    }
    return r;
}

}   // namespace

const size_t QUOTED_MESSAGE = walk::add("Story.QuotedMessageIsOnThePhone", [] { return kn::ExploreCheck(offenders()); });
const size_t KUNI_SIGNED = walk::add("Story.KuniChatLinesAreSigned", [] { return kn::ExploreCheck(unsignedKuniLines()); });
const size_t SCREEN_ECHO = walk::add("Story.BoxDoesNotEchoTheScreen", [] { return kn::ExploreCheck(echoes()); });

TEST(Story, QuotedMessageIsOnThePhone) {
    walk::reports(QUOTED_MESSAGE);
    const auto listed = debt();
    for (const auto& o : *offenders().found) {
        if (listed.contains(o)) continue;
        ADD_FAILURE() << o << ": the text quotes a message written on this panel's phone, the chat does not have it";
    }
    for (const auto& l : listed) {
        if (!offenders().found->contains(l)) ADD_FAILURE() << l << ": fixed, delete it from story/tests/quoted_message_debt.txt";
    }
}

TEST(Story, BoxDoesNotEchoTheScreen) {
    walk::reports(SCREEN_ECHO);
    for (const auto& o : *echoes().found) {
        ADD_FAILURE() << o << ": the box only repeats the message on this panel's screen («Он пишет: «…»»); the screen says it, cut the box";
    }
}

TEST(Story, KuniChatLinesAreSigned) {
    walk::reports(KUNI_SIGNED);
    for (const auto& o : *unsignedKuniLines().found) {
        ADD_FAILURE() << o << ": her line in her chat starts with a bare «>», the user's prompt; sign it «kuni>»";
    }
}
