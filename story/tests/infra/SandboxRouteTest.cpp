// The dump (tools/review/dump.sh) plays chapter 2, chapter 3 and interlude II as separate sandboxes. A later sandbox
// used to start from a default result (`story::meeting::list::Result {}` = DareKuni, `story::meeting::chats::Result {}` = AdviceFuckOff), so on the Varya route
// the reader saw «куда он её целовал» (reader review full-w2-B #12). Now it asks the earlier route's choices first, in
// the same menus (story/src/story/01_meeting/03_list/Scenes.h, sandboxCh2Route / sandboxCh3Route): these tests hold that.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Entry.h>

namespace {

kn::Director::Entry sandbox(const AString& name) {
    for (const auto& [n, fn] : kn::sandboxes()) {
        if (n == name) return fn;
    }
    ADD_FAILURE() << "no sandbox " << name;
    return [] { return kn::Scene<>([]() -> kn::Scene<> { co_return; }()); };
}

/// Everything the reader sees on one walk of a sandbox: the menus take `route` in order, then always the first option.
/// The first menu's options are returned too, to check that the route question is the one the earlier chapter asked.
struct Walk {
    AString text;
    std::vector<AString> firstMenu;
};

Walk walkOf(const AString& name, std::vector<size_t> route) {
    kn::Director d;
    Walk w;
    size_t menu = 0;
    auto r = d.start(sandbox(name));
    for (int guard = 0; guard < 5000; ++guard) {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) w.text += b.text + "\n";
        }
        if (r.wait == kn::Wait::CLICK) {
            r = d.advance();
        } else if (r.wait == kn::Wait::CHOICE) {
            if (menu == 0) {
                for (const auto& o : d.options()) w.firstMenu.push_back(o);
            }
            const size_t pick = menu < route.size() ? route[menu] : 0;
            ++menu;
            r = d.choose(std::min(pick, d.options().size() - 1));
        } else {
            return w;
        }
    }
    ADD_FAILURE() << name << ": the walk never ended";
    return w;
}

}   // namespace

/// ch3:<dare>: the kiss on the top of her head is remembered only on the route where he kissed her.
TEST(SandboxRoute, Ch3TakesTheDareOfChapter2) {
    const auto varya = walkOf("ch3_flour", { 0 });
    ASSERT_FALSE(varya.firstMenu.empty());
    EXPECT_EQ(varya.firstMenu.front(), "Варю. В щёку") << "the first menu of the ch3 sandboxes is the ch2 dare menu";
    EXPECT_FALSE(varya.text.contains("целовал")) << "he kissed Varya, not Kuni";
    EXPECT_TRUE(walkOf("ch3_flour", { 1 }).text.contains("целовал")) << "the kiss to Kuni is remembered";
}

/// inv2:<advice>,<nika>: her answer to the Assistant in the mirror follows the advice of chapter 3.
TEST(SandboxRoute, Inv2TakesTheAdviceOfChapter3) {
    EXPECT_TRUE(walkOf("inv2_mirror", { 1, 0 }).text.contains("не хочу.")) << "«отвечай, как хочешь сама»";
    EXPECT_TRUE(walkOf("inv2_mirror", { 0, 0 }).text.contains("иди нахуй")) << "«шли нахуй просто»";
}
