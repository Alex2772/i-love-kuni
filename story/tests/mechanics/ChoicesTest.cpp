// The choices are real choices (reports/choices_audit.md §5, docs/MECHANICS.md §2). Read from the sources as text, like
// PovTest, so every event is covered, walked or not:
// - Choices.NoOptionIsDominated: no option of a choice gives strictly less than another option of the same choice (the
//   reader picks the «good» answer and there is no choice); the intended ones are in dominated_options_whitelist.txt;
// - Choices.EveryFactWrittenIsRead: every Note / Moment / Diary an event or a scene writes is read somewhere (a fact
//   nobody reads is a choice with no consequence); the current dead ones are in dead_facts_debt.txt;
// - Choices.FewRememberToastsPerChapter: at most MAX_TOASTS «… это запомнит» per chapter (the toast loses its weight on
//   every third choice); the chapters over it are in toast_debt.txt.
#include <gtest/gtest.h>

#include "infra/Debt.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <regex>
#include <set>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;

constexpr int MAX_TOASTS = 4;   // per chapter (docs/MECHANICS.md §1: 1–3 is the aim)

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src not found above " << fs::current_path();
    return {};
}

fs::path eventsDir() { return repoRoot() / "story" / "src" / "story" / "events"; }

std::vector<std::string> linesOf(const fs::path& p) {
    std::ifstream f(p);
    std::vector<std::string> r;
    for (std::string l; std::getline(f, l);) r.push_back(l);
    return r;
}

std::string withoutComment(const std::string& line) {
    const auto cut = line.find("//");
    return cut == std::string::npos ? line : line.substr(0, cut);
}

std::string trim(std::string s) {
    const auto b = s.find_first_not_of(" \t\r\n");
    const auto e = s.find_last_not_of(" \t\r\n");
    return b == std::string::npos ? std::string {} : s.substr(b, e - b + 1);
}

/// A scene tells the picked event `meeting::chats::NoteGpu` from its siblings (a `match` lambda taking it, `holds_alternative`,
/// `get_if`): what it writes has a consequence in the script itself, as the text of the note the player just wrote.
bool scenePicksApart(const std::string& qualified) {
    static const auto sources = [] {
        std::string all;
        for (const auto& e : fs::recursive_directory_iterator(repoRoot() / "story" / "src" / "story")) {
            const auto dir = e.path().parent_path().filename();
            if (e.path().extension() != ".cpp" || dir == "events" || dir == "images") continue;
            for (const auto& l : linesOf(e.path())) all += l + "\n";
        }
        return all;
    }();
    const std::regex taken("(holds_alternative|get_if)<\\s*" + qualified + "\\s*>|\\(\\s*(const\\s+)?" + qualified + "\\s*[&)]");
    return std::regex_search(sources, taken);
}

/// "meeting::rain::Shirt" -> "Shirt"
std::string unqualified(const std::string& s) {
    const auto cut = s.rfind("::");
    return trim(cut == std::string::npos ? s : s.substr(cut + 2));
}

/// Lines of `file` that are not tests' business: whitelists and debts, `#` comments and blank lines dropped.
std::vector<std::string> listed(const char* file) {
    std::vector<std::string> r;
    for (auto l : debts::entries(file)) {
        l = trim(withoutComment(l.substr(0, l.find('#'))));
        if (!l.empty()) r.push_back(l);
    }
    return r;
}

// ---------------------------------------------------------------------------------------------------------------------
// The events: what each type declares (events/*.h)

/// What picking an event does to the ledger, as far as its declaration says.
struct Effect {
    std::map<std::string, int> delta;   // field -> change
    std::set<std::string> facts;        // "moment:PAPIK_GAVE_KUNI_HIS_SHIRT", "note:GPU", "diary:WARMTH", "breaks:DENSE", "names", "grey", …
    bool remembers = false;             // rings «… это запомнит.»
};

struct Event {
    std::string file;   // "Ch5.h"
    std::string ns;
    std::string name;
    Effect effect;
};

struct Variant {
    std::string file;
    std::string ns;
    std::string name;
    std::vector<std::string> alternatives;   // unqualified
};

struct Events {
    std::vector<Event> events;
    std::vector<Variant> variants;

    /// The event named `name`, from namespace `ns` if there is one there.
    [[nodiscard]] const Event* find(const std::string& ns, const std::string& name) const {
        const Event* any = nullptr;
        for (const auto& e : events) {
            if (e.name != name) continue;
            if (e.ns == ns) return &e;
            any = &e;
        }
        return any;
    }
};

void readMembers(const std::string& line, Effect& e) {
    static const std::regex field(R"(\.(\w+)\s*=\s*([+-]?\d+))");
    static const std::regex fact(R"(\b(Moment|Note|Diary|Habit|NameStyle)::(\w+))");
    const auto code = withoutComment(line);
    if (code.find("static constexpr") == std::string::npos) return;
    if (code.find("Delta delta") != std::string::npos) {
        for (std::sregex_iterator it(code.begin(), code.end(), field), end; it != end; ++it) e.delta[(*it)[1]] += std::stoi((*it)[2]);
        return;
    }
    if (code.find("remembers") != std::string::npos) {
        e.remembers = true;
        return;
    }
    if (std::smatch m; std::regex_search(code, m, fact)) {
        e.facts.insert(std::string(m[1]) + ":" + std::string(m[2]));
        return;
    }
    if (code.find(" names") != std::string::npos) e.facts.insert("names");
    if (code.find(" grey") != std::string::npos) e.facts.insert("grey");
}

Events readEvents() {
    static const std::regex nsRe(R"(^namespace ((?:\w+::)*\w+) \{)");
    static const std::regex structRe(R"(^struct (\w+)\s*(?::[^{]*)?\{(.*)$)");
    static const std::regex variantRe(R"(^using (\w+) = std::variant<(.*)$)");
    Events r;
    for (const auto& entry : fs::directory_iterator(eventsDir())) {
        if (entry.path().extension() != ".h") continue;
        const auto file = entry.path().filename().string();
        const auto lines = linesOf(entry.path());
        std::string ns;
        for (size_t i = 0; i < lines.size(); ++i) {
            std::smatch m;
            if (std::regex_search(lines[i], m, nsRe)) ns = m[1];
            if (std::regex_search(lines[i], m, variantRe)) {
                std::string list = m[2];
                while (list.find(">;") == std::string::npos && i + 1 < lines.size()) list += " " + lines[++i];
                list = list.substr(0, list.find(">;"));
                Variant v { .file = file, .ns = ns, .name = m[1] };
                for (size_t from = 0; from <= list.size();) {
                    const auto comma = std::min(list.find(',', from), list.size());
                    if (auto alt = unqualified(list.substr(from, comma - from)); !alt.empty()) v.alternatives.push_back(alt);
                    from = comma + 1;
                }
                r.variants.push_back(std::move(v));
                continue;
            }
            if (!std::regex_search(lines[i], m, structRe)) continue;
            Event e { .file = file, .ns = ns, .name = m[1] };
            const std::string rest = withoutComment(m[2]);
            if (rest.find("};") != std::string::npos) {   // one line: `struct X {};` or `struct X { static … };`
                readMembers(rest, e.effect);
            } else {
                for (++i; i < lines.size() && lines[i].rfind("};", 0) != 0; ++i) readMembers(lines[i], e.effect);
            }
            r.events.push_back(std::move(e));
        }
    }
    return r;
}

/// The bonds that are roads, not rewards: more of them leads somewhere else (the daughter, Mei's scam), so an option that
/// gives more of them is not «better».
constexpr std::array ROADS = { "papikPerceivesKuniAsDaughter", "papikBondToMei" };

/// `better` gives what `worse` gives and more: the same facts (a moment, a note, a habit is a road of its own, recalled
/// later), the same roads, every other bond as much or more and one of them more. The reader sees the «good» answer.
bool dominates(const Effect& better, const Effect& worse) {
    if (better.facts != worse.facts) return false;
    std::set<std::string> fields;
    for (const auto& [k, v] : better.delta) fields.insert(k);
    for (const auto& [k, v] : worse.delta) fields.insert(k);
    bool more = false;
    for (const auto& f : fields) {
        const int b = better.delta.contains(f) ? better.delta.at(f) : 0;
        const int w = worse.delta.contains(f) ? worse.delta.at(f) : 0;
        const bool road = std::ranges::find(ROADS, f) != ROADS.end();
        if (road ? b != w : b < w) return false;
        more = more || b > w;
    }
    return more;
}

/// The event types that are options somewhere (`.pick = X {}` in story/src): a variant also holds states that are no
/// option (world::wedding::MeiNotOffered).
std::set<std::string> pickedEvents() {
    static const std::regex pickRe(R"(\.pick\s*=\s*([\w:]+))");
    std::set<std::string> r;
    for (const auto& e : fs::recursive_directory_iterator(repoRoot() / "story" / "src")) {
        if (e.path().extension() != ".cpp" && e.path().extension() != ".h") continue;
        for (const auto& l : linesOf(e.path())) {
            for (std::sregex_iterator it(l.begin(), l.end(), pickRe), end; it != end; ++it) r.insert(unqualified((*it)[1]));
        }
    }
    return r;
}

std::string describe(const Effect& e) {
    std::string s;
    for (const auto& [k, v] : e.delta) s += (s.empty() ? "" : ", ") + k + (v > 0 ? "+" : "") + std::to_string(v);
    for (const auto& f : e.facts) s += (s.empty() ? "" : ", ") + f;
    return s.empty() ? "nothing" : s;
}

}   // namespace

TEST(Choices, EventsAreParsed) {
    const auto ev = readEvents();
    EXPECT_GT(ev.events.size(), 100u);
    EXPECT_GT(ev.variants.size(), 50u);
    const auto* shirt = ev.find("world::second_week", "HairStay");
    ASSERT_NE(shirt, nullptr);
    EXPECT_EQ(shirt->effect.delta.at("papikBondToKuni"), 2);
    EXPECT_TRUE(shirt->effect.facts.contains("Moment:KUNI_DRIED_PAPIKS_HAIR"));
}

/// An option that gives strictly less than another of the same choice is not a choice: the reader picks the «good» one.
/// The ones meant as a test of the reader (a joke, a trap the scene tells about) are in dominated_options_whitelist.txt as
/// `Variant: Worse < Better`.
TEST(Choices, NoOptionIsDominated) {
    const auto ev = readEvents();
    const auto whitelist = listed("dominated_options_whitelist.txt");
    const auto picked = pickedEvents();
    std::set<std::string> found;
    for (const auto& v : ev.variants) {
        for (const auto& worse : v.alternatives) {
            for (const auto& better : v.alternatives) {
                if (worse == better || !picked.contains(worse) || !picked.contains(better)) continue;
                const auto* w = ev.find(v.ns, worse);
                const auto* b = ev.find(v.ns, better);
                if (!w || !b || !dominates(b->effect, w->effect)) continue;
                const auto line = v.ns + "::" + v.name + ": " + worse + " < " + better;
                found.insert(line);
                if (std::ranges::find(whitelist, line) != whitelist.end()) continue;
                ADD_FAILURE() << "story/src/story/events/" << v.file << ": " << line << ": «" << worse << "» ("
                              << describe(w->effect) << ") gives strictly less than «" << better << "» ("
                              << describe(b->effect) << "): give it a value of its own (reports/choices_audit.md §5.5), or add `"
                              << line << "` to story/tests/debt/dominated_options_whitelist.txt if it is meant";
            }
        }
    }
    for (const auto& l : whitelist) {
        EXPECT_TRUE(found.contains(l)) << l << ": not dominated any more, delete it from story/tests/debt/dominated_options_whitelist.txt";
    }
}

/// A Note / Moment / Diary that is written and never read is a consequence that never comes: it must be read somewhere
/// (a `has(…)`, a `switch`, a list) other than where it is written. Counting it among the notes about Kuni
/// (`isAboutKuni`, events/Ledger.h) is not reading it. The current dead ones: dead_facts_debt.txt (`Note::GPU`).
TEST(Choices, EveryFactWrittenIsRead) {
    const auto root = repoRoot();
    static const std::regex factRe(R"(\b(Moment|Note|Diary)::(\w+))");
    static const std::regex enumRe(R"(^enum class (Moment|Note|Diary)\b)");
    static const std::regex writeRe(R"((\b(moment|note|diary)\s*=\s*(Moment|Note|Diary)::|\.add\(\s*(Moment|Note|Diary)::))");
    static const std::regex nsRe(R"(^namespace ((?:\w+::)*\w+) \{)");
    static const std::regex structRe(R"(^struct (\w+))");
    std::set<std::string> written, read;
    std::map<std::string, std::set<std::string>> writers;   // fact -> the events «meeting::chats::NoteGpu» that write it ("" for a scene)
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        const auto ext = e.path().extension();
        if (ext != ".cpp" && ext != ".h") continue;
        const auto lines = linesOf(e.path());
        const bool ledger = e.path().filename() == "Ledger.h";
        bool aboutKuni = false;   // inside isAboutKuni (a counter, not a reader)
        bool enumBody = false;    // inside `enum class Moment|Note|Diary` (the declaration)
        const bool events = e.path().parent_path().filename() == "events";
        std::string ns, event;    // of events/ChN.h: «meeting::chats», «NoteGpu»
        for (const auto& raw : lines) {
            if (std::smatch m; events && std::regex_search(raw, m, nsRe)) ns = m[1];
            if (std::smatch m; events && std::regex_search(raw, m, structRe)) event = m[1];
            const auto line = withoutComment(raw);
            if (ledger && line.find("bool isAboutKuni(") != std::string::npos) aboutKuni = true;
            if (ledger && std::regex_search(line, enumRe)) enumBody = true;
            if (enumBody || aboutKuni) {
                if (line.rfind("}", 0) == 0) enumBody = aboutKuni = false;
                continue;
            }
            const bool writes = std::regex_search(line, writeRe);
            for (std::sregex_iterator it(line.begin(), line.end(), factRe), end; it != end; ++it) {
                const auto fact = std::string((*it)[1]) + "::" + std::string((*it)[2]);
                (writes ? written : read).insert(fact);
                if (writes) writers[fact].insert(events ? ns + "::" + event : std::string {});
            }
        }
    }
    const auto debt = listed("dead_facts_debt.txt");
    std::set<std::string> dead;
    for (const auto& f : written) {
        if (read.contains(f)) continue;
        if (std::ranges::all_of(writers[f], [](const std::string& w) { return !w.empty() && scenePicksApart(w); })) continue;
        dead.insert(f);
        if (std::ranges::find(debt, f) != debt.end()) continue;
        ADD_FAILURE() << f << " is written but never read: the choice that writes it has no consequence. Read it "
                      << "somewhere (ch6 Peek, ch7 Party, Remember, an epilogue) or drop it (reports/choices_audit.md §5.6)";
    }
    for (const auto& f : debt) {
        EXPECT_TRUE(dead.contains(f)) << f << ": read now (or gone), delete it from story/tests/debt/dead_facts_debt.txt";
    }
}

/// «… это запомнит.» on every third choice is noise. Per chapter (a namespace of events/ChN.h and the scenes of story/src/story/chN):
/// a choice counts once if any of its options rings it, an event outside a choice counts once, a direct `remember(…)`
/// counts once. Chapters over MAX_TOASTS: toast_debt.txt (`world::second_week 5`).
TEST(Choices, FewRememberToastsPerChapter) {
    const auto ev = readEvents();
    std::map<std::string, int> count;   // "world::second_week" -> toasts
    // events/Ch2.h holds three game chapters (meeting::list, meeting::chats and the interlude meeting::interlude2),
    // events/Ch4.h two: a chapter is a namespace, not a file, or one file's toasts pile up over chapters that are far apart
    static const std::regex rememberRe(R"(\bremember\()");
    std::set<std::string> inVariant;
    for (const auto& v : ev.variants) {
        bool rings = false;
        for (const auto& alt : v.alternatives) {
            inVariant.insert(v.ns + "::" + alt);
            if (const auto* e = ev.find(v.ns, alt)) rings = rings || e->effect.remembers;
        }
        if (rings) ++count[v.ns];
    }
    for (const auto& e : ev.events) {
        if (e.effect.remembers && !inVariant.contains(e.ns + "::" + e.name)) ++count[e.ns];
    }
    for (const auto& dir : fs::directory_iterator(repoRoot() / "story" / "src" / "story")) {
        if (!dir.is_directory() || dir.path().filename().string().rfind("ch", 0) != 0) continue;
        for (const auto& f : fs::recursive_directory_iterator(dir.path())) {
            for (const auto& l : linesOf(f.path())) {
                if (std::regex_search(withoutComment(l), rememberRe)) ++count[dir.path().filename().string()];
            }
        }
    }
    std::map<std::string, int> debt;
    for (const auto& l : listed("toast_debt.txt")) {
        const auto space = l.find(' ');
        debt[l.substr(0, space)] = std::stoi(l.substr(space + 1));
    }
    for (const auto& [ch, n] : count) {
        const int allowed = std::max(MAX_TOASTS, debt.contains(ch) ? debt.at(ch) : 0);
        EXPECT_LE(n, allowed) << ch << ": " << n << " «… это запомнит» toasts, " << MAX_TOASTS
                              << " at most per chapter (story/tests/debt/toast_debt.txt allows " << allowed
                              << "): take `remembers` off the choices whose echo the reader sees anyway";
    }
    for (const auto& [ch, n] : debt) {
        const int have = count.contains(ch) ? count.at(ch) : 0;
        EXPECT_GE(have, n) << ch << ": " << have << " toasts now, story/tests/debt/toast_debt.txt says " << n
                           << ": lower it (or delete the line at " << MAX_TOASTS << " or less)";
    }
}
