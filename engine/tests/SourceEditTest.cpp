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
    EXPECT_FALSE(rewriteBubble("Scene<> nextDay(const Ledger& L) {\n", 1, e));   // ch6/Delta.cpp: a Point in the signature
    EXPECT_FALSE(rewriteBubble("const auto brow = [&]() -> Scene<> {\n", 1, e));

    auto arm = rewriteBubble("    [](NameExplode) { return papik(Say { .text = \"x\", .at = Point { 0.4f, 0.76f } }); },\n", 1, e);
    ASSERT_TRUE(arm);
    EXPECT_NE(arm->find("[](NameExplode) { return papik(Say { .text = \"x\""), std::string::npos);
    EXPECT_NE(arm->find(".at = Point { 0.3f, 0.6f }"), std::string::npos);
    // a text that is an expression is still the text
    EXPECT_TRUE(rewriteBubble("co_await kuni(noMei ? \"a\" : \"b\", Point { 0.1f, 0.2f });\n", 1, e));
}

/// A source changed under a running `--edit` (another session, the IDE) has its calls on other lines than the build
/// recorded: it is not written, or the values land on the neighbouring calls (2026-12-01, ch5/NikaWatch.cpp).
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

    // built after the file: written; then the file is changed by someone else, the next write is refused
    SourceGuard fresh { file.fileModifyTime() + 10 };
    EXPECT_EQ(apply(root, edit, fresh).changed, 1u);
    EXPECT_EQ(read(), "co_await narrate(\"a\", Point { 0.5f, 0.5f });\nco_await narrate(\"b\", Point { 0.2f, 0.2f });\n");
    const AString shifted = "// a new line\n" + read();
    AFileOutputStream(file) << shifted;
    report = apply(root, PageEdit { .bubbles = { { .origin = "Scene.cpp:1", .at = { 0.7f, 0.7f } } } }, fresh);
    EXPECT_EQ(report.changed, 0u);
    EXPECT_EQ(read(), shifted);
    // its own write is no reason to refuse the next one
    AFileOutputStream(file) << original;
    SourceGuard again { file.fileModifyTime() + 10 };
    EXPECT_EQ(apply(root, edit, again).changed, 1u);
    EXPECT_EQ(apply(root, PageEdit { .bubbles = { { .origin = "Scene.cpp:2", .at = { 0.6f, 0.6f } } } }, again).changed, 1u);
}
