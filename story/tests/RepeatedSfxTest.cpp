// One sound, one event: the same SFX written twice on one page reads as the thing happening twice. Reader wave w8-C
// (reports/reader-review/full-w8-C.md, both readers): the pothole «БАМ» came back under «тсс. я сплю.» on the next frame
// and read as a second bump in the middle of the talk. A real repeat (a knock that goes on, the compressor) is either one
// SFX or two different spellings. Known offenders of other chapters: story/tests/repeated_sfx_debt.txt (counted per file).
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "SharedWalk.h"

#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <string>

namespace {

/// "…/story/src/story/02_world/02_workshop/Bumps.cpp:70" -> "02_world/02_workshop/Bumps.cpp:70"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

struct Offenders {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        std::map<std::string, std::string> first;   // sfx text -> origin of its first use on this page
        for (const auto& p : d.page().panels) {
            if (p.checkedByAuthor()) continue;   // the author checked it by eye (Panel::checkedByAuthor)
            for (const auto& b : p.bubbles) {
                if (b.kind != kn::BubbleKind::SFX) continue;
                const auto origin = shortOrigin(b.origin);
                const auto [it, fresh] = first.try_emplace(b.text.toStdString(), origin);
                if (!fresh && it->second != origin) found->insert(origin);   // one line in a loop is one sound
            }
        }
        return {};
    }
};

Offenders& offenders() {
    static Offenders o;
    return o;
}

/// "file" -> how many of its lines are listed
std::map<std::string, size_t> debt() {
    namespace fs = std::filesystem;
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::map<std::string, size_t> r;
    std::ifstream f(root / "story" / "tests" / "repeated_sfx_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') ++r[l.substr(0, l.rfind(':'))];
    }
    return r;
}

}   // namespace

const size_t REPEATED_SFX = walk::add("Story.NoSfxRepeatsOnAPage", [] { return kn::ExploreCheck(offenders()); });

TEST(Story, NoSfxRepeatsOnAPage) {
    walk::reports(REPEATED_SFX);
    std::map<std::string, std::set<std::string>> now;
    for (const auto& o : *offenders().found) now[o.substr(0, o.rfind(':'))].insert(o);
    const auto listed = debt();
    for (const auto& [file, lines] : now) {
        const size_t allowed = listed.contains(file) ? listed.at(file) : 0;
        if (lines.size() <= allowed) continue;
        for (const auto& o : lines) {
            ADD_FAILURE() << o << ": the same sfx is already on this page, it reads as the thing happening again ("
                          << allowed << " allowed in story/tests/repeated_sfx_debt.txt)";
        }
    }
    for (const auto& [file, count] : listed) {
        const size_t have = now.contains(file) ? now.at(file).size() : 0;
        if (have < count) {
            ADD_FAILURE() << file << ": " << have << " offenders, " << count << " listed: delete " << (count - have)
                          << " line(s) from story/tests/repeated_sfx_debt.txt";
        }
    }
}
