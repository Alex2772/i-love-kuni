// His bed is a full-size double bed and he is drawn to its scale (author 2026-11-14): every picture where Papik is in
// his bed in the mansion is built from the one right frame, `02_world/04_care/door_light` (a copy is
// docs/locations/mansion/bedroom_bed.webp). A picture drawn from `bedroom.webp` alone comes out with a single bed and
// him huge. Read from docs/art as text, so it covers pictures no test walks.
//
// "In his bed": the picture has a `- papik:` anchor, its prompt/shows/notes speak of the bed (bed|кроват), and its
// `edit`/`refs` chain reaches docs/locations/mansion/bedroom.webp. Such a picture must have 02_world/04_care/door_light or
// bedroom_bed.webp somewhere in the same chain. Exceptions are in story/tests/bed_scale_debt.txt (only shrinks).
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "ArtDocs.h"

namespace {

namespace fs = std::filesystem;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs" / "art") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "docs/art and story/src not found above " << fs::current_path();
    return {};
}

struct Picture {
    std::vector<std::string> sources;   // `edit` source and `refs` that name other pictures, as "doc/id"
    std::set<std::string> files;        // `refs` that are files (docs/locations/..., docs/characters/...)
    bool papik = false;                 // has a `- papik:` anchor
    bool speaksOfBed = false;           // prompt, shows or notes mention the bed
};

/// "doc/id" of a name written in docs/art/<doc>.md: a short name is of the same doc.
std::string fullId(const std::string& doc, const std::string& name) {
    return name.find('/') == std::string::npos ? doc + "/" + name : name;
}

std::map<std::string, Picture> parseArt(const fs::path& root) {
    static const std::regex header(R"(^### `?(\w+)`?\s*$)");
    static const std::regex field(R"(^- (\w+):\s*(.*)$)");
    static const std::regex bed(R"(\bbed\b|кроват)", std::regex::icase);
    std::map<std::string, Picture> art;
    for (const auto& md : artdocs::docs(root)) {
        const std::string doc = artdocs::folderOf(root, md);   // "03_memory/02_locked": the prefix of its ids
        std::ifstream f(md);
        Picture* cur = nullptr;
        for (std::string l; std::getline(f, l);) {
            std::smatch m;
            if (std::regex_match(l, m, header)) {
                cur = &art[doc + "/" + m[1].str()];
                continue;
            }
            if (l.starts_with("#")) {
                cur = nullptr;
                continue;
            }
            if (!cur) continue;
            if (!std::regex_match(l, m, field)) {
                cur->speaksOfBed |= std::regex_search(l, bed);   // the notes under the header
                continue;
            }
            const std::string key = m[1], value = m[2];
            if (key == "papik") cur->papik = true;
            if (key == "prompt" || key == "shows") cur->speaksOfBed |= std::regex_search(value, bed);
            if (key == "gen" && value.starts_with("edit ")) {
                std::istringstream words(value.substr(5));
                std::string src;
                words >> src;
                cur->sources.push_back(fullId(doc, src));
            }
            if (key == "refs") {
                std::istringstream words(value);
                for (std::string r; words >> r;) {
                    if (r.find('.') != std::string::npos) cur->files.insert(r);
                    else cur->sources.push_back(fullId(doc, r));
                }
            }
        }
    }
    return art;
}

/// Every picture and file the picture is drawn from, itself included.
std::set<std::string> chainOf(const std::map<std::string, Picture>& art, const std::string& id) {
    std::set<std::string> seen;
    std::vector<std::string> todo { id };
    while (!todo.empty()) {
        const std::string cur = std::exchange(todo.back(), {});
        todo.pop_back();
        if (!seen.insert(cur).second) continue;
        const auto p = art.find(cur);
        if (p == art.end()) continue;
        seen.insert(p->second.files.begin(), p->second.files.end());
        todo.insert(todo.end(), p->second.sources.begin(), p->second.sources.end());
    }
    return seen;
}

std::set<std::string> usedByStory(const fs::path& root) {
    static const std::regex use(R"(img::(\w+)::(\w+))");
    std::set<std::string> used;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (!e.is_regular_file()) continue;
        std::ifstream f(e.path());
        const std::string text { std::istreambuf_iterator<char>(f), {} };
        for (auto it = std::sregex_iterator(text.begin(), text.end(), use); it != std::sregex_iterator(); ++it) {
            used.insert(artdocs::idOf(root, (*it)[1], (*it)[2]));
        }
    }
    return used;
}

std::set<std::string> debt(const fs::path& root) {
    std::ifstream f(root / "story" / "tests" / "bed_scale_debt.txt");
    std::set<std::string> r;
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && !l.starts_with("#")) r.insert(l);
    }
    return r;
}

}   // namespace

TEST(BedScale, PapikInHisBedIsDrawnFromTheDoubleBedCanon) {
    const fs::path root = repoRoot();
    const auto art = parseArt(root);
    const auto listed = debt(root);
    std::set<std::string> offenders;
    for (const auto& id : usedByStory(root)) {
        const auto p = art.find(id);
        if (p == art.end() || !p->second.papik || !p->second.speaksOfBed) continue;
        const auto chain = chainOf(art, id);
        if (!chain.contains("docs/locations/mansion/bedroom.webp")) continue;
        if (chain.contains("02_world/04_care/door_light") || chain.contains("docs/locations/mansion/bedroom_bed.webp")) continue;
        offenders.insert(id);
        EXPECT_TRUE(listed.contains(id)) << id << ": Papik in his bed drawn without the double-bed canon: make it an edit "
                                         << "of 02_world/04_care/door_light or put docs/locations/mansion/bedroom_bed.webp in its refs "
                                         << "(docs/locations/mansion/README.md «Его спальня»)";
    }
    for (const auto& id : listed) {
        EXPECT_TRUE(offenders.contains(id)) << id << " is drawn from the bed canon now (or gone): delete it from "
                                            << "story/tests/bed_scale_debt.txt";
    }
}
