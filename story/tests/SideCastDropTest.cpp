// A side girl the player let go stays gone: no warm friend later on, no scene that needs what never happened (the owner,
// 2026-12-06: «Яра почти не взаимодействует… если тот скипнул кликеры; то же самое с Никой… нет грубых стыков»).
// - Yara: he went to the workshop but never talked to her (in the phone to Nika, or «соц. неловкость» not beaten,
//   02_world/02_workshop/Yara.cpp). From chapter 11 on she neither speaks, nor writes, nor is named: no gym, no garage call,
//   no Friday, no Irina's «это тебя Яра так учит?» (08_hood/Hood.cpp), no fate in the epilogue.
// - Nika: after her «ладно, я поняла» (05_beforeparty/05_one_shirt/Nika.cpp, no «приезжай») she does not write or speak
//   again; what became of her he learns from her stories (99_endings/Epilogues.cpp).
// Staying home from the workshop altogether is AirbrushTest.cpp.
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "SharedWalk.h"

#include <array>
#include <memory>

namespace {

/// How often the checks below were on a dropped road at all: a check that never is proves nothing.
struct Seen {
    size_t yaraMissed = 0;   // steps on a walk that let Yara pass
    size_t nikaQuiet = 0;    // steps after her «ладно, я поняла»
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
