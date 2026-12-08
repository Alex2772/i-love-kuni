#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <regex>
#include <string>

namespace fs = std::filesystem;

namespace {

fs::path storySources() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs") && fs::is_directory(p / "story" / "src")) return p / "story" / "src" / "story";
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "repo root not found";
    return {};
}

/// Sandboxes (`KN_SANDBOX`), the helpers that build a sandbox's own ledger (it takes `Ledger` by value) and debug/ may preset
/// moments by hand: they stand in for a past the sandbox skipped.
bool isSandboxPreset(const std::string& enclosingDeclaration) {
    static const std::regex preset(R"(^KN_SANDBOX|\(Ledger L[,)]|Ledger \w*SandboxLedger\()");
    return std::regex_search(enclosingDeclaration, preset);
}

}   // namespace

/// A Moment is declared on its event (`static constexpr Moment moment = …;`, events/Ch*.h) and raised with `L.apply(Event {})` at the
/// line where the fact happens, never by `L.moments.add(…)` in a scene (docs: events/Ledger.h). Only sandbox presets may add by hand.
TEST(Moments, AreRaisedByEventsNotByHand) {
    std::string violations;
    for (const auto& e : fs::recursive_directory_iterator(storySources())) {
        if (!e.is_regular_file() || e.path().extension() != ".cpp") continue;
        const auto relative = fs::relative(e.path(), storySources());
        if (*relative.begin() == "debug" || *relative.begin() == "events") continue;   // events/: the ledger's own business
        std::ifstream in(e.path());
        std::string line, enclosing;
        for (int n = 1; std::getline(in, line); ++n) {
            if (!line.empty() && line[0] != ' ' && line[0] != '}' && line[0] != '/' && line[0] != '#') enclosing = line;
            if (line.find("moments.add(") == std::string::npos) continue;
            const auto comment = line.find("//");
            if (comment != std::string::npos && comment < line.find("moments.add(")) continue;
            if (isSandboxPreset(enclosing)) continue;
            violations += relative.string() + ":" + std::to_string(n) + "\n";
        }
    }
    EXPECT_TRUE(violations.empty()) << "declare the Moment on an event and `L.apply` it instead of `L.moments.add`:\n" << violations;
}
