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
//    end of a call in another time zone) and skipped: its light is its own. Debt: story/tests/light_change_debt.txt.
//    Every picture the story uses carries the tag (`none` = no light cue, e.g. the white room), so these checks can't
//    skip it silently: EveryUsedPictureSaysItsTimeOfDay, debt in story/tests/untimed_art_debt.txt.
//  - `- world: house|irl`: Kuni's house or the real world; one page never mixes them (a mansion phone shot on a page of
//    Barsuk's party = «где он вообще?»). A page break is the only way between the worlds.
//  - `<id>_pink`: Kuni's pink hair ends after the inv5 cabinet (Moment::KUNI_KEPT_PINK_HAIR). Every picture of her in the chapters
//    after the cabinet (docs/art/05_beforeparty/05_one_shirt.md) has the twin unless `- hair: hidden`. The code names only the plain picture: the
//    engine shows the twin from the cabinet's event on (story/events/KuniLook.cpp, kn::wear), so «в зеркале розовые, через
//    страницу опять голубые» can't come back.
//  - `<id>_conf`: her own look from «Утро» 8.1 on (Moment::KUNI_SHOWED_HER_OWN_LOOK, only at high self). Every picture of her
//    in the scenes after the reveal has the twin unless `- outfit: hidden`; shown the same way (`<id>_conf_pink` with both).
//  - `- screen:` of a picture that `screen()` draws on is big enough to read the text (area >= 1.2% of the picture).
//  - a caption that names a thing in the frame («кот на подоконнике», «с пледом», «полотенце на голове», «Куня стоит
//    посреди») stands on a picture that has it (`- has:` or the `- kuni:` anchor): reader wave 1 D found five frames
//    where only the text had the cat, the plaid, the towel or Kuni herself; «пустая половина кровати» needs the double
//    bed drawn (full-w8-G p52).
// All read docs/art and story/src as text, so they cover every branch, including those no test walks.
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

/// A scene file of the finale or the endings by its name (06_finale/01_friday/Party.cpp); empty if none.
fs::path sceneFile(const fs::path& root, const std::string& name) {
    for (const char* act : { "05_beforeparty", "06_finale", "99_endings" }) {
        for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story" / act)) {
            if (e.path().filename() == name) return e.path();
        }
    }
    return {};
}

std::vector<std::string> linesOf(const fs::path& p) {
    std::ifstream f(p);
    std::vector<std::string> r;
    for (std::string l; std::getline(f, l);) r.push_back(l);
    return r;
}

struct Art {
    std::string time;   // morning|day|evening|night, empty = not drawn with a time of day (`none` or no tag)
    std::string timeTag;   // the `- time:` word as written, empty = untagged (EveryUsedPictureSaysItsTimeOfDay)
    std::string world;  // house|irl, empty = not tagged
    bool hairHidden = false;   // `- hair: hidden`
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
};

/// "dare::group" -> facts, from `### group` + `- has:` / `- needs:` in docs/art/01_meeting/04_dare.md.
std::map<std::string, Art> readArt(const fs::path& root) {
    std::map<std::string, Art> r;
    for (const auto& md : artdocs::docs(root)) {
        const auto folder = artdocs::folderOf(root, md);
        const auto act = artdocs::slugOf(folder);
        Art* cur = nullptr;
        for (const auto& l : linesOf(md)) {
            if (l.rfind("### ", 0) == 0) {
                cur = &r[act + "::" + l.substr(4)];
                continue;
            }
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

size_t indentOf(const std::string& l) { return l.find_first_not_of(' '); }

/// What the reader sees of each line: the contents of its string literals, joined by spaces. Comments (`//`, `/* */`
/// across lines) and code are dropped: a «// вечером у камина» note is not a caption.
std::vector<std::string> literalsOf(const std::vector<std::string>& lines) {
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
bool opensDefinition(const std::string& l) {
    return !l.empty() && l[0] != ' ' && l[0] != '/' && l[0] != '#' && l[0] != '}' && l.find('(') != std::string::npos && l.ends_with("{");
}

/// The visible text of each scene helper defined in the file, by name (`catBack` → «К утру кулеры стихают.»): a call
/// to it between two pictures shows its captions there.
std::map<std::string, std::string> helperTexts(const std::vector<std::string>& lines, const std::vector<std::string>& text) {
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
bool afterCabinet(const fs::path& root, const std::string& codeName) {
    const auto& f = artdocs::folders(root);
    const auto it = f.find(codeName.substr(0, codeName.find("::")));
    return it != f.end() && (it->second.starts_with("05_beforeparty") || it->second.starts_with("06_finale") || it->second.starts_with("99_endings"));
}

std::vector<std::smatch> presentUses(const std::string& line) {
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

}   // namespace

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
    const std::regex fastened(R"(choose<ch5::Choker>)");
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

TEST(ArtContinuity, LightChangesOnlyAfterTextThatSaysSo) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    const std::regex marker(R"((утр|Утр|вечер|Вечер|ночь|Ночь|ночи|ночью|стемнел|смеркал|рассвел|рассвет|закат|днём|Днём|полдень|через час|Через час|\d\d:\d\d))");
    const auto dark = [](const std::string& t) { return t == "evening" || t == "night"; };
    constexpr size_t CAPTION_REACH = 8;   // lines after the panel() where its first caption may stand
    // known since comments stopped counting, `file picture previous  # why` (story/tests/light_change_debt.txt): say the
    // change in a caption (or tag/wrap the picture) and delete the line; a listed one that passes fails
    const auto storyDir = root / "story" / "src" / "story";
    std::set<std::string> debt, debtSeen;
    for (const auto& l : linesOf(root / "story" / "tests" / "light_change_debt.txt")) {
        const auto entry = l.substr(0, l.find("  #"));
        if (!entry.empty() && entry[0] != '#') debt.insert(entry);
    }
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        const auto text = literalsOf(lines);
        const auto file = fs::relative(e.path(), storyDir).generic_string();
        const auto helpers = helperTexts(lines, text);
        static const std::regex call(R"((\w+)\()");
        const auto saysIt = [&](size_t j) {
            if (std::regex_search(text[j], marker)) return true;
            const auto code = lines[j].substr(0, lines[j].find("//"));
            for (std::sregex_iterator it(code.begin(), code.end(), call), end; it != end; ++it) {
                if (auto h = helpers.find((*it)[1]); h != helpers.end() && std::regex_search(h->second, marker)) return true;
            }
            return false;
        };
        std::string prevTime, prevName;
        size_t prevLine = 0;
        for (size_t i = 0; i < lines.size(); ++i) {
            if (opensDefinition(lines[i])) prevTime.clear();
            // a branch that ends in co_return is not read before the code under it (held hug_tea_laugh → !held kitchen_door)
            if (lines[i].substr(0, lines[i].find("//")).find("co_return") != std::string::npos) {
                prevTime.clear();
                continue;
            }
            const auto uses = presentUses(lines[i]);
            if (uses.empty()) continue;
            const auto& m = uses.front();
            auto a = art.find(m[1].str() + "::" + m[2].str());
            if (a == art.end() || a->second.time.empty()) continue;
            if (!prevTime.empty() && dark(prevTime) != dark(a->second.time)) {
                bool said = false;
                for (size_t j = prevLine; j <= i && !said; ++j) {
                    said = saysIt(j);
                }
                // …or the first caption on the new picture says it («Утром. Пустая половина кровати.» on the morning
                // bed after the night balcony), or the clock of a phone drawn on it (`screen(phone("14:02", …))`): they
                // are read with the picture, not after it
                for (size_t j = i + 1; j < lines.size() && j <= i + CAPTION_REACH && !said && !std::regex_search(lines[j], use); ++j) {
                    if (lines[j].find("screen(") != std::string::npos) said = std::regex_search(text[j], marker);
                    if (lines[j].find("narrate(") == std::string::npos) continue;
                    said = std::regex_search(text[j], marker);
                    break;
                }
                const auto key = file + " " + m[2].str() + " " + prevName;
                if (!said && debt.contains(key)) {
                    debtSeen.insert(key);
                    said = true;
                }
                EXPECT_TRUE(said) << e.path().string() << ":" << i + 1 << ": «" << m[2] << "» is " << a->second.time << ", the previous picture «"
                                  << prevName << "» (line " << prevLine + 1 << ") is " << prevTime
                                  << ", and no text between them says the time of day changed (docs/art/README.md «Время суток»)";
            }
            prevTime = a->second.time;
            prevName = m[2];
            prevLine = i;
        }
    }
    for (const auto& d : debt) {
        EXPECT_TRUE(debtSeen.contains(d)) << "«" << d << "» passes now: delete it from story/tests/light_change_debt.txt";
    }
}

namespace {

/// What a line of text says about the time of day now: the word, and whether it is the dark half (evening/night).
struct SaidTime {
    std::string word;
    bool dark;
};

/// «Серый пасмурный вечер.», «Мост. Вечер.», «Следующая ночь.», «Ещё одно утро.»: a sentence of a caption that is only
/// the time of day, with adjectives before it. «Одна фраза за вечер», «весь день», «Это его день» are not: they speak
/// of a time, not set it. Words, not a regex: std::regex reads bytes, so a Cyrillic letter class can't be written.
std::optional<SaidTime> nominalTime(const std::string& caption) {
    static const std::vector<std::pair<std::string, bool>> NOUNS = {
        { "утро", false }, { "Утро", false }, { "день", false }, { "День", false }, { "полдень", false }, { "Полдень", false },
        { "вечер", true }, { "Вечер", true }, { "ночь", true }, { "Ночь", true }, { "полночь", true }, { "Полночь", true },
    };
    static const std::vector<std::string> ADJECTIVE_ENDS = { "ый", "ий", "ой", "ая", "яя", "ое", "ее" };
    static const std::set<std::string> LEADS = { "Ещё", "Еще", "одно", "один", "одна" };
    const auto modifier = [](const std::string& w) {
        return LEADS.contains(w) || std::ranges::any_of(ADJECTIVE_ENDS, [&](const std::string& end) { return w.ends_with(end); });
    };
    static const std::regex sentence(R"(([^.!?]+)[.!?])");
    for (std::sregex_iterator it(caption.begin(), caption.end(), sentence), end; it != end; ++it) {
        std::istringstream ss((*it)[1].str());
        std::vector<std::string> words;
        for (std::string w; ss >> w;) words.push_back(w);
        if (words.empty() || !std::all_of(words.begin(), words.end() - 1, modifier)) continue;
        const auto noun = std::ranges::find(NOUNS, words.back(), &std::pair<std::string, bool>::first);
        if (noun != NOUNS.end()) return SaidTime { .word = noun->first, .dark = noun->second };
    }
    return std::nullopt;
}

/// The time of day a line of the story states: a caption that opens with it («Днём он работает», «Ночью…»), a caption
/// sentence that is only it (nominalTime), or a spoken greeting («Доброе утро, мой господин», «Спокойной ночи»).
std::optional<SaidTime> timeSaid(const std::string& line) {
    static const std::regex lightStart(R"(narrate\("(Днём|Утром|Утро|Полдень)[ .,:])");
    static const std::regex darkStart(R"(narrate\("(Ночью|Ночь|Вечером|Вечер)[ .,:])");
    static const std::regex lightGreeting(R"re((?:\.text = |[a-z]\()"(Доброе утро|доброе утро))re");
    static const std::regex darkGreeting(R"re((?:\.text = |[a-z]\()"(Спокойной ночи|спокойной ночи|Добрый вечер|добрый вечер))re");
    static const std::regex caption(R"re(narrate\("((?:[^"\\]|\\.)*)")re");
    std::smatch m;
    if (std::regex_search(line, m, lightStart) || std::regex_search(line, m, lightGreeting)) return SaidTime { .word = m[1], .dark = false };
    if (std::regex_search(line, m, darkStart) || std::regex_search(line, m, darkGreeting)) return SaidTime { .word = m[1], .dark = true };
    if (std::regex_search(line, m, caption)) return nominalTime(m[1]);
    return std::nullopt;
}

}   // namespace

/// A line that states the time of day stands on a picture of that half of the day: ch2 Meow said «Днём» over the night
/// armchair by the fireplace and cut to her in the sunny kitchen (author 2026-11-14). The text may announce what comes
/// next («Вечером он едет на «четыре пары»» on the morning desk, then the party), so it fails only when neither the
/// picture it is on nor the next picture in the file has that light. What counts as stating it: timeSaid().
TEST(ArtContinuity, TimeOfDayInTextMatchesItsPicture) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    const auto isDark = [](const std::string& t) { return t == "evening" || t == "night"; };
    // known before the widened check, `file word`; fix the art or the text and delete the line (a fixed one left here fails)
    const std::set<std::string> debt = {};
    std::set<std::string> debtSeen;
    struct Use {
        size_t line;
        std::string name, time;
    };
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        std::vector<Use> uses;   // the pictures of the file with a time of day, in order
        for (size_t i = 0; i < lines.size(); ++i) {
            std::smatch m;
            if (!std::regex_search(lines[i], m, use)) continue;
            const auto a = art.find(m[1].str() + "::" + m[2].str());
            uses.push_back({ i, m[2], a == art.end() ? "" : a->second.time });
        }
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].find("//") == lines[i].find_first_not_of(' ')) continue;
            const auto said = timeSaid(lines[i]);
            if (!said) continue;
            const auto next = std::find_if(uses.begin(), uses.end(), [&](const Use& u) { return u.line > i; });
            if (next == uses.begin() || std::prev(next)->time.empty()) continue;
            const auto& on = *std::prev(next);
            const auto agrees = [&](const Use& u) { return u.time.empty() || isDark(u.time) == said->dark; };
            if (agrees(on) || (next != uses.end() && agrees(*next))) continue;
            if (const auto key = e.path().filename().string() + " " + said->word; debt.contains(key)) {
                debtSeen.insert(key);
                continue;
            }
            ADD_FAILURE() << e.path().string() << ":" << i + 1 << ": the text says «" << said->word << "», its picture «" << on.name
                          << "» is " << on.time << " and so is the next one; draw the other light (docs/art `- time:`) or change the text";
        }
    }
    for (const auto& d : debt) EXPECT_TRUE(debtSeen.contains(d)) << d << ": fixed, remove it from the debt of TimeOfDayInTextMatchesItsPicture";
}

/// The time checks above skip a picture without `- time:`, and most pictures had none: «Ночью…» over a day picture
/// slipped through every reader wave and every test (author 2026-11-14). So every picture the story uses says its light,
/// `none` when it has no light cue (the white room, a page close-up). Untagged ones are listed in
/// story/tests/untimed_art_debt.txt (`doc::id`, one per line); a new one fails, so does a listed one that got its tag.
/// Fix: look at the picture and write `- time:` in its docs/art entry, then delete its line.
TEST(ArtContinuity, EveryUsedPictureSaysItsTimeOfDay) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::set<std::string> words = { "morning", "day", "evening", "night", "none" };
    const std::regex use(R"(img::(\w+)::(\w+))");
    std::set<std::string> untimed;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp" && e.path().extension() != ".h") continue;
        if (e.path().parent_path().filename() == "images") continue;   // the declarations, not uses
        for (const auto& line : linesOf(e.path())) {
            const auto l = line.substr(0, line.find("//"));   // «img::tarot::card_*» in a comment is no use
            for (std::sregex_iterator m(l.begin(), l.end(), use), end; m != end; ++m) {
                const auto id = (*m)[1].str() + "::" + (*m)[2].str();
                const auto a = art.find(id);
                if (a == art.end() || a->second.timeTag.empty()) {
                    untimed.insert(id);
                    continue;
                }
                EXPECT_TRUE(words.contains(a->second.timeTag))
                    << "docs/art/" << (*m)[1] << ".md «" << (*m)[2] << "»: `- time: " << a->second.timeTag << "`, want morning|day|evening|night|none";
            }
        }
    }
    std::set<std::string> debt;
    for (const auto& l : linesOf(root / "story" / "tests" / "untimed_art_debt.txt"))
        if (!l.empty() && l[0] != '#') debt.insert(l);
    for (const auto& id : untimed) {
        EXPECT_TRUE(debt.contains(id)) << id << ": used by story/src but its docs/art entry has no `- time: morning|day|evening|night|none`; "
                                          "look at the picture and tag it (the time-of-day checks skip untagged pictures)";
    }
    for (const auto& id : debt) {
        EXPECT_TRUE(untimed.contains(id)) << id << ": tagged now (or no longer used), delete it from story/tests/untimed_art_debt.txt";
    }
}

TEST(ArtContinuity, OnePageStaysInOneWorld) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        std::string world, name;
        size_t at = 0;
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].find("page();") != std::string::npos || lines[i].find("page(Transition::") != std::string::npos) world.clear();
            std::smatch m;
            if (lines[i].find("panel(") == std::string::npos || !std::regex_search(lines[i], m, use)) continue;
            auto a = art.find(m[1].str() + "::" + m[2].str());
            if (a == art.end() || a->second.world.empty()) continue;
            if (!world.empty() && world != a->second.world) {
                ADD_FAILURE() << e.path().string() << ":" << i + 1 << ": «" << m[2] << "» is drawn in the " << a->second.world
                              << " world, but «" << name << "» (line " << at + 1 << ") on the same page is " << world
                              << "; start a new page() or use the picture of the right world (docs/art `- world:`)";
            }
            world = a->second.world;
            name = m[2];
            at = i;
        }
    }
}

/// The party «четыре пары» happens once, in the real world (author 2026-11-13): every picture of its scenes is `world: irl`,
/// so Papik there is the IRL one (open black hoodie, white tank top, no glasses; IrlPicturesDrawTheIrlPapik checks the art).
TEST(ArtContinuity, FourCouplesPartyIsIrl) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    for (const char* file : { "Party.cpp", "Balcony.cpp", "PartyYara.cpp", "YaraNight.cpp", "EpilogueJumpYara.cpp" }) {
        const auto path = sceneFile(root, file);
        const auto lines = linesOf(path);
        ASSERT_FALSE(lines.empty()) << path;
        for (size_t i = 0; i < lines.size(); ++i) {   // the film at home (Film.cpp) is not the party
            for (std::sregex_iterator m(lines[i].begin(), lines[i].end(), use), end; m != end; ++m) {
                std::string id = (*m)[2].str();
                if (id.ends_with("_pink")) id.resize(id.size() - 5);   // the twin is the same frame
                const auto a = art.find((*m)[1].str() + "::" + id);
                ASSERT_NE(a, art.end()) << path.string() << ":" << i + 1 << ": " << m->str() << " has no spec in docs/art";
                EXPECT_EQ(a->second.world, "irl") << path.string() << ":" << i + 1 << ": «" << (*m)[2] << "» at the «четыре пары» party must be an IRL picture";
            }
        }
    }
}

/// Papik has two canons (docs/characters/owner/README.md «Не смешивать»): a picture of the real world shows the IRL one.
/// The party, the metro and Moscow drew the dream face, and readers took the IRL call for another man (n_jump_nika, n_baby).
TEST(ArtContinuity, IrlPicturesDrawTheIrlPapik) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    std::set<std::string> used;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        for (const auto& l : linesOf(e.path()))
            for (std::sregex_iterator m(l.begin(), l.end(), use), end; m != end; ++m) used.insert((*m)[1].str() + "::" + (*m)[2].str());
    }
    for (const auto& id : used) {
        auto a = art.find(id);
        if (a == art.end() || a->second.world != "irl") continue;
        // the dream face comes from its own spec, or from the edit source unless the edit brings the IRL reference
        bool dream = a->second.dreamPapik;
        for (auto s = a; !dream && !s->second.irlPapik && !s->second.editOf.empty();) {
            s = art.find(s->second.editOf);
            if (s == art.end()) break;
            dream = s->second.dreamPapik && !s->second.irlPapik;
        }
        EXPECT_FALSE(dream) << id << ": `- world: irl`, but drawn with the dream Papik (papik-dream*/{PAPIK}); use papik-irl-out.png / {PAPIK_IRL}";
    }
}

TEST(ArtContinuity, ScreenWithTextIsBigEnoughToRead) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        std::string bg;
        for (const auto& l : linesOf(e.path())) {
            std::smatch m;
            if (l.find("panel(") != std::string::npos && std::regex_search(l, m, use)) bg = m[1].str() + "::" + m[2].str();
            if (l.find("screen(") == std::string::npos || bg.empty()) continue;
            auto a = art.find(bg);
            if (a == art.end() || a->second.screenW == 0) continue;   // missing markup: VisibleTest reports it
            EXPECT_TRUE(a->second.screenW * a->second.screenH >= 0.012)
                << e.path().string() << ": screen() on «" << bg << "» whose `- screen:` is " << a->second.screenW << "x" << a->second.screenH
                << " of the picture: the text is unreadable, draw a close-up (docs/art/README.md «Экраны»)";
        }
    }
}

// docs/characters/kuni/README.md «Одежда по сценам»: in chapter 6 (v4: Kuni after the restart, polished) she wears the
// uniform all day, never his shirt (one more clue for `suspicion`); a picture of chapter 6 with the shirt on her would
// give the «convenient Kuni» away for free. The one exception is 💀 DELta's night in her own room at the mirror
// (`delta_room`, `delta_unbutton` … `delta_hide`): alone, for herself, «рубашка = она для себя» (author 2026-11-14).
TEST(ArtContinuity, Ch6KuniNeverWearsTheShirt) {
    const auto root = repoRoot();
    const std::regex shirtOnHer(R"(KSHIRT|kuni-shirt|oversized (black )?(men's )?(black )?(button-up )?shirt)", std::regex::icase);
    const std::regex deltaNight(R"(^### delta_(room|mirror|unbutton|shirt_off|glance|reflection|look|hide)\w*$)");
    int docs = 0;
    for (const auto& md : artdocs::docs(root)) {
        if (!artdocs::folderOf(root, md).starts_with("04_crisis/")) continue;
        ++docs;
        const auto lines = linesOf(md);
        bool alone = true;   // the head of the doc: notes taken over from other docs (inv3: the shirt night)
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].starts_with("### ")) alone = std::regex_search(lines[i], deltaNight);
            if (alone) continue;
            EXPECT_FALSE(std::regex_search(lines[i], shirtOnHer))
                << md.string() << ":" << i + 1 << ": in chapter 6 she never wears the shirt, only the uniform (docs/characters/kuni/README.md «Одежда по сценам»)";
        }
    }
    EXPECT_EQ(docs, 3) << "docs/art/04_crisis/*.md";
}

TEST(ArtContinuity, PinkHairTwinsExistAfterTheCabinet) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    for (const auto& [id, a] : art) {
        // drawn for the chapters before the finale and shown again by it: «Помнишь?» memories, the 💀 morning's ch6 frames
        static const std::set<std::string> earlier = { "morning::laugh_together", "skull::curtsy", "skull::still_ear", "skull::towel_freeze" };
        if (earlier.contains(id)) continue;
        if (!afterCabinet(root, id) || !a.kuni || a.hairHidden || id.ends_with("_pink") || id.ends_with("_home")) continue;
        EXPECT_TRUE(art.contains(id + "_pink"))
            << "docs/art: «" << id << "» shows Kuni after the cabinet but has no «" << id
            << "_pink» twin (QA.md #1: the pink ends stay); add `### " << id.substr(id.find("::") + 2)
            << "_pink` (gen: edit) or mark `- hair: hidden`";
    }
}

/// A twin is picked by the engine only if its folder declares it (`KN_IMAGE(<id>_pink)` in Images.h): a drawn but undeclared
/// twin leaves her blue in a pink story («Домосед» 2026-12-06: k_hall_stairs_pink / k_hall_phone_pink were never shown).
TEST(ArtContinuity, DrawnTwinsAreDeclared) {
    const auto root = repoRoot();
    const std::regex twin(R"(^(\w+_(pink|conf|conf_pink|home))\.webp$)");
    for (const auto& e : fs::recursive_directory_iterator(root / "data" / "img")) {
        std::smatch m;
        const auto name = e.path().filename().string();
        if (!e.is_regular_file() || !std::regex_match(name, m, twin)) continue;
        const auto folder = fs::relative(e.path().parent_path(), root / "data" / "img");
        const auto header = root / "story" / "src" / "story" / folder / "Images.h";
        if (!fs::exists(header)) continue;
        bool declared = false;
        for (const auto& l : linesOf(header)) declared = declared || l.find("KN_IMAGE(" + m[1].str() + ")") != std::string::npos;
        EXPECT_TRUE(declared) << header.string() << ": data/img/" << folder.string() << "/" << name
                              << " is drawn but not declared: add `KN_IMAGE(" << m[1].str() << ");` or the engine never shows it";
    }
}

/// The scenes name only the plain picture; the engine picks the twin (events/KuniLook.cpp). A twin named in a scene would
/// show the pink ends or her own look on a road where she never chose them. The one place that names them: the cabinet,
/// where the hair is dyed before her answer.
TEST(ArtContinuity, ScenesNameNoTwin) {
    const auto root = repoRoot();
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp" || e.path().filename() == "Cabinet.cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            static const std::regex twin(R"(img::\w+::\w+_(pink|conf)\b)");
            if (std::smatch m; std::regex_search(lines[i], m, twin))
                ADD_FAILURE() << e.path().string() << ":" << i + 1 << ": «" << m.str() << "» is a twin: name the plain picture, "
                              << "the engine shows the twin after its event (events/KuniLook.cpp)";
        }
    }
}

/// kn::wear looks the twin up next to its picture: a twin without the plain picture is never shown.
TEST(ArtContinuity, EveryTwinHasItsPicture) {
    const auto art = readArt(repoRoot());
    for (const auto& [key, a] : art) {
        for (std::string_view suffix : { "_pink", "_conf" }) {
            if (!key.ends_with(suffix)) continue;
            const auto base = key.substr(0, key.size() - suffix.size());
            EXPECT_TRUE(art.contains(base)) << "«" << key << "» has no «" << base << "» to be the twin of";
        }
    }
}

TEST(ArtContinuity, ConfidentTwinsExistAfterTheReveal) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    // the scenes after «Утро» 8.1 (Quiet.cpp reveals the look; Remember.cpp is flashbacks to before it). The party is in
    // chapter 7 now, before the reveal (Friday.cpp)
    for (const char* f : { "Quiet", "Clock", "Porch", "Name", "WhoAmI", "Final", "Epilogues", "EpiloguePaw", "EpilogueJumpNika",
                           "EpilogueJumpYara", "Stinger" }) {
        const auto path = sceneFile(root, std::string(f) + ".cpp");
        if (path.empty()) continue;   // Clock and WhoAmI are scenes inside Quiet.cpp and Name.cpp
        const auto lines = linesOf(path);
        for (size_t i = 0; i < lines.size(); ++i) {
            static const std::regex ref(R"(img::(\w+)::(\w+))");
            for (std::sregex_iterator m(lines[i].begin(), lines[i].end(), ref), end; m != end; ++m) {
                const std::string key = std::string((*m)[1]) + "::" + std::string((*m)[2]);
                if (key.ends_with("_pink") || key.ends_with("_conf") || key == "morning::conf_kitchen") continue;
                const auto a = art.find(key);
                if (a == art.end() || !a->second.kuni || a->second.outfitHidden) continue;
                EXPECT_TRUE(art.contains(key + "_conf"))
                    << path.string() << ":" << i + 1 << ": «" << key << "» shows Kuni after the reveal of her own look (8.1) but has no «"
                    << key << "_conf» twin; add it (gen: edit, refs: 06_finale/03_morning/conf_kitchen) or mark `- outfit: hidden`";
            }
        }
    }
}

/// QA.md #2: the prologue is not in her world yet (the white room is the assistant's), and the move into her world is
/// shown, not implied: no Kuni picture before ch1 (she has no name, no body, no uniform yet), the white room soaks into
/// colour (`world_grows`) on the last page, and ch1 never calls the mansion a dream or a simulation.
TEST(ArtContinuity, PrologueBridgesIntoHerWorld) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    bool bridge = false;
    static const std::regex ref(R"(img::(\w+)::(\w+))");
    for (const auto& e : fs::directory_iterator(root / "story" / "src" / "story" / "00_prologue")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            for (std::sregex_iterator m(lines[i].begin(), lines[i].end(), ref), end; m != end; ++m) {
                const std::string key = std::string((*m)[1]) + "::" + std::string((*m)[2]);
                if (key == "prologue::world_grows") bridge = true;
                const auto a = art.find(key);
                EXPECT_FALSE(key.rfind("prologue::", 0) != 0 && a != art.end() && a->second.kuni)
                    << e.path().string() << ":" << i + 1 << ": «" << key << "» shows Kuni in the prologue, before she exists";
            }
        }
    }
    EXPECT_TRUE(bridge) << "the prologue must end on prologue::world_grows: the white room becoming her world";
    const std::regex str(R"re("((?:[^"\\]|\\.)*)")re");
    const std::regex bad(R"re(симуляц|\bсон\b|снится|приснил|проснулся в)re", std::regex::icase);
    for (const auto& e : fs::directory_iterator(root / "story" / "src" / "story" / "01_meeting" / "01_rain")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].find("//") == lines[i].find_first_not_of(' ')) continue;
            for (std::sregex_iterator it(lines[i].begin(), lines[i].end(), str), end; it != end; ++it) {
                const std::string text = (*it)[1];
                std::smatch m;
                EXPECT_FALSE(std::regex_search(text, m, bad))
                    << e.path().string() << ":" << i + 1 << ": «" << m.str() << "»: the mansion is her world, not a dream or a sim: " << text;
            }
        }
    }
}

/// An epilogue is a new time: it draws new frames, not a chapter's again. The 🪂 Nika epilogue reused the ch7 bridge
/// (wave s, both readers: «опять тот же мост — это флэшбек?»). Epilogue scenes are Epilogue*.cpp (the party is in
/// chapter 7 now, Friday.cpp); `phone_hand` (a hand with a phone, no face) and its day twin are inserts.
TEST(ArtContinuity, EpiloguesDrawNewFrames) {
    const auto root = repoRoot();
    const std::regex use(R"(img::\w+::(\w+))");
    const std::set<std::string> inserts = { "phone_hand", "phone_hand_day" };
    const auto epilogue = [](const fs::path& p) {
        const auto n = p.filename().string();
        return n.starts_with("Epilogue");
    };
    std::map<std::string, std::string> chapter;   // frame -> a chapter file that shows it
    // the old ch7: the finale and the endings
    std::vector<fs::path> files;
    for (const char* act : { "05_beforeparty", "06_finale", "99_endings" }) {
        for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story" / act)) {
            if (e.path().extension() == ".cpp") files.push_back(e.path());
        }
    }
    for (const auto& path : files) {
        if (epilogue(path)) continue;
        for (const auto& l : linesOf(path))
            for (std::sregex_iterator m(l.begin(), l.end(), use), end; m != end; ++m) chapter.emplace((*m)[1], path.filename().string());
    }
    for (const auto& path : files) {
        if (!epilogue(path)) continue;
        const auto lines = linesOf(path);
        for (size_t i = 0; i < lines.size(); ++i)
            for (const auto& m : presentUses(lines[i])) {   // a montage() insert is a memory, not a frame drawn again
                if (m[1] == "prologue") continue;   // the opening again (the 💀 mirror: its lock screen a year later), not a flashback
                const auto c = chapter.find(m[2]);
                if (c == chapter.end() || inserts.count(c->first)) continue;
                ADD_FAILURE() << path.string() << ":" << i + 1 << ": «" << c->first << "» is a frame of " << c->second
                              << "; the epilogue repeats it (reads as a flashback): draw a new one";
            }
    }
}

/// The text says what is in the frame, and the frame has it. The picture is the last `img::` above the line in its
/// file (the panel the line stands on); a line inside a helper defined above every panel (no picture above) is skipped.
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
