// The sound words (SFX) of the pages: a buzzing phone has its sound word on the panel, and one SFX does not repeat on a
// page. One section per check.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "infra/SharedWalk.h"
#include "infra/Debt.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <string>

// ==== section: PhoneBuzzTest ====
// A phone that buzzes in the text buzzes on the page too: the panel whose text says «вибрирует», «жужжит» or «телефон
// дёргается» carries an SFX («вжжж»), as his phone always does (prologue Sterile, NikaMeet, Loop). Reader review w1a
// (reports/reader-review/full-w1-A.md, item 3): her phone in inv1 «Ну позязя» buzzed only in the narration, the rhyme
// with his phone was lost. Known offenders of other chapters: story/tests/debt/phone_buzz_debt.txt (counted per file).
namespace phone_buzz {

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
    std::map<std::string, size_t> r;
    for (const auto& l : debts::entries("phone_buzz_debt.txt")) ++r[l.substr(0, l.rfind(':'))];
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
                          << " allowed in story/tests/debt/phone_buzz_debt.txt)";
        }
    }
    for (const auto& [file, count] : listed) {
        const size_t have = now.contains(file) ? now.at(file).size() : 0;
        if (have < count) {
            ADD_FAILURE() << file << ": " << have << " offenders, " << count << " listed: delete " << (count - have)
                          << " line(s) from story/tests/debt/phone_buzz_debt.txt";
        }
    }
}

}   // namespace phone_buzz

// ==== section: RepeatedSfxTest ====
// One sound, one event: the same SFX written twice on one page reads as the thing happening twice. Reader wave w8-C
// (reports/reader-review/full-w8-C.md, both readers): the pothole «БАМ» came back under «тсс. я сплю.» on the next frame
// and read as a second bump in the middle of the talk. A real repeat (a knock that goes on, the compressor) is either one
// SFX or two different spellings. Known offenders of other chapters: story/tests/debt/repeated_sfx_debt.txt (counted per file).
namespace repeated_sfx {

namespace {

/// "…/story/src/story/02_world/02_workshop/Bumps.cpp:70" -> "02_world/02_workshop/Bumps.cpp:70"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

struct Offenders {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        std::map<std::string, std::string> first;   // sfx text -> origin of its first use on this page
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            for (const auto& b : p.bubbles) {
                if (b.kind != kn::BubbleKind::SFX) continue;
                const auto origin = shortOrigin(b.origin);
                const auto [it, fresh] = first.try_emplace(b.text.toStdString(), origin);
                if (!fresh && it->second != origin) found->insert(origin);   // one line in a loop is one sound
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
    std::map<std::string, size_t> r;
    for (const auto& l : debts::entries("repeated_sfx_debt.txt")) ++r[l.substr(0, l.rfind(':'))];
    return r;
}

}   // namespace

const size_t REPEATED_SFX = walk::add("Story.NoSfxRepeatsOnAPage", [] { return kn::ExploreCheck(offenders()); });

TEST(Story, NoSfxRepeatsOnAPage) {
    walk::reports(REPEATED_SFX);
    std::map<std::string, std::set<std::string>> now;
    for (const auto& o : *offenders().found) now[o.substr(0, o.rfind(':'))].insert(o);
    const auto listed = debt();
    for (const auto& [file, lines] : now) {
        const size_t allowed = listed.contains(file) ? listed.at(file) : 0;
        if (lines.size() <= allowed) continue;
        for (const auto& o : lines) {
            ADD_FAILURE() << o << ": the same sfx is already on this page, it reads as the thing happening again ("
                          << allowed << " allowed in story/tests/debt/repeated_sfx_debt.txt)";
        }
    }
    for (const auto& [file, count] : listed) {
        const size_t have = now.contains(file) ? now.at(file).size() : 0;
        if (have < count) {
            ADD_FAILURE() << file << ": " << have << " offenders, " << count << " listed: delete " << (count - have)
                          << " line(s) from story/tests/debt/repeated_sfx_debt.txt";
        }
    }
}

}   // namespace repeated_sfx
