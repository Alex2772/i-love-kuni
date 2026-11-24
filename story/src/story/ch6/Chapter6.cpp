// Chapter 9 «Кризис»: after the restart (the study, her diary checked on the step) she overdoes the jokes, he is tired, and she
// has two fears. Her choice decides: 💀 Инструмент (she made herself convenient), the canon (she turned to him) or 💀 DELta.
// The scenes live next to this file, one .cpp each.
#include "Scenes.h"
#include "story/common/Deaths.h"

using namespace kn;

namespace story {

Ledger ch6SandboxLedger() {
    Ledger L;
    for (auto m : { Moment::SHIRT, Moment::FIRST_PURR, Moment::EAR_SCRATCH, Moment::KISS_HEAD, Moment::NOT_REAL,
                    Moment::KUN_IN_DARK, Moment::CHOKER_BY_HIM, Moment::ASKED_IF_ATE, Moment::TOLD_PARENTS }) {
        L.moments.add(m);
    }
    L.notes.add(Note::KUNI_TEA);
    L.notes.add(Note::KUNI_PURR);
    L.notes.add(Note::KUNI_LAUGHS);
    L.name.count = 5;
    L.bonds.papikOpenToWorld = 4;
    L.bonds.kunisCharacterDevelopment = 2;
    return L;
}

Scene<Ch6Result> chapter6(Ledger& L, const Ch2Result& ch2, const Ch5Result& ch5, ch6::Loop loop, edge::Route route) {
    (void)ch2;
    co_await chapter({ .title = "Глава 9. Кризис" });

    Ch6Result r;
    r.loop = loop;
    r.route = route;
    co_await ch6Erased(L, r);
    co_await ch6Crisis(L, route, ch5.workshop());   // Kuni met Irina at the workshop, or only saw her photo

    r.choice = co_await ch6Choose(L);
    if (std::holds_alternative<ch6::ChoosePerfect>(r.choice)) {
        died(Death::PERFECT);
        r.outcome = ch6::Outcome::INSTRUMENT;
        co_await ch6Instrument(L);
        co_return r;
    }
    if (std::holds_alternative<ch6::ChooseForget>(r.choice)) {
        died(Death::FORGET);
        r.outcome = ch6::Outcome::DELTA;
        co_await ch6Delta(L, route);
        co_return r;
    }
    r.verdict = co_await ch6Peek(L);
    if (r.verdict == ch6::PeekVerdict::WRONG) {   // «так я всё это время была неправильной»: back to the first option
        died(Death::WRONG);
        r.outcome = ch6::Outcome::INSTRUMENT;
        co_await ch6Instrument(L);
        co_return r;
    }
    r.outcome = ch6::Outcome::HUG;
    co_await ch6Hug(L, r);
    if (nightOpens(L)) co_await ch6Night(L);   // after the hug, a few days on: she comes herself (the ladder, step 7)
    co_return r;
}

Scene<Ch6Result> chapter6(Ledger& L, const Ch2Result& ch2, const Ch5Result& ch5, const EdgeResult& edge) {
    co_return co_await chapter6(L, ch2, ch5, edge.held() ? ch6::Loop::HELD : ch6::Loop::IGNORED, edge.route);
}

}   // namespace story

KN_SANDBOX(ch6) {
    auto L = story::ch6SandboxLedger();
    co_await story::chapter6(L, story::Ch2Result {}, story::Ch5Result {}, story::ch6::Loop::HELD);
}

/// The evening before nobody looked in on her (E.10b).
KN_SANDBOX(ch6_ignored) {
    auto L = story::ch6SandboxLedger();
    co_await story::chapter6(L, story::Ch2Result {}, story::Ch5Result {}, story::ch6::Loop::IGNORED);
}
