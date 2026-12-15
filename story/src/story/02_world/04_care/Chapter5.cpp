// Chapter 7 «Забота», chapter 8 «Новая глава» and chapter 9 «Запертая комната» (the old chapter 5, split in three). POV
// Papik. No magic: the locked door opens with an ordinary key. Every scene applies its own choices (choose()); here they are
// collected. Chapters 7 and 8 are two weeks with the rhythm of a day: Kuni, the workshop (if he goes), Nika and Mei (in
// turn: Nika first in 7, Mei first in 8), Kuni again; the girls are not blocks of their own (author 2026-11-30).
// The order of the phases: Papik (7, 8) | Kuni («тепло», her last diary entry) | Papik (9) | Kuni («На краю контекста»).
#include "Scenes.h"
#include "story/common/Scenes.h"

using namespace kn;

namespace story {

Scene<world::care::Result> chapter5(Ledger& L, const world::wedding::Result& ch4, const meeting::interlude2::Result& inv2,
                                    const world::interlude3::Result& inv3) {
    co_await chapter({ .title = "Глава 7. Забота", .subtitle = "дом, где всё как будто нормально" });
    world::care::Result r;
    r.choker = co_await ch5Morning(L, inv3);
    r.food = co_await ch5Burnout(L, r.dentist);
    // the first Saturday, only if he went to the workshop in chapter 6 (staying home cut it out of the story)
    if (ch4.workshop()) {
        world::care::Saturday saturday;
        // the paint shop with Yara is only for him who talked to her: «соц. неловкость» lost (or «…не. в телефон к Нике») = no
        // drive with her, no shop, no «последний штрих» (author 2026-11-26; story/tests/story/AirbrushTest.cpp)
        KN_IF(L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)) saturday.paint = co_await ch5YaraShop(L);   // the paint shop and «последний штрих — твой»
        r.saturday = std::move(saturday);
    }
    r.nikaCheck = co_await ch5Nika(L, ch4, inv3, r.cover);
    if (ch4.meiCalled()) r.mei = co_await ch5Mei(L);
    // «ты мне как дочь» — «а кто тогда?» closes the week; the bath opens chapter 8, so her answer by hand reads into it
    // (EDITS «Романтическая ветка», step 5)
    r.daughter = co_await ch5Daughter(L, inv2);
    co_return r;
}

Scene<> chapterSecondWeek(Ledger& L, const world::wedding::Result& ch4, world::care::Result& r) {
    co_await chapter({ .title = "Глава 8. Новая глава", .subtitle = "и без интерлюдий?" });
    r.hair = co_await ch5HairWash(L);
    // Mom asks about a girl after the first week with them: the girls she may be offered are the ones he spent it with
    r.parents = co_await ch5Parents(L, ch4, r.hair);
    // the second Saturday: the circle a week after the paint shop («язычок неделю в кармане ношу»), Irina's five minutes
    if (r.saturday) {
        L.apply(world::care::LeftKuniAtHome {});   // the circle without her
        r.saturday->yara = co_await ch5Workshop(L, ch4);
        r.saturday->five = co_await ch5IrinaCar(L);
        co_await irinaNightDraft();   // that night at her kitchen: the first resignation, erased (common/IrinaNights.cpp)
    }
    if (ch4.meiCalled()) {
        co_await ch5MeiGift();   // she gives before she asks (author 2026-12-01)
        r.meiAsk = co_await ch5MeiAsk(L);
    }
    // the check of chapter 7 opens the evening (papikBondToNika); its close is Kuni listening at the door at night
    KN_IF(L.bonds.papikBondToNika >= Thresholds::nikaWatch) r.watch = co_await ch5NikaWatch(L);
    co_await ch5Overdo(L);       // «снова с Никой переписываешься?»: after the laugh she heard through the door
    co_await ch5Dostoevsky(L);   // right before the note and «Тепло» («не знаю, что это»)
    r.note = co_await ch5Note(L, r.food, r.dentist, ch4.workshop() && L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA));   // «бросила юрфак» he heard only at her table
}

Scene<> chapterLockedRoom(Ledger& L, world::care::Result& ch5) {
    co_await chapter({ .title = "Глава 9. Запертая комната", .subtitle = "прошлое не волшебное" });
    co_await ch5LockedMorning();
    ch5.door = co_await ch5Key(L);
    ch5.vera = co_await ch5VeraRoom(L, ch5.door);
}

}   // namespace story

KN_SANDBOX(ch6_locked_room) {
    story::Ledger L;
    story::world::care::Result r;
    co_await story::chapterLockedRoom(L, r);
}

/// «Запертая комната» and the night after it, 🌙 «честно», on the choices made in the room (the reader review route).
KN_SANDBOX(ch6_locked_room_night) {
    story::Ledger L;
    story::world::care::Result r;
    co_await story::chapterLockedRoom(L, r);
    co_await story::inv4Race(L, r);
}

KN_SANDBOX(ch5) {
    story::Ledger L;
    co_await story::chapter5(L, story::world::wedding::Result {}, story::meeting::interlude2::Result {}, story::world::interlude3::Result {});
}

/// Chapter 8 «Новая глава» after chapter 7 on the same ledger (the week-2 scenes read what week 1 left).
KN_SANDBOX(ch5_week2) {
    story::Ledger L;
    auto r = co_await story::chapter5(L, story::world::wedding::Result {}, story::meeting::interlude2::Result {},
                                      story::world::interlude3::Result {});
    co_await story::chapterSecondWeek(L, story::world::wedding::Result {}, r);
}

/// Both weeks on the reader-review route (author 2026-11-30): the workshop with the talk to Yara (the paint shop on the first
/// Saturday), Mei called in chapter 5, Nika close enough for the youtube evening, so every girl shows up in both weeks.
KN_SANDBOX(ch5_two_weeks) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.bonds.papikBondToNika = 2;
    L.bonds.papikBondToYara = 2;
    L.bonds.papikBondToMei = 2;
    L.bonds.papikBondToKuni = 4;
    const story::world::wedding::Result ch4 { .airbrush = story::world::workshop::AirbrushGo { .yara = story::world::workshop::YaraHelmet {} } };
    auto r = co_await story::chapter5(L, ch4, story::meeting::interlude2::Result {}, story::world::interlude3::Result {});
    co_await story::chapterSecondWeek(L, ch4, r);
}

/// Kuni read Nika's message in «Невидимка», he noted Saveliev and «синий металлик», «мой» in interlude II.
KN_SANDBOX(ch5_notes) {
    story::Ledger L;
    L.notes.add(story::Note::NIKA_SAVELIEV);
    L.notes.add(story::Note::YARA_HELMET);
    L.bonds.papikSelfCare = 4;
    auto r = co_await story::chapter5(L, story::world::wedding::Result {}, story::meeting::interlude2::Result { .crush = story::meeting::interlude2::CrushMine {} },
                                      story::world::interlude3::Result { .readNika = story::world::interlude3::NikaRead {}, .freeze = story::world::interlude3::FreezeBlow {} });
    co_await story::chapterSecondWeek(L, story::world::wedding::Result {}, r);
}
