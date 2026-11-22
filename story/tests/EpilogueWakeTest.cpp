// The common epilogue opener (Epilogues.cpp epWake): three weeks later, morning, the monitor. Guards for full-w7-H/I1.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>
#include <story/ch7/Scenes.h>

#include <functional>
#include <set>

namespace {

using Epilogue = std::function<kn::Scene<>(const story::Ledger&)>;

story::Ledger ledger(int kuni) {
    story::Ledger L;
    L.bonds.papikBondToKuni = kuni;
    return L;
}

struct Case {
    const char* name;
    Epilogue run;
    story::Ledger L;
};

std::vector<Case> cases() {
    using T = story::Thresholds;
    static const story::Ch7Result ch7 {};
    auto onePercent = [](const story::Ledger& L) { return story::epilogueOnePercent(L, ch7); };
    auto nika = [](const story::Ledger& L) { return story::epilogueJumpNika(L, ch7); };
    auto yara = [](const story::Ledger& L) { return story::epilogueJumpYara(L, ch7); };
    auto paw = [](const story::Ledger& L) { return story::epiloguePaw(L, ch7); };
    return {
        { "💸 alone", onePercent, ledger(0) },
        { "💸 hug", onePercent, ledger(T::onePercentHugKuni) },
        { "🪂 Nika", nika, ledger(0) },
        { "🪂 Yara", yara, ledger(0) },
        { "🐾", paw, ledger(0) },
    };
}

/// Runs the epilogue and calls `onPage` with every bubble text of the page shown, in order.
void eachPage(const Case& c, const std::function<AString(const std::vector<AString>&)>& onPage) {
    auto L = c.L;
    auto run = c.run;
    auto entry = [L, run]() -> kn::Scene<> { co_await run(L); };
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        std::vector<AString> texts;
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) texts.push_back(b.text);
            if (p.screen) {
                for (const auto& l : p.screen->lines) texts.push_back(l);
            }
        }
        return onPage(texts);
    };
    for (const auto& e : kn::exploreCoverage(entry, check).errors) ADD_FAILURE() << c.name << ": " << e;
}

}   // namespace

/// «Прошло три недели» under two boxes already in that morning read as a jump back, and Barsuk's Thursday 22:10 under
/// «…Утро.» jumped time on one page (full-w7-I1 p18, full-w7-I2 p30): the jump opens the wake page, its evening is elsewhere.
TEST(EpilogueWake, TheTimeJumpOpensAMorningPage) {
    for (const auto& c : cases()) {
        eachPage(c, [](const std::vector<AString>& texts) -> AString {
            bool wake = false;
            for (const auto& t : texts) wake |= t.contains("Прошло три недели");
            if (!wake) return {};
            if (!texts.front().contains("Прошло три недели")) return "«Прошло три недели» is not the first box of its page";
            for (const auto& t : texts) {
                if (t.contains("вечер") || t.contains("Вечер") || t.contains("22:")) return "the wake morning page has an evening on it: " + t;
            }
            return {};
        });
    }
}

/// 💸: when she writes him that night (the hug), her name is on the monitor; the empty «name = » cursor read as «её стёрли»
/// (full-w7-I1 p18/p20, both readers). Without the hug the cursor stays empty.
TEST(EpilogueWake, OnePercentNameMatchesHerFate) {
    for (const auto& c : cases()) {
        if (!AString(c.name).contains("💸")) continue;
        const bool hug = AString(c.name).contains("hug");
        bool cursor = false, named = false;
        eachPage(c, [&](const std::vector<AString>& texts) -> AString {
            for (const auto& t : texts) {
                cursor |= t.contains("урсор мигает после «name");
                named |= t.contains("name = \"Kuni\"");   // on the monitor itself: the box no longer repeats it (full-w8-I1 p19)
            }
            return {};
        });
        EXPECT_EQ(cursor, !hug) << c.name;
        EXPECT_EQ(named, hug) << c.name;
    }
}

/// «Прошло три недели» on the morning and «Три недели прошло» on the night page right after it read as two jumps, and the
/// order of the morning and the evening was lost (full-w8-I1 p19/p20, both readers): the jump is said once, the night page
/// says it is the same day.
TEST(EpilogueWake, TheThreeWeeksAreSaidOnce) {
    for (const auto& c : cases()) {
        std::set<std::string> said;   // the check runs on every step of a page: count the boxes, not the steps
        eachPage(c, [&](const std::vector<AString>& texts) -> AString {
            for (const auto& t : texts) {
                // the jump itself, not a line about those weeks: Kuni's «три недели готовилась» in 🪂 Nika is not a jump
                const bool jump = t.contains("Прошло три недели") || t.contains("прошло три недели") || t.contains("Три недели прошло") ||
                                  t.contains("три недели прошло");
                if (jump) said.insert(t.toStdString());
            }
            return {};
        });
        EXPECT_LE(said.size(), 1u) << c.name;
    }
}
