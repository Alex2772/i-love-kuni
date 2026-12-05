// Time passes through the black: a page whose first text box is a time stamp («Пятница. Домофон.», «Утро.», «Два дня
// спустя») is a jump of hours or days, and the screen goes to black between it and the page before
// (kn::page(Transition::FADE), docs/STORY_API.md «Затемнение»), as around a minigame. Before it the jump was one more
// page turn, and the readers lost the days in between (author, 2026-11-22: «пятница. домофон» needs it for sure).
// A stamp that stays a page turn on purpose (the same evening, a chapter card right before it) is listed in
// story/tests/time_jump_debt.txt with the reason.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "SharedWalk.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <set>
#include <string>

namespace {

// the starts of a time stamp, as a narration begins (capitalized; UTF-8 compared byte by byte)
constexpr std::array STAMPS = {
    "Утро", "Наутро", "Вечер", "Ночь", "Ночью", "Днём", "День спустя", "На следующий день", "Следующим утром",
    "Через ", "Спустя", "Прошло", "Неделю спустя", "Неделя спустя", "Два дня", "Три дня", "Пару дней", "Ещё одно утро",
    "Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота", "Воскресенье", "Позже",
};

/// «Через минуту опять.», «Через пару секунд»: the same scene a moment later is a page turn, not a jump of hours or days.
bool seconds(const std::string& t) {
    const std::string stamp = t.substr(0, t.find_first_of(".,!?"));
    return stamp.find("минут") != std::string::npos || stamp.find("секунд") != std::string::npos;
}

bool stamped(const AString& text) {
    const std::string t = text.toStdString();
    if (!std::ranges::any_of(STAMPS, [&](const char* s) { return t.starts_with(s); })) return false;
    return !seconds(t);
}

/// "…/story/src/story/01_meeting/04_dare/Friday.cpp:14" -> "01_meeting/04_dare/Friday.cpp:14"
std::string shortOrigin(const AString& o) {
    std::string s = o.toStdString();
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

struct Offenders {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        const auto& page = d.page();
        if (page.panels.empty() || page.chapterTitle || page.minigame || page.transition == kn::Transition::FADE) return {};
        const auto& first = page.panels.front().bubbles;
        if (first.empty() || first.front().kind != kn::BubbleKind::NARRATION || !stamped(first.front().text)) return {};
        // right after a chapter card the card is the break already
        const auto& ps = d.pages();
        if ((!ps.empty() && ps.back().chapterCard) || (ps.size() >= 2 && ps[ps.size() - 2].chapterCard)) return {};
        if (shortOrigin(first.front().origin).starts_with("debug/")) return {};
        found->insert(shortOrigin(first.front().origin));
        return {};
    }
};

Offenders& offenders() {
    static Offenders o;
    return o;
}

std::set<std::string> debt() {
    namespace fs = std::filesystem;
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::set<std::string> r;
    std::ifstream f(root / "story" / "tests" / "time_jump_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (l.empty() || l[0] == '#') continue;
        r.insert(l.substr(0, l.find(' ')));   // "03_memory/02_locked/Key.cpp:12  # the same morning" -> "03_memory/02_locked/Key.cpp:12"
    }
    return r;
}

}   // namespace

const size_t TIME_JUMP = walk::add("Story.TimeJumpsFadeToBlack", [] { return kn::ExploreCheck(offenders()); });

TEST(Story, TimeJumpsFadeToBlack) {
    walk::reports(TIME_JUMP);
    const auto listed = debt();
    for (const auto& o : *offenders().found) {
        if (listed.contains(o)) continue;
        ADD_FAILURE() << o << ": the page starts with a time stamp but turns like any page: page(Transition::FADE) "
                      << "(vn: .enter = Transition::FADE), or list it in story/tests/time_jump_debt.txt with the reason";
    }
    for (const auto& l : listed) {
        if (!offenders().found->contains(l)) {
            ADD_FAILURE() << l << ": fades now or is gone: delete it from story/tests/time_jump_debt.txt";
        }
    }
}
