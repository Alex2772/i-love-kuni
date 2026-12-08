// The helpers the Edge tests share (EdgeLoopTest, EdgeNurseryTest, EdgeRemorseTest): the repo, a source as text, the
// ledger the loop is played with.
#pragma once

#include <gtest/gtest.h>

#include <story/events/Ledger.h>

#include <filesystem>
#include <fstream>
#include <string>

namespace edge_test {

namespace fs = std::filesystem;

inline fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src not found above " << fs::current_path();
    return {};
}

inline std::string slurp(const fs::path& p) {
    std::ifstream f(p);
    return { std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>() };
}

/// His moments are there, so the diary has something to offer; her choices in the loop then must change nothing.
inline story::Ledger prepared() {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_GAVE_KUNI_HIS_SHIRT);
    L.moments.add(story::Moment::KUNI_PURRED_ON_PAPIKS_LAP);
    L.moments.add(story::Moment::PAPIK_SAID_KUNI_IS_NOT_REAL);
    L.diary.add(story::Diary::NAME);
    return L;
}

}   // namespace edge_test
