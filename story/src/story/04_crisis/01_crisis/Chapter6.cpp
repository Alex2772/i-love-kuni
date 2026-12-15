// Chapter 10 «Кризис»: after the restart (the study, her diary checked on the step) she overdoes the jokes, he is tired, and she
// has two fears. Her choice decides: 💀 Инструмент (she made herself convenient), the canon (she turned to him) or 💀 DELta.
// The scenes live next to this file, one .cpp each.
#include "Scenes.h"

using namespace kn;

namespace story {

Ledger ch6SandboxLedger() {
    Ledger L;
    for (auto m : { Moment::PAPIK_GAVE_KUNI_HIS_SHIRT, Moment::KUNI_PURRED_ON_PAPIKS_LAP, Moment::PAPIK_SCRATCHED_KUNIS_EAR, Moment::PAPIK_KISSED_KUNIS_HEAD, Moment::PAPIK_SAID_KUNI_IS_NOT_REAL,
                    Moment::KUNI_TOUCHED_PAPIK_IN_THE_DARK, Moment::PAPIK_FASTENED_KUNIS_CHOKER, Moment::PAPIK_ASKED_KUNI_IF_SHE_ATE, Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI }) {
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

Scene<crisis::crisis::Result> chapter6(Ledger& L, const meeting::list::Result& ch2, const world::care::Result& ch5, crisis::crisis::Loop loop,
                                       memory::edge::Route route) {
    (void)ch2;
    co_await chapter({ .title = "Глава 10. Кризис" });

    crisis::crisis::Result r;
    r.loop = loop;
    r.route = route;
    co_await ch6Erased(L, r);
    co_await ch6Crisis(L, route, ch5.workshop());   // Kuni met Irina at the workshop, or only saw her photo

    r.choice = co_await ch6Choose(L);
    if (std::holds_alternative<crisis::crisis::ChoosePerfect>(r.choice)) {
        L.apply(KuniDied {});
        r.outcome = crisis::crisis::Outcome::INSTRUMENT;
        co_await ch6Instrument(L);
        co_return r;
    }
    if (std::holds_alternative<crisis::crisis::ChooseForget>(r.choice)) {
        L.apply(KuniDied {});
        r.outcome = crisis::crisis::Outcome::DELTA;
        co_await ch6Delta(L, route);
        co_return r;
    }
    r.verdict = co_await ch6Peek(L);
    if (r.verdict == crisis::crisis::PeekVerdict::WRONG) {   // «так я всё это время была неправильной»: back to the first option (died in Peek)
        r.outcome = crisis::crisis::Outcome::INSTRUMENT;
        co_await ch6Instrument(L);
        co_return r;
    }
    r.outcome = crisis::crisis::Outcome::HUG;
    co_await ch6Hug(L, r);
    // the three days after the hug in her world, before the dream turns into his phone (chapter 11): the morning, the post,
    // and on the warmest routes the night she comes herself (the ladder, step 7)
    co_await ch6Morning(L);
    co_await ch6Post(L);
    if (nightOpens(L)) {
        co_await ch6Sleepless(L);   // 🌙 her room first: she cannot sleep tonight (Sleepless.cpp)
        co_await ch6Night(L);
    }
    co_return r;
}

Scene<crisis::crisis::Result> chapter6(Ledger& L, const meeting::list::Result& ch2, const world::care::Result& ch5,
                                       const memory::edge::Result& edge) {
    co_return co_await chapter6(L, ch2, ch5, edge.held() ? crisis::crisis::Loop::HELD : crisis::crisis::Loop::IGNORED, edge.route);
}

}   // namespace story

KN_SANDBOX(ch6) {
    auto L = story::ch6SandboxLedger();
    L.moments.add(story::Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG);   // Loop::HELD
    co_await story::chapter6(L, story::meeting::list::Result {}, story::world::care::Result {}, story::crisis::crisis::Loop::HELD);
}

/// The evening before nobody looked in on her (E.10b).
KN_SANDBOX(ch6_ignored) {
    auto L = story::ch6SandboxLedger();
    co_await story::chapter6(L, story::meeting::list::Result {}, story::world::care::Result {}, story::crisis::crisis::Loop::IGNORED);
}
