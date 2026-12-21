// The play statistics (docs/ANALYTICS.md): the signature, the active clock, the JSON of the contract, the answer of the
// server and the settings in the save.
#include <gtest/gtest.h>

#include <AUI/Json/AJson.h>
#include <AUI/Thread/AThread.h>

#include "kn/Paths.h"
#include "kn/Save.h"
#include "kn/Sha256.h"
#include "kn/Stats.h"
#include "kn/StatsClient.h"
#include "kn/StatsNet.h"

#include <regex>

using namespace kn;
using namespace kn::stats;
using namespace std::chrono_literals;

namespace {

AString hex(const Sha256Digest& d) { return toHex(d); }

std::vector<std::byte> repeated(uint8_t value, size_t count) { return std::vector<std::byte>(count, std::byte { value }); }

std::span<const std::byte> text(std::string_view s) { return std::as_bytes(std::span(s)); }

/// A clock that runs only when told.
struct FakeClock {
    PlayLog::Clock::time_point now {};
    PlayLog::Clock::time_point operator+=(std::chrono::duration<double> d) {
        now += std::chrono::duration_cast<PlayLog::Clock::duration>(d);
        return now;
    }
};

}   // namespace

TEST(Stats, Sha256KnownAnswers) {
    EXPECT_EQ(hex(sha256(text(""))), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    EXPECT_EQ(hex(sha256(text("abc"))), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    // two blocks: the padding goes into a block of its own
    EXPECT_EQ(hex(sha256(text("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"))),
              "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
}

// RFC 4231, the test cases of HMAC-SHA-256 (case 5 is a truncated output: not ours)
TEST(Stats, HmacRfc4231) {
    EXPECT_EQ(hex(hmacSha256(repeated(0x0b, 20), text("Hi There"))),
              "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7");
    EXPECT_EQ(hex(hmacSha256(text("Jefe"), text("what do ya want for nothing?"))),
              "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843");
    EXPECT_EQ(hex(hmacSha256(repeated(0xaa, 20), repeated(0xdd, 50))),
              "773ea91e36800e46854db8ebd09181a72959098b3ef8c122d9635514ced565fe");
    std::vector<std::byte> key4;
    for (int i = 1; i <= 25; ++i) key4.push_back(std::byte(i));
    EXPECT_EQ(hex(hmacSha256(key4, repeated(0xcd, 50))),
              "82558a389a443c0ea4cc819899f2083a85f0faa3e578f8077a2e3ff46729665b");
    EXPECT_EQ(hex(hmacSha256(repeated(0xaa, 131), text("Test Using Larger Than Block-Size Key - Hash Key First"))),
              "60e431591ee0b67f0d8a26aacbf5b77f8e0bc6213728c5140546040f0ee37f54");
    EXPECT_EQ(hex(hmacSha256(repeated(0xaa, 131),
                             text("This is a test using a larger than block-size key and a larger than block-size data. "
                                  "The key needs to be hashed before being used by the HMAC algorithm."))),
              "9b09ffa71b942fcb27635fbcd5b0e944bfdc63644f0713938a7f51535c3a35e2");
}

TEST(Stats, SignatureIsHexHmacOfTheBody) {
    // a key of this test only: the real one never is in the repository (docs/ANALYTICS.md)
    const AString body = R"({"v":1,"session_id":"тест"})";
    EXPECT_EQ(signature(body, "test-key"), toHex(hmacSha256(text("test-key"), bytesOf(body))));
    EXPECT_EQ(signature(body, "Jefe").size(), 64u);
}

TEST(Stats, ActiveTimeSkipsLongGapsAndPauses) {
    FakeClock clock;
    PlayLog log;
    log.start("s", 1'000, clock.now);
    log.add(ChapterEvent { .chapter = "Глава 1" }, clock.now);
    log.touch(clock += 30s);
    log.touch(clock += 120s);   // exactly the limit: counts
    log.touch(clock += 121s);   // over it: away from the game
    EXPECT_DOUBLE_EQ(log.activeSeconds(), 150);
    log.setPaused(true, clock += 10s);   // the 10 s before the menu count
    log.touch(clock += 60s);             // a click in the menu: nothing
    log.setPaused(false, clock += 300s);
    log.add(LoadEvent { .chapter = "Глава 1" }, clock += 5s);
    EXPECT_DOUBLE_EQ(log.activeSeconds(), 165);
    ASSERT_EQ(log.session()->events.size(), 2u);
    EXPECT_EQ(log.session()->events[0].t, 0);
    EXPECT_EQ(log.session()->events[1].t, 165);
    // the real time without the pause, the long gap counted: a choice thought over for long is still long
    EXPECT_DOUBLE_EQ(log.unpausedSeconds(clock.now), 30 + 120 + 121 + 10 + 5);
}

TEST(Stats, NothingIsRecordedWithoutASession) {
    PlayLog log;
    log.add(ChapterEvent { .chapter = "Глава 1" }, {});
    EXPECT_FALSE(log.live());
    log.start("s", 0, {});
    log.stop();
    log.add(ChapterEvent { .chapter = "Глава 1" }, {});
    EXPECT_FALSE(log.session());
}

TEST(Stats, JsonIsTheContract) {
    const Session session {
        .sessionId = "11111111-2222-4333-8444-555555555555",
        .startedAt = 1'764'390'000,
        .finished = true,
        .events = {
            { .t = 0, .data = ChapterEvent { .chapter = "Глава 1" } },
            { .t = 312, .data = ChoiceEvent { .chapter = "Глава 1", .prompt = "Ну?", .option = "Да", .options = { "Да", "Нет" }, .decideS = 7.46f } },
            { .t = 900, .data = MinigameEvent { .game = "race", .chapter = "Глава 4", .result = "lose", .place = 2u, .attempts = 1u, .durationS = 95.f } },
            { .t = 950, .data = MinigameEvent { .game = "clicker", .chapter = "Глава 4", .result = "win" } },
            { .t = 1500, .data = AchievementEvent { .id = "ears" } },
            { .t = 1600, .data = LoadEvent { .chapter = "Глава 2" } },
            { .t = 3000, .data = EndingEvent { .ending = "BAD:Удобная" } },
            { .t = 3100, .data = QuitEvent { .chapter = "Глава 3", .page = "Глава 3 · стр. 12" } },
        },
    };
    const Envelope envelope { .installId = "i", .build = "0.3.1", .platform = "linux", .lang = "en", .sentAt = 1'764'400'000 };
    EXPECT_EQ(toJson(session, envelope),
              R"({"v":1,"session_id":"11111111-2222-4333-8444-555555555555","install_id":"i","build":"0.3.1",)"
              R"("platform":"linux","lang":"en","sent_at":1764400000,"started_at":1764390000,"finished":true,"events":[)"
              R"({"t":0,"type":"chapter","chapter":"Глава 1"},)"
              R"({"t":312,"type":"choice","chapter":"Глава 1","prompt":"Ну?","option":"Да","options":["Да","Нет"],"decide_s":7.5},)"
              R"({"t":900,"type":"minigame","game":"race","chapter":"Глава 4","result":"lose","place":2,"attempts":1,"duration_s":95},)"
              R"({"t":950,"type":"minigame","game":"clicker","chapter":"Глава 4","result":"win"},)"
              R"({"t":1500,"type":"achievement","id":"ears"},)"
              R"({"t":1600,"type":"load","chapter":"Глава 2"},)"
              R"({"t":3000,"type":"ending","ending":"BAD:Удобная"},)"
              R"({"t":3100,"type":"quit","chapter":"Глава 3","page":"Глава 3 · стр. 12"}]})");
    // the local file comes back as it was (decide_s rounded to tenths is the only loss)
    auto back = sessionFromJson(toLocalJson(session));
    ASSERT_TRUE(back);
    Session expected = session;
    std::get<ChoiceEvent>(expected.events[1].data).decideS = 7.5f;
    EXPECT_EQ(*back, expected);
}

TEST(Stats, JsonKeepsToTheLimits) {
    Session session { .sessionId = "s" };
    AString longText;
    for (int i = 0; i < 400; ++i) longText += "ё";
    session.events.push_back({ .t = 0, .data = ChapterEvent { .chapter = longText } });
    for (int i = 0; i < 3'000; ++i) {
        session.events.push_back({ .t = i, .data = ChoiceEvent { .chapter = "Глава 1", .prompt = longText, .option = "а", .options = { "а", "б" } } });
    }
    session.events.push_back({ .t = 3'001, .data = EndingEvent { .ending = "BAD:Удобная" } });
    session.events.push_back({ .t = 3'002, .data = AchievementEvent { .id = "ears" } });
    session.events.push_back({ .t = 9'999, .data = EndingEvent { .ending = "GOOD:Тепло" } });
    const AString body = toJson(session, {});
    EXPECT_LE(body.size(), MAX_BODY);
    const AJson json = AJson::fromString(body);
    const auto& events = json["events"].asArray();
    EXPECT_LE(events.size(), MAX_EVENTS);
    EXPECT_EQ(events.front()["chapter"].asString().length(), MAX_TEXT * 2);   // 300 «ё», two bytes each
    EXPECT_EQ(events.back()["type"].asString(), "ending");                    // how it ended is never cut off
    EXPECT_EQ(events[1]["t"].asInt(), 0);                                      // the oldest ones stay
    EXPECT_TRUE(std::ranges::any_of(events, [](const AJson& e) {
        return e["type"].asString() == "ending" && e["ending"].asString() == "BAD:Удобная";
    }));
    EXPECT_TRUE(std::ranges::any_of(events, [](const AJson& e) {
        return e["type"].asString() == "achievement" && e["id"].asString() == "ears";
    }));
}

TEST(Stats, UnlockSnapshotWireContract) {
    const Unlocks unlocks {
        .endings = { "GOOD:Тепло", "GOOD:Тепло", "" },
        .achievements = { "ears", "night" },
    };
    const AString expected = R"({"endings":["GOOD:Тепло"],"achievements":["ears","night"]})";
    const Session session { .sessionId = "s" };
    const auto body = AJson::fromString(toJson(session, { .unlocks = unlocks }));
    EXPECT_EQ(AJson::toString(body["unlocks"]), expected);
    EXPECT_FALSE(AJson::fromString(toLocalJson(session)).contains("unlocks"));
    const auto checkin = AJson::fromString(checkinBody("machine", 100, unlocks));
    EXPECT_EQ(AJson::toString(checkin["unlocks"]), expected);
    EXPECT_FALSE(AJson::fromString(checkinBody("machine", 100)).contains("unlocks"));
}

TEST(Stats, UnlockSnapshotKeepsToTheLimits) {
    Unlocks unlocks;
    for (size_t i = 0; i < MAX_UNLOCKS + 5; ++i) {
        unlocks.endings.push_back("BAD:" + AString::number(i));
        unlocks.achievements.push_back("a" + AString::number(i));
    }
    const auto capped = AJson::fromString(checkinBody("machine", 100, unlocks));
    EXPECT_EQ(capped["unlocks"]["endings"].asArray().size(), MAX_UNLOCKS);
    EXPECT_EQ(capped["unlocks"]["achievements"].asArray().size(), MAX_UNLOCKS);

    AString longId;
    for (size_t i = 0; i < MAX_TEXT - 5; ++i) longId += "ё";
    unlocks.endings.clear();
    unlocks.achievements.clear();
    for (size_t i = 0; i < MAX_UNLOCKS; ++i) unlocks.endings.push_back(longId + AString::number(i));
    unlocks.achievements = { longId + "too long", "ears" };
    const auto checkin = checkinBody("machine", 100, unlocks);
    EXPECT_LE(checkin.size(), MAX_BODY);
    const auto snapshot = AJson::fromString(checkin)["unlocks"];
    EXPECT_EQ(snapshot["achievements"].asArray().size(), 1u);
    EXPECT_EQ(snapshot["achievements"].asArray().front().asString(), "ears");

    const Session session {
        .sessionId = "s",
        .events = { { .data = EndingEvent { .ending = "GOOD:Тепло" } } },
    };
    const auto body = toJson(session, { .unlocks = unlocks });
    EXPECT_LE(body.size(), MAX_BODY);
    const auto json = AJson::fromString(body);
    EXPECT_EQ(json["events"].asArray().back()["ending"].asString(), "GOOD:Тепло");
}

TEST(Stats, ResponseAndTheChoicesThePlayerSaw) {
    const auto response = parseResponse(R"({"ok": true, "sessions": 123,
        "choices": [{"chapter": "Глава 1", "prompt": "Ну?", "total": 80,
                     "options": [{"option": "Да", "count": 50}, {"option": "Нет", "count": 30}]},
                    {"chapter": "Глава 9", "prompt": "Не видел", "total": 5, "options": []}],
        "endings": [{"ending": "BAD:Удобная", "count": 12}]})");
    ASSERT_TRUE(response);
    EXPECT_EQ(response->sessions, 123);
    ASSERT_EQ(response->endings.size(), 1u);
    EXPECT_EQ(response->endings[0].ending, "BAD:Удобная");
    EXPECT_FALSE(parseResponse(R"({"ok": false})"));
    EXPECT_FALSE(parseResponse("<html>502</html>"));

    const Session session {
        .sessionId = "s",
        .events = {
            { .data = ChoiceEvent { .chapter = "Глава 1", .prompt = "Ну?", .option = "Нет", .options = { "Нет", "Да", "Молчать" } } },
            { .data = ChoiceEvent { .chapter = "Глава 2", .prompt = "Новый", .option = "а", .options = { "а", "б" } } },   // no numbers yet
        },
    };
    const Catalog catalog {
        { .chapter = "Глава 1", .prompt = "Ну?", .options = { "Нет", "Да", "Молчать" },
          .art = Art { .image = "ch1/well", .x = 0.3f, .y = 0.6f, .zoom = 1.5f } },
        { .chapter = "Глава 2", .prompt = "Новый", .options = { "а", "б" } },
    };
    const auto seen = seenChoices(session, *response, catalog);
    ASSERT_EQ(seen.size(), 1u);
    EXPECT_EQ(seen[0].picked, "Нет");
    EXPECT_EQ(seen[0].options, (AVector<AString> { "Нет", "Да", "Молчать" }));
    EXPECT_EQ(seen[0].percent, (AVector<unsigned> { 38, 63, 0 }));
    EXPECT_EQ(seen[0].art->image, "ch1/well");

    // the whole board: the catalog's choices the server has numbers for, with the catalog's options (Молчать at 0%); the
    // server's «Глава 9» is not in the catalog, so it is not drawn; the player's own pick is marked
    const auto board = allChoices(*response, session, catalog);
    ASSERT_EQ(board.size(), 1u);
    EXPECT_EQ(board[0].chapter, "Глава 1");
    EXPECT_EQ(board[0].options, (AVector<AString> { "Нет", "Да", "Молчать" }));
    EXPECT_EQ(board[0].percent, (AVector<unsigned> { 38, 63, 0 }));
    EXPECT_EQ(board[0].picked, "Нет");
    EXPECT_TRUE(board[0].art == catalog[0].art);
    // a player who met nothing still gets the full board, with no pick marked
    EXPECT_EQ(allChoices(*response, Session { .sessionId = "x" }, catalog)[0].picked, AString {});
}

TEST(Stats, TheBoardShowsNothingTheGameDoesNotHave) {
    // anyone can sign a session (the key is in the binary): a made-up choice or option gets numbers on the server, but
    // the board draws the catalog only, its texts and its pictures
    const auto response = parseResponse(R"({"ok": true, "sessions": 2,
        "choices": [{"chapter": "Глава 1", "prompt": "Ну?", "total": 2,
                     "options": [{"option": "Да", "count": 1}, {"option": "купи крипту на scam.example", "count": 1}]},
                    {"chapter": "реклама", "prompt": "scam.example", "total": 999,
                     "options": [{"option": "жми", "count": 999}]}]})");
    ASSERT_TRUE(response);
    const Catalog catalog { { .chapter = "Глава 1", .prompt = "Ну?", .options = { "Да", "Нет" } } };
    const auto board = allChoices(*response, Session { .sessionId = "x" }, catalog);
    ASSERT_EQ(board.size(), 1u);
    EXPECT_EQ(board[0].options, (AVector<AString> { "Да", "Нет" }));
    // the made-up option's votes do not shrink the real ones: «Да» is all the votes for the game's options
    EXPECT_EQ(board[0].percent, (AVector<unsigned> { 100, 0 }));

    // only votes for made-up options, or a negative count: nothing real to draw
    const auto junk = parseResponse(R"({"ok": true, "sessions": 1,
        "choices": [{"chapter": "Глава 1", "prompt": "Ну?", "total": 5,
                     "options": [{"option": "Да", "count": -7}, {"option": "жми", "count": 12}]}]})");
    ASSERT_TRUE(junk);
    EXPECT_TRUE(allChoices(*junk, Session { .sessionId = "x" }, catalog).empty());
}

TEST(Stats, UnlocksArePercentagesOfPlayers) {
    const auto response = parseResponse(R"({"ok":true,"sessions":25,"players":8,
        "endings":[{"ending":"GOOD:Тепло","count":3},{"ending":"BAD:Удобная","count":8}],
        "achievements":[{"id":"ears","count":2},{"id":"invalid","count":-1},{"id":"over","count":9}]})");
    ASSERT_TRUE(response);
    ASSERT_TRUE(response->players);
    EXPECT_EQ(*response->players, 8);
    EXPECT_EQ(response->endingPercent("GOOD:Тепло"), AOptional<unsigned>(38));
    EXPECT_EQ(response->endingPercent("BAD:Удобная"), AOptional<unsigned>(100));
    EXPECT_EQ(response->endingPercent("NORMAL:Конец"), AOptional<unsigned>(0));
    EXPECT_EQ(response->achievementPercent("ears"), AOptional<unsigned>(25));
    EXPECT_EQ(response->achievementPercent("unknown"), AOptional<unsigned>(0));
    EXPECT_EQ(response->achievementPercent("invalid"), AOptional<unsigned>(0));
    EXPECT_EQ(response->achievementPercent("over"), AOptional<unsigned>(100));
}

TEST(Stats, OlderBoardsHaveNoUnlockPercentages) {
    const auto old = parseResponse(R"({"ok":true,"sessions":25,"endings":[{"ending":"X","count":3}]})");
    ASSERT_TRUE(old);
    EXPECT_FALSE(old->players);
    EXPECT_FALSE(old->achievements);
    EXPECT_FALSE(old->endingPercent("X"));
    EXPECT_FALSE(old->achievementPercent("ears"));

    const auto empty = parseResponse(R"({"ok":true,"sessions":0,"players":0,"endings":[],"achievements":[]})");
    ASSERT_TRUE(empty);
    EXPECT_FALSE(empty->endingPercent("X"));
    EXPECT_FALSE(empty->achievementPercent("ears"));

    const auto noAchievements = parseResponse(R"({"ok":true,"sessions":1,"players":1,"endings":[]})");
    ASSERT_TRUE(noAchievements);
    EXPECT_FALSE(noAchievements->achievementPercent("ears"));
}

TEST(Stats, CatalogJsonRoundTrip) {
    const Catalog catalog {
        { .chapter = "Глава 1", .prompt = "Ну?", .options = { "Да", "Нет" }, .art = Art { .image = "ch1/a", .x = 0.25f, .y = 0.75f, .zoom = 2.f } },
        { .chapter = "Глава 2", .prompt = "«Ой»", .options = { "а", "б" } },
    };
    EXPECT_TRUE(parseCatalog(catalogJson(catalog)) == catalog) << catalogJson(catalog);
    EXPECT_TRUE(parseCatalog("<html>").empty());
}

TEST(Stats, Uuid4) {
    const std::regex format("[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}");
    const AString a = uuid4();
    EXPECT_TRUE(std::regex_match(a.toStdString(), format)) << a;
    EXPECT_NE(a, uuid4());
}

TEST(Stats, SaveKeepsTheSettingAndTheInstallId) {
    // a save of an older version: sending is on, no install id yet
    const Persist old = Persist::parse("music_volume 500\nwelcomed\nending BAD:Удобная\n");
    EXPECT_TRUE(old.settings.sendStats);
    EXPECT_TRUE(old.installId.empty());
    EXPECT_EQ(Persist::serialize(old).find("send_stats"), std::string::npos);   // the default writes no line

    Persist p = old;
    p.settings.sendStats = false;
    p.installId = "11111111-2222-4333-8444-555555555555";
    const Persist back = Persist::parse(Persist::serialize(p));
    EXPECT_FALSE(back.settings.sendStats);
    EXPECT_EQ(back.installId, p.installId);
    EXPECT_EQ(back.settings, p.settings);

    // another instance that has none yet takes it from the disk; an import keeps this machine's
    Persist fresh;
    fresh.join(back);
    EXPECT_EQ(fresh.installId, p.installId);
    Persist other;
    other.installId = "other";
    EXPECT_EQ(p.imported(Persist::serialize(other) + "ending GOOD:Тепло\n").installId, p.installId);
}

TEST(Stats, EverySaveKnowsItsPlaythrough) {
    Persist p;
    p.autosave = SaveSlot { .position = { .steps = 4 }, .session = "aaaaaaaa-0000-4000-8000-000000000001" };
    p.slots[2] = SaveSlot { .position = { .steps = 9 }, .label = "Глава 1 · стр. 2", .session = "aaaaaaaa-0000-4000-8000-000000000002" };
    p.chapterSaves.push_back({ "Глава 1", SaveSlot { .session = "aaaaaaaa-0000-4000-8000-000000000001" } });
    const Persist back = Persist::parse(Persist::serialize(p));
    EXPECT_TRUE(back.autosave == p.autosave);
    EXPECT_TRUE(back.slots == p.slots);
    EXPECT_TRUE(back.chapterSaves == p.chapterSaves);
    // a save of an older version has none: its load starts a playthrough of its own
    EXPECT_TRUE(Persist::parse("slot auto\nentry \nsteps 3\n").autosave->session.empty());
}

TEST(Stats, APlaythroughGoesOnOverLaunches) {
    const APath dir = APath::getDefaultPath(APath::TEMP).file("kn-stats-test-" + uuid4());
    dir.makeDirs();
    const auto t0 = StatsClient::Clock::now();
    const StatsClient::Config config { .dir = dir, .installId = "machine", .build = "test",
                                      .unlockSnapshot = [] { return Unlocks { .achievements = { "ears" } }; } };

    // the first launch: a new game, a choice, the game is closed (or killed: the session is still `live`)
    AString id;
    {
        auto client = std::make_shared<StatsClient>(config);
        client->newSession(t0);
        id = *client->sessionId();
        client->log().add(ChoiceEvent { .chapter = "Глава 1", .prompt = "?", .option = "а", .options = { "а", "б" } }, t0 + 5s);
        client->store();
    }
    // the second launch: the leftover goes to the outbox, then «Продолжить» goes on with the same playthrough
    {
        auto client = std::make_shared<StatsClient>(config);
        client->queueLeftover();
        const auto queued = dir.file("outbox").file(id + ".json");
        ASSERT_TRUE(queued.isRegularFileExists());
        const auto body = AJson::fromString(readTextFile(queued));
        EXPECT_EQ(body["unlocks"]["achievements"].asArray().front().asString(), "ears");
        client->continueSession(id, "Глава 2", t0 + 100s);
        ASSERT_EQ(client->sessionId(), id);
        const auto& session = *client->log().session();
        ASSERT_EQ(session.events.size(), 2);
        EXPECT_TRUE(std::holds_alternative<ChoiceEvent>(session.events[0].data));
        EXPECT_TRUE(std::holds_alternative<LoadEvent>(session.events[1].data));
        EXPECT_GE(session.events[1].t, session.events[0].t);   // the active time goes on from where it was

        // a save of another playthrough: that one, with its own id; an old save without one: a new id
        client->continueSession("bbbbbbbb-0000-4000-8000-000000000001", "Глава 1", t0 + 200s);
        EXPECT_EQ(client->sessionId(), AString("bbbbbbbb-0000-4000-8000-000000000001"));
        client->continueSession("", "Глава 1", t0 + 300s);
        EXPECT_NE(client->sessionId(), AString(""));
        EXPECT_NE(client->sessionId(), id);
        client->close();

        // no save refers to it any more: its log goes
        client->prune({ id });
        EXPECT_TRUE(dir.file("sessions").file(id + ".json").isRegularFileExists());
        client->prune({});
        EXPECT_FALSE(dir.file("sessions").file(id + ".json").isRegularFileExists());
    }
    dir.removeFileRecursive();
}

// ---- the install check-in ----

TEST(Stats, CheckinUrlReplacesTheLastSegment) {
    EXPECT_EQ(checkinUrl("https://example.test/kuni/api/session"), AString("https://example.test/kuni/api/checkin"));
    EXPECT_EQ(checkinUrl("http://h:8080/kuni/api/session?x=1"), AString("http://h:8080/kuni/api/checkin?x=1"));
}

TEST(Stats, CheckinBodyIsStrictAndSigned) {
    const auto body = checkinBody("11111111-2222-4333-8444-555555555555", 1'764'400'000);
    EXPECT_EQ(body, AString(R"({"install_id":"11111111-2222-4333-8444-555555555555","sent_at":1764400000})"));
    EXPECT_EQ(signature(body, "test-key"), toHex(hmacSha256(text("test-key"), bytesOf(body))));
}

namespace {
struct FakeServer {
    std::vector<std::pair<AString, AString>> posts;   // url, body
    AString answer;
    StatsClient::Config config(const APath& dir) {
        return { .dir = dir, .installId = "machine", .build = "test", .url = AString("https://example.test/kuni/api/session"),
                 .poster = [this](const AString& url, AString body) {
                     posts.emplace_back(url, std::move(body));
                     return AFuture<Answer>(Answer(answer));
                 } };
    }
};
}   // namespace

TEST(Stats, OnlyAutomaticUploadsIncludeUnlockSnapshots) {
    const APath dir = APath::getDefaultPath(APath::TEMP).file("kn-stats-test-" + uuid4());
    dir.makeDirs();
    FakeServer server { .answer = R"({"ok":true,"players":1,"sessions":1})" };
    auto config = server.config(dir);
    int snapshots = 0;
    config.unlockSnapshot = [&] {
        ++snapshots;
        return Unlocks { .endings = { "GOOD:Тепло" }, .achievements = { "ears" } };
    };
    const auto client = std::make_shared<StatsClient>(config);
    client->checkin(true);
    client->newSession(StatsClient::Clock::now());
    client->log().add(AchievementEvent { .id = "night" }, StatsClient::Clock::now());
    client->send({}, true);
    client->send();   // the one-off offer when automatic statistics are disabled
    std::make_shared<StatsClient>(config)->checkin(false);   // a board-only check-in
    AThread::processMessages();

    ASSERT_EQ(server.posts.size(), 4u);
    EXPECT_EQ(snapshots, 2);
    for (auto i : { 0, 1 }) {
        const auto body = AJson::fromString(server.posts[i].second);
        EXPECT_EQ(body["unlocks"]["endings"].asArray().front().asString(), "GOOD:Тепло");
        EXPECT_EQ(body["unlocks"]["achievements"].asArray().front().asString(), "ears");
    }
    const auto oneOff = AJson::fromString(server.posts[2].second);
    EXPECT_FALSE(oneOff.contains("unlocks"));
    EXPECT_EQ(oneOff["events"].asArray().front()["id"].asString(), "night");
    EXPECT_FALSE(AJson::fromString(server.posts[3].second).contains("unlocks"));
    dir.removeFileRecursive();
}

TEST(Stats, CheckinContributeFirstGivesNoBoard) {
    const APath dir = APath::getDefaultPath(APath::TEMP).file("kn-stats-test-" + uuid4());
    dir.makeDirs();
    FakeServer server { .answer = R"({"ok":false,"error":"contribute_first"})" };
    auto client = std::make_shared<StatsClient>(server.config(dir));
    client->checkin();
    client->checkin();   // once per client
    ASSERT_EQ(server.posts.size(), 1u);
    EXPECT_EQ(server.posts[0].first, AString("https://example.test/kuni/api/checkin"));
    EXPECT_TRUE(server.posts[0].second.startsWith(R"({"install_id":"machine","sent_at":)"));
    EXPECT_FALSE(client->response());
    EXPECT_FALSE(dir.file("others.json").isRegularFileExists());
    dir.removeFileRecursive();
}

TEST(Stats, CheckinBoardIsCachedWithItsTime) {
    const APath dir = APath::getDefaultPath(APath::TEMP).file("kn-stats-test-" + uuid4());
    dir.makeDirs();
    FakeServer server { .answer = R"({"ok":true,"sessions":7,"players":4,"choices":[],"endings":[{"ending":"X","count":3}],"achievements":[{"id":"ears","count":1}]})" };
    const auto before = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    bool notified = false;
    auto config = server.config(dir);
    config.onBoard = [&] { notified = true; };
    const auto client = std::make_shared<StatsClient>(std::move(config));
    client->checkin();
    AThread::processMessages();
    EXPECT_TRUE(notified);
    ASSERT_TRUE(dir.file("others.json").isRegularFileExists());
    // a fresh client (the next launch, the network down) reads it back
    StatsClient fresh(StatsClient::Config { .dir = dir, .installId = "machine", .build = "test" });
    const auto board = fresh.response();
    ASSERT_TRUE(board);
    EXPECT_EQ(board->sessions, 7);
    ASSERT_EQ(board->endings.size(), 1u);
    EXPECT_EQ(board->endingPercent("X"), AOptional<unsigned>(75));
    EXPECT_EQ(board->achievementPercent("ears"), AOptional<unsigned>(25));
    EXPECT_GE(board->receivedAt, before);
    dir.removeFileRecursive();
}
