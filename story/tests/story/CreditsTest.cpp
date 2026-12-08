// The credits roll (kn::credits) closes every real ending (not the pseudo ones) exactly once, CREDITS.md to the `ending` song; the stinger after it
// (ИТД, 99_endings/credits/Stinger.cpp) follows only where Kuni is still there; its text is CREDITS.md at the repo root, the one source.
// Yuki's line in «что стало с ними» is kept by Kuni, so it is there only where the stinger is.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <story/Entry.h>
#include <story/05_beforeparty/01_invitation/Scenes.h>

#include "infra/SharedWalk.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>

namespace {

namespace fs = std::filesystem;

bool from(const kn::Bubble& b, std::string_view file) { return std::string_view(b.origin).find(file) != std::string_view::npos; }

/// The real endings: every EndingId that is not a pseudo one (a sandbox's own ending card is not checked).
const std::set<AString>& realEndings() {
    static const std::set<AString> titles = [] {
        std::set<AString> t;
        for (auto id : { story::EndingId::SKULL, story::EndingId::DELTA, story::EndingId::ONE_PERCENT, story::EndingId::BABY,
                         story::EndingId::JUMP_NIKA, story::EndingId::JUMP_YARA, story::EndingId::PAW, story::EndingId::KAMORI,
                         story::EndingId::BAN }) {
            if (auto e = story::endingArgs(id); !e.pseudo) t.insert(e.title);
        }
        return t;
    }();
    return titles;
}

/// Kuni is gone on this path, by what the reader saw, not by the flag the story passes: she deleted herself (DELta), he
/// typed «rm -rf kuni» (💀 and its 🪂 Ника exit), or the 💸 laptop woke to an empty `name = ` (no alarm of hers).
bool kuniGone(const kn::Director& d) {
    if (d.ending().title == story::endingArgs(story::EndingId::DELTA).title) return true;
    for (const auto& p : d.pages()) {
        for (const auto& b : p.lines) {
            if (b.text.contains("rm -rf kuni") || b.text.startsWith("Ноутбук. Экран пустой.")) return true;
        }
    }
    return false;
}

/// The option of the credits roll in the save (kn::credits): its text is the replay guard.
constexpr std::string_view ROLL = "Титры";

AString creditsCloseTheEnding(const kn::Director& d) {
    // the cliffhanger after the credits is silent (the author, 2026-11-21)
    if (d.wait() == kn::Wait::CLICK && !d.pages().empty() && !d.music().empty() &&
        std::any_of(d.pages().back().lines.begin(), d.pages().back().lines.end(), [](const auto& b) { return from(b, "99_endings/credits/Stinger.cpp"); })) {
        return "the stinger plays «" + d.music() + "»: it is silent";
    }
    if (d.wait() == kn::Wait::CHOICE && d.choiceStyle().credits) {
        if (d.choiceStyle().credits->lines != story::creditsRoll(story::creditsMd())) return "the credits roll does not show CREDITS.md";
        if (d.choiceStyle().credits->music != "ending") return "the credits roll to «" + d.choiceStyle().credits->music + "», not «ending»";
        return {};
    }
    if (d.wait() != kn::Wait::ENDING || !realEndings().contains(d.ending().title)) return {};
    const auto& choices = d.position().choices;
    const auto rolls = std::count_if(choices.begin(), choices.end(), [](const auto& c) { return c.text == ROLL; });
    if (rolls != 1) return "«" + d.ending().title + "»: the credits rolled " + AString::number(int(rolls)) + " times, not once";
    // the pages after the roll: their replay starts past its choice
    const size_t roll = size_t(std::find_if(choices.begin(), choices.end(), [](const auto& c) { return c.text == ROLL; }) - choices.begin());
    const auto& pages = d.pages();
    const auto after = std::find_if(pages.begin(), pages.end(), [&](const auto& p) { return p.start.choices.size() > roll; });
    for (auto p = after; p != pages.end(); ++p) {
        if (!std::all_of(p->lines.begin(), p->lines.end(), [](const auto& b) { return from(b, "99_endings/credits/Stinger.cpp"); })) {
            return "«" + d.ending().title + "»: after the credits comes something else than the stinger (" + p->chapter + ")";
        }
    }
    const bool stinger = after != pages.end();
    const bool gone = kuniGone(d);
    if (stinger == gone) {
        return "«" + d.ending().title + (gone ? "»: the stinger after the credits, though Kuni is gone"
                                              : "»: Kuni lives, but no stinger after the credits");
    }
    const bool yuki = std::any_of(pages.begin(), after, [](const auto& p) {
        return std::any_of(p.lines.begin(), p.lines.end(), [](const auto& b) { return from(b, "99_endings/Epilogues.cpp") && b.text.startsWith("Юки."); });
    });
    if (yuki && gone) return "«" + d.ending().title + "»: Yuki's voice message is kept in «что стало с ними», though Kuni is gone";
    return {};
}

const size_t CREDITS = walk::add("Story.CreditsCloseEveryEnding", [] { return kn::ExploreCheck(&creditsCloseTheEnding); });

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::exists(p / "CREDITS.md") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "CREDITS.md not found above " << fs::current_path();
    return {};
}

}   // namespace

TEST(Story, CreditsCloseEveryEnding) {
    for (const auto& [entry, r] : walk::reports(CREDITS)) {
        for (const auto& e : r.errors) ADD_FAILURE() << walk::what(entry) << ": " << e;
    }
}

/// The page shows the CREDITS.md of the repo, not a stale copy of it in the build (re-run cmake) or a duplicate in code.
TEST(Story, CreditsAreCreditsMd) {
    std::ifstream f(repoRoot() / "CREDITS.md");
    std::stringstream md;
    md << f.rdbuf();
    const AString text = md.str();
    const auto lines = story::creditsLines(text);
    EXPECT_FALSE(lines.empty());
    EXPECT_EQ(story::creditsLines(story::creditsMd()), lines) << "the build embeds an old CREDITS.md: re-run cmake";
}
