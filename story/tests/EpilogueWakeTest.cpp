// The common epilogue opener (Epilogues.cpp epWake): the morning (the caller says which), the monitor. Guards for full-w7-H/I1.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>
#include <story/05_beforeparty/01_invitation/Scenes.h>

#include <functional>
#include <set>

namespace {

/// The tail of the wake box (Epilogues.cpp epWake): its first part is the caller's time.
constexpr const char* WAKE = "Свет — из окна, не от монитора.";
/// 💸 wakes the same night as the empty wallet (EpilogueOnePercent.cpp, author 2026-12-03: night, not day).
constexpr const char* WAKE_NIGHT = "Свет — только от монитора.";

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
    const char* wake = WAKE;
};

std::vector<Case> cases() {
    using T = story::Thresholds;
    static const story::Ch7Result ch7 {};
    auto onePercent = [](const story::Ledger& L) { return story::epilogueOnePercent(L, ch7); };
    // the deeds of the 🪂 endings are on the ledger (events/OneParty.cpp): the ticket and the farewell party, the party with
    // Yara and the night
    static const story::Ch7Result moved { .move = story::ch7::Move::TICKET, .friday = story::ch7::FridayAlone {}, .barsuk = story::ch7::Barsuk::FAREWELL };
    static const story::Ch7Result home { .friday = story::ch7::FridayYara {}, .yaraCame = true, .yaraHome = true };
    // coroutines themselves: the ledger copy lives in their frame
    auto nika = [](story::Ledger L) -> kn::Scene<> {
        L.apply(story::ch7::OneWayTicket {}, story::ch7::PartyAttended {});
        co_await story::epilogueJumpNika(L, moved, {});
    };
    auto yara = [](story::Ledger L) -> kn::Scene<> {
        L.apply(story::ch7::PartyAttended {}, story::ch7::YaraHome {});
        L.moments.add(story::Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST);   // the balcony of the party (PartyYara.cpp)
        co_await story::epilogueJumpYara(L, home);
    };
    auto paw = [](const story::Ledger& L) { return story::epiloguePaw(L, ch7); };
    return {
        { "💸 alone", onePercent, ledger(0), WAKE_NIGHT },
        { "💸 hug", onePercent, ledger(T::onePercentHugKuni), WAKE_NIGHT },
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

/// The wake box (epWake: «… Свет — из окна, не от монитора.») under two boxes already in that morning read as a jump back,
/// and Barsuk's Thursday 22:10 under «…Утро.» jumped time on one page (full-w7-I1 p18, full-w7-I2 p30): the time opens the
/// wake page, its evening is elsewhere.
TEST(EpilogueWake, TheTimeJumpOpensAMorningPage) {
    for (const auto& c : cases()) {
        bool seen = false;
        eachPage(c, [&](const std::vector<AString>& texts) -> AString {
            bool wake = false;
            for (const auto& t : texts) wake |= t.contains(c.wake);
            if (!wake) return {};
            seen = true;
            if (!texts.front().contains(c.wake)) return "the wake box is not the first box of its page";
            if (c.wake == WAKE_NIGHT) return texts.front().contains("Вечер") ? AString() : "the night wake box names no evening: " + texts.front();
            if (!texts.front().contains("Утро") && !texts.front().contains("утро")) return "the wake box names no morning: " + texts.front();
            for (const auto& t : texts) {
                if (t.contains("вечер") || t.contains("Вечер") || t.contains("22:")) return "the wake morning page has an evening on it: " + t;
            }
            return {};
        });
        EXPECT_TRUE(seen) << c.name << ": no wake page";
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
/// says it is the same day. And no «три/две недели» at all: Barsuk's Friday is a week after the invitation, before the
/// Final; the epilogues come after it (TASK_game_ending_refactor.md, the one-week timeline).
TEST(EpilogueWake, TheTimeJumpIsSaidOnce) {
    for (const auto& c : cases()) {
        std::set<std::string> said;   // the check runs on every step of a page: count the boxes, not the steps
        eachPage(c, [&](const std::vector<AString>& texts) -> AString {
            for (const auto& t : texts) {
                if (t.contains(c.wake)) said.insert(t.toStdString());
                for (const char* weeks : { "три недели", "Три недели", "две недели", "Две недели" }) {
                    if (t.contains(weeks)) return "an old timeline in an epilogue after chapter 11: " + t;
                }
            }
            return {};
        });
        EXPECT_EQ(said.size(), 1u) << c.name;
    }
}
