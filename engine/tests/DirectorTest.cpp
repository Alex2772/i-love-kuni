#include <gtest/gtest.h>

#include "kn/Audio.h"
#include "kn/ui/PauseSky.h"
#include "kn/Director.h"
#include "kn/Registry.h"
#include "kn/Resources.h"
#include "kn/Save.h"
#include "kn/edit/Callers.h"
#include "kn/edit/SourceEdit.h"

using namespace kn;

namespace {

constexpr Character alice { .id = "alice", .name = "Алиса" };
constexpr Character bob { .id = "bob", .name = "Боб" };

struct WentLeft {
    static constexpr auto remembers = &alice;
};
struct WentRight {
    static constexpr const Character* remembers[] = { &alice, &bob };
};
struct Shrugged {};   // cosmetic: no toast
using Fork = std::variant<WentLeft, WentRight, Shrugged>;

struct Result {
    int score = 0;
    Fork fork;
};

Scene<int> counting(int from) {
    co_await alice("раз");
    co_await alice("два");
    co_return from + 2;
}

Scene<Result> forkScene(bool showSecret) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await narrate("Развилка.");
    int score = co_await counting(40);
    auto f = co_await choice<Fork>({
        { .text = "Налево", .pick = WentLeft {} },
        { .text = "Направо", .pick = WentRight {} },
        { .text = "Секрет", .pick = Shrugged {}, .visible = showSecret },
        { .text = "Пожать плечами", .pick = Shrugged {} },
    });
    co_return Result { .score = score, .fork = f };
}

Scene<> story() {
    co_await chapter({ .title = "Глава", .subtitle = "тест" });
    music("theme");
    auto r = co_await forkScene(false);
    page();
    panel({});
    co_await bob(Say { .text = "счёт " + AString::number(r.score), .kind = BubbleKind::SHOUT });
    co_await match(r.fork,
                   [](WentLeft) { return ending({ .kind = EndingKind::GOOD, .title = "Лево" }); },
                   [](WentRight) { return ending({ .kind = EndingKind::BAD, .title = "Право" }); },
                   [](Shrugged) { return ending({ .title = "Плечи" }); });
}

Scene<> throwing() {
    co_await alice("сейчас упадёт");
    throw std::runtime_error("boom");
}

Scene<> emptyChoice() {
    co_await choice<Fork>({ { .text = "нет", .pick = Shrugged {}, .visible = false } });
}

/// Two choices in a row; only the first one is announced as having a button that runs away.
Scene<> runawayScene() {
    page();
    panel({});
    runaway({ .text = "Налево", .dodges = 3 });
    co_await choice<Fork>({ { .text = "Налево", .pick = WentLeft {} }, { .text = "Направо", .pick = Shrugged {} } });
    co_await choice<Fork>({ { .text = "Налево", .pick = WentLeft {} }, { .text = "Направо", .pick = Shrugged {} } });
}

Scene<> fallsOff() { co_await alice("и всё"); }

/// Rows of panels: the talking one, an art-only one beside it; two art-only panels side by side; a row with text.
Scene<> silentRows() {
    page();
    panel({ .rect = { 0, 0, 0.5f, 0.3f } });
    co_await alice("слева");
    panel({ .rect = { 0.5f, 0, 0.5f, 0.3f } });   // beside the talking one, after its line: not on screen yet
    panel({ .rect = { 0, 0.3f, 0.5f, 0.3f } });   // a row with no text: its two panels are one stop
    panel({ .rect = { 0.5f, 0.3f, 0.5f, 0.3f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f } });
    co_await bob("внизу");
}

/// An art-only panel last on its page, then one right before a choice.
Scene<> silentEnds() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await alice("сверху");
    panel({ .rect = { 0, 0.5f, 1, 0.5f } });   // no text, and the page turns after it
    page();
    panel({ .rect = { 0, 0, 1, 1 } });   // no text, and the options come at once
    co_await choice<Fork>({ { .text = "да", .pick = Shrugged {} }, { .text = "нет", .pick = Shrugged {} } });
}

/// Clicks until something else than a click is needed.
StepResult clickThrough(Director& d, StepResult r) {
    while (r.wait == Wait::CLICK) r = d.advance();
    return r;
}

}   // namespace

KN_SANDBOX(engine_test_sandbox) { co_await story(); }

TEST(Director, BuildsPagesAndWaitsForClicks) {
    Director d;
    auto r = d.start(story);
    EXPECT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(r.newPage);
    ASSERT_TRUE(d.page().chapterTitle);
    EXPECT_EQ(*d.page().chapterTitle, "Глава");
    EXPECT_TRUE(r.chapter) << "the window must hear of the chapter: the tracks of the one before start over";

    r = d.advance();   // music + page + panel + narration
    EXPECT_FALSE(r.chapter);
    EXPECT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(r.newPage);
    ASSERT_TRUE(r.music);
    EXPECT_EQ(*r.music, "theme");
    ASSERT_EQ(d.page().panels.size(), 1u);
    ASSERT_EQ(d.page().panels[0].bubbles.size(), 1u);
    EXPECT_EQ(d.page().panels[0].bubbles[0].kind, BubbleKind::NARRATION);

    r = d.advance();   // nested scene: "раз"
    EXPECT_FALSE(r.newPage);
    ASSERT_EQ(d.page().panels[0].bubbles.size(), 2u);
    EXPECT_EQ(d.page().panels[0].bubbles[1].speaker, "alice");
    EXPECT_EQ(d.position().steps, 2u);
}

/// A panel the author left without text (the art tells it) still gets its click: the landscape camera stops on it
/// instead of going past it to the next row with text (author 2026-11-15, ch4 «Ухабы»: Irina's brow in the mirror).
namespace {
const Image fullArt { "test/full" };
Scene<> wholeArt() {
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = fullArt });
    co_await alice("раз");
    co_await bob("два");
    co_await alice("три");
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await narrate("дальше");
}
}   // namespace

/// A page drawn whole by its art shows all its text boxes at once, and one click turns it.
TEST(Director, WholeArtPageShowsAllBubblesAtOnce) {
    Director d;
    auto r = d.start(wholeArt);
    EXPECT_EQ(r.wait, Wait::CLICK);
    ASSERT_EQ(d.page().panels.size(), 1u);
    EXPECT_EQ(d.page().panels[0].bg, "test/full");
    EXPECT_EQ(d.page().panels[0].bubbles.size(), 3u);
    r = d.advance();
    EXPECT_TRUE(r.newPage);
    EXPECT_EQ(d.page().panels[0].bubbles.at(0).text, "дальше");
    EXPECT_TRUE(d.unseenPanels().empty());
    ASSERT_EQ(d.pages().size(), 2u);
    EXPECT_EQ(d.pages()[0].lines.size(), 3u);
}

TEST(Director, StopsOnAnArtOnlyPanel) {
    Director d;
    auto r = d.start(silentRows);
    ASSERT_EQ(d.page().panels.size(), 1u);   // «слева»

    r = d.advance();   // the panel beside it
    EXPECT_EQ(r.wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.size(), 2u);
    r = d.advance();   // the art-only row, both its panels at once
    EXPECT_EQ(d.page().panels.size(), 4u);
    EXPECT_TRUE(d.page().panels.back().bubbles.empty());

    r = d.advance();   // the rest of the page and the line the story waits on
    ASSERT_EQ(d.page().panels.size(), 5u);
    ASSERT_EQ(d.page().panels.back().bubbles.size(), 1u);
    EXPECT_EQ(d.page().panels.back().bubbles[0].text, "внизу");
    EXPECT_TRUE(d.passedPanels().empty());

    // a save on a held panel replays to it
    Director a;
    a.start(silentRows);
    a.advance();
    a.advance();
    auto saved = a.position();
    Director b;
    b.start(silentRows, &saved);
    EXPECT_FALSE(b.replayDiverged());
    EXPECT_EQ(b.page().panels.size(), 4u);
    EXPECT_EQ(b.advance().wait, Wait::CLICK);
    EXPECT_EQ(b.page().panels.back().bubbles.back().text, "внизу");
}

/// The page does not turn past an art-only panel, nor do the options cover one: each gets its click.
TEST(Director, StopsOnArtOnlyPanelBeforePageTurnAndChoice) {
    Director d;
    auto r = d.start(silentEnds);
    ASSERT_EQ(d.page().panels.size(), 1u);   // «сверху»

    r = d.advance();   // the old page once more, with its bottom panel
    EXPECT_EQ(r.wait, Wait::CLICK);
    EXPECT_FALSE(r.newPage);
    EXPECT_EQ(d.page().panels.size(), 2u);

    r = d.advance();   // the new page, its picture alone
    EXPECT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(r.newPage);
    EXPECT_EQ(d.page().panels.size(), 1u);
    EXPECT_EQ(d.clickedPanels(), 1u);

    r = d.advance();   // now the options
    EXPECT_EQ(r.wait, Wait::CHOICE);
    EXPECT_TRUE(d.unseenPanels().empty());
}

TEST(Director, ChoiceMusicLayersAppearWithOptionsAndSurviveReplay) {
    auto entry = []() -> Scene<> {
        music("morning");
        page();
        panel({ .rect = { 0, 0, 1, 0.5f } });
        co_await alice("Before the choice");
        panel({ .rect = { 0, 0.5f, 1, 0.5f } });
        co_await choice<Fork>({ { .text = "Answer", .pick = Shrugged {} } },
                              { .musicLayers = { { .stem = "choice", .level = 1.f } } });
        co_await bob("After the choice");
    };

    Director d;
    auto r = d.start(entry);
    ASSERT_TRUE(r.music);
    EXPECT_EQ(*r.music, "morning");
    EXPECT_TRUE(r.musicLayers.empty());
    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(r.musicLayers.empty());
    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    EXPECT_FALSE(r.music);
    ASSERT_EQ(r.musicLayers.size(), 1u);
    EXPECT_EQ(r.musicLayers.front().stem, "choice");
    EXPECT_FLOAT_EQ(r.musicLayers.front().level, 1.f);
    d.choose(0);
    const auto saved = d.position();
    Director replay;
    const auto restored = replay.start(entry, &saved);
    ASSERT_TRUE(restored.music);
    EXPECT_EQ(*restored.music, "morning");
    ASSERT_EQ(restored.musicLayers.size(), 1u);
    EXPECT_EQ(restored.musicLayers.front().stem, "choice");
    EXPECT_FLOAT_EQ(restored.musicLayers.front().level, 1.f);
}

TEST(Director, StopsOnATallPanelBeforeAShorterNeighbor) {
    Director d;
    auto r = d.start([]() -> Scene<> {
        page();
        panel({ .rect = { 0.5f, 0, 0.5f, 1 } });
        panel({ .rect = { 0, 0.3f, 0.5f, 0.2f } });
        co_await alice("Below");
    });

    ASSERT_EQ(r.wait, Wait::CLICK);
    ASSERT_EQ(d.page().panels.size(), 1u);
    EXPECT_TRUE(d.page().panels.front().bubbles.empty());

    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CLICK);
    ASSERT_EQ(d.page().panels.size(), 2u);
    EXPECT_EQ(d.page().panels.back().bubbles.size(), 1u);
    EXPECT_TRUE(d.passedPanels().empty());
}

TEST(Director, ReadsEveryRowOfQueuedPagesBeforeTheNextChapter) {
    const auto entry = []() -> Scene<> {
        co_await chapter({ .title = "First chapter" });
        page();
        panel({ .rect = { 0, 0, 1, 0.5f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f } });
        page();
        panel({ .bg = fullArt });
        co_await alice("First line");
        co_await bob("Second line");
        co_await chapter({ .title = "Second chapter" });
    };
    Director d;
    d.start(entry);

    auto r = d.advance();
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(r.newPage);
    EXPECT_FALSE(r.chapter);
    ASSERT_EQ(d.page().panels.size(), 1u);

    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_FALSE(r.newPage);
    ASSERT_EQ(d.page().panels.size(), 2u);
    EXPECT_EQ(d.page().panels.back().rect.y, 0.5f);

    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(r.newPage);
    EXPECT_FALSE(r.chapter);
    ASSERT_EQ(d.page().panels.size(), 1u);
    EXPECT_EQ(d.page().panels.back().bg, fullArt.id);
    EXPECT_EQ(d.page().panels.back().bubbles.size(), 2u);

    auto position = d.position();
    Director replay;
    r = replay.start(entry, &position);
    EXPECT_FALSE(replay.replayDiverged());
    EXPECT_EQ(replay.page().panels.back().bg, fullArt.id);

    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(r.newPage);
    EXPECT_TRUE(r.chapter);
    EXPECT_TRUE(d.page().chapterTitle);
    EXPECT_TRUE(d.passedPanels().empty());
    EXPECT_TRUE(d.unseenPanels().empty());
    ASSERT_EQ(d.pages().size(), 4u);
    EXPECT_EQ(d.pages()[1].chapter, "First chapter");
    EXPECT_EQ(d.pages()[2].chapter, "First chapter");
    EXPECT_EQ(d.pages()[2].lines.size(), 2u);
    EXPECT_EQ(d.pages()[3].chapter, "Second chapter");
}

TEST(Director, ShowsAScreenUpdateBeforeAnArtOnlyEndingPage) {
    Director d;
    auto r = d.start([]() -> Scene<> {
        page();
        panel({ .rect = { 0, 0, 1, 0.5f } });
        screen({ .title = "One" });
        co_await alice("Look");
        screen({ .title = "Two" });
        page();
        panel({ .bg = fullArt });
        co_await ending({ .title = "End" });
    });

    ASSERT_EQ(r.wait, Wait::CLICK);
    ASSERT_TRUE(d.page().panels.back().screen);
    EXPECT_EQ(d.page().panels.back().screen->title, "One");

    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_FALSE(r.newPage);
    ASSERT_TRUE(d.page().panels.back().screen);
    EXPECT_EQ(d.page().panels.back().screen->title, "Two");

    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(r.newPage);
    EXPECT_EQ(d.page().panels.back().bg, fullArt.id);

    r = d.advance();
    EXPECT_EQ(r.wait, Wait::ENDING);
    EXPECT_EQ(r.ending.title, "End");
    EXPECT_TRUE(d.unseenScreens().empty());
}

TEST(Director, ShowsArtBeforeTheEntrySceneReturns) {
    Director d;
    auto r = d.start([]() -> Scene<> {
        page();
        panel({ .bg = fullArt });
        co_return;
    });
    EXPECT_EQ(r.wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.back().bg, fullArt.id);
    EXPECT_EQ(d.advance().wait, Wait::FINISHED);
}

TEST(Director, ChoiceFiltersHiddenReturnsTokenAndShowsRememberToasts) {
    Director d;
    auto r = clickThrough(d, d.start(story));
    ASSERT_EQ(r.wait, Wait::CHOICE);
    ASSERT_EQ(r.options, (std::vector<AString> { "Налево", "Направо", "Пожать плечами" }));

    r = d.choose(1);   // WentRight: remembered by both
    EXPECT_EQ(r.toasts, (std::vector<AString> { "Алиса это запомнит.", "Боб это запомнит." }));
    EXPECT_EQ(d.page().panels.back().bubbles.back().text, "счёт 42");   // nested scene returned 40 + 2

    r = d.advance();
    EXPECT_EQ(r.wait, Wait::ENDING);
    EXPECT_EQ(r.ending.kind, EndingKind::BAD);
    EXPECT_EQ(r.ending.title, "Право");
}

/// kn::runaway is for the choice right after it: the UI asks the director how many times the button still jumps. It is
/// not in the save: picking the option is an ordinary choice.
TEST(Director, RunawayButtonBelongsToTheNextChoiceOnly) {
    Director d;
    auto r = clickThrough(d, d.start(runawayScene));
    ASSERT_EQ(r.wait, Wait::CHOICE);
    EXPECT_EQ(d.runawayDodges(0), 3);   // «Налево»
    EXPECT_EQ(d.runawayDodges(1), 0);   // «Направо»: a plain button
    EXPECT_EQ(d.runawayDodges(7), 0);
    r = clickThrough(d, d.choose(0));
    ASSERT_EQ(r.wait, Wait::CHOICE);
    EXPECT_EQ(d.runawayDodges(0), 0) << "the second choice has no runaway button";
    EXPECT_EQ(d.position().choices.size(), 1u);
}

TEST(Director, CosmeticChoiceHasNoToast) {
    Director d;
    clickThrough(d, d.start(story));
    auto r = d.choose(2);   // "Пожать плечами" (index among visible options)
    EXPECT_TRUE(r.toasts.empty());
    EXPECT_EQ(clickThrough(d, r).ending.title, "Плечи");
}

TEST(Director, ReplayRestoresTheSamePosition) {
    Director a;
    auto r = clickThrough(a, a.start(story));
    a.choose(0);
    auto saved = a.position();
    ASSERT_EQ(saved.choices.size(), 1u);

    Director b;
    auto restored = b.start(story, &saved);
    EXPECT_FALSE(b.replayDiverged());
    EXPECT_EQ(b.position(), saved);
    EXPECT_EQ(b.page().panels.back().bubbles.back().text, a.page().panels.back().bubbles.back().text);
    EXPECT_TRUE(restored.newPage);
    EXPECT_TRUE(restored.toasts.empty());   // seen before the save
    ASSERT_TRUE(restored.music);
    EXPECT_EQ(*restored.music, "theme");
    EXPECT_EQ(b.advance().ending.title, "Лево");
}

TEST(Director, RecordsPagesForTheHistoryAndJumpsBackToThem) {
    Director a;
    clickThrough(a, a.start(story));
    a.choose(1);
    const auto& pages = a.pages();
    ASSERT_EQ(pages.size(), 3u);   // chapter card, fork page, score page
    EXPECT_TRUE(pages[0].chapterCard);
    EXPECT_EQ(pages[1].chapter, "Глава");
    ASSERT_EQ(pages[1].lines.size(), 3u);
    EXPECT_EQ(pages[1].lines[1].speakerName, "Алиса");
    EXPECT_EQ(pages[2].lines.at(0).text, "счёт 42");

    // jumping to a page = replaying to its start: the page is shown from its first text box
    Director b;
    b.start(story, &pages[1].start);
    EXPECT_FALSE(b.replayDiverged());
    EXPECT_EQ(b.pages().size(), 2u);
    ASSERT_EQ(b.page().panels.size(), 1u);
    ASSERT_EQ(b.page().panels[0].bubbles.size(), 1u);
    EXPECT_EQ(b.page().panels[0].bubbles[0].text, "Развилка.");
}

TEST(Director, ReplayStopsAtAChangedChoice) {
    Position saved { .choices = { { .index = 0, .text = "Старый текст" } }, .steps = 10 };
    Director d;
    auto r = d.start(story, &saved);
    EXPECT_TRUE(d.replayDiverged());
    EXPECT_EQ(r.wait, Wait::CHOICE);   // the player chooses again
}

TEST(Director, StoryErrorsPropagate) {
    Director d;
    d.start(throwing);
    EXPECT_THROW(d.advance(), std::runtime_error);

    Director e;
    EXPECT_THROW(e.start(emptyChoice), std::logic_error);
}

TEST(Director, AdvanceIsRejectedWhenNotWaitingForClick) {
    Director d;
    clickThrough(d, d.start(story));
    EXPECT_THROW(d.advance(), std::logic_error);
    EXPECT_THROW(d.choose(7), std::out_of_range);
}

TEST(Director, ExploreWalksEveryBranch) {
    auto report = explore(story);
    EXPECT_TRUE(report.errors.empty());
    EXPECT_EQ(report.paths, 3u);
    EXPECT_EQ(report.endings, (std::set<AString> { "GOOD:Лево", "BAD:Право", "NORMAL:Плечи" }));
    EXPECT_EQ(report.fellOffEnd, 0u);

    auto broken = explore(throwing);
    ASSERT_EQ(broken.errors.size(), 1u);
    EXPECT_NE(broken.errors[0].find("boom"), AString::NPOS);

    EXPECT_EQ(explore(fallsOff).fellOffEnd, 1u);
}

TEST(Director, SandboxesRegisterThemselves) {
    auto it = sandboxes().find("engine_test_sandbox");
    ASSERT_NE(it, sandboxes().end());
    EXPECT_TRUE(explore(it->second).errors.empty());
}

/// A fresh machine has no extras; an unlock survives the file, and an older file without the key still reads.
TEST(Persist, UnlocksRoundTrip) {
    EXPECT_TRUE(Persist {}.unlocks.empty());
    EXPECT_TRUE(Persist::parse(Persist::serialize(Persist {})).unlocks.empty());
    EXPECT_TRUE(Persist::parse("music_volume 500\nending BAD:Удобная\n").unlocks.empty());

    Persist p;
    p.unlocks = { "tarot" };
    p.endings = { "GOOD:Лево" };
    p.autosave = SaveSlot { .entry = "", .position = { .steps = 3 } };
    auto q = Persist::parse(Persist::serialize(p));
    EXPECT_EQ(q.unlocks, p.unlocks);
    EXPECT_EQ(q.endings, p.endings);
    ASSERT_TRUE(q.autosave);
    EXPECT_EQ(q.autosave->position.steps, 3u);
}

/// An exported file (with its header comment) brings the saves of another machine; the settings stay this machine's;
/// a text that is no save is refused.
TEST(Persist, ImportKeepsLocalSettings) {
    Persist theirs;
    theirs.slots[3] = SaveSlot { .entry = "", .position = { .steps = 7 }, .label = "Глава 2" };
    theirs.endings = { "GOOD:Лево" };
    theirs.unlocks = { "tarot" };
    theirs.seen = { 42 };
    theirs.settings.musicVolume = 0.25f;
    theirs.welcomed = true;

    Persist mine;
    mine.slots[1] = SaveSlot { .position = { .steps = 1 } };
    mine.settings.musicVolume = 0.75f;
    mine.settings.lang = Lang::EN;

    const auto got = mine.imported("# I love Kuni: saves\n" + Persist::serialize(theirs));
    EXPECT_EQ(got.slots, theirs.slots);
    EXPECT_EQ(got.endings, theirs.endings);
    EXPECT_EQ(got.unlocks, theirs.unlocks);
    EXPECT_EQ(got.seen, theirs.seen);
    EXPECT_EQ(got.settings, mine.settings);
    EXPECT_FALSE(got.welcomed);

    EXPECT_THROW((void) mine.imported("hello\nworld\n"), AException);
    EXPECT_THROW((void) mine.imported(Persist::serialize(Persist {})), AException);   // settings only, nothing to bring
    EXPECT_THROW((void) mine.imported("slot abc\n"), AException);
}

/// The skip mode opens with the first ending; the clicks shown survive the file, and an older file reads with none.
TEST(Persist, SeenRoundTrip) {
    EXPECT_FALSE(Persist {}.skipUnlocked());
    EXPECT_TRUE(Persist::parse("music_volume 500\n").seen.empty());
    EXPECT_TRUE(Persist::parse("ending BAD:Удобная\n").skipUnlocked());

    Persist p;
    p.seen = { 0, 1, 0xffffffffffffffffull, 0x1234abcdull };
    EXPECT_EQ(Persist::parse(Persist::serialize(p)).seen, p.seen);
}

/// Two windows of the game on one save (the player's and an aui-remote run): each loaded the file at its start, the
/// later store() must not erase the clicks the other has seen (2026-11-21: skip stopped on a page read in the other
/// window). Only the machine-wide sets are joined; the autosave is the writer's.
TEST(Persist, StoreJoinsWhatAnotherInstanceSaw) {
    Persist mine;
    mine.seen = { 1 };
    mine.autosave = SaveSlot { .position = { .steps = 10 } };

    Persist other;
    other.seen = { 2 };
    other.endings = { "TRUE:Не один" };
    other.achievements = { "optimized_cat" };
    other.unlocks = { "tarot" };
    other.autosave = SaveSlot { .position = { .steps = 99 } };

    mine.join(Persist::parse(Persist::serialize(other)));
    EXPECT_EQ(mine.seen, (std::set<uint64_t> { 1, 2 }));
    EXPECT_EQ(mine.endings, other.endings);
    EXPECT_EQ(mine.achievements, other.achievements);
    EXPECT_EQ(mine.unlocks, other.unlocks);
    EXPECT_EQ(mine.autosave->position.steps, 10u);
}

/// A click is known by what it shows: a line added above it (the origin's line number) doesn't unsee it, other text does.
TEST(Persist, SeenKey) {
    Page page;
    page.panels.push_back({ .bg = "kitchen" });
    page.panels.back().bubbles.push_back({ .speaker = "kuni", .text = "мяу", .origin = "story/a.cpp:10", .seq = 0 });
    const auto key = seenKey(page);

    Page moved = page;
    moved.panels.back().bubbles.back().origin = "story/a.cpp:12";
    EXPECT_EQ(seenKey(moved), key);

    Page other = page;
    other.panels.back().bubbles.back().text = "мур";
    EXPECT_NE(seenKey(other), key);

    Page art = page;   // an art-only panel held for a click of its own after the line
    art.panels.push_back({ .bg = "window" });
    EXPECT_NE(seenKey(art), key);

    Page card { .chapterTitle = AString("Глава 1") };
    EXPECT_NE(seenKey(card), key);
}

namespace {
Scene<> playerDialog() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f } });
    co_await alice("текст перед выбором");
    co_await choice<bool>({ { .text = "ОК", .pick = true } },
                          { .from = ChoiceFrom::PLAYER, .title = "Окно", .prompt = "Добавить?" });
    unlock("extra");
    co_await toMenu();
}
}   // namespace

/// The style of a choice is UI only (the save is the log of indices and texts); unlock() is reported, once, with the step
/// that made it; toMenu() ends the story without an ending and without falling off the end.
TEST(Director, PlayerChoiceStyleUnlockAndToMenu) {
    Director d;
    auto r = d.start(playerDialog);
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_EQ(d.choiceStyle().from, ChoiceFrom::AUTO);
    EXPECT_TRUE(r.unlocks.empty());
    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    EXPECT_EQ(d.choiceStyle().from, ChoiceFrom::PLAYER);
    EXPECT_EQ(d.choiceStyle().title, "Окно");
    EXPECT_EQ(d.choiceStyle().prompt, "Добавить?");
    EXPECT_TRUE(r.unlocks.empty());

    // replay of the save gives the same position whatever the style
    const Position saved = d.position();
    r = d.choose(0);
    EXPECT_EQ(r.unlocks, (std::vector<AString> { "extra" }));
    EXPECT_EQ(r.wait, Wait::MENU);
    EXPECT_EQ(d.position().choices, (std::vector<ChoiceRecord> { { .index = 0, .text = "ОК" } }));
    EXPECT_EQ(saved.choices.size(), 0u);

    Director again;
    const Position finalPos = d.position();
    auto replayed = again.start(playerDialog, &finalPos);
    EXPECT_EQ(replayed.wait, Wait::MENU);

    auto report = explore(playerDialog);
    EXPECT_TRUE(report.errors.empty());
    EXPECT_EQ(report.fellOffEnd, 0u);
}

TEST(Persist, RoundTrip) {
    Persist p;
    p.autosave = SaveSlot { .entry = "sandbox", .position = { .choices = { { .index = 2, .text = "Пожать плечами" } }, .steps = 17 } };
    p.endings = { "BAD:Удобная", "GOOD:Лево" };
    auto q = Persist::parse(Persist::serialize(p));
    ASSERT_TRUE(q.autosave);
    EXPECT_EQ(q.autosave->entry, "sandbox");
    EXPECT_EQ(q.autosave->position, p.autosave->position);
    EXPECT_EQ(q.endings, p.endings);
}

/// The game saves itself at the start of every chapter, in a list of its own (the manual slots stay free).
TEST(Persist, ChapterSavesRoundTrip) {
    Persist p;
    p.chapterSaves.push_back({ "Глава 1. Дождь", SaveSlot { .entry = "", .position = { .steps = 4 } } });
    p.chapterSaves.push_back({ "🌙 IV. Вторая", SaveSlot { .entry = "", .position = { .choices = { { .index = 1, .text = "Б" } }, .steps = 90 } } });
    p.slots[1] = SaveSlot { .entry = "", .position = { .steps = 2 } };
    auto q = Persist::parse(Persist::serialize(p));
    EXPECT_EQ(q.chapterSaves, p.chapterSaves);
    EXPECT_EQ(q.slots, p.slots);
    EXPECT_FALSE(q.autosave);
}

TEST(Persist, SlotsAndSettings) {
    Persist p;
    p.slots[3] = SaveSlot { .entry = "", .position = { .choices = { { .index = 1, .text = "Б" } }, .steps = 5 },
                            .time = 1793949000, .label = "Глава 1 · стр. 2" };
    p.slots[12] = SaveSlot { .entry = "x", .position = { .steps = 1 } };
    p.settings = { .musicVolume = 0.3f, .soundVolume = 1.f };
    auto q = Persist::parse(Persist::serialize(p));
    EXPECT_FALSE(q.autosave);
    EXPECT_EQ(q.slots, p.slots);
    EXPECT_EQ(q.settings, p.settings);
}

TEST(Persist, Welcomed) {
    EXPECT_FALSE(Persist::parse(Persist::serialize(Persist {})).welcomed);   // a fresh machine sees the first launch
    EXPECT_TRUE(Persist::parse(Persist::serialize(Persist { .welcomed = true })).welcomed);
}

TEST(Persist, OldFormatIsTheAutosave) {
    auto q = Persist::parse("entry \nsteps 9\nchoice 0 Напечатать «привет»\nending NORMAL:Демо\n");
    ASSERT_TRUE(q.autosave);
    EXPECT_EQ(q.autosave->position.steps, 9u);
    ASSERT_EQ(q.autosave->position.choices.size(), 1u);
    EXPECT_EQ(q.autosave->position.choices[0].text, "Напечатать «привет»");
    EXPECT_TRUE(q.slots.empty());
    EXPECT_EQ(q.endings.size(), 1u);
}

namespace {
/// «already in the menu?»: the announcement window is shown only when it is not
Scene<> announceOnce() {
    page();
    co_await alice("готово");
    if (!unlocked("extra")) {
        co_await choice<bool>({ { .text = "ОК", .pick = true } }, { .from = ChoiceFrom::PLAYER, .title = "Окно" });
        unlock("extra");
    }
    co_await alice("дальше");
    co_await toMenu();
}
}   // namespace

/// unlocked() asks the game window, and its answer goes into the save: a save made before the extra was opened replays
/// the same path (the window and its «ОК») after it was opened, instead of feeding «ОК» to the next choice.
TEST(Director, UnlockedIsRecordedLikeADraw) {
    Director first;   // no source: «no», the window is shown
    auto r = first.start(announceOnce);
    r = first.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    first.choose(0);
    const Position saved = first.position();
    ASSERT_EQ(saved.choices.size(), 2u);
    EXPECT_EQ(saved.choices[0].text, "🔓extra");
    EXPECT_EQ(saved.choices[0].index, 0u);

    Director replay;   // the extra is open by now, the save still walks through the window
    replay.setUnlockedSource([](const AString&) { return true; });
    replay.start(announceOnce, &saved);
    EXPECT_FALSE(replay.replayDiverged());
    EXPECT_EQ(replay.position(), saved);

    Director fresh;   // a new playthrough with the extra open: no window
    fresh.setUnlockedSource([](const AString& id) { return id == "extra"; });
    r = fresh.start(announceOnce);
    r = fresh.advance();
    EXPECT_EQ(r.wait, Wait::CLICK);
    EXPECT_EQ(fresh.page().panels.back().bubbles.back().text, "дальше");
}

namespace {
Scene<> optionalNudityPage() {
    page();
    co_await alice("before");
    if (nudityEnabled()) {
        page();
        co_await alice("card");
    }
    page();
    co_await alice("after");
}
}   // namespace

TEST(Director, NuditySettingDoesNotMoveSavedPosition) {
    const bool previous = res::extrasEnabled();
    AUI_DEFER { res::setExtras(previous); };
    for (const bool enabled : { false, true }) {
        res::setExtras(enabled);
        Director first;
        first.start(optionalNudityPage);
        first.advance();
        if (enabled) first.advance();
        const auto saved = first.position();
        ASSERT_EQ(first.page().panels.back().bubbles.back().text, "after");

        res::setExtras(!enabled);
        Director replay;
        replay.start(optionalNudityPage, &saved);
        EXPECT_FALSE(replay.replayDiverged());
        EXPECT_EQ(replay.position(), saved);
        EXPECT_EQ(replay.page().panels.back().bubbles.back().text, "after");
    }
}

namespace {
Scene<> pickOnce() {
    page();
    co_await alice("до");
    co_await choice<bool>({ { .text = "да", .pick = true }, { .text = "нет", .pick = false } });
    co_await alice("после");
    co_await toMenu();
}
}   // namespace

/// An unlocked() answer the story no longer asks for (story::died() asked a few before events/KuniDies.cpp): a save that
/// has one still loads to where it was made, in the middle of the log and at its end.
TEST(Director, DroppedUnlockedAnswersAreSkipped) {
    const Position saved {
        .choices = { { .index = 0, .text = "🔓death_wrong" }, { .index = 1, .text = "нет" }, { .index = 1, .text = "🔓death_forget" } },
        .steps = 2,
    };
    Director replay;
    replay.start(pickOnce, &saved);
    EXPECT_FALSE(replay.replayDiverged());
    EXPECT_EQ(replay.page().panels.back().bubbles.back().text, "после");
}

namespace {

KN_IMAGE_DIR("wear");
KN_IMAGE(both);
KN_IMAGE(both_pink);
KN_IMAGE(both_conf);
KN_IMAGE(both_conf_pink);
KN_IMAGE(conf_only);
KN_IMAGE(conf_only_conf);
KN_IMAGE(pink_only);
KN_IMAGE(pink_only_pink);
KN_IMAGE(plain);

bool gWardrobeDone = false;

Scene<> wardrobeStory() {
    const auto shows = [](const Image& image) {
        page();
        panel({ .bg = image });
        return Director::current().page().panels.back().bg;
    };
    EXPECT_EQ(shows(both), "wear/both");   // nothing worn yet
    wear("_pink");
    EXPECT_EQ(shows(both), "wear/both_pink");
    EXPECT_EQ(shows(plain), "wear/plain");   // no twin: the picture itself
    wear("_conf");
    EXPECT_EQ(shows(both), "wear/both_conf_pink");    // fullest first
    EXPECT_EQ(shows(conf_only), "wear/conf_only_conf");
    EXPECT_EQ(shows(pink_only), "wear/pink_only_pink");
    EXPECT_EQ(shows(both_pink), "wear/both_pink");    // named on purpose: as named
    retheme({ .from = "calm", .to = "cheeky" });
    music("calm");
    EXPECT_EQ(Director::current().music(), "cheeky");
    gWardrobeDone = true;
    co_await alice("конец");
}

}   // namespace

/// kn::wear: every picture is shown as its fullest worn twin that exists; kn::retheme swaps a track; both start clean.
TEST(Director, WornTwinsAndRethemedMusic) {
    Director d;
    d.start(wardrobeStory);
    EXPECT_TRUE(gWardrobeDone);
    EXPECT_FALSE(wearing("_pink"));   // outside a story: nothing worn, wear() does nothing
}

namespace {

Scene<> ticTacToeStory() {
    page();
    panel({});
    co_await alice("сыграем?");
    minigame(true, "Крестики-нолики", MinigameBy::KUNI);
    page();
    const auto outcome = co_await ticTacToe({ .opponent = "bob", .player = "alice" });
    minigame(false);
    page();
    panel({});
    co_await alice(outcome == ttt::Outcome::DRAW ? "ничья" : outcome == ttt::Outcome::KUNI_WON ? "выиграла" : "проиграла");
}

}   // namespace

/// kn::ticTacToe: one choice per kn::ttt::Outcome (in its order: the UI chooses `size_t(outcome)`), and its text-less page
/// is a page of the history log (Kuni's card of a minigame, MinigameBy::KUNI), not lost because its only wait is a choice.
TEST(Director, TicTacToeIsOneChoiceOnAMinigamePageOfItsOwn) {
    Director d;
    auto r = d.start(ticTacToeStory);
    ASSERT_EQ(r.wait, Wait::CLICK);
    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    ASSERT_TRUE(d.choiceStyle().ticTacToe);
    EXPECT_EQ(d.choiceStyle().ticTacToe->games, 3u);
    EXPECT_EQ(d.options().size(), 3u);   // won, lost, drawn
    EXPECT_TRUE(d.page().panels.empty());
    ASSERT_EQ(d.pages().size(), 2u);
    EXPECT_FALSE(d.pages()[0].minigame);
    EXPECT_TRUE(d.pages()[1].minigame);
    EXPECT_EQ(d.pages()[1].minigameTitle, "Крестики-нолики");
    EXPECT_EQ(d.pages()[1].minigameBy, MinigameBy::KUNI);

    r = d.choose(size_t(ttt::Outcome::DRAW));
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.back().bubbles.back().text, "ничья");
    ASSERT_EQ(d.pages().size(), 3u);
    EXPECT_FALSE(d.pages()[2].minigame);

    // the save holds only the outcome
    Director again;
    const Position saved = d.position();
    again.start(ticTacToeStory, &saved);
    EXPECT_FALSE(again.replayDiverged());
    EXPECT_EQ(again.page().panels.back().bubbles.back().text, "ничья");
}

namespace {

Scene<> wipeStory() {
    page();
    panel({});
    fog({ 0.1f, 0.1f, 0.3f, 0.5f });
    co_await alice("зеркало запотело");
    co_await interact(gesture::Wipe {}, "протереть зеркало");
    co_await alice("кто там?");
}

}   // namespace

/// kn::interact: a choice of one option on the panel it is made on, the fog of a Wipe is there from the panel's first
/// line and is gone once it is made; the save replays it like any choice.
TEST(Director, InteractIsAChoiceOfOneThatWipesTheFog) {
    Director d;
    auto r = d.start(wipeStory);
    ASSERT_EQ(r.wait, Wait::CLICK);
    ASSERT_TRUE(d.page().panels.back().fog);
    EXPECT_FALSE(d.page().panels.back().fog->wiped);
    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    ASSERT_TRUE(d.choiceStyle().interact);
    EXPECT_TRUE(std::holds_alternative<gesture::Wipe>(d.choiceStyle().interact->gesture));
    EXPECT_EQ(d.choiceStyle().interact->panel, 0u);
    EXPECT_EQ(d.options().size(), 1u);
    EXPECT_FALSE(d.page().panels.back().fog->wiped);

    r = d.choose(0);
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_TRUE(d.page().panels.back().fog->wiped);
    EXPECT_EQ(d.page().panels.back().bubbles.back().text, "кто там?");

    Director again;
    const Position saved = d.position();
    again.start(wipeStory, &saved);
    EXPECT_FALSE(again.replayDiverged());
    EXPECT_TRUE(again.page().panels.back().fog->wiped);
}

namespace {
enum class Jab { MEMORY, ELBOW, TABLE };
Scene<> findStory() {
    page();
    panel({});
    co_await alice("где сахарница?");
    const auto jab = co_await choice<Jab>({
        { .text = "память", .pick = Jab::MEMORY },
        { .text = "под локтем", .pick = Jab::ELBOW, .gesture = gesture::Find { .zone = { 0.5f, 0.5f, 0.1f, 0.1f } } },
        { .text = "на стол", .pick = Jab::TABLE },
    }, { .prompt = "Найдите сахарницу" });
    co_await alice(jab == Jab::ELBOW ? "нашёл" : "не нашёл");
}
}   // namespace

/// Option::gesture: one option of an ordinary choice is made by a gesture on the panel, the others stay buttons; the
/// gesture knows which shown option it picks, and the save replays it like any.
TEST(Director, AGestureCanBeOneOptionOfAChoice) {
    Director d;
    d.start(findStory);
    auto r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    ASSERT_EQ(d.options().size(), 3u);
    ASSERT_TRUE(d.choiceStyle().interact);
    EXPECT_TRUE(std::holds_alternative<gesture::Find>(d.choiceStyle().interact->gesture));
    EXPECT_EQ(d.choiceStyle().interact->option, 1u);
    EXPECT_EQ(d.choiceStyle().prompt, "Найдите сахарницу");
    r = d.choose(d.choiceStyle().interact->option);
    EXPECT_EQ(d.page().panels.back().bubbles.back().text, "нашёл");

    Director again;
    const Position saved = d.position();
    again.start(findStory, &saved);
    EXPECT_FALSE(again.replayDiverged());
    EXPECT_EQ(again.page().panels.back().bubbles.back().text, "нашёл");
}

namespace {
const Image earBase { "test/ear" };
const Image earLean { "test/ear_lean" };
const Image earBliss { "test/ear_bliss" };

Scene<> rubStory() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = earBase });   // a frame, not the whole page: on one its lines go up at once
    co_await alice("чешешь?");
    co_await interact(gesture::Rub { .zone = { 0.4f, 0.4f, 0.2f, 0.2f }, .frames = { earLean, earBliss } }, "почесать");
    co_await alice("мрр");
}
}   // namespace

/// A Rub's last frame stays the panel's art once it is made: her eyes stay shut for the line after it, in a replay too.
TEST(Director, RubLeavesItsLastFrameOnThePanel) {
    Director d;
    auto r = d.start(rubStory);
    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    ASSERT_TRUE(d.choiceStyle().interact);
    EXPECT_EQ(d.page().panels.back().bg, "test/ear");
    r = d.choose(0);
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.back().bg, "test/ear_bliss");

    Director again;
    const Position saved = d.position();
    again.start(rubStory, &saved);
    EXPECT_FALSE(again.replayDiverged());
    EXPECT_EQ(again.page().panels.back().bg, "test/ear_bliss");
}

namespace {
const Image lever { "test/lever" };
const Image leverDown { "test/lever_down" };
const Image lockTurned { "test/lock_turned" };
const Image stirFrame { "test/tea_n" };

/// The lever pulled, then the key in the lock half turned, then the tea stirred.
Scene<> dragAndKeyStory() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = lever });
    co_await alice("тянем?");
    co_await interact(gesture::Drag { .zone = { 0.6f, 0.4f, 0.1f, 0.1f }, .along = { 0, 0.2f }, .frames = { leverDown } }, "потянуть");
    co_await alice("unsat");
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = lever });
    co_await alice("ключ");
    co_await interact(gesture::Stir { .zone = { 0.4f, 0.4f, 0.2f, 0.2f }, .turns = 0.5f, .frames = { lockTurned } }, "провернуть");
    co_await alice("открыто");
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = lever });
    co_await alice("чай");
    co_await interact(gesture::Stir { .zone = { 0.4f, 0.4f, 0.2f, 0.2f }, .frames = { stirFrame } }, "размешать");
    co_await alice("размешан");
}
}   // namespace

/// A Drag's last frame stays like a Rub's (the lever stays down), and so does a key's: a Stir of under a turn. The tea's
/// frames are where the spoon is, they do not stay.
TEST(Director, DragAndKeyLeaveTheirLastFrameTheTeaDoesNot) {
    Director d;
    d.start(dragAndKeyStory);
    ASSERT_EQ(d.advance().wait, Wait::CHOICE);
    ASSERT_EQ(d.choose(0).wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.back().bg, "test/lever_down");
    d.advance();
    ASSERT_EQ(d.advance().wait, Wait::CHOICE);
    ASSERT_EQ(d.choose(0).wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.back().bg, "test/lock_turned");
    d.advance();
    ASSERT_EQ(d.advance().wait, Wait::CHOICE);
    ASSERT_EQ(d.choose(0).wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.back().bg, "test/lever");
}

namespace {
Scene<> wipeWithoutFog() {
    page();
    panel({});
    co_await alice("что вытирать?");
    co_await interact(gesture::Wipe {}, "протереть");
}
}   // namespace

/// A Wipe needs a kn::fog to wipe: without one it is a mistake of the story, not a gesture that can never be made.
TEST(Director, WipeWithoutFogIsAnError) {
    Director d;
    d.start(wipeWithoutFog);
    EXPECT_THROW(d.advance(), std::logic_error);
}

namespace {

Scene<> raceStory() {
    page();
    panel({});
    co_await alice("погоняем?");
    minigame(true, "Гонка", MinigameBy::KUNI);
    page();
    const auto r = co_await race({ .title = "Space Kart" });
    minigame(false);
    page();
    panel({});
    co_await alice("{} кадров, {}"_format(r.frames, r.first ? "первая" : "не первая"));
}

}   // namespace

/// kn::race: one choice whose index is the result (kn::kart::encode, any number past its one option), on a minigame page
/// of its own; the save keeps the frames and the place without racing again.
TEST(Director, RaceResultIsTheIndexOfItsOneChoice) {
    Director d;
    auto r = d.start(raceStory);
    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    ASSERT_TRUE(d.choiceStyle().race);
    EXPECT_TRUE(d.choiceStyle().fullScreen());
    EXPECT_EQ(d.options().size(), 1u);
    EXPECT_TRUE(d.page().panels.empty());
    ASSERT_EQ(d.pages().size(), 2u);
    EXPECT_TRUE(d.pages()[1].minigame);

    r = d.choose(kart::encode({ .first = true, .frames = 7342 }));
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.back().bubbles.back().text, "7342 кадров, первая");

    Director again;
    const Position saved = d.position();
    again.start(raceStory, &saved);
    EXPECT_FALSE(again.replayDiverged());
    EXPECT_EQ(again.page().panels.back().bubbles.back().text, "7342 кадров, первая");
}

namespace {

Scene<> creditsStory() {
    page();
    panel({});
    co_await alice("конец");
    page();
    co_await credits({ .music = "ending", .lines = { { .text = "Alice", .kind = CreditsKind::TITLE }, { .text = "Bob" } } });
    page();
    panel({});
    co_await alice("после титров");
}

}   // namespace

/// kn::credits: one choice of one option on an empty page of its own, its song starts with it; the save passes it.
TEST(Director, CreditsAreOneChoiceThatStartsTheirSong) {
    Director d;
    auto r = d.start(creditsStory);
    r = d.advance();
    ASSERT_EQ(r.wait, Wait::CHOICE);
    ASSERT_TRUE(d.choiceStyle().credits);
    EXPECT_TRUE(d.choiceStyle().fullScreen());
    EXPECT_EQ(d.choiceStyle().credits->lines.size(), 2u);
    EXPECT_EQ(d.options().size(), 1u);
    EXPECT_TRUE(d.page().panels.empty());
    EXPECT_EQ(d.music(), "ending");

    r = d.choose(0);
    ASSERT_EQ(r.wait, Wait::CLICK);
    EXPECT_EQ(d.page().panels.back().bubbles.back().text, "после титров");

    Director again;
    const Position saved = d.position();
    again.start(creditsStory, &saved);
    EXPECT_FALSE(again.replayDiverged());
    EXPECT_EQ(again.page().panels.back().bubbles.back().text, "после титров");
}

namespace {
/// Its stamp is wiped on destruction (a volatile store, so the optimizer keeps it): a lambda that reads a closure
/// already gone sees no stamp — or the garbage the stack got since, which is not the stamp either.
struct Liveness {
    static constexpr std::uint64_t STAMP = 0x6b756e695f6b756eull;
    std::uint64_t stamp = STAMP;
    ~Liveness() { *static_cast<volatile std::uint64_t*>(&stamp) = 0; }
    bool alive() const { return *static_cast<const volatile std::uint64_t*>(&stamp) == STAMP; }
};

Scene<> coroutineBranch(bool& seenAlive) {
    co_await match(Fork { WentLeft {} },
                   [&seenAlive, l = Liveness {}](WentLeft) -> Scene<> {
                       co_await alice("в ветке");
                       seenAlive = l.alive();
                   },
                   [](WentRight) { return fallsOff(); },
                   [](Shrugged) { return fallsOff(); });
}
}   // namespace

// inv1Diary: a capturing coroutine lambda in match() read ch1 through a dead closure (segfault in RelWithDebInfo CI)
TEST(Director, MatchKeepsACoroutineLambdaAliveUntilItsSceneEnds) {
    bool seenAlive = false;
    Director d;
    clickThrough(d, d.start([&] { return coroutineBranch(seenAlive); }));
    EXPECT_TRUE(seenAlive) << "the overload set died with match()'s full expression, before its scene ran";
}


namespace {
/// A story edited after the chapter save: the options swapped places and a page grew a click before the second chapter.
Scene<> editedTwoChapters() {
    co_await chapter({ .title = "Глава 1" });
    co_await alice("раз");
    co_await alice("вставили позже");
    co_await choice<Shrugged>({
        { .text = "Новый вариант", .pick = Shrugged {} },
        { .text = "Налево", .pick = Shrugged {} },
    });
    co_await alice("два");
    co_await choice<Shrugged>({
        { .text = "Выбор, которого не было", .pick = Shrugged {} },
        { .text = "Второй", .pick = Shrugged {} },
    });
    co_await chapter({ .title = "Глава 2. Вторая" });
    co_await bob("тут");
}
}   // namespace

/// «К началу главы» lands on the card of that chapter, not on the click count the save was written with.
TEST(Director, ChapterSaveSurvivesStoryEdits) {
    // written when a choice since cut came first, «Налево» was the first option, there was no choice after «два»
    // and the card was the 4th click
    const Position saved { .choices = { { .index = 1, .text = "Вырезанный" }, { .index = 0, .text = "Налево" } }, .steps = 3 };
    Director d;
    auto r = d.startAtChapter(editedTwoChapters, saved, "Глава 2. Вторая");
    EXPECT_FALSE(d.replayDiverged());
    ASSERT_EQ(r.wait, Wait::CLICK);
    ASSERT_TRUE(d.page().chapterTitle);
    EXPECT_EQ(*d.page().chapterTitle, "Глава 2. Вторая");
    ASSERT_EQ(d.position().choices.size(), 2u);
    EXPECT_EQ(d.position().choices[0].index, 1u) << "the choice follows its text to its new place";
    EXPECT_EQ(d.position().choices[1].text, "Выбор, которого не было") << "a new choice takes its first option";
}

/// A plain save follows a moved option by its text too.
TEST(Director, ReplayFindsMovedOption) {
    const Position saved { .choices = { { .index = 0, .text = "Налево" } }, .steps = 5 };
    Director d;
    auto r = d.start(editedTwoChapters, &saved);
    ASSERT_GE(d.position().choices.size(), 1u);
    EXPECT_EQ(d.position().choices[0].index, 1u);
    EXPECT_EQ(r.wait, Wait::CHOICE) << "a plain save stops at the new choice: the player answers it";
}

/// A chapter renumbered since the save is found by its name.
TEST(Director, ChapterSaveFindsRenumberedChapter) {
    EXPECT_EQ(chapterName("Глава 5. Свадьба"), "Свадьба");
    EXPECT_EQ(chapterName("🌙 II. чем я могу вам помочь"), "🌙 II. чем я могу вам помочь");
    const Position saved { .choices = { { .index = 0, .text = "Налево" } }, .steps = 3 };
    Director d;
    d.startAtChapter(editedTwoChapters, saved, "Глава 5. Вторая");
    EXPECT_FALSE(d.replayDiverged());
    ASSERT_TRUE(d.page().chapterTitle);
    EXPECT_EQ(*d.page().chapterTitle, "Глава 2. Вторая");
    Director e;
    e.startAtChapter(editedTwoChapters, saved, "Глава 2. Нет такой");
    EXPECT_TRUE(e.replayDiverged()) << "no such chapter: the window falls back to the plain replay";
}

namespace {
Scene<> doomedRoute() {
    co_await alice("ещё можно всё исправить");
    doom();
    co_await alice("уже нет");
    co_await alice("до конца");
}
}   // namespace

/// doom() is the playthrough's: it holds from the call to the end, replay restores it, a new game forgets it.
TEST(Director, DoomHoldsTillANewGame) {
    Director d;
    d.start(doomedRoute);
    EXPECT_FALSE(d.doomed()) << "before the call";
    d.advance();
    EXPECT_TRUE(d.doomed());
    d.advance();
    EXPECT_TRUE(d.doomed()) << "to the end";
    const auto saved = d.position();
    Director e;
    e.start(doomedRoute, &saved);
    EXPECT_TRUE(e.doomed()) << "a load replays it";
    d.start(doomedRoute);
    EXPECT_FALSE(d.doomed()) << "a new game does not keep it";
}

namespace {
Scene<> horrorChapter() {
    co_await chapter({ .title = "Глава 1" });
    pov(Pov::KUNI);
    co_await alice("её страница в обычной главе");
    co_await chapter({ .title = "⚠ Тёмная", .pov = Pov::KUNI, .horror = true });
    co_await alice("её страница");
    pov(Pov::PAPIK);
    co_await alice("его день");
    pov(Pov::KUNI);
    co_await alice("снова она");
    co_await chapter({ .title = "Глава 2", .pov = Pov::KUNI });
    co_await alice("после");
}
}   // namespace

/// Director::kuniInHorror: only her pages of a horror chapter, not his days in it, not her pages elsewhere.
TEST(Director, KuniInHorrorIsHerPagesOfIt) {
    Director d;
    auto step = d.start(horrorChapter);
    std::vector<std::pair<std::string, bool>> seen;
    for (; step.wait == Wait::CLICK; step = d.advance()) {
        if (d.page().panels.empty() || d.page().panels.back().bubbles.empty()) continue;   // a chapter card
        seen.emplace_back(d.page().panels.back().bubbles.back().text.toStdString(), d.kuniInHorror());
    }
    const std::vector<std::pair<std::string, bool>> expected {
        { "её страница в обычной главе", false }, { "её страница", true }, { "его день", false }, { "снова она", true }, { "после", false },
    };
    EXPECT_EQ(seen, expected);
}

/// Both loops of the game menu are in the game's data: a missing one would leave the menu silent.
TEST(Director, PauseThemeMusicIsThere) {
    for (const AString id : { AString(ui::CALM_PAUSE.music), AString(ui::BLOODY_PAUSE.music) }) {
        EXPECT_TRUE(musicLength(id)) << id;
    }
}

// `--edit` writes a drag of a panel made by a helper at the helper's call: a Retouch there reframes the panel of that
// call (kn/edit/SourceEdit.h), and the panel knows the chain of calls that made it (kn/edit/Callers.h).
namespace {
int gAwaitLine = 0;
int gPlainLine = 0;

Scene<> twoPanels() {
    panel({ .rect = { 0, 0, 1, 0.5f }, .zoom = 1.5f });
    co_await narrate("a");
    panel({ .rect = { 0, 0.5f, 1, 0.5f } });
    co_await narrate("x");
}

void plainPanel(float y) { panel({ .rect = { 0, y, 1, 0.5f } }); }

Scene<> retouchedStory() {
    page();
    gAwaitLine = __LINE__; co_await twoPanels().retouch({ .panel = 1, .focus = Point { 0.2f, 0.3f }, .zoom = 2.f });
    page();
    gPlainLine = __LINE__; plainPanel(0.5f); retouch({ .zoom = 3.f });
    co_await narrate("y");
}
}   // namespace

TEST(Director, RetouchReframesThePanelOfItsCall) {
    Director d;
    d.start(retouchedStory);
    d.advance();
    ASSERT_EQ(d.page().panels.size(), 2u);
    const auto& untouched = d.page().panels[0];
    EXPECT_FLOAT_EQ(untouched.zoom, 1.5f);
    EXPECT_TRUE(untouched.retouchOrigin.empty());
    const auto& framed = d.page().panels[1];
    EXPECT_EQ(framed.sceneOrdinal, 1);
    EXPECT_FLOAT_EQ(framed.zoom, 2.f);
    EXPECT_FLOAT_EQ(framed.focus.x, 0.2f);
    EXPECT_FLOAT_EQ(framed.story.zoom, 1.f) << "the story value stays what the panel() line gave";
    EXPECT_TRUE(framed.retouchOrigin.contains("DirectorTest.cpp:")) << framed.retouchOrigin;

    d.advance();
    ASSERT_EQ(d.page().panels.size(), 1u);
    EXPECT_FLOAT_EQ(d.page().panels[0].zoom, 3.f);
    EXPECT_FLOAT_EQ(d.page().panels[0].story.zoom, 1.f);
}

TEST(Director, PanelKnowsTheCallsThatMadeIt) {
    kn::edit::recordCallers(true);
    AUI_DEFER { kn::edit::recordCallers(false); };
    Director d;
    d.start(retouchedStory);
    d.advance();
    const auto awaited = kn::edit::callersOf(d.page().panels[1].callers, kn::edit::repositoryRoot());
    ASSERT_FALSE(awaited.empty());
    EXPECT_TRUE(awaited.front().awaited);
    EXPECT_EQ(awaited.front().file, "engine/tests/DirectorTest.cpp");
    EXPECT_EQ(awaited.front().line, gAwaitLine);

    d.advance();
    const auto plain = kn::edit::callersOf(d.page().panels[0].callers, kn::edit::repositoryRoot());
    ASSERT_FALSE(plain.empty());
    EXPECT_FALSE(plain.front().awaited);
    EXPECT_EQ(plain.front().callee, "plainPanel");
    EXPECT_EQ(plain.front().file, "engine/tests/DirectorTest.cpp");
    EXPECT_EQ(plain.front().line, gPlainLine);
    ASSERT_EQ(plain.size(), 1u) << "the root scene was awaited by nobody: " << plain.back().where() << " " << plain.back().callee;
}
