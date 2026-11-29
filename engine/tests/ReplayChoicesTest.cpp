// Reconstructing the choice history when a save is loaded (docs/ANALYTICS.md). A choice is recorded live when the
// player makes it; a load replays the save headless (mReplaying), so the choices made in an earlier launch (or before
// the statistics existed) never reach the session. The Director remembers the real VN choices it replayed
// (Director::replayedChoices), and StatsClient::reconstructChoices puts them back into a session that has none yet, so
// a loaded-and-continued playthrough carries its whole choice history and is never double-counted.
#include <gtest/gtest.h>

#include "kn/Director.h"
#include "kn/Paths.h"
#include "kn/Stats.h"
#include "kn/StatsClient.h"

using namespace kn;
using namespace std::chrono_literals;

namespace {

struct A {};
struct B {};
struct C {};
using Pick = std::variant<A, B, C>;

/// Two real choices on two chapters, a one-option choice between them (not a VN choice the statistics count), then a
/// plain click to save on and an ending.
Scene<> tale() {
    co_await chapter({ .title = "Глава 1. Старт", .subtitle = "тест" });
    page();
    panel({});
    co_await narrate("Первый вопрос.");
    co_await choice<Pick>({
        { .text = "Левее", .pick = A {} },
        { .text = "Правее", .pick = B {} },
    });
    co_await choice<Pick>({ { .text = "Единственный", .pick = A {} } });   // one option: filtered out

    co_await chapter({ .title = "Глава 2. Дальше", .subtitle = "тест" });
    page();
    panel({});
    co_await narrate("Второй вопрос.");
    co_await choice<Pick>({
        { .text = "Да", .pick = A {} },
        { .text = "Нет", .pick = B {} },
        { .text = "Молчать", .pick = C {} },
    });

    page();
    panel({});
    co_await narrate("Почти финал.");   // the click a save can be made on, with all three choices behind it
    co_await ending({ .kind = EndingKind::NORMAL, .title = "Конец" });
}

/// Plays `tale` live, taking the given option at each choice, and returns the save position at the «Почти финал.» click.
Position playTo(const std::vector<size_t>& picks) {
    Director d;
    auto r = d.start(&tale);
    size_t choice = 0;
    for (int guard = 0; guard < 10'000; ++guard) {
        if (r.wait == Wait::CLICK) {
            if (!d.page().panels.empty() && !d.page().panels.back().bubbles.empty() &&
                d.page().panels.back().bubbles.back().text == "Почти финал.") {
                return d.position();
            }
            r = d.advance();
        } else if (r.wait == Wait::CHOICE) {
            r = d.choose(choice < picks.size() ? picks[choice++] : 0);
        } else {
            break;
        }
    }
    ADD_FAILURE() << "the tale did not reach «Почти финал.»";
    return {};
}

AVector<stats::ChoiceEvent> asEvents(const Director& d) {
    AVector<stats::ChoiceEvent> out;
    for (const auto& c : d.replayedChoices()) {
        out.push_back(stats::ChoiceEvent { .chapter = c.chapter,
                                           .prompt = c.prompt,
                                           .option = c.option,
                                           .options = { c.options.begin(), c.options.end() },
                                           .decideS = 0 });
    }
    return out;
}

}   // namespace

// The Director remembers the real VN choices it replayed, with the chapter, the prompt (the last line before the
// choice), the option picked and every option — the one-option choice between them left out, as noteChoiceShown()
// leaves it out live.
TEST(ReplayChoices, DirectorRemembersTheReplayedVnChoices) {
    const auto save = playTo({ 0, 0, 1 });   // Левее, the only option, Нет

    Director d;
    d.start(&tale, &save);
    EXPECT_FALSE(d.replayDiverged());
    const auto& replayed = d.replayedChoices();
    ASSERT_EQ(replayed.size(), 2u) << "the one-option choice must not be counted";

    EXPECT_EQ(replayed[0].chapter, "Глава 1. Старт");
    EXPECT_EQ(replayed[0].prompt, "Первый вопрос.");
    EXPECT_EQ(replayed[0].option, "Левее");
    EXPECT_EQ(replayed[0].options, (std::vector<AString> { "Левее", "Правее" }));

    EXPECT_EQ(replayed[1].chapter, "Глава 2. Дальше");
    EXPECT_EQ(replayed[1].prompt, "Второй вопрос.");
    EXPECT_EQ(replayed[1].option, "Нет");
    EXPECT_EQ(replayed[1].options, (std::vector<AString> { "Да", "Нет", "Молчать" }));

    // a fresh start (a new game, not a load) replays nothing
    Director fresh;
    fresh.start(&tale);
    EXPECT_TRUE(fresh.replayedChoices().empty());
}

// Loading a save into a fresh/empty stats session fills the session with those choices; the stored and the sent JSON
// then carry them.
TEST(ReplayChoices, LoadingFillsAnEmptySessionAndStoresIt) {
    const auto save = playTo({ 0, 0, 2 });   // Левее, the only option, Молчать
    Director d;
    d.start(&tale, &save);
    const auto events = asEvents(d);
    ASSERT_EQ(events.size(), 2u);

    const APath dir = APath::getDefaultPath(APath::TEMP).file("kn-replay-test-" + stats::uuid4());
    dir.makeDirs();
    const auto now = StatsClient::Clock::now();
    const AString id = "aaaaaaaa-0000-4000-8000-000000000001";
    {
        auto client = std::make_shared<StatsClient>(StatsClient::Config { .dir = dir, .installId = "machine", .build = "test" });
        client->enter(id, now);   // a load of a save whose session file is gone: an empty log with its id
        ASSERT_EQ(client->sessionId(), id);
        ASSERT_TRUE(client->log().session()->events.empty());

        client->reconstructChoices(events, now);
        const auto& session = *client->log().session();
        ASSERT_EQ(session.events.size(), 2u);
        const auto* first = std::get_if<stats::ChoiceEvent>(&session.events[0].data);
        const auto* second = std::get_if<stats::ChoiceEvent>(&session.events[1].data);
        ASSERT_TRUE(first);
        ASSERT_TRUE(second);
        EXPECT_EQ(first->chapter, "Глава 1. Старт");
        EXPECT_EQ(first->option, "Левее");
        EXPECT_EQ(second->chapter, "Глава 2. Дальше");
        EXPECT_EQ(second->option, "Молчать");
        EXPECT_EQ(second->options, (AVector<AString> { "Да", "Нет", "Молчать" }));

        // a second reconstruction of the same session must not double the choices
        client->reconstructChoices(events, now);
        EXPECT_EQ(client->log().session()->events.size(), 2u);

        client->store();
    }
    // stored: the session on disk comes back with the two choices
    const auto stored = stats::sessionFromJson(readTextFile(dir.file("sessions").file(id + ".json")));
    ASSERT_TRUE(stored);
    EXPECT_EQ(stored->events.size(), 2u);
    // sent: the request body carries them too
    const AString body = stats::toJson(*stored, {});
    EXPECT_NE(body.find("Молчать"), AString::NPOS);
    EXPECT_NE(body.find("Второй вопрос."), AString::NPOS);

    dir.removeFileRecursive();
}

// A session that already carries its choice events (a save played in a stats session, continued) is not reconstructed
// over: the choices stay as they were, never doubled.
TEST(ReplayChoices, ASessionThatAlreadyHasItsChoicesIsNotDoubled) {
    const auto save = playTo({ 1, 0, 0 });   // Правее, the only option, Да
    Director d;
    d.start(&tale, &save);
    const auto events = asEvents(d);
    ASSERT_EQ(events.size(), 2u);

    const APath dir = APath::getDefaultPath(APath::TEMP).file("kn-replay-test-" + stats::uuid4());
    dir.makeDirs();
    const auto now = StatsClient::Clock::now();
    auto client = std::make_shared<StatsClient>(StatsClient::Config { .dir = dir, .installId = "machine", .build = "test" });
    client->newSession(now);
    // the session was already played: it carries the first choice as a live event
    client->log().add(events.first(), now);
    ASSERT_EQ(client->log().session()->events.size(), 1u);

    client->reconstructChoices(events, now);
    EXPECT_EQ(client->log().session()->events.size(), 1u) << "a session with its choices must not be reconstructed over";

    dir.removeFileRecursive();
}
