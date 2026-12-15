// ⚠ «На краю контекста» (docs/chapters/05n-edge.md), the former interlude IV «Вторая»: after chapter 5, before chapter 6.
// A mixed chapter: Kuni's VN loop and Papik's manga day cut into each other. Details are in Edge*.cpp.
#include "Edge.h"

using namespace kn;

namespace story {

Scene<memory::edge::Result> edgeOfContext(Ledger& L, const world::interlude3::Result& inv3, const world::care::Result& ch5) {
    co_await chapter({ .title = "⚠ На краю контекста", .pov = Pov::KUNI, .horror = true });
    const auto route = memory::edge::routeOf(L.bonds, ch5.yaraRight());   // with whom his day goes; Yara's only after «Ты правильно сделала»
    memory::edge::Result r { .route = route };
    co_await edgeAlarm();                 // E.0, manga, night
    co_await edgeDiary(L, inv3, ch5);     // E.0б, the diary stops taking entries → the page slides down into the VN
    co_await edgeMorning(route, ch5.workshop());        // E.1, his good morning
    co_await edgeLap1();                  // E.2
    L.apply(world::care::LeftKuniAtHome {});   // his good day is out of the house on every route
    co_await edgeDate1(L, route);         // E.3
    co_await edgeLap2();                  // E.4
    co_await edgeOracle();                // E.5
    co_await edgeDate2(L, route);            // E.6
    co_await edgeLapN(inv3, ch5);         // E.7
    co_await edgeEvening();               // E.8 (+ the interlude of the loop)
    r.loop = co_await edgeTaskManager(L, route, ch5); // E.9–E.10
    co_return r;
}

}   // namespace story

KN_SANDBOX(edge) {
    story::Ledger L;
    co_await story::edgeOfContext(L, story::world::interlude3::Result {}, story::world::care::Result {});
}

KN_SANDBOX(edge_mei_romance) {
    story::Ledger L;
    L.bonds.papikBondToMei = 4;
    L.bonds.papikBondToKuni = story::Thresholds::kuniRomance;
    co_await story::edgeOfContext(L, story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeTouch {} },
                                  story::world::care::Result { .choker = story::world::care::ChokerByHim {} });
}

KN_SANDBOX(edge_nika_romance) {
    story::Ledger L;
    L.bonds.papikBondToNika = 4;
    L.bonds.papikBondToKuni = story::Thresholds::kuniRomance;
    co_await story::edgeOfContext(L, story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeTouch {} },
                                  story::world::care::Result { .choker = story::world::care::ChokerByHim {} });
}

KN_SANDBOX(edge_yara_romance) {
    story::Ledger L;
    L.bonds.papikBondToYara = 4;
    L.bonds.papikBondToKuni = story::Thresholds::kuniRomance;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.apply(story::world::second_week::CoderToldYara {});   // «я точно не программист.» after «Ты правильно сделала»
    // without «Ты правильно сделала» the day is never Yara's
    co_await story::edgeOfContext(L, story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeTouch {} },
                                  story::world::care::Result { .choker = story::world::care::ChokerByHim {}, .saturday = story::world::care::Saturday { .yara = story::world::second_week::YaraRight {} } });
}

/// All side girls cold (owner 2026-12-06): his good day is his alone; he holds her, and at 23:47 only Barsuk writes.
KN_SANDBOX(edge_alone_romance) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::kuniRomance;
    co_await story::edgeOfContext(L, story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeTouch {} },
                                  story::world::care::Result { .choker = story::world::care::ChokerByHim {} });
}
