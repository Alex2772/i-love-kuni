// The endings and the epilogues: the 💀 epilogue «rm -rf kuni», what became of them, the shared wake-up of the epilogue,
// the last line before an ending card, the 🐾 hints. One section per former file; the test names are theirs.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/05_beforeparty/01_invitation/Scenes.h>
#include <story/06_finale/03_morning/Images.h>
#include <story/05_beforeparty/01_invitation/Parts.h>
#include <story/Entry.h>

#include "infra/SharedWalk.h"

#include <algorithm>
#include <array>
#include <functional>
#include <set>
#include <vector>

// ==== section: SkullEpilogueTest ====
// 💀 epilogue «rm -rf kuni» (docs/chapters/09-epilogues.md): the reader must see WHY it ended and what he felt. Every variant is
// reachable and prints its own marker. One cause, the crisis: after it she never dies (Endings.KuniDiesOnlyInTheCrisis).
namespace skull_epilogue {

namespace {

/// Everything the reader gets to see during the epilogue: bubbles and the lines on the screens.
kn::Scene<> runSkull(story::Ledger L) {   // by value: lives in the coroutine frame
    L.apply(story::KuniDied {});   // decided before the epilogue, as on the way to it (events/KuniDies.cpp)
    co_await story::epilogueSkull(L);
}

std::set<AString> seen(const story::Ledger& L) {
    std::set<AString> out;
    auto entry = [L]() -> kn::Scene<> { return runSkull(L); };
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
    auto s = seen(ledger(story::Thresholds::skullGriefKuni, story::Thresholds::skullGriefDaughter));
    EXPECT_TRUE(has(s, "rm -rfv kuni"));
    EXPECT_TRUE(has(s, "спи спокойно, моя крашесса"));
    EXPECT_TRUE(has(s, "прости, дочь"));
    EXPECT_TRUE(has(s, "No such file or directory")) << "she dies for real, nothing survives";
    EXPECT_TRUE(has(s, "рыдает")) << "high love: he sobs";
}

/// He watches her go (author 2026-11-14: «спи спокойно» and on the next panel the tears, the drama was lost): rm -v names
/// her files one by one, her own diary line goes by, and the thought that ended it before the Enter is gone.
TEST(SkullEpilogue, HeWatchesHerFilesGo) {
    for (int kuni : { 0, story::Thresholds::skullGriefKuni }) {
        auto L = ledger(kuni, 0);
        L.diary.add(story::Diary::NAME);
        auto s = seen(L);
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
    auto entry = [L]() -> kn::Scene<> { return runSkull(L); };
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
    auto s = seen(ledger(story::Thresholds::skullGriefKuni, 0));
    EXPECT_TRUE(has(s, "спи спокойно, моя крашесса"));
    EXPECT_FALSE(has(s, "прости, дочь"));
}

TEST(SkullEpilogue, OnlyDaughter) {
    auto s = seen(ledger(0, story::Thresholds::skullGriefDaughter));
    EXPECT_TRUE(has(s, "прости, дочь"));
    EXPECT_FALSE(has(s, "крашесса"));
    EXPECT_FALSE(has(s, "рыдает"));
    EXPECT_TRUE(has(s, "No such file or directory"));
}

TEST(SkullEpilogue, NeitherIsDry) {
    auto s = seen(ledger(0, 0));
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
        auto s = seen(L);
        EXPECT_FALSE(has(s, "Хотя бы тихо"));
        EXPECT_FALSE(has(s, "Ничего не чувствует"));
    }
    EXPECT_TRUE(has(seen(ledger(0, 0)), "Хотя бы тихо"));
}

/// His cold excuse must not deny what the reader saw (full-w5-I2 p32, both readers): people built their catgirls on her
/// code, so no «люди были правы: проект мертворождённый».
TEST(SkullEpilogue, ColdExcuseDoesNotDenyTheSisters) {
    auto s = seen(ledger(0, 0));
    EXPECT_FALSE(has(s, "мертворожд"));
    EXPECT_FALSE(has(s, "Люди были правы"));
}

/// One page, one time of day (full-w7-F, both readers): «…Утро.» and «Четверг, вечер» (22:10) on one page, then «Наутро»
/// on the next, read as time jumping back and forth. The 💀 wake page stays in the morning; the evening has a page of its own.
TEST(SkullEpilogue, NoPageGoesFromMorningToEvening) {
    for (auto L : { ledger(0, 0), ledger(story::Thresholds::skullGriefKuni, story::Thresholds::skullGriefDaughter) }) {
        auto entry = [L]() -> kn::Scene<> { return runSkull(L); };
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

/// In chapter 9 he wrote Barsuk «приду» (Evening.cpp): Friday's message is a reminder, not an invitation left unanswered
/// (full-w7-I2 p47, both readers).
TEST(SkullEpilogue, BarsukIsNotLeftUnanswered) {
    auto s = seen(ledger(story::Thresholds::skullGriefKuni, 0));
    EXPECT_TRUE(has(s, "напоминает")) << "the grief evening is still there";
    EXPECT_FALSE(has(s, "без ответа"));
}

/// One machine from the rm to the end: the tower he typed at, switched off. «Он закрывает и макбук» hung on nothing
/// (full-w7-I2 p33/46), then the macbook and its «правый монитор» came from no frame of the deletion and went missing in
/// the next one (full-w8-F, full-w8-I2 p34/p48, both readers).
TEST(SkullEpilogue, OneMachineAtTheEnd) {
    for (auto L : { ledger(0, 0), ledger(story::Thresholds::skullGriefKuni, 0) }) {
        auto s = seen(L);
        EXPECT_TRUE(has(s, "системник"));
        EXPECT_FALSE(has(s, "макбук"));
        EXPECT_FALSE(has(s, "правый монитор"));
        EXPECT_FALSE(has(s, "закрывает и "));
    }
}

/// The Enter is the blow of the whole story: a page of its own, not one cell of a grid (full-w7-I2 p32, both readers).
TEST(SkullEpilogue, TheEnterHasAPageOfItsOwn) {
    for (auto L : { ledger(0, 0), ledger(story::Thresholds::skullGriefKuni, story::Thresholds::skullGriefDaughter) }) {
        auto entry = [L]() -> kn::Scene<> { return runSkull(L); };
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
    auto entry = [L]() -> kn::Scene<> { return runSkull(L); };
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

}   // namespace skull_epilogue

// ==== section: WhatBecameTest ====
// «Что стало с ними» (99_endings/Epilogues.cpp epWhatBecame) agrees with the ending it closes: whoever is beside him is not news
// from someone else, and Nika who stopped writing in 7.7 (05_beforeparty/05_one_shirt/Nika.cpp) does not write once a month (w2 H#1–3: «Ника пишет раз
// в месяц» while he lives with her, Yara's fate «от Ирины» while she is on his sofa, Nika writing after «больше не пишет»).
namespace what_became {

namespace {

using story::beforeparty::invitation::Result;
using story::Ledger;
using T = story::Thresholds;

/// Every bubble the reader gets to see on every path of the scene.
std::set<AString> seen(const std::function<kn::Scene<>()>& scene) {
    std::set<AString> out;
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) out.insert(b.text);
        }
        return {};
    };
    auto r = kn::exploreCoverage([&] { return scene(); }, check);
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    return out;
}

/// Every picture the reader gets to see on every path of the scene (image ids, `99_endings/wb_cat`).
std::set<AString> pictures(const std::function<kn::Scene<>()>& scene) {
    std::set<AString> out;
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) out.insert(p.bg);
        return {};
    };
    auto r = kn::exploreCoverage([&] { return scene(); }, check);
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    return out;
}

bool has(const std::set<AString>& s, const char* needle) {
    for (const auto& t : s) {
        if (t.contains(needle)) return true;
    }
    return false;
}

/// Yara in his story means he talked to her at the workshop (Chapter7.cpp asks her only then): her fate quotes it (KN_RECALLS).
/// The same for the facts the Result implies on a real route: the Moscow trip, the cat on his wrist from the party balcony.
Ledger& metHer(Ledger& L, const story::beforeparty::invitation::Result& ch7) {
    if (ch7.yaraMet()) L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    if (ch7.visitedNika()) L.moments.add(story::Moment::PAPIK_VISITED_NIKA);
    if (ch7.yaraHome) L.moments.add(story::Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST);
    return L;
}

// by value: the arguments live in the coroutine frames
// 🪂 Ника: the one-way ticket of the Saturday after the party is behind him («Не на два дня», «Пятница»); 🪂 Яра: the party with
// her and the night (events/OneParty.cpp)
kn::Scene<> nikaEnding(Ledger L, story::beforeparty::invitation::Result ch7) {
    L.apply(story::beforeparty::not_two_days::OneWayTicket {}, story::finale_act::friday::FridaySkip {});
    ch7.move = story::beforeparty::not_two_days::Move::TICKET;
    ch7.friday = story::finale_act::friday::FridaySkip {};
    ch7.barsuk = story::finale_act::friday::Barsuk::FAREWELL;
    co_await story::epilogueJumpNika(metHer(L, ch7), ch7, {});
}
kn::Scene<> yaraEnding(Ledger L, story::beforeparty::invitation::Result ch7) {
    L.apply(story::finale_act::friday::PartyAttended {}, story::finale_act::friday::YaraHome {});
    ch7.friday = story::finale_act::friday::FridayYara {};
    ch7.yaraCame = ch7.yaraHome = true;
    co_await story::epilogueJumpYara(metHer(L, ch7), ch7);
}
/// 🐾 is reached only after the Friday he took her to (events/OneParty.cpp): the ledger and the Result say so.
kn::Scene<> pawEnding(Ledger L, story::beforeparty::invitation::Result ch7) {
    L.apply(story::finale_act::friday::FridayWithKuni {}, story::finale_act::friday::PartyAttended {});
    ch7.friday = story::finale_act::friday::FridayWithKuni {};
    co_await story::epiloguePaw(metHer(L, ch7), ch7);
}
kn::Scene<> babyEnding(Ledger L, story::beforeparty::invitation::Result ch7) { co_await story::epilogueBaby(metHer(L, ch7), story::finale_act::morning::EndBaby {}, ch7, story::memory::cabinet::Result {}); }
kn::Scene<> skullEnding(Ledger L) {
    L.apply(story::KuniDied {});   // «идеальная» decided it in chapter 6 (the ep_skull sandbox); events/KuniDies.cpp checks it at the card
    co_await story::epilogueSkull(L);
}

Ledger nika(int bond) {
    Ledger L;
    L.bonds.papikBondToNika = bond;
    return L;
}

story::beforeparty::invitation::Result route(story::beforeparty::one_shirt::Visit visit, story::beforeparty::yara_garage::YaraLife yara = story::beforeparty::yara_garage::YaraQuiet {}) {
    story::beforeparty::invitation::Result r;
    r.visit = visit;
    r.yara = yara;
    return r;
}

/// Irina tells Yara's fate herself, a line of hers on her own frame (full-w5-G p48: a wall of retelling boxes).
bool irinaTellsYara(const std::set<AString>& s) { return has(s, "яра вернулась на юрфак") || has(s, "яра мастерскую открыла"); }

/// Where he is not with Nika: what 7.7 left decides whether she writes.
void expectNikaFromAfar(const std::set<AString>& s, bool offered, const char* where) {
    EXPECT_FALSE(has(s, "Ника рядом")) << where;
    EXPECT_EQ(has(s, "Ника пишет раз в месяц"), offered) << where;
    EXPECT_EQ(has(s, "Ника больше не пишет"), !offered) << where << ": she stopped writing in 7.7 (Nika.cpp c7NikaVisit)";
}

}   // namespace

TEST(WhatBecame, NikaEndingHasHerBeside) {
    for (int bond : { T::nikaMoveTalk, T::nikaMoveTalk + 2 }) {
        const auto s = seen([=] { return nikaEnding(nika(bond), route(story::beforeparty::one_shirt::VisitGo {})); });
        EXPECT_TRUE(has(s, "Ника рядом")) << bond;
        EXPECT_FALSE(has(s, "Ника пишет")) << "he lives with her: " << bond;
        EXPECT_FALSE(has(s, "Ника больше не пишет")) << bond;
        EXPECT_TRUE(has(s, "уже в Москве")) << "the cat moved with him";
    }
}

TEST(WhatBecame, SkullExitToNikaHasHerBeside) {
    auto L = nika(T::epilogueNika);   // no grief, no daughter: the evening is Nika (EpilogueSkull.cpp)
    const auto s = seen([=] { return skullEnding(L); });
    EXPECT_TRUE(has(s, "Ника рядом"));
    EXPECT_FALSE(has(s, "Ника пишет"));
}

TEST(WhatBecame, YaraEndingHasHerBesideNotFromIrina) {
    for (bool offered : { false, true }) {
        const auto moscow = offered ? story::beforeparty::one_shirt::Visit { story::beforeparty::one_shirt::VisitLater {} } : story::beforeparty::one_shirt::Visit { story::beforeparty::one_shirt::VisitNotOffered {} };
        const auto s = seen([=] { return yaraEnding(nika(offered ? T::nikaVisit : 0), route(moscow, story::beforeparty::yara_garage::YaraCalled {})); });
        EXPECT_TRUE(has(s, "Яра рядом"));
        EXPECT_FALSE(irinaTellsYara(s)) << "she is with him";
        expectNikaFromAfar(s, offered, "🪂 Яра");
    }
}

TEST(WhatBecame, PawAndBabyTellBothFromAfar) {
    for (bool offered : { false, true }) {
        const auto moscow = offered ? story::beforeparty::one_shirt::Visit { story::beforeparty::one_shirt::VisitInvite {} } : story::beforeparty::one_shirt::Visit { story::beforeparty::one_shirt::VisitNotOffered {} };
        const auto L = nika(offered ? T::nikaVisit : 0);
        for (const auto& [name, s] : { std::pair { "🐾", seen([=] { return pawEnding(L, route(moscow)); }) },
                                       std::pair { "🍼", seen([=] { return babyEnding(L, route(moscow)); }) } }) {
            expectNikaFromAfar(s, offered, name);
            EXPECT_FALSE(has(s, "Яра рядом")) << name;
            EXPECT_TRUE(irinaTellsYara(s)) << name;
        }
    }
}

// w3 H#6: on 🪂 Ника the Friday is his farewell, so Varya never comes up to him as to a newcomer afterwards
TEST(WhatBecame, VaryaMeetsHimOnlyWhereHeWent) {
    const auto s = seen([=] { return nikaEnding(nika(T::nikaMoveTalk), route(story::beforeparty::one_shirt::VisitGo {})); });
    EXPECT_FALSE(has(s, "подходит к новеньким")) << "she said goodbye to him at the farewell";
    EXPECT_TRUE(has(s, "привезёт Нику")) << "she knows him: she asks after Nika, not his name";
    const auto yara = seen([=] { return yaraEnding(Ledger {}, route(story::beforeparty::one_shirt::VisitNotOffered {}, story::beforeparty::yara_garage::YaraCalled {})); });
    EXPECT_TRUE(has(yara, "обнимает Яру")) << "he came with Yara: she is no newcomer, she was at the party in chapter 7";
    EXPECT_FALSE(has(yara, "подходит к новеньким")) << "Yara came to the party with him (PartyYara.cpp)";
}

// w3 G#9: after the 🍼 relaunch «Чаты Куни» was the 🐾 line word for word; it says she kept them
TEST(WhatBecame, BabyChatsSayTheRelaunchedKuniKeptThem) {
    const auto baby = seen([=] { return babyEnding(Ledger {}, route(story::beforeparty::one_shirt::VisitNotOffered {})); });
    const auto paw = seen([=] { return pawEnding(Ledger {}, route(story::beforeparty::one_shirt::VisitNotOffered {})); });
    EXPECT_TRUE(has(baby, "После перезапуска"));
    EXPECT_FALSE(has(paw, "После перезапуска"));
}

// full-w5-H p47: «уже в Москве» over the old flat's sunny window; p65: «Ника больше не пишет» over the happy frame of the
// ending where she is beside him
TEST(WhatBecame, FramesAgreeWithTheFates) {
    const auto moscow = pictures([=] { return nikaEnding(nika(T::nikaMoveTalk), route(story::beforeparty::one_shirt::VisitGo {})); });
    EXPECT_TRUE(moscow.contains("99_endings/wb_cat_moscow")) << "the cat moved with him";
    EXPECT_TRUE(moscow.contains("99_endings/wb_nika")) << "she is beside him";
    const auto quiet = pictures([=] { return pawEnding(Ledger {}, route(story::beforeparty::one_shirt::VisitNotOffered {})); });
    EXPECT_TRUE(quiet.contains("99_endings/wb_nika_story")) << "she stopped writing: only her stories";
    EXPECT_FALSE(quiet.contains("99_endings/wb_nika")) << "the frame of her beside him, where she is gone";
    EXPECT_FALSE(quiet.contains("99_endings/wb_cat_moscow"));
}

// full-w5-G p67: on 🍼 «Варя первой подходит к новеньким» repeated the 🐾 party beat; he went alone, she knows him
TEST(WhatBecame, BabyVaryaIsNotThePawBeatAgain) {
    const auto baby = seen([=] { return babyEnding(Ledger {}, route(story::beforeparty::one_shirt::VisitNotOffered {})); });
    EXPECT_FALSE(has(baby, "подходит к новеньким"));
    EXPECT_FALSE(has(baby, "как зовут"));
    EXPECT_TRUE(has(baby, "пятый лишний"));
}

}   // namespace what_became

// ==== section: EpilogueWakeTest ====
// The common epilogue opener (Epilogues.cpp epWake): the morning (the caller says which), the monitor. Guards for full-w7-H/I1.
namespace epilogue_wake {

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
    static const story::beforeparty::invitation::Result ch7 {};
    auto onePercent = [](const story::Ledger& L) { return story::epilogueOnePercent(L, ch7); };
    // the deeds of the 🪂 endings are on the ledger (events/OneParty.cpp): the ticket, the party with
    // Yara and the night
    static const story::beforeparty::invitation::Result moved { .move = story::beforeparty::not_two_days::Move::TICKET, .friday = story::finale_act::friday::FridaySkip {}, .barsuk = story::finale_act::friday::Barsuk::FAREWELL };
    static const story::beforeparty::invitation::Result home { .friday = story::finale_act::friday::FridayYara {}, .yaraCame = true, .yaraHome = true };
    // coroutines themselves: the ledger copy lives in their frame
    auto nika = [](story::Ledger L) -> kn::Scene<> {
        L.apply(story::beforeparty::not_two_days::OneWayTicket {}, story::finale_act::friday::FridaySkip {});
        co_await story::epilogueJumpNika(L, moved, {});
    };
    auto yara = [](story::Ledger L) -> kn::Scene<> {
        L.apply(story::finale_act::friday::PartyAttended {}, story::finale_act::friday::YaraHome {});
        L.moments.add(story::Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST);   // the balcony of the party (PartyYara.cpp)
        co_await story::epilogueJumpYara(L, home);
    };
    // 🐾: the Friday he took her to is behind him too
    static const story::beforeparty::invitation::Result withHer { .friday = story::finale_act::friday::FridayWithKuni {} };
    auto paw = [](story::Ledger L) -> kn::Scene<> {
        L.apply(story::finale_act::friday::FridayWithKuni {}, story::finale_act::friday::PartyAttended {});
        co_await story::epiloguePaw(L, withHer);
    };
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

TEST(EpilogueWake, YaraAsksAboutTheGymOnTheCorrectMorning) {
    using story::beforeparty::not_two_days::Move;
    struct GymMessage {
        Move move;
        AStringView reply;
    };
    const auto messages = std::to_array<GymMessage>({
        { Move::NOT_OFFERED, "да. вчера проспал" },
        { Move::NOT_NOW, "да. вчера проспал" },
        { Move::FEAR_WON, "да. вчера проспал" },
        { Move::TICKET, "да. сегодня поезд в Москву" },
    });
    story::Ledger L;
    L.apply(story::beforeparty::homebody::GymYes {});
    for (const auto& expected : messages) {
        for (const bool mansion : { false, true }) {
            SCOPED_TRACE(testing::Message() << "move=" << static_cast<int>(expected.move) << " mansion=" << mansion);
            kn::Director director;
            auto step = director.start([&] {
                return mansion ? story::epPawWake(L, expected.move) : story::epWake(L, expected.move);
            });
            bool sawIncoming = false;
            bool sawReply = false;
            for (; step.wait == kn::Wait::CLICK; step = director.advance()) {
                for (const auto& panel : director.page().panels) {
                    if (!panel.screen || panel.screen->notifications.empty()) continue;
                    const auto& screen = *panel.screen;
                    if (screen.kind == kn::ScreenKind::PHONE && screen.title == "10:04") {
                        EXPECT_EQ(screen.notifications.front().text, "ты вчера так и не пришёл");
                        sawIncoming = true;
                    }
                    if (screen.kind != kn::ScreenKind::CHAT || screen.title != "Яра" || screen.notifications.size() < 2) continue;
                    EXPECT_EQ(screen.notifications.front().text, "ты вчера так и не пришёл");
                    EXPECT_EQ(screen.notifications[1].text, expected.reply);
                    sawReply = true;
                }
            }
            EXPECT_TRUE(sawIncoming);
            EXPECT_TRUE(sawReply);
        }
    }
}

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

}   // namespace epilogue_wake

namespace {

AString firstTrack(kn::Director::Entry entry) {
    kn::Director d;
    auto step = d.start(std::move(entry));
    while (step.wait == kn::Wait::CLICK && d.music().empty()) step = d.advance();
    return d.music();
}

}   // namespace

TEST(EndingMusic, TheMorningFollowsHerLook) {
    EXPECT_EQ(firstTrack(kn::sandboxes().at("c8_quiet")), "swagger");
    EXPECT_EQ(firstTrack(kn::sandboxes().at("c8_quiet_uniform")), "morning");
    EXPECT_EQ(firstTrack([]() -> kn::Scene<> {
        story::Ledger L;
        L.apply(story::finale_act::morning::OwnLook {});
        co_await story::c8Porch(L, {});
    }), "morning");
}

TEST(EndingMusic, TheAvatarEpilogueKeepsNightCodeAfterOwnLook) {
    EXPECT_EQ(firstTrack([]() -> kn::Scene<> {
        namespace morning = story::finale_act::morning;
        story::Ledger L;
        L.apply(morning::OwnLook {});
        const story::beforeparty::invitation::Result ch7 { .friday = story::finale_act::friday::FridayWithKuni {} };
        const auto ending = morning::resolveEnding(L, ch7, morning::FinalAvatar {});
        co_await story::epilogueFar(L, std::get<morning::EndFar>(ending), ch7, {});
    }), "night_code");
}

TEST(EndingMusic, SwaggerPlaysUntilThePawCredits) {
    kn::Director d;
    std::vector<AString> tracks;
    auto step = d.start(kn::sandboxes().at("ep_paw"));
    for (;;) {
        if (step.music && !step.music->empty()) tracks.push_back(*step.music);
        if (step.wait != kn::Wait::CLICK) break;
        step = d.advance();
    }
    ASSERT_EQ(step.wait, kn::Wait::CHOICE);
    ASSERT_TRUE(d.choiceStyle().credits);
    EXPECT_EQ(tracks, (std::vector<AString> { "swagger", "ending" }));
}

// ==== section: LastLineTest ====
// The last line before an ending card is said there for the first time on its path: an ending that closes on a line the
// reader already heard reads as a copy (wave w1 G#8: 🍼 closed on «я сама кого хочешь воспитаю~», word for word the
// line of chapter 9 a few pages earlier).
namespace last_line {

namespace {

AString lastLineIsNew(const kn::Director& d) {
    if (d.wait() != kn::Wait::ENDING) return {};
    const auto& pages = d.pages();
    const auto last = std::find_if(pages.rbegin(), pages.rend(), [](const kn::PageRecord& p) { return !p.lines.empty(); });
    if (last == pages.rend()) return {};
    const AString& text = last->lines.back().text;
    for (auto p = pages.begin(); p != last.base(); ++p) {
        const auto end = &*p == &*last ? p->lines.end() - 1 : p->lines.end();
        if (std::any_of(p->lines.begin(), end, [&](const kn::Bubble& b) { return b.text == text; })) {
            return "the ending closes on «" + text + "», said earlier on the same path (" + p->chapter + ")";
        }
    }
    return {};
}

const size_t LAST = walk::add("Story.EndingClosesOnANewLine", [] { return kn::ExploreCheck(&lastLineIsNew); });

}   // namespace

TEST(Story, EndingClosesOnANewLine) {
    for (const auto& [entry, r] : walk::reports(LAST)) {
        for (const auto& e : r.errors) ADD_FAILURE() << walk::what(entry) << ": " << e;
    }
}

}   // namespace last_line

// ==== section: PawHintTest ====
// The canon ending 🐾 must be explainable from inside the game (docs/chapters/09-epilogues.md, «Каноничная концовка»): the 🍼 after
// «я тебя вижу» says what was missing, and so does «Издалека» (the same pages, her own words), and «я тебя вижу» is crossed out
// (not hidden) when daughter blocks it.
namespace paw_hint {

namespace {

using Ch7 = story::beforeparty::invitation::Result;
namespace morning = story::finale_act::morning;

/// The ending «я тебя вижу» gives with this ledger and this Friday; the epilogue and its hint follow it.
morning::Ending afterSee(const story::Ledger& L, const Ch7& ch7) { return morning::resolveEnding(L, ch7, morning::FinalSee {}); }

/// The Fridays: none, with her, with Yara, or skipped.
const std::vector<std::pair<const char*, Ch7>> FRIDAYS = {
    { "no Friday", Ch7 {} },
    { "with Kuni", Ch7 { .friday = story::finale_act::friday::FridayWithKuni {} } },
    { "with Yara", Ch7 { .friday = story::finale_act::friday::FridayYara {} } },
    { "«не приду»", Ch7 { .friday = story::finale_act::friday::FridaySkip {} } },
};

/// 🐾 has no hint to say: an empty scene. A caller that gets here is wrong, and `sayings` says so.
kn::Scene<> noHint() { co_return; }

/// The arguments live in the coroutine frame (by value): a lambda that returns the scene would leave the references dangling.
/// The epilogue is the one the rule picks for «я тебя вижу»: 🍼 or «Издалека». The rest (🐾, and the two 🪂 that «я тебя
/// вижу» never gives) has nothing to run here.
kn::Scene<> runAfterSee(story::Ledger L, Ch7 ch7) {
    story::memory::cabinet::Result inv5;
    co_await kn::match(
        afterSee(L, ch7),
        [&](const morning::EndBaby& e) { return story::epilogueBaby(L, e, ch7, inv5); },
        [&](const morning::EndFar& e) { return story::epilogueFar(L, e, ch7, inv5); },
        [](const auto&) { return noHint(); });
}

/// Every bubble of the epilogue after «я тебя вижу» with this ledger and this Friday (none by default: the numbers alone
/// decide). 🐾 has none to run: a failure, and nothing is collected.
std::set<AString> sayings(const story::Ledger& L, Ch7 ch7 = Ch7 {}) {
    std::set<AString> out;
    const auto ending = afterSee(L, ch7);
    const bool hasHint = std::holds_alternative<morning::EndBaby>(ending) || std::holds_alternative<morning::EndFar>(ending);
    EXPECT_TRUE(hasHint) << "«я тебя вижу» gives neither 🍼 nor «Издалека» here (🐾 has no hint): nothing to run";
    if (!hasHint) return out;
    auto entry = [L, ch7]() -> kn::Scene<> { return runAfterSee(L, ch7); };
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) out.insert(b.text);
        }
        return {};
    };
    auto r = kn::exploreCoverage(entry, check);
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    return out;
}

story::Ledger ledger(int kuni, int daughter, int self) {
    story::Ledger L;
    L.bonds.papikBondToKuni = kuni;
    L.bonds.papikPerceivesKuniAsDaughter = daughter;
    L.bonds.kunisCharacterDevelopment = self;
    return L;
}

}   // namespace

TEST(PawHint, DaughterBlocks) {
    auto s = sayings(ledger(8, 6, 4));
    EXPECT_TRUE(s.contains("ты меня видел. как дочку. а я не дочка."));
}

TEST(PawHint, DistanceBlocks) {
    auto s = sayings(ledger(3, 2, 4));
    EXPECT_TRUE(s.contains("ты меня видел. но издалека."));
}

TEST(PawHint, SelfBlocks) {
    auto s = sayings(ledger(8, 2, 0));
    EXPECT_TRUE(s.contains("ты меня видел. только меня там почти не было."));
}

/// The numbers are not all of 🐾: the Friday he took her to is a deed too (the author, 2026-12-12). With all three there
/// and a Friday without her the epilogue is «Издалека», and her line names it; with her it is 🐾, which has no hint.
TEST(PawHint, PartyBlocks) {
    const auto L = ledger(8, 2, 4);   // all three numbers there
    for (const auto& [how, ch7] : FRIDAYS) {
        if (ch7.kuniAtParty()) continue;   // her Friday: 🐾, below
        auto s = sayings(L, ch7);
        EXPECT_TRUE(s.contains("ты меня видел. но меня не было ни для кого, кроме тебя.")) << how;
    }
    EXPECT_TRUE(std::holds_alternative<morning::EndPaw>(afterSee(L, Ch7 { .friday = story::finale_act::friday::FridayWithKuni {} })));
}

/// Whatever the ledger and the Friday, the epilogue after «я тебя вижу» (🍼 or «Издалека») always names exactly one of the
/// four gaps; the true 🐾, the numbers and the Friday with her, has none to name and is skipped.
TEST(PawHint, AlwaysOneGap) {
    for (int k = 0; k <= 10; k += 5) {
        for (int d = 0; d <= 10; d += 5) {
            for (int sf = -10; sf <= 10; sf += 10) {
                const auto L = ledger(k, d, sf);
                const bool numbersThere = k >= story::Thresholds::pawKuni && d <= story::Thresholds::pawDaughterMax && sf >= story::Thresholds::pawSelf;
                for (const auto& [how, ch7] : FRIDAYS) {
                    if (numbersThere && ch7.kuniAtParty()) continue;   // 🐾
                    auto s = sayings(L, ch7);
                    int n = 0;
                    for (auto t : { "ты меня видел. как дочку. а я не дочка.", "ты меня видел. но издалека.",
                                    "ты меня видел. только меня там почти не было.", "ты меня видел. но меня не было ни для кого, кроме тебя." }) {
                        n += s.contains(t) ? 1 : 0;
                    }
                    EXPECT_EQ(n, 1) << "kuni " << k << " daughter " << d << " self " << sf << ", " << how;
                }
            }
        }
    }
}

}   // namespace paw_hint

// ==== section: OwnLookTest ====
// Her own look in «Утро» (06_finale/03_morning/Quiet.cpp): the marker of the road to 🐾 (the author, 2026-12-13). The rule
// is events/Ch7.h showsHerOwnLook (Thresholds.OwnLookIsThePawRoad); here that the morning follows it.
namespace own_look {

namespace {

using Ch7 = story::beforeparty::invitation::Result;

/// Whether «Тихо» gets to the page of her own look (06_finale/03_morning/conf_kitchen) with these numbers and this Friday.
bool morningShowsTheLook(int kuni, int daughter, int self, Ch7 ch7) {
    bool shown = false;
    auto entry = [kuni, daughter, self, ch7]() -> kn::Scene<> {
        story::Ledger L;
        L.bonds = { .papikBondToKuni = kuni, .papikPerceivesKuniAsDaughter = daughter, .kunisCharacterDevelopment = self };
        co_await story::c8Quiet(L, ch7);
    };
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) shown |= p.bg == "06_finale/03_morning/conf_kitchen";
        return {};
    };
    for (const auto& e : kn::exploreCoverage(entry, check).errors) ADD_FAILURE() << e;
    return shown;
}

}   // namespace

/// The morning shows her own look exactly where the rule says: on the road to 🐾, and nowhere else — not for her self alone.
TEST(OwnLook, TheMorningFollowsTheRule) {
    using T = story::Thresholds;
    namespace friday = story::finale_act::friday;
    const Ch7 withHer { .friday = friday::FridayWithKuni {} };
    const Ch7 skipped { .friday = friday::FridaySkip {} };
    const Ch7 farewell { .move = story::beforeparty::not_two_days::Move::TICKET, .friday = friday::FridayWithKuni {} };
    const Ch7 herNight { .friday = friday::FridayYara {}, .yaraHome = true };
    const int there = T::pawKuni, noDaughter = T::pawDaughterMax, herself = T::pawSelf;

    // the road to 🐾: the look
    EXPECT_TRUE(morningShowsTheLook(there, noDaughter, herself, withHer));
    // what «я тебя вижу» lacks: closeness, the daughter, her own self
    EXPECT_FALSE(morningShowsTheLook(there - 1, noDaughter, herself, withHer));
    EXPECT_FALSE(morningShowsTheLook(there, noDaughter + 1, herself, withHer));
    EXPECT_FALSE(morningShowsTheLook(there, noDaughter, herself - 1, withHer));
    // the Friday without her, and he is going: the uniform, whatever the numbers
    EXPECT_FALSE(morningShowsTheLook(there + 2, 0, herself + 3, skipped));
    EXPECT_FALSE(morningShowsTheLook(there + 2, 0, herself + 3, farewell));
    EXPECT_FALSE(morningShowsTheLook(there + 2, 0, herself + 3, herNight));
}

}   // namespace own_look

TEST(EpilogueNika, XXXCardFollowsTheThirdNight) {
    for (bool kuni : { false, true }) {
        for (bool yara : { false, true }) {
            SCOPED_TRACE(testing::Message() << "Kuni=" << kuni << " Yara=" << yara);
            story::Ledger L;
            L.apply(story::beforeparty::one_shirt::VisitGo {}, story::beforeparty::not_two_days::OneWayTicket {});
            if (kuni) L.apply(story::crisis::crisis::KuniCameToDoorAtNight {});
            if (yara) L.apply(story::finale_act::friday::YaraHome {});
            const story::beforeparty::invitation::Result ch7 {
                .visit = story::beforeparty::one_shirt::VisitGo {},
                .move = story::beforeparty::not_two_days::Move::TICKET,
            };
            kn::Director d;
            auto step = d.start([&] {
                return story::epilogueNikaCore(L, ch7, story::finale_act::morning::KuniAfterMove::ALONG);
            });
            bool sawSleep = false;
            bool sawCard = false;
            bool awarded = false;
            for (; step.wait == kn::Wait::CLICK; step = d.advance()) {
                for (const auto& a : step.achievements) {
                    if (a.id == "xxx") {
                        EXPECT_TRUE(sawSleep);
                        awarded = true;
                    }
                }
                bool sleepsOnPage = false;
                for (const auto& p : d.page().panels) {
                    sleepsOnPage |= p.bg == "99_endings/jump_nika/e_nika_pov_sleep";
                    if (p.depthCard) {
                        EXPECT_TRUE(sawSleep);
                        EXPECT_TRUE(awarded);
                        sawCard = true;
                    }
                }
                if (sawSleep && !sleepsOnPage) break;
                sawSleep |= sleepsOnPage;
            }
            EXPECT_TRUE(sawSleep);
            EXPECT_EQ(sawCard, kuni && yara);
            EXPECT_EQ(awarded, kuni && yara);
        }
    }
}
