// Continuity between art and text that no per-click check can see (docs/art/README.md «Опыт»):
//  - `- needs: deck` in docs/art/chN.md: the picture shows something that is introduced by an earlier panel of the
//    same scene file (the cards of `group` appear only after the deck is found); using it before = «карты уже здесь»;
//  - `- has: cat`: a cat is drawn in the picture; after a narration line «Кот уходит» no later panel of that branch
//    may use such a picture (the cat left, the next panel still shows him).
//  - `- time: morning|day|evening|night|none`: the light in the picture; inside one scene file the light may change from
//    day to dark (or back) only after a line of text that says so («Вечером», «к ночи», «рассвело»): the text sets the
//    time of day, the art follows it, never the other way round. Only the text the reader sees counts: words in string
//    literals, phone clocks and the scene helpers called in between, not in `//`/`/* */` comments; each top-level
//    function starts afresh (file order is not story order). A frame out of the scene's time is wrapped in
//    `montage(img::…)` (the «Помнишь?» memories, a sepia flashback, the epilogue fates) or `farSide(img::…)` (the far
//    end of a call in another time zone) and skipped: its light is its own. Debt: story/tests/debt/light_change_debt.txt.
//    Every picture the story uses carries the tag (`none` = no light cue, e.g. the white room), so these checks can't
//    skip it silently: EveryUsedPictureSaysItsTimeOfDay, debt in story/tests/debt/untimed_art_debt.txt.
//  - `- world: house|irl`: Kuni's house or the real world; one page never mixes them (a mansion phone shot on a page of
//    Barsuk's party = «где он вообще?»). A page break is the only way between the worlds, or `- world: both`: a world
//    tear (`gen: split`, his room and the mansion in one frame, WeekClose.cpp «СОЗДАТЕЛЬ!») is the bridge itself.
//  - `<id>_pink`: Kuni's pink hair ends after the inv5 cabinet (Moment::KUNI_KEPT_PINK_HAIR). Every picture of her in the chapters
//    after the cabinet (docs/art/05_beforeparty/05_one_shirt.md) has the twin unless `- hair: hidden`. The code names only the plain picture: the
//    engine shows the twin from the cabinet's event on (story/events/KuniLook.cpp, kn::wear), so «в зеркале розовые, через
//    страницу опять голубые» can't come back.
//  - `<id>_conf`: her own look from «Утро» 8.1 on (Moment::KUNI_SHOWED_HER_OWN_LOOK, only on the road to 🐾). Every picture of her
//    in the scenes after the reveal has the twin unless `- outfit: hidden`; shown the same way (`<id>_conf_pink` with both).
//  - `- screen:` of a picture that `screen()` draws on is big enough to read the text (area >= 1.2% of the picture).
//  - a caption that names a thing in the frame («кот на подоконнике», «с пледом», «полотенце на голове», «Куня стоит
//    посреди») stands on a picture that has it (`- has:` or the `- kuni:` anchor): reader wave 1 D found five frames
//    where only the text had the cat, the plaid, the towel or Kuni herself; «пустая половина кровати» needs the double
//    bed drawn (full-w8-G p52).
// All read docs/art and story/src as text, so they cover every branch, including those no test walks.
// The checks are split by theme: ArtContinuityPropsTest.cpp (props, the cat, the bell, captions), ArtContinuityLightTest.cpp
// (light and time of day), ArtContinuityWorldTest.cpp (worlds, twins, screens, epilogues); this header has their helpers.
#pragma once

#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "infra/ArtDocs.h"

namespace art_continuity {

namespace fs = std::filesystem;

inline fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs" / "art") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "docs/art and story/src not found above " << fs::current_path();
    return {};
}

/// A scene file of the finale or the endings by its name (06_finale/01_friday/Party.cpp); empty if none.
inline fs::path sceneFile(const fs::path& root, const std::string& name) {
    for (const char* act : { "05_beforeparty", "06_finale", "99_endings" }) {
        for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story" / act)) {
            if (e.path().filename() == name) return e.path();
        }
    }
    return {};
}

inline std::vector<std::string> linesOf(const fs::path& p) {
    std::ifstream f(p);
    std::vector<std::string> r;
    for (std::string l; std::getline(f, l);) r.push_back(l);
    return r;
}

struct Art {
    std::string time;   // morning|day|evening|night, empty = not drawn with a time of day (`none` or no tag)
    std::string timeTag;   // the `- time:` word as written, empty = untagged (EveryUsedPictureSaysItsTimeOfDay)
    std::string world;  // house|irl|both, empty = not tagged
    bool hairHidden = false;   // `- hair: hidden`
    bool hairPink = false;     // `- hair: pink`: a `_pink` twin that is the original, drawn with the pink ends at once (its base is the recolour)
    bool outfitHidden = false; // `- outfit: hidden`
    bool kuni = false;         // has a `- kuni:` anchor (she is in the picture)
    bool noBell = false;       // `- bell: none`: she is drawn without the choker and its bell
    std::set<std::string> has;
    std::set<std::string> needs;
    double screenW = 0, screenH = 0;   // `- screen: x y w h`, 0 = no screen
    bool dreamPapik = false;   // its refs/prompt draw the dream Papik (papik-dream*, {PAPIK})
    bool irlPapik = false;     // its refs bring the IRL Papik (papik-irl*, papik.png)
    bool tripPapik = false;    // its refs bring the trip look (papik-trip.png): IRL with the dream black shirt, by the author
    std::string editOf;        // `- gen: edit <doc>/<id>` → "doc::id"
    std::string where;         // docs/art/<doc>.md:<line> of its `###` header
    std::string gen;           // sdxl|ref|edit|closeup|split|text
    std::string source;        // the picture an edit, a closeup or a split cuts from, "doc::id"
    std::vector<std::string> refs;   // `- refs:`: pictures as "doc::id", files as written
    std::string prompt;        // `- prompt:` with the `- define` macros of its doc expanded, as the picture was drawn
    std::string notes;         // the free lines under the header, joined by spaces
};

/// `- define NAME: value` of a doc over the shared ones (docs/art/README.md «Макросы для всех доков»), as tools/art reads them.
inline std::map<std::string, std::string> definesOf(const fs::path& root, const fs::path& md) {
    static const std::regex def(R"(^- define (\w+):\s*(.+)$)");
    std::map<std::string, std::string> r;
    bool shared = false;
    for (const auto& l : linesOf(root / "docs" / "art" / "README.md")) {
        if (l.rfind("## ", 0) == 0) shared = l.find("Макросы для всех доков") != std::string::npos;
        if (std::smatch m; shared && std::regex_match(l, m, def)) r[m[1].str()] = m[2].str();
    }
    for (const auto& l : linesOf(md)) {
        if (std::smatch m; std::regex_match(l, m, def)) r[m[1].str()] = m[2].str();
    }
    return r;
}

/// `{NAME}` of the defines replaced by its value; an unknown one stays as written.
inline std::string expandMacros(std::string text, const std::map<std::string, std::string>& defines) {
    for (auto at = text.find('{'); at != std::string::npos; at = text.find('{', at + 1)) {
        const auto end = text.find('}', at);
        if (end == std::string::npos) break;
        const auto it = defines.find(text.substr(at + 1, end - at - 1));
        if (it != defines.end()) text.replace(at, end - at + 1, it->second);
    }
    return text;
}

/// "dare::group" -> facts, from `### group` + `- has:` / `- needs:` in docs/art/01_meeting/04_dare.md.
inline std::map<std::string, Art> readArt(const fs::path& root) {
    std::map<std::string, Art> r;
    for (const auto& md : artdocs::docs(root)) {
        const auto folder = artdocs::folderOf(root, md);
        const auto act = artdocs::slugOf(folder);
        const auto defines = definesOf(root, md);
        const auto doc = fs::relative(md, root).generic_string();
        // a short name in `- gen:` / `- refs:` is of the same doc (tools/art/generate.py `qualify`)
        auto qualified = [&](std::string id) {
            const bool file = id.ends_with(".png") || id.ends_with(".webp") || id.ends_with(".jpg") || id.ends_with(".jpeg");
            if (id.find('/') == std::string::npos && !file) id = folder + "/" + id;
            return file ? id : artdocs::codeName(id);
        };
        Art* cur = nullptr;
        const auto lines = linesOf(md);
        for (size_t n = 0; n < lines.size(); ++n) {
            const auto& l = lines[n];
            if (l.rfind("### ", 0) == 0) {
                cur = &r[act + "::" + l.substr(4)];
                cur->where = doc + ":" + std::to_string(n + 1);
                continue;
            }
            if (cur && l.rfind("- gen:", 0) == 0) {
                std::istringstream ss(l.substr(l.find(':') + 1));
                std::string kind, first;
                ss >> kind >> first;
                cur->gen = kind;
                // the picture an edit, a closeup or a split cuts from
                if (!first.empty() && (kind == "edit" || kind == "closeup" || kind == "split")) cur->source = qualified(first);
            }
            if (cur && l.rfind("- refs:", 0) == 0) {
                std::istringstream ss(l.substr(l.find(':') + 1));
                for (std::string ref; ss >> ref;) cur->refs.push_back(qualified(ref));
            }
            if (cur && l.rfind("- prompt:", 0) == 0) cur->prompt = expandMacros(l.substr(l.find(':') + 1), defines);
            if (cur && l.rfind("- ", 0) != 0 && l.rfind("#", 0) != 0 && !l.empty()) cur->notes += " " + l;
            if (cur && (l.find("papik-dream") != std::string::npos || l.find("{PAPIK}") != std::string::npos)) cur->dreamPapik = true;
            // the dream outfit copied by words: «same black shirt, sleeves rolled up» drew the dream Papik at the IRL party (wave p)
            if (cur && l.rfind("- refs:", 0) == 0 && l.find("papik-trip") != std::string::npos) cur->irlPapik = cur->tripPapik = true;
            if (cur && !cur->tripPapik && l.rfind("- prompt:", 0) == 0 && l.find("black shirt") != std::string::npos && l.find("NOT a black shirt") == std::string::npos
                && l.find("NO black shirt") == std::string::npos && l.find("remove") == std::string::npos && l.find("no people") == std::string::npos)
                cur->dreamPapik = true;
            if (cur && l.rfind("- refs:", 0) == 0 && (l.find("papik-irl") != std::string::npos || l.find("owner/papik.png") != std::string::npos)) cur->irlPapik = true;
            if (cur && l.rfind("- gen: edit ", 0) == 0) {
                std::istringstream ss(l.substr(12));
                std::string src;
                ss >> src;
                if (src.find('/') == std::string::npos) src = folder + "/" + src;
                cur->editOf = artdocs::codeName(src);
            }
            if (cur && l.rfind("- time:", 0) == 0) {
                std::istringstream ss(l.substr(l.find(':') + 1));
                ss >> cur->timeTag;
                cur->time = cur->timeTag == "none" ? "" : cur->timeTag;
            } else if (cur && l.rfind("- world:", 0) == 0) {
                std::istringstream ss(l.substr(l.find(':') + 1));
                ss >> cur->world;
            } else if (cur && l.rfind("- outfit: hidden", 0) == 0) {
                cur->outfitHidden = true;
            } else if (cur && l.rfind("- hair: hidden", 0) == 0) {
                cur->hairHidden = true;
            } else if (cur && l.rfind("- hair: pink", 0) == 0) {
                cur->hairPink = true;
            } else if (cur && l.rfind("- bell: none", 0) == 0) {
                cur->noBell = true;
            } else if (cur && l.rfind("- kuni:", 0) == 0) {
                cur->kuni = true;
            } else if (cur && l.rfind("- screen:", 0) == 0) {
                std::istringstream ss(l.substr(l.find(':') + 1));
                double x, y;
                ss >> x >> y >> cur->screenW >> cur->screenH;
            } else if (cur && (l.rfind("- has:", 0) == 0 || l.rfind("- needs:", 0) == 0)) {
                const bool has = l[2] == 'h';
                std::istringstream ss(l.substr(l.find(':') + 1));
                for (std::string w; ss >> w;) (has ? cur->has : cur->needs).insert(w);
            }
        }
    }
    for (const auto& [old, now] : artdocs::aliases(root)) {
        if (const auto it = r.find(now); it != r.end()) r.emplace(old, it->second);   // Delta.cpp's `img::ch6::…`
    }
    return r;
}

inline size_t indentOf(const std::string& l) { return l.find_first_not_of(' '); }

/// What the reader sees of each line: the contents of its string literals, joined by spaces. Comments (`//`, `/* */`
/// across lines) and code are dropped: a «// вечером у камина» note is not a caption.
inline std::vector<std::string> literalsOf(const std::vector<std::string>& lines) {
    std::vector<std::string> r;
    bool blockComment = false;
    for (const auto& l : lines) {
        std::string text;
        for (size_t k = 0; k < l.size(); ++k) {
            if (blockComment) {
                if (l.compare(k, 2, "*/") == 0) {
                    blockComment = false;
                    ++k;
                }
                continue;
            }
            if (l.compare(k, 2, "//") == 0) break;
            if (l.compare(k, 2, "/*") == 0) {
                blockComment = true;
                ++k;
                continue;
            }
            if (l[k] == '\'') {   // a char literal: '"' is not a string
                for (++k; k < l.size() && l[k] != '\''; ++k) k += l[k] == '\\';
                continue;
            }
            if (l[k] != '"') continue;
            text += ' ';
            for (++k; k < l.size() && l[k] != '"'; ++k) {
                if (l[k] == '\\') ++k;
                if (k < l.size()) text += l[k];
            }
        }
        r.push_back(std::move(text));
    }
    return r;
}

/// The `img::act::id` uses of a line that stand in the scene's time: not inside `montage(…)` / `farSide(…)`, frames of
/// their own time.
/// A top-level definition opens on this line (`Scene<> video() {`, `KN_SANDBOX(x) {`): the order of functions in a file
/// is not the order of the story (YaraShop's Saturday workshop stands below the evening homecoming it comes before).
inline bool opensDefinition(const std::string& l) {
    return !l.empty() && l[0] != ' ' && l[0] != '/' && l[0] != '#' && l[0] != '}' && l.find('(') != std::string::npos && l.ends_with("{");
}

/// The visible text of each scene helper defined in the file, by name (`catBack` → «К утру кулеры стихают.»): a call
/// to it between two pictures shows its captions there.
inline std::map<std::string, std::string> helperTexts(const std::vector<std::string>& lines, const std::vector<std::string>& text) {
    static const std::regex def(R"(^(?:static )?Scene<[^>]*> (\w+)\()");
    std::map<std::string, std::string> r;
    for (size_t i = 0; i < lines.size(); ++i) {
        std::smatch m;
        if (!std::regex_search(lines[i], m, def)) continue;
        auto& t = r[m[1]];
        for (size_t j = i; j < lines.size() && (j == i || lines[j].rfind('}', 0) != 0); ++j) t += text[j];
    }
    return r;
}

/// "one_shirt::x": a picture of the finale or an ending, i.e. after the cabinet (the old ch7 doc).
inline bool afterCabinet(const fs::path& root, const std::string& codeName) {
    const auto& f = artdocs::folders(root);
    const auto it = f.find(codeName.substr(0, codeName.find("::")));
    return it != f.end() && (it->second.starts_with("05_beforeparty") || it->second.starts_with("06_finale") || it->second.starts_with("99_endings"));
}

inline std::vector<std::smatch> presentUses(const std::string& line) {
    static const std::regex use(R"(img::(\w+)::(\w+))");
    std::vector<std::pair<size_t, size_t>> montages;   // [from, to) of each `montage(…)`
    for (const std::string wrap : { "montage(", "farSide(" }) {
        for (size_t at = line.find(wrap); at != std::string::npos; at = line.find(wrap, at + 1)) {
            size_t end = at + wrap.size();
            for (int depth = 1; end < line.size() && depth > 0; ++end) depth += line[end] == '(' ? 1 : line[end] == ')' ? -1 : 0;
            montages.emplace_back(at, end);
        }
    }
    std::vector<std::smatch> r;
    for (std::sregex_iterator it(line.begin(), line.end(), use), end; it != end; ++it) {
        const auto pos = size_t(it->position());
        if (std::ranges::none_of(montages, [&](const auto& m) { return m.first <= pos && pos < m.second; })) r.push_back(*it);
    }
    return r;
}

}   // namespace art_continuity
