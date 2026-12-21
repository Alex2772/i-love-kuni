// The ledger arithmetic (docs/STORY_ARCH.md): the thresholds of the endings and the romantic ladder, without a Director.
// One section per former file; the test names are theirs.
#include <gtest/gtest.h>

#include <story/events/Ch7.h>

#include <array>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>
#include <utility>

// ==== section: ThresholdsTest ====
// The ledger arithmetic of docs/STORY_ARCH.md: sequences of event types (what a player picks) against the thresholds.
// Pure functions, no Director: these hold even when the chapters are stubs.
namespace thresholds {

using namespace story;

namespace {
finale_act::morning::Ending resolve(const Ledger& L, const beforeparty::invitation::Result& ch7, finale_act::morning::Final f) { return finale_act::morning::resolveEnding(L, ch7, f); }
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

/// 🐾 doesn't need every best pick: a warm, not perfect playthrough of chapters 1–5 gets there, with her on the Friday.
TEST(Thresholds, PawWithoutPerfectPlay) {
    Ledger L;
    L.apply(meeting::rain::ApproachShirt {}, meeting::rain::LapStay {}, meeting::rain::NamePretty {}, meeting::rain::MaidFree {});
    L.apply(meeting::list::MasterStop {}, NamePlay {}, meeting::list::ListAdmitted {}, meeting::list::EarScratch {}, meeting::dare::DareKuni {});
    L.apply(meeting::chats::PeekAsk {}, meeting::chats::PubertScold {}, meeting::chats::AdviceOwn {}, NamePlay {});
    L.apply(world::wedding::OnlyDodge {}, world::workshop::LapStay {}, NamePlay {});
    L.apply(world::care::ChokerByHim {}, memory::locked::DoorTold {}, world::care::FoodAskedIfAte {}, world::second_week::HairBrake {}, world::second_week::ParentsKuni {},
            world::care::DaughterSorry {}, NamePlay {});
    L.apply(finale_act::friday::FridayWithKuni {}, beforeparty::mei::MeiPlay {});
    // self is hers alone (docs/MECHANICS.md §3): it comes only from Kuni's picks in the interludes
    L.apply(meeting::interlude1::PubertRoasted {}, meeting::interlude2::EgeHeard {}, meeting::interlude2::CrushDirect {}, world::interlude3::NotesOne {}, meeting::interlude2::CrushMine {}, memory::cabinet::HairKeep {});
    EXPECT_GE(L.bonds.papikBondToKuni, Thresholds::pawKuni);
    EXPECT_LE(L.bonds.papikPerceivesKuniAsDaughter, Thresholds::pawDaughterMax);
    EXPECT_GE(L.bonds.kunisCharacterDevelopment, Thresholds::pawSelf);
    // the numbers are its floor only: the Friday he took her to is the deed too, and chapter 7's to remember
    const beforeparty::invitation::Result ch7 { .friday = finale_act::friday::FridayWithKuni {} };
    EXPECT_TRUE(std::holds_alternative<finale_act::morning::EndPaw>(resolve(L, ch7, finale_act::morning::FinalSee {})));
}

TEST(Thresholds, TheAvatarAnswerCanTurnDownThePawEnding) {
    using namespace finale_act::morning;
    Ledger L;
    L.bonds.papikBondToKuni = Thresholds::pawKuni;
    L.bonds.papikPerceivesKuniAsDaughter = Thresholds::pawDaughterMax;
    L.bonds.kunisCharacterDevelopment = Thresholds::pawSelf;
    const beforeparty::invitation::Result ch7 { .friday = finale_act::friday::FridayWithKuni {} };

    ASSERT_TRUE(showsHerOwnLook(L, ch7));
    EXPECT_TRUE(std::holds_alternative<EndPaw>(resolve(L, ch7, FinalSee {})));
    const auto ending = resolve(L, ch7, FinalAvatar {});
    ASSERT_TRUE(std::holds_alternative<EndFar>(ending));
    EXPECT_EQ(std::get<EndFar>(ending).shortOf, PawGap::AVATAR);
}

/// Her own look in «Утро» is the marker of the road to 🐾 (the author, 2026-12-13): it shows exactly where «я тебя вижу»
/// is his line to say at the clock and is 🐾 — the three numbers, the Friday he took her to, and he is not going after the
/// ticket or the night with Yara. So it never lies: with the look shown the ending is 🐾. Her self alone is not the look
/// (it was `confidentLookSelf`): self 5 and a Friday without her is «Издалека», in the uniform.
TEST(Thresholds, OwnLookIsThePawRoad) {
    using T = Thresholds;
    using Ch7 = beforeparty::invitation::Result;
    namespace friday = finale_act::friday;
    const std::array<std::pair<const char*, Ch7>, 6> roads {{
        { "no Friday", Ch7 {} },
        { "«пошли вместе»", Ch7 { .friday = friday::FridayWithKuni {} } },
        { "«позвать Яру»", Ch7 { .friday = friday::FridayYara {} } },
        { "«не приду»", Ch7 { .friday = friday::FridaySkip {} } },
        { "the farewell with her, the ticket bought", Ch7 { .move = beforeparty::not_two_days::Move::TICKET, .friday = friday::FridayWithKuni {} } },
        { "the night with Yara", Ch7 { .friday = friday::FridayYara {}, .yaraHome = true } },
    }};
    for (const int kuni : { 0, T::pawKuni - 1, T::pawKuni, T::pawKuni + 2 })
        for (const int daughter : { 0, T::pawDaughterMax, T::pawDaughterMax + 1, T::seeBlockedDaughter })
            for (const int self : { 0, T::pawSelf - 1, T::pawSelf, 5 })
                for (const auto& [how, ch7] : roads) {
                    Ledger L;
                    L.bonds = { .papikBondToKuni = kuni, .papikPerceivesKuniAsDaughter = daughter, .kunisCharacterDevelopment = self };
                    const bool paw = std::holds_alternative<finale_act::morning::EndPaw>(resolve(L, ch7, finale_act::morning::FinalSee {}));
                    const bool going = ch7.movedToNika() || ch7.yaraHome;
                    EXPECT_EQ(finale_act::morning::showsHerOwnLook(L, ch7), paw && !going) << "kuni " << kuni << ", daughter " << daughter << ", self " << self << ", " << how;
                }
}

/// A faded Kuni: always giving in (interludes) pushes self to Thresholds::serveMaxSelf. She lives on: only the crisis
/// kills her (Endings.KuniDiesOnlyInTheCrisis).
TEST(Thresholds, FadedBySelf) {
    Ledger L;
    L.apply(meeting::interlude1::PubertGaveIn {}, meeting::interlude2::EgeGrey {}, meeting::interlude2::CrushGrey {}, meeting::interlude2::SpyGrey {}, world::interlude3::FreezeServe {});
    EXPECT_LE(L.bonds.kunisCharacterDevelopment, Thresholds::serveMaxSelf) << "self = " << L.bonds.kunisCharacterDevelopment;
    EXPECT_TRUE(fading(L));
}

/// 💸: Mei reaches Thresholds::meiInvest only if he answers her (ch3), takes the call (ch4) or keeps writing (ch5);
/// a playthrough that stays careful never gets the «вложиться» option.
TEST(Thresholds, MeiReachesInvest) {
    Ledger L;
    L.apply(meeting::chats::MeiAnswer {}, world::wedding::MeiVideo {});
    EXPECT_GE(L.bonds.papikBondToMei, Thresholds::meiInvest);
    Ledger M;
    M.apply(meeting::chats::MeiAnswer {}, world::wedding::MeiVoice {}, world::care::MeiMissed {});
    EXPECT_GE(M.bonds.papikBondToMei, Thresholds::meiInvest);
    Ledger N;
    N.apply(meeting::chats::MeiAnswer {}, world::wedding::MeiLater {}, world::care::MeiSlow {});
    EXPECT_LT(N.bonds.papikBondToMei, Thresholds::meiInvest);
    Ledger O;
    O.apply(meeting::chats::MeiSilence {});
    EXPECT_EQ(O.bonds.papikBondToMei, 0);
}

/// ch5 «Родители», «а как зовут?»: each girl is on the road of the best choices (the thresholds are what the deltas give by
/// then), and a careless playthrough does not reach them. Yara's second key (ch4.workshop()) is the scene's.
TEST(Thresholds, ParentsNamesAreReachable) {
    using T = Thresholds;
    Ledger kuni;
    kuni.apply(meeting::rain::ApproachShirt {}, meeting::rain::LapStay {}, meeting::rain::NamePretty {});
    EXPECT_GE(kuni.bonds.papikBondToKuni, T::parentsKuni);
    EXPECT_LT(Ledger {}.bonds.papikBondToKuni, T::parentsKuni) << "not from the start: he says it only when it is true";

    Ledger nika;
    nika.apply(meeting::chats::NikaStarted {}, world::wedding::NikaHeard {});
    EXPECT_GE(nika.bonds.papikBondToNika, T::parentsNika);
    Ledger barsuk;
    barsuk.apply(world::wedding::BarsukForwards {}, world::wedding::NikaHeard {});
    EXPECT_GE(barsuk.bonds.papikBondToNika, T::parentsNika) << "the Barsuk road reaches her too";
    Ledger coldNika;
    coldNika.apply(meeting::chats::NikaStarted {}, world::wedding::NikaWhy {});
    EXPECT_LT(coldNika.bonds.papikBondToNika, T::parentsNika);

    Ledger yara;
    yara.apply(world::workshop::YaraHelmet {});
    EXPECT_GE(yara.bonds.papikBondToYara, T::parentsYara);
    Ledger phone;
    phone.apply(world::workshop::YaraPhone {});
    EXPECT_LT(phone.bonds.papikBondToYara, T::parentsYara);

    Ledger mei;
    mei.apply(meeting::chats::MeiAnswer {}, world::wedding::MeiVoice {});
    EXPECT_GE(mei.bonds.papikBondToMei, T::parentsMei);
    Ledger coldMei;
    coldMei.apply(meeting::chats::MeiAnswer {}, world::wedding::MeiLater {});
    EXPECT_LT(coldMei.bonds.papikBondToMei, T::parentsMei);
}

/// His answer to mum changes the bonds only of the girl he named, and Kuni (in the room) hears every name but her own.
TEST(Thresholds, ParentsNameMovesBonds) {
    for (const auto& [name, kuniDelta] : { std::pair<world::second_week::ParentsName, int> { world::second_week::ParentsNika {}, -1 }, { world::second_week::ParentsYara {}, -1 },
                                           { world::second_week::ParentsMei {}, -1 }, { world::second_week::ParentsNobody {}, -1 }, { world::second_week::ParentsKuni {}, +2 } }) {
        Ledger L;
        L.apply(name);
        EXPECT_EQ(L.bonds.papikBondToKuni, 3 + kuniDelta);
        EXPECT_EQ(L.moments.has(Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI), std::holds_alternative<world::second_week::ParentsKuni>(name))
            << "mum's «Только имя у неё странное.» is the name «Куни»";
    }
}

/// 🪂 endings are deeds, not numbers (TASK_game_ending_refactor.md): every bond at the top and no deed is 🍼; the one-way
/// ticket is 🪂 Ника, the night with Yara is 🪂 Яра, whatever the bonds.
TEST(Thresholds, JumpEndingsAreDeeds) {
    Ledger L;
    L.bonds = { .papikBondToKuni = 10, .papikPerceivesKuniAsDaughter = 10, .kunisCharacterDevelopment = 10, .papikBondToNika = 10, .papikBondToYara = 10, .papikBondToMei = 10, .papikSelfCare = 10, .papikOpenToWorld = 10 };
    EXPECT_TRUE(std::holds_alternative<finale_act::morning::EndBaby>(resolve(L, {}, finale_act::morning::FinalWake {}))) << "no deed: no 🪂";
    Ledger low;
    EXPECT_TRUE(std::holds_alternative<finale_act::morning::EndJumpNika>(resolve(low, { .move = beforeparty::not_two_days::Move::TICKET }, finale_act::morning::FinalWake {})));
    EXPECT_TRUE(std::holds_alternative<finale_act::morning::EndJumpYara>(resolve(low, { .yaraHome = true }, finale_act::morning::FinalWake {})));
    for (auto m : { beforeparty::not_two_days::Move::NOT_OFFERED, beforeparty::not_two_days::Move::NOT_NOW, beforeparty::not_two_days::Move::FEAR_WON }) {
        EXPECT_TRUE(std::holds_alternative<finale_act::morning::EndBaby>(resolve(L, { .move = m }, finale_act::morning::FinalWake {}))) << "the move without the ticket";
    }
    EXPECT_TRUE(std::holds_alternative<finale_act::morning::EndBaby>(resolve(L, { .move = beforeparty::not_two_days::Move::TICKET }, finale_act::morning::FinalMiracle {})));
}

/// On the move route the Final is Kuni's choice (author 2026-12-03): she goes along when he keeps her close, she has a
/// self of her own and he did not call her «никто» on the bridge, else she falls silent. Both are reachable, and neither
/// is a single number.
TEST(Thresholds, KuniChoosesOnTheMoveRoute) {
    using T = Thresholds;
    const beforeparty::invitation::Result moved { .move = beforeparty::not_two_days::Move::TICKET };
    const auto kuni = [&](const Ledger& L) { return std::get<finale_act::morning::EndJumpNika>(resolve(L, moved, finale_act::morning::FinalWake {})).kuni; };
    Ledger along;
    along.bonds = { .papikBondToKuni = T::pawKuni, .papikPerceivesKuniAsDaughter = T::pawDaughterMax, .kunisCharacterDevelopment = T::pawSelf };
    EXPECT_EQ(kuni(along), finale_act::morning::KuniAfterMove::ALONG);
    for (int missing = 0; missing < 3; ++missing) {
        auto M = along;
        if (missing == 0) --M.bonds.papikBondToKuni;
        if (missing == 1) ++M.bonds.papikPerceivesKuniAsDaughter;
        if (missing == 2) --M.bonds.kunisCharacterDevelopment;
        EXPECT_EQ(kuni(M), finale_act::morning::KuniAfterMove::SILENT) << missing;
    }
    // «кто это?» — «никто»: she was in his hand and heard it
    const beforeparty::invitation::Result denied { .meow = beforeparty::one_shirt::Meow { beforeparty::one_shirt::MeowNobody {} }, .move = beforeparty::not_two_days::Move::TICKET };
    EXPECT_EQ(std::get<finale_act::morning::EndJumpNika>(resolve(along, denied, finale_act::morning::FinalWake {})).kuni, finale_act::morning::KuniAfterMove::SILENT);
    const beforeparty::invitation::Result named { .meow = beforeparty::one_shirt::Meow { beforeparty::one_shirt::MeowKuni {} }, .move = beforeparty::not_two_days::Move::TICKET };
    EXPECT_EQ(std::get<finale_act::morning::EndJumpNika>(resolve(along, named, finale_act::morning::FinalWake {})).kuni, finale_act::morning::KuniAfterMove::ALONG);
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

/// 💀 «Инструмент» is typed: skullAfter6 reads crisis::crisis::Result only; DELta and the canon do not go through it.
TEST(Thresholds, SkullAfter6) {
    crisis::crisis::Result r;
    EXPECT_FALSE(skullAfter6(r));
    r.outcome = crisis::crisis::Outcome::INSTRUMENT;
    EXPECT_TRUE(skullAfter6(r));
    r.outcome = crisis::crisis::Outcome::DELTA;
    EXPECT_FALSE(skullAfter6(r));
    r.outcome = crisis::crisis::Outcome::HUG;
    EXPECT_FALSE(skullAfter6(r));
}

/// 🐾 floor (docs/chapters/09-epilogues.md): exactly the thresholds are 🐾, with her on the Friday (the party is its deed
/// too, Endings.PawNeedsTheParty). Both balcony answers are a choice of his now (finale_act::friday::BalconyHonest /
/// BalconyShrug, not a bond split), and neither moves Kuni's bond.
TEST(Thresholds, PawFloorAndBalconyAnswers) {
    Ledger L;
    L.bonds = { .papikBondToKuni = Thresholds::pawKuni, .papikPerceivesKuniAsDaughter = Thresholds::pawDaughterMax, .kunisCharacterDevelopment = Thresholds::pawSelf };
    // the balcony is at the party he took her to
    const beforeparty::invitation::Result ch7 { .friday = finale_act::friday::FridayWithKuni {} };
    EXPECT_TRUE(std::holds_alternative<finale_act::morning::EndPaw>(resolve(L, ch7, finale_act::morning::FinalSee {})));
    for (const finale_act::friday::Balcony& b : { finale_act::friday::Balcony { finale_act::friday::BalconyHonest {} }, finale_act::friday::Balcony { finale_act::friday::BalconyShrug {} } }) {
        auto M = L;
        std::visit([&](auto e) { M.apply(e); }, b);
        EXPECT_EQ(M.bonds.papikBondToKuni, L.bonds.papikBondToKuni);
        EXPECT_TRUE(std::holds_alternative<finale_act::morning::EndPaw>(resolve(M, ch7, finale_act::morning::FinalSee {})));
    }
}

/// The guest trip is not the move (author 2026-12-03): «приеду» buys a return ticket and sets PAPIK_VISITED_NIKA only; the
/// first boss alone buys nothing; only OneWayTicket (both bosses down) is the deed of 🪂 Ника, and it gives no party.
TEST(Thresholds, GuestTicketIsNotTheMove) {
    Ledger L;
    L.apply(beforeparty::one_shirt::VisitGo {}, beforeparty::not_two_days::MoveBeaten {});
    EXPECT_TRUE(L.moments.has(Moment::PAPIK_VISITED_NIKA));
    EXPECT_FALSE(L.moments.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET));
    EXPECT_EQ(L.strength, Strength::START + Strength::MOSCOW) << "«переезд» beaten pays";
    L.apply(beforeparty::not_two_days::AloneBeaten {}, beforeparty::not_two_days::OneWayTicket {});
    EXPECT_TRUE(L.moments.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET));
    EXPECT_EQ(L.parties, 0);
}

/// The new gates are on real roads (ch3–ch5 picks), and each later one is a step up from the one before: Nika's «приезжай»,
/// «приеду» → the move talk; Yara's call, «открывайся» → her «давай» → «поеду» one step warmer. The move talk is Nika's whole
/// road (the owner, 2026-12-21: with the helmet's −3 kindness alone does not assemble the 3x, GameBalance.XXX).
TEST(Thresholds, NewGatesAreReachable) {
    using T = Thresholds;
    Ledger nika;
    nika.apply(meeting::chats::NikaStarted {}, world::wedding::NikaHeard {});
    EXPECT_GE(nika.bonds.papikBondToNika, T::nikaVisit);
    nika.apply(world::wedding::BarsukForwards {}, world::workshop::YaraPhone {}, world::care::CheckExact {}, world::second_week::DiplomaLook {},
               world::second_week::PickMeNo {}, beforeparty::one_shirt::VisitGo {});   // the whole road for her; the week with Yara (YaraHelmet, Nika −3) is
                                                                                          // given up for her phone: with the helmet he is one point short
    EXPECT_GE(nika.bonds.papikBondToNika, T::nikaMoveTalk) << "the guest trip opens the move talk";
    Ledger shy;
    shy.apply(meeting::chats::NikaStarted {});
    EXPECT_LT(shy.bonds.papikBondToNika, T::nikaVisit) << "one message is not «приезжай»";

    Ledger yara;
    yara.apply(world::workshop::YaraHelmet {}, world::second_week::YaraColour {});   // the helmet at the circle, then the colour at the workshop
    EXPECT_GE(yara.bonds.papikBondToYara, T::yaraCall);
    yara.apply(beforeparty::yara_garage::FutureOpen {});
    EXPECT_GE(yara.bonds.papikBondToYara, T::yaraInvite);
    yara.apply(finale_act::friday::YaraComes {});
    EXPECT_LT(yara.bonds.papikBondToYara, T::yaraGoesHome) << "the call and «давай» alone are friends (route_yara_friends)";
    Ledger close;
    close.apply(world::workshop::YaraHelmet {}, world::second_week::YaraColour {}, world::care::StrokeSteady {});   // + the steady line on the hood
    EXPECT_GE(close.bonds.papikBondToYara, T::epilogueYara) << "she rents the box herself";
    EXPECT_GE(close.bonds.papikBondToYara, T::epilogueYara);
    close.apply(world::care::ShopKamori {}, finale_act::friday::YaraComes {});   // + the Kamori portrait at the shop, then her «давай»
    EXPECT_GE(close.bonds.papikBondToYara, T::yaraGoesHome);
    Ledger open;
    open.apply(world::workshop::YaraHelmet {}, world::second_week::YaraColour {}, world::care::ShopKamori {}, world::second_week::ParentsYara {}, beforeparty::yara_garage::FutureOpen {}, finale_act::friday::YaraComes {});
    EXPECT_GE(open.bonds.papikBondToYara, T::yaraGoesHome) << "«открывайся» on a warmer road (route_jump_yara)";
    Ledger back = Ledger {};
    back.apply(world::workshop::YaraHelmet {}, world::second_week::YaraColour {}, beforeparty::yara_garage::FutureBack {});
    EXPECT_LT(back.bonds.papikBondToYara, T::yaraInvite) << "«вернуться» leaves her busy on Friday";
    static_assert(T::nikaVisit < T::nikaMoveTalk && T::yaraCall < T::yaraInvite && T::yaraInvite < T::yaraGoesHome);
}

/// One party per playthrough: PartyAttended counts it, the second one or one after «не приду» breaks the invariant
/// (events/OneParty.cpp; with no sink set kn::invariantBroken throws). The ticket is bought the day after the party
/// (owner, 2026-12-14): neither needs the other.
TEST(Thresholds, OnePartyPerPlaythrough) {
    Ledger L;
    L.apply(finale_act::friday::PartyAttended {});
    EXPECT_EQ(L.parties, 1);
    EXPECT_ANY_THROW(L.apply(finale_act::friday::PartyAttended {}));
    Ledger moved;
    moved.apply(beforeparty::not_two_days::OneWayTicket {});
    EXPECT_NO_THROW(moved.apply(finale_act::friday::PartyAttended {}));
    EXPECT_EQ(moved.parties, 1);
    Ledger skipped;
    skipped.apply(finale_act::friday::FridaySkip {});
    EXPECT_ANY_THROW(skipped.apply(finale_act::friday::PartyAttended {}));
}

/// The 🪂 endings need their deeds at the end (events/OneParty.cpp, EndingReached): the ticket for Nika — the party is before
/// the decision (owner, 2026-12-14), he may have skipped it and still go —, the night and its one party for Yara.
TEST(Thresholds, JumpEndingsCheckTheirDeeds) {
    EXPECT_ANY_THROW(Ledger {}.apply(EndingReached { .id = EndingId::JUMP_NIKA }));
    EXPECT_ANY_THROW(Ledger {}.apply(EndingReached { .id = EndingId::JUMP_YARA }));
    Ledger nikaNoParty;
    nikaNoParty.apply(beforeparty::not_two_days::OneWayTicket {});
    EXPECT_NO_THROW(nikaNoParty.apply(EndingReached { .id = EndingId::JUMP_NIKA })) << "«не приду» and the move are one road";
    Ledger nika;
    nika.apply(beforeparty::not_two_days::OneWayTicket {}, finale_act::friday::PartyAttended {});
    EXPECT_NO_THROW(nika.apply(EndingReached { .id = EndingId::JUMP_NIKA }));
    Ledger yara;
    yara.apply(finale_act::friday::PartyAttended {}, finale_act::friday::YaraHome {});
    EXPECT_NO_THROW(yara.apply(EndingReached { .id = EndingId::JUMP_YARA }));
    Ledger yaraNoParty;
    yaraNoParty.apply(finale_act::friday::YaraHome {});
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
    L.apply(meeting::rain::ApproachShirt {}, meeting::rain::LapTease {}, meeting::rain::NamePretty {}, meeting::rain::MaidFree {});
    L.apply(meeting::list::MasterStop {}, NamePlay {}, meeting::list::ListAdmitted {}, meeting::list::EarTease {}, BanterBack {}, meeting::dare::DareKuni {});
    L.apply(meeting::chats::PeekAsk {}, meeting::chats::PubertClean {}, BanterBack {}, meeting::chats::AdviceOwn {}, NamePlay {}, meeting::chats::FlourTease {});
    L.apply(world::wedding::OnlyDodge {}, world::workshop::LapTease {}, NamePlay {});
    L.apply(world::care::ChokerByHim {}, world::care::DaughterWhoThen {}, world::care::FoodAskedIfAte {}, world::second_week::HairTease {}, world::second_week::ParentsKuni {}, NamePlay {});
    L.apply(memory::cabinet::HairKeep {});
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
    shy.apply(meeting::rain::ApproachShirt {}, meeting::rain::LapBack {}, meeting::rain::NamePretty {}, meeting::rain::MaidFree {});
    shy.apply(meeting::list::MasterAnything {}, meeting::list::EarBack {}, BanterWave {}, meeting::list::ListAdmitted {}, meeting::list::ListScore9 {});
    shy.apply(meeting::chats::PeekAsk {}, meeting::chats::PubertClean {}, BanterWave {}, meeting::chats::FlourBack {}, meeting::chats::NikaNone {});
    shy.apply(memory::cabinet::HairKeep {});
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
