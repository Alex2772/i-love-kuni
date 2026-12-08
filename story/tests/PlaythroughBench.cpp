// How fast the Director plays the story: N whole random playthroughs of story::start() (every visible option equally
// likely, a fixed seed), and N replays of a random choice prefix, as an exhaustive walk does (kn::explore). Prints
// ms per playthrough / per replay; fails nothing.
//
// Runs only with KN_BENCH=<playthroughs> (KN_BENCH_SEED=<seed>, default 1).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>

namespace {

using Clock = std::chrono::steady_clock;

struct Played {
    kn::Position position;
    size_t clicks = 0;
    size_t pages = 0;
};

/// One random playthrough from the start to an ending (or the menu, or the end of the story).
Played playRandom(std::mt19937_64& rng) {
    kn::Director director;
    size_t clicks = 0;
    for (auto r = director.start(story::start);;) {
        switch (r.wait) {
            case kn::Wait::CHOICE: {
                // a clicker is a fight the player wins (clicks::Outcome::WON = 0), not a coin; a race takes its result 0
                const bool fixed = director.choiceStyle().clicker || director.choiceStyle().indexIsValue();
                r = director.choose(fixed ? 0 : rng() % r.options.size());
                continue;
            }
            case kn::Wait::CLICK:
                ++clicks;
                r = director.advance();
                continue;
            default: return { .position = director.position(), .clicks = clicks, .pages = director.pages().size() };
        }
    }
}

double msSince(Clock::time_point start, size_t n) {
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count() / double(n);
}

}   // namespace

TEST(PlaythroughBench, RandomPlaythroughs) {
    const char* runs = std::getenv("KN_BENCH");
    if (!runs) GTEST_SKIP() << "KN_BENCH=<playthroughs> runs it";
    const auto n = size_t(std::max(1, std::atoi(runs)));
    const char* seed = std::getenv("KN_BENCH_SEED");
    std::mt19937_64 rng(seed ? std::strtoull(seed, nullptr, 10) : 1);

    std::vector<kn::Position> ends;
    size_t clicks = 0;
    size_t pages = 0;
    size_t choices = 0;
    const auto playStart = Clock::now();
    for (size_t i = 0; i < n; ++i) {
        auto p = playRandom(rng);
        clicks += p.clicks;
        pages += p.pages;
        choices += p.position.choices.size();
        ends.push_back(std::move(p.position));
    }
    const double play = msSince(playStart, n);

    // a replay of a prefix of each playthrough, headless, to the choice after it: what one step of an exhaustive walk costs
    const auto replayStart = Clock::now();
    for (auto& end : ends) {
        end.choices.resize(rng() % (end.choices.size() + 1));
        end.steps = kn::Director::ALL_STEPS;
        kn::Director director;
        director.start(story::start, &end);
    }
    const double replay = msSince(replayStart, n);

    std::cout << "[ BENCH    ] " << n << " playthroughs: " << play << " ms each (" << clicks / n << " clicks, " << pages / n
              << " pages, " << choices / n << " choices on average); replay of a random prefix: " << replay << " ms each\n";
}
