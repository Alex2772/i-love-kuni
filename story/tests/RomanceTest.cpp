// The romantic ladder (EDITS «Романтическая ветка между папиком и Куней»): every step is higher than the last one and is opened by
// the player's own picks. Ledger arithmetic (no Director) and the sources read as text.
//  - Romance.NightNeedsEveryKey: she comes to his door (04_crisis/01_crisis/Night.cpp) only if she decided herself (Moment::KUNI_KEPT_PINK_HAIR), he is
//    close, no daughter in her, and he played back at least `nightFlirts` times; whoever never jabbed back does not get there;
//  - Romance.JabbingBackIsNotTheOnlyFlirt: the night is reachable (GameBalance.KuniNight measures it on whole playthroughs);
//  - Romance.BanterAnswersAreDifferentRoads: the three answers to her jab are a jab (bond), a wave (nothing), a daughter;
//  - Romance.ChapterOneHeDoesNotBlush: of the three blushes of his in chapter 1 at most one stays (she blushes, he is busy);
//  - Romance.EveryLadderStepIsInTheStory: the scenes of the ladder are in the chapters, not only in the docs.
#include <gtest/gtest.h>

#include <story/events/Ch7.h>

#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>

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
