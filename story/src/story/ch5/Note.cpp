// 5.10 📝 «Заметка»: one thing about someone. About Kuni it depends on the soup (Ch5Food).
// «записаться к стоматологу» books it, if he hasn't yet (care +1 once).
#include "Scenes.h"
#include "story/images/Ch5.h"

using namespace kn;

namespace story {

namespace {

/// The heading names whom the note is about, as his notes always did («# про Куню · 4», ch4/Note.cpp); the fifth one may be
/// about anybody (wave 5 D: «# гл. 5» inside chapter 6 read as a book he writes)
Screen notes(AString heading, AString line) {
    return { .kind = ScreenKind::EDITOR, .title = "заметки", .lines = { "#\u00A0" + heading, "", std::move(line) }, .rows = 8 };   // «#» kept on the heading's row (full-w8-D p. 42)
}

}   // namespace

Scene<ch5::NoteChoice> ch5Note(Ledger& L, const ch5::Food& food, bool& dentist, bool workshop) {
    const bool askedIfAte = std::holds_alternative<ch5::FoodAskedIfAte>(food);
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch5::phone, .focus = { 0.5f, 0.46f } });
    screen(notes("про кого-нибудь", ""));
    co_await narrate("Ночью он открывает заметки. Одна строчка. Про кого-нибудь.", Point { 0.17f, 0.1725f }, 0.28f);   // left, on the wallpaper: it lay on his thumb (w31 c p119)

    auto note = co_await choose<ch5::NoteChoice>(L, {
        { .text = "Про Куню: «спросил, ела ли она»", .pick = ch5::NoteKuniAte {}, .visible = askedIfAte },
        { .text = "Про Куню: «моет голову лучше всех»", .pick = ch5::NoteKuniHair {}, .visible = !askedIfAte },
        { .text = "Про Яру: «бросила юрфак»", .pick = ch5::NoteYara {}, .visible = workshop },   // he never met her at home
        { .text = "Про Нику: «зовёт приехать»", .pick = ch5::NoteNika {} },
        { .text = "Про себя: «записаться к стоматологу»", .pick = ch5::NoteDentist {} },
    });

    const AString line = match(
        note,
        [](ch5::NoteKuniAte) -> AString { return "спросил, ела ли она. она не знает, надо ли ей"; },
        [](ch5::NoteKuniHair) -> AString { return "моет голову лучше всех"; },
        [](ch5::NoteYara) -> AString { return "Яра бросила юрфак. правильно сделала"; },
        [](ch5::NoteNika) -> AString { return "Ника зовёт приехать"; },
        [](ch5::NoteDentist) -> AString { return "записаться к стоматологу"; });
    // no-break spaces: on the narrow glass «про» and «Куню · 5» fell on two rows (full-w8-D p. 42, as ch2/After.cpp)
    const AString heading = match(
        note,
        [](ch5::NoteKuniAte) -> AString { return "про\u00A0Куню\u00A0·\u00A05"; },
        [](ch5::NoteKuniHair) -> AString { return "про\u00A0Куню\u00A0·\u00A05"; },
        [](ch5::NoteYara) -> AString { return "про\u00A0Яру"; },
        [](ch5::NoteNika) -> AString { return "про\u00A0Нику"; },
        [](ch5::NoteDentist) -> AString { return "про\u00A0себя"; });
    screen(notes(heading, line));
    sound("keys");
    co_await narrate("Записал.", Point { 0.1f, 0.9f });   // low, after the box above (wave 6 D: on one row with it, read first)

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch5::bedroom_door_bed, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });   // he is in bed with the phone, at night: the bed is not empty
    if (std::holds_alternative<ch5::NoteDentist>(note) && !dentist) {
        co_await narrate("Подумал. Открыл сайт клиники. Записался. Сразу, пока не передумал.", Point { 0.8595f, 0.1989f });
        L.apply(ch5::DentistBooked {});
        dentist = true;
    } else if (std::holds_alternative<ch5::NoteDentist>(note)) {
        co_await narrate("Уже записан, вообще-то. Записал на всякий случай ещё раз.", Point { 0.8513f, 0.1725f });
    } else {
        co_await narrate("Где-то в доме звякает колокольчик. И затихает.", Point { 0.8513f, 0.2254f });
        sound("bell_collar");
        co_await sfx("динь", Point { 0.36f, 0.18f });   // small, somewhere over the canopy: her bell in the house (wave 7 D)
    }
    co_return note;
}

}   // namespace story

KN_SANDBOX(ch5_note) {
    story::Ledger L;
    bool dentist = false;
    co_await story::ch5Note(L, story::ch5::FoodAskedIfAte {}, dentist, true);
}
// Kuni was here 😸
