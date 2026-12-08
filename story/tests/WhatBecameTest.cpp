// «Что стало с ними» (99_endings/Epilogues.cpp epWhatBecame) agrees with the ending it closes: whoever is beside him is not news
// from someone else, and Nika who stopped writing in 7.7 (05_beforeparty/05_one_shirt/Nika.cpp) does not write once a month (w2 H#1–3: «Ника пишет раз
// в месяц» while he lives with her, Yara's fate «от Ирины» while she is on his sofa, Nika writing after «больше не пишет»).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>
#include <story/05_beforeparty/01_invitation/Scenes.h>

#include <functional>
#include <set>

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
