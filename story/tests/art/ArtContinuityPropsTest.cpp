// Art ↔ text continuity, the props (docs/art/README.md «Опыт», the rules in ArtContinuity.h): nothing is drawn before
// the panel that introduces it, the bell stays on after the choker, no cat after he left, a caption names what the
// picture shows, no Oracle in chapter nine.
#include <gtest/gtest.h>

#include "ArtContinuity.h"
#include "infra/ArtDocs.h"
#include "infra/Debt.h"

#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <regex>
#include <set>
#include <string>
#include <vector>

using namespace art_continuity;

TEST(ArtContinuity, PictureDoesNotShowWhatIsIntroducedLater) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        std::set<std::string> seen;   // bare image names used above
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            for (std::sregex_iterator it(lines[i].begin(), lines[i].end(), use), end; it != end; ++it) {
                const std::string name = (*it)[2];
                auto a = art.find((*it)[1].str() + "::" + name);
                if (a != art.end()) {
                    for (const auto& n : a->second.needs) {
                        EXPECT_TRUE(seen.count(n)) << e.path().string() << ":" << i + 1 << ": «" << name << "» needs «" << n
                                                    << "» to be shown earlier in this scene (docs/art `- needs:`): the reader "
                                                       "sees it before the text introduces it";
                    }
                }
                seen.insert(name);
                // a close-up that draws the thing (`- has: deck`) introduces it as well as the thing's own picture
                if (a != art.end()) seen.insert(a->second.has.begin(), a->second.has.end());
            }
        }
    }
}

/// Once the choker is on her (ch5 5.1, both ways of the choice), the rest of the scene draws the bell at her throat:
/// `kitchen_shirt` (`- bell: none`) stood under «спасибо, ■■■■~» right after he fastened it (the author, Morning.cpp:135).
/// An edit of a bell-less picture is bell-less too, unless it says `- has: bell`. Checked from the end of the branches
/// of the choice: in «Отдать в руки» she still holds it in her palm on `kitchen_shirt`.
TEST(ArtContinuity, BellStaysOnAfterTheChokerIsFastened) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const auto bellLess = [&](const std::string& id) {
        for (auto it = art.find(id); it != art.end(); it = art.find(it->second.editOf)) {
            if (it->second.has.count("bell")) return false;
            if (it->second.noBell) return true;
        }
        return false;
    };
    const std::regex fastened(R"(choose<world::care::Choker>)");
    const std::regex use(R"(img::(\w+)::(\w+))");
    size_t scenes = 0;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            if (!std::regex_search(lines[i], fastened)) continue;
            ++scenes;
            // the branches of the choice put it on (she holds it in her palm first): from where they end
            const size_t ind = indentOf(lines[i]);
            size_t from = i + 1;
            while (from < lines.size() && !(indentOf(lines[from]) == ind && lines[from].compare(ind, 1, "}") == 0 &&
                                            lines[from].compare(ind, 2, "})") != 0 && lines[from].find("else") == std::string::npos)) ++from;
            for (size_t j = from + 1; j < lines.size() && lines[j].rfind('}', 0) != 0; ++j) {   // to the end of the function
                std::smatch m;
                if (!std::regex_search(lines[j], m, use) || !bellLess(m[1].str() + "::" + m[2].str())) continue;
                ADD_FAILURE() << e.path().string() << ":" << j + 1 << ": «" << m[2] << "» draws her without the bell, but the "
                              << "choker is on since line " << i + 1 << ": use its twin with the bell (docs/art `- has: bell`)";
            }
        }
    }
    EXPECT_GT(scenes, 0u) << "the choker scene is gone: update the marker";
}

TEST(ArtContinuity, NoCatInPanelsAfterTheCatLeft) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    const std::regex left(R"(Кот (уходит|убегает|уезжает)|кот (уходит|убегает)|Кот эвакуируется)");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            if (!std::regex_search(lines[i], left)) continue;
            const size_t ind = indentOf(lines[i]);
            for (size_t j = i + 1; j < lines.size(); ++j) {
                if (indentOf(lines[j]) == std::string::npos) continue;
                if (indentOf(lines[j]) < ind) break;                                     // the branch ended
                if (indentOf(lines[j]) == ind && (lines[j].find("page();") != std::string::npos || lines[j].find("page(Transition::") != std::string::npos)) break;   // new page
                std::smatch m;
                if (!std::regex_search(lines[j], m, use)) continue;
                auto a = art.find(m[1].str() + "::" + m[2].str());
                if (a != art.end() && a->second.has.count("cat")) {
                    ADD_FAILURE() << e.path().string() << ":" << j + 1 << ": «" << m[2] << "» draws the cat, but line " << i + 1
                                  << " says he left; use a picture without him (docs/art `- has: cat`, e.g. group_nocat)";
                }
            }
        }
    }
}

TEST(ArtContinuity, CaptionNamesWhatThePictureShows) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    struct Thing {
        std::regex said;
        std::string has;   // a `- has:` tag, or "kuni" for her anchor
    };
    const std::vector<Thing> things = {
        { std::regex(R"([Кк]от на подоконнике)"), "cat" },
        { std::regex(R"(с пледом)"), "plaid" },
        { std::regex(R"([Пп]олотенце (прилетает ему )?на голов)"), "towel" },
        { std::regex(R"(с кружкой у рта)"), "mug" },
        { std::regex(R"(Куня стоит посреди)"), "kuni" },
        { std::regex(R"([Пп]устая половина кровати)"), "double_bed" },   // full-w8-G p52: a single-looking bed had no half
    };
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        std::vector<std::string> pictures;   // the images of the last line that names any
        for (size_t i = 0; i < lines.size(); ++i) {
            std::vector<std::string> here;
            for (std::sregex_iterator it(lines[i].begin(), lines[i].end(), use), end; it != end; ++it) here.push_back((*it)[1].str() + "::" + (*it)[2].str());
            if (!here.empty()) pictures = here;
            const auto quote = lines[i].find('"');
            if (quote == std::string::npos || lines[i].find("//") < quote || pictures.empty()) continue;
            for (const auto& t : things) {
                if (!std::regex_search(lines[i], t.said)) continue;
                for (const auto& id : pictures) {
                    auto a = art.find(id);
                    if (a == art.end()) continue;
                    const bool shows = t.has == "kuni" ? a->second.kuni : a->second.has.contains(t.has);
                    EXPECT_TRUE(shows) << e.path().string() << ":" << i + 1 << ": the text names «" << t.has << "», but «" << id
                                       << "» does not draw it (docs/art `- has: " << t.has << "`): draw it, or say what the frame shows";
                }
            }
        }
    }
}


// The brass Oracle is his computer as seen from the house; in the Cabinet it turns out to be a macbook, and it is not
// drawn again after that (docs/STORY.md «Оракул = его компьютер»). Chapter 9 (docs/art/05_beforeparty/05_one_shirt.md) is always after the
// Cabinet, yet the study ref kept bringing it back: under a glass dome behind Mei's dashboard and behind the tea
// (full-w6-I1 p15–16, both readers: «латунный прибор ничем не объяснён»). A picture that draws it says `- has: oracle`
// and is only a base for an edit that removes it.
TEST(ArtContinuity, NoOracleInChapterNine) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+::\w+))");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp" && e.path().extension() != ".h") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            for (std::sregex_iterator it(lines[i].begin(), lines[i].end(), use), end; it != end; ++it) {
                if (!afterCabinet(root, (*it)[1])) continue;
                const auto a = art.find((*it)[1].str());
                if (a == art.end()) continue;
                EXPECT_FALSE(a->second.has.contains("oracle"))
                    << e.path().string() << ":" << i + 1 << ": «" << (*it)[1] << "» draws the brass Oracle (`- has: oracle`), "
                    << "but chapter 9 is after the Cabinet: edit it out (openrouter) and use the edit";
            }
        }
    }
}
