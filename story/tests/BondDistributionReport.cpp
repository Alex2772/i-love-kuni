// What the bonds (events/Ledger.h, `Bonds`) really are at the moments the thresholds are checked, over whole playthroughs
// of story::start(). The full tree of branches is far too big to walk, so this plays N random players (every visible
// option at every choice equally likely) and, for the ceiling, «fan» players: per bond, at each choice the option that
// raised that bond most (what every option does is learnt on the way: the change of the bond across each taken option).
//
// A check point is a KN_IF/KN_WHY on a threshold: its editor hint («… >= Thresholds::yaraInvite = true») shows on the
// pages built under it; the first wait it shows on is the check, and the ledger as the last `apply` left it is the value
// right before it (Ledger.h `detail::ledgerObserver`). The routes that never reach a check never record it.
//
// A clicker (kn::clicker) is won by every player: it is a skill check, not a choice.
//
// Always passes; runs only with KN_BOND_REPORT=<out.json> (KN_BOND_RANDOM=<runs>, KN_BOND_FAN=<runs per bond>).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>
#include <story/events/Ledger.h>

#include <algorithm>
#include <array>
#include <cstdlib>
#include <fstream>
#include <map>
#include <mutex>
#include <random>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr std::array<const char*, 10> FIELDS = { "papikBondToKuni", "papikPerceivesKuniAsDaughter", "kunisCharacterDevelopment", "papikBondToNika",
                                                "papikBondToYara", "papikBondToMei", "papikSelfCare", "papikOpenToWorld", "flirts", "talkedToYara" };
using Snapshot = std::array<int, FIELDS.size()>;

constexpr Snapshot snapshotOf(const story::Ledger& L) {
    const auto& b = L.bonds;
    return { b.papikBondToKuni, b.papikPerceivesKuniAsDaughter, b.kunisCharacterDevelopment, b.papikBondToNika,
             b.papikBondToYara, b.papikBondToMei, b.papikSelfCare, b.papikOpenToWorld, L.flirts,
             int(L.moments.has(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)) };
}

thread_local Snapshot gLast = snapshotOf(story::Ledger {});

struct Observation {
    std::string threshold;
    std::string expression;
    bool pass = false;
    Snapshot at {};
};

struct Playthrough {
    std::string kind;   // "random" or "fan:<field>"
    std::vector<Observation> observations;
    std::string ending;
    Snapshot last {};
    std::vector<std::pair<std::string, Snapshot>> chapters;   // the ledger at each chapter card
    std::vector<std::string> keys;   // the options taken (optionKey)
};

/// How well a playthrough did for the fan of `field`: the furthest check of its road reached (20 each) plus the highest
/// value of the bond seen; so the fan climbs to the scenes where the bond is checked at all, then the bond itself.
double score(const Playthrough& run, size_t field) {
    if (field == 9) {   // the slot of «talkedToYara» is a fan of «Yara's bond at the fight with the loneliness» (the boss of the move)
        for (const auto& o : run.observations) {
            if (o.threshold == "aloneFight") return 1'000 + o.at[4];
        }
        return score(run, 4);
    }
    static const std::map<std::string, int> YARA = { { "yaraCall", 1 }, { "epilogueYara", 1 }, { "yaraInvite", 2 }, { "yaraGoesHome", 3 } };
    static const std::map<std::string, int> NIKA = { { "nikaVisit", 1 }, { "epilogueNika", 1 }, { "nikaMoveTalk", 2 } };
    int stage = int(run.chapters.size()) / 4;
    int top = run.last[field];
    for (const auto& c : run.chapters) top = std::max(top, c.second[field]);
    for (const auto& o : run.observations) {
        top = std::max(top, o.at[field]);
        const auto& road = field == 4 ? YARA : NIKA;
        if (field != 4 && field != 3) continue;
        if (const auto it = road.find(o.threshold); it != road.end()) stage = std::max(stage, it->second * 4);
    }
    return stage * 20 + top;
}

/// What each option led to (the mean `score` of the playthroughs that took it): the fan players read it.
class Learnt {
public:
    void finish(const Playthrough& run) const {
        std::array<double, FIELDS.size()> scores {};
        for (size_t f = 0; f < FIELDS.size(); ++f) scores[f] = score(run, f);
        std::unique_lock lock(mMutex);
        for (const auto& key : run.keys) {
            auto& e = mTable[key];
            for (size_t f = 0; f < FIELDS.size(); ++f) e.sum[f] += scores[f];
            ++e.count;
        }
    }
    [[nodiscard]] AOptional<double> mean(const std::string& key, size_t field) const {
        std::unique_lock lock(mMutex);
        const auto it = mTable.find(key);
        if (it == mTable.end()) return std::nullopt;
        return it->second.sum[field] / it->second.count;
    }

private:
    struct Entry {
        std::array<double, FIELDS.size()> sum {};
        int count = 0;
    };
    mutable std::mutex mMutex;
    mutable std::map<std::string, Entry> mTable;
};

std::string optionKey(const std::vector<AString>& options, size_t i) {
    std::string k;
    for (const auto& o : options) k += o.toStdString() + "\x1e";
    return k + "\x1f" + std::to_string(i);
}

std::string stripVerdict(std::string text) {
    for (const char* tail : { " = true", " = false" }) {
        const std::string t = tail;
        if (text.size() >= t.size() && text.compare(text.size() - t.size(), t.size(), t) == 0) text.resize(text.size() - t.size());
    }
    return text;
}

/// The thresholds a hint is a check of.
std::vector<std::string> thresholdsIn(const std::string& expression) {
    static const std::regex NAME(R"((?:Thresholds|T)::(\w+))");
    std::vector<std::string> names;
    for (std::sregex_iterator it(expression.begin(), expression.end(), NAME), end; it != end; ++it) names.push_back((*it)[1]);
    if (expression.find("yaraCalls(") != std::string::npos) names.emplace_back("yaraCall");   // ch7::yaraCalls
    return names;
}

/// `field` < 0: a random player; otherwise a fan of FIELDS[field].
Playthrough play(const Learnt& learnt, int field, uint64_t seed) {
    std::mt19937_64 rng(seed);
    Playthrough run { .kind = field < 0 ? "random" : std::string("fan:") + FIELDS[size_t(field)] };
    gLast = snapshotOf(story::Ledger {});
    kn::Director director;
    std::set<std::string> seen;
    std::string chapterSeen;
    bool garage = false;
    bool fought = false;
    bool visitSeen = false;
    auto look = [&] {
        if (director.page().chapterTitle && director.page().chapterTitle->toStdString() != chapterSeen) {
            chapterSeen = director.page().chapterTitle->toStdString();
            run.chapters.emplace_back(chapterSeen, gLast);
        }
        // «yaraCall» is checked inside a function whose KN_IF shows no page when she stays quiet: the first page of her
        // scene is the value before the check if it came, else the value at the next check (the Nika visit, below)
        if (!garage && std::ranges::any_of(director.page().panels, [](const auto& p) { return p.origin.contains("YaraGarage.cpp"); })) {
            garage = true;
            if (gLast[9]) run.observations.push_back({ "yaraCall", "(the first page of 03_yara_garage)", true, gLast });
        }
        if (!visitSeen && std::ranges::any_of(director.page().panels, [](const auto& p) { return p.origin.contains("05_one_shirt/Nika.cpp"); })) {
            visitSeen = true;   // c7NikaVisit: the first page is the bond before the check, whichever way it goes
            run.observations.push_back({ "nikaVisit", "(the first page of 05_one_shirt/Nika.cpp)", true, gLast });
            if (!garage && gLast[9]) run.observations.push_back({ "yaraCall", "(no page of 03_yara_garage: quiet)", false, gLast });
        }
        for (const auto& hint : director.page().hints) {
            const auto text = hint.text.toStdString();
            const auto expression = stripVerdict(text);
            const auto names = thresholdsIn(expression);
            if (names.empty() || !seen.insert(expression).second) continue;
            if (std::ranges::count(names, "nikaVisit")) continue;   // the hint shows only on the quiet branch: see above
            const bool pass = text.size() > expression.size() && text.back() == 'e';   // « = true»
            for (const auto& n : names) run.observations.push_back({ n, expression, pass, gLast });
        }
    };
    auto r = director.start(story::start);
    for (bool done = false; !done;) {
        look();
        switch (r.wait) {
            case kn::Wait::CHOICE: {
                {
                    size_t pick = rng() % r.options.size();
                    if (field >= 0) {
                        // unknown options are tried first, else the best known, ties at random
                        std::vector<size_t> best;
                        double top = -1e9;
                        bool unknown = false;
                        for (size_t i = 0; i < r.options.size(); ++i) {
                            const auto m = learnt.mean(optionKey(r.options, i), size_t(field));
                            if (!m) {
                                if (!unknown) best.clear();
                                unknown = true;
                                best.push_back(i);
                                continue;
                            }
                            if (unknown) continue;
                            if (*m > top) {
                                top = *m;
                                best.clear();
                            }
                            if (*m == top) best.push_back(i);
                        }
                        pick = unknown || rng() % 100 >= 15 ? best[rng() % best.size()] : pick;   // 15%: a stray step
                    }
                    if (const auto& clicker = director.choiceStyle().clicker) {
                        pick = 0;   // a clicker is a fight the player wins (clicks::Outcome::WON), not a coin
                        // the boss «одиночество» of the move (09_not_two_days/MoscowRelocation.cpp): the bond he comes to it with
                        if (!fought && (clicker->name.contains("одиночество") || clicker->name.contains("переезд"))) {
                            fought = true;   // «одиночество» lands after «переезд» in the same fight (ClickerSequel): the same bond
                            run.observations.push_back({ "aloneFight", "ch7::aloneFoe fight", true, gLast });
                        }
                    }
                    const auto key = optionKey(r.options, pick);
                    run.keys.push_back(key);
                    r = director.choose(pick);
                }
                break;
            }
            case kn::Wait::CLICK: r = director.advance(); break;
            case kn::Wait::ENDING:
                run.ending = (kn::toString(r.ending.kind) + ":" + r.ending.title).toStdString();
                done = true;
                break;
            default: done = true; break;
        }
    }
    run.last = gLast;
    learnt.finish(run);
    return run;
}

std::string jsonString(const std::string& s) {
    std::string o = "\"";
    for (const char c : s) {
        if (c == '"' || c == '\\') o += '\\';
        if (c == '\n') o += "\\n";
        else o += c;
    }
    return o + "\"";
}

}   // namespace

TEST(Story, BondDistributionReport) {
    const char* out = std::getenv("KN_BOND_REPORT");   // KN_BOND_SEED=<n>: another sample (parallel processes, merge the files)
    if (!out) GTEST_SKIP() << "KN_BOND_REPORT=<file.json> to write the report";
    const auto count = [](const char* env, size_t fallback) { return std::getenv(env) ? size_t(std::atoi(std::getenv(env))) : fallback; };
    const size_t randomRuns = count("KN_BOND_RANDOM", 2'000);
    const size_t fanRuns = count("KN_BOND_FAN", 30);

    story::detail::ledgerObserver = [](const story::Ledger& L) { gLast = snapshotOf(L); };
    struct Reset {
        ~Reset() { story::detail::ledgerObserver = nullptr; }
    } reset;

    const uint64_t seed = count("KN_BOND_SEED", 0) * 1'000'000'000;
    static Learnt learnt;
    std::vector<Playthrough> runs;
    for (size_t i = 0; i < randomRuns; ++i) runs.push_back(play(learnt, -1, seed + i + 1));
    // the fan players learn from the random ones and from each other: a few rounds per bond
    for (size_t round = 0; round < fanRuns; ++round) {
        for (size_t f = 0; f < FIELDS.size(); ++f) runs.push_back(play(learnt, int(f), seed + 1'000'000 + round * 100 + f));
    }

    std::ofstream file(out);
    file << "{\"fields\":[";
    for (size_t i = 0; i < FIELDS.size(); ++i) file << (i ? "," : "") << jsonString(FIELDS[i]);
    file << "],\"runs\":[\n";
    for (size_t r = 0; r < runs.size(); ++r) {
        const auto& run = runs[r];
        file << (r ? ",\n" : "") << "{\"kind\":" << jsonString(run.kind) << ",\"ending\":" << jsonString(run.ending) << ",\"last\":[";
        for (size_t i = 0; i < FIELDS.size(); ++i) file << (i ? "," : "") << run.last[i];
        file << "],\"chapters\":[";
        for (size_t c = 0; c < run.chapters.size(); ++c) {
            file << (c ? "," : "") << "{\"t\":" << jsonString(run.chapters[c].first) << ",\"v\":[";
            for (size_t i = 0; i < FIELDS.size(); ++i) file << (i ? "," : "") << run.chapters[c].second[i];
            file << "]}";
        }
        file << "],\"obs\":[";
        for (size_t o = 0; o < run.observations.size(); ++o) {
            const auto& ob = run.observations[o];
            file << (o ? "," : "") << "{\"t\":" << jsonString(ob.threshold) << ",\"e\":" << jsonString(ob.expression) << ",\"p\":" << int(ob.pass) << ",\"v\":[";
            for (size_t i = 0; i < FIELDS.size(); ++i) file << (i ? "," : "") << ob.at[i];
            file << "]}";
        }
        file << "]}";
    }
    file << "\n]}\n";
    SUCCEED();
}
