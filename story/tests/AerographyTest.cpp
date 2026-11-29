// Yara, Irina and the airbrush circle (docs/characters/yara/README.md, irina/README.md): the holes the reader fell into,
// each guarded for the whole story, not for one line.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Entry.h>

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

kn::Director::Entry sandbox(const AString& name) {
    for (const auto& [n, fn] : kn::sandboxes()) {
        if (n == name) return fn;
    }
    ADD_FAILURE() << "no sandbox " << name;
    return [] { return kn::Scene<>([]() -> kn::Scene<> { co_return; }()); };
}

/// Everything the reader sees on one walk of a sandbox (bubbles and phone screens), always taking option `pick` (or the last).
AString textOf(const AString& name, size_t pick = 0) {
    kn::Director d;
    AString all;
    auto collect = [&] {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) all += b.text + "\n";
            if (p.screen) {
                for (const auto& n : p.screen->notifications) all += n.text + "\n";
                for (const auto& l : p.screen->lines) all += l + "\n";
            }
        }
    };
    auto r = d.start(sandbox(name));
    for (int guard = 0; guard < 5000; ++guard) {
        collect();
        if (r.wait == kn::Wait::CLICK) {
            r = d.advance();
        } else if (r.wait == kn::Wait::CHOICE) {
            r = d.choose(std::min(pick, d.options().size() - 1));
        } else {
            return all;
        }
    }
    ADD_FAILURE() << name << ": the walk never ended";
    return all;
}

}   // namespace

/// Nika's story «с моста» exists only after Moscow: the clash without the trip shows another story (7.9).
TEST(Aerography, ClashStoryNeedsMoscow) {
    EXPECT_TRUE(textOf("c7_clash").contains("мост"));
    EXPECT_FALSE(textOf("c7_clash_home").contains("мост")) << "he never went to Moscow, there is no bridge";
}

/// Yara doesn't play and doesn't watch anime (docs/CAST.md): no line of hers says she played.
TEST(Aerography, YaraDoesNotPlay) {
    const std::regex line(R"re(yara\s*\(\s*"([^"]*)")re");
    const std::regex played("игра(ла|ю|ем)");
    for (const auto& e : fs::recursive_directory_iterator(root() / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        std::ifstream f(e.path());
        std::string s;
        for (int n = 1; std::getline(f, s); ++n) {
            for (std::sregex_iterator m(s.begin(), s.end(), line), end; m != end; ++m) {
                const std::string text = (*m)[1];
                EXPECT_FALSE(std::regex_search(text, played)) << e.path().string() << ":" << n << ": «" << text << "»";
            }
        }
    }
}

/// 🪂 Яра goes to «четыре пары» even after «не смогу» in 7.1, so the text has to say why; and she arrives one way only.
TEST(Aerography, YaraEpilogueKnowsHisPartyAnswer) {
    const auto skip = textOf("ep_jump_yara_skip");
    EXPECT_TRUE(skip.contains("не смогу")) << "he told Barsuk «не смогу»: the epilogue must say why he goes";
    for (const auto& t : { skip, textOf("ep_jump_yara") }) {
        EXPECT_TRUE(t.contains("из мастерской"));
        EXPECT_FALSE(t.contains("уже там")) << "«приедет из мастерской» and «уже там» at once";
    }
}

/// IRL Irina never met Kuni (the circle with Kuni is her world): she knows her only from his phone.
TEST(Aerography, IrlIrinaKnowsKuniFromThePhone) {
    for (const char* name : { "c7_irina", "c7_irina_stay" }) {
        const auto t = textOf(name);
        EXPECT_FALSE(t.contains("Но помнит")) << name;
        EXPECT_FALSE(t.contains("Кружок был в её мире")) << name;
    }
}

/// «последний штрих — твой»: the glance leaves a wave that cannot be undone, the steady hand gets «дома ждут».
TEST(Aerography, NoCtrlZOnMetal) {
    const auto look = textOf("ch5_yara_shop", 0);
    EXPECT_TRUE(look.contains("сделать, чтобы не было, — нет"));
    EXPECT_TRUE(look.contains("откатил"));
    const auto steady = textOf("ch5_yara_shop", 1);
    EXPECT_TRUE(steady.contains("…дома ждут"));
    EXPECT_FALSE(steady.contains("откатил"));
}

/// Irina's five minutes in ch5 are a reason to quit in ch7, like the answer in ch4; «поехали, поздно» is not.
TEST(Aerography, FiveMinutesAreAReasonToQuit) {
    Ledger L;
    L.bonds.papikOpenToWorld = Thresholds::irinaQuitWorld;
    EXPECT_FALSE(irinaQuits(L));
    for (auto m : { Moment::PAPIK_SAT_FIVE_MINUTES_WITH_IRINA, Moment::PAPIK_ASKED_IRINA_TO_SAY_IT_TO_HERSELF, Moment::PAPIK_TOLD_IRINA_HE_DOESNT_KNOW_EITHER }) {
        auto M = L;
        M.moments.add(m);
        EXPECT_TRUE(irinaQuits(M));
        --M.bonds.papikOpenToWorld;
        EXPECT_FALSE(irinaQuits(M)) << "he has to open up himself too";
    }
    auto go = L;
    go.apply(ch5::FiveGo {});
    EXPECT_FALSE(irinaQuits(go));
}
