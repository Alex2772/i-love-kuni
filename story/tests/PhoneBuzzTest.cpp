// A phone that buzzes in the text buzzes on the page too: the panel whose text says «вибрирует», «жужжит» or «телефон
// дёргается» carries an SFX («вжжж»), as his phone always does (prologue Sterile, NikaMeet, Loop). Reader review w1a
// (reports/reader-review/full-w1-A.md, item 3): her phone in inv1 «Ну позязя» buzzed only in the narration, the rhyme
// with his phone was lost. Known offenders of other chapters: story/tests/phone_buzz_debt.txt (counted per file).
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "SharedWalk.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <string>

namespace {

constexpr std::array BUZZ = { "вибрир", "жужж" };
constexpr std::array TWITCH = { "дёргается", "дергается" };   // only with «телефон» in the same line: ears twitch too
constexpr std::array PHONE = { "телефон", "Телефон" };   // AString::lowercase() leaves Cyrillic capitals as they are

bool buzzes(const AString& text) {
    const auto t = text.lowercase();
    if (std::ranges::any_of(BUZZ, [&](const char* w) { return t.contains(w); })) return true;
    if (std::ranges::none_of(PHONE, [&](const char* w) { return t.contains(w); })) return false;
    return std::ranges::any_of(TWITCH, [&](const char* w) { return t.contains(w); });
}

/// "…/story/src/story/01_meeting/02_interlude1/Pubert.cpp:24" -> "01_meeting/02_interlude1/Pubert.cpp:24"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

struct Offenders {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            const bool hasSfx = std::ranges::any_of(p.bubbles, [](const kn::Bubble& b) { return b.kind == kn::BubbleKind::SFX; });
            if (hasSfx) continue;
            for (const auto& b : p.bubbles) {
                if (buzzes(b.text)) found->insert(shortOrigin(b.origin));
            }
        }
        return {};
    }
};

Offenders& offenders() {
    static Offenders o;
    return o;
}

/// "file" -> how many of its lines are listed
std::map<std::string, size_t> debt() {
    namespace fs = std::filesystem;
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::map<std::string, size_t> r;
    std::ifstream f(root / "story" / "tests" / "phone_buzz_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') ++r[l.substr(0, l.rfind(':'))];
    }
    return r;
}

}   // namespace

const size_t PHONE_BUZZ = walk::add("Story.BuzzingPhoneHasSfx", [] { return kn::ExploreCheck(offenders()); });

TEST(Story, BuzzingPhoneHasSfx) {
    walk::reports(PHONE_BUZZ);
    std::map<std::string, std::set<std::string>> now;
    for (const auto& o : *offenders().found) now[o.substr(0, o.rfind(':'))].insert(o);
    const auto listed = debt();
    for (const auto& [file, lines] : now) {
        const size_t allowed = listed.contains(file) ? listed.at(file) : 0;
        if (lines.size() <= allowed) continue;
        for (const auto& o : lines) {
            ADD_FAILURE() << o << ": the text says the phone buzzes, the panel has no sfx («вжжж») (" << allowed
                          << " allowed in story/tests/phone_buzz_debt.txt)";
        }
    }
    for (const auto& [file, count] : listed) {
        const size_t have = now.contains(file) ? now.at(file).size() : 0;
        if (have < count) {
            ADD_FAILURE() << file << ": " << have << " offenders, " << count << " listed: delete " << (count - have)
                          << " line(s) from story/tests/phone_buzz_debt.txt";
        }
    }
}
