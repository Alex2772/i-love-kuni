// Whose fields a pick may move (docs/MECHANICS.md §3 «Чьи это поля»). His chapters are Papik's POV, the interludes are
// Kuni's. Nobody may win the romance from the wrong side: a pick of Kuni never moves papikBondToKuni or
// daughter, a pick of Papik never moves self. Reads the sources as text, so every event is covered, walked or not.
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <algorithm>
#include <array>
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <regex>
#include <set>
#include <string>
#include <vector>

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

std::vector<std::string> linesOf(const fs::path& p) {
    std::ifstream f(p);
    std::vector<std::string> r;
    for (std::string l; std::getline(f, l);) r.push_back(l);
    return r;
}

/// The interludes are her chapters (docs/MECHANICS.md §1). A namespace of events/ChN.h is `act::chapter`, the folder of
/// its events without the numbers (story/src/story/README.md «Неймспейс = папка»).
bool isKuniNamespace(const std::string& ns) {
    static constexpr std::array KUNIS_CHAPTERS = { "interlude1", "interlude2", "interlude3", "race", "cabinet" };
    const auto chapter = ns.substr(ns.rfind("::") + 2);
    return std::ranges::find(KUNIS_CHAPTERS, chapter) != KUNIS_CHAPTERS.end();
}

/// Kuni's events the author let move Papik's field on purpose (2026-11-25): the tea she makes for him in II.5 is a
/// deed, not an answer, and he answers it «спасибо, Кунь <3» or a dry «спасибо.». Nothing else, ever.
const std::set<std::string> KUNI_DEEDS_FOR_PAPIK = { "meeting::interlude2::TeaRight", "meeting::interlude2::TeaWrong" };

/// Papik's picks the owner let move her self on purpose (2026-12-08, «xxx»): each time he picks another girl over her she
/// looks for the fault in herself, «любой человек на её месте снизит уверенность в себе, причём довольно сильно». It is the
/// price of the 3x (her own look at «Утро»), and every one of them is shown by a page of hers (KUNI_SELF_PRICE, above the chapters of `beforeparty` in
/// events/Ch7.h). Nothing else, ever.
const std::set<std::string> PAPIK_PICKS_THAT_HURT_HER_SELF = { "beforeparty::homebody::GymYes", "finale_act::friday::FridayYara", "beforeparty::not_two_days::OneWayTicket" };

}   // namespace

/// Typed events: `static constexpr Delta delta { ... }` inside a chapter of the interludes (`meeting::interlude2`) is
/// Kuni's, inside any other `act::chapter` Papik's.
TEST(Pov, EventDeltasMoveOnlyTheFieldsOfTheirOwnPov) {
    const auto root = repoRoot();
    const std::regex nsRe(R"(^namespace ((?:\w+::)*\w+) \{)");
    const std::regex structRe(R"(^struct (\w+))");
    for (const auto& e : fs::directory_iterator(root / "story" / "src" / "story" / "events")) {
        if (e.path().extension() != ".h") continue;
        std::string ns, cur;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            std::smatch m;
            if (std::regex_search(lines[i], m, nsRe) && m[1].str().rfind("story", 0) != 0) ns = m[1];
            if (std::regex_search(lines[i], m, structRe)) cur = m[1];
            if (ns.empty() || lines[i].find("Delta delta") == std::string::npos) continue;
            const bool kuni = isKuniNamespace(ns);
            const bool papikField = lines[i].find(".papikBondToKuni") != std::string::npos || lines[i].find(".papikPerceivesKuniAsDaughter") != std::string::npos;
            const bool kuniField = lines[i].find(".kunisCharacterDevelopment") != std::string::npos;
            if (kuni) {
                if (KUNI_DEEDS_FOR_PAPIK.count(ns + "::" + cur)) continue;
                EXPECT_FALSE(papikField) << e.path().string() << ":" << i + 1 << ": " << ns << "::" << cur
                                         << " is Kuni's pick but moves papikBondToKuni/papikPerceivesKuniAsDaughter (Papik's fields)";
            } else {
                if (PAPIK_PICKS_THAT_HURT_HER_SELF.count(ns + "::" + cur)) continue;
                EXPECT_FALSE(kuniField) << e.path().string() << ":" << i + 1 << ": " << ns << "::" << cur
                                        << " is Papik's pick but moves kunisCharacterDevelopment (Kuni's field): he may only open options for it";
            }
        }
    }
}

/// Direct `L.add({...})` in scenes: the same rule, with the scene files of the interludes listed.
TEST(Pov, DirectLedgerChangesFollowThePovOfTheScene) {
    const auto root = repoRoot();
    // scene files whose POV is Kuni's (the interludes; docs/MECHANICS.md §1)
    const std::set<std::string> kuniScenes = { "Template.cpp", "Inv3Notes.cpp", "Choice.cpp", "Peek.cpp" };
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story")) {
        if (e.path().extension() != ".cpp") continue;
        const auto name = e.path().filename().string();
        const bool kuni = kuniScenes.count(name) || name.rfind("Inv", 0) == 0 || name.rfind("Interlude", 0) == 0;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].find("L.add(") == std::string::npos) continue;
            if (kuni) {
                EXPECT_TRUE(lines[i].find(".papikBondToKuni") == std::string::npos && lines[i].find(".papikPerceivesKuniAsDaughter") == std::string::npos)
                    << e.path().string() << ":" << i + 1 << ": a Kuni scene moves Papik's field";
            } else {
                EXPECT_TRUE(lines[i].find(".kunisCharacterDevelopment") == std::string::npos)
                    << e.path().string() << ":" << i + 1 << ": a Papik scene moves kunisCharacterDevelopment (Kuni's field)";
            }
        }
    }
}

/// The chapter card says whose chapter it is (docs/MECHANICS.md §1): every interlude (🌙) is Kuni's, nothing else is.
TEST(Pov, InterludeCardsAreKuniAndChapterCardsArePapik) {
    const auto root = repoRoot();
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].find("chapter({") == std::string::npos) continue;
            // ⚠ «На краю контекста» is a mixed chapter that starts in her night: its card is Kuni's, the pages switch with pov()
            const bool interlude = lines[i].find("🌙") != std::string::npos || lines[i].find("⚠") != std::string::npos;
            const bool kuni = lines[i].find("Pov::KUNI") != std::string::npos;
            EXPECT_EQ(interlude, kuni) << e.path().string() << ":" << i + 1
                                       << (interlude ? ": an interlude card without .pov = Pov::KUNI" : ": a chapter of Papik marked Pov::KUNI");
        }
    }
}
