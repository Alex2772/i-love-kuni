#include <gtest/gtest.h>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>

#include <kn/Director.h>
#include <kn/Audio.h>
#include <kn/Registry.h>
#include <kn/layout/PanelOrder.h>
#include <story/Entry.h>
#include <story/common/Oracle.h>

#include "infra/SharedWalk.h"
#include "infra/Debt.h"

namespace {

void expectClean(const kn::ExploreReport& r, const AString& what) {
    for (const auto& e : r.errors) ADD_FAILURE() << what << ": " << e;
    EXPECT_EQ(r.truncated, 0u) << what << ": too many branches to walk";
}

}   // namespace

/// Every branch of the game reaches an ending without exceptions.
const size_t ALL_BRANCHES = walk::add("Story.AllBranchesReachAnEnding", walk::noCheck, walk::startOnly);
const size_t ALL_SANDBOXES =
    walk::add("Story.AllSandboxesRun", walk::noCheck, [](const AString& entry) { return !entry.empty(); });

TEST(Story, AllBranchesReachAnEnding) {
    const auto& report = walk::reports(ALL_BRANCHES).front().second;
    expectClean(report, "main story");
    EXPECT_EQ(report.fellOffEnd, 0u) << "some branches finish without an ending";
    EXPECT_FALSE(report.endings.empty());
}

/// Every KN_SANDBOX runs through all of its branches without exceptions.
TEST(Story, AllSandboxesRun) {
    for (const auto& [entry, r] : walk::reports(ALL_SANDBOXES)) expectClean(r, walk::what(entry));
}

/// The option is one of the Oracle's registered questions (story::oracleQuestion), as a button shows it.
static bool isOracleQuestion(const AString& option) {
    return std::ranges::any_of(story::oracleQuestions(), [&](const AString& q) { return option == "«" + q + "»"; });
}

/// A menu where nothing can be chosen is no choice (the author, 2026-11-15: the final «…ты моё чудо» alone under a
/// crossed-out «я тебя вижу»): every menu has at least two options the player can pick. One line left = he says it.
const size_t TWO_OPTIONS = walk::add("Story.EveryMenuHasTwoOptions", [] {
    return kn::ExploreCheck([](const kn::Director& d) -> AString {
        if (d.wait() != kn::Wait::CHOICE || d.options().size() >= 2) return {};
        if (d.choiceStyle().interact) return {};   // kn::interact: a gesture on the panel is made, not picked
        if (d.choiceStyle().indexIsValue()) return {};   // kn::race: the one «option» is the race itself, played
        if (d.choiceStyle().credits) return {};          // kn::credits: the one «option» is the roll, watched or skipped
        // the Oracle's slips (01_meeting/02_interlude1/Oracle.cpp, inv. I): she asks all three in any order, so the last one left is the end of
        // the round, not a choice
        if (d.options().size() == 1 && d.crossedOutOptions().empty() && isOracleQuestion(d.options().front())) return {};
        AString texts;
        for (const auto& o : d.options()) texts += "«" + o + "» ";
        for (const auto& o : d.crossedOutOptions()) texts += "(crossed out «" + o + "») ";
        return "a menu with " + AString::number(d.options().size()) + " pickable option(s): " + texts;
    });
});

/// Legit one-option menus, by the option's text (story/tests/debt/single_option_menu_debt.txt, with the reasons there).
TEST(Story, EveryMenuHasTwoOptions) {
    const auto entries = debts::entries("single_option_menu_debt.txt");
    const std::set<std::string> debt(entries.begin(), entries.end());
    std::set<std::string> seen, reported;
    for (const auto& [entry, r] : walk::reports(TWO_OPTIONS)) {
        for (const auto& e : r.errors) {
            const auto s = e.toStdString();
            const auto a = s.find("«"), b = s.find("» ");
            const auto option = a == std::string::npos || b == std::string::npos ? s : s.substr(a + std::string("«").size(), b - a - std::string("«").size());
            if (debt.count(option)) seen.insert(option);
            else if (reported.insert(s).second) ADD_FAILURE() << walk::what(entry) << ": " << e;
        }
    }
    for (const auto& d : debt) EXPECT_TRUE(seen.count(d)) << "«" << d << "» is no longer a one-option menu: delete it from single_option_menu_debt.txt";
}

/// Panels appear one by one as the story adds them: on every page of every branch the script order must be the
/// manga reading order (rows top to bottom, right to left inside a row). See docs/STORY_API.md «Порядок панелей».
const size_t PANEL_ORDER = walk::add("Story.PanelsAppearInMangaOrder", [] {
    return kn::ExploreCheck([](const kn::Director& d) {
        // the panels the author checked by eye (Panel::checkedByAuthor) stand where the author put them
        auto panels = d.page().panels;
        std::erase_if(panels, [](const kn::Panel& p) { return p.checkedByAuthor(); });
        return kn::layout::panelOrderError(panels);
    });
});

TEST(Story, PanelsAppearInMangaOrder) {
    for (const auto& [entry, r] : walk::reports(PANEL_ORDER)) expectClean(r, walk::what(entry));
}

namespace {

/// What the player hears on one path: a track that plays for a couple of text boxes and gives way to another one
/// sounds like music that keeps changing for no reason. Going back to a recent track is fine: kn::Audio resumes it
/// where it was paused. Switching inside a sync group (tender ↔ tender_fire) is one melody. A track a full-screen
/// minigame was played to (the race: «game», two minutes with no text box) was heard. See docs/AUDIO.md.
struct MusicCheck {
    static constexpr uint64_t MIN_CLICKS = 3;   // a track plays at least this many text boxes

    uint64_t lastSteps = 0;
    AString current;
    uint64_t since = 0;   // click when `current` started
    bool minigame = false;   // a full-screen minigame was played to `current`
    bool byAuthor = false;   // `current` started on a panel the author checked by eye (Panel::checkedByAuthor): its switches are his

    AString operator()(const kn::Director& d) {
        const auto steps = d.position().steps;
        if (steps < lastSteps || steps == 0) *this = {};   // a new path of the walk
        lastSteps = steps;
        const AString& now = d.music();
        if (now == current) {
            if (d.wait() == kn::Wait::CHOICE && d.choiceStyle().fullScreen()) minigame = true;
            return {};
        }
        const auto& page = d.page();
        AString error;
        const bool checked = !page.panels.empty() && page.panels.back().checkedByAuthor();
        // the track set on the first panel of a page that fades in (time passed, a new scene) is the new scene's own, not
        // a track giving way two boxes in (02_world/01_wedding/NikaCall.cpp: tender, a fade, the video call)
        const bool afterFade = page.transition == kn::Transition::FADE && page.panels.size() == 1 && page.panels.front().bubbles.size() <= 1;
        if (!kn::Audio::sameGroup(now, current) && !current.empty() && !minigame && !byAuthor && !checked && !afterFade && steps - since < MIN_CLICKS) {
            error = "music «" + current + "» plays only " + AString::number(steps - since) + " text boxes before «" +
                    (now.empty() ? AString("silence") : now) + "» (panel " +
                    (page.panels.empty() ? AString("-") : page.panels.back().bg) + ")" +
                    (page.panels.empty() ? AString() : AString(" [") + page.panels.back().origin + "]");   // the panel it gives way on
        }
        current = now;
        since = steps;
        minigame = d.wait() == kn::Wait::CHOICE && d.choiceStyle().fullScreen();
        byAuthor = checked;
        return error;
    }
};

/// scene file -> how many switches it may still keep.
std::map<std::string, size_t> musicDebt() {
    std::map<std::string, size_t> r;
    for (const auto& l : debts::entries("music_restart_debt.txt")) {
        std::istringstream ss(l);
        std::string file;
        size_t count = 0;
        if (ss >> file >> count) r[file] = count;
    }
    return r;
}

}   // namespace

const size_t MUSIC = walk::add("Story.MusicDoesNotKeepRestarting", [] { return kn::ExploreCheck(MusicCheck {}); },
                               walk::startOnly);

/// A file over its count in story/tests/debt/music_restart_debt.txt fails; a listed one that passes fails too.
TEST(Story, MusicDoesNotKeepRestarting) {
    std::map<std::string, std::set<AString>> byFile;   // the distinct switches (a branch's path is not part of a switch)
    for (const auto& [entry, r] : walk::reports(MUSIC)) {
        for (const auto& e : r.errors) {
            const auto head = e.substr(0, e.find(" after"));
            const auto from = head.find("story/src/");
            const auto colon = head.find(':', from);
            const std::string file = from == AString::NPOS ? "?" : head.substr(from, colon - from).toStdString();
            byFile[file].insert(walk::what(entry) + ": " + head);
        }
    }
    const auto allowed = musicDebt();
    for (const auto& [file, errors] : byFile) {
        const size_t n = allowed.contains(file) ? allowed.at(file) : 0;
        if (errors.size() <= n) continue;
        for (const auto& e : errors) ADD_FAILURE() << e << "  [" << file << ": " << errors.size() << " > " << n << " in music_restart_debt.txt]";
    }
    for (const auto& [file, n] : allowed) EXPECT_TRUE(byFile.contains(file)) << "story/tests/debt/music_restart_debt.txt: «" << file << "» passes now: delete its line";
}

namespace {

/// A choice must be set up: the panel the options appear on already has a text box that leads into the decision
/// (a line, a thought, a narration). Options over a fresh panel with no text (an establishing shot, a zoom) come out of
/// nowhere: the player doesn't know that somebody is about to decide something. See docs/MECHANICS.md «Выбор».
AString choiceSetupError(const kn::Director& d) {
    if (d.wait() != kn::Wait::CHOICE) return {};
    // the tic-tac-toe (kn::ticTacToe) and the race (kn::race) are not options over a panel: their page is empty on
    // purpose, the manga page before it (with the setup) stays under the fade
    if (d.choiceStyle().fullScreen()) return {};
    // a gesture with its prompt («Включите чайник», kn::interact) is told what to do by the prompt itself
    if (d.choiceStyle().interact && !d.choiceStyle().prompt.empty()) return {};
    const auto& panels = d.page().panels;
    AString options;
    for (const auto& o : d.options()) options += (options.empty() ? "«" : ", «") + o + "»";
    if (panels.empty()) return "choice " + options + " on an empty page: add a panel with a setup line before it";
    // a silent panel (a picture beside another one) has no bubbles of its own: the text is on the panel before it
    const auto text = std::find_if(panels.rbegin(), panels.rend(), [](const kn::Panel& p) { return !p.silent; });
    const auto& last = text == panels.rend() ? panels.back() : *text;
    const size_t index = text == panels.rend() ? panels.size() - 1 : size_t(panels.rend() - text) - 1;
    // an art-only panel is fine once it had a click of its own (the Director holds it: author 2026-11-15)
    if (last.bubbles.empty() && index >= d.clickedPanels() && !last.checkedByAuthor()) {
        return "choice " + options + " right after a panel without text (" + last.bg +
               "), never clicked on: the options cover it at once";
    }
    return {};
}

}   // namespace

const size_t SETUP_BEAT = walk::add("Story.ChoicesHaveSetupBeat", [] { return kn::ExploreCheck(&choiceSetupError); });

TEST(Story, ChoicesHaveSetupBeat) {
    for (const auto& [entry, r] : walk::reports(SETUP_BEAT)) expectClean(r, walk::what(entry));
}

namespace {

/// Letters and digits only, lowercase: «НЕ НАЗЫВАЙ МЕНЯ ТАК» and «не называй меня так.» are the same line.
std::string speechKey(const AString& s) {
    std::string r;
    const std::string bytes(s.toStdString());
    for (size_t i = 0; i < bytes.size(); ++i) {
        const auto u = static_cast<unsigned char>(bytes[i]);
        if (u == 0xD0 && i + 1 < bytes.size()) {   // Cyrillic capitals by hand: AString::lowercase leaves them
            const auto n = static_cast<unsigned char>(bytes[i + 1]);
            if (n >= 0x90 && n <= 0x9F) { r += char(0xD0); r += char(n + 0x20); ++i; continue; }
            if (n >= 0xA0 && n <= 0xAF) { r += char(0xD1); r += char(n - 0x20); ++i; continue; }
            if (n == 0x81) { r += char(0xD1); r += char(0x91); ++i; continue; }
        }
        if (u == 0xE2 && i + 2 < bytes.size()) { i += 2; continue; }   // — … « » and friends
        if (u == 0xC2 && i + 1 < bytes.size()) { ++i; continue; }
        if (u >= 0x80) r += bytes[i];
        else if (std::isalnum(u)) r += char(std::tolower(u));
    }
    return r;
}

/// A picked option in «quotes» is his line: it must then be on the page, spoken (reader review 2026-11-13: «о. живой»
/// and «вот. узнаю» answered a «НЕ НАЗЫВАЙ МЕНЯ ТАК» nobody saw). Lines that are typed (a chat on a screen) count.
AString choiceSpokenError(const kn::Director& d) {
    static struct {
        uint64_t steps = 0;
        bool pending = false;   // a choice wait was seen; the next click wait tells what was picked
        size_t choices = 0;
        std::string key;        // first letters of the quote still to be seen
        AString option;
        int clicks = 0;
    } st;
    const auto pos = d.position();
    if (pos.steps < st.steps) st = {};   // a new path of the walk
    st.steps = pos.steps;
    if (d.wait() == kn::Wait::CHOICE) {
        AString error;
        if (!st.key.empty()) error = "the picked «" + st.option + "» is never said before the next choice";
        st.key.clear();
        // options over a panel the author checked by eye (Panel::checkedByAuthor): an unsaid pick there is his decision
        st.pending = d.page().panels.empty() || !d.page().panels.back().checkedByAuthor();
        st.choices = pos.choices.size();
        return error;
    }
    if (st.pending && pos.choices.size() > st.choices) {
        st.pending = false;
        st.clicks = 0;
        const auto& text = pos.choices.back().text;
        if (text.startsWith("«")) {
            const auto close = text.find("»");
            const size_t q = AString("«").length();
            st.option = AString(text.substr(q, close == AString::NPOS ? AString::NPOS : close - q));
            st.key = speechKey(st.option).substr(0, 16);
        }
    }
    if (st.key.empty()) return {};
    for (const auto& p : d.page().panels) {
        for (const auto& b : p.bubbles) {
            if (speechKey(b.text).find(st.key) != std::string::npos) { st.key.clear(); return {}; }
        }
        if (p.screen) {
            for (const auto& l : p.screen->lines) {
                if (speechKey(l).find(st.key) != std::string::npos) { st.key.clear(); return {}; }
            }
            // a messenger: his picked line is typed as his own message (screens::invitation::messenger, kn::mine)
            for (const auto& n : p.screen->notifications) {
                if (speechKey(n.text).find(st.key) != std::string::npos) { st.key.clear(); return {}; }
            }
        }
    }
    if (++st.clicks > 8) {
        st.key.clear();
        return "the picked «" + st.option + "» is not said in the 8 clicks after the choice";
    }
    return {};
}

}   // namespace

const size_t CHOICE_SPOKEN = walk::add("Story.PickedQuoteIsSaid", [] { return kn::ExploreCheck(&choiceSpokenError); });

/// Options still never said (the author's hand-made ch1/ch2 chats and the tarot questions): one option text per line.
/// A line for an option that is said now fails too: delete it.
TEST(Story, PickedQuoteIsSaid) {
    const auto entries = debts::entries("unspoken_choices_debt.txt");
    const std::set<std::string> debt(entries.begin(), entries.end());
    std::set<std::string> seen;
    for (const auto& [entry, r] : walk::reports(CHOICE_SPOKEN)) {
        kn::ExploreReport rest = r;
        rest.errors.clear();
        for (const auto& e : r.errors) {
            const auto s = e.toStdString();
            const auto a = s.find("picked «"), b = s.find("» is ");
            const auto option = a == std::string::npos || b == std::string::npos ? s : s.substr(a + std::string("picked «").size(), b - a - std::string("picked «").size());
            if (debt.count(option)) seen.insert(option);
            else rest.errors.push_back(e);
        }
        expectClean(rest, walk::what(entry));
    }
    for (const auto& d : debt) EXPECT_TRUE(seen.count(d)) << "«" << d << "» is said now: delete it from unspoken_choices_debt.txt";
}
