// The author checked some panels by eye (owner, 2026-11-29): a whole-page picture and a panel marked
// `.ignoreValidationErrors` (kn::Panel::checkedByAuthor). Every check of layout and art skips them. This guard keeps a new
// check from forgetting it: a test that reads the panels of a page either skips the author's ones or is listed below as a
// test of story facts, which hold on any panel.
#include <gtest/gtest.h>

#include <kn/Page.h>

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string_view>

namespace {

namespace fs = std::filesystem;

/// Tests that read the panels for a fact of the story, not for how the page is laid out or drawn.
struct Functional {
    std::string_view file;
    std::string_view why;
};
constexpr std::array FUNCTIONAL = {
    Functional { "AerographyTest.cpp", "who is on the panels of a route" },
    Functional { "AirbrushTest.cpp", "which scenes a route shows" },
    Functional { "Balance.cpp", "which scenes a playthrough met (the nights, the threshold checks behind a scene)" },
    Functional { "BondDistributionReport.cpp", "a report of the bonds at the threshold checks, it fails nothing" },
    Functional { "Ch6Test.cpp", "memory gaps and pauses of chapter 6" },
    Functional { "ChatScreenTest.cpp", "the text of a chat screen" },
    Functional { "EdgeTest.cpp", "the rounds of the Edge loop" },
    Functional { "EpilogueWakeTest.cpp", "the epilogue's time jump" },
    Functional { "MangaLanguageReport.cpp", "a report, it fails nothing" },
    Functional { "NameHimTest.cpp", "what her phone shows" },
    Functional { "PawHintTest.cpp", "which hints a route shows" },
    Functional { "PhoneBuzzTest.cpp", "a buzzing phone has its sound word" },
    Functional { "PhoneTimeTest.cpp", "the clock on the phone goes forward" },
    Functional { "QuestionsTest.cpp", "the wording of questions" },
    Functional { "QuotedMessageTest.cpp", "a quoted message is on the phone" },
    Functional { "RememberTest.cpp", "the frames of «Помнишь?»" },
    Functional { "SandboxRouteTest.cpp", "what a sandbox route takes" },
    Functional { "SideCastDropTest.cpp", "who speaks after a side girl was let go" },
    Functional { "SkipTest.cpp", "what the skip marks as read" },
    Functional { "SkullEpilogueTest.cpp", "the lines of the skull epilogue" },
    Functional { "StoryTreeTest.cpp", "which folder of the story tree a page comes from" },
    Functional { "TarotTest.cpp", "the tarot minigame" },
    Functional { "TimeJumpTest.cpp", "a time jump fades to black" },
    Functional { "VisibleTest.cpp", "every click shows something, a clock goes forward" },
    Functional { "WhatBecameTest.cpp", "who is beside him in an ending" },
};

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
    for (const auto& e : fs::directory_iterator(testsRoot())) {
        if (e.path().extension() != ".cpp") continue;
        const auto name = e.path().filename().string();
        std::ifstream f(e.path());
        std::stringstream text;
        text << f.rdbuf();
        const auto src = text.str();
        if (src.find(".panels") == std::string::npos || src.find("checkedByAuthor") != std::string::npos) continue;
        const bool functional = std::ranges::any_of(FUNCTIONAL, [&](const Functional& t) { return t.file == name; });
        EXPECT_TRUE(functional) << name << " reads the panels of a page but does not skip the ones the author checked: "
                                << "`if (p.checkedByAuthor()) continue;` in a check of layout or art, or list it in "
                                   "FUNCTIONAL of CheckedByAuthorTest.cpp if it checks a fact of the story";
    }
}
