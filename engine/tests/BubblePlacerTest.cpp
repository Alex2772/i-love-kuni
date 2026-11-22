// Manga reading order of auto-placed text boxes: top to bottom, right to left, in script order.
#include <gtest/gtest.h>

#include <random>

#include "kn/layout/BubblePlacer.h"

using namespace kn;
using namespace kn::layout;

namespace {

/// Places the requests one by one, like the game does when the lines appear.
/// A bubble that is on screen never moves: every step keeps the positions of the earlier ones.
std::vector<Placed> run(const PanelSpace& panel, const std::vector<Request>& requests) {
    std::vector<Placed> placed;
    for (const auto& r : requests) {
        auto before = placed;
        append(panel, placed, r);
        EXPECT_EQ(placed.size(), before.size() + 1);
        for (size_t i = 0; i < before.size() && i < placed.size(); ++i) {
            EXPECT_EQ(placed[i].box.pos, before[i].box.pos) << "bubble #" << i << " moved when a new line appeared";
        }
    }
    return placed;
}

std::string describe(const std::vector<Placed>& placed) {
    std::string s;
    for (size_t i = 0; i < placed.size(); ++i) {
        const auto& b = placed[i].box;
        s += "#" + std::to_string(i) + " at (" + std::to_string(int(b.pos.x)) + ", " + std::to_string(int(b.pos.y)) +
             ") size " + std::to_string(int(b.size.x)) + "x" + std::to_string(int(b.size.y)) + "\n";
    }
    return s;
}

/// Every line (but SFX) is read after every line before it.
::testing::AssertionResult readsInOrder(const std::vector<Placed>& placed) {
    for (size_t i = 0; i < placed.size(); ++i) {
        for (size_t j = i + 1; j < placed.size(); ++j) {
            if (placed[i].kind == BubbleKind::SFX || placed[j].kind == BubbleKind::SFX) continue;
            if (!readsAfter(placed[i].box, placed[j].box)) {
                return ::testing::AssertionFailure() << "#" << j << " is read before #" << i << "\n" << describe(placed);
            }
        }
    }
    return ::testing::AssertionSuccess();
}

::testing::AssertionResult noOverlaps(const std::vector<Placed>& placed) {
    for (size_t i = 0; i < placed.size(); ++i) {
        for (size_t j = i + 1; j < placed.size(); ++j) {
            if (overlap(placed[i].box, placed[j].box) > 0) {
                return ::testing::AssertionFailure() << "#" << i << " overlaps #" << j << "\n" << describe(placed);
            }
        }
    }
    return ::testing::AssertionSuccess();
}

}   // namespace

TEST(ReadingOrder, BelowIsLater) {
    EXPECT_TRUE(readsAfter({ { 0, 0 }, { 100, 40 } }, { { 0, 60 }, { 100, 40 } }));
    EXPECT_FALSE(readsAfter({ { 0, 60 }, { 100, 40 } }, { { 0, 0 }, { 100, 40 } }));
    // lower, even if to the right: a new row
    EXPECT_TRUE(readsAfter({ { 0, 0 }, { 100, 40 } }, { { 200, 60 }, { 100, 40 } }));
}

TEST(ReadingOrder, InARowLeftIsLater) {
    Box right { { 200, 0 }, { 100, 40 } }, left { { 0, 10 }, { 100, 40 } };
    EXPECT_TRUE(readsAfter(right, left));
    EXPECT_FALSE(readsAfter(left, right));
}

// Screenshot 2026-11-07 09-14-26: «Что смешного?» top-left, the answer top-right and a bit lower. A reader of manga
// reads the right one first, so this pair is out of order, however much lower the right one hangs.
TEST(ReadingOrder, SideBySideIsOneRowEvenIfLower) {
    Box first { { 90, 45 }, { 335, 95 } }, answer { { 1270, 75 }, { 465, 165 } };
    EXPECT_FALSE(readsAfter(first, answer)) << "the answer is to the right: it would be read first";
    EXPECT_TRUE(readsAfter(answer, first));
}

// The same panel: the first line is on screen top-left (where the placer put it), her answer comes next. It must go
// below or to the left, never beside it on the right, wherever her head pulls it.
TEST(BubblePlacer, AnswerDoesNotGoRightOfTheQuestion) {
    const glm::vec2 head { 1150, 330 };
    PanelSpace panel { .size = { 1700, 640 }, .margin = 20, .avoid = { { head - 90.f, { 180, 180 } } } };
    std::vector<Placed> placed { { { { 90, 45 }, { 335, 95 } }, BubbleKind::SPEECH } };
    append(panel, placed, { .size = { 465, 165 }, .head = head });
    EXPECT_TRUE(readsInOrder(placed));
    const auto& q = placed[0].box;
    const auto& a = placed[1].box;
    EXPECT_FALSE(a.center().x > q.center().x && std::abs(a.top() - q.top()) < glm::min(a.size.y, q.size.y) * LEVEL)
        << "the answer is beside the question, to the right of it\n" << describe(placed);
}

// The panel from the bug report: a face on the right half, three lines of dialogue (the cat's «Мрр.» in between).
// They were stacked bottom-to-top: «Чё. Не нравится?» at the bottom, «Критик хуев.» at the top.
TEST(BubblePlacer, DialogueNextToAFace) {
    PanelSpace panel { .size = { 380, 300 }, .margin = 11, .avoid = { { { 170, 10 }, { 200, 260 } } } };
    glm::vec2 head { 270, 120 }, cat { 30, 290 };
    auto placed = run(panel, {
        { .size = { 180, 50 }, .kind = BubbleKind::SPEECH, .head = head },   // Чё. Не нравится?
        { .size = { 70, 50 }, .kind = BubbleKind::SPEECH, .head = cat },     // Мрр.
        { .size = { 190, 50 }, .kind = BubbleKind::SPEECH, .head = head },   // Критик хуев.
    });
    EXPECT_TRUE(readsInOrder(placed));
    EXPECT_TRUE(noOverlaps(placed));
}

TEST(BubblePlacer, FirstLineStartsTopRight) {
    PanelSpace panel { .size = { 600, 400 }, .margin = 12 };
    auto placed = run(panel, { { .size = { 200, 50 }, .kind = BubbleKind::NARRATION } });
    EXPECT_LT(placed[0].box.pos.y, 50);
    EXPECT_GT(placed[0].box.center().x, 300);
}

TEST(BubblePlacer, MixedKinds) {
    PanelSpace panel { .size = { 500, 700 }, .margin = 15, .avoid = { { { 100, 200 }, { 250, 300 } } } };
    auto placed = run(panel, {
        { .size = { 300, 60 }, .kind = BubbleKind::NARRATION },
        { .size = { 160, 70 }, .kind = BubbleKind::THOUGHT, .head = glm::vec2 { 220, 260 } },
        { .size = { 140, 60 }, .kind = BubbleKind::SPEECH, .head = glm::vec2 { 420, 600 } },
        { .size = { 200, 50 }, .kind = BubbleKind::SHOUT, .head = glm::vec2 { 220, 260 } },
    });
    EXPECT_TRUE(readsInOrder(placed));
    EXPECT_TRUE(noOverlaps(placed));
}

TEST(BubblePlacer, SfxDoesNotTakePartInTheOrder) {
    PanelSpace panel { .size = { 500, 400 }, .margin = 12 };
    auto placed = run(panel, {
        { .size = { 200, 50 }, .kind = BubbleKind::NARRATION },
        { .size = { 300, 120 }, .kind = BubbleKind::SFX },
        { .size = { 200, 50 }, .kind = BubbleKind::SPEECH },
    });
    EXPECT_TRUE(readsInOrder(placed));
    EXPECT_TRUE(readsAfter(placed[0].box, placed[2].box));
}

TEST(BubblePlacer, ExplicitPlacementWins) {
    PanelSpace panel { .size = { 400, 400 }, .margin = 10 };
    auto pos = place(panel, {}, { .size = { 100, 40 }, .at = glm::vec2 { 100, 300 } });
    EXPECT_EQ(pos, glm::vec2(50, 280));
}

// The earlier lines took the bottom and no room is left in reading order: the new line is placed anyway, the old
// ones stay where they are. The order error is reported by the story test, not hidden by moving bubbles.
TEST(BubblePlacer, DeadEndNeverMovesTheEarlierLines) {
    PanelSpace panel { .size = { 400, 600 }, .margin = 10 };
    std::vector<Placed> placed { { { { 10, 480 }, { 380, 100 } }, BubbleKind::SPEECH } };
    append(panel, placed, { .size = { 395, 100 } });   // too wide to go left of it, no room below
    ASSERT_EQ(placed.size(), 2u);
    EXPECT_EQ(placed[0].box.pos, glm::vec2(10, 480));
    EXPECT_FALSE(readsInOrder(placed));
}

// Placed bubbles are already on screen: a new line goes after them, wherever they are.
TEST(BubblePlacer, ContinuesAfterPlaced) {
    PanelSpace panel { .size = { 400, 600 }, .margin = 10 };
    std::vector<Placed> placed { { { { 150, 200 }, { 200, 50 } }, BubbleKind::SPEECH } };
    Box next { place(panel, placed, { .size = { 150, 50 } }), { 150, 50 } };
    EXPECT_TRUE(readsAfter(placed[0].box, next));
}

// Any panel shape, any art hints, any speakers: as long as the lines fit, they read in script order.
TEST(BubblePlacer, RandomPanelsKeepReadingOrder) {
    std::mt19937 rng(2772);
    auto uni = [&](float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); };
    const BubbleKind kinds[] = { BubbleKind::SPEECH, BubbleKind::THOUGHT, BubbleKind::WHISPER, BubbleKind::SHOUT,
                                 BubbleKind::NARRATION };
    int failed = 0;
    std::string first;
    for (int c = 0; c < 600; ++c) {
        PanelSpace panel { .size = { uni(200, 1100), uni(150, 1100) } };
        panel.margin = glm::min(panel.size.x, panel.size.y) * 0.03f;
        for (int i = int(uni(0, 4)); i > 0; --i) {
            glm::vec2 s { uni(0.1f, 0.6f) * panel.size.x, uni(0.1f, 0.7f) * panel.size.y };
            panel.avoid.push_back({ { uni(0, panel.size.x - s.x), uni(0, panel.size.y - s.y) }, s });
        }
        int n = int(uni(2, 5));
        std::vector<Request> requests;
        for (int i = 0; i < n; ++i) {
            Request r { .size = { uni(0.15f, 0.55f) * panel.size.x, panel.size.y / float(n + 2) * uni(0.4f, 1.f) },
                        .kind = kinds[int(uni(0, 5)) % 5] };
            if (r.kind != BubbleKind::NARRATION && uni(0, 1) < 0.7f) {
                r.head = glm::vec2 { uni(0, panel.size.x), uni(0, panel.size.y) };
            }
            requests.push_back(r);
        }
        auto placed = run(panel, requests);
        if (auto ok = readsInOrder(placed); !ok) {
            if (failed++ == 0) {
                first = "case " + std::to_string(c) + ", panel " + std::to_string(int(panel.size.x)) + "x" +
                        std::to_string(int(panel.size.y)) + ": " + ok.message();
            }
        }
    }
    EXPECT_EQ(failed, 0) << first;
}

// The user's example (docs/STORY_API.md «Пузыри»): the first line is right, the second left, the third right but
// lower than the first. A manga reader goes 1>3>2, so such a layout is not a reading order.
TEST(ReadingOrder, RightLeftThenLowerRightIsNotScriptOrder) {
    std::vector<Box> boxes { { { 600, 10 }, { 200, 100 } }, { { 100, 200 }, { 200, 100 } }, { { 600, 210 }, { 200, 100 } } };
    EXPECT_FALSE(readsInScriptOrder(boxes));
    auto order = readingOrder(boxes);
    ASSERT_EQ(order.size(), 3u);
    EXPECT_EQ(order[0], 0u);
    EXPECT_EQ(order[1], 2u);   // the right one of the lower row first
    EXPECT_EQ(order[2], 1u);
}

// A manual place (Spot) is a wish: the order stays a rule.
TEST(BubblePlacer, SpotNeverBreaksTheOrder) {
    PanelSpace panel { .size = { 900, 500 }, .margin = 27 };
    const Spot spots[] = { Spot::AUTO, Spot::BOTTOM_LEFT, Spot::TOP_RIGHT, Spot::CENTER, Spot::BOTTOM, Spot::LEFT };
    for (Spot first : spots) {
        for (Spot second : spots) {
            std::vector<Request> requests {
                { .size = { 220, 110 }, .kind = BubbleKind::SPEECH, .spot = first },
                { .size = { 220, 110 }, .kind = BubbleKind::SPEECH, .spot = second },
                { .size = { 220, 110 }, .kind = BubbleKind::SPEECH },
            };
            EXPECT_TRUE(inReadingOrder(run(panel, requests))) << int(first) << " " << int(second);
        }
    }
}

TEST(BubblePlacer, SpotPutsTheBubbleThere) {
    PanelSpace panel { .size = { 900, 500 }, .margin = 27 };
    auto placed = run(panel, { { .size = { 200, 100 }, .kind = BubbleKind::SPEECH, .spot = Spot::BOTTOM_LEFT } });
    EXPECT_LT(placed[0].box.center().x, 300.f);
    EXPECT_GT(placed[0].box.center().y, 330.f);
}

// The same lines place the same way: no hidden state, no dependence on how the player got here.
TEST(BubblePlacer, PlacementIsDeterministic) {
    PanelSpace panel { .size = { 910, 475 }, .margin = 27, .avoid = { { { 300, 50 }, { 150, 150 } } } };
    std::vector<Request> requests;
    for (int i = 0; i < 6; ++i) {
        requests.push_back({ .size = { 200.f + 10 * i, 90.f + 7 * i }, .kind = i % 3 == 2 ? BubbleKind::NARRATION : BubbleKind::SPEECH });
    }
    auto a = run(panel, requests);
    auto b = run(panel, requests);
    ASSERT_EQ(a.size(), b.size());
    for (size_t i = 0; i < a.size(); ++i) {
        EXPECT_EQ(a[i].box.pos, b[i].box.pos);
    }
}
