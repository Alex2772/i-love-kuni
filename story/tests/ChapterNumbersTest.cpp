// The chapter cards count without gaps on every path: «Глава 10. Кризис» is followed by «Глава 11», never by «Глава 12»
// (wave w1 F#11: the 💀 «Инструмент» route skips chapter 11 «Прыгнуть ещё раз», and its morning was still «Глава 12»;
// numbers after chapter 2 was split in two, 2026-11-23).
// Interludes and epilogues have no number and do not count.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "SharedWalk.h"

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
