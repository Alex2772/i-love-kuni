// Papik's first trip to Nika is one outfit (author 2026-12-04): his black shirt, the one Kuni told him to pack («Чёрную
// рубашку возьми — первое впечатление»), from his city's metro to the night train home. The old trip art had him in a
// tank top and a hoodie (ch7/metro, metro_before, metro_irl*), and a new panel drawn from a stale reference brings that
// back unnoticed.
//
// Every picture of story/src/story/05_finale/05_moscow_visit/MoscowVisit.cpp that shows him must be drawn in the shirt: its description in
// docs/art/ch7.md, or one it is drawn from (`gen: edit|closeup <id>` and picture ids in `refs:`), says {PAPIK_TRIP}, has
// the papik-trip reference, or asks for the black shirt in words.
#include <gtest/gtest.h>

#include <AUI/IO/APath.h>

#include <map>
#include <regex>
#include <set>
#include <sstream>

#include "kn/Paths.h"

namespace {

APath repoRoot() {
    for (auto p = APath::workingDir();; p = p.parent()) {
        if (p.file("docs/art").isDirectoryExists() && p.file("story/src").isDirectoryExists()) return p;
        if (p.parent() == p || p.empty()) break;
    }
    ADD_FAILURE() << "docs/art and story/src not found above " << APath::workingDir();
    return {};
}

struct Picture {
    std::string text;                // its prompt, refs and shows, as written
    std::vector<std::string> from;   // the pictures it is drawn from: its gen source and picture refs
};

/// The pictures of docs/art/ch7.md by id.
std::map<std::string, Picture> parseArt(const APath& root) {
    static const std::regex header(R"(^### `?(\w+)`?\s*$)");
    static const std::regex field(R"(^- (\w+):\s*(.*)$)");
    static const std::regex derived(R"(^(?:edit|closeup)\s+(\w+))");
    static const std::regex pictureRef(R"((?:^|\s)(\w+)(?=\s|$))");   // a bare id, not a path
    std::map<std::string, Picture> pictures;
    std::istringstream doc(kn::readTextFile(root.file("docs/art/ch7.md")).toStdString());
    Picture* cur = nullptr;
    for (std::string l; std::getline(doc, l);) {
        std::smatch m;
        if (std::regex_match(l, m, header)) {
            cur = &pictures[m[1]];
            continue;
        }
        if (l.starts_with("#")) {
            cur = nullptr;
            continue;
        }
        if (!cur || !std::regex_match(l, m, field)) continue;
        const std::string key = m[1], value = m[2];
        if (key == "prompt" || key == "refs" || key == "shows") cur->text += " " + value;
        if (std::smatch g; key == "gen" && std::regex_search(value, g, derived)) cur->from.push_back(g[1]);
        if (key == "refs") {
            for (std::sregex_iterator it(value.begin(), value.end(), pictureRef), end; it != end; ++it) {
                cur->from.push_back((*it)[1]);
            }
        }
    }
    return pictures;
}

/// True when the picture or any picture it is drawn from matches.
bool anyDrawnFrom(const std::map<std::string, Picture>& pictures, const std::string& id, const std::regex& what) {
    std::set<std::string> seen;
    std::vector<std::string> queue { id };
    while (!queue.empty()) {
        const auto cur = std::exchange(queue.back(), {});
        queue.pop_back();
        if (!seen.insert(cur).second) continue;
        const auto p = pictures.find(cur);
        if (p == pictures.end()) continue;
        if (std::regex_search(p->second.text, what)) return true;
        queue.insert(queue.end(), p->second.from.begin(), p->second.from.end());
    }
    return false;
}

/// The ch7 pictures the scene shows, comments left out.
std::set<std::string> scenePictures(const APath& root) {
    static const std::regex comment(R"(//[^\n]*)");
    static const std::regex image(R"(img::ch7::(\w+))");
    const auto code = std::regex_replace(kn::readTextFile(root.file("story/src/story/05_finale/05_moscow_visit/MoscowVisit.cpp")).toStdString(), comment, "");
    std::set<std::string> ids;
    for (std::sregex_iterator it(code.begin(), code.end(), image), end; it != end; ++it) ids.insert((*it)[1]);
    return ids;
}

}   // namespace

TEST(TripShirt, PapikWearsTheBlackShirtThroughTheWholeTrip) {
    static const std::regex him(R"(\{PAPIK|young man|docs/characters/owner/)");
    static const std::regex shirt(R"(\{PAPIK_TRIP\}|papik-trip|black (?:button-up |dress )?shirt)", std::regex::icase);
    const auto root = repoRoot();
    const auto pictures = parseArt(root);
    const auto ids = scenePictures(root);
    ASSERT_FALSE(ids.empty()) << "no img::ch7:: in MoscowVisit.cpp";
    for (const auto& id : ids) {
        if (!pictures.contains(id)) {
            ADD_FAILURE() << "ch7/" << id << " is shown on the trip but has no `### " << id << "` in docs/art/ch7.md";
            continue;
        }
        if (!anyDrawnFrom(pictures, id, him)) continue;
        EXPECT_TRUE(anyDrawnFrom(pictures, id, shirt))
            << "ch7/" << id << " shows Papik on the trip to Nika but is not drawn in his black shirt: say {PAPIK_TRIP} "
            << "in its prompt (docs/art/ch7.md) or draw it from a trip picture, then regenerate it by id";
    }
}
