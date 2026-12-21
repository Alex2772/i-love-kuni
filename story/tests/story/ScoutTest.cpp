// The scout (kn/Scout.h) reads the story one click ahead of the game, and GameView loads the art of what it read. What
// it read must be what the player gets, to the letter and with the same rolls of roll(): else the art loaded ahead is
// not the art shown (the page waits for its own again), and a number the game takes from anywhere but the scout's
// changes the page played (the tarot spread, Kuni's greeting in its menu).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <kn/Scout.h>
#include <story/Entry.h>

#include <deque>
#include <string>
#include <vector>

namespace {

/// What makes a page the page it is: every panel's pictures and every bubble's text.
AString signature(const kn::Page& page) {
    AString s = page.chapterTitle.valueOr(AString {}) + ";";
    for (const auto& p : page.panels) {
        s += p.bg;
        for (const auto& l : p.layers) s += "+" + l.image;
        for (const auto& b : p.bubbles) s += "|" + b.text;
        s += ";";
    }
    return s;
}

/// The rolls the scout made, kept for the game (GameWindow::Draws).
struct Rolls {
    struct Kept {
        uint32_t n;
        uint32_t value;
    };
    std::deque<Kept> kept;
    uint32_t last = 0;

    uint32_t fresh(uint32_t n) { return last++ % n; }
    uint32_t ahead(size_t k, uint32_t n) {
        if (k < kept.size()) {
            if (kept[k].n == n) return kept[k].value;
            kept.resize(k);
        }
        kept.push_back({ .n = n, .value = fresh(n) });
        return kept.back().value;
    }
    uint32_t next(uint32_t n) {
        if (kept.empty()) return fresh(n);
        const Kept front = kept.front();
        kept.pop_front();
        if (front.n != n) kept.clear();
        return front.n == n ? front.value : fresh(n);
    }
};

/// Plays `entry` with the game and the scout as GameWindow drives them: `pick` at every menu, `answer` at every
/// minigame (a value for the race, an option for the others). Returns how many minigames were played.
size_t playRoute(kn::Scene<> (*entry)(), uint32_t (*pick)(size_t menu, size_t options), uint32_t answer = 0) {
    Rolls rolls;
    kn::Director game;
    game.setDrawSource([&](uint32_t n) { return rolls.next(n); });
    kn::Scout scout([&](size_t k, uint32_t n) { return rolls.ahead(k, n); }, [](const AString&) { return false; });

    auto result = game.start(entry);
    scout.start(entry, game.position());
    if (!scout.started()) {
        ADD_FAILURE() << "the scout did not start";
        return 0;
    }
    EXPECT_EQ(signature(scout.page()), signature(game.page())) << "the page the game starts on";
    std::vector<AString> read;   // the pages the scout read since it was in step with the game, in the order of the clicks
    const auto shown = [&](const kn::Page& page) { read.push_back(signature(page)); };
    scout.read(game, shown);

    size_t menus = 0, clicks = 0, minigames = 0;
    for (size_t guard = 0; guard < 20'000; ++guard) {
        if (result.wait == kn::Wait::CLICK) {
            // the scout read what this click shows; once the game made all the clicks it read, the two are on one page
            if (read.empty()) {
                ADD_FAILURE() << "click " << clicks << ": the scout read nothing for this click";
                return minigames;
            }
            scout.willClick(game);
            result = game.advance();
            scout.stepped(game);
            ++clicks;
            EXPECT_EQ(signature(game.page()), read.front()) << "click " << clicks;
            read.erase(read.begin());
            if (!read.empty()) continue;
            EXPECT_EQ(signature(scout.page()), signature(game.page())) << "after click " << clicks << ": the scout is in step";
        } else if (result.wait == kn::Wait::CHOICE) {
            // the scout never reads past a choice: it waits for the game here
            EXPECT_TRUE(read.empty()) << "menu " << menus << ": the scout read past a choice";
            EXPECT_EQ(signature(scout.page()), signature(game.page())) << "menu " << menus;
            const auto& style = game.choiceStyle();
            const size_t options = game.options().size();
            minigames += style.fullScreen() || style.interact.hasValue();
            // a minigame answers with its result: the race with any number, the others with one of their options
            const size_t index = !(style.fullScreen() || style.interact) ? std::min(size_t(pick(menus, options)), options - 1)
                                      : style.indexIsValue()              ? answer
                                                                            : std::min(size_t(answer), options - 1);
            scout.willChoose(game, index);   // the spread is drawn by the choice: its cards are the scout's rolls
            result = game.choose(index);
            scout.stepped(game);
            if (!scout.started()) {
                ADD_FAILURE() << "menu " << menus << ": the scout lost the game at a choice";
                return minigames;
            }
            EXPECT_EQ(signature(scout.page()), signature(game.page())) << "menu " << menus << ", option " << index;
            ++menus;
        } else {
            break;
        }
        if (!scout.started()) {
            ADD_FAILURE() << "the scout lost the game";
            return minigames;
        }
        scout.read(game, shown);
    }
    EXPECT_GT(clicks + menus, 0u);
    return minigames;
}

uint32_t first(size_t, size_t) { return 0; }
uint32_t last(size_t, size_t options) { return uint32_t(options - 1); }
uint32_t mixed(size_t menu, size_t options) { return uint32_t((menu * 7 + 3) % options); }

kn::Scene<> (*sandbox(const char* name))() {
    for (const auto& [n, fn] : kn::sandboxes()) {
        if (n == name) return fn;
    }
    ADD_FAILURE() << "no sandbox " << name;
    return nullptr;
}

}   // namespace

TEST(Scout, ReadsThePagesTheGamePlays) {
    for (const auto pick : { first, last, mixed }) {
        playRoute(&story::start, pick);
        playRoute(sandbox("tarot_first"), pick);
    }
}

// The minigames are choices whose answer is a result, not a button (kn::ticTacToe, kn::race, kn::clicker, kn::interact,
// kn::credits). The scout is not asked to read ahead through one: it makes the player's result a moment before the
// game does, and the two must come out of it on one page, whatever the result was, and read on from there together.
TEST(Scout, PlaysThroughTheMinigames) {
    for (const uint32_t result : { 0u, 1u, 2u, 3u, 7u }) {
        // every minigame of the story: the tic-tac-toe with all the gestures, the clicker, the race, the credits
        for (const char* name : { "debug_minigames", "inv2_chess", "inv4_race", "race", "inv4_race_silent", "ch4_morning",
                                  "c7_saturday", "credits" }) {
            EXPECT_GT(playRoute(sandbox(name), first, result), 0u) << name << ", result " << result << ": no minigame on the way";
        }
    }
}

TEST(Scout, KnowsNothingUntilItIsStarted) {
    Rolls rolls;
    kn::Director game;
    game.setDrawSource([&](uint32_t n) { return rolls.next(n); });
    kn::Scout scout([&](size_t k, uint32_t n) { return rolls.ahead(k, n); }, [](const AString&) { return false; });
    const auto entry = sandbox("tarot_menu");
    game.start(entry);
    size_t read = 0;
    const auto shown = [&](const kn::Page&) { ++read; };
    scout.read(game, shown);   // nothing: the scout has no story yet
    scout.willClick(game);
    scout.stepped(game);
    EXPECT_EQ(read, 0u);
    EXPECT_FALSE(scout.started());

    scout.start(entry, game.position());
    scout.read(game, shown);
    EXPECT_GT(read, 0u) << "the tarot menu rolls a greeting: the scout reads it all the same";
    scout.reset();
    EXPECT_FALSE(scout.started());
}
