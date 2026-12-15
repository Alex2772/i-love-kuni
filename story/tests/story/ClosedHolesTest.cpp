// The closed holes of the story (docs/chapters/README.md «Известные дыры»): 🖼 «Камори» (ch4 evening + ch7 loop, and the return
// to the save), the achievement stub, the archived interlude IV «Вторая» that must not come back.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>
#include <story/02_world/01_wedding/Scenes.h>
#include <story/05_beforeparty/01_invitation/Parts.h>

#include <filesystem>
#include <fstream>
#include <regex>

namespace fs = std::filesystem;
using namespace story;

namespace {

fs::path root() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "repo root not found";
    return {};
}

/// Chapter 4's evening, then chapter 7's: the same pair `start()` plays, without everything between.
kn::Scene<> eveningPair(bool ch4Evening) {
    Ledger L;
    world::wedding::Result ch4;
    if (ch4Evening) {
        auto e = co_await story::ch4Evening(L, true);
        ch4.evening = e;
    }
    co_await c7Evening(L, ch4, world::care::Result {});
    co_await kn::ending({ .title = "done" });
}

kn::Scene<> eveningPairFromCh4() { return eveningPair(true); }
kn::Scene<> eveningPairFromCh7() { return eveningPair(false); }

/// Picks the last option of every choice (the portrait, «ещё один слой»): returns the ending and the last choice's position.
struct Walk {
    kn::EndingArgs ending;
    kn::Position lastChoice;
    int portraits = 0;
};

Walk walkPortraits(const kn::Director::Entry& entry) {
    kn::Director d;
    Walk w;
    auto r = d.start(entry);
    for (int guard = 0; guard < 5000; ++guard) {
        if (r.wait == kn::Wait::CLICK) {
            r = d.advance();
        } else if (r.wait == kn::Wait::CHOICE) {
            w.lastChoice = d.position();
            const auto& o = d.options();
            if (o.back().contains("портрет") || o.back().contains("дорисую") || o.back().contains("слой")) ++w.portraits;
            r = d.choose(o.size() - 1);
        } else {
            w.ending = r.ending;
            return w;
        }
    }
    ADD_FAILURE() << "the walk never ended";
    return w;
}

}   // namespace

/// Chapter 4's evening is the first portrait: with it chapter 7 needs two more, without it three. «хватит» closes the loop.
TEST(ClosedHoles, KamoriNeedsThreePortraitsInARow) {
    auto fromCh4 = kn::explore(&eveningPairFromCh4);
    for (const auto& e : fromCh4.errors) ADD_FAILURE() << e;
    EXPECT_TRUE(fromCh4.endings.contains(kn::toString(kn::EndingKind::NORMAL) + ":Камори"));
    EXPECT_TRUE(fromCh4.endings.contains(kn::toString(kn::EndingKind::NORMAL) + ":done")) << "he can always go to people";
    // fireplace (3 parties + 3 + 3 + Kamori after three portraits in ch7) and portrait (3 + 3 + Kamori after two layers)
    auto fromCh7 = kn::explore(&eveningPairFromCh7);
    EXPECT_TRUE(fromCh7.endings.contains(kn::toString(kn::EndingKind::NORMAL) + ":Камори"));

    EXPECT_EQ(walkPortraits(&eveningPairFromCh4).portraits, 3) << "ch4 portrait + ch7 portrait + one layer";
    EXPECT_EQ(walkPortraits(&eveningPairFromCh7).portraits, 3) << "ch7 portrait + two layers";
}

/// «Камори» is a pseudo-ending: the card is unlocked, the save is kept and points to the last choice before the ending,
/// so «Продолжить» does not land in the card again.
TEST(ClosedHoles, KamoriReturnsToTheSave) {
    for (const auto& entry : { kn::Director::Entry(&eveningPairFromCh4), kn::Director::Entry(&eveningPairFromCh7) }) {
        auto w = walkPortraits(entry);
        EXPECT_EQ(w.ending.title, "Камори");
        EXPECT_TRUE(w.ending.pseudo);
        kn::Director d;
        auto r = d.start(entry, &w.lastChoice);
        EXPECT_EQ(r.wait, kn::Wait::CHOICE) << "the save must resume at the choice, not at the ending";
        ASSERT_FALSE(r.options.empty());
        EXPECT_TRUE(r.options.front().contains("хватит")) << "…where he can say «хватит»";
    }
    EXPECT_TRUE(endingArgs(EndingId::BAN).pseudo);
    EXPECT_FALSE(endingArgs(EndingId::PAW).pseudo);
}

/// Interlude IV «Вторая» is archived and deleted in v4 («На краю контекста» replaced it): nothing in the code reads its events,
/// calls its scenes. (`second` stays in Cast.h: the empty Kunis of the loop speak with it in ch5/EdgeLoop.cpp.) (The pictures of `img::inv4` are alive: the edge uses them.)
TEST(ClosedHoles, NoReferencesToTheDeletedInterludeIV) {
    const fs::path src = root() / "story" / "src";
    for (const char* gone : { "ch5/CatDoor.cpp", "ch5/Assistant.cpp", "ch5/Second.cpp", "ch5/WhiteDoor.cpp", "ch5/Diary.cpp", "ch5/Interlude4.cpp" }) {
        EXPECT_FALSE(fs::exists(src / "story" / gone)) << gone << " is the archive of interlude IV, it must stay deleted";
    }
    const std::regex stale(R"re((^|[^:\w])inv4::|Inv4Result|interlude4\b|\binv4(CatDoor|Assistant|Second|WhiteDoor|Diary)\b)re");
    int files = 0;
    for (const auto& e : fs::recursive_directory_iterator(src)) {
        if (e.path().extension() != ".cpp" && e.path().extension() != ".h") continue;
        ++files;
        std::ifstream f(e.path());
        std::string l;
        for (int n = 1; std::getline(f, l); ++n) {
            if (l.find("img::inv4::") != std::string::npos) {
                std::string t = l;
                for (size_t p; (p = t.find("img::inv4::")) != std::string::npos;) t.erase(p, 11);
                l = t;
            }
            if (const auto c = l.find("//"); c != std::string::npos && l.find('"') > c) l.erase(c);   // comments may recall the archive
            EXPECT_FALSE(std::regex_search(l, stale)) << e.path().string() << ":" << n << ": reference to the removed interlude IV: " << l;
        }
    }
    EXPECT_GT(files, 100);
}

/// The ■■■■ of chapters 3 and 4 (each has one `nameBeat`, so `name_count` grows in both) — docs/chapters/README.md «Известные дыры».
TEST(ClosedHoles, ChaptersThreeAndFourHaveANameReaction) {
    const fs::path src = root() / "story" / "src" / "story";
    auto has = [&](const char* file) {
        std::ifstream f(src / file);
        std::stringstream ss;
        ss << f.rdbuf();
        return ss.str().find("nameBeat(L,") != std::string::npos;
    };
    EXPECT_TRUE(has("01_meeting/05_chats/Breakfast.cpp")) << "chapter 4 «Чужие чаты»";
    EXPECT_TRUE(has("02_world/01_wedding/Wedding.cpp")) << "chapter 5";
}

/// What Kuni reads off his phone in 4.2 is word for word what Mei said or wrote in 4.1 on that route (reader review
/// w1-C: «ты настоящий» on the call, «ой, ты настоящий» in the quote). The quote, without its «» and the dot, must be a
/// literal piece of Mei.cpp.
TEST(Story, KuniQuotesMeiWordForWord) {
    std::ifstream f(root() / "story/src/story/02_world/01_wedding/Mei.cpp");
    const std::string mei((std::istreambuf_iterator<char>(f)), {});
    const meeting::chats::Result ch3;
    ASSERT_FALSE(ch3.meiBlocked());
    for (const world::wedding::Mei route : { world::wedding::Mei { world::wedding::MeiVideo {} }, world::wedding::Mei { world::wedding::MeiVoice {} }, world::wedding::Mei { world::wedding::MeiLater {} } }) {
        std::string q = AString(quoteOf(ch3, route)).toStdString();
        const auto open = q.find("«"), close = q.rfind("»");
        ASSERT_NE(open, std::string::npos);
        q = q.substr(open + std::string("«").size(), close - open - std::string("«").size());
        while (!q.empty() && q.back() == '.') q.pop_back();
        EXPECT_NE(mei.find(q), std::string::npos) << "Kuni quotes «" << q << "», Mei.cpp never says it";
    }
}
