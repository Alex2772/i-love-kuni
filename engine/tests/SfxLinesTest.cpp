// Every line of a lettered SFX is drawn alike: a white stroke under black letters. The ink colour of the 1st line leaked
// into the stroke of the 2nd (IRenderer::setColor multiplies, and only the matrix was restored between lines), so the
// English «KNOCK KNOCK» broken in two had its 2nd «KNOCK» dark on dark, without the white rim (ch2/Spy, w24 b p. 114).
#include <gtest/gtest.h>

#include <AUI/Software/SoftwareRenderer.h>

#include "kn/layout/BubbleText.h"
#include "kn/ui/render/Draw.h"

using namespace kn;

namespace {

/// What a line was drawn with: its index and the colour in effect.
struct Stroke {
    size_t line;
    AColor color;
};

/// A set line that draws nothing, only notes the colour the renderer had when it was drawn.
class RecordedLine : public IRenderer::IPrerenderedString {
public:
    RecordedLine(IRenderer& render, std::vector<Stroke>& log, size_t line) : mRender(render), mLog(log), mLine(line) {}
    void draw() override { mLog.push_back({ .line = mLine, .color = mRender.getColor() }); }
    int getWidth() override { return 100; }
    int getHeight() override { return 30; }

private:
    IRenderer& mRender;
    std::vector<Stroke>& mLog;
    size_t mLine;
};

std::vector<Stroke> drawLines(BubbleKind kind, size_t count) {
    SoftwareRenderer render;   // no framebuffer: the lines only record, nothing is rasterized
    render.setColorForced(AColor::WHITE);   // a fully appeared balloon (GameView::drawBubble)
    std::vector<Stroke> log;
    std::vector<_<IRenderer::IPrerenderedString>> lines;
    for (size_t i = 0; i < count; ++i) lines.push_back(_new<RecordedLine>(render, log, i));
    const std::vector<float> widths(count, 100.f);
    const auto fonts = layout::BubbleFonts::load(1000.f);
    draw::bubbleText(render, kind,
                     { .lines = lines, .widths = widths, .lineHeight = 30.f, .font = fonts.of(kind), .size = { 120.f, 70.f } });
    return log;
}

bool isWhite(const AColor& c) { return c.r > 0.99f && c.g > 0.99f && c.b > 0.99f; }

}   // namespace

TEST(SfxLines, EveryLineGetsTheSameWhiteStrokeAndInk) {
    for (size_t count : { 1u, 2u, 3u }) {
        const auto log = drawLines(BubbleKind::SFX, count);
        ASSERT_EQ(log.size(), count * 5) << count << " lines: 4 stroke passes and the ink each";
        for (size_t i = 0; i < log.size(); ++i) {
            const auto& [line, color] = log[i];
            EXPECT_EQ(line, i / 5);
            if (i % 5 < 4) {
                EXPECT_TRUE(isWhite(color)) << "line " << line + 1 << " of " << count << ": its stroke is not white";
            } else {
                EXPECT_EQ(color, draw::INK) << "line " << line + 1 << " of " << count << ": its letters are not ink";
            }
        }
    }
}

TEST(SfxLines, NarrationLinesAreAllInk) {
    for (const auto& [line, color] : drawLines(BubbleKind::NARRATION, 3)) {
        EXPECT_EQ(color, draw::INK) << "line " << line + 1;
    }
}
