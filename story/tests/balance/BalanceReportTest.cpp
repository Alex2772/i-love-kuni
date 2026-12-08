// out/game_balance.html is assembled from a fragment per test: the suite runs in several processes and a filtered run
// has only some tests, so a page written from one process's memory lost the others' sections (the owner saw only XXX).
// Here two «processes» each leave a fragment, and the page must have both, in declaration order, whoever wrote last.
#include "balance/BalanceReport.h"

#include <gtest/gtest.h>

using namespace balance::report;

namespace {

/// A fresh fragment folder in the build's temp dir.
APath freshDir() {
    auto dir = APath::nextRandomTemporary();
    dir.makeDirs();
    return dir;
}

}   // namespace

TEST(BalanceReport, SectionsOfDifferentProcessesAllReachThePage) {
    const auto dir = freshDir();
    const page::Page page { .dir = dir, .suite = "GameBalance", .tests = { "First", "Second", "NeverRan" } };

    // the second test ran in one process, the first one later in another: neither knows of the other's section
    page::writeFragment(dir, "Second", "<section>second section</section>");
    page::writeFragment(dir, "First", "<section>first section</section>");
    page::writeFragment(dir, "Deleted", "<section>a test that is gone</section>");
    const auto html = page::assemble(page);

    const auto first = html.find("first section");
    const auto second = html.find("second section");
    ASSERT_NE(first, AString::NPOS);
    ASSERT_NE(second, AString::NPOS);
    EXPECT_LT(first, second) << "sections go in declaration order, not in the order they ran";
    EXPECT_TRUE(html.contains("TEST(GameBalance, NeverRan)") && html.contains("ещё не запускался"));
    EXPECT_FALSE(html.contains("a test that is gone"));
    EXPECT_FALSE((dir / "Deleted.html").isRegularFileExists()) << "the fragment of a deleted test is removed";
    dir.removeFileRecursive();
}
