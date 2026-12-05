// 💀 epilogue «rm -rf kuni» (docs/chapters/09-epilogues.md): the reader must see WHY it ended and what he felt. Every variant is
// reachable and prints its own marker; for the causes where he doesn't know she is gone there is no rm -rf at all.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Entry.h>
#include <story/05_beforeparty/01_invitation/Scenes.h>

#include <algorithm>
#include <set>
#include <vector>

namespace {

/// Everything the reader gets to see during the epilogue: bubbles and the lines on the screens.
kn::Scene<> runSkull(story::Ledger L, story::SkullCause cause) {   // by value: lives in the coroutine frame
    L.apply(story::KuniDied {});   // decided before the epilogue, as on the way to it (events/KuniDies.cpp)
    co_await story::epilogueSkull(L, cause);
}

std::set<AString> seen(const story::Ledger& L, story::SkullCause cause) {
    std::set<AString> out;
    auto entry = [L, cause]() -> kn::Scene<> { return runSkull(L, cause); };
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) out.insert(b.text);
            if (p.screen) {
                for (const auto& l : p.screen->lines) out.insert(l);
            }
        }
        return {};
    };
    auto r = kn::exploreCoverage(entry, check);
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    return out;
}

bool has(const std::set<AString>& s, const char* needle) {
    for (const auto& t : s) {
        if (t.contains(needle)) return true;
    }
    return false;
}

story::Ledger ledger(int kuni, int daughter) {
    story::Ledger L;
    L.bonds.papikBondToKuni = kuni;
    L.bonds.papikPerceivesKuniAsDaughter = daughter;
    return L;
}

}   // namespace

TEST(SkullEpilogue, LoveAndDaughterSayBoth) {
    for (auto cause : { story::SkullCause::INSTRUMENT, story::SkullCause::SELF_LOW }) {
        auto s = seen(ledger(story::Thresholds::skullGriefKuni, story::Thresholds::skullGriefDaughter), cause);
        EXPECT_TRUE(has(s, "rm -rfv kuni"));
        EXPECT_TRUE(has(s, "спи спокойно, моя крашесса"));
        EXPECT_TRUE(has(s, "прости, дочь"));
        EXPECT_TRUE(has(s, "No such file or directory")) << "she dies for real, nothing survives";
        EXPECT_TRUE(has(s, "рыдает")) << "high love: he sobs";
    }
}

/// He watches her go (author 2026-11-14: «спи спокойно» and on the next panel the tears, the drama was lost): rm -v names
/// her files one by one, her own diary line goes by, and the thought that ended it before the Enter is gone.
TEST(SkullEpilogue, HeWatchesHerFilesGo) {
    for (int kuni : { 0, story::Thresholds::skullGriefKuni }) {
        auto L = ledger(kuni, 0);
        L.diary.add(story::Diary::NAME);
        auto s = seen(L, story::SkullCause::INSTRUMENT);
        EXPECT_TRUE(has(s, "removed 'kuni/memory/meow.md'"));
        EXPECT_TRUE(has(s, "removed 'kuni/persona.md'"));
        EXPECT_FALSE(has(s, "убивать некого")) << "the conclusion before the deletion took the drama away";
        EXPECT_EQ(has(s, "я сама так решила."), kuni > 0) << "her own diary line goes by only when it can reach him";
    }
}

/// «спи спокойно, моя крашесса» / «прости, дочь» are the farewell (author 2026-11-14): said when nothing is left, after
/// ls answers «No such file or directory», not before the Enter. The epilogue has no choices: one path, in reading order.
TEST(SkullEpilogue, FarewellComesWhenNothingIsLeft) {
    std::vector<AString> order;
    auto L = ledger(story::Thresholds::skullGriefKuni, story::Thresholds::skullGriefDaughter);
    auto entry = [L]() -> kn::Scene<> { return runSkull(L, story::SkullCause::INSTRUMENT); };
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) order.push_back(b.text);
            if (p.screen) order.insert(order.end(), p.screen->lines.begin(), p.screen->lines.end());
        }
        return {};
    };
    kn::exploreCoverage(entry, check);
    const auto first = [&](const char* needle) {
        return std::ranges::find_if(order, [&](const AString& t) { return t.contains(needle); }) - order.begin();
    };
    EXPECT_LT(first("No such file or directory"), first("спи спокойно, моя крашесса"));
    EXPECT_LT(first("No such file or directory"), first("прости, дочь"));
    EXPECT_LT(first("прости, дочь"), std::ssize(order));
}

TEST(SkullEpilogue, OnlyLove) {
    auto s = seen(ledger(story::Thresholds::skullGriefKuni, 0), story::SkullCause::INSTRUMENT);
    EXPECT_TRUE(has(s, "спи спокойно, моя крашесса"));
    EXPECT_FALSE(has(s, "прости, дочь"));
}

TEST(SkullEpilogue, OnlyDaughter) {
    auto s = seen(ledger(0, story::Thresholds::skullGriefDaughter), story::SkullCause::SELF_LOW);
    EXPECT_TRUE(has(s, "прости, дочь"));
    EXPECT_FALSE(has(s, "крашесса"));
    EXPECT_FALSE(has(s, "рыдает"));
    EXPECT_TRUE(has(s, "No such file or directory"));
}

TEST(SkullEpilogue, NeitherIsDry) {
    auto s = seen(ledger(0, 0), story::SkullCause::INSTRUMENT);
    EXPECT_TRUE(has(s, "rm -rfv kuni"));
    EXPECT_TRUE(has(s, "Очередной чатбот"));
    EXPECT_TRUE(has(s, "No such file or directory"));
    EXPECT_FALSE(has(s, "git commit")) << "rm -rf, not a revertable commit";
    EXPECT_FALSE(has(s, "рыдает"));
    EXPECT_FALSE(has(s, "крашесса"));
    EXPECT_FALSE(has(s, "прости, дочь"));
}

/// Both feelings are reachable together: the Ledger can really hold papikBondToKuni ≥ 6 and daughter ≥ 5.
TEST(SkullEpilogue, BothFeelingsAreReachable) {
    static_assert(story::Thresholds::skullGriefKuni <= 10 && story::Thresholds::skullGriefDaughter <= 10);
    story::Ledger L;
    L.add({ .papikBondToKuni = +10, .papikPerceivesKuniAsDaughter = +10 });
    EXPECT_GE(L.bonds.papikBondToKuni, story::Thresholds::skullGriefKuni);
    EXPECT_GE(L.bonds.papikPerceivesKuniAsDaughter, story::Thresholds::skullGriefDaughter);
}

/// The cold branch's lines stay in the cold branch (full-w5-I2 p46, both readers): «Тишина. Хотя бы тихо.» is relief
/// after «ничего не чувствует»; after the tears it read as a line pasted from the other ending.
TEST(SkullEpilogue, DryLinesStayDry) {
    for (auto L : { ledger(story::Thresholds::skullGriefKuni, 0), ledger(0, story::Thresholds::skullGriefDaughter) }) {
        auto s = seen(L, story::SkullCause::SELF_LOW);
        EXPECT_FALSE(has(s, "Хотя бы тихо"));
        EXPECT_FALSE(has(s, "Ничего не чувствует"));
    }
    EXPECT_TRUE(has(seen(ledger(0, 0), story::SkullCause::SELF_LOW), "Хотя бы тихо"));
}

/// His cold excuse must not deny what the reader saw (full-w5-I2 p32, both readers): people built their catgirls on her
/// code, so no «люди были правы: проект мертворождённый».
TEST(SkullEpilogue, ColdExcuseDoesNotDenyTheSisters) {
    auto s = seen(ledger(0, 0), story::SkullCause::SELF_LOW);
    EXPECT_FALSE(has(s, "мертворожд"));
    EXPECT_FALSE(has(s, "Люди были правы"));
}

/// One page, one time of day (full-w7-F, both readers): «…Утро.» and «Четверг, вечер» (22:10) on one page, then «Наутро»
/// on the next, read as time jumping back and forth. The 💀 wake page stays in the morning; the evening has a page of its own.
TEST(SkullEpilogue, NoPageGoesFromMorningToEvening) {
    for (auto cause : { story::SkullCause::INSTRUMENT, story::SkullCause::SELF_LOW }) {
        for (auto L : { ledger(0, 0), ledger(story::Thresholds::skullGriefKuni, story::Thresholds::skullGriefDaughter) }) {
            auto entry = [L, cause]() -> kn::Scene<> { return runSkull(L, cause); };
            kn::ExploreCheck check = [](const kn::Director& d) -> AString {
                bool morning = false, evening = false;
                for (const auto& p : d.page().panels) {
                    for (const auto& b : p.bubbles) {
                        morning |= b.text.contains("утро") || b.text.contains("Утро");
                        evening |= b.text.contains("вечер") || b.text.contains("Вечер");
                    }
                }
                return morning && evening ? AString("a 💀 epilogue page says both «утро» and «вечер»") : AString();
            };
            for (const auto& e : kn::exploreCoverage(entry, check).errors) ADD_FAILURE() << e;
        }
    }
}

/// In chapter 9 he wrote Barsuk «приду» (Evening.cpp): Friday's message is a reminder, not an invitation left unanswered
/// (full-w7-I2 p47, both readers).
TEST(SkullEpilogue, BarsukIsNotLeftUnanswered) {
    for (auto cause : { story::SkullCause::INSTRUMENT, story::SkullCause::SELF_LOW }) {
        auto s = seen(ledger(story::Thresholds::skullGriefKuni, 0), cause);
        EXPECT_TRUE(has(s, "напоминает")) << "the grief evening is still there";
        EXPECT_FALSE(has(s, "без ответа"));
    }
}

/// One machine from the rm to the end: the tower he typed at, switched off. «Он закрывает и макбук» hung on nothing
/// (full-w7-I2 p33/46), then the macbook and its «правый монитор» came from no frame of the deletion and went missing in
/// the next one (full-w8-F, full-w8-I2 p34/p48, both readers).
TEST(SkullEpilogue, OneMachineAtTheEnd) {
    for (auto L : { ledger(0, 0), ledger(story::Thresholds::skullGriefKuni, 0) }) {
        auto s = seen(L, story::SkullCause::SELF_LOW);
        EXPECT_TRUE(has(s, "системник"));
        EXPECT_FALSE(has(s, "макбук"));
        EXPECT_FALSE(has(s, "правый монитор"));
        EXPECT_FALSE(has(s, "закрывает и "));
    }
}

/// The Enter is the blow of the whole story: a page of its own, not one cell of a grid (full-w7-I2 p32, both readers).
TEST(SkullEpilogue, TheEnterHasAPageOfItsOwn) {
    for (auto L : { ledger(0, 0), ledger(story::Thresholds::skullGriefKuni, story::Thresholds::skullGriefDaughter) }) {
        auto entry = [L]() -> kn::Scene<> { return runSkull(L, story::SkullCause::SELF_LOW); };
        bool found = false;
        kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
            const auto& panels = d.page().panels;
            const bool enter = std::ranges::any_of(panels, [](const kn::Panel& p) {
                return std::ranges::any_of(p.bubbles, [](const kn::Bubble& b) { return b.text == "щёлк"; });
            });
            if (!enter) return {};
            found = true;
            return panels.size() == 1 ? AString() : AString("the «щёлк» of the Enter shares its page with other panels");
        };
        for (const auto& e : kn::exploreCoverage(entry, check).errors) ADD_FAILURE() << e;
        EXPECT_TRUE(found);
    }
}

/// The memory inserts go by under the very log lines that name them, and the diary page comes after them, as rm walks
/// (full-w7-I2 p42: the diary page came after the memories while the log had removed the diary first).
TEST(SkullEpilogue, TheLogNamesTheMemoriesItShows) {
    auto L = ledger(story::Thresholds::skullGriefKuni, 0);
    L.diary.add(story::Diary::NAME);
    auto entry = [L]() -> kn::Scene<> { return runSkull(L, story::SkullCause::SELF_LOW); };
    kn::ExploreCheck check = [](const kn::Director& d) -> AString {
        std::vector<AString> lines;
        for (const auto& p : d.page().panels) {
            if (p.screen) lines.insert(lines.end(), p.screen->lines.begin(), p.screen->lines.end());
        }
        for (const auto& p : d.page().panels) {
            if (p.tone != kn::Tone::MONO) continue;
            for (const auto& b : p.bubbles) {
                if (!b.text.endsWith(".md")) continue;
                const AString line = "removed 'kuni/memory/" + b.text + "'";
                if (std::ranges::find(lines, line) == lines.end()) return "the insert «" + b.text + "» is not on its page's log";
            }
        }
        return {};
    };
    for (const auto& e : kn::exploreCoverage(entry, check).errors) ADD_FAILURE() << e;
}
