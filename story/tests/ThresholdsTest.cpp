// The ledger arithmetic of docs/STORY_ARCH.md: sequences of event types (what a player picks) against the thresholds.
// Pure functions, no Director: these hold even when the chapters are stubs.
#include <gtest/gtest.h>

#include <story/events/Ch7.h>

using namespace story;

namespace {
ch8::Ending resolve(const Ledger& L, const ch7::Result& ch7, ch8::Final f) { return ch8::resolveEnding(L, ch7, f); }
}   // namespace

/// The start values of docs/chapters/01-rain.md.
TEST(Thresholds, StartValues) {
    Ledger L;
    EXPECT_EQ(L.bonds.papikBondToKuni, 3);
    EXPECT_EQ(L.bonds.papikPerceivesKuniAsDaughter, 2);
    EXPECT_EQ(L.bonds.kunisCharacterDevelopment, 0);
    EXPECT_EQ(L.bonds.papikSelfCare, 2);
    EXPECT_EQ(L.bonds.papikOpenToWorld, 1);
}

/// Bonds are clamped.
TEST(Thresholds, Clamp) {
    Ledger L;
    L.add({ .papikBondToKuni = +100, .kunisCharacterDevelopment = -100, .papikBondToMei = -10 });
    EXPECT_EQ(L.bonds.papikBondToKuni, 10);
    EXPECT_EQ(L.bonds.kunisCharacterDevelopment, -10);
    EXPECT_EQ(L.bonds.papikBondToMei, 0);
}

/// 🐾 doesn't need every best pick: a warm, not perfect playthrough of chapters 1–5 gets there.
TEST(Thresholds, PawWithoutPerfectPlay) {
    Ledger L;
    L.apply(ch1::ApproachShirt {}, ch1::LapStay {}, ch1::NamePretty {}, ch1::MaidFree {});
    L.apply(ch2::MasterStop {}, NamePlay {}, ch2::ListAdmitted {}, ch2::EarScratch {}, ch2::DareKuni {});
    L.apply(ch3::PeekAsk {}, ch3::PubertScold {}, ch3::AdviceOwn {}, NamePlay {});
    L.apply(ch4::OnlyDodge {}, ch4::LapStay {}, NamePlay {});
    L.apply(ch5::ChokerByHim {}, ch5::DoorTold {}, ch5::FoodAskedIfAte {}, ch5::HairBrake {}, ch5::ParentsKuni {},
            ch5::DaughterSorry {}, NamePlay {});
    L.apply(ch7::PartyWithKuni {}, ch7::MeiPlay {});
    // self is hers alone (docs/MECHANICS.md §3): it comes only from Kuni's picks in the interludes
    L.apply(inv1::PubertRoasted {}, inv2::EgeHeard {}, inv2::CrushDirect {}, inv3::NotesOne {}, inv2::CrushMine {}, inv5::HairKeep {});
    EXPECT_GE(L.bonds.papikBondToKuni, Thresholds::pawKuni);
    EXPECT_LE(L.bonds.papikPerceivesKuniAsDaughter, Thresholds::pawDaughterMax);
    EXPECT_GE(L.bonds.kunisCharacterDevelopment, Thresholds::pawSelf);
    EXPECT_TRUE(std::holds_alternative<ch8::EndPaw>(resolve(L, {}, ch8::FinalSee {})));
}

/// 💀 by self: Kuni always giving in (interludes) pushes self to Thresholds::skullSelf.
TEST(Thresholds, SkullBySelf) {
    Ledger L;
    L.apply(inv1::PubertGaveIn {}, inv2::EgeGrey {}, inv2::CrushGrey {}, inv2::SpyGrey {}, inv3::FreezeServe {});
    EXPECT_LE(L.bonds.kunisCharacterDevelopment, Thresholds::skullSelf) << "self = " << L.bonds.kunisCharacterDevelopment;
    EXPECT_TRUE(skullBefore8(L) == SkullCause::SELF_LOW);
}

/// 💸: Mei reaches Thresholds::meiInvest only if he answers her (ch3), takes the call (ch4) or keeps writing (ch5);
/// a playthrough that stays careful never gets the «вложиться» option.
TEST(Thresholds, MeiReachesInvest) {
    Ledger L;
    L.apply(ch3::MeiAnswer {}, ch4::MeiVideo {});
    EXPECT_GE(L.bonds.papikBondToMei, Thresholds::meiInvest);
    Ledger M;
    M.apply(ch3::MeiAskBarsuk {}, ch4::MeiVideo {}, ch5::MeiMissed {});
    EXPECT_GE(M.bonds.papikBondToMei, Thresholds::meiInvest);
    Ledger N;
    N.apply(ch3::MeiAnswer {}, ch4::MeiLater {}, ch5::MeiSlow {});
    EXPECT_LT(N.bonds.papikBondToMei, Thresholds::meiInvest);
    Ledger O;
    O.apply(ch3::MeiSilence {});
    EXPECT_EQ(O.bonds.papikBondToMei, 0);
}

/// ch5 «Родители», «а как зовут?»: each girl is on the road of the best choices (the thresholds are what the deltas give by
/// then), and a careless playthrough does not reach them. Yara's second key (ch4.workshop()) is the scene's.
TEST(Thresholds, ParentsNamesAreReachable) {
    using T = Thresholds;
    Ledger kuni;
    kuni.apply(ch1::ApproachShirt {}, ch1::LapStay {}, ch1::NamePretty {});
    EXPECT_GE(kuni.bonds.papikBondToKuni, T::parentsKuni);
    EXPECT_LT(Ledger {}.bonds.papikBondToKuni, T::parentsKuni) << "not from the start: he says it only when it is true";

    Ledger nika;
    nika.apply(ch3::NikaStarted {}, ch4::NikaHeard {});
    EXPECT_GE(nika.bonds.papikBondToNika, T::parentsNika);
    Ledger barsuk;
    barsuk.apply(ch4::BarsukForwards {}, ch4::NikaHeard {});
    EXPECT_GE(barsuk.bonds.papikBondToNika, T::parentsNika) << "the Barsuk road reaches her too";
    Ledger coldNika;
    coldNika.apply(ch3::NikaStarted {}, ch4::NikaWhy {});
    EXPECT_LT(coldNika.bonds.papikBondToNika, T::parentsNika);

    Ledger yara;
    yara.apply(ch4::YaraHelmet {});
    EXPECT_GE(yara.bonds.papikBondToYara, T::parentsYara);
    Ledger phone;
    phone.apply(ch4::YaraPhone {});
    EXPECT_LT(phone.bonds.papikBondToYara, T::parentsYara);

    Ledger mei;
    mei.apply(ch3::MeiAnswer {}, ch4::MeiVoice {});
    EXPECT_GE(mei.bonds.papikBondToMei, T::parentsMei);
    Ledger coldMei;
    coldMei.apply(ch3::MeiAnswer {}, ch4::MeiLater {});
    EXPECT_LT(coldMei.bonds.papikBondToMei, T::parentsMei);
}

/// His answer to mum changes the bonds only of the girl he named, and Kuni (in the room) hears every name but her own.
TEST(Thresholds, ParentsNameMovesBonds) {
    for (const auto& [name, kuniDelta] : { std::pair<ch5::ParentsName, int> { ch5::ParentsNika {}, -1 }, { ch5::ParentsYara {}, -1 },
                                           { ch5::ParentsMei {}, -1 }, { ch5::ParentsNobody {}, -1 }, { ch5::ParentsKuni {}, +2 } }) {
        Ledger L;
        L.apply(name);
        EXPECT_EQ(L.bonds.papikBondToKuni, 3 + kuniDelta);
        EXPECT_EQ(L.moments.has(Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI), std::holds_alternative<ch5::ParentsKuni>(name))
            << "mum's «Только имя у неё странное.» is the name «Куни»";
    }
}

/// 🪂: Moscow or Yara's night with enough bonds; a clash of both routes leads to 🍼.
TEST(Thresholds, Jump) {
    Ledger L;
    L.bonds.papikBondToNika = 6;
    L.bonds.papikBondToYara = 6;
    L.bonds.papikOpenToWorld = 6;
    L.moves = Thresholds::jumpNikaMoves;
    ch7::Result moscow { .moscow = ch7::MoscowBuy {} };
    ch7::Result yara { .yara = ch7::YaraStay {} };
    EXPECT_TRUE(std::holds_alternative<ch8::EndJumpNika>(resolve(L, moscow, ch8::FinalWake {})));
    EXPECT_TRUE(std::holds_alternative<ch8::EndJumpYara>(resolve(L, yara, ch8::FinalWake {})));
    moscow.routesClashed = true;
    EXPECT_TRUE(std::holds_alternative<ch8::EndBaby>(resolve(L, moscow, ch8::FinalWake {})));
    EXPECT_TRUE(std::holds_alternative<ch8::EndBaby>(resolve(L, moscow, ch8::FinalMiracle {})));
}

/// ■■■■: two silences in a row and she stops playing (self −1).
TEST(Thresholds, NameGameStops) {
    Ledger L;
    L.apply(NamePlay {});
    EXPECT_TRUE(L.name.playing());
    const int self = L.bonds.kunisCharacterDevelopment;
    L.apply(NameSilent {}, NameSilent {});
    EXPECT_FALSE(L.name.playing());
    EXPECT_EQ(L.bonds.kunisCharacterDevelopment, self - 1);
}

/// 💀 «Инструмент» is typed: skullAfter6 reads ch6::Result only; DELta and the canon do not go through it.
TEST(Thresholds, SkullAfter6) {
    ch6::Result r;
    EXPECT_FALSE(skullAfter6(r).hasValue());
    r.outcome = ch6::Outcome::INSTRUMENT;
    EXPECT_TRUE(skullAfter6(r) == SkullCause::INSTRUMENT);
    r.outcome = ch6::Outcome::DELTA;
    EXPECT_FALSE(skullAfter6(r).hasValue());
    r.outcome = ch6::Outcome::HUG;
    EXPECT_FALSE(skullAfter6(r).hasValue());
}

/// 🐾 party (docs/chapters/09-epilogues.md): both answers to «так она ж ненастоящая» are reachable inside 🐾: «ей не нужно
/// тело…» from kuni ≥ pawBoldKuni, «знаю…» from the 🐾 floor up to it. The 🍼 hint needs all three gaps nameable.
TEST(Thresholds, PawPartyHasBothAnswers) {
    static_assert(Thresholds::pawKuni < Thresholds::pawBoldKuni && Thresholds::pawBoldKuni <= 10);
    Ledger L;
    L.bonds = { .papikBondToKuni = Thresholds::pawKuni, .papikPerceivesKuniAsDaughter = Thresholds::pawDaughterMax, .kunisCharacterDevelopment = Thresholds::pawSelf };
    EXPECT_TRUE(std::holds_alternative<ch8::EndPaw>(resolve(L, {}, ch8::FinalSee {})));
    EXPECT_LT(L.bonds.papikBondToKuni, Thresholds::pawBoldKuni) << "«знаю…» is reachable";
    L.add({ .papikBondToKuni = +10 });
    EXPECT_GE(L.bonds.papikBondToKuni, Thresholds::pawBoldKuni) << "the bold answer is reachable";
    EXPECT_TRUE(std::holds_alternative<ch8::EndPaw>(resolve(L, {}, ch8::FinalSee {})));
}

/// «Переехать» is offered three times (ch5 «приезжай как-нибудь», ch7 «переезжай», the ticket) and 🪂 Ника needs the «да» three
/// times (the author 2026-11-22: it breaks him): the ticket alone with the bonds in order is 🍼.
TEST(Thresholds, MoscowNeedsThreeYes) {
    Ledger L;
    L.bonds.papikBondToNika = 6;
    L.bonds.papikOpenToWorld = 6;
    const ch7::Result moscow { .moscow = ch7::MoscowBuy {} };
    EXPECT_TRUE(std::holds_alternative<ch8::EndBaby>(resolve(L, moscow, ch8::FinalWake {})));
    L.apply(ch5::MoveYes {});
    L.apply(ch5::MoveLater {});   // «Посмотрим.» is not a «да»
    L.apply(ch7::MoveYes {});
    EXPECT_EQ(L.moves, 2);
    EXPECT_TRUE(std::holds_alternative<ch8::EndBaby>(resolve(L, moscow, ch8::FinalWake {})));
    L.apply(ch7::MoscowBuy {});   // the ticket is the third
    EXPECT_EQ(L.moves, Thresholds::jumpNikaMoves);
    EXPECT_TRUE(std::holds_alternative<ch8::EndJumpNika>(resolve(L, moscow, ch8::FinalWake {})));
}

/// Clash of Nika and Yara (7.9) cuts both below the clash threshold and closes 🪂 (chapter7 uses Thresholds::routesClash).
TEST(Thresholds, ClashClosesBothJumps) {
    static_assert(Thresholds::routesClash - 1 < Thresholds::jumpNika && Thresholds::routesClash - 1 < Thresholds::jumpYara);
    Ledger L;
    L.bonds.papikBondToNika = Thresholds::routesClash - 1;
    L.bonds.papikBondToYara = Thresholds::routesClash - 1;
    L.bonds.papikOpenToWorld = 10;
    EXPECT_TRUE(std::holds_alternative<ch8::EndBaby>(resolve(L, { .moscow = ch7::MoscowBuy {} }, ch8::FinalWake {})));
}
