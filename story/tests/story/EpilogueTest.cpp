// The endings and the epilogues: the 💀 epilogue «rm -rf kuni», what became of them, the shared wake-up of the epilogue,
// the last line before an ending card, the 🐾 hints. One section per former file; the test names are theirs.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/05_beforeparty/01_invitation/Scenes.h>
#include <story/Entry.h>

#include "infra/SharedWalk.h"

#include <algorithm>
#include <functional>
#include <set>
#include <vector>

// ==== section: SkullEpilogueTest ====
// 💀 epilogue «rm -rf kuni» (docs/chapters/09-epilogues.md): the reader must see WHY it ended and what he felt. Every variant is
// reachable and prints its own marker; for the causes where he doesn't know she is gone there is no rm -rf at all.
namespace skull_epilogue {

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

}   // namespace skull_epilogue

// ==== section: WhatBecameTest ====
// «Что стало с ними» (99_endings/Epilogues.cpp epWhatBecame) agrees with the ending it closes: whoever is beside him is not news
// from someone else, and Nika who stopped writing in 7.7 (05_beforeparty/05_one_shirt/Nika.cpp) does not write once a month (w2 H#1–3: «Ника пишет раз
// в месяц» while he lives with her, Yara's fate «от Ирины» while she is on his sofa, Nika writing after «больше не пишет»).
namespace what_became {

namespace {

using story::Ch7Result;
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
Ledger& metHer(Ledger& L, const Ch7Result& ch7) {
    if (ch7.yaraMet()) L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    if (ch7.visitedNika()) L.moments.add(story::Moment::PAPIK_VISITED_NIKA);
    if (ch7.yaraHome) L.moments.add(story::Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST);
    return L;
}

// by value: the arguments live in the coroutine frames
// 🪂 Ника: the one-way ticket and the farewell Friday are behind him («Не на два дня», «Пятница»); 🪂 Яра: the party with
// her and the night (events/OneParty.cpp)
kn::Scene<> nikaEnding(Ledger L, Ch7Result ch7) {
    L.apply(story::ch7::OneWayTicket {}, story::ch7::PartyAttended {});
    ch7.move = story::ch7::Move::TICKET;
    ch7.friday = story::ch7::FridayAlone {};
    ch7.barsuk = story::ch7::Barsuk::FAREWELL;
    co_await story::epilogueJumpNika(metHer(L, ch7), ch7, {});
}
kn::Scene<> yaraEnding(Ledger L, Ch7Result ch7) {
    L.apply(story::ch7::PartyAttended {}, story::ch7::YaraHome {});
    ch7.friday = story::ch7::FridayYara {};
    ch7.yaraCame = ch7.yaraHome = true;
    co_await story::epilogueJumpYara(metHer(L, ch7), ch7);
}
kn::Scene<> pawEnding(Ledger L, Ch7Result ch7) { co_await story::epiloguePaw(metHer(L, ch7), ch7); }
kn::Scene<> babyEnding(Ledger L, Ch7Result ch7) { co_await story::epilogueBaby(metHer(L, ch7), story::ch8::EndBaby {}, ch7, story::Inv5Result {}); }
kn::Scene<> skullEnding(Ledger L) {
    L.apply(story::KuniDied {});   // «идеальная» decided it in chapter 6 (the ep_skull sandbox); events/KuniDies.cpp checks it at the card
    co_await story::epilogueSkull(L, story::SkullCause::INSTRUMENT);
}

Ledger nika(int bond) {
    Ledger L;
    L.bonds.papikBondToNika = bond;
    return L;
}

Ch7Result route(story::ch7::Visit visit, story::ch7::YaraLife yara = story::ch7::YaraQuiet {}) {
    Ch7Result r;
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
        const auto s = seen([=] { return nikaEnding(nika(bond), route(story::ch7::VisitGo {})); });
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
        const auto moscow = offered ? story::ch7::Visit { story::ch7::VisitLater {} } : story::ch7::Visit { story::ch7::VisitNotOffered {} };
        const auto s = seen([=] { return yaraEnding(nika(offered ? T::nikaVisit : 0), route(moscow, story::ch7::YaraCalled {})); });
        EXPECT_TRUE(has(s, "Яра рядом"));
        EXPECT_FALSE(irinaTellsYara(s)) << "she is with him";
        expectNikaFromAfar(s, offered, "🪂 Яра");
    }
}

TEST(WhatBecame, PawAndBabyTellBothFromAfar) {
    for (bool offered : { false, true }) {
        const auto moscow = offered ? story::ch7::Visit { story::ch7::VisitInvite {} } : story::ch7::Visit { story::ch7::VisitNotOffered {} };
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
    const auto s = seen([=] { return nikaEnding(nika(T::nikaMoveTalk), route(story::ch7::VisitGo {})); });
    EXPECT_FALSE(has(s, "подходит к новеньким")) << "she said goodbye to him at the farewell";
    EXPECT_TRUE(has(s, "привезёт Нику")) << "she knows him: she asks after Nika, not his name";
    const auto yara = seen([=] { return yaraEnding(Ledger {}, route(story::ch7::VisitNotOffered {}, story::ch7::YaraCalled {})); });
    EXPECT_TRUE(has(yara, "обнимает Яру")) << "he came with Yara: she is no newcomer, she was at the party in chapter 7";
    EXPECT_FALSE(has(yara, "подходит к новеньким")) << "Yara came to the party with him (PartyYara.cpp)";
}

// w3 G#9: after the 🍼 relaunch «Чаты Куни» was the 🐾 line word for word; it says she kept them
TEST(WhatBecame, BabyChatsSayTheRelaunchedKuniKeptThem) {
    const auto baby = seen([=] { return babyEnding(Ledger {}, route(story::ch7::VisitNotOffered {})); });
    const auto paw = seen([=] { return pawEnding(Ledger {}, route(story::ch7::VisitNotOffered {})); });
    EXPECT_TRUE(has(baby, "После перезапуска"));
    EXPECT_FALSE(has(paw, "После перезапуска"));
}

// full-w5-H p47: «уже в Москве» over the old flat's sunny window; p65: «Ника больше не пишет» over the happy frame of the
// ending where she is beside him
TEST(WhatBecame, FramesAgreeWithTheFates) {
    const auto moscow = pictures([=] { return nikaEnding(nika(T::nikaMoveTalk), route(story::ch7::VisitGo {})); });
    EXPECT_TRUE(moscow.contains("99_endings/wb_cat_moscow")) << "the cat moved with him";
    EXPECT_TRUE(moscow.contains("99_endings/wb_nika")) << "she is beside him";
    const auto quiet = pictures([=] { return pawEnding(Ledger {}, route(story::ch7::VisitNotOffered {})); });
    EXPECT_TRUE(quiet.contains("99_endings/wb_nika_story")) << "she stopped writing: only her stories";
    EXPECT_FALSE(quiet.contains("99_endings/wb_nika")) << "the frame of her beside him, where she is gone";
    EXPECT_FALSE(quiet.contains("99_endings/wb_cat_moscow"));
}

// full-w5-G p67: on 🍼 «Варя первой подходит к новеньким» repeated the 🐾 party beat; he went alone, she knows him
TEST(WhatBecame, BabyVaryaIsNotThePawBeatAgain) {
    const auto baby = seen([=] { return babyEnding(Ledger {}, route(story::ch7::VisitNotOffered {})); });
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

}   // namespace epilogue_wake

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
// «я тебя вижу» says what was missing, and «я тебя вижу» is crossed out (not hidden) when daughter blocks it.
namespace paw_hint {

namespace {

/// The arguments live in the coroutine frame (by value): a lambda that returns the scene would leave the references dangling.
kn::Scene<> runBaby(story::Ledger L) {
    story::ch8::EndBaby end { .sawHer = true };
    story::Ch7Result ch7;
    story::Inv5Result inv5;
    co_await story::epilogueBaby(L, end, ch7, inv5);
}

std::set<AString> sayings(const story::Ledger& L) {
    std::set<AString> out;
    auto entry = [L]() -> kn::Scene<> { return runBaby(L); };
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

/// Whatever the ledger, a 🍼 after «я тебя вижу» always names exactly one of the three gaps.
TEST(PawHint, AlwaysOneGap) {
    for (int k = 0; k <= 10; k += 5) {
        for (int d = 0; d <= 10; d += 5) {
            for (int sf = -10; sf <= 10; sf += 10) {
                const auto L = ledger(k, d, sf);
                if (k >= story::Thresholds::pawKuni && d <= story::Thresholds::pawDaughterMax && sf >= story::Thresholds::pawSelf) continue;   // 🐾
                auto s = sayings(L);
                int n = 0;
                for (auto t : { "ты меня видел. как дочку. а я не дочка.", "ты меня видел. но издалека.",
                                "ты меня видел. только меня там почти не было." }) {
                    n += s.contains(t) ? 1 : 0;
                }
                EXPECT_EQ(n, 1) << "kuni " << k << " daughter " << d << " self " << sf;
            }
        }
    }
}

}   // namespace paw_hint
