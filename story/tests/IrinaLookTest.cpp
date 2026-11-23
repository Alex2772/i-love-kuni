// Irina's redesign (author 2026-11-23, docs/characters/irina/README.md): the readers did not remember her next to Kuni,
// so she got a look of her own: the LEFT temple cleanly shaved like her brother's, one long braid over the right
// shoulder, burnt-orange coveralls, no glasses, no respirator. Her description lives in one place per doc,
// `- define IRINA:` (and `IRINA_WORK:` for the workshop clothes) in the «Общее» of docs/art/ch4..ch7.md, the same text in
// every doc; a prompt that shows her says {IRINA} instead of describing her by hand, so the old ponytail and the navy
// coveralls cannot come back through a stale copy.
//
// "Shows Irina": the prompt or `- shows:` names Irina (not «Irina's workbench»), or says {IRINA}, or `refs` has her
// reference sheet; an edit/closeup shows her when its source does. `- irina_look: hidden` = she is there, but not her
// hair or clothes (her eyes in a mirror).
//
// story/tests/irina_look_debt.txt: pictures still drawn with the old look. The test reads what each picture was drawn
// from (art/spec|base/<id>.json, edits carry their source's spec inside), so the list is exact both ways: a redrawn
// picture must leave it, an old one must be on it; kDebtCeiling is a ratchet on top, lowered on every redraw.
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>

namespace {

namespace fs = std::filesystem;

/// The number of lines in irina_look_debt.txt: it only goes down.
constexpr size_t kDebtCeiling = 20;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs" / "art") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "docs/art and story/src not found above " << fs::current_path();
    return {};
}

struct Picture {
    std::string source;          // "doc/id" of the picture it is an `edit`/`closeup` of
    std::string prompt;
    bool namesIrina = false;     // its prompt, `- shows:` or `refs` point at Irina
    bool canon = false;          // its prompt has {IRINA}
    bool hidden = false;         // `- irina_look: hidden`
};

struct Art {
    std::map<std::string, Picture> pictures;
    std::map<std::string, std::string> irinaDefines;   // doc -> the text of `- define IRINA:`
};

std::string fullId(const std::string& doc, const std::string& name) {
    return name.find('/') == std::string::npos ? doc + "/" + name : name;
}

Art parseArt(const fs::path& root) {
    static const std::regex header(R"(^### `?(\w+)`?\s*$)");
    static const std::regex field(R"(^- (\w+):\s*(.*)$)");
    static const std::regex define(R"(^- define IRINA:\s*(.*)$)");
    static const std::regex derived(R"(^(?:edit|closeup)\s+([\w/]+))");
    static const std::regex irina(R"(\bIrina\b(?!'s)|\{IRINA\})");
    Art art;
    for (const auto& e : fs::directory_iterator(root / "docs" / "art")) {
        if (e.path().extension() != ".md" || e.path().filename() == "README.md") continue;
        const std::string doc = e.path().stem().string();
        std::ifstream f(e.path());
        Picture* cur = nullptr;
        for (std::string l; std::getline(f, l);) {
            std::smatch m;
            if (std::regex_match(l, m, define)) art.irinaDefines[doc] = m[1];
            if (std::regex_match(l, m, header)) {
                cur = &art.pictures[doc + "/" + m[1].str()];
                continue;
            }
            if (l.starts_with("#")) {
                cur = nullptr;
                continue;
            }
            if (!cur || !std::regex_match(l, m, field)) continue;
            const std::string key = m[1], value = m[2];
            if (key == "prompt" || key == "shows") cur->namesIrina |= std::regex_search(value, irina);
            if (key == "refs") cur->namesIrina |= value.find("docs/characters/irina/") != std::string::npos;
            if (key == "prompt") {
                cur->prompt = value;
                cur->canon = value.find("{IRINA}") != std::string::npos;
            }
            if (key == "irina_look") cur->hidden = value == "hidden";
            if (std::smatch g; key == "gen" && std::regex_search(value, g, derived)) cur->source = fullId(doc, g[1]);
        }
    }
    return art;
}

template <typename F>
bool anyInChain(const std::map<std::string, Picture>& pictures, const std::string& id, F&& pred) {
    std::set<std::string> seen;
    for (std::string cur = id; !cur.empty() && seen.insert(cur).second;) {
        const auto p = pictures.find(cur);
        if (p == pictures.end()) return false;
        if (pred(p->second)) return true;
        cur = p->second.source;
    }
    return false;
}

bool showsIrina(const std::map<std::string, Picture>& pictures, const std::string& id) {
    const auto p = pictures.find(id);
    if (p == pictures.end() || p->second.hidden) return false;
    return anyInChain(pictures, id, [](const Picture& x) { return x.namesIrina && !x.hidden; });
}

/// What the picture was drawn from (generate.py keeps it next to the image), empty when it was never drawn.
std::string drawnSpec(const fs::path& root, const std::string& id) {
    for (const char* dir : { "spec", "base" }) {
        std::ifstream f(root / "art" / dir / (id + ".json"));
        if (!f) continue;
        std::stringstream s;
        s << f.rdbuf();
        return s.str();
    }
    return {};
}

std::set<std::string> debt(const fs::path& root) {
    std::ifstream f(root / "story" / "tests" / "irina_look_debt.txt");
    std::set<std::string> r;
    for (std::string l; std::getline(f, l);) {
        if (l.empty() || l.starts_with("#")) continue;
        r.insert(l.substr(0, l.find_first_of(" \t#")));
    }
    return r;
}

/// The canon text of `- define IRINA:`, the same in every doc that has it.
std::string irinaCanon(const Art& art) {
    std::string canon;
    for (const auto& [doc, text] : art.irinaDefines) {
        if (canon.empty()) canon = text;
        EXPECT_EQ(text, canon) << "docs/art/" << doc << ".md: `- define IRINA:` differs from the other docs; "
                               << "keep one text, docs/characters/irina/README.md";
    }
    EXPECT_FALSE(canon.empty()) << "no `- define IRINA:` in docs/art";
    return canon;
}

}   // namespace

TEST(IrinaLook, EveryPromptThatShowsHerUsesTheCanon) {
    static const std::regex oldLook(R"(ponytail|respirator (?:hanging|on her|at her|over her|pulled))", std::regex::icase);
    const auto art = parseArt(repoRoot());
    irinaCanon(art);
    for (const auto& [id, p] : art.pictures) {
        if (!showsIrina(art.pictures, id)) continue;
        EXPECT_TRUE(anyInChain(art.pictures, id, [](const Picture& x) { return x.canon; }))
            << id << ": shows Irina, but neither its prompt nor the picture it is an edit of has {IRINA} "
            << "(docs/characters/irina/README.md); add it, or `- irina_look: hidden` if her hair and clothes are not seen";
        EXPECT_FALSE(std::regex_search(p.prompt, oldLook))
            << id << ": describes Irina's old look (ponytail / respirator); she has a shaved temple, a braid and no "
            << "respirator since 2026-11-23";
    }
}

TEST(IrinaLook, OldLookOnlyShrinks) {
    const fs::path root = repoRoot();
    const auto art = parseArt(root);
    const std::string canon = irinaCanon(art);
    const auto listed = debt(root);
    std::set<std::string> old;
    for (const auto& [id, p] : art.pictures) {
        if (!showsIrina(art.pictures, id)) continue;
        const std::string spec = drawnSpec(root, id);
        if (!spec.empty() && spec.find(canon) == std::string::npos) old.insert(id);
    }
    for (const auto& id : old) {
        EXPECT_TRUE(listed.contains(id)) << id << " is drawn with Irina's old look and is not in "
                                         << "story/tests/irina_look_debt.txt: regenerate it (tools/art/generate.py " << id
                                         << ")";
    }
    for (const auto& id : listed) {
        EXPECT_TRUE(old.contains(id)) << id << " in story/tests/irina_look_debt.txt is redrawn with the new look "
                                      << "(or gone): delete the line";
    }
    EXPECT_LE(listed.size(), kDebtCeiling) << "story/tests/irina_look_debt.txt grew";
    EXPECT_GE(listed.size(), kDebtCeiling) << "story/tests/irina_look_debt.txt shrank: lower kDebtCeiling to "
                                           << listed.size() << " so it cannot grow back";
    RecordProperty("irina_old_look", static_cast<int>(listed.size()));
}
