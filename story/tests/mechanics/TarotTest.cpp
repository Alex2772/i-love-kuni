// The tarot minigame (docs/art/tarot.md, story/tarot/). What these tests keep (each is a class of bug):
//  - the cards are real randomness but the save stays deterministic: a position taken in the middle of a reading replays
//    to the same cards even if the RNG would now give different ones;
//  - the first minigame of a playthrough cannot be skipped, the next ones can;
//  - the minigame's pages are flagged, so `--dump` and the history log leave them out;
//  - every card, upright and reversed, has a short text and a readable face.
#include <gtest/gtest.h>

#include <AUI/Common/AVector.h>
#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/tarot/Deck.h>
#include <story/tarot/Scenes.h>

#include <algorithm>
#include <functional>
#include <set>

namespace {

using Picker = std::function<size_t(const std::vector<AString>&)>;

struct Seen {
    std::vector<AString> titles;               // the faces shown, in order
    std::vector<std::vector<AString>> choices; // the options of every choice
    std::vector<AString> texts;                // every text box
    bool cardOutsideMinigame = false;
    bool minigamePageSeen = false;
    bool firstPageIsMinigame = false;
    kn::Position positionAtSecondFace;
    bool haveSecondFace = false;
    std::vector<AString> speakers;             // the speaker of every text box
    std::vector<AString> unlocks;              // kn::unlock() calls
    std::vector<kn::ChoiceStyle> styles;       // the style of every choice
    kn::Wait last = kn::Wait::NONE;            // how the walk ended
    size_t verdictPageCards = 0;               // the page with «вердикт: …»: its card faces (closed backs are not faces)
    size_t verdictPagePanels = 0;              // and all its card panels, open or not
    std::vector<AString> verdictPageTexts;     // and its boxes
};

/// Walks the sandbox to the end, `pick` takes the options of a choice and returns the index to take.
Seen walk(kn::Director& d, const kn::Director::Entry& entry, const Picker& pick) {
    Seen seen;
    auto r = d.start(entry);
    bool first = true;
    for (uint64_t steps = 0; steps < 100000; ++steps) {
        seen.unlocks.insert(seen.unlocks.end(), r.unlocks.begin(), r.unlocks.end());
        seen.last = r.wait;
        if (r.wait == kn::Wait::CLICK) {
            const auto& page = d.page();
            if (first) seen.firstPageIsMinigame = page.minigame;
            first = false;
            seen.minigamePageSeen |= page.minigame;
            for (const auto& p : page.panels) {
                if (p.screen && p.screen->kind == kn::ScreenKind::CARD) {
                    if (!page.minigame) seen.cardOutsideMinigame = true;
                    // a page shows every card opened so far: a title counts when it first appears
                    if (std::find(seen.titles.begin(), seen.titles.end(), p.screen->title) == seen.titles.end()) {
                        seen.titles.push_back(p.screen->title);
                    }
                    if (seen.titles.size() == 2 && !seen.haveSecondFace) {
                        seen.haveSecondFace = true;
                        seen.positionAtSecondFace = d.position();
                    }
                }
                for (const auto& b : p.bubbles) {
                    seen.texts.push_back(b.text);
                    seen.speakers.push_back(b.speaker);
                }
            }
            bool verdict = false;
            for (const auto& p : page.panels) {
                for (const auto& b : p.bubbles) verdict |= b.text.startsWith("вердикт: ");
            }
            if (verdict) {
                seen.verdictPageCards = 0;
                seen.verdictPagePanels = 0;
                seen.verdictPageTexts.clear();
                for (const auto& p : page.panels) {
                    seen.verdictPageCards += p.screen && p.screen->kind == kn::ScreenKind::CARD;
                    seen.verdictPagePanels += p.silent;
                    for (const auto& b : p.bubbles) seen.verdictPageTexts.push_back(b.text);
                }
            }
            r = d.advance();
        } else if (r.wait == kn::Wait::CHOICE) {
            seen.choices.push_back(r.options);
            seen.styles.push_back(d.choiceStyle());
            r = d.choose(pick(r.options));
        } else {
            break;
        }
    }
    return seen;
}

kn::Director::Entry sandbox(const AString& name) {
    auto it = kn::sandboxes().find(name);
    EXPECT_TRUE(it != kn::sandboxes().end()) << "no sandbox " << name;
    return it->second;
}

/// Characters, not bytes (the text is UTF-8).
size_t chars(const AString& s) {
    size_t n = 0;
    for (unsigned char c : s.toStdString()) n += (c & 0xC0) != 0x80;
    return n;
}

/// «На сегодня хватит раскладов» when it is offered (one reading), the first option otherwise.
size_t firstOption(const std::vector<AString>& options) {
    for (size_t i = 0; i < options.size(); ++i) {
        if (options[i] == "На сегодня хватит раскладов") return i;
    }
    return 0;
}

size_t spreadOrFirst(const std::vector<AString>& options, const char* wanted) {
    for (size_t i = 0; i < options.size(); ++i) {
        if (options[i] == wanted) return i;
    }
    return firstOption(options);
}

/// Every card on both sides.
AVector<story::tarot::Drawn> everyDrawn() {
    AVector<story::tarot::Drawn> all;
    for (size_t c = 0; c < story::tarot::CARDS; ++c) {
        for (const bool reversed : { false, true }) all.push_back({ .index = c, .reversed = reversed });
    }
    return all;
}

/// Every question the player can put, without the horizon (it does not change the wording): the spoken ones the menu
/// offers for each area, then the one in his head.
AVector<story::tarot::Question> everyQuestion() {
    using namespace story::tarot;
    AVector<Question> all;
    for (size_t area = 0; area < AREAS; ++area) {
        for (size_t focus = 0; focus < focusesOf(Area(area)); ++focus) {
            all.push_back(Spoken { .area = Area(area), .focus = Focus(focus), .horizon = Horizon::MONTH });
        }
    }
    all.push_back(InHisHead {});
    return all;
}

/// The sandboxes whose name says tarot (the old chapter 4 and 5 readings are gone, only these two remain).
std::set<AString> sandboxesWithTarot() {
    std::set<AString> names;
    for (const auto& [name, fn] : kn::sandboxes()) {
        if (name.contains("tarot")) names.insert(name);
    }
    return names;
}

}   // namespace

TEST(Tarot, SandboxesAreClean) {
    for (const char* name : { "tarot_first", "tarot_menu" }) {
        auto report = kn::exploreCoverage(sandbox(name));
        EXPECT_TRUE(report.errors.empty()) << name << ": " << (report.errors.empty() ? "" : report.errors.front());
        EXPECT_EQ(report.truncated, 0u);
    }
}

/// The menu reading opens with a new line from Kuni each time: a hundred of them, all different, short enough for the
/// bubble, and the roll really picks the line it names (the first draw of the sandbox is the greeting).
TEST(Tarot, MenuGreetingIsRolledFromAHundredLines) {
    const auto lines = story::tarotMenuGreetings();
    ASSERT_EQ(lines.size(), 100u);
    std::set<AString> unique;
    for (AStringView line : lines) {
        EXPECT_TRUE(unique.insert(line).second) << "repeated: " << line;
        EXPECT_LE(chars(line), 75u) << line;
    }
    for (uint32_t i = 0; i < lines.size(); ++i) {
        kn::Director d;
        uint32_t call = 0;
        d.setDrawSource([&](uint32_t) { return call++ == 0 ? i : 0u; });
        const auto seen = walk(d, sandbox("tarot_menu"), [](const std::vector<AString>& o) { return spreadOrFirst(o, "Да или нет"); });
        EXPECT_TRUE(std::find(seen.texts.begin(), seen.texts.end(), AString(lines[i])) != seen.texts.end()) << lines[i];
        EXPECT_EQ(seen.last, kn::Wait::MENU) << lines[i];
    }
}

TEST(Tarot, MenuSandboxIsClean) {
    auto report = kn::exploreCoverage(sandbox("tarot_menu"));
    EXPECT_TRUE(report.errors.empty()) << (report.errors.empty() ? "" : report.errors.front());
    EXPECT_EQ(report.truncated, 0u);
    EXPECT_EQ(report.fellOffEnd, 0u);   // it ends with toMenu(), not by falling off the end
}

/// «Расклад от Куни» from the main menu: no Papik at all, exactly one reading, no skip and no «ещё расклад», and it ends
/// by going back to the menu (no ending card, nothing unlocked by it).
TEST(Tarot, MenuReadingIsSoloOneSpreadAndEndsInTheMenu) {
    for (const char* spread : { "Три карты", "Пять карт", "Да или нет" }) {
        kn::Director d;
        const auto seen = walk(d, sandbox("tarot_menu"), [&](const std::vector<AString>& o) { return spreadOrFirst(o, spread); });
        EXPECT_EQ(seen.last, kn::Wait::MENU) << spread;
        for (size_t i = 0; i < seen.speakers.size(); ++i) {
            EXPECT_NE(seen.speakers[i], "papik") << spread << ": " << seen.texts[i];
        }
        EXPECT_TRUE(seen.unlocks.empty());
        for (const auto& options : seen.choices) {
            for (const auto& o : options) {
                EXPECT_NE(o, "Не сейчас (убрать карты)");
                EXPECT_NE(o, "Круто, давай ещё расклад");
            }
        }
        // one spread: three cards at most the first time the area is asked, so «ещё расклад» is never even offered
        const size_t expectedCards = std::string(spread) == "Три карты" ? 3 : std::string(spread) == "Пять карт" ? 5 : 1;
        EXPECT_EQ(seen.titles.size(), expectedCards) << spread;
    }
}

/// The message after the first reading of the story: one button «ОК» (no yes/no), in the player's own style, and the menu
/// entry is opened; every choice of the minigame is the player's voice too (Windows 95 buttons).
TEST(Tarot, StoryReadingTellsAboutTheMenuEntryWithASingleOk) {
    kn::Director d;
    std::vector<std::vector<AString>> messages;
    const auto seen = walk(d, sandbox("tarot_first"), [&](const std::vector<AString>& o) {
        if (o.size() == 1) messages.push_back(o);
        return firstOption(o);
    });
    EXPECT_EQ(seen.unlocks, (std::vector<AString> { "tarot" }));
    ASSERT_EQ(messages.size(), 1u);
    EXPECT_EQ(messages[0], (std::vector<AString> { "ОК" }));
    ASSERT_EQ(seen.choices.size(), seen.styles.size());
    for (size_t i = 0; i < seen.styles.size(); ++i) {
        EXPECT_EQ(seen.styles[i].from, kn::ChoiceFrom::PLAYER) << "choice " << i;
        if (seen.choices[i].size() == 1) {
            EXPECT_TRUE(seen.styles[i].prompt.contains("главном меню"));
        } else {
            EXPECT_TRUE(seen.styles[i].prompt.empty());   // plain buttons, no window
        }
    }
}

/// The history log folds the minigame into one «Расклад таро (Игрок)» card: its pages are flagged and named, in one
/// unbroken run, and the pages around it are not.
TEST(Tarot, HistoryGetsOneNamedRunOfMinigamePages) {
    kn::Director d;
    walk(d, sandbox("tarot_first"), [](const std::vector<AString>& o) { return firstOption(o); });
    const auto& pages = d.pages();
    size_t first = pages.size(), last = 0, count = 0;
    for (size_t i = 0; i < pages.size(); ++i) {
        if (!pages[i].minigame) {
            EXPECT_TRUE(pages[i].minigameTitle.empty());
            continue;
        }
        EXPECT_EQ(pages[i].minigameTitle, "Расклад таро") << "page " << i + 1;
        first = std::min(first, i);
        last = std::max(last, i);
        ++count;
    }
    ASSERT_GT(count, 0u);
    EXPECT_EQ(last - first + 1, count) << "the minigame pages must be one unbroken run";
    EXPECT_GT(first, 0u);   // the setup beat before it is a page of the story
}

TEST(Tarot, EveryCardInBothPositionsReads) {
    const auto& cards = story::tarot::deck();
    ASSERT_EQ(cards.size(), 22u);
    for (size_t c = 0; c < cards.size(); ++c) {
        for (unsigned reversed = 0; reversed < 2; ++reversed) {
            kn::Director d;
            // the yes/no spread: the first roll is the card out of 22, the second its side
            unsigned call = 0;
            d.setDrawSource([&](uint32_t) { return call++ == 0 ? uint32_t(c) : reversed; });
            auto seen = walk(d, sandbox("tarot_first"), [](const std::vector<AString>& o) { return spreadOrFirst(o, "Да или нет"); });
            ASSERT_EQ(seen.titles.size(), 1u) << cards[c].name;
            EXPECT_EQ(seen.titles[0], AString(cards[c].name));
            for (const auto& t : seen.texts) {
                EXPECT_LE(chars(t), 120u) << cards[c].name << ": «" << t << "» is longer than a box";
            }
        }
    }
}

TEST(Tarot, DeckTextsAreShortAndDistinct) {
    std::set<AString> names;
    for (const auto& c : story::tarot::deck()) {
        EXPECT_TRUE(names.insert(c.name).second) << c.name << " twice";
        EXPECT_LE(chars(c.upright), 120u) << c.name;
        EXPECT_LE(chars(c.reversed), 120u) << c.name;
        EXPECT_FALSE(AString(c.keywords[0]).empty());
    }
    for (const auto& question : everyQuestion()) {
        for (int v = 0; v < 3; ++v) {
            const AString fit = story::tarot::fitOf(question, story::tarot::Verdict(v));
            EXPECT_FALSE(fit.empty());
            EXPECT_LE(chars(fit), 100u) << fit;
        }
    }
}

TEST(Tarot, LoadingMidReadingKeepsTheCards) {
    // live: the cards come from a counter that keeps changing
    unsigned counter = 3;
    kn::Director live;
    live.setDrawSource([&](uint32_t n) { return counter++ % n; });
    auto seen = walk(live, sandbox("tarot_first"), [](const std::vector<AString>& o) { return spreadOrFirst(o, "Три карты"); });
    ASSERT_GE(seen.titles.size(), 3u);
    ASSERT_TRUE(seen.haveSecondFace);

    // replay: a source that would give different cards; the save must win
    kn::Director loaded;
    loaded.setDrawSource([](uint32_t) { return 0u; });
    auto pos = seen.positionAtSecondFace;
    loaded.start(sandbox("tarot_first"), &pos);
    EXPECT_FALSE(loaded.replayDiverged());
    std::set<AString> shown;   // the cards lying face up on the loaded page
    for (const auto& p : loaded.page().panels) {
        if (p.screen && p.screen->kind == kn::ScreenKind::CARD) shown.insert(p.screen->title);
    }
    EXPECT_EQ(shown, (std::set<AString> { seen.titles[0], seen.titles[1] }));
    EXPECT_EQ(loaded.position(), pos);
}

/// The story has one reading and it cannot be skipped: no «Не сейчас» anywhere, and no other chapter lays the cards.
TEST(Tarot, TheOnlyStoryReadingCannotBeSkipped) {
    kn::Director d;
    auto seen = walk(d, sandbox("tarot_first"), firstOption);
    for (const auto& options : seen.choices) {
        for (const auto& o : options) EXPECT_FALSE(o.startsWith("Не сейчас"));
    }
    EXPECT_EQ(sandboxesWithTarot(), (std::set<AString> { "tarot_first", "tarot_menu" }));
}

TEST(Tarot, PagesAreFlaggedForDump) {
    kn::Director d;
    auto seen = walk(d, sandbox("tarot_first"), firstOption);
    EXPECT_TRUE(seen.minigamePageSeen);
    EXPECT_FALSE(seen.cardOutsideMinigame) << "a card page without the minigame flag would end up in --dump";
    EXPECT_FALSE(seen.firstPageIsMinigame) << "the set-up beats before the minigame are story, they stay in the dump";
}

TEST(Tarot, OpenedCardsStayFaceUp) {
    // on the page of the n-th card, n cards lie face up (the screens), the rest face down
    for (const char* spread : { "Три карты", "Пять карт", "Да или нет" }) {
        kn::Director d;
        std::vector<size_t> faces;   // CARD screens on each page that shows some
        size_t onPage = 0;           // the most of them on the page being read: the Director reveals a page row by row
        size_t panelsBefore = 0;     // panels only grow within a page, so fewer of them = the next page
        const auto closePage = [&] {
            if (onPage && (faces.empty() || faces.back() != onPage)) faces.push_back(onPage);   // a card has two pages with the same spread
            onPage = 0;
        };
        auto r = d.start(sandbox("tarot_first"));
        for (uint64_t steps = 0; steps < 100000 && r.wait != kn::Wait::NONE; ++steps) {
            if (r.wait == kn::Wait::CLICK) {
                const auto& panels = d.page().panels;
                if (panels.size() < panelsBefore) closePage();
                panelsBefore = panels.size();
                size_t n = 0;
                for (const auto& p : panels) n += p.screen && p.screen->kind == kn::ScreenKind::CARD;
                onPage = std::max(onPage, n);
                r = d.advance();
            } else if (r.wait == kn::Wait::CHOICE) {
                r = d.choose(spreadOrFirst(r.options, spread));
            } else {
                break;
            }
        }
        closePage();
        const size_t expected = std::string(spread) == "Три карты" ? 3 : std::string(spread) == "Пять карт" ? 5 : 1;
        ASSERT_FALSE(faces.empty()) << spread;
        std::string got;
        for (auto f : faces) got += std::to_string(f) + " ";
        for (size_t i = 0; i < expected; ++i) EXPECT_EQ(faces[i], i + 1) << spread << ": card " << i + 1 << " (face-up counts by page: " << got << ")";
    }
}

TEST(Tarot, ReadingsRepeatThreeTimesWithAJokeOnTheThird) {
    kn::Director d;
    size_t offers = 0;
    auto seen = walk(d, sandbox("tarot_first"), [&](const std::vector<AString>& o) {
        for (size_t i = 0; i < o.size(); ++i) {
            if (o[i] == "Круто, давай ещё расклад") {
                ++offers;
                return i;
            }
        }
        return size_t(0);
    });
    EXPECT_EQ(offers, 2u) << "the third reading is the last, no offer after it";
    size_t areas = 0;
    bool money = false, shiza = false;
    for (const auto& options : seen.choices) areas += std::find(options.begin(), options.end(), "Здоровье и самочувствие") != options.end();
    for (const auto& t : seen.texts) {
        money |= t.contains("деньги берут");
        shiza |= t.contains("шиза");
    }
    EXPECT_EQ(areas, 3u);
    EXPECT_TRUE(money) << "Kuni jokes about money on the third round";
    EXPECT_TRUE(shiza) << "the way out of the scene";
}

TEST(Tarot, LoveOffersBothHeAndShe) {
    kn::Director d;
    auto seen = walk(d, sandbox("tarot_first"), [](const std::vector<AString>& o) {
        for (size_t i = 0; i < o.size(); ++i) {
            if (o[i] == "Отношения") return i;
        }
        return firstOption(o);
    });
    bool he = false, she = false;
    for (const auto& options : seen.choices) {
        for (const auto& o : options) {
            he |= o == "«А он меня любит?»";
            she |= o == "«А она меня любит?»";
        }
    }
    EXPECT_TRUE(he);
    EXPECT_TRUE(she);
}

TEST(Tarot, AnAskedAreaIsClosedInTheNextReading) {
    kn::Director d;
    std::vector<AString> taken;   // the areas the player took, in order
    std::vector<std::vector<AString>> offered;
    auto seen = walk(d, sandbox("tarot_first"), [&](const std::vector<AString>& o) {
        for (size_t i = 0; i < o.size(); ++i) {
            if (o[i] == "Круто, давай ещё расклад") return i;
        }
        if (std::find(o.begin(), o.end(), "Здоровье и самочувствие") != o.end()) {
            offered.push_back(o);
            taken.push_back(o.front());   // always the first one still open
            return size_t(0);
        }
        return firstOption(o);
    });
    ASSERT_EQ(taken.size(), 3u);
    EXPECT_EQ(std::set<AString>(taken.begin(), taken.end()).size(), 3u) << "the same area twice means the same question";
    for (size_t i = 1; i < offered.size(); ++i) {
        for (size_t k = 0; k < i; ++k) {
            EXPECT_TRUE(std::find(offered[i].begin(), offered[i].end(), taken[k]) == offered[i].end())
                << "«" << taken[k] << "» is offered again in reading " << i + 1;
        }
    }
}

TEST(Tarot, MajorArcanaIsSaidOncePerReading) {
    kn::Director d;
    auto seen = walk(d, sandbox("tarot_first"), [](const std::vector<AString>& o) { return spreadOrFirst(o, "Пять карт"); });
    std::set<AString> boxes(seen.texts.begin(), seen.texts.end());   // a page repeats its boxes on every click
    size_t mentions = 0;
    for (const auto& t : boxes) mentions += t.contains("аркан");
    EXPECT_EQ(mentions, 1u) << "«сильные карты» once per reading, not before each of the five";
}

TEST(Tarot, EveryCombinationHasAHedgedHypothesis) {
    // 22 cards x 2 positions x 5 areas x 2 kinds, by hand: the third box that depends on the question
    using namespace story::tarot;
    constexpr auto HEDGES = std::to_array<AStringView>({ "возможно", "может", "похоже", "не исключено", "вероятно", "наверное", "скорее" });
    std::set<AString> all;
    for (const Drawn& d : everyDrawn()) {
        for (size_t area = 0; area < AREAS; ++area) {
            for (const Wants wants : { Wants::STATE, Wants::STEP }) {
                const AString text = interpretationOf(d, Area(area), wants);
                const AString where = d.title() + " " + AString::number(area) + (wants == Wants::STEP ? " step" : " state");
                ASSERT_FALSE(text.empty()) << where;
                EXPECT_LE(chars(text), 120u) << where << ": «" << text << "»";
                bool hedged = false;
                for (AStringView h : HEDGES) hedged |= text.lowercase().contains(h);
                EXPECT_TRUE(hedged) << where << ": no hedge in «" << text << "», it is a hypothesis, not a verdict";
                EXPECT_TRUE(all.insert(text).second) << where << ": «" << text << "» is not unique";
            }
        }
    }
    EXPECT_EQ(all.size(), CARDS * 2 * AREAS * 2);
}

TEST(Tarot, TheThirdBoxFollowsTheQuestionAndThePlayerPicksAHit) {
    kn::Director d;
    bool offered = false;
    bool none = false;
    auto seen = walk(d, sandbox("tarot_first"), [&](const std::vector<AString>& o) {
        if (std::find(o.begin(), o.end(), "Ни одна не подошла") != o.end()) {
            offered = true;
            none = o.size() == 4;   // three cards and «none of them»
        }
        return firstOption(o);
    });
    EXPECT_TRUE(offered) << "the player has to lay the cards on himself: a choice after the cards";
    EXPECT_TRUE(none);
    bool verdict = false;
    for (const auto& t : seen.verdictPageTexts) verdict |= t.startsWith("вердикт: «");
    EXPECT_TRUE(verdict) << "the picked card is named in the verdict";
}

// The last screen of a reading is the one the player screenshots: his question, every card that fell, and the verdict.
TEST(Tarot, TheLastScreenHoldsTheQuestionTheCardsAndTheVerdict) {
    struct Case {
        const char* spread;
        size_t cards;
        bool none;   // «Ни одна не подошла»
    };
    for (const Case c : { Case { "Три карты", 3, false }, Case { "Пять карт", 5, true }, Case { "Да или нет", 1, false } }) {
        for (const char* area : { "Работа", "Я озвучу вопрос у себя в голове" }) {
            kn::Director d;
            AString asked;
            auto seen = walk(d, sandbox("tarot_menu"), [&](const std::vector<AString>& o) {
                if (std::find(o.begin(), o.end(), "Ни одна не подошла") != o.end()) return c.none ? o.size() - 1 : 0;
                if (std::find(o.begin(), o.end(), area) != o.end()) return size_t(std::find(o.begin(), o.end(), area) - o.begin());
                return spreadOrFirst(o, c.spread);
            });
            const AString where = AString(c.spread) + " / " + area;
            EXPECT_EQ(seen.verdictPageCards, c.cards) << where << ": every card face up on the last screen";
            EXPECT_EQ(seen.verdictPagePanels, c.cards) << where;
            ASSERT_EQ(seen.verdictPageTexts.size(), 4u) << where << ": the question, the verdict (where + what), the mood";
            const bool voice = AString(area).contains("в голове");
            if (voice) EXPECT_TRUE(seen.verdictPageTexts[0].contains("в голове")) << where;
            else EXPECT_TRUE(seen.verdictPageTexts[0].startsWith("твой вопрос: «Что ")) << where << ": «" << seen.verdictPageTexts[0] << "»";
            EXPECT_TRUE(seen.verdictPageTexts[1].startsWith(c.none ? "вердикт: ни одна" : "вердикт: «")) << where << ": «" << seen.verdictPageTexts[1] << "»";
            EXPECT_FALSE(seen.verdictPageTexts[2].empty()) << where;
            EXPECT_TRUE(seen.verdictPageTexts[3].startsWith("так что ")) << where;
        }
    }
}

TEST(Tarot, EveryVerdictIsWrittenByHand) {
    // 22 cards x 2 positions x 23 formulations: the card he picked, read against the question as he asked it
    using namespace story::tarot;
    std::set<AString> earlier;   // what was already said in the reading: the card itself and its third box
    for (const Drawn& d : everyDrawn()) {
        earlier.insert(d.text());
        for (size_t area = 0; area < AREAS; ++area) {
            for (const Wants wants : { Wants::STATE, Wants::STEP }) earlier.insert(interpretationOf(d, Area(area), wants));
        }
    }
    const auto questions = everyQuestion();
    ASSERT_EQ(questions.size(), FORMULATIONS);
    std::set<AString> all;
    for (const Drawn& d : everyDrawn()) {
        for (const auto& question : questions) {
            const AString text = hitOf(d, question);
            const AString where = d.title() + " " + AString::number(formulationOf(question));
            EXPECT_GE(chars(text), 40u) << where << ": «" << text << "»";
            EXPECT_LE(chars(text), 100u) << where << ": «" << text << "»";
            EXPECT_FALSE(earlier.contains(text)) << where << ": «" << text << "» was said earlier in the reading";
            EXPECT_TRUE(all.insert(text).second) << where << ": «" << text << "» is not unique";
        }
    }
    EXPECT_EQ(all.size(), CARDS * 2 * FORMULATIONS);
    std::set<AString> misses;
    for (const auto& question : questions) {
        EXPECT_FALSE(missOf(question).empty()) << formulationOf(question);
        misses.insert(missOf(question));
    }
    EXPECT_EQ(misses.size(), FORMULATIONS);
}

TEST(Tarot, EveryQuestionHasItsOwnFormulation) {
    using namespace story::tarot;
    std::set<size_t> seen;
    for (const auto& question : everyQuestion()) EXPECT_TRUE(seen.insert(formulationOf(question)).second);
    EXPECT_EQ(seen.size(), FORMULATIONS);
    EXPECT_EQ(FORMULATIONS, 23u);   // 4 areas x 4, love x 6, in his head
    EXPECT_EQ(*seen.rbegin(), FORMULATIONS - 1);
}
