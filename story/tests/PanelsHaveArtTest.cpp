// Every panel in the story has a background image: `panel({ .rect = {...} })` alone is an empty white page with speech
// bubbles (the canon review found one in chapter 7, «Вот. Узнаю.» on a white sheet).
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <regex>
#include <string>

namespace fs = std::filesystem;

TEST(Story, EveryPanelHasABackground) {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "src" / "story") && root != root.root_path()) root = root.parent_path();
    const std::regex bare(R"(panel\(\{\s*\.rect\s*=\s*\{[^}]*\}\s*\}\))");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story")) {
        if (e.path().extension() != ".cpp") continue;
        std::ifstream f(e.path());
        size_t n = 0;
        for (std::string l; std::getline(f, l);) {
            ++n;
            EXPECT_FALSE(std::regex_search(l, bare)) << e.path().string() << ":" << n << ": a panel without .bg is a white page: " << l;
        }
    }
}
