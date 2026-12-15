// 5.10 📝 «Заметка»: one thing about someone. About Kuni it depends on the soup (Ch5Food).
// «записаться к стоматологу» books it, if he hasn't yet (care +1 once).
#include "story/02_world/04_care/Scenes.h"
#include "story/02_world/04_care/Images.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;

namespace story {

namespace {

/// The heading names whom the note is about, as his notes always did («# про Куню · 4», 02_world/02_workshop/Note.cpp); the fifth one may be
/// about anybody (wave 5 D: «# гл. 5» inside chapter 6 read as a book he writes)
Screen notes(AString heading, AString line) {
    return { .kind = ScreenKind::EDITOR, .title = "заметки", .lines = { "#\u00A0" + heading, "", std::move(line) }, .rows = 8 };   // «#» kept on the heading's row (full-w8-D p. 42)
}

}   // namespace

Scene<world::second_week::NoteChoice> ch5Note(Ledger& L, const world::care::Food& food, bool& dentist, bool workshop) {
    const bool askedIfAte = std::holds_alternative<world::care::FoodAskedIfAte>(food);
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::second_week::phone, .focus = { 0.5f, 0.46f }, .ignoreValidationErrors = true });
    screen(notes("про кого-нибудь", ""));
    // co_await narrate("Ночью он открывает заметки. Одна строчка. Про кого-нибудь.", Point { 0.17f, 0.1725f }, 0.28f);   // left, on the wallpaper: it lay on his thumb (w31 c p119)

    auto note = co_await choose<world::second_week::NoteChoice>(L, {
        { .text = "Про Куню: «спросил, ела ли она»", .pick = world::second_week::NoteKuniAte {}, .visible = askedIfAte },
        { .text = "Про Куню: «моет голову лучше всех»", .pick = world::second_week::NoteKuniHair {}, .visible = !askedIfAte },
        { .text = "Про Яру: «бросила юрфак»", .pick = world::second_week::NoteYara {}, .visible = workshop },   // he never met her at home
        { .text = "Про Нику: «зовёт приехать»", .pick = world::second_week::NoteNika {} },
        { .text = "Про себя: «записаться к стоматологу»", .pick = world::second_week::NoteDentist {} },
    });

    const AString line = match(
        note,
        [](world::second_week::NoteKuniAte) -> AString { return "спросил, ела ли она. она не знает, надо ли ей"; },
        [](world::second_week::NoteKuniHair) -> AString { return "моет голову лучше всех"; },
        [](world::second_week::NoteYara) -> AString { return "Яра бросила юрфак. правильно сделала"; },
        [](world::second_week::NoteNika) -> AString { return "Ника зовёт приехать"; },
        [](world::second_week::NoteDentist) -> AString { return "записаться к стоматологу"; });
    // no-break spaces: on the narrow glass «про» and «Куню · 5» fell on two rows (full-w8-D p. 42, as 01_meeting/04_dare/After.cpp)
    const AString heading = match(
        note,
        [](world::second_week::NoteKuniAte) -> AString { return "про\u00A0Куню\u00A0·\u00A05"; },
        [](world::second_week::NoteKuniHair) -> AString { return "про\u00A0Куню\u00A0·\u00A05"; },
        [](world::second_week::NoteYara) -> AString { return "про\u00A0Яру"; },
        [](world::second_week::NoteNika) -> AString { return "про\u00A0Нику"; },
        [](world::second_week::NoteDentist) -> AString { return "про\u00A0себя"; });
    screen(notes(heading, line));
    sound("keys");

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::care::bedroom_door_bed, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });   // he is in bed with the phone, at night: the bed is not empty
    if (std::holds_alternative<world::second_week::NoteDentist>(note) && !dentist) {
        co_await narrate("Подумал. Открыл сайт клиники. Записался. Сразу, пока не передумал.", Point { 0.8595f, 0.1989f });
        L.apply(world::care::DentistBooked {});
        dentist = true;
    } else if (std::holds_alternative<world::second_week::NoteDentist>(note)) {
        co_await narrate("Уже записан, вообще-то. Записал на всякий случай ещё раз.", Point { 0.8513f, 0.1725f });
    } else {
        sound("bell_collar");   // her bell somewhere in the house: the sound says it, no caption
        co_await sfx("динь", Point { 0.36f, 0.18f });   // small, somewhere over the canopy: her bell in the house (wave 7 D)
    }
    co_return note;
}

}   // namespace story

KN_SANDBOX(ch5_note) {
    story::Ledger L;
    bool dentist = false;
    co_await story::ch5Note(L, story::world::care::FoodAskedIfAte {}, dentist, true);
}
// Kuni was here 😸
