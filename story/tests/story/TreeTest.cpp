// The story tree: the folders of story/src are numbered in story order and the pages come in that order; the chapter
// numbers have no gaps on any path. One section per check.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "infra/SharedWalk.h"

#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <regex>
#include <set>
#include <string>
#include <string_view>

// ==== section: StoryTreeTest ====
// The folders of story/src/story are the story in the order the player meets it (story/src/story/README.md): acts
// `NN_slug`, chapters inside an act `NN_slug`, numbered in story order with no gaps; `99_endings` holds the leaves of the
// graph and may branch off anywhere. A new or split chapter renumbers its neighbours, never breaks the order. Checked
// here twice: by the names on disk, and by walking story::start(): a page from a folder with a smaller number never
// comes after a page from a larger one; and the namespaces of the events are the folders.
namespace story_tree {

namespace {

namespace fs = std::filesystem;

fs::path storyDir() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "story" / "src" / "story")) return p / "story" / "src" / "story";
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src/story not found above " << fs::current_path();
    return {};
}

const std::regex NUMBERED(R"(^(\d\d)_([a-z0-9_]+)$)");

/// The numbers of the numbered folders in `dir` must be 00/01…N in a row (`from` is the first), unique; their slugs go
/// to `slugs` (unique in the whole tree) when given.
void checkRow(const fs::path& dir, int from, bool allowEndings, std::map<std::string, fs::path>* slugs) {
    std::map<int, std::string> numbers;
    for (const auto& e : fs::directory_iterator(dir)) {
        if (!e.is_directory()) continue;
        const auto name = e.path().filename().string();
        std::smatch m;
        if (!std::regex_match(name, m, NUMBERED)) continue;
        const int n = std::stoi(m[1]);
        if (allowEndings && n == 99) continue;
        EXPECT_FALSE(numbers.contains(n)) << dir.filename() << ": two folders with number " << m[1] << ": " << numbers[n]
                                          << " and " << name << " (renumber: the number is the place in the story)";
        numbers[n] = name;
        if (!slugs) continue;
        const auto [it, inserted] = slugs->emplace(m[2], e.path());
        EXPECT_TRUE(inserted) << "slug «" << m[2] << "» is used twice: " << it->second << " and " << e.path()
                              << " (the slug names the C++ namespace of its pictures, story::img::<slug>)";
    }
    int expected = from;
    for (const auto& [n, name] : numbers) {
        EXPECT_EQ(n, expected) << dir.filename() << "/" << name << ": the numbers go in a row with no gaps (" << expected
                               << " expected); a chapter added or removed renumbers its neighbours";
        expected = n + 1;
    }
}

/// "…/story/src/story/02_world/04_care/Morning.cpp:12" -> "02_world/04_care"; empty for files outside the numbered
/// tree (common/, tarot/, the engine), for headers (helpers shared by later chapters) and for 99_endings.
std::string folderOf(const AString& origin) {
    std::string s = origin.toStdString();
    const auto cut = s.find("story/src/story/");
    if (cut == std::string::npos) return {};
    s = s.substr(cut + 16);
    s = s.substr(0, s.rfind(':'));
    if (!std::isdigit(static_cast<unsigned char>(s[0])) || s.starts_with("99_") || s.ends_with(".h")) return {};
    return s.substr(0, s.rfind('/'));
}

/// The largest folder of the page: a page can show a helper of an earlier chapter, never a later one.
std::string folderOf(const kn::Page& page) {
    std::string r;
    for (const auto& p : page.panels) {
        r = std::max(r, folderOf(p.origin));
        for (const auto& b : p.bubbles) r = std::max(r, folderOf(b.origin));
    }
    return r;
}

/// The same for a page of the history: its text boxes.
std::string folderOf(const kn::PageRecord& page) {
    std::string r;
    for (const auto& b : page.lines) r = std::max(r, folderOf(b.origin));
    return r;
}

/// `01_meeting/02_interlude1` -> `meeting::interlude1`: the namespace the events of that chapter live in
/// (story/src/story/README.md «Неймспейс события = папка»). `06_finale` is `finale_act`: `finale` is the entry of Entry.h.
std::string eventNamespace(std::string_view act, std::string_view chapter) {
    const auto actSlug = act == "06_finale" ? std::string_view { "finale_act" } : act.substr(3);
    return std::string(actSlug) + "::" + std::string(chapter.substr(3));
}

struct Order {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        const auto& page = d.page();
        if (page.panels.empty() || page.chapterTitle) return {};
        const auto here = folderOf(page);
        if (here.empty()) return {};
        const auto& before = d.pages();   // the last record is this page itself
        for (auto it = before.rbegin() + (before.empty() ? 0 : 1); it < before.rend(); ++it) {
            if (it->chapterCard) continue;
            const auto there = folderOf(*it);
            if (there.empty()) continue;
            if (there > here) found->insert(there + " -> " + here);
            break;
        }
        return {};
    }
};

Order& order() {
    static Order o;
    return o;
}

const size_t kWalk = walk::add("StoryTree.PagesComeInFolderOrder", [] { return kn::ExploreCheck(order()); }, walk::startOnly);

}   // namespace

TEST(StoryTree, FoldersAreNumberedInARow) {
    const auto story = storyDir();
    std::map<std::string, fs::path> slugs;
    checkRow(story, 0, true, nullptr);   // acts: not checked for uniqueness, a chapter may share their slug (04_crisis/01_crisis)
    slugs.emplace("prologue", story / "00_prologue");
    for (const auto& e : fs::directory_iterator(story)) {
        const auto name = e.path().filename().string();
        if (!e.is_directory() || !std::regex_match(name, NUMBERED)) continue;
        if (name.starts_with("99_")) {
            // the endings are not a sequence: plain slugs
            for (const auto& c : fs::directory_iterator(e.path())) {
                if (!c.is_directory()) continue;
                const auto slug = c.path().filename().string();
                EXPECT_FALSE(std::regex_match(slug, NUMBERED)) << c.path() << ": endings are leaves, not numbered";
                const auto [it, inserted] = slugs.emplace(slug, c.path());
                EXPECT_TRUE(inserted) << "slug «" << slug << "» is used twice: " << it->second << " and " << c.path();
            }
            continue;
        }
        if (name == "00_prologue") continue;   // one part, no chapters
        checkRow(e.path(), 1, false, &slugs);
    }
}

TEST(StoryTree, PagesComeInFolderOrder) {
    walk::reports(kWalk);
    for (const auto& back : *order().found) {
        ADD_FAILURE() << back << ": the story goes back to a folder with a smaller number. The numbers are the order of "
                         "events (story/src/story/README.md): move the scene or renumber the folders";
    }
}

/// Every namespace the event headers open is a folder of the tree, and none is named by the chapter's old number
/// (`ch7`, `inv2`, 2026-12-11). Delta.cpp, which the author keeps as it is, reaches its old names through
/// story/delta_shims, images/Inv5.h and events/Edge.h. And no alias stands in for a chapter's Result (`ChNResult`, the
/// author 2026-12-11): the type is named where it is used.
TEST(StoryTree, EventNamespacesMirrorFolders) {
    const auto story = storyDir();
    std::set<std::string> folders;
    for (const auto& a : fs::directory_iterator(story)) {
        const auto act = a.path().filename().string();
        std::smatch am;
        if (!a.is_directory() || !std::regex_match(act, am, NUMBERED) || am[1] == "99") continue;
        for (const auto& c : fs::directory_iterator(a.path())) {
            const auto chapter = c.path().filename().string();
            if (c.is_directory() && std::regex_match(chapter, NUMBERED)) folders.insert(eventNamespace(act, chapter));
        }
    }
    const std::regex opened(R"(^namespace ((?:\w+::)*\w+) \{)"), numbered(R"(^namespace (ch\d+|inv\d+|invRace|screens7)\b)"),
                 aliased(R"(^\s*using\s+\w+\s*=\s*\w+(::\w+)*::Result\s*;)");
    for (const auto& h : fs::directory_iterator(story / "events")) {
        if (h.path().extension() != ".h") continue;
        std::ifstream in(h.path());
        for (std::string l; std::getline(in, l);) {
            EXPECT_FALSE(std::regex_search(l, numbered)) << h.path() << ": a namespace named by the chapter's old number: " << l;
            EXPECT_FALSE(std::regex_search(l, aliased)) << h.path() << ": an alias for a chapter's Result: name it `act::chapter::Result`";
            std::smatch m;
            if (!std::regex_search(l, m, opened)) continue;
            const auto ns = m[1].str();
            if (ns.find("::") == std::string::npos || ns.starts_with("story")) continue;   // story itself, story::tarot, …
            EXPECT_TRUE(folders.contains(ns)) << h.path() << ": «" << ns << "» is no folder of the tree: an event lives in "
                                                 << "the namespace of its chapter (story/src/story/README.md)";
        }
    }
}

}   // namespace story_tree

// ==== section: ChapterNumbersTest ====
// The chapter cards count without gaps on every path: «Глава 10. Кризис» is followed by «Глава 11», never by «Глава 12»
// (wave w1 F#11: the 💀 «Инструмент» route skips chapter 11 «Прыгнуть ещё раз», and its morning was still «Глава 12»;
// numbers after chapter 2 was split in two, 2026-11-23).
// Interludes and epilogues have no number and do not count.
namespace chapter_numbers {

namespace {

AOptional<int> numberOf(const AString& chapter) {
    const auto s = chapter.toStdString();
    const std::string prefix = "Глава ";
    if (s.rfind(prefix, 0) != 0) return std::nullopt;
    size_t end = prefix.size();
    while (end < s.size() && isdigit(static_cast<unsigned char>(s[end]))) ++end;
    if (end == prefix.size()) return std::nullopt;
    return std::stoi(s.substr(prefix.size(), end - prefix.size()));
}

AString chapterNumbersHaveNoGaps(const kn::Director& d) {
    if (!d.page().chapterTitle && d.wait() != kn::Wait::ENDING) return {};
    AOptional<int> last;
    AString lastTitle;
    for (const auto& p : d.pages()) {
        if (!p.chapterCard) continue;
        const auto n = numberOf(p.chapter);
        if (!n) continue;
        if (last && *n != *last + 1) return "«" + lastTitle + "» is followed by «" + p.chapter + "»";
        last = n;
        lastTitle = p.chapter;
    }
    return {};
}

const size_t NUMBERS = walk::add("Story.ChapterNumbersHaveNoGaps", [] { return kn::ExploreCheck(&chapterNumbersHaveNoGaps); },
                                 walk::startOnly);

}   // namespace

TEST(Story, ChapterNumbersHaveNoGaps) {
    for (const auto& [entry, r] : walk::reports(NUMBERS)) {
        for (const auto& e : r.errors) ADD_FAILURE() << walk::what(entry) << ": " << e;
    }
}

}   // namespace chapter_numbers
