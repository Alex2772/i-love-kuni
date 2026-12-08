// The ledger arithmetic (docs/STORY_ARCH.md): the thresholds of the endings and the romantic ladder, without a Director.
// One section per former file; the test names are theirs.
#include <gtest/gtest.h>

#include <story/events/Ch7.h>

#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>

// ==== section: ThresholdsTest ====
// The ledger arithmetic of docs/STORY_ARCH.md: sequences of event types (what a player picks) against the thresholds.
// Pure functions, no Director: these hold even when the chapters are stubs.
namespace thresholds {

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
    L.apply(ch7::FridayWithKuni {}, ch7::MeiPlay {});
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
    M.apply(ch3::MeiAnswer {}, ch4::MeiVoice {}, ch5::MeiMissed {});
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

/// 🪂 endings are deeds, not numbers (TASK_game_ending_refactor.md): every bond at the top and no deed is 🍼; the one-way
/// ticket is 🪂 Ника, the night with Yara is 🪂 Яра, whatever the bonds.
TEST(Thresholds, JumpEndingsAreDeeds) {
    Ledger L;
    L.bonds = { .papikBondToKuni = 10, .papikPerceivesKuniAsDaughter = 10, .kunisCharacterDevelopment = 10, .papikBondToNika = 10, .papikBondToYara = 10, .papikBondToMei = 10, .papikSelfCare = 10, .papikOpenToWorld = 10 };
    EXPECT_TRUE(std::holds_alternative<ch8::EndBaby>(resolve(L, {}, ch8::FinalWake {}))) << "no deed: no 🪂";
    Ledger low;
    EXPECT_TRUE(std::holds_alternative<ch8::EndJumpNika>(resolve(low, { .move = ch7::Move::TICKET }, ch8::FinalWake {})));
    EXPECT_TRUE(std::holds_alternative<ch8::EndJumpYara>(resolve(low, { .yaraHome = true }, ch8::FinalWake {})));
    for (auto m : { ch7::Move::NOT_OFFERED, ch7::Move::NOT_NOW, ch7::Move::FEAR_WON }) {
        EXPECT_TRUE(std::holds_alternative<ch8::EndBaby>(resolve(L, { .move = m }, ch8::FinalWake {}))) << "the move without the ticket";
    }
    EXPECT_TRUE(std::holds_alternative<ch8::EndBaby>(resolve(L, { .move = ch7::Move::TICKET }, ch8::FinalMiracle {})));
}

/// On the move route the Final is Kuni's choice (author 2026-12-03): she goes along when he keeps her close, she has a
/// self of her own and he did not call her «никто» on the bridge, else she falls silent. Both are reachable, and neither
/// is a single number.
TEST(Thresholds, KuniChoosesOnTheMoveRoute) {
    using T = Thresholds;
    const ch7::Result moved { .move = ch7::Move::TICKET };
    const auto kuni = [&](const Ledger& L) { return std::get<ch8::EndJumpNika>(resolve(L, moved, ch8::FinalWake {})).kuni; };
    Ledger along;
    along.bonds = { .papikBondToKuni = T::pawKuni, .papikPerceivesKuniAsDaughter = T::pawDaughterMax, .kunisCharacterDevelopment = T::pawSelf };
    EXPECT_EQ(kuni(along), ch8::KuniAfterMove::ALONG);
    for (int missing = 0; missing < 3; ++missing) {
        auto M = along;
        if (missing == 0) --M.bonds.papikBondToKuni;
        if (missing == 1) ++M.bonds.papikPerceivesKuniAsDaughter;
        if (missing == 2) --M.bonds.kunisCharacterDevelopment;
        EXPECT_EQ(kuni(M), ch8::KuniAfterMove::SILENT) << missing;
    }
    // «кто это?» — «никто»: she was in his hand and heard it
    const ch7::Result denied { .meow = ch7::Meow { ch7::MeowNobody {} }, .move = ch7::Move::TICKET };
    EXPECT_EQ(std::get<ch8::EndJumpNika>(resolve(along, denied, ch8::FinalWake {})).kuni, ch8::KuniAfterMove::SILENT);
    const ch7::Result named { .meow = ch7::Meow { ch7::MeowKuni {} }, .move = ch7::Move::TICKET };
    EXPECT_EQ(std::get<ch8::EndJumpNika>(resolve(along, named, ch8::FinalWake {})).kuni, ch8::KuniAfterMove::ALONG);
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

/// 🐾 floor (docs/chapters/09-epilogues.md): exactly the thresholds are 🐾. Both balcony answers are a choice of his now
/// (ch7::BalconyHonest / BalconyShrug, not a bond split), and neither moves Kuni's bond.
TEST(Thresholds, PawFloorAndBalconyAnswers) {
    Ledger L;
    L.bonds = { .papikBondToKuni = Thresholds::pawKuni, .papikPerceivesKuniAsDaughter = Thresholds::pawDaughterMax, .kunisCharacterDevelopment = Thresholds::pawSelf };
    EXPECT_TRUE(std::holds_alternative<ch8::EndPaw>(resolve(L, {}, ch8::FinalSee {})));
    for (const ch7::Balcony& b : { ch7::Balcony { ch7::BalconyHonest {} }, ch7::Balcony { ch7::BalconyShrug {} } }) {
        auto M = L;
        std::visit([&](auto e) { M.apply(e); }, b);
        EXPECT_EQ(M.bonds.papikBondToKuni, L.bonds.papikBondToKuni);
        EXPECT_TRUE(std::holds_alternative<ch8::EndPaw>(resolve(M, {}, ch8::FinalSee {})));
    }
}

/// The guest trip is not the move (author 2026-12-03): «приеду» buys a return ticket and sets PAPIK_VISITED_NIKA only; the
/// first boss alone buys nothing; only OneWayTicket (both bosses down) is the deed of 🪂 Ника, and it gives no party.
TEST(Thresholds, GuestTicketIsNotTheMove) {
    Ledger L;
    L.apply(ch7::VisitGo {}, ch7::MoveBeaten {});
    EXPECT_TRUE(L.moments.has(Moment::PAPIK_VISITED_NIKA));
    EXPECT_FALSE(L.moments.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET));
    EXPECT_EQ(L.strength, Strength::START + Strength::MOSCOW) << "«переезд» beaten pays";
    L.apply(ch7::AloneBeaten {}, ch7::OneWayTicket {});
    EXPECT_TRUE(L.moments.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET));
    EXPECT_EQ(L.parties, 0);
}

/// The new gates are on real roads (ch3–ch5 picks), and each later one is a step up from the one before, never a jump:
/// Nika's «приезжай», «приеду» → the move talk; Yara's call, «открывайся» → her «давай» → «поеду» one step warmer.
TEST(Thresholds, NewGatesAreReachable) {
    using T = Thresholds;
    Ledger nika;
    nika.apply(ch3::NikaStarted {}, ch4::NikaHeard {});
    EXPECT_GE(nika.bonds.papikBondToNika, T::nikaVisit);
    nika.apply(ch7::VisitGo {});
    EXPECT_GE(nika.bonds.papikBondToNika, T::nikaMoveTalk) << "the guest trip opens the move talk";
    Ledger shy;
    shy.apply(ch3::NikaStarted {});
    EXPECT_LT(shy.bonds.papikBondToNika, T::nikaVisit) << "one message is not «приезжай»";

    Ledger yara;
    yara.apply(ch4::YaraHelmet {}, ch5::YaraColour {});   // the helmet at the circle, then the colour at the workshop
    EXPECT_GE(yara.bonds.papikBondToYara, T::yaraCall);
    yara.apply(ch7::FutureOpen {});
    EXPECT_GE(yara.bonds.papikBondToYara, T::yaraInvite);
    yara.apply(ch7::YaraComes {});
    EXPECT_LT(yara.bonds.papikBondToYara, T::yaraGoesHome) << "the call and «давай» alone are friends (route_yara_friends)";
    Ledger close;
    close.apply(ch4::YaraHelmet {}, ch5::YaraColour {}, ch5::StrokeSteady {});   // + the steady line on the hood
    EXPECT_GE(close.bonds.papikBondToYara, T::epilogueYara) << "she rents the box herself";
    EXPECT_GE(close.bonds.papikBondToYara, T::epilogueYara);
    close.apply(ch5::ShopKamori {}, ch7::YaraComes {});   // + the Kamori portrait at the shop, then her «давай»
    EXPECT_GE(close.bonds.papikBondToYara, T::yaraGoesHome);
    Ledger open;
    open.apply(ch4::YaraHelmet {}, ch5::YaraColour {}, ch5::ShopKamori {}, ch5::ParentsYara {}, ch7::FutureOpen {}, ch7::YaraComes {});
    EXPECT_GE(open.bonds.papikBondToYara, T::yaraGoesHome) << "«открывайся» on a warmer road (route_jump_yara)";
    Ledger back = Ledger {};
    back.apply(ch4::YaraHelmet {}, ch5::YaraColour {}, ch7::FutureBack {});
    EXPECT_LT(back.bonds.papikBondToYara, T::yaraInvite) << "«вернуться» leaves her busy on Friday";
    static_assert(T::nikaVisit < T::nikaMoveTalk && T::yaraCall < T::yaraInvite && T::yaraInvite < T::yaraGoesHome);
}

/// One party per playthrough: PartyAttended counts it, the second one or one after «не приду» breaks the invariant
/// (events/OneParty.cpp; with no sink set kn::invariantBroken throws). After the one-way ticket the party is his farewell.
TEST(Thresholds, OnePartyPerPlaythrough) {
    Ledger L;
    L.apply(ch7::PartyAttended {});
    EXPECT_EQ(L.parties, 1);
    EXPECT_ANY_THROW(L.apply(ch7::PartyAttended {}));
    Ledger moved;
    moved.apply(ch7::OneWayTicket {});
    EXPECT_NO_THROW(moved.apply(ch7::PartyAttended {}));
    EXPECT_EQ(moved.parties, 1);
    Ledger skipped;
    skipped.apply(ch7::FridaySkip {});
    EXPECT_ANY_THROW(skipped.apply(ch7::PartyAttended {}));
}

/// The 🪂 endings need their deeds at the end (events/OneParty.cpp, EndingReached): the ticket and the farewell party for
/// Nika, the night and its one party for Yara.
TEST(Thresholds, JumpEndingsCheckTheirDeeds) {
    EXPECT_ANY_THROW(Ledger {}.apply(EndingReached { .id = EndingId::JUMP_NIKA }));
    EXPECT_ANY_THROW(Ledger {}.apply(EndingReached { .id = EndingId::JUMP_YARA }));
    Ledger nikaNoFarewell;
    nikaNoFarewell.apply(ch7::OneWayTicket {});
    EXPECT_ANY_THROW(nikaNoFarewell.apply(EndingReached { .id = EndingId::JUMP_NIKA }));
    Ledger nika;
    nika.apply(ch7::OneWayTicket {}, ch7::PartyAttended {});
    EXPECT_NO_THROW(nika.apply(EndingReached { .id = EndingId::JUMP_NIKA }));
    Ledger yara;
    yara.apply(ch7::PartyAttended {}, ch7::YaraHome {});
    EXPECT_NO_THROW(yara.apply(EndingReached { .id = EndingId::JUMP_YARA }));
    Ledger yaraNoParty;
    yaraNoParty.apply(ch7::YaraHome {});
    EXPECT_ANY_THROW(yaraNoParty.apply(EndingReached { .id = EndingId::JUMP_YARA }));
}

}   // namespace thresholds

// ==== section: RomanceTest ====
// The romantic ladder (EDITS «Романтическая ветка между папиком и Куней»): every step is higher than the last one and is opened by
// the player's own picks. Ledger arithmetic (no Director) and the sources read as text.
//  - Romance.NightNeedsEveryKey: she comes to his door (04_crisis/01_crisis/Night.cpp) only if she decided herself (Moment::KUNI_KEPT_PINK_HAIR), he is
//    close, no daughter in her, and he played back at least `nightFlirts` times; whoever never jabbed back does not get there;
//  - Romance.JabbingBackIsNotTheOnlyFlirt: the night is reachable (GameBalance.KuniNight measures it on whole playthroughs);
//  - Romance.BanterAnswersAreDifferentRoads: the three answers to her jab are a jab (bond), a wave (nothing), a daughter;
//  - Romance.ChapterOneHeDoesNotBlush: of the three blushes of his in chapter 1 at most one stays (she blushes, he is busy);
//  - Romance.EveryLadderStepIsInTheStory: the scenes of the ladder are in the chapters, not only in the docs.
namespace romance {

using namespace story;

namespace {

namespace fs = std::filesystem;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src not found above " << fs::current_path();
    return {};
}

std::string slurp(const fs::path& p) {
    std::ifstream f(p);
    std::stringstream s;
    s << f.rdbuf();
    return s.str();
}

/// A warm chapter 1–8 of a player who jabs back (everything declared by events, nothing from the engine).
Ledger warmFlirt() {
    Ledger L;
    L.apply(ch1::ApproachShirt {}, ch1::LapTease {}, ch1::NamePretty {}, ch1::MaidFree {});
    L.apply(ch2::MasterStop {}, NamePlay {}, ch2::ListAdmitted {}, ch2::EarTease {}, BanterBack {}, ch2::DareKuni {});
    L.apply(ch3::PeekAsk {}, ch3::PubertClean {}, BanterBack {}, ch3::AdviceOwn {}, NamePlay {}, ch3::FlourTease {});
    L.apply(ch4::OnlyDodge {}, ch4::LapTease {}, NamePlay {});
    L.apply(ch5::ChokerByHim {}, ch5::DaughterWhoThen {}, ch5::FoodAskedIfAte {}, ch5::HairTease {}, ch5::ParentsKuni {}, NamePlay {});
    L.apply(inv5::HairKeep {});
    return L;
}

}   // namespace

TEST(Romance, NightNeedsEveryKey) {
    // the warm play opens the night: each case below takes away one key of it
    const auto warm = warmFlirt();
    ASSERT_TRUE(nightOpens(warm)) << "bond " << warm.bonds.papikBondToKuni << ", daughter " << warm.bonds.papikPerceivesKuniAsDaughter
                                  << ", flirts " << warm.flirts;
    // she did not decide herself (the hair reverted: no Moment::KUNI_KEPT_PINK_HAIR)
    Ledger revert = warmFlirt();
    revert.moments.remove(Moment::KUNI_KEPT_PINK_HAIR);
    EXPECT_FALSE(nightOpens(revert));
    // a daughter in her
    Ledger kid = warmFlirt();
    kid.add({ .papikPerceivesKuniAsDaughter = +10 });
    EXPECT_FALSE(nightOpens(kid));
    // not close
    Ledger far = warmFlirt();
    far.add({ .papikBondToKuni = -10 });
    EXPECT_FALSE(nightOpens(far));
    // never jabbed back: the same picks with the «как папаша» / «отмахнуться» answers, the bond is the same by other picks
    Ledger shy;
    shy.apply(ch1::ApproachShirt {}, ch1::LapBack {}, ch1::NamePretty {}, ch1::MaidFree {});
    shy.apply(ch2::MasterAnything {}, ch2::EarBack {}, BanterWave {}, ch2::ListAdmitted {}, ch2::ListScore9 {});
    shy.apply(ch3::PeekAsk {}, ch3::PubertClean {}, BanterWave {}, ch3::FlourBack {}, ch3::NikaNone {});
    shy.apply(inv5::HairKeep {});
    shy.add({ .papikBondToKuni = +10, .papikPerceivesKuniAsDaughter = -10 });   // however close he is
    EXPECT_LT(shy.flirts, Thresholds::nightFlirts);
    EXPECT_FALSE(nightOpens(shy)) << "whoever never jabbed back does not get to the night";
}

TEST(Romance, BanterAnswersAreDifferentRoads) {
    Ledger back, wave, dad;
    back.apply(BanterBack {});
    wave.apply(BanterWave {});
    dad.apply(BanterDad {});
    EXPECT_GT(back.bonds.papikBondToKuni, wave.bonds.papikBondToKuni);
    EXPECT_EQ(back.flirts, 1);
    EXPECT_EQ(wave.flirts, 0);
    EXPECT_EQ(dad.flirts, 0);
    EXPECT_GT(dad.bonds.papikPerceivesKuniAsDaughter, wave.bonds.papikPerceivesKuniAsDaughter);
    EXPECT_EQ(dad.bonds.papikBondToKuni, wave.bonds.papikBondToKuni);
}

TEST(Romance, ChapterOneHeDoesNotBlush) {
    const auto dir = repoRoot() / "story" / "src" / "story" / "01_meeting" / "01_rain";
    static const std::regex hisBlush(R"(img::rain::(stairs_catch_blush|face_red|face_red_hearts)\b)");
    int blushes = 0;
    for (const auto& e : fs::directory_iterator(dir)) {
        const auto text = slurp(e.path());
        for (std::sregex_iterator it(text.begin(), text.end(), hisBlush), end; it != end; ++it) ++blushes;
    }
    EXPECT_LE(blushes, 1) << "chapter 1 cools down: he is busy with the police and a wet girl, only she blushes (EDITS «Романтическая ветка», step 1)";
}

TEST(Romance, EveryLadderStepIsInTheStory) {
    const auto src = repoRoot() / "story" / "src" / "story";
    const auto has = [&](const char* file, const char* needle) {
        EXPECT_NE(slurp(src / file).find(needle), std::string::npos) << file << " lost «" << needle << "»";
    };
    has("01_meeting/03_list/Chapter2.cpp", "ch2Banter");             // step 2: her jab, three answers
    has("01_meeting/05_chats/Chapter3.cpp", "ch3Jealous");            // step 3: the first jealousy
    has("02_world/02_workshop/NotReal.cpp", "fireplace_lean");         // step 4: the almost-kiss before the phrase
    has("02_world/04_care/Daughter.cpp", "whoThenByHand");         // step 5: «а кто тогда?» answered by her hand on the choker
    has("03_memory/02_locked/Key.cpp", "плед");                       // «зеркальные жесты»: he covers her with the plaid
    has("02_world/02_workshop/Workshop.cpp", "Она не горничная");      // he stands up for her before Irina
    has("02_world/04_care/Morning.cpp", "ChokerByHim");            // he fastens her choker himself
    has("04_crisis/01_crisis/Chapter6.cpp", "ch6Night");              // step 7: she comes to his door herself
    has("06_finale/03_morning/Quiet.cpp", "KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT");           // the morning after: the tea with two spoons
}

}   // namespace romance
