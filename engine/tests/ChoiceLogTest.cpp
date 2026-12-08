#include <gtest/gtest.h>

#include <kn/ChoiceLog.h>

#include <thread>

using namespace kn;

namespace {
ChoiceLog numbers(size_t n) {
    ChoiceLog log;
    for (size_t i = 0; i < n; ++i) log.push_back({ .index = uint32_t(i), .text = AString::number(int(i)) });
    return log;
}
}   // namespace

TEST(ChoiceLog, CopiesKeepTheirOwnPrefix) {
    auto log = numbers(3);
    const auto snapshot = log;   // a page start
    log.push_back({ .index = 7, .text = "later" });
    ASSERT_EQ(snapshot.size(), 3u);
    ASSERT_EQ(log.size(), 4u);
    EXPECT_EQ(snapshot, numbers(3));
    EXPECT_EQ(log.back().text, "later");
}

TEST(ChoiceLog, AnAppendBehindAnotherCopyDoesNotOverwriteIt) {
    const auto base = numbers(5);
    auto left = base;
    auto right = base;
    left.push_back({ .index = 0, .text = "left" });
    right.push_back({ .index = 1, .text = "right" });   // the slot is the left one's: right copies its prefix
    EXPECT_EQ(left.back().text, "left");
    EXPECT_EQ(right.back().text, "right");
    EXPECT_EQ(std::vector<ChoiceRecord>(left.begin(), left.begin() + 5), std::vector<ChoiceRecord>(right.begin(), right.begin() + 5));
}

TEST(ChoiceLog, ResizeAndClear) {
    auto log = numbers(40);
    const auto whole = log;
    log.resize(10);
    log.push_back({ .index = 1, .text = "new" });
    EXPECT_EQ(log.size(), 11u);
    EXPECT_EQ(log[10].text, "new");
    EXPECT_EQ(whole[10].text, "10") << "a shrunk copy appends into a buffer of its own";
    log.clear();
    EXPECT_TRUE(log.empty());
    EXPECT_EQ(whole.size(), 40u);
}

TEST(ChoiceLog, ComparesWithAVector) {
    const std::vector<ChoiceRecord> v { { .index = 0, .text = "0" }, { .index = 1, .text = "1" } };
    EXPECT_EQ(numbers(2), v);
    EXPECT_EQ(std::vector<ChoiceRecord>(numbers(2)), v);
    EXPECT_EQ(ChoiceLog(v), numbers(2));
}

TEST(ChoiceLog, CopiesOnThreadsAppendSafely) {
    // kn::explore hands prefixes to threads, each appends its options to its copy
    const auto base = numbers(100);
    std::vector<std::jthread> threads;
    std::vector<ChoiceLog> out(8);
    for (size_t t = 0; t < out.size(); ++t) {
        threads.emplace_back([&, t] {
            auto mine = base;
            for (size_t i = 0; i < 1'000; ++i) mine.push_back({ .index = uint32_t(t), .text = AString::number(int(i)) });
            out[t] = std::move(mine);
        });
    }
    threads.clear();   // joined
    for (size_t t = 0; t < out.size(); ++t) {
        ASSERT_EQ(out[t].size(), 1'100u);
        EXPECT_EQ(out[t][99].text, "99");
        for (size_t i = 100; i < out[t].size(); ++i) ASSERT_EQ(out[t][i].index, t);
    }
}
