// story::beforeparty::not_two_days::yaraBondMaxAtAlone, the ceiling of the boss «одиночество»'s Yara bonus (events/Ch7.h, aloneFoe): the highest
// papikBondToYara a playthrough of story::start() can bring to that fight. The bonus is linear in the bond up to it, so the
// constant must be the real maximum: a higher bond would get no more, a lower ceiling would never be shown full.
//
// Held from both sides:
// - no bond can be above it: Ledger::add clamps papikBondToYara, and the ceiling is not above that clamp;
// - ROUTE, a playthrough found by the search below, brings exactly it to the fight.
// Today the ceiling is the clamp itself (10): a warm Yara road from the workshop on fills the bond before the move.
// KN_ALONE_SEARCH=<runs> runs the search (always passes; KN_ALONE_SEED=<n> another sample): random players, then «fans»
// that take, at every choice, the option of the best playthrough so far, then a hill climb over single choices; it
// prints the best route in ROUTE's format.
//
// The ledger is read through story::detail::ledgerObserver (events/Ledger.h), as Balance.cpp does.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>
#include <story/events/Ch7.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <vector>

namespace {

thread_local int gYara = 0;   // papikBondToYara as the last Ledger::apply left it

void observe(const story::Ledger& L) { gYara = L.bonds.papikBondToYara; }

/// The boss «одиночество» is offered now (05_beforeparty/10_not_two_days/MoscowRelocation.cpp, aloneFight).
bool atAlone(const kn::Director& d) {
    const auto& clicker = d.choiceStyle().clicker;
    return d.wait() == kn::Wait::CHOICE && clicker && clicker->name == "одиночество";
}

/// The option a clicker is answered with: a fight is a skill check, every player wins it; with a sequel he fights on.
size_t clickerPick(const kn::Director& d) {
    return size_t(d.choiceStyle().clicker->sequel ? kn::clicks::Outcome::FIGHT_ON : kn::clicks::Outcome::WON);
}

/// The options (not the clickers) of the playthrough that brings yaraBondMaxAtAlone to the fight, in order; every other
/// choice takes its first option. Printed by the search (KN_ALONE_SEARCH): paste its output here when the story changes.
const std::vector<AString> ROUTE = {
    "«Может, Кира? Кинни? Кнопка?»",
    "«Ну давай.»",
    "«хаха, пубертат, иди у мамки своей сиську проси»",
    "«ну… можно»",
    "(промолчать)",
    "«у тебя под локтем»",
    "«у тебя хвост в варенье»",
    "(«угу», и жевать дальше)",
    "Учёба",
    "Что я на самом деле чувствую",
    "Пять карт",
    "«Колесница»",
    "На сегодня хватит раскладов",
    "Кота",
    "(не лезть, есть тост)",
    "«тебе спать пора»",
    "«отвечай, как хочешь сама»",
    "(не писать Нике)",
    "(не отвечать)",
    "(взять щепоть муки, поставить ей точку на нос)",
    "«бля. ну это пиздец. мама у тебя тоже»",
    "«мужики тормоза. мой тоже»",
    "Про «мой»: «написала мой. не стёрла»",
    "«так уйди оттуда»",
    "Остаться",
    "(не заметить; вписать в список: «14. настоящая»)",
    "Про Яру: «шлем, синий металлик, уши на трафарете»",
    "Стереть боль заранее",
    "(закрыть заметки)",
    "Остаться: коснуться пальцем его руки",
    "Отдать в руки",
    "«А сама-то ела?»",
    "«Да так, ерунда»",
    "Не глядеть. Вести",
    "«А кто тогда?»",
    "«Ты не устала? Давай я сам, тебе ж тяжело»",
    "Сбросить",
    "ЧЕМОДАННЫЕ АНИМАТРОНИКИ",
    "«Нет»",
    "Про Яру: «бросила юрфак»",
    "Ответить",
    "«Kuni означает страна, провинция. а не от того, что ты нагуглил. иди делай уроки)»",
    "«игра заебись»",
    "Он сказал: «жаль не настоящая»",
    "Он сказал: «…кунь?»",
    "Он спросил, ела ли я",
    "попробовать ещё раз",
    "попробовать ещё раз",
    "«в следующий раз спроси меня»",
    "посмотреть в его дневник",
    "«кошатина ты моя. всё нормально»",
    "«ещё месяц»",
    "«никто»",
    "«не знаю пока, куда прыгать»",
};

/// What a playthrough brought to the fight with «одиночество»: the bond, or nothing if it never got there.
struct Playthrough {
    AOptional<int> yara;
    std::vector<std::string> keys;     // optionKey of every choice taken, for the fans
    std::vector<AString> picked;       // the options taken that were not the first one (ROUTE's format)
    std::vector<size_t> picks;         // the option taken at every choice (not the clickers), and how many there were
    std::vector<size_t> counts;
};

std::string optionKey(const std::vector<AString>& options, size_t i) {
    std::string k;
    for (const auto& o : options) k += o.toStdString() + "\x1e";
    return k + "\x1f" + std::to_string(i);
}

/// Plays story::start() to the fight with «одиночество» (or to the end), `pick` choosing at every non-clicker choice.
template <typename Pick>
Playthrough play(Pick&& pick) {
    Playthrough run;
    kn::Director d;
    auto r = d.start(story::start);
    for (int guard = 0; guard < 200'000; ++guard) {
        if (r.wait == kn::Wait::CLICK) {
            r = d.advance();
            continue;
        }
        if (r.wait != kn::Wait::CHOICE) return run;
        if (atAlone(d)) {
            run.yara = gYara;
            return run;
        }
        size_t i = 0;
        if (d.choiceStyle().clicker) {
            i = clickerPick(d);
        } else {
            i = std::min(pick(d.options()), d.options().size() - 1);
            run.keys.push_back(optionKey(d.options(), i));
            if (i != 0) run.picked.push_back(d.options()[i]);
            run.picks.push_back(i);
            run.counts.push_back(d.options().size());
        }
        r = d.choose(i);
    }
    return run;
}

struct Observer {
    Observer() { story::detail::ledgerObserver = observe; }
    ~Observer() { story::detail::ledgerObserver = nullptr; }
};

}   // namespace

/// No playthrough can bring more: the ledger clamps the bond, the ceiling is within the clamp.
TEST(Alone, YaraBondNeverAboveTheCeiling) {
    story::Ledger L;
    L.add({ .papikBondToYara = 1'000 });
    EXPECT_LE(story::beforeparty::not_two_days::yaraBondMaxAtAlone, L.bonds.papikBondToYara) << "the ceiling is above what the bond can ever be";
    EXPECT_GT(story::beforeparty::not_two_days::yaraBondMaxAtAlone, 0);
}

TEST(Alone, YaraBondCeilingIsReached) {
    Observer observer;
    size_t next = 0;
    const auto run = play([&](const std::vector<AString>& options) -> size_t {
        if (next >= ROUTE.size()) return 0;
        const auto it = std::ranges::find(options, ROUTE[next]);
        if (it == options.end()) return 0;
        ++next;
        return size_t(it - options.begin());
    });
    EXPECT_EQ(next, ROUTE.size()) << "ROUTE's option «" << (next < ROUTE.size() ? ROUTE[next] : AString()) << "» was never offered";
    ASSERT_TRUE(run.yara) << "ROUTE no longer reaches «одиночество»: KN_ALONE_SEARCH=<runs> finds a new one";
    EXPECT_EQ(*run.yara, story::beforeparty::not_two_days::yaraBondMaxAtAlone)
        << "ROUTE brings papikBondToYara " << *run.yara << " to «одиночество», the ceiling is " << story::beforeparty::not_two_days::yaraBondMaxAtAlone
        << ": set story::beforeparty::not_two_days::yaraBondMaxAtAlone (events/Ch7.h) to the real maximum (KN_ALONE_SEARCH=<runs>)";
}

/// The search for the maximum: random players, then fans of the bond at the fight (an option is worth the best playthrough
/// that took it), then a hill climb: every choice of the best route tried with every other option, the rest played on by
/// the old picks or by the fans, until nothing raises the bond. Prints the best route as ROUTE wants it.
TEST(Alone, YaraBondSearch) {
    const char* env = std::getenv("KN_ALONE_SEARCH");
    if (!env) GTEST_SKIP() << "KN_ALONE_SEARCH=<runs> to search for the highest Yara bond at «одиночество»";
    const size_t runs = size_t(std::atoi(env));
    Observer observer;
    std::map<std::string, double> learnt;   // optionKey → the best score of a playthrough that took it
    const auto score = [](const Playthrough& r) { return r.yara ? 100.0 + *r.yara : 0.0; };
    std::mt19937_64 rng(std::getenv("KN_ALONE_SEED") ? std::atoi(std::getenv("KN_ALONE_SEED")) : 1);
    const auto fanPick = [&](const std::vector<AString>& options) -> size_t {
        std::vector<size_t> top;
        double topScore = -1;
        for (size_t i = 0; i < options.size(); ++i) {
            const auto it = learnt.find(optionKey(options, i));
            const double m = it == learnt.end() ? 1e9 : it->second;   // unknown first
            if (m > topScore) {
                topScore = m;
                top.clear();
            }
            if (m == topScore) top.push_back(i);
        }
        return top[rng() % top.size()];
    };
    Playthrough best;
    std::map<int, size_t> histogram;
    const auto learn = [&](Playthrough run) {
        for (const auto& k : run.keys) learnt[k] = std::max(learnt[k], score(run));
        if (run.yara) ++histogram[*run.yara];
        if (run.yara && (!best.yara || *run.yara > *best.yara)) best = std::move(run);
    };
    for (size_t n = 0; n < runs; ++n) {
        const bool fan = n >= runs / 4;
        learn(play([&](const std::vector<AString>& options) -> size_t {
            if (!fan || rng() % 100 < 10) return rng() % options.size();   // 10%: a stray step
            return fanPick(options);
        }));
    }
    for (const auto& [yara, count] : histogram) std::cout << "yara " << yara << " at the fight: " << count << " runs\n";
    ASSERT_TRUE(best.yara) << "no run reached «одиночество»";
    for (bool better = true; better;) {
        better = false;
        const auto base = best;
        for (size_t k = 0; k < base.picks.size() && !better; ++k) {
            for (size_t j = 0; j < base.counts[k] && !better; ++j) {
                if (j == base.picks[k]) continue;
                for (bool byFans : { false, true }) {
                    size_t c = 0;
                    auto run = play([&](const std::vector<AString>& options) -> size_t {
                        const size_t at = c++;
                        if (at < k) return base.picks[at];
                        if (at == k) return j;
                        if (byFans) return fanPick(options);
                        return at < base.picks.size() ? base.picks[at] : 0;
                    });
                    const bool up = run.yara && *run.yara > *best.yara;
                    learn(std::move(run));
                    if (up) {
                        std::cout << "climb: papikBondToYara " << *best.yara << "\n";
                        better = true;
                        break;
                    }
                }
            }
        }
    }
    std::cout << "best: papikBondToYara " << *best.yara << " at «одиночество»; ROUTE:\n";
    for (const auto& p : best.picked) {
        std::string escaped;
        for (char c : p.toStdString()) {
            if (c == '"' || c == '\\') escaped += '\\';
            escaped += c;
        }
        std::cout << "\"" << escaped << "\",\n";
    }
}
