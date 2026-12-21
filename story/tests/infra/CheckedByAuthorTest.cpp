// The author checked some panels by eye (owner, 2026-11-29): a whole-page picture and a panel marked
// `.ignoreValidationErrors` (kn::Panel::checkedByAuthor). Every check of layout and art skips them. This guard keeps a new
// check from forgetting it: a test that reads the panels of a page either skips the author's ones or is listed below as a
// test of story facts, which hold on any panel. A file of several checks (`// ==== section: <Name> ====`, e.g.
// OwnerTest.cpp) is judged section by section.
#include <gtest/gtest.h>

#include <kn/Page.h>

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

namespace fs = std::filesystem;

/// Tests that read the panels for a fact of the story, not for how the page is laid out or drawn: a test file by its stem,
/// or a section of a file of several checks by its name.
struct Functional {
    std::string_view unit;
    std::string_view why;
};
constexpr std::array FUNCTIONAL = {
    Functional { "AerographyTest", "who is on the panels of a route" },
    Functional { "AirbrushTest", "which scenes a route shows" },
    Functional { "Balance", "which scenes a playthrough met (the nights, the threshold checks behind a scene)" },
    Functional { "Ch6Test", "memory gaps and pauses of chapter 6" },
    Functional { "ChatScreenTest", "the text of a chat screen" },
    Functional { "EdgeLoopTest", "the rounds of the Edge loop" },
    Functional { "EdgeNurseryTest", "the VN rounds of the Edge loop" },
    Functional { "EdgeRemorseTest", "what his side of the Edge night shows" },
    Functional { "EpilogueWakeTest", "the epilogue's time jump" },
    Functional { "MangaLanguageReport", "a report, it fails nothing" },
    Functional { "NameHimTest", "what her phone shows" },
    Functional { "OwnLookTest", "whether «Утро» shows her own look" },
    Functional { "PawHintTest", "which hints a route shows" },
    Functional { "PhoneBuzzTest", "a buzzing phone has its sound word" },
    Functional { "PhoneTimeTest", "the clock on the phone goes forward" },
    Functional { "QuestionsTest", "the wording of questions" },
    Functional { "QuotedMessageTest", "a quoted message is on the phone" },
    Functional { "RememberTest", "the frames of «Помнишь?»" },
    Functional { "SandboxRouteTest", "what a sandbox route takes" },
    Functional { "ScoutTest", "the scout reads the pages the game plays, to the letter" },
    Functional { "SideCastDropTest", "who speaks after a side girl was let go" },
    Functional { "SkipTest", "what the skip marks as read" },
    Functional { "SkullEpilogueTest", "the lines of the skull epilogue" },
    Functional { "StoryTreeTest", "which folder of the story tree a page comes from" },
    Functional { "TarotTest", "the tarot minigame" },
    Functional { "TimeJumpTest", "a time jump fades to black" },
    Functional { "VisibleTest", "every click shows something, a clock goes forward" },
    Functional { "WhatBecameTest", "who is beside him in an ending" },
};

/// A check of the tests: a whole file, or one section of a file of several.
struct Unit {
    std::string name;
    std::string src;
};

/// The units of a test file: its sections (`// ==== section: <Name> ====`), or the whole file named by its stem.
std::vector<Unit> unitsOf(const fs::path& file) {
    std::ifstream f(file);
    const std::string marker = "// ==== section: ";
    std::vector<Unit> units;
    std::string whole;
    for (std::string l; std::getline(f, l);) {
        if (l.starts_with(marker)) {
            units.push_back({ .name = l.substr(marker.size(), l.find(' ', marker.size()) - marker.size()) });
            continue;
        }
        (units.empty() ? whole : units.back().src) += l + "\n";
    }
    if (units.empty()) units.push_back({ .name = file.stem().string(), .src = std::move(whole) });
    return units;
}

fs::path testsRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "story" / "tests")) return p / "story" / "tests";
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/tests not found above " << fs::current_path();
    return {};
}

}   // namespace

TEST(CheckedByAuthor, WholePageOrMarked) {
    EXPECT_TRUE((kn::Panel { .rect = { 0, 0, 1, 1 } }).checkedByAuthor());
    EXPECT_TRUE((kn::Panel { .rect = { 0, 0.5f, 1, 0.5f }, .ignoreValidationErrors = true }).checkedByAuthor());
    EXPECT_FALSE((kn::Panel { .rect = { 0, 0.5f, 1, 0.5f } }).checkedByAuthor());
    EXPECT_FALSE((kn::Panel { .rect = { 0, 0, 1, 1 }, .vn = true }).checkedByAuthor()) << "a VN screen is not a page the author laid out";
}

TEST(CheckedByAuthor, EveryLayoutCheckSkipsThem) {
    size_t files = 0;
    for (const auto& e : fs::recursive_directory_iterator(testsRoot())) {
        if (e.path().extension() != ".cpp") continue;
        ++files;
        for (const auto& [name, src] : unitsOf(e.path())) {
            if (src.find(".panels") == std::string::npos || src.find("checkedByAuthor") != std::string::npos) continue;
            const bool functional = std::ranges::any_of(FUNCTIONAL, [&](const Functional& t) { return t.unit == name; });
            EXPECT_TRUE(functional) << name << " (" << e.path().filename().string() << ") reads the panels of a page but does not "
                                    << "skip the ones the author checked: `if (p.checkedByAuthor()) continue;` in a check of "
                                       "layout or art, or list it in FUNCTIONAL of CheckedByAuthorTest.cpp if it checks a fact of the story";
        }
    }
    EXPECT_GT(files, 40u) << "the story tests are not under " << testsRoot();
}
