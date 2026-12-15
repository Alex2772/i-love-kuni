// A side girl the player let go stays gone: no warm friend later on, no scene that needs what never happened (the owner,
// 2026-12-06: «Яра почти не взаимодействует… если тот скипнул кликеры; то же самое с Никой… нет грубых стыков»).
// - Yara: he went to the workshop but never talked to her (in the phone to Nika, or «соц. неловкость» not beaten,
//   02_world/02_workshop/Yara.cpp). From chapter 11 on she neither speaks, nor writes, nor is named: no gym, no garage call,
//   no Friday, no Irina's «это тебя Яра так учит?» (08_hood/Hood.cpp), no fate in the epilogue.
// - Nika: after her «ладно, я поняла» (05_beforeparty/05_one_shirt/Nika.cpp, no «приезжай») she does not write or speak
//   again; what became of her he learns from her stories (99_endings/Epilogues.cpp).
// - A cold Yara (owner, 2026-12-06): they talked at the workshop, but papikBondToYara < Thresholds::yaraCall (beforeparty::yara_garage::YaraQuiet,
//   !yaraCalls). She has no reason to write to him and he none to write to her: no garage call in chapter 11, no gym offer,
//   no Friday «позвать Яру», no Remember. From chapter 11 on she neither speaks nor writes; she may be named only in the
//   neutral mentions of QUIET_MENTIONS (deeds that did happen: the paint shop lesson of chapter 7, his talk to her).
// Staying home from the workshop altogether is AirbrushTest.cpp.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "infra/SharedWalk.h"

#include <array>
#include <memory>

namespace {

/// How often the checks below were on a dropped road at all: a check that never is proves nothing.
struct Seen {
    size_t yaraMissed = 0;   // steps on a walk that let Yara pass
    size_t nikaQuiet = 0;    // steps after her «ладно, я поняла»
    size_t yaraCold = 0;     // steps of chapter 11 and later on a cold Yara's road
};
auto seen = std::make_shared<Seen>();

/// Her name in any case (not «ярко», «ярость»).
bool namesYara(const AString& text) {
    for (const char* form : { "Яра", "Яру", "Яре", "Ярой", "Яры" }) {
        if (text.contains(form)) return true;
    }
    return false;
}

/// The acts after the workshop week: chapter 11 on (Panel::origin is the path under story/src/story).
constexpr std::array LATER_ACTS = { "story/src/story/05_beforeparty/", "story/src/story/06_finale/", "story/src/story/99_endings/" };

bool later(const AString& origin) {
    for (const auto* act : LATER_ACTS) {
        if (origin.contains(act)) return true;
    }
    return false;
}

/// Did this walk let Yara pass at the workshop: «…в телефон к Нике» at once, or «всё-таки заговорить» and the clicker
/// that follows not won.
bool missedYara(const kn::Director& d) {
    if (d.pages().empty()) return false;
    bool fighting = false;
    for (const auto& c : d.pages().back().start.choices) {
        if (c.text == "Кивнуть и в телефон к Нике" || c.text == "…не. в телефон к Нике") return true;
        if (c.text == "всё-таки заговорить") {
            fighting = true;
            continue;
        }
        if (fighting && c.text.startsWith("Кликер: ")) return c.text != "Кликер: победа";
    }
    return false;
}

kn::ExploreCheck yaraGone() {
    return [](const kn::Director& d) -> AString {
        if (!missedYara(d)) return {};
        ++seen->yaraMissed;
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) {
                if (!later(b.origin)) continue;
                if (b.speaker == "yara") return "he never talked to Yara at the workshop, yet she speaks: «" + b.text + "» (" + b.origin + ")";
                if (namesYara(b.text)) return "he never talked to Yara at the workshop, yet she is named: «" + b.text + "» (" + b.origin + ")";
            }
            if (!p.screen || !later(p.origin)) continue;
            for (const auto& n : p.screen->notifications) {
                if (n.from == "Яра" || namesYara(n.text)) return "he never talked to Yara at the workshop, yet she writes: «" + n.text + "» (" + p.origin + ")";
            }
        }
        return {};
    };
}

/// The roads of a cold Yara (beforeparty::yara_garage::YaraQuiet: talked at the workshop, the bond below yaraCall), from chapter 11 on.
constexpr std::array COLD_YARA_ROADS = { "route_yara_quiet", "route_jump_nika_workshop", "c7_friday_yara_quiet" };

bool coldYaraRoad(const AString& entry) {
    for (const auto* road : COLD_YARA_ROADS) {
        if (entry == road) return true;
    }
    return false;
}

/// Where a cold Yara may still be named, and only by others: what did happen on her road.
struct Mention {
    const char* file;   // under story/src/story/
    const char* text;
};
constexpr std::array QUIET_MENTIONS = {
    // Irina at the hood: «потом не поправишь» is Yara's word from the paint shop (02_world/04_care/YaraShop.cpp), which he
    // went to on this road; nothing says they still talk
    Mention { "05_beforeparty/08_hood/Hood.cpp", "…это тебя Яра так учит?" },
    Mention { "05_beforeparty/08_hood/Hood.cpp", "Яра." },
    // «одиночество» on the move route quotes his own deed of the workshop day, not her
    Mention { "05_beforeparty/10_not_two_days/MoscowRelocation.cpp", "ты же пересилил себя, чтобы заговорить с Ярой." },
};

bool quietMention(const AString& origin, const AString& text) {
    for (const auto& m : QUIET_MENTIONS) {
        if (origin.contains(m.file) && text == m.text) return true;
    }
    return false;
}

kn::ExploreCheck coldYaraGone() {
    return [](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) {
                if (!later(b.origin)) continue;
                ++seen->yaraCold;
                if (b.speaker == "yara") return "a cold Yara speaks after chapter 11: «" + b.text + "» (" + b.origin + ")";
                if (namesYara(b.text) && !quietMention(b.origin, b.text))
                    return "a cold Yara is named after chapter 11 (not in QUIET_MENTIONS): «" + b.text + "» (" + b.origin + ")";
            }
            if (!p.screen || !later(p.origin)) continue;
            for (const auto& n : p.screen->notifications) {
                if (n.from == "Яра" || namesYara(n.from)) return "a cold Yara writes after chapter 11: «" + n.text + "» (" + p.origin + ")";
                if (namesYara(n.text)) return "a cold Yara is named on a screen after chapter 11: «" + n.text + "» (" + p.origin + ")";
            }
        }
        return {};
    };
}

/// Nika's last word on the road where she was never asked over: her «ладно, я поняла» on his phone.
bool nikaGivesUp(const kn::Page& page) {
    for (const auto& p : page.panels) {
        if (!p.screen) continue;
        for (const auto& n : p.screen->notifications) {
            if (n.from == "Ника" && n.text == "ладно, я поняла") return true;
        }
    }
    return false;
}

kn::ExploreCheck nikaGone() {
    struct Road {
        size_t pages = 0;
        size_t gaveUpAt = 0;   // the page count when her «ладно, я поняла» was shown; 0: not on this walk
    };
    return [road = Road {}](const kn::Director& d) mutable -> AString {
        const auto pages = d.pages().size();
        if (pages < road.pages) road = {};   // a new walk
        road.pages = pages;
        if (!road.gaveUpAt && nikaGivesUp(d.page())) road.gaveUpAt = pages;
        if (!road.gaveUpAt || pages == road.gaveUpAt) return {};
        ++seen->nikaQuiet;
        for (const auto& p : d.page().panels) {
            for (const auto& b : p.bubbles) {
                if (b.speaker == "nika") return "after «ладно, я поняла» Nika speaks again: «" + b.text + "» (" + b.origin + ")";
            }
            if (!p.screen) continue;
            for (const auto& n : p.screen->notifications) {
                if (n.from == "Ника") return "after «ладно, я поняла» Nika writes again: «" + n.text + "» (" + p.origin + ")";
            }
        }
        return {};
    };
}

const size_t YARA = walk::add("SideCastDrop.YaraMissedAtTheWorkshopStaysGone", yaraGone, walk::startOnly);
const size_t NIKA = walk::add("SideCastDrop.NikaWhoGaveUpStaysQuiet", nikaGone);
const size_t COLD_YARA = walk::add("SideCastDrop.ColdYaraStaysOutOfHisStory", coldYaraGone, coldYaraRoad);

}   // namespace

/// story::start(): on every walk that let Yara pass at the workshop she is not in chapters 11 and later.
TEST(SideCastDrop, YaraMissedAtTheWorkshopStaysGone) {
    for (const auto& e : walk::reports(YARA).front().second.errors) ADD_FAILURE() << e;
    EXPECT_GT(seen->yaraMissed, 0u) << "no walk let Yara pass at the workshop: the choice in 02_world/02_workshop/Yara.cpp is gone";
}

/// story::start() and the sandboxes (route_paw is the road with no «приезжай»): after «ладно, я поняла» Nika is quiet.
TEST(SideCastDrop, NikaWhoGaveUpStaysQuiet) {
    for (const auto& [entry, report] : walk::reports(NIKA)) {
        for (const auto& e : report.errors) ADD_FAILURE() << walk::what(entry) << ": " << e;
    }
    EXPECT_GT(seen->nikaQuiet, 0u) << "no walk went on after Nika's «ладно, я поняла» (05_beforeparty/05_one_shirt/Nika.cpp)";
}

/// The cold Yara's roads (COLD_YARA_ROADS): from chapter 11 on she neither speaks nor writes, and only the mentions of
/// QUIET_MENTIONS name her.
TEST(SideCastDrop, ColdYaraStaysOutOfHisStory) {
    const auto& reports = walk::reports(COLD_YARA);
    EXPECT_EQ(reports.size(), COLD_YARA_ROADS.size()) << "a road of COLD_YARA_ROADS is not a sandbox any more";
    for (const auto& [entry, report] : reports) {
        for (const auto& e : report.errors) ADD_FAILURE() << walk::what(entry) << ": " << e;
    }
    EXPECT_GT(seen->yaraCold, 0u) << "no step of chapter 11 or later on a cold Yara's road";
}
