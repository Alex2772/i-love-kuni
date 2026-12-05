// 3.2б «Ревность»: the first time he is jealous, silently, on the sofa over her phone. Three answers: jab back
// (`BanterBack`, counts for the night of chapter 9), wave it off, or «как папаша» (the daughter in her).
#include "story/01_meeting/03_list/Banter.h"
#include "story/01_meeting/05_chats/Images.h"

using namespace kn;

namespace story {

Scene<Banter> ch3Jealous(Ledger& L) {
    page(Transition::FADE);   // the same evening
    panel({ .rect = HIS, .bg = img::chats::sofa_glance, .focus = { 0.75f, 0.5f }, .ignoreValidationErrors = true });   // «это читаю» after the cut caption: checked by the author (2026-11-30)
    // co_await narrate("Вечер. Она листает телефон. Он — книгу. Не читает.", Point { 0.5f, 0.06f }, 0.45f);
    // two joined thoughts on his shirt under the face: one narrow column ran off the bottom of the frame
    co_await papik(Say { .text = "Сколько им лет? Пятнадцать? Шестнадцать?", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.55f }, .width = 0.65f, .tailAt = Point { 0.475f, 0.4125f } });
    co_await papik(Say { .text = "Почему я вообще это читаю. Это не про возраст. Нет. Совсем не про возраст.", .kind = BubbleKind::THOUGHT, .at = Point { 0.35f, 0.85f }, .join = true, .width = 0.65f, .noTail = true });
    panel({ .rect = HERS, .bg = img::chats::sofa_glance, .focus = { 0.5f, 0.5f } });
    co_await kuniTwo("ой, смотри, кто-то экран прожигает взглядом.", "я тебе мешаю? или тексты малолеток читать будешь?~");

    auto banter = co_await choose<Banter>(L, {
        { .text = "«а есть повод?»", .pick = BanterBack {} },
        { .text = "«просто читаю»", .pick = BanterWave {} },
        { .text = "«тебе спать пора»", .pick = BanterDad {} },
    });

    page();
    panel({ .rect = HIS, .bg = img::chats::sofa_glance, .focus = { 0.75f, 0.5f } });
    co_await match(banter,
                   [](BanterBack) { return papik(Say { .text = "а есть повод?", .at = Point { 0.7f, 0.1f }, .width = 0.45f, .tailAt = Point { 0.6125f, 0.175f } }); },
                   [](BanterWave) { return papik(Say { .text = "просто читаю", .at = Point { 0.7f, 0.1f }, .width = 0.45f, .tailAt = Point { 0.6125f, 0.175f } }); },
                   [](BanterDad) { return papik(Say { .text = "тебе спать пора", .at = Point { 0.7f, 0.1f }, .width = 0.45f, .tailAt = Point { 0.6125f, 0.175f } }); });
    panel({ .rect = HERS, .bg = img::chats::sofa_glance, .focus = { 0.5f, 0.5f } });
    co_await match(banter,
                   [](BanterBack) { return kuniTwo("был бы — ты бы первый узнал.", "а так — просто люблю, когда ты злишься, у тебя лицо смешное~"); },
                   [](BanterWave) { return kuniTwo("угу, «просто читаю».", "прямо как я «просто так» в твой телефон заглядываю. врунишка~"); },
                   [](BanterDad) { return kuniTwo("опять спать? ты бы ещё в семь отправил.", "ладно, уговорил. но я на тебя обиделась. минут на пять~"); });
    co_return banter;
}

}   // namespace story

KN_SANDBOX(ch3_jealous) {
    story::Ledger L;
    co_await story::ch3Jealous(L);
}