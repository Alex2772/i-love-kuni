// Kuni and Papik both own an iPhone 15 Pro (author 2026-11-22, docs/props/iphone/README.md): flat titanium edges, the
// Dynamic Island (not a notch), thin bezels, no home button, three lenses in a square bump on the back, no logo. Models
// draw "a smartphone" as whatever they like (an iPhone 8 with a home button, one lens, two lenses, an Android), so
// every picture that shows their phone carries `{IPHONE}` (`- define IPHONE:` in the doc header) and any regeneration
// draws the canon. Read from docs/art as text, so it covers pictures no test walks.
//
// "Shows their phone": the prompt or `- shows:` of the picture, or of a picture it is an `edit`/`closeup` of, names a
// phone (an edit or a pink twin inherits the phone of its source). Not theirs: `- phone: other` (Irina, Yara, Barsuk...);
// named but not in the frame: `- phone: none`. The rule needs no tag on the ~200 phone pictures, the prompts already say
// «phone»; only the ~20 exceptions are tagged. `{IPHONE}` in the picture's chain is enough: an edit keeps the phone.
//
// story/tests/phone_model_debt.txt: pictures drawn with a wrong phone that stay as they are (a notch instead of the
// Dynamic Island, the author's decision of 2026-11-22). The test cannot see pixels, so it keeps the list honest: every
// entry is a phone picture of docs/art, and its length is pinned by kDebtCeiling, a ratchet: lowered on every redraw.
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <set>
#include <string>

namespace {

namespace fs = std::filesystem;

/// The number of lines in phone_model_debt.txt: it only goes down.
constexpr size_t kDebtCeiling = 96;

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
    bool namesPhone = false;     // its prompt or `- shows:` names a phone
    bool canon = false;          // its prompt has {IPHONE}
    bool notTheirs = false;      // `- phone: other|none`
};

/// "doc/id" of a name written in docs/art/<doc>.md: a short name is of the same doc.
std::string fullId(const std::string& doc, const std::string& name) {
    return name.find('/') == std::string::npos ? doc + "/" + name : name;
}

std::map<std::string, Picture> parseArt(const fs::path& root) {
    static const std::regex header(R"(^### `?(\w+)`?\s*$)");
    static const std::regex field(R"(^- (\w+):\s*(.*)$)");
    static const std::regex derived(R"(^(?:edit|closeup)\s+([\w/]+))");
    // \b keeps out «headphones» and «microphone»; a «phone-number» is digits on paper, not a device (edge/garage_*: the
    // tear-off «phone-number tabs» of a notice on the garage door failed four pictures without a phone in them)
    static const std::regex phone(R"(\b(?:smart)?phones?\b(?![- ]numbers?\b)|iphone|телефон|смартфон|айфон)", std::regex::icase);
    std::map<std::string, Picture> art;
    for (const auto& e : fs::directory_iterator(root / "docs" / "art")) {
        if (e.path().extension() != ".md" || e.path().filename() == "README.md") continue;
        const std::string doc = e.path().stem().string();
        std::ifstream f(e.path());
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
            if (!cur || !std::regex_match(l, m, field)) continue;
            const std::string key = m[1], value = m[2];
            if (key == "prompt" || key == "shows") cur->namesPhone |= std::regex_search(value, phone);
            if (key == "prompt") cur->canon = value.find("{IPHONE}") != std::string::npos;
            if (key == "phone") cur->notTheirs = value == "other" || value == "none";
            if (std::smatch g; key == "gen" && std::regex_search(value, g, derived)) cur->source = fullId(doc, g[1]);
        }
    }
    return art;
}

/// The picture and the pictures it is an edit/closeup of, up to the first one drawn from scratch.
template <typename F>
bool anyInChain(const std::map<std::string, Picture>& art, const std::string& id, F&& pred) {
    std::set<std::string> seen;
    for (std::string cur = id; !cur.empty() && seen.insert(cur).second;) {
        const auto p = art.find(cur);
        if (p == art.end()) return false;
        if (pred(p->second)) return true;
        cur = p->second.source;
    }
    return false;
}

bool showsTheirPhone(const std::map<std::string, Picture>& art, const std::string& id) {
    const auto p = art.find(id);
    if (p == art.end() || p->second.notTheirs) return false;
    return anyInChain(art, id, [](const Picture& x) { return x.namesPhone && !x.notTheirs; });
}

std::set<std::string> debt(const fs::path& root) {
    std::ifstream f(root / "story" / "tests" / "phone_model_debt.txt");
    std::set<std::string> r;
    for (std::string l; std::getline(f, l);) {
        if (l.empty() || l.starts_with("#")) continue;
        r.insert(l.substr(0, l.find_first_of(" \t#")));
    }
    return r;
}

}   // namespace

TEST(PhoneModel, TheirPhoneIsTheIPhone15ProInEveryPrompt) {
    const auto art = parseArt(repoRoot());
    for (const auto& [id, p] : art) {
        if (!showsTheirPhone(art, id)) continue;
        EXPECT_TRUE(anyInChain(art, id, [](const Picture& x) { return x.canon; }))
            << id << ": shows Kuni's or Papik's phone, but neither its prompt nor the picture it is an edit of has "
            << "{IPHONE} (docs/props/iphone/README.md); add it, or `- phone: other` if the phone is someone else's, "
            << "`- phone: none` if it is not in the frame";
    }
}

TEST(PhoneModel, KnownWrongPhonesOnlyShrink) {
    const fs::path root = repoRoot();
    const auto art = parseArt(root);
    const auto listed = debt(root);
    for (const auto& id : listed) {
        EXPECT_TRUE(showsTheirPhone(art, id)) << id << " in story/tests/phone_model_debt.txt is not a picture with "
                                              << "their phone in docs/art (gone or renamed): delete the line";
    }
    EXPECT_LE(listed.size(), kDebtCeiling) << "story/tests/phone_model_debt.txt grew: a new picture with a wrong phone "
                                           << "is redrawn (`edit` with {IPHONE}), not listed";
    EXPECT_GE(listed.size(), kDebtCeiling) << "story/tests/phone_model_debt.txt shrank: lower kDebtCeiling to "
                                           << listed.size() << " so it cannot grow back";
    RecordProperty("known_wrong_phones", static_cast<int>(listed.size()));
}
