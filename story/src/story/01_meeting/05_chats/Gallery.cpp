// 3.3 «Галерея чатов» 💬: five chats on her phone, the two of them on the sofa. She laughs WITH him for the first time
// (blunder); `gpu` is a leak of IRL into her world (he takes her phone and writes himself). ⭐ «Что ей посоветовать».
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/PhoneBed.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

std::vector<Option<meeting::chats::Advice>> ch3AdviceOptions() {
    return {
        { .text = "«шли нахуй просто»", .pick = meeting::chats::AdviceFuckOff {} },
        { .text = "«отвечай, как хочешь сама»", .pick = meeting::chats::AdviceOwn {} },
        { .text = "«давай я отвечать буду»", .pick = meeting::chats::AdviceMine {} },
    };
}

Scene<meeting::chats::Advice> ch3Gallery(Ledger& L) {
    music("tender");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::list::sofa_phones, .focus = { 0.5f, 0.45f } });
    co_await narrate("Вечер. Она сама несёт ему телефон.", Point { 0.86f, 0.25f }, 0.28f);   // up in the corner, narrow: lower it touched her ear, in English worse (w26b p. 72)
    co_await kuni(Say { .text = "смотри. это deleter.", .at = Point { 0.87f, 0.75f }, .tailAt = Point { 0.7f, 0.6f } });   // right of her, over the sofa: under her face it hid the hands with the phone (w28 b p. 73)   // under her face: from the left the tail ran over his
    panel({ .rect = { 0.5f, 0.3f, 0.5f, 0.68f }, .bg = img::chats::phone_kuni_eve, .focus = { 0.5f, 0.5f } });
    screen(sc::chat("19:20", { { "deleter", "умри" }, { "deleter", "[сообщение удалено]" }, { "deleter", "[сообщение удалено]" } })); screenArea({ 0.415f, 0.1886f, 0.1624f, 0.4614f });
    // by hand: the bubbles stay above and below the phone, the chat on its screen stays readable
    // on both phone close-ups his tails go off the left edge, hers off the right: they sit so on the sofa above
    // (full-w6-B p. 32: «скороварка» read as nobody's)
    co_await kuni(Say { .text = "он так каждый день. потом удаляет.", .at = Point { 0.5f, 0.085f }, .width = 0.72f, .tailAt = Point { 1.05f, 0.1f } });   // wider and flatter: it lay on the gutter, lower it covers the clock (w22 b, reader 02 p. 49)   // apart from «смотри. это deleter.» over the gutter (layout pass 1)
    co_await papik(Say { .text = "а ты?", .at = Point { 0.425f, 0.7628f }, .tailAt = Point { 0.0625f, 0.7625f } });
    co_await kuni(Say { .text = "а я жду, пока удалит", .at = Point { 0.4f, 0.9f }, .width = 0.5f, .tailAt = Point { 0.9125f, 0.9125f } });   // narrower: a strip (w22 b, reader 02 p. 49)
    panel({ .rect = { 0, 0.3f, 0.5f, 0.68f }, .bg = img::chats::phone_kuni_eve, .focus = { 0.5f, 0.5f } });
    screen(sc::chat("19:24", { { "sirens", "БАБАХНУЛО" }, { "sirens", "СИРЕНЫ ЗАВЫЛИ" }, { "sirens", "короче у соседа скороварка" } })); screenArea({ 0.415f, 0.15f, 0.1603f, 0.5f });
    co_await papik(Say { .text = "скороварка", .at = Point { 0.4f, 0.66f }, .tailAt = Point { -0.05f, 0.78f } });
    co_await kuni(Say { .text = "он каждый раз так. у него всегда скороварка.", .at = Point { 0.2929f, 0.885f }, .tailAt = Point { 0.9125f, 0.8875f } });   // apart: the four English lines lay on «скороварка» (layout pass 1)

    // e2e4: the chess one. Here she says no to chess herself; in Interlude II he comes back, and she agrees to
    // tic-tac-toe (inv2Chess, the minigame); the epilogue remembers him (chatsFate)
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::chats::phone_kuni_eve, .focus = { 0.5f, 0.4f }, .zoom = 1.5f });
    screen(sc::chat("19:27", { { "e2e4", "сыграем партию?" }, { "e2e4", "блиц 3+2. могу дать фору ладью" },
                               { "Kuni~", "не играю, скучно и банально)" }, { "e2e4", "зря. e4!" } }));
    // right to left: hers at the top right (her tails go off the right edge, his off the left, as on the sofa above)
    co_await kuni(Say { .text = "чувак шахматами бредит. e4 — типа он уже сходил, ждёт ответа.", .at = Point { 0.825f, 0.3f }, .width = 0.25f, .tailAt = Point { 1.05f, 0.22f } });   // lower and a set width: in English its auto width made it a tall column, its top on the page edge (w34 b p. 75)
    co_await papik(Say { .text = "а чего не сыграешь?", .at = Point { 0.175f, 0.775f }, .tailAt = Point { -0.05f, 0.7f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::chats::sofa_faces, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = "мне этот цирк не нужен. я постоянно забываю кто кого ест.", .at = Point { 0.825f, 0.2f }, .width = 0.36f, .tailAt = Point { 0.7f, 0.4f } });

    page();
    phoneBesideChatFirst({ 0, 0, 1, 0.3f }, img::chats::phone_kuni_eve,   // the messages first, then his laugh at them (w22 b, reader 02 p. 51)
                sc::chat("19:31", { { "blunder", "я сдал ферзя на 4 ходу" }, { "blunder", "глупо очень но ладно" },
                                    { "blunder", "второй партии тоже ферзя" }, { "blunder", "глупо очень но ладно" } }));
    co_await narrate("Он читает. Перечитывает. Плечи трясутся.", Point { 0.18f, 0.33f }, 0.34f);   // top left of his frame, after the chat on the right (w22 b)
    panel({ .rect = { 0, 0.3f, 1, 0.4f }, .bg = img::chats::laugh_together_night, .focus = { 0.5f, 0.45f } });
    sound("pop");
    // co_await narrate("Он ржёт. А потом слышит второй смех. Рядом. Её.", Point { 0.9f, 0.2382f }, 0.225f);
    // co_await narrate("Не над ним. С ним. Они смеются на одной ноте.", Point { 0.4836f, 0.175f });
    co_await sfx("ха-ха!", Point { 0.575f, 0.675f });   // the laughter heard, by the fire under them (full-w7-B p. 33)
    // co_await papik(Say { .text = "Первый раз. Над ним она смеётся с первого дня. А вот так нет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.72f }, .tailAt = Point { 0.71f, 0.3f } });   // under his own laughing face, not hers
    L.apply(meeting::chats::LaughedTogether {});
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::chats::laugh_together_night, .focus = { 0.55f, 0.3f }, .zoom = 2.0f });
    co_await kuni(Say { .text = "…глупо очень, но ладно", .at = Point { 0.35f, 0.225f }, .tailAt = Point { 0.425f, 0.45f } });

    page();
    phoneBeside({ 0, 0, 1, 0.35f }, img::chats::phone_sofa_shoulder,   // over his shoulder: phone_kuni_eve was on the two pages before
                sc::chat("19:40", { { "gpu", "а на какой видюхе ты крутишься?" }, { "gpu", "4090? или облако?" }, { "gpu", "сколько у тебя врам" } }),
                { 0.5f, 0.5f }, 1.f, { .focus = { 0.5058f, 0.4529f }, .zoom = 1.1041f });
    // co_await narrate("Смех обрывается. Он читает третий чат.", Point { 0.8f, 0.2098f });
    // co_await narrate("Он забирает у неё телефон. Пишет сам: «а почему ты спрашиваешь?»", Point { 0.8f, 0.7f }, 0.4f);
    phoneBeside({ 0, 0.35f, 1, 0.3f }, img::chats::phone_sofa_shoulder, sc::chat("19:41", { { "Kuni~", "а почему ты спрашиваешь?" }, { "gpu", "…просто" } }),
                { 0.5f, 0.5f }, 1.f, { .focus = { 0.4998f, 0.3566f }, .zoom = 1.219f });
    // both faces from the phone, lit by it: sofa_phones was the frame of the pages around this one
    panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::chats::sofa_faces, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = "чё это было?", .at = Point { 0.89f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.78f, 0.35f } });   // wider: the five-line English column stuck out over the frame top (layout pass 1)
    co_await papik(Say { .text = "…не знаю", .at = Point { 0.12f, 0.15f }, .tailAt = Point { 0.24f, 0.35f } });
    co_await papik(Say { .text = "Знаю я, на чём она крутится. Им — не скажу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.12f, 0.7f }, .width = 0.25f, .tailAt = Point { 0.25f, 0.5f } });   // further from his cheek (full-w11 b)

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::sofa_phones, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::sofa_phones, .focus = { 0.53f, 0.4f }, .zoom = 1.5f });   // close-up: the page was short; the heads lower, room for her line over her ears (w31 b p. 77)
    co_await kuni(Say { .text = "и что мне писать deleter'у, когда он шлёт «умри»?", .at = Point { 0.83f, 0.18f }, .width = 0.34f, .tailAt = Point { 0.7625f, 0.475f } });   // wider and shorter: it lay on her ears and headdress (w31 b p. 77)

    auto advice = co_await pick<meeting::chats::Advice>(L, ch3AdviceOptions());

    page();
    if (std::holds_alternative<meeting::chats::AdviceFuckOff>(advice)) {
        // his advice on the hands first (right, read first), then the chat it made: without it «иди нахуй» came from
        // nowhere and the advice was seen only in the next sandbox's recap (full-w6-B p. 36, both readers)
        panel({ .rect = { 0.36f, 0, 0.64f, 0.45f }, .bg = img::chats::phone_kuni_eve, .focus = { 0.5f, 0.5f } });
        co_await papik(Say { .text = "шли нахуй просто", .at = Point { 0.25f, 0.84f }, .tailAt = Point { 0.2f, 1.05f } });   // he is off the frame, below
        panel({ .rect = { 0, 0, 0.36f, 0.45f }, .bg = img::list::phone_flat, .focus = { 0.5f, 0.5f }, .silent = true });
        screen(sc::chat("19:52", { { "Kuni~", "иди нахуй" }, { "deleter", "ок" } }));
        co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
        // co_await narrate("Она набирает. Стирает. Набирает снова. Отправляет: «иди нахуй».", Point { 0.85f, 0.225f });
        // co_await narrate("Deleter не удаляет. Deleter пишет: «ок».", Point { 0.2548f, 0.1625f });
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::sofa_phones, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
        // a staircase down, hers first (layout pass 1: his «…» stood higher than hers and was read first)
        co_await kuni(Say { .text = "…", .at = Point { 0.88f, 0.117f }, .tailAt = Point { 0.85f, 0.275f } });
        co_await papik(Say { .text = "…", .at = Point { 0.275f, 0.35f }, .tailAt = Point { 0.4625f, 0.3125f } });   // the staircase a step right: «он прочитал?» under it stays left of it (w26b p. 78)
        co_await kuni(Say { .text = "он прочитал?", .at = Point { 0.25f, 0.8f }, .width = 0.17f, .tailAt = Point { 0.675f, 0.6125f } });   // on her apron at the right, off her fingers on the phone (w26b p. 78)
    } else if (std::holds_alternative<meeting::chats::AdviceOwn>(advice)) {
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::chats::phone_kuni_eve, .focus = { 0.5f, 0.5f } });
        co_await papik(Say { .text = "отвечай, как хочешь сама", .at = Point { 0.8516f, 0.119f }, .tailAt = Point { 1.05f, 0.119f } });   // both off the phone close-up, as on the first page
        co_await kuni(Say { .text = "а я хочу?..", .at = Point { 0.2535f, 0.14f }, .tailAt = Point { -0.05f, 0.14f } });   // a bit under his: its top sat above the line it answers (layout pass 1)
        co_await narrate("Долгая пауза. Хвост замирает.", Point { 0.1626f, 0.8596f });   // under her moved line (layout pass 1)
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::sofa_phones, .focus = { 0.55f, 0.4f }, .zoom = 1.5f });
        co_await kuni(Say { .text = "я хочу ответить blunder'у", .at = Point { 0.873f, 0.1211f }, .tailAt = Point { 0.8f, 0.375f } });
        screen(sc::chat("19:52", { { "Kuni~", "ферзя жалко. давай реванш" } })); screenArea({ 0.2985f, 0.2064f, 0.1867f, 0.492f });
        co_await narrate("Телефон у него в руке, но печатает она. Сама. Не оглядываясь на него.", Point { 0.6f, 0.1612f });   // sofa_phones: he holds it (full-w3-B #12); its top no higher than her line's, read after it (layout pass 1)
    } else {
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::chats::phone_kuni_eve, .focus = { 0.5f, 0.5f } });
        co_await papik(Say { .text = "давай я отвечать буду", .at = Point { 0.8373f, 0.119f }, .tailAt = Point { 1.05f, 0.2f } });   // off the phone close-up
        co_await narrate("Она отдаёт телефон. С облегчением. Слишком быстро.");
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::sofa_phones, .focus = { 0.4f, 0.5f }, .zoom = 1.5f });
        co_await papik(Say { .text = "Как будто сдала смену", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.45f }, .tailAt = Point { 0.777f, 0.29f } });
    }
    co_return advice;
}

}   // namespace story

KN_SANDBOX(ch3_gallery) {
    story::Ledger L;
    co_await story::ch3Gallery(L);
}
