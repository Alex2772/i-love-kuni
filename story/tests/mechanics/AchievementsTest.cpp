#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <array>
#include <set>

#include "story/Achievements.h"

#include <regex>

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

std::string read(const fs::path& p) {
    std::ifstream in(p);
    return { std::istreambuf_iterator<char>(in), {} };
}

/// Every `achievements::X` the story gives: `achievement(achievements::X)`, a gesture's `Overdo`/`firstTry`, and the
/// game window's `machine()` in the catalogue itself. debug/ gives them all by full name, it does not count.
std::set<std::string> awarded() {
    std::set<std::string> names;
    const std::regex use(R"((?:^|[^:\w])achievements::([A-Z0-9_]+))");
    auto scan = [&](const std::string& src) {
        for (std::sregex_iterator it(src.begin(), src.end(), use), end; it != end; ++it) names.insert((*it)[1]);
    };
    for (const auto& e : fs::recursive_directory_iterator(storySources())) {
        if (!e.is_regular_file() || e.path().extension() != ".cpp") continue;
        if (e.path().parent_path().filename() == "debug") continue;
        scan(read(e.path()));
    }
    const auto header = read(storySources() / "Achievements.h");
    const auto from = header.find("machine() {");
    scan(header.substr(from, header.find("}\n", from) - from));
    names.erase("ALL");
    return names;
}

/// Every achievement declared in the catalogue (`inline const kn::Achievement X {`).
std::set<std::string> declared() {
    std::set<std::string> names;
    const auto src = read(storySources() / "Achievements.h");
    const std::regex decl(R"(inline const kn::Achievement ([A-Z0-9_]+) \{)");
    for (std::sregex_iterator it(src.begin(), src.end(), decl), end; it != end; ++it) names.insert((*it)[1]);
    return names;
}

}   // namespace

/// Each achievement of the catalogue (story/src/story/Achievements.h) is awarded somewhere, and nothing else is.
TEST(Achievements, EveryOneIsAwarded) {
    EXPECT_EQ(awarded(), declared());
    EXPECT_EQ(declared().size(), std::size(story::achievements::ALL)) << "a declared achievement is missing from ALL";
}

/// The ids are what the machine stores: two achievements under one id would be got together.
TEST(Achievements, IdsAreUnique) {
    const auto& all = story::achievements::ALL;
    std::set<std::string_view> ids;
    for (const auto& a : all) ids.insert(a.id);
    EXPECT_EQ(ids.size(), std::size(all));
    for (const auto& a : all) {
        EXPECT_FALSE(a.title.empty());
        EXPECT_FALSE(a.description.empty());
        EXPECT_FALSE(a.hint.empty()) << a.id << ": the locked plate points the way";
    }
}
