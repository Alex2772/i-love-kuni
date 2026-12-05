// The canon ending 🐾 must be explainable from inside the game (docs/chapters/09-epilogues.md, «Каноничная концовка»): the 🍼 after
// «я тебя вижу» says what was missing, and «я тебя вижу» is crossed out (not hidden) when daughter blocks it.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Entry.h>
#include <story/05_beforeparty/01_invitation/Scenes.h>

#include <set>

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
