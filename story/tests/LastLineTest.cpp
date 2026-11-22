// The last line before an ending card is said there for the first time on its path: an ending that closes on a line the
// reader already heard reads as a copy (wave w1 G#8: 🍼 closed on «я сама кого хочешь воспитаю~», word for word the
// line of chapter 9 a few pages earlier).
#include <gtest/gtest.h>

#include <kn/Director.h>

#include <algorithm>

#include "SharedWalk.h"

namespace {

AString lastLineIsNew(const kn::Director& d) {
    if (d.wait() != kn::Wait::ENDING) return {};
    const auto& pages = d.pages();
    const auto last = std::find_if(pages.rbegin(), pages.rend(), [](const kn::PageRecord& p) { return !p.lines.empty(); });
    if (last == pages.rend()) return {};
    const AString& text = last->lines.back().text;
    for (auto p = pages.begin(); p != last.base(); ++p) {
        const auto end = &*p == &*last ? p->lines.end() - 1 : p->lines.end();
        if (std::any_of(p->lines.begin(), end, [&](const kn::Bubble& b) { return b.text == text; })) {
            return "the ending closes on «" + text + "», said earlier on the same path (" + p->chapter + ")";
        }
    }
    return {};
}

const size_t LAST = walk::add("Story.EndingClosesOnANewLine", [] { return kn::ExploreCheck(&lastLineIsNew); });

}   // namespace

TEST(Story, EndingClosesOnANewLine) {
    for (const auto& [entry, r] : walk::reports(LAST)) {
        for (const auto& e : r.errors) ADD_FAILURE() << walk::what(entry) << ": " << e;
    }
}
