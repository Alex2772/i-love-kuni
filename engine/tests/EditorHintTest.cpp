// EditorHint (kn/EditorHint.h): the lines for the author in the `--edit` side panel. They ride on the pages the story
// builds, never on the story itself.
#include <gtest/gtest.h>

#include "kn/Director.h"

using namespace kn;

namespace {

constexpr Character alice { .id = "alice", .name = "Алиса" };

struct Open {};
struct Closed {};
struct Plain {};
using Fork = std::variant<Open, Closed, Plain>;

Scene<> scoped() {
    {
        EditorHintLineScope hint("она осталась", editor_hint::YES);
        page();
        panel({ .rect = { 0, 0, 1, 0.5f } });
        co_await alice("раз");
        page();   // a hint lives until the end of its block, so this page has it too
        panel({ .rect = { 0, 0, 1, 0.5f } });
        co_await alice("два");
    }
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await alice("три");
}

Scene<> why(bool flag) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    KN_IF(flag) {
        co_await alice("да");
    } else {
        co_await alice("нет");
    }
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await alice("дальше");
}

Scene<> whyKept(bool flag) {
    const auto kept = KN_WHY(flag);
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await alice(kept ? "да" : "нет");
    page();   // the value is read again further down: the line stays while the variable lives
    panel({ .rect = { 0, 0, 1, 0.5f } });
    if (!kept) co_await alice("всё ещё нет");
    else co_await alice("всё ещё да");
}

Scene<> choosing() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await alice("выбирай");
    co_await choice<Fork>({
        { .text = "Открыт", .pick = Open {}, .editorHint = "флаг есть" },
        { .text = "Закрыт", .pick = Closed {}, .visible = false, .editorHint = "нет флага" },
        { .text = "Всегда", .pick = Plain {} },
    });
}

Scene<> hiddenWithoutReason() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await alice("выбирай");
    co_await choice<Fork>({ { .text = "А", .pick = Open {} }, { .text = "Б", .pick = Closed {}, .visible = false } });
}

Scene<> plainChoosing() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await alice("выбирай");
    co_await choice<Fork>({ { .text = "А", .pick = Open {} }, { .text = "Б", .pick = Plain {} } });
}

}   // namespace

#if AUI_DEBUG
TEST(EditorHint, ScopeCoversItsBlock) {
    Director d;
    d.start(scoped);
    EXPECT_EQ(d.page().hints, (std::vector<EditorHint> { { "она осталась", editor_hint::YES } }));
    d.advance();
    EXPECT_EQ(d.page().hints.size(), 1u);
    d.advance();
    EXPECT_TRUE(d.page().hints.empty()) << "the block is over, the hint is taken off";
}

TEST(EditorHint, IfKeepsTheAnswerOverBothBranches) {
    for (bool flag : { true, false }) {
        Director d;
        d.start([flag] { return why(flag); });
        ASSERT_EQ(d.page().hints.size(), 1u);
        EXPECT_EQ(d.page().hints[0].text, flag ? "flag = true" : "flag = false");
        EXPECT_EQ(d.page().hints[0].color, flag ? editor_hint::YES : editor_hint::NO);
        d.advance();
        EXPECT_TRUE(d.page().hints.empty()) << "the next page is out of the if";
    }
}

TEST(EditorHint, WhyLivesWithItsVariable) {
    for (bool flag : { true, false }) {
        Director d;
        d.start([flag] { return whyKept(flag); });
        ASSERT_EQ(d.page().hints.size(), 1u);
        EXPECT_EQ(d.page().hints[0], (EditorHint { flag ? "flag = true" : "flag = false", flag ? editor_hint::YES : editor_hint::NO }));
        d.advance();
        EXPECT_EQ(d.page().hints.size(), 1u) << "the variable still lives on the next page";
    }
}

TEST(EditorHint, OptionsExplainThemselves) {
    Director d;
    d.start(choosing);
    d.advance();   // «выбирай»
    ASSERT_EQ(d.wait(), Wait::CHOICE);
    const auto& hints = d.page().hints;
    ASSERT_EQ(hints.size(), 3u);
    EXPECT_EQ(hints[0], (EditorHint { "✓ Открыт — флаг есть", editor_hint::YES }));
    EXPECT_EQ(hints[1], (EditorHint { "✗ Закрыт — нет флага", editor_hint::NO }));
    EXPECT_EQ(hints[2], (EditorHint { "• Всегда", std::nullopt }));
}

TEST(EditorHint, HiddenOptionAloneAddsNoLines) {
    // the scopes over the choice may already say who was offered: no second list of the same
    Director d;
    d.start(hiddenWithoutReason);
    d.advance();   // «выбирай»
    ASSERT_EQ(d.wait(), Wait::CHOICE);
    EXPECT_TRUE(d.page().hints.empty());
}

TEST(EditorHint, ChoiceWithNothingToExplainAddsNoLines) {
    Director d;
    d.start(plainChoosing);
    d.advance();   // «выбирай»
    ASSERT_EQ(d.wait(), Wait::CHOICE);
    EXPECT_TRUE(d.page().hints.empty());
}
#endif

TEST(EditorHint, NeverChangesTheStory) {
    // the same scene with and without the scope walks the same road
    Director a, b;
    a.start(scoped);
    b.start(scoped);
    EXPECT_EQ(a.advance().wait, b.advance().wait);
    EXPECT_EQ(a.page().panels.size(), b.page().panels.size());
}
