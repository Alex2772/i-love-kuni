// Chapter 7 «Забота» and chapter 8 «Запертая комната» (docs/chapters/05-locked-room.md, split in two). POV Papik. No magic:
// the locked door opens with an ordinary key. Every scene applies its own choices (choose()); here they are collected.
// The order of the phases: Papik (5) | Kuni («тепло», her last diary entry) | Papik (6) | Kuni («На краю контекста»).
#include "Scenes.h"

using namespace kn;

namespace story {

Scene<Ch5Result> chapter5(Ledger& L, const Ch4Result& ch4, const Inv2Result& inv2, const Inv3Result& inv3) {
    co_await chapter({ .title = "Глава 7. Забота", .subtitle = "дом, где всё как будто нормально" });
    Ch5Result r;
    r.choker = co_await ch5Morning(L, inv3);
    r.food = co_await ch5Burnout(L, r.dentist);
    // «ты мне как дочь» — «а кто тогда?» before the bath, so that the answer by her hand reads into it (EDITS «Романтическая ветка», step 5)
    r.daughter = co_await ch5Daughter(L, inv2);
    r.hair = co_await ch5HairWash(L);
    r.parents = co_await ch5Parents(L, ch4, r.hair);
    // the airbrush Saturday, only if he went to the workshop in chapter 5 (staying home cut it out of the story)
    if (ch4.workshop()) {
        ch5::Saturday saturday;
        // the paint shop with Yara is only for him who talked to her: «соц. неловкость» lost (or «…не. в телефон к Нике») = no
        // drive with her, no shop, no «последний штрих» (author 2026-11-26; story/tests/AirbrushTest.cpp)
        if (L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)) saturday.paint = co_await ch5YaraShop(L);   // the paint shop and «последний штрих — твой»
        saturday.yara = co_await ch5Workshop(L, ch4);
        saturday.five = co_await ch5IrinaCar(L);    // after that circle: Irina's five minutes in the car
        r.saturday = std::move(saturday);
    }
    co_await ch5Overdo(L);
    // the memory check first: the watch evening says the name («Савельев не заметил»), so after it the check is empty
    r.nikaCheck = co_await ch5Nika(L, ch4, inv3, r.cover);
    if (L.bonds.papikBondToNika >= Thresholds::nikaWatch) r.watch = co_await ch5NikaWatch(L);
    if (ch4.meiCalled()) r.mei = co_await ch5Mei(L);
    co_await ch5Dostoevsky(L);   // right before the note and «Тепло» («не знаю, что это»)
    r.note = co_await ch5Note(L, r.food, r.dentist, ch4.workshop() && L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA));   // «бросила юрфак» he heard only at her table
    co_return r;
}

Scene<> chapterLockedRoom(Ledger& L, Ch5Result& ch5) {
    co_await chapter({ .title = "Глава 8. Запертая комната", .subtitle = "прошлое не волшебное" });
    co_await ch5LockedMorning();
    ch5.door = co_await ch5Key(L);
    ch5.vera = co_await ch5VeraRoom(L, ch5.door);
}

}   // namespace story

KN_SANDBOX(ch6_locked_room) {
    story::Ledger L;
    story::Ch5Result r;
    co_await story::chapterLockedRoom(L, r);
}

/// «Запертая комната» and the night after it, 🌙 «честно», on the choices made in the room (the reader review route).
KN_SANDBOX(ch6_locked_room_night) {
    story::Ledger L;
    story::Ch5Result r;
    co_await story::chapterLockedRoom(L, r);
    co_await story::inv4Race(L, r);
}

KN_SANDBOX(ch5) {
    story::Ledger L;
    co_await story::chapter5(L, story::Ch4Result {}, story::Inv2Result {}, story::Inv3Result {});
}

/// Kuni read Nika's message in «Невидимка», he noted Saveliev and «синий металлик», «мой» in interlude II.
KN_SANDBOX(ch5_notes) {
    story::Ledger L;
    L.notes.add(story::Note::NIKA_SAVELIEV);
    L.notes.add(story::Note::YARA_HELMET);
    L.bonds.papikSelfCare = 4;
    co_await story::chapter5(L, story::Ch4Result {}, story::Inv2Result { .crush = story::inv2::CrushMine {} },
                             story::Inv3Result { .readNika = story::inv3::NikaRead {}, .freeze = story::inv3::FreezeBlow {} });
}
