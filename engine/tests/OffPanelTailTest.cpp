// A voice from off the frame has its tail end on the panel border (kn::layout::offPanelTail). On a slanted panel that
// border is the drawn side of the quad, not the rectangle around it: aimed at the rectangle, the tail (and the circles
// of a thought) ran across the gutter into the next panel (prologue/Night «Так.», reader review rr3 p3).
#include <gtest/gtest.h>

#include "kn/layout/PageLayout.h"
#include "kn/layout/BubbleText.h"

using namespace kn;
using namespace kn::layout;

TEST(OffPanelTail, EndsOnTheDrawnSideOfASlantedPanel) {
    const glm::vec2 size { 500, 320 };
    // the left bottom corner is raised: the side goes from (0, 0.893) to (1, 1), as prologue/Night's hands panel
    const Quad quad { .tl = { 0.0147f, 0.0781f }, .tr = { 1, 0 }, .br = { 1, 1 }, .bl = { 0, 0.893f } };
    const Box box { { 200, 200 }, { 100, 60 } };
    const glm::vec2 tip = offPanelTail(box, size, Point { 0.5f, 1.05f }, quad);
    const float fraction = tip.x / size.x;
    EXPECT_NEAR(tip.y, glm::mix(0.893f, 1.f, fraction) * size.y, 0.5f) << "past the drawn side, into the gutter";
}

TEST(OffPanelTail, EndsOnTheRectangleOfAPlainPanel) {
    const glm::vec2 size { 500, 320 };
    const Box box { { 200, 200 }, { 100, 60 } };
    EXPECT_FLOAT_EQ(offPanelTail(box, size, Point { 0.5f, 1.05f }).y, size.y);
    EXPECT_FLOAT_EQ(offPanelTail(box, size, Point { -0.05f, 0.5f }).x, 0.f);
}

// The oval is drawn bigger than the text box (balloonOval): a box at the border covered the end of its tail, the voice
// from off the frame had no tail and read as the girl's (readers rr4 p10, p13, p14, p20 «Ты меня любишь?»).
TEST(OffPanelTail, ShowsPastTheOvalOfABoxAtTheBorder) {
    const glm::vec2 size { 300, 330 };
    const float tail = 15;
    for (const auto kind : { BubbleKind::SPEECH, BubbleKind::THOUGHT, BubbleKind::SHOUT, BubbleKind::WHISPER }) {
        const Box box { { 300 - 120, 20 }, { 120, 50 } };   // flush with the right side
        const auto voice = offPanelVoice(box, kind, size, Point { 1.08f, 0.35f }, tail);
        EXPECT_FLOAT_EQ(voice.tip.x, size.x) << "the tail leaves by the side it was aimed at";
        const glm::vec2 out = voice.tip - voice.box.center();
        const float oval = voice.box.size.x * 0.5f * balloonOval(kind).scale;
        EXPECT_GE(glm::length(out) - oval, tail - 0.5f) << "kind " << int(kind) << ": the tail hides in the balloon";
        EXPECT_GE(voice.box.pos.x, 0.f);
    }
}

TEST(OffPanelTail, LeavesABoxWithRoomAlone) {
    const Box box { { 100, 100 }, { 80, 40 } };
    const auto voice = offPanelVoice(box, BubbleKind::SPEECH, { 300, 330 }, Point { 1.08f, 0.35f }, 15);
    EXPECT_EQ(voice.box.pos, box.pos);
}

TEST(OffPanelTail, OfAPlacedBoxReachesPastTheBorder) {
    const glm::vec2 size { 300, 330 };
    const Box box { { 300 - 120, 20 }, { 120, 50 } };
    const auto voice = offPanelVoice(box, BubbleKind::SPEECH, size, Point { 1.08f, 0.35f }, 15, true);
    EXPECT_EQ(voice.box.pos, box.pos) << "the author's place stays";
    EXPECT_GE(glm::length(voice.tip - box.center()) - box.size.x * 0.5f * balloonOval(BubbleKind::SPEECH).scale, 14.5f);
}

// «No tail» wins over a tail point: with both set (the editor's tail drag kept noTail) a joined cloud still drew its
// trail, and a fixer had to make tailAt conditional to hide it (w13 c, ch5/Nika «слушай…»).
TEST(OffPanelTail, NoTailBeatsATailPoint) {
    Panel p { .rect = { 0, 0, 1, 1 } };
    p.bubbles.push_back({ .speaker = "hero", .text = "а", .at = Point { 0.3f, 0.3f }, .noTail = true, .tailAt = Point { 0.6f, 0.6f } });
    p.bubbles.push_back({ .speaker = "hero", .text = "б", .at = Point { 0.3f, 0.7f }, .noTail = true, .tailAt = Point { 1.05f, 0.7f } });
    EXPECT_FALSE(tailsOffPanel(p.bubbles.back()));
    const auto layout = layoutPanel(p, [](const Bubble&, float, float) { return glm::vec2(20, 10); }, [](const AString&) { return std::nullopt; });
    ASSERT_EQ(layout.bubbles.size(), 2u);
    for (const auto& b : layout.bubbles) EXPECT_FALSE(b.tail.hasValue());
}

// A face right by the balloon stopped the tail inside the oval: the line of a girl in her close-up had no tail at all
// and read as narration (w17 a p51 «Я хочу остаться горничной…», p54 «…двенадцать»). The end keeps MIN_TAIL past the
// outline, and turns to end beside the face rather than on it.
TEST(OffPanelTail, TailByAFaceStillShows) {
    const Box box { { 100, 100 }, { 100, 60 } };
    const Box face { { 205, 60 }, { 200, 200 } };   // right by the box: its oval reaches into it
    const float minTail = REF_WIDTH * MIN_TAIL;
    for (auto kind : { BubbleKind::SPEECH, BubbleKind::THOUGHT }) {
        const glm::vec2 tip = tailStop(box, kind, face.center(), { { "her", face } }, minTail);
        const auto shape = tailShape(kind, box.size * 0.5f, tip - box.center(), 32, false);
        EXPECT_GE(shape.shows(), minTail * 0.5f) << "kind " << int(kind);
    }
}

// A tail placed by hand ends where the author put it (the editor's red handle): stopped at the face edge or drawn as a
// stub a third of the way, it pointed somewhere else than the handle (author 2026-11-24 «хочу поставить хвост туда,
// куда указываю»).
TEST(OffPanelTail, TailPlacedByHandEndsOnTheHandle) {
    Panel p { .rect = { 0, 0, 1, 1 } };
    p.bubbles.push_back({ .speaker = "her", .text = "а", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.8f, 0.85f } });
    const auto layout = layoutPanel(p, [](const Bubble&, float, float) { return glm::vec2(80, 40); }, [](const AString&) { return std::nullopt; });
    ASSERT_EQ(layout.bubbles.size(), 1u);
    ASSERT_TRUE(layout.bubbles[0].tail.hasValue());
    const auto& b = layout.bubbles[0];
    const glm::vec2 panel = layout.rect.size;
    EXPECT_NEAR(b.tail->x, 0.8f * panel.x, 0.5f);
    EXPECT_NEAR(b.tail->y, 0.85f * panel.y, 0.5f);
    for (auto kind : { BubbleKind::SPEECH, BubbleKind::SHOUT, BubbleKind::THOUGHT }) {
        const glm::vec2 to = *b.tail - b.box.center();
        const auto shape = tailShape(kind, b.box.size * 0.5f, to, 20, tailByHand(p.bubbles[0]));
        const float end = shape.trail.empty() ? shape.tip : shape.trail.back().at + shape.trail.back().radius;
        EXPECT_NEAR(end, glm::length(to), 20.f) << "kind " << int(kind) << ": the tail stops short of the handle";
    }
}

// One outline, one tail: the tail of the first balloon of a join chain aimed through the second hid in it (w17 a p52
// «Я знаю / Хочу»); it leaves from the second.
TEST(OffPanelTail, JoinedChainTailLeavesFromTheBalloonItRunsInto) {
    Panel p { .rect = { 0, 0, 1, 1 } };
    p.bubbles.push_back({ .speaker = "her", .text = "а", .at = Point { 0.3f, 0.3f }, .tailAt = Point { 0.32f, 0.9f } });
    p.bubbles.push_back({ .speaker = "her", .text = "б", .at = Point { 0.3f, 0.45f }, .join = true });
    const auto layout = layoutPanel(p, [](const Bubble&, float, float) { return glm::vec2(120, 60); }, [](const AString&) { return std::nullopt; });
    ASSERT_EQ(layout.bubbles.size(), 2u);
    EXPECT_FALSE(layout.bubbles[0].tail.hasValue());
    EXPECT_TRUE(layout.bubbles[1].tail.hasValue());
}

// A thought merged into the balloon before it draws no trail at all (owner, 2026-12-19): not to the speaker's head, not
// to a place chosen by hand, not as a voice from off the frame, and it does not take the trail of the first cloud of
// its chain, which a speech balloon does take (JoinedChainTailLeavesFromTheBalloonItRunsInto). One chain, one trail:
// its first cloud's.
TEST(OffPanelTail, JoinedThoughtHasNoTrail) {
    const auto measure = [](const Bubble&, float, float) { return glm::vec2(120, 60); };
    const auto noArt = [](const AString&) { return std::nullopt; };
    const auto chain = [&](Bubble first, Bubble second) {
        Panel p { .rect = { 0, 0, 1, 1 } };
        p.layers.push_back({ .image = "her", .as = "her" });   // her head is marked: the chain's trail can go to it
        p.bubbles.push_back(std::move(first));
        p.bubbles.push_back(std::move(second));
        const auto layout = layoutPanel(p, measure, noArt);
        EXPECT_EQ(layout.bubbles.size(), 2u);
        return layout;
    };
    const Bubble cloud { .kind = BubbleKind::THOUGHT, .speaker = "her", .text = "а", .at = Point { 0.3f, 0.2f } };
    for (const auto hand : { AOptional<Point> {}, AOptional<Point> { Point { 0.8f, 0.8f } }, AOptional<Point> { Point { 1.05f, 0.7f } } }) {
        SCOPED_TRACE(hand ? (hand->x > 1.f ? "a voice from off the frame" : "a tailAt by hand") : "the speaker's head");
        const auto layout = chain(cloud, { .kind = BubbleKind::THOUGHT, .speaker = "her", .text = "б", .at = Point { 0.3f, 0.7f }, .join = true, .tailAt = hand });
        EXPECT_TRUE(layout.bubbles[0].tail.hasValue()) << "the chain's trail is its first cloud's";
        EXPECT_FALSE(layout.bubbles[1].tail.hasValue()) << "a joined thought has no trail";
    }
    // the first cloud's trail aimed through the second: a speech chain moves it there, a chain of thoughts leaves it
    {
        const auto layout = chain(
            { .kind = BubbleKind::THOUGHT, .speaker = "her", .text = "а", .at = Point { 0.3f, 0.2f }, .tailAt = Point { 0.32f, 0.9f } },
            { .kind = BubbleKind::THOUGHT, .speaker = "her", .text = "б", .at = Point { 0.3f, 0.45f }, .join = true });
        EXPECT_TRUE(layout.bubbles[0].tail.hasValue());
        EXPECT_FALSE(layout.bubbles[1].tail.hasValue());
    }
    // a `.join` on the first balloon of a panel merges nothing: the thought keeps its trail
    {
        Panel p { .rect = { 0, 0, 1, 1 } };
        p.bubbles.push_back({ .kind = BubbleKind::THOUGHT, .speaker = "her", .text = "а", .at = Point { 0.3f, 0.2f }, .join = true, .tailAt = Point { 0.8f, 0.8f } });
        EXPECT_FALSE(joinedThought(p, 0));
        const auto layout = layoutPanel(p, measure, noArt);
        ASSERT_EQ(layout.bubbles.size(), 1u);
        EXPECT_TRUE(layout.bubbles[0].tail.hasValue());
    }
}

// Two clouds of one `.join` chain: touching, one outline; apart, small beads across the gap. A core across a real gap
// was a fat trunk, one more empty cloud between them (w33 a p5 EN «No energy because I do nothing.» → «Do nothing…»).
TEST(CloudSeam, TouchingCloudsMergeAndApartOnesGetSmallBeads) {
    const float font = 20;
    const glm::vec2 half { 70, 45 }, otherHalf { 65, 50 };
    const float scale = balloonOval(BubbleKind::THOUGHT).scale;
    for (const glm::vec2 dir : { glm::vec2(0, 1), glm::normalize(glm::vec2(0.3f, 1)), glm::vec2(1, 0) }) {
        const float tips = (1.f / glm::length(dir / (half * scale))) + (1.f / glm::length(dir / (otherHalf * scale)));
        for (float gap = -2 * font; gap <= 6 * font; gap += font * 0.05f) {
            const glm::vec2 offset = dir * (tips + gap);
            const auto seam = cloudSeam(half, otherHalf, offset, font);
            SCOPED_TRACE(testing::Message() << "gap " << gap / font << " font sizes, dir " << dir.x << "," << dir.y);
            EXPECT_NEAR(seam.gap, gap, 0.01f);
            EXPECT_TRUE(seam.core || !seam.beads.empty()) << "a joined cloud with nothing between it and the chain";
            if (seam.core) {
                EXPECT_LE(gap, font * SEAM_MERGE) << "a core across a gap: a trunk that reads as an empty cloud";
                EXPECT_TRUE(seam.beads.empty());
                continue;
            }
            for (const auto& bead : seam.beads) {
                EXPECT_LE(bead.radii.x, font * SEAM_BEAD) << "a bead as big as a cloud";
                // off both clouds: a bead in the cloud is a speck in its fill
                const glm::vec2 inMine = bead.center / (half * scale), inOther = (bead.center - offset) / (otherHalf * scale);
                EXPECT_GT(glm::length(inMine), 1.f);
                EXPECT_GT(glm::length(inOther), 1.f);
            }
        }
    }
}
