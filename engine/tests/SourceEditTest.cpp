// `--edit` writes positions back into the story sources: the rewrite touches only the literal and keeps the lines.
#include <gtest/gtest.h>
#include <AUI/Common/AByteBuffer.h>
#include <AUI/IO/AFileInputStream.h>
#include <AUI/IO/AFileOutputStream.h>

#include "kn/edit/SourceEdit.h"

using namespace kn;
using namespace kn::edit;

namespace {
int lines(const AString& s) { return int(std::count(s.begin(), s.end(), '\n')); }
}   // namespace

TEST(SourceEdit, FormatsShortest) {
    EXPECT_EQ(formatCoordinate(0.f), "0");
    EXPECT_EQ(formatCoordinate(1.f), "1");
    EXPECT_EQ(formatCoordinate(0.5f), "0.5f");
    EXPECT_EQ(formatCoordinate(0.515f), "0.515f");
    EXPECT_EQ(formatCoordinate(-0.00001f), "0");
}

TEST(SourceEdit, PanelRect) {
    AString src = "a;\n    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::x, .zoom = 2.f });\nb;\n";
    auto out = rewritePanel(src, 2, { 0.25f, 0.1f, 0.5f, 0.4f });
    ASSERT_TRUE(out);
    EXPECT_EQ(*out, "a;\n    panel({ .rect = { 0.25f, 0.1f, 0.5f, 0.4f }, .bg = img::x, .zoom = 2.f });\nb;\n");
}

TEST(SourceEdit, PanelRectMultiline) {
    AString src = "panel({\n  .rect = { 0,\n 0, 1, 1 },\n  .bg = x });\n";
    auto out = rewritePanel(src, 1, { 0.5f, 0, 0.5f, 1 });
    ASSERT_TRUE(out);
    EXPECT_EQ(lines(*out), lines(src));
    EXPECT_NE(out->find(".rect = { 0.5f, 0, 0.5f, 1 "), std::string::npos);
}

TEST(SourceEdit, PanelQuad) {
    Quad q;
    q.tr = { 1, 0.2f };
    AString src = "panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::x });\n";
    auto a = rewritePanel(src, 1, { 0, 0, 1, 0.3f }, q);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "panel({ .rect = { 0, 0, 1, 0.3f }, .quad = { { 0, 0 }, { 1, 0.2f }, { 1, 1 }, { 0, 1 } }, .bg = img::x });\n");
    q.tr = { 1, 0.4f };
    auto b = rewritePanel(*a, 1, { 0, 0, 1, 0.3f }, q);
    ASSERT_TRUE(b);
    EXPECT_NE(b->find("{ 1, 0.4f }"), std::string::npos);
    auto c = rewritePanel(*b, 1, { 0, 0, 1, 0.3f }, {});   // a rectangle again: the field goes
    ASSERT_TRUE(c);
    EXPECT_EQ(*c, src);
}

TEST(SourceEdit, PanelRectNotLiteral) {
    EXPECT_FALSE(rewritePanel("panel({ .rect = r, .bg = x });\n", 1, {}));
    EXPECT_FALSE(rewritePanel("nothing here\n", 1, {}));
}

/// The `phoneBed` bug: a helper computes the rect from its argument; `--edit` wrote one page's numbers into it and
/// every caller jumped to that place. Computed values are refused (a warning), literals are rewritten.
TEST(SourceEdit, ComputedValuesAreNotHardcoded) {
    EXPECT_FALSE(rewritePanel("panel({ .rect = { r.x + w, r.y, r.w - w, r.h }, .bg = x });\n", 1, { 0.4f, 0.3f, 0.6f, 0.3f }));
    EXPECT_FALSE(rewritePanel("panel({ .rect = { 0, bell ? 0.7f : 0.3f, 1, 0.3f }, .bg = x });\n", 1, { 0, 0.3f, 1, 0.3f }));
    EXPECT_FALSE(rewriteBubble("co_await narrate(\"x\", at.c);\n", 1, { 0.3f, 0.2f }, std::nullopt));
    EXPECT_FALSE(rewriteBubble("co_await papik(Say { .text = \"x\", .at = at.a });\n", 1, { 0.3f, 0.2f }, std::nullopt));
    EXPECT_FALSE(rewriteBubble("co_await g(\"x\", pie ? Point { 0.5f, 0.1f } : Point { 0.8f, 0.4f });\n", 1, { 0.3f, 0.2f }, std::nullopt));
    // literals still are
    EXPECT_TRUE(rewritePanel("panel({ .rect = { 0, 0.3f, 1, 0.3f }, .bg = x });\n", 1, { 0, 0.3f, 1, 0.4f }));
    EXPECT_TRUE(rewriteBubble("co_await narrate(\"x\", kn::Point { 0.82f, -0.1f });\n", 1, { 0.3f, 0.2f }, std::nullopt));
    EXPECT_TRUE(rewriteBubble("co_await kuni(\"x\", Spot::TOP_RIGHT, 0.3f);\n", 1, { 0.3f, 0.2f }, std::nullopt));
}

TEST(SourceEdit, BubblePlain) {
    auto out = rewriteBubble("    co_await narrate(\"Он замирает, (да).\");\n", 1, { 0.3f, 0.2f }, std::nullopt);
    ASSERT_TRUE(out);
    EXPECT_EQ(*out, "    co_await narrate(\"Он замирает, (да).\", Point { 0.3f, 0.2f });\n");
}

TEST(SourceEdit, BubbleReplacesSpotAndPoint) {
    auto a = rewriteBubble("co_await papik.think(\"x\", Spot::TOP_RIGHT);\n", 1, { 0.5f, 0.5f }, 0.3f);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "co_await papik.think(\"x\", Point { 0.5f, 0.5f }, 0.3f);\n");
    auto b = rewriteBubble("co_await narrate(\"x\", Point { 0.82f, 0.14f });   // note\n", 1, { 0.8f, 0.1f }, std::nullopt);
    ASSERT_TRUE(b);
    EXPECT_EQ(*b, "co_await narrate(\"x\", Point { 0.8f, 0.1f });   // note\n");
}

TEST(SourceEdit, BubbleSay) {
    auto a = rewriteBubble("co_await kuni(Say { .text = \"a, b\", .spot = Spot::TOP, .join = true });\n", 1, { 0.1f, 0.2f }, 0.4f);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "co_await kuni(Say { .text = \"a, b\", .at = Point { 0.1f, 0.2f }, .join = true, .width = 0.4f });\n");
    auto b = rewriteBubble("co_await kuni(Say { .text = \"a\", .at = Point { 0.53f, 0.515f }, .join = true });\n", 1, { 0.6f, 0.5f }, std::nullopt);
    ASSERT_TRUE(b);
    EXPECT_EQ(*b, "co_await kuni(Say { .text = \"a\", .at = Point { 0.6f, 0.5f }, .join = true });\n");
}

TEST(SourceEdit, BubbleKeepsLineCount) {
    AString src = "co_await kuni(\n    \"long\"\n    \" text\",\n    Spot::TOP);\nnext;\n";
    auto out = rewriteBubble(src, 1, { 0.5f, 0.5f }, std::nullopt);
    ASSERT_TRUE(out);
    EXPECT_EQ(lines(*out), lines(src));
    EXPECT_NE(out->find("Point { 0.5f, 0.5f }"), std::string::npos);
    EXPECT_NE(out->find("next;"), std::string::npos);
}

TEST(SourceEdit, Idempotent) {
    auto a = rewriteBubble("co_await narrate(\"x\");\n", 1, { 0.3f, 0.2f }, 0.25f);
    ASSERT_TRUE(a);
    auto b = rewriteBubble(*a, 1, { 0.3f, 0.2f }, 0.25f);
    ASSERT_TRUE(b);
    EXPECT_EQ(*a, *b);
}

TEST(SourceEdit, BubbleKind) {
    BubbleEdit e { .at = { 0.5f, 0.5f }, .kind = BubbleKind::SHOUT };
    auto a = rewriteBubble("co_await papik.think(\"x\", Spot::TOP);\n", 1, e);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "co_await papik.shout(\"x\", Point { 0.5f, 0.5f });\n");
    e.kind = BubbleKind::SPEECH;
    auto b = rewriteBubble(*a, 1, e);
    ASSERT_TRUE(b);
    EXPECT_EQ(*b, "co_await papik(\"x\", Point { 0.5f, 0.5f });\n");
    e.kind = BubbleKind::SFX;   // not a character kind: the call stays
    auto c = rewriteBubble(*b, 1, e);
    ASSERT_TRUE(c);
    EXPECT_EQ(*c, *b);
    BubbleEdit n { .at = { 0.1f, 0.2f }, .kind = BubbleKind::SFX };
    auto d = rewriteBubble("co_await narrate(\"x\");\n", 1, n);
    ASSERT_TRUE(d);
    EXPECT_EQ(*d, "co_await sfx(\"x\", Point { 0.1f, 0.2f });\n");
}

TEST(SourceEdit, BubbleTarget) {
    BubbleEdit e { .at = { 0.5f, 0.5f }, .kind = BubbleKind::THOUGHT, .target = "kuni" };
    auto a = rewriteBubble("co_await papik.think(\"x, y\");\n", 1, e);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "co_await papik(Say { .text = \"x, y\", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.5f }, .target = \"kuni\" });\n");
    e.target = "";   // back to the speaker
    e.noTail = true;
    auto b = rewriteBubble(*a, 1, e);
    ASSERT_TRUE(b);
    EXPECT_NE(b->find(".noTail = true"), std::string::npos);
    EXPECT_EQ(b->find(".target"), std::string::npos);
    e.noTail = false;
    auto c = rewriteBubble(*b, 1, e);
    ASSERT_TRUE(c);
    EXPECT_EQ(c->find(".noTail"), std::string::npos);
    EXPECT_NE(c->find(".kind = BubbleKind::THOUGHT"), std::string::npos);
}

TEST(SourceEdit, ScreenArea) {
    AString src = "    screen(screens::terminal({ \"a; b\", \"\" }));   // note\nnext;\n";
    auto a = rewriteScreenArea(src, 1, { 0.1f, 0.2f, 0.3f, 0.4f });
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "    screen(screens::terminal({ \"a; b\", \"\" })); screenArea({ 0.1f, 0.2f, 0.3f, 0.4f });   // note\nnext;\n");
    auto b = rewriteScreenArea(*a, 1, { 0.5f, 0.2f, 0.3f, 0.4f });
    ASSERT_TRUE(b);
    EXPECT_EQ(*b, "    screen(screens::terminal({ \"a; b\", \"\" })); screenArea({ 0.5f, 0.2f, 0.3f, 0.4f });   // note\nnext;\n");
    EXPECT_FALSE(rewriteScreenArea("foo();\n", 1, {}));
}

TEST(SourceEdit, ScreenCornersReplaceTheArea) {
    // a dragged corner turns the rectangle into four corners: screenArea() gives way to screenCorners()
    const AString src = "    screen(sc::chat({})); screenArea({ 0.1f, 0.2f, 0.3f, 0.4f });   // note\nnext;\n";
    const Quad q { { 0.1f, 0.2f }, { 0.4f, 0.25f }, { 0.4f, 0.6f }, { 0.1f, 0.6f } };
    auto a = rewriteScreenCorners(src, 1, q);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "    screen(sc::chat({})); screenCorners(Quad { { 0.1f, 0.2f }, { 0.4f, 0.25f }, { 0.4f, 0.6f }, { 0.1f, 0.6f } });   // note\nnext;\n");
    // the next drag rewrites the corners in place
    auto b = rewriteScreenCorners(*a, 1, Quad { { 0.2f, 0.2f }, { 0.4f, 0.25f }, { 0.4f, 0.6f }, { 0.1f, 0.6f } });
    ASSERT_TRUE(b);
    EXPECT_EQ(*b, "    screen(sc::chat({})); screenCorners(Quad { { 0.2f, 0.2f }, { 0.4f, 0.25f }, { 0.4f, 0.6f }, { 0.1f, 0.6f } });   // note\nnext;\n");
    // no screen() there: nothing
    EXPECT_FALSE(rewriteScreenCorners("foo();\n", 1, q));
}

TEST(SourceEdit, DeleteCommentsOut) {
    auto a = rewriteDelete("a;\n    co_await kuni(\"x, (y)\");   // c\nb;\n", 2);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "a;\n    // co_await kuni(\"x, (y)\");   // c\nb;\n");
    // a call over several lines: every line is commented
    auto b = rewriteDelete("    co_await kuni(Say { .text = \"x\",\n        .join = true });\nnext;\n", 1);
    ASSERT_TRUE(b);
    EXPECT_EQ(*b, "    // co_await kuni(Say { .text = \"x\",\n        // .join = true });\nnext;\n");
    auto c = rewriteDelete("    sound(\"door\");\n", 1);
    ASSERT_TRUE(c);
    EXPECT_EQ(*c, "    // sound(\"door\");\n");
    // code after the statement stays alive
    auto d = rewriteDelete("    sound(\"a\"); next();\n", 1);
    ASSERT_TRUE(d);
    EXPECT_EQ(*d, "    /* sound(\"a\"); */ next();\n");
}

TEST(SourceEdit, DeleteRefusesWhatIsNotAStatement) {
    EXPECT_FALSE(rewriteDelete("auto x = co_await kuni(\"a\");\n", 1));
    EXPECT_FALSE(rewriteDelete("if (x) sound(\"a\");\n", 1));
    EXPECT_FALSE(rewriteDelete("nothing\n", 1));
}

TEST(SourceEdit, BubbleTailPoint) {
    // a plain call turns into the Say form: the tail point has no argument of its own
    BubbleEdit e { .at = { 0.5f, 0.4f }, .tailAt = Point { 0.2f, 0.9f } };
    auto a = rewriteBubble("co_await kuni(\"x\");\n", 1, e);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "co_await kuni(Say { .text = \"x\", .at = Point { 0.5f, 0.4f }, .tailAt = Point { 0.2f, 0.9f } });\n");
    // moved again: the literal is replaced, not added
    e.tailAt = Point { 0.3f, 0.8f };
    auto b = rewriteBubble(*a, 1, e);
    ASSERT_TRUE(b);
    EXPECT_EQ(*b, "co_await kuni(Say { .text = \"x\", .at = Point { 0.5f, 0.4f }, .tailAt = Point { 0.3f, 0.8f } });\n");
    // «авто»: the field goes away
    e.tailAt.reset();
    auto c = rewriteBubble(*b, 1, e);
    ASSERT_TRUE(c);
    EXPECT_EQ(c->find("tailAt"), std::string::npos);
}

TEST(SourceEdit, BubbleFieldUnderACommentLine) {
    // Cabinet.cpp: `.tailAt` on the next line after `,   // why` was not found, a second `.tailAt` was added (no build)
    const AString src = "co_await papik(Say { .text = \"x\", .at = Point { 0.3f, 0.4f },   // why, and more\n"
                        "    // older why\n"
                        "    .tailAt = Point { 0.7f, 0.58f } });   // trailing\n";
    auto out = rewriteBubble(src, 1, BubbleEdit { .at = { 0.5f, 0.4f }, .width = 0.25f, .tailAt = Point { 0.6f, 0.3f } });
    ASSERT_TRUE(out);
    EXPECT_EQ(lines(*out), lines(src));
    const std::string& o = *out;
    EXPECT_EQ(std::count_if(o.begin(), o.end(), [i = 0u, &o](char) mutable { return o.compare(i++, 7, ".tailAt") == 0; }), 1) << o;
    EXPECT_NE(o.find(".tailAt = Point { 0.6f, 0.3f }"), std::string::npos) << o;
    EXPECT_NE(o.find("// older why"), std::string::npos) << o;
}

TEST(SourceEdit, BubbleJoin) {
    // a plain call turns into the Say form: `.join` has no argument of its own; the field order of Say is kept
    BubbleEdit e { .at = { 0.5f, 0.4f }, .width = 0.3f, .join = true };
    auto a = rewriteBubble("co_await kuni(\"x\");\n", 1, e);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "co_await kuni(Say { .text = \"x\", .at = Point { 0.5f, 0.4f }, .join = true, .width = 0.3f });\n");
    // an existing Say: the field is added after `.at`, even when `.spot` goes away
    auto b = rewriteBubble("co_await kuni(Say { .text = \"x\", .spot = Spot::TOP });\n", 1, { .at = { 0.1f, 0.2f }, .join = true });
    ASSERT_TRUE(b);
    EXPECT_NE(b->find(".join = true"), std::string::npos);
    EXPECT_EQ(b->find(".spot"), std::string::npos);
    // idempotent, and a join that is there is kept when the edit says nothing about it
    auto c = rewriteBubble(*a, 1, e);
    ASSERT_TRUE(c);
    EXPECT_EQ(*c, *a);
    BubbleEdit keep { .at = { 0.5f, 0.4f }, .width = 0.3f };
    EXPECT_EQ(rewriteBubble(*a, 1, keep).valueOr(""), *a);
    // unjoined: the field goes away
    e.join = false;
    auto d = rewriteBubble(*a, 1, e);
    ASSERT_TRUE(d);
    EXPECT_EQ(d->find("join"), std::string::npos);
    EXPECT_EQ(lines(*d), lines(*a));
}

TEST(SourceEdit, NewFieldsKeepDeclarationOrder) {
    // `.width` is missing, `.tailAt` is there: `Say` declares width before tailAt, C++ wants the same order
    auto a = rewriteBubble("kuni(Say { .text = \"x\", .at = Point { 0.1f, 0.2f }, .tailAt = Point { 0.5f, 0.5f } });\n", 1,
                           BubbleEdit { .at = Point { 0.1f, 0.2f }, .width = 0.225f, .tailAt = Point { 0.5f, 0.5f }, .join = true });
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "kuni(Say { .text = \"x\", .at = Point { 0.1f, 0.2f }, .join = true, .width = 0.225f, .tailAt = Point { 0.5f, 0.5f } });\n");
}

TEST(SourceEdit, BareBracesAreTheAggregate) {
    auto a = rewriteBubble("co_await kuni({ .text = \"мяу.\", .kind = BubbleKind::SHOUT });\n", 1, Point { 0.65f, 1.f }, std::nullopt);
    ASSERT_TRUE(a);
    EXPECT_EQ(*a, "co_await kuni({ .text = \"мяу.\", .kind = BubbleKind::SHOUT, .at = Point { 0.65f, 1 } });\n");
}

/// Alt + drag / Alt + wheel in `--edit` move the picture inside the panel: `.focus` and `.zoom`, never `.rect`.
TEST(SourceEdit, PanelFrameRewritesExistingFields) {
    AString src = "a;\n    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::x, .focus = { 0.6f, 0.4f }, .zoom = 2.f, .tone = Tone::MONO });\nb;\n";
    auto out = rewritePanelFrame(src, 2, Point { 0.25f, 0.75f }, 1.5f);
    ASSERT_TRUE(out);
    EXPECT_EQ(*out, "a;\n    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::x, .focus = { 0.25f, 0.75f }, .zoom = 1.5f, .tone = Tone::MONO });\nb;\n");
}

TEST(SourceEdit, PanelFrameInsertsFieldsInPanelArgsOrder) {
    // designated initializers must follow the declaration order: rect, quad, bg, focus, zoom, tone
    AString src = "panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::x, .tone = Tone::MONO });\n";
    auto out = rewritePanelFrame(src, 1, Point { 0.3f, 0.5f }, 2.f);
    ASSERT_TRUE(out);
    EXPECT_EQ(*out, "panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::x, .focus = { 0.3f, 0.5f }, .zoom = 2, .tone = Tone::MONO });\n");
    auto zoomOnly = rewritePanelFrame("panel({ .rect = { 0, 0, 1, 1 }, .bg = img::x });\n", 1, std::nullopt, 3.f);
    ASSERT_TRUE(zoomOnly);
    EXPECT_EQ(*zoomOnly, "panel({ .rect = { 0, 0, 1, 1 }, .bg = img::x, .zoom = 3 });\n");
}

TEST(SourceEdit, PanelFrameBackToDefaultRemovesFields) {
    AString src = "panel({ .rect = { 0, 0, 1, 1 }, .bg = img::x, .focus = { 0.3f, 0.5f }, .zoom = 2.f });\n";
    auto out = rewritePanelFrame(src, 1, Point {}, 1.f);
    ASSERT_TRUE(out);
    EXPECT_EQ(*out, "panel({ .rect = { 0, 0, 1, 1 }, .bg = img::x });\n");
    // nothing to remove, nothing to add
    EXPECT_EQ(*rewritePanelFrame("panel({ .rect = { 0, 0, 1, 1 }, .bg = img::x });\n", 1, Point {}, 1.f),
              "panel({ .rect = { 0, 0, 1, 1 }, .bg = img::x });\n");
}

TEST(SourceEdit, PanelFrameKeepsLinesAndRefusesComputed) {
    AString src = "panel({\n  .rect = { 0, 0, 1, 1 },\n  .bg = img::x,\n  .focus = {\n 0.3f, 0.5f },\n});\n";
    auto out = rewritePanelFrame(src, 1, Point { 0.7f, 0.2f }, std::nullopt);
    ASSERT_TRUE(out);
    EXPECT_EQ(lines(*out), lines(src));
    EXPECT_NE(out->find("0.7f, 0.2f"), std::string::npos);
    // a variable is not ours to overwrite
    EXPECT_FALSE(rewritePanelFrame("panel({ .rect = { 0, 0, 1, 1 }, .bg = x, .zoom = kZoom });\n", 1, std::nullopt, 2.f));
    EXPECT_FALSE(rewritePanelFrame("nothing here\n", 1, Point { 0.1f, 0.1f }, 2.f));
}

// An untouched panel is not written back: it may be laid out by code (the cards of a tarot spread come from a loop), and
// every write of a page used to warn «can't hardcode it here» about each of them.
TEST(SourceEdit, OnlyTouchedPanelsAreWrittenBack) {
    Page page;
    for (int i = 0; i < 3; ++i) {
        Panel p;
        p.origin = "story/src/story/tarot/Play.cpp:206";   // one line of a loop: three cards
        p.rect = { 0.25f * float(i), 0, 0.25f, 0.25f };
        page.panels.push_back(std::move(p));
    }
    Panel desk;
    desk.origin = "story/src/story/tarot/Play.cpp:212";
    desk.rect = { 0, 0.3f, 1, 0.7f };
    Bubble said;
    said.origin = "story/src/story/tarot/Play.cpp:290";
    said.at = Point { 0.25f, 0.4f };
    desk.bubbles.push_back(std::move(said));
    page.panels.push_back(std::move(desk));

    const auto moved = pageEditOf(page, {});
    EXPECT_TRUE(moved.panels.empty()) << "a box was moved, the panels were not";
    ASSERT_EQ(moved.bubbles.size(), 1u);
    EXPECT_EQ(moved.bubbles[0].origin, "story/src/story/tarot/Play.cpp:290");

    const auto reshaped = pageEditOf(page, { .reshaped = { 3 } });
    ASSERT_EQ(reshaped.panels.size(), 1u);
    EXPECT_EQ(reshaped.panels[0].origin, "story/src/story/tarot/Play.cpp:212");
    EXPECT_FALSE(reshaped.panels[0].focus) << "the frame of the picture was not touched";

    const auto framed = pageEditOf(page, { .framed = { 0 } });
    ASSERT_EQ(framed.panels.size(), 1u);
    EXPECT_TRUE(framed.panels[0].focus) << "a reframed picture writes its `.focus`";
}

/// The Erased.cpp / Morning.cpp breakages: a box built by a helper (`his(w, "...")`, a `name("...")` lambda) was wrapped as
/// `Say { .text = his(...) }`; a match arm `[](NameExplode) { return papik(...); }` got the Point in the lambda's
/// parameters; a stale line put a box position into `panel(...)` / `sound(...)`. All are refused, the source stays.
TEST(SourceEdit, BoxesOnlyInTheirOwnCalls) {
    BubbleEdit e { .at = { 0.3f, 0.6f }, .tailAt = Point { 0.3f, 0.2f } };
    EXPECT_FALSE(rewriteBubble("co_await papik(his(w, \"x\", 0.14f));\n", 1, e));
    EXPECT_FALSE(rewriteBubble("case Y: co_await papik(name(\"x\")); break;\n", 1, e));
    EXPECT_FALSE(rewriteBubble("panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::x });\n", 1, e));
    EXPECT_FALSE(rewriteBubble("sound(\"bell_collar\");\n", 1, e));
    EXPECT_FALSE(rewriteBubble("Scene<> nextDay(const Ledger& L) {\n", 1, e));   // 04_crisis/03_delta/Delta.cpp: a Point in the signature
    EXPECT_FALSE(rewriteBubble("const auto brow = [&]() -> Scene<> {\n", 1, e));

    auto arm = rewriteBubble("    [](NameExplode) { return papik(Say { .text = \"x\", .at = Point { 0.4f, 0.76f } }); },\n", 1, e);
    ASSERT_TRUE(arm);
    EXPECT_NE(arm->find("[](NameExplode) { return papik(Say { .text = \"x\""), std::string::npos);
    EXPECT_NE(arm->find(".at = Point { 0.3f, 0.6f }"), std::string::npos);
    // a text that is an expression is still the text
    EXPECT_TRUE(rewriteBubble("co_await kuni(noMei ? \"a\" : \"b\", Point { 0.1f, 0.2f });\n", 1, e));
}

/// A source changed under a running `--edit` (another session, the IDE) has its calls on other lines than the build
/// recorded: it is not written, or the values land on the neighbouring calls (2026-12-01, 02_world/05_second_week/NikaWatch.cpp).
TEST(SourceEdit, StaleSourceIsNotWritten) {
    const APath root = APath::getDefaultPath(APath::TEMP).file("kn-source-guard-test");
    root.makeDirs();
    const APath file = root.file("Scene.cpp");
    const AString original = "co_await narrate(\"a\", Point { 0.1f, 0.1f });\nco_await narrate(\"b\", Point { 0.2f, 0.2f });\n";
    AFileOutputStream(file) << original;
    const PageEdit edit { .bubbles = { { .origin = "Scene.cpp:1", .at = { 0.5f, 0.5f } } } };
    const auto read = [&] { return AString::fromUtf8(AByteBuffer::fromStream(AFileInputStream(file))); };

    // the file is newer than the binary: its lines may have moved
    SourceGuard old { file.fileModifyTime() - 10 };
    auto report = apply(root, edit, old);
    EXPECT_EQ(report.changed, 0u);
    ASSERT_EQ(report.warnings.size(), 1u);
    EXPECT_EQ(read(), original);

    // built after the file: written; then someone else adds a line above (2026-12-08, 05_beforeparty/08_hood/Hood.cpp: a
    // scene added by another session): the drags land on the calls where they are now, not on their neighbours
    SourceGuard fresh { file.fileModifyTime() + 10 };
    EXPECT_EQ(apply(root, edit, fresh).changed, 1u);
    EXPECT_EQ(read(), "co_await narrate(\"a\", Point { 0.5f, 0.5f });\nco_await narrate(\"b\", Point { 0.2f, 0.2f });\n");
    const AString shifted = "// a new line\n" + read();
    AFileOutputStream(file) << shifted;
    report = apply(root, PageEdit { .bubbles = { { .origin = "Scene.cpp:1", .at = { 0.7f, 0.7f } } } }, fresh);
    EXPECT_EQ(report.changed, 1u);
    EXPECT_EQ(read(), "// a new line\nco_await narrate(\"a\", Point { 0.7f, 0.7f });\nco_await narrate(\"b\", Point { 0.2f, 0.2f });\n");
    EXPECT_EQ(apply(root, PageEdit { .bubbles = { { .origin = "Scene.cpp:2", .at = { 0.6f, 0.6f } } } }, fresh).changed, 1u);
    EXPECT_EQ(read(), "// a new line\nco_await narrate(\"a\", Point { 0.7f, 0.7f });\nco_await narrate(\"b\", Point { 0.6f, 0.6f });\n");
    // the call itself changed: refused, it waits for the rebuild; the other call is still written
    AFileOutputStream(file) << AString("// a new line\nco_await narrate(\"a\", Point { 0.7f, 0.7f });\nco_await narrate(\"bee\", Point { 0.6f, 0.6f });\n");
    report = apply(root, PageEdit { .bubbles = { { .origin = "Scene.cpp:2", .at = { 0.1f, 0.1f } }, { .origin = "Scene.cpp:1", .at = { 0.3f, 0.3f } } } }, fresh);
    EXPECT_EQ(report.changed, 1u);
    ASSERT_EQ(report.refused.bubbles.size(), 1u);
    EXPECT_EQ(report.refused.bubbles.front().origin, "Scene.cpp:2");
    EXPECT_EQ(read(), "// a new line\nco_await narrate(\"a\", Point { 0.3f, 0.3f });\nco_await narrate(\"bee\", Point { 0.6f, 0.6f });\n");
    // its own write is no reason to refuse the next one
    AFileOutputStream(file) << original;
    SourceGuard again { file.fileModifyTime() + 10 };
    EXPECT_EQ(apply(root, edit, again).changed, 1u);
    EXPECT_EQ(apply(root, PageEdit { .bubbles = { { .origin = "Scene.cpp:2", .at = { 0.6f, 0.6f } } } }, again).changed, 1u);
}

// ---------------------------------------------------------------------------------------------------------------------
// A drag of a panel whose panel() line has no literal (2026-12-03: «can't hardcode it here» on 05_beforeparty/04_mei/Mei.cpp:79, «written:
// 0 calls»): the drag goes where the values come from, or to a retouch at the helper's call, or to out/edit_pending.txt.

namespace {

/// A temporary repository with one story file.
struct Repo {
    APath root;
    APath file;
    explicit Repo(const char* name, const AString& text)
        : root(APath::getDefaultPath(APath::TEMP).file(name)), file(root.file("Scene.cpp")) {
        root.makeDirs();
        if (root.file("out").file("edit_pending.txt").isRegularFileExists()) root.file("out").file("edit_pending.txt").removeFile();
        AFileOutputStream(file) << text;
    }
    [[nodiscard]] AString read() const { return AString::fromUtf8(AByteBuffer::fromStream(AFileInputStream(file))); }
    [[nodiscard]] AString pending() const {
        const auto p = root.file("out").file("edit_pending.txt");
        return p.isRegularFileExists() ? AString::fromUtf8(AByteBuffer::fromStream(AFileInputStream(p))) : AString {};
    }
    [[nodiscard]] SourceGuard guard() const { return SourceGuard { file.fileModifyTime() + 10 }; }
};

int lineOfText(const AString& text, const char* needle) {
    const auto at = text.find(needle);
    return at == std::string::npos ? 0 : int(std::count(text.begin(), text.begin() + std::ptrdiff_t(at), '\n')) + 1;
}

const AString MEI = "constexpr Point MEI_CHAT { 0.275f, 0.45f };\n"
                    "constexpr float TALL = 2.0f;\n"
                    "constexpr float STRIP = 1.45f;\n"
                    "struct ChatFrame {\n"
                    "    Point focus;\n"
                    "    float zoom;\n"
                    "};\n"
                    "void meiChat(float y, float h, kn::Screen screen, AOptional<ChatFrame> frame = {}) {\n"
                    "    panel({ .rect = { 0, y, 1, h }, .bg = img::x, .focus = frame ? frame->focus : MEI_CHAT, .zoom = frame ? frame->zoom : h > 0.3f ? TALL : STRIP });\n"
                    "    ::kn::screen(std::move(screen));\n"
                    "}\n"
                    "Scene<> mirror() {\n"
                    "    meiChat(0, 0.3f, chat(\"a\"), ChatFrame { .focus = { 0.2321f, 0.4467f }, .zoom = 2.1545f });\n"
                    "    co_await beat();\n"
                    "    meiChat(0.3f, 0.36f, chat(\"b\",\n"
                    "                              \"c\"));\n"
                    "    co_await beat();\n"
                    "}\n";

PanelEdit meiChatEdit(const AString& text, const char* call, Framing story) {
    return PanelEdit { .origin = "Scene.cpp:" + AString::number(lineOfText(text, "panel(")),
                       .rect = story.rect,
                       .reshaped = false,
                       .story = story,
                       .callers = { { .file = "Scene.cpp", .line = lineOfText(text, call), .callee = "meiChat" } } };
}

}   // namespace

/// A helper takes the frame as a parameter and is called from several places: the drag lands at the call the author
/// looked at — in its `ChatFrame` argument if it has one, else in a retouch right after it. The helper stays as it is.
TEST(SourceEdit, HelperParameterIsWrittenAtItsCall) {
    Repo repo("kn-edit-helper-test", MEI);
    auto guard = repo.guard();

    // the call with a ChatFrame: the drag goes into it
    auto first = meiChatEdit(MEI, "meiChat(0, 0.3f", { .rect = { 0, 0, 1, 0.3f }, .focus = { 0.2321f, 0.4467f }, .zoom = 2.1545f });
    first.focus = Point { 0.25f, 0.46f };
    first.zoom = 2.3f;
    auto report = apply(repo.root, { .panels = { first } }, guard);
    EXPECT_EQ(report.changed, 1u) << (report.warnings.empty() ? "" : report.warnings.front());
    EXPECT_TRUE(report.pending.empty());
    auto text = repo.read();
    EXPECT_NE(text.find("meiChat(0, 0.3f, chat(\"a\"), ChatFrame { .focus = { 0.25f, 0.46f }, .zoom = 2.3f });"), std::string::npos) << text;
    EXPECT_NE(text.find(".focus = frame ? frame->focus : MEI_CHAT, .zoom = frame ? frame->zoom : h > 0.3f ? TALL : STRIP"), std::string::npos)
        << "the helper is every call's: it must not change";
    EXPECT_EQ(lines(text), lines(MEI));

    // the call without one (its default crop, a ternary of constants on its height): a retouch after it
    auto second = meiChatEdit(text, "meiChat(0.3f", { .rect = { 0, 0.3f, 1, 0.36f }, .focus = { 0.275f, 0.45f }, .zoom = 2.0f });
    second.focus = Point { 0.2698f, 0.4622f };
    second.zoom = 2.6916f;
    report = apply(repo.root, { .panels = { second } }, guard);
    EXPECT_EQ(report.changed, 1u) << (report.warnings.empty() ? "" : report.warnings.front());
    text = repo.read();
    EXPECT_NE(text.find("                              \"c\")); retouch({ .focus = Point { 0.2698f, 0.4622f }, .zoom = 2.6916f });"), std::string::npos) << text;
    EXPECT_EQ(lines(text), lines(MEI));

    // the next drag of it rewrites that retouch, never a second one
    second.zoom = 2.5f;
    report = apply(repo.root, { .panels = { second } }, guard);
    EXPECT_EQ(report.changed, 1u);
    text = repo.read();
    EXPECT_NE(text.find("retouch({ .focus = Point { 0.2698f, 0.4622f }, .zoom = 2.5f });"), std::string::npos) << text;
    EXPECT_EQ(text.find("retouch(", text.find("retouch(") + 1), std::string::npos);

    // the rect: the parameters `y` and `h` are literals at the call
    auto moved = meiChatEdit(text, "meiChat(0.3f", { .rect = { 0, 0.3f, 1, 0.36f }, .focus = { 0.275f, 0.45f }, .zoom = 2.0f });
    moved.reshaped = true;
    moved.rect = { 0, 0.32f, 1, 0.34f };
    report = apply(repo.root, { .panels = { moved } }, guard);
    EXPECT_EQ(report.changed, 1u) << (report.warnings.empty() ? "" : report.warnings.front());
    text = repo.read();
    EXPECT_NE(text.find("meiChat(0.32f, 0.34f, chat(\"b\","), std::string::npos) << text;
    EXPECT_NE(text.find(".rect = { 0, y, 1, h }"), std::string::npos);
    EXPECT_TRUE(repo.pending().empty());
}

/// A scene helper with a frame struct (`publish(PublishFrame f)`, 05_beforeparty/01_invitation/Chapter7.cpp) called by two co_awaits: a field
/// given at the call is written there; one left to its default goes into `.retouch({ ... })` on that co_await.
TEST(SourceEdit, SceneHelperIsWrittenAtItsAwait) {
    const AString src = "struct PublishFrame {\n"
                        "    kn::Rect rect;\n"
                        "    Point focus = { 0.5f, 0.5f };\n"
                        "    float zoom = 1.8f;\n"
                        "};\n"
                        "Scene<> publish(PublishFrame f) {\n"
                        "    panel({ .rect = f.rect, .bg = img::x, .focus = f.focus, .zoom = f.zoom });\n"
                        "    co_await narrate(\"x\");\n"
                        "}\n"
                        "Scene<> post(bool fades) {\n"
                        "    if (fades) {\n"
                        "        co_await publish({ .rect = { 0, 0.26f, 1, 0.44f }, .zoom = 1.6f });\n"
                        "        co_return;\n"
                        "    }\n"
                        "    co_await publish({ .rect = { 0, 0.64f, 1, 0.36f }, .focus = { 0.4542f, 0.3311f }, .zoom = 4.8442f });\n"
                        "}\n";
    Repo repo("kn-edit-scene-test", src);
    auto guard = repo.guard();
    const auto panelLine = "Scene.cpp:" + AString::number(lineOfText(src, "panel("));
    auto awaitAt = [&](const char* needle) { return CallSite { .file = "Scene.cpp", .line = lineOfText(src, needle), .awaited = true }; };

    PanelEdit last { .origin = panelLine, .rect = { 0, 0.64f, 1, 0.36f }, .focus = Point { 0.46f, 0.34f }, .zoom = 5.f, .reshaped = false,
                     .story = Framing { .rect = { 0, 0.64f, 1, 0.36f }, .focus = { 0.4542f, 0.3311f }, .zoom = 4.8442f },
                     .callers = { awaitAt("0.64f") } };
    auto report = apply(repo.root, { .panels = { last } }, guard);
    EXPECT_EQ(report.changed, 1u) << (report.warnings.empty() ? "" : report.warnings.front());
    auto text = repo.read();
    EXPECT_NE(text.find("co_await publish({ .rect = { 0, 0.64f, 1, 0.36f }, .focus = { 0.46f, 0.34f }, .zoom = 5 });"), std::string::npos) << text;

    PanelEdit first { .origin = panelLine, .rect = { 0, 0.26f, 1, 0.44f }, .focus = Point { 0.4f, 0.3f }, .zoom = 1.7f, .reshaped = false,
                      .story = Framing { .rect = { 0, 0.26f, 1, 0.44f }, .focus = { 0.5f, 0.5f }, .zoom = 1.6f },
                      .callers = { awaitAt("0.26f") } };
    report = apply(repo.root, { .panels = { first } }, guard);
    EXPECT_EQ(report.changed, 1u) << (report.warnings.empty() ? "" : report.warnings.front());
    text = repo.read();
    EXPECT_NE(text.find("co_await publish({ .rect = { 0, 0.26f, 1, 0.44f }, .zoom = 1.7f }).retouch({ .focus = Point { 0.4f, 0.3f } });"), std::string::npos) << text;
    EXPECT_NE(text.find("panel({ .rect = f.rect, .bg = img::x, .focus = f.focus, .zoom = f.zoom });"), std::string::npos);
    EXPECT_EQ(lines(text), lines(src));
}

/// A ternary on the panel() line or in a box's `.at` (05_beforeparty/02_irina/Irina.cpp): the branch the game took is written, the other
/// stays — told by the value the game had.
TEST(SourceEdit, TernaryBranchOfTheGame) {
    const AString src = "Scene<> call(bool recall, bool quit) {\n"
                        "    panel({ .rect = { 0.4f, 0.42f, 0.6f, 0.38f }, .bg = img::x, .focus = { recall ? 0.6f : 0.5f, 0.4f } });\n"
                        "    co_await irina(Say { .text = \"x\", .at = Point { 0.3f, quit && recall ? 0.62f : 0.8f }, .tailAt = Point { 0.3f, 0.4f } });\n"
                        "}\n";
    Repo repo("kn-edit-ternary-test", src);
    auto guard = repo.guard();
    PanelEdit panel { .origin = "Scene.cpp:2", .rect = { 0.4f, 0.42f, 0.6f, 0.38f }, .focus = Point { 0.55f, 0.45f }, .zoom = 1.f, .reshaped = false,
                      .story = Framing { .rect = { 0.4f, 0.42f, 0.6f, 0.38f }, .focus = { 0.5f, 0.4f } } };
    BubbleEdit box { .origin = "Scene.cpp:3", .at = { 0.3f, 0.75f }, .tailAt = Point { 0.3f, 0.4f }, .storyAt = Point { 0.3f, 0.8f } };
    auto report = apply(repo.root, { .panels = { panel }, .bubbles = { box } }, guard);
    EXPECT_EQ(report.changed, 2u) << (report.warnings.empty() ? "" : report.warnings.front());
    auto text = repo.read();
    EXPECT_NE(text.find(".focus = { recall ? 0.6f : 0.55f, 0.45f }"), std::string::npos) << text;
    EXPECT_NE(text.find(".at = Point { 0.3f, quit && recall ? 0.62f : 0.75f }"), std::string::npos) << text;

    // the next drag: the source has the new branch now, not what the build computed
    panel.focus = Point { 0.52f, 0.45f };
    report = apply(repo.root, { .panels = { panel } }, guard);
    EXPECT_EQ(report.changed, 1u) << (report.warnings.empty() ? "" : report.warnings.front());
    EXPECT_NE(repo.read().find(".focus = { recall ? 0.6f : 0.52f, 0.45f }"), std::string::npos) << repo.read();
}

/// What can't be written anywhere (a local computed in the scene, no helper call to put a retouch at) is not dropped: the
/// warning names the line and what to do, and the values go to out/edit_pending.txt. A line that no longer has the
/// game's value (the file changed after the build) is refused the same way.
TEST(SourceEdit, UnwritableDragGoesToPending) {
    const AString src = "Scene<> call(bool recall) {\n"
                        "    const float topH = recall ? 0.62f : 0.42f;\n"
                        "    panel({ .rect = { 0, topH, 0.4f, 0.38f }, .bg = img::x, .focus = { recall ? 0.6f : 0.5f, 0.4f } });\n"
                        "}\n";
    Repo repo("kn-edit-pending-test", src);
    auto guard = repo.guard();
    PanelEdit moved { .origin = "Scene.cpp:3", .rect = { 0, 0.5f, 0.4f, 0.38f },
                      .story = Framing { .rect = { 0, 0.42f, 0.4f, 0.38f }, .focus = { 0.5f, 0.4f } } };
    auto report = apply(repo.root, { .panels = { moved } }, guard);
    EXPECT_EQ(report.changed, 0u);
    ASSERT_EQ(report.pending.size(), 1u);
    EXPECT_NE(report.warnings.front().find("topH"), std::string::npos) << report.warnings.front();
    EXPECT_EQ(repo.read(), src);
    EXPECT_NE(repo.pending().find("Scene.cpp:3 panel rect Rect { 0, 0.5f, 0.4f, 0.38f }"), std::string::npos) << repo.pending();

    // stale: the game had 0.7 where the source has neither branch
    PanelEdit stale { .origin = "Scene.cpp:3", .rect = {}, .focus = Point { 0.75f, 0.4f }, .zoom = 1.f, .reshaped = false,
                      .story = Framing { .focus = { 0.7f, 0.4f } } };
    report = apply(repo.root, { .panels = { stale } }, guard);
    ASSERT_EQ(report.pending.size(), 1u);
    EXPECT_NE(report.warnings.front().find("changed after the build"), std::string::npos) << report.warnings.front();
    EXPECT_EQ(repo.read(), src);
}

// ---------------------------------------------------------------------------------------------------------------------
// Hot reload (2026-12-08: out/edit_pending.txt grew by the whole page on every drag after a Ctrl+F9): the reloaded code has
// the lines of the source again, so the guard takes it in, and what it refused before is written then.

/// A source edited after the build is refused until its object file is rebuilt and linked in (SourceGuard::rebase); a
/// source this editor wrote and someone changed after is written again after the reload.
TEST(SourceEdit, ReloadLetsTheSourceBeWritten) {
    const AString src = "co_await narrate(\"a\", Point { 0.1f, 0.1f });\nco_await narrate(\"b\", Point { 0.2f, 0.2f });\n";
    Repo repo("kn-edit-reload-test", src);
    const APath object = repo.root.file("Scene.cpp.o");
    const auto rebuild = [&] { AFileOutputStream(object) << "object";  };   // written after the source: as new as it
    rebuild();
    // the binary is from before the source: before a reload the object file rebuilt since is not what runs
    SourceGuard guard { repo.file.fileModifyTime() - 10, { { repo.file, object } } };

    const PageEdit edit { .bubbles = { { .origin = "Scene.cpp:1", .at = { 0.5f, 0.5f } } } };
    auto report = apply(repo.root, edit, guard);
    EXPECT_EQ(report.changed, 0u);
    ASSERT_EQ(report.refused.bubbles.size(), 1u) << "refused by the guard: retried after the reload";
    EXPECT_FALSE(report.pendingBlock.empty());

    EXPECT_EQ(guard.ahead(), std::vector<APath> { repo.file }) << "the ⚠ «Исходники изменены» in the corner";

    // the scene is linked in
    guard.rebase();
    EXPECT_EQ(guard.generation(), 1u);
    EXPECT_TRUE(guard.ahead().empty());
    EXPECT_EQ(apply(repo.root, edit, guard).changed, 1u);

    // a line added above after this editor wrote it: «b», line 2 of the running code, is on line 3 now
    const AString shifted = "// a new line\n" + repo.read();
    AFileOutputStream(repo.file) << shifted;
    EXPECT_EQ(guard.ahead(), std::vector<APath> { repo.file }) << "the code on screen is not the code in the editor";
    EXPECT_EQ(apply(repo.root, PageEdit { .bubbles = { { .origin = "Scene.cpp:2", .at = { 0.7f, 0.7f } } } }, guard).changed, 1u);
    EXPECT_NE(repo.read().find("narrate(\"b\", Point { 0.7f, 0.7f })"), std::string::npos) << repo.read();
    // rebuilt and reloaded: the code has the lines of the file, line 2 is «a»
    rebuild();
    guard.rebase();
    EXPECT_TRUE(guard.ahead().empty());
    EXPECT_EQ(apply(repo.root, PageEdit { .bubbles = { { .origin = "Scene.cpp:2", .at = { 0.4f, 0.4f } } } }, guard).changed, 1u);
    EXPECT_NE(repo.read().find("narrate(\"a\", Point { 0.4f, 0.4f })"), std::string::npos) << repo.read();
}

/// The line diff of the guard: the head and the tail are the same, the middle by the longest common subsequence; a changed
/// line maps to nothing.
TEST(SourceEdit, MapLines) {
    const auto map = mapLines("a\nb\nc\nd\ne", "a\nx\ny\nb\nC\nd\ne");
    EXPECT_EQ(map.at(1), 1);
    EXPECT_EQ(map.at(2), 4);
    EXPECT_EQ(map.at(3), 0) << "changed";
    EXPECT_EQ(map.at(4), 6);
    EXPECT_EQ(map.at(5), 7);
    EXPECT_TRUE(mapLines("a\nb", "a\nb").at(2) == 2);
    EXPECT_EQ(mapLines("a\nb\nc", "a\nc").at(3), 2) << "a line removed above";
}

/// What the guard refused is in out/edit_pending.txt at once (the game may crash after the reload) and goes from there
/// only when it is written; a retry does not add it again; the other blocks stay.
TEST(SourceEdit, PendingBlockGoesWhenWritten) {
    const AString src = "co_await narrate(\"a\", Point { 0.1f, 0.1f });\n";
    Repo repo("kn-edit-pending-block-test", src);
    SourceGuard stale { repo.file.fileModifyTime() - 10, {} };
    const PageEdit edit { .bubbles = { { .origin = "Scene.cpp:1", .at = { 0.5f, 0.5f } } } };
    const auto first = apply(repo.root, edit, stale);
    const auto second = apply(repo.root, edit, stale);
    ASSERT_NE(first.pendingBlock, second.pendingBlock);
    EXPECT_TRUE(apply(repo.root, edit, stale, { .savePending = false }).pendingBlock.empty());
    EXPECT_EQ(lines(repo.pending()), 4) << repo.pending();

    removePending(repo.root, first.pendingBlock);
    EXPECT_EQ(repo.pending().find(first.pendingBlock), std::string::npos) << repo.pending();
    EXPECT_NE(repo.pending().find(second.pendingBlock), std::string::npos) << repo.pending();
    EXPECT_EQ(lines(repo.pending()), 2) << repo.pending();
    removePending(repo.root, second.pendingBlock);
    EXPECT_FALSE(repo.root.file("out").file("edit_pending.txt").isRegularFileExists()) << "nothing left: no file";
}

namespace {
Page reloadPage(int line) {
    Page page;
    page.panels.push_back(Panel { .rect = { 0, 0, 1, 0.5f }, .bg = "gym", .origin = "Scene.cpp:" + AString::number(line) });
    page.panels.front().bubbles = {
        Bubble { .speaker = "kuni", .text = "Привет", .at = Point { 0.2f, 0.2f }, .origin = "Scene.cpp:" + AString::number(line + 1), .seq = 0 },
        Bubble { .speaker = "papik", .text = "Ага", .at = Point { 0.6f, 0.6f }, .origin = "Scene.cpp:" + AString::number(line + 2), .seq = 1 },
    };
    page.cues = { Cue { .id = "door", .seq = 1, .origin = "Scene.cpp:" + AString::number(line + 3) } };
    return page;
}
}   // namespace

/// A drag made on the page of the old build lands on the lines of the reloaded one: the items are found by what they are.
TEST(SourceEdit, RemapFindsItemsOnTheReloadedPage) {
    auto old = reloadPage(10);
    old.panels.front().rect = { 0, 0, 1, 0.6f };
    old.panels.front().bubbles[1].at = Point { 0.7f, 0.3f };
    auto edit = pageEditOf(old, { .reshaped = { 0 } });
    edit.deletions.push_back({ .origin = "Scene.cpp:13", .what = Deletion::Cue { .id = "door", .seq = 1 } });

    const auto fresh = reloadPage(15);   // five lines were added above the scene
    const auto moved = remap(edit, fresh);
    ASSERT_TRUE(moved);
    ASSERT_EQ(moved->panels.size(), 1u);
    EXPECT_EQ(moved->panels.front().origin, "Scene.cpp:15");
    EXPECT_FLOAT_EQ(moved->panels.front().rect.h, 0.6f);
    ASSERT_EQ(moved->bubbles.size(), 2u);
    EXPECT_EQ(moved->bubbles[1].origin, "Scene.cpp:17");
    EXPECT_FLOAT_EQ(moved->bubbles[1].at.x, 0.7f);
    ASSERT_EQ(moved->deletions.size(), 1u);
    EXPECT_EQ(moved->deletions.front().origin, "Scene.cpp:18");

    // the code changed what the page is: not this page any more, the drag stays in out/edit_pending.txt
    auto rewritten = fresh;
    rewritten.panels.front().bubbles[1].text = "Не-а";
    EXPECT_FALSE(remap(edit, rewritten));
    auto another = fresh;
    another.panels.front().bg = "kitchen";
    EXPECT_FALSE(remap(edit, another));
    auto more = fresh;
    more.panels.push_back(fresh.panels.front());
    EXPECT_FALSE(remap(edit, more));
}
