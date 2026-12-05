// «Главы» show the chapters of the playthrough being played, in story order: a jump back in the history and another
// choice must not mix the chapters of the earlier playthrough in (an «Эпилог» above «Глава 3»).
#include <gtest/gtest.h>

#include "kn/Save.h"

using namespace kn;

namespace {

Position at(std::initializer_list<uint32_t> choices, uint64_t steps) {
    Position p { .steps = steps };
    for (auto c : choices) p.choices.push_back({ .index = c, .text = AString::number(c) });
    return p;
}

std::pair<AString, SaveSlot> chapter(AString title, Position p) { return { std::move(title), SaveSlot { .position = std::move(p) } }; }

std::vector<AString> titles(const std::vector<std::pair<AString, SaveSlot>>& saves) {
    std::vector<AString> out;
    for (const auto& s : saves) out.push_back(s.first);
    return out;
}

}   // namespace

TEST(ChapterPath, OnOnePath) {
    EXPECT_TRUE(onOnePath(at({}, 0), at({ 1, 0 }, 50)));
    EXPECT_TRUE(onOnePath(at({ 1, 0 }, 50), at({ 1 }, 20)));
    EXPECT_FALSE(onOnePath(at({ 1, 0 }, 50), at({ 1, 1 }, 60)));
    EXPECT_FALSE(onOnePath(at({ 0 }, 10), at({ 1 }, 10)));
}

TEST(ChapterPath, AnotherPlaythroughIsLeftOut) {
    // the first playthrough went to the epilogue by 1,0; the player went back to chapter 2 and chose 1,1, and its
    // chapter 3 was written after the epilogue
    const std::vector saves = {
        chapter("Глава 1. Начало", at({}, 5)),
        chapter("Глава 2. Чаты", at({ 1 }, 40)),
        chapter("Эпилог", at({ 1, 0, 2 }, 300)),
        chapter("Глава 3. Другая", at({ 1, 1 }, 90)),
    };
    EXPECT_EQ(titles(chaptersOnPath(saves, at({ 1, 1 }, 100))),
              (std::vector<AString> { "Глава 1. Начало", "Глава 2. Чаты", "Глава 3. Другая" }));
    EXPECT_EQ(titles(chaptersOnPath(saves, at({ 1, 0, 2 }, 310))),
              (std::vector<AString> { "Глава 1. Начало", "Глава 2. Чаты", "Эпилог" }));
}

TEST(ChapterPath, StoryOrderAndChaptersAhead) {
    // jumped back to chapter 2: the chapters ahead on the same path stay, sorted by where the story reaches them
    const std::vector saves = {
        chapter("Эпилог", at({ 1, 0 }, 300)),
        chapter("Глава 1. Начало", at({}, 5)),
        chapter("Глава 2. Чаты", at({ 1 }, 40)),
    };
    EXPECT_EQ(titles(chaptersOnPath(saves, at({ 1 }, 45))),
              (std::vector<AString> { "Глава 1. Начало", "Глава 2. Чаты", "Эпилог" }));
}

TEST(ChapterPath, RenumberedChapterKeepsTheLaterSave) {
    const std::vector saves = {
        chapter("Глава 9. Кризис", at({ 1 }, 40)),
        chapter("Глава 10. Кризис", at({ 1 }, 41)),
    };
    EXPECT_EQ(titles(chaptersOnPath(saves, at({ 1 }, 50))), (std::vector<AString> { "Глава 10. Кризис" }));
}

TEST(ChapterPath, SavedAtOrBeyond) {
    const std::map<unsigned, SaveSlot> slots = {
        { 1, SaveSlot { .position = at({ 1, 0 }, 200) } },
    };
    EXPECT_TRUE(savedAtOrBeyond(slots, "", at({ 1, 0 }, 150)));
    EXPECT_TRUE(savedAtOrBeyond(slots, "", at({ 1 }, 100)));
    EXPECT_FALSE(savedAtOrBeyond(slots, "", at({ 1, 0 }, 250)));    // played on past the save
    EXPECT_FALSE(savedAtOrBeyond(slots, "", at({ 1, 1 }, 150)));    // another path
    EXPECT_FALSE(savedAtOrBeyond(slots, "sandbox", at({ 1, 0 }, 150)));
}

TEST(ChapterPath, FreeSlot) {
    Persist p;
    EXPECT_EQ(p.freeSlot(), 1u);
    p.slots[1] = {};
    p.slots[3] = {};
    EXPECT_EQ(p.freeSlot(), 2u);
    for (unsigned n = 1; n <= Persist::SLOTS; ++n) p.slots[n] = {};
    EXPECT_FALSE(p.freeSlot());
}
