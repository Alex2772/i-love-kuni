// data/stats/catalog.json: every choice the play statistics count (kn::StatsChoice), as the walk of every branch of
// story::start() meets it: chapter, prompt, options and the panel it is made on. «Глобальная статистика» draws only these,
// with these texts and pictures; the server gives numbers and nothing else (docs/ANALYTICS.md «Каталог выборов»). The
// server keeps a copy of it to drop made-up choices.
//
// The file is the walk's output: when the story changes, the test writes the new one into data/stats/ and fails, so the
// change gets committed with the story (and the release carries the catalog of its own build).
#include "infra/SharedWalk.h"

#include <gtest/gtest.h>
#include <kn/Stats.h>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <sstream>

namespace {

namespace fs = std::filesystem;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "data") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "data/ and story/src not found above " << fs::current_path();
    return {};
}

/// A choice as one path met it: `steps` (clicks before it) orders the catalog the way a reader meets the choices.
struct Met {
    uint64_t steps = 0;
    kn::StatsChoice choice;
};

struct Collected {
    std::mutex lock;
    std::map<std::pair<AString, AString>, std::vector<Met>> met;   // (chapter, prompt) → every meeting
};

Collected& collected() {
    static Collected c;
    return c;
}

Collected& supplemental() {
    static Collected c;
    return c;
}

kn::ExploreCheck collect(Collected& c) {
    return [&c](const kn::Director& d) -> AString {
        auto choice = d.statsChoice();
        if (!choice) return {};
        std::lock_guard guard(c.lock);
        auto& all = c.met[{ choice->chapter, choice->prompt }];
        const uint64_t steps = d.position().steps;
        // the same choice at the same place on many paths: keep one per distinct look
        const bool known = std::ranges::any_of(all, [&](const Met& m) {
            return m.steps == steps && m.choice.options == choice->options && m.choice.art == choice->art;
        });
        if (!known) all.push_back({ steps, std::move(*choice) });
        return {};
    };
}

const size_t CATALOG = walk::add("ChoiceCatalog.UpToDate", [] { return collect(collected()); }, walk::startOnly);
// Cover the combination of choices leading to Yara's refusal, now the only route to the solo party on Friday.
const size_t YARA_REFUSAL = walk::add("ChoiceCatalog.UpToDate", [] { return collect(supplemental()); },
                                      [](const AString& entry) { return entry == "friday_yara_refuses"; });

/// Supplement missing choices without changing the order or art of those already seen from the start.
void mergeSupplemental() {
    auto& main = collected().met;
    uint64_t lastStep = 0;
    for (const auto& [key, meetings] : main) {
        for (const auto& m : meetings) lastStep = std::max(lastStep, m.steps);
    }
    for (auto& [key, meetings] : supplemental().met) {
        if (main.contains(key)) continue;
        for (auto& m : meetings) m.steps += lastStep + 1;
        main.emplace(key, std::move(meetings));
    }
}

/// The text of an art, for a stable order among meetings at the same step.
std::string artKey(const AOptional<kn::ChoiceArt>& art) {
    if (!art) return {};
    std::ostringstream s;
    s << art->image.toStdString() << ' ' << art->focus.x << ' ' << art->focus.y << ' ' << art->zoom;
    return s.str();
}

/// One entry per choice, whatever thread met what first: the earliest meeting (fewest clicks, then the texts) gives the
/// options' order and the picture; options other paths showed (a condition adds one) follow, sorted.
kn::stats::Catalog build() {
    struct Entry {
        uint64_t steps;
        kn::stats::CatalogChoice choice;
    };
    std::vector<Entry> entries;
    for (auto& [key, all] : collected().met) {
        std::ranges::sort(all, [](const Met& a, const Met& b) {
            if (a.steps != b.steps) return a.steps < b.steps;
            if (a.choice.options != b.choice.options) return a.choice.options < b.choice.options;
            return artKey(a.choice.art) < artKey(b.choice.art);
        });
        const auto& first = all.front();
        kn::stats::CatalogChoice c { .chapter = key.first, .prompt = key.second };
        for (const auto& o : first.choice.options) c.options.push_back(o);
        std::vector<AString> extra;
        for (const auto& m : all) {
            for (const auto& o : m.choice.options) {
                if (!c.options.contains(o) && std::ranges::find(extra, o) == extra.end()) extra.push_back(o);
            }
        }
        std::ranges::sort(extra);
        for (auto& o : extra) c.options.push_back(std::move(o));
        if (const auto& art = first.choice.art) {
            c.art = kn::stats::Art { .image = art->image, .x = art->focus.x, .y = art->focus.y, .zoom = art->zoom };
        }
        entries.push_back({ first.steps, std::move(c) });
    }
    std::ranges::sort(entries, [](const Entry& a, const Entry& b) {
        if (a.steps != b.steps) return a.steps < b.steps;
        return std::tie(a.choice.chapter, a.choice.prompt) < std::tie(b.choice.chapter, b.choice.prompt);
    });
    kn::stats::Catalog out;
    for (auto& e : entries) out.push_back(std::move(e.choice));
    return out;
}

}   // namespace

TEST(ChoiceCatalog, UpToDate) {
    const auto& reports = walk::reports(CATALOG);
    for (const auto& [entry, r] : reports) {
        ASSERT_EQ(r.truncated, 0u) << walk::what(entry) << ": the walk was cut, the catalog would miss choices";
    }
    const auto& refusal = walk::reports(YARA_REFUSAL);
    ASSERT_EQ(refusal.size(), 1u);
    ASSERT_EQ(refusal.front().second.truncated, 0u);
    mergeSupplemental();
    const auto catalog = build();
    ASSERT_FALSE(catalog.empty()) << "the walk met no choice";
    // one choice per line: a diff of the file shows which choices a story change touched
    AString json = kn::stats::catalogJson(catalog);
    json.replaceAll(R"({"chapter":)", "\n" R"({"chapter":)");
    json += "\n";

    const fs::path file = repoRoot() / "data" / "stats" / "catalog.json";
    std::string was;
    if (std::ifstream in(file); in) was.assign(std::istreambuf_iterator<char>(in), {});
    if (was == json.toStdString()) return;
    fs::create_directories(file.parent_path());
    std::ofstream out(file);
    out << json.toStdString();
    out.close();
    ASSERT_TRUE(out) << "could not write " << file;
    if (std::getenv("KN_CATALOG_WRITE")) return;
    ADD_FAILURE() << file << " was out of date with the story and has been rewritten (" << catalog.size()
                  << " choices): commit it, and upload it to the server (docs/ANALYTICS.md «Каталог выборов»)";
}
