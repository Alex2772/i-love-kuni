// 5.9б «Мэй: голосовое»: a late voice message in Russian. She remembers the cat, his sister, what he said on the call,
// and asks for nothing: the trap works because it is the nicest thing in his week. ⭐ Ch5Mei: «и я скучаю» / «давай не торопиться».
#include "Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "story/02_world/01_wedding/Screens.h"
#include "story/02_world/04_care/Images.h"
#include "story/02_world/01_wedding/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

namespace {

/// The screen of wedding::phone_night (the json's `screen` is off the glass there).
constexpr Rect PHONE_SCREEN { 0.34f, 0.15f, 0.38f, 0.54f };

/// The bottom row: his answer on his hand (right), her answer on the phone screen (left).
Scene<> answer(const world::care::MeiChat& mei) {
    const bool missed = std::holds_alternative<world::care::MeiMissed>(mei);
    if (missed) {
        // his answer is a message on the glass, not a voice: he types it; close on the screen to read it
        panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::wedding::phone_night, .focus = { 0.5481f, 0.4598f }, .zoom = 1.7675f });
        screen(sc::chat("18:50", { { "Мэй", "не пиши, если не хочется. просто знай, что я тут)" }, mine("и я скучаю. правда") }));
        screenArea(PHONE_SCREEN);
    } else {
        panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::wedding::phone_night, .focus = { 0.45f, 0.55f }, .zoom = 1.1f });
        co_await papik(Say { .text = "Давай не торопиться", .at = Point { 0.5f, 0.15f }, .tailAt = Point { 0.45f, 0.5f } });
    }
    // closer on the screen: the 23:51 messages were too small to read (wave 6 D)
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::wedding::phone_night, .focus = { 0.5481f, 0.4598f }, .zoom = 1.7675f });
    sound("buzz");
    if (missed) {
        // «скучаю» is hers first (the second message above), his answer is a reply, not a hearing (wave 2 D: «вслух»?)
        // the one false note of the trap, readable (wave 3 D: «откуда она знает, как у него пахнет после дождя?»): she
        // «remembers» what he never told her, he lets it go. The narration answers the reader's question, the trap stays
        screen(sc::chat("18:51", { { "Мэй", "ой. не ожидала) спасибо" },
                                   { "Мэй", "приезжай в отпуск? покажу рынок тканей. там пахнет, как у тебя после дождя. ты же рассказывал)" } }));
        screenArea(PHONE_SCREEN);
        co_await narrate("Про дождь он ей не рассказывал. Но не поправляет: вдруг сам забыл.", Point { 0.375f, 0.775f }, 0.72f);   // layout pass 1: at 0.88 it ran out of the panel bottom; narrower, bottom left under her messages, not a strip (w13 c)
    } else {
        screen(sc::chat("18:51", { { "Мэй", "конечно. я никуда не спешу)" },
                                   { "Мэй", "у меня просто такое чувство, что я тебя давно знаю. странно, да?" } }));
        screenArea(PHONE_SCREEN);
        co_await narrate("Он не отвечает. Телефон на живот, глаза в потолок.", Point { 0.5f, 0.86f }, 0.9f);
    }
}

}   // namespace

Scene<world::care::MeiChat> ch5Mei(Ledger& L) {
    music("daily");
    page(Transition::FADE);   // time passes (w15: другая ночь, голосовое Мэй)
    // who she is first, in one line (four women by now), then her messages, then his thought about them: the tall phone
    // on the right is read first, its box at its top; the column of her face on the left after it (wave 6 D: with the
    // phone after the box both readers met the messages first; w20 c reader: the thought on the right column was read
    // before the messages it is about)
    sound("buzz");
    // the whole phone with its clock, nothing over the messages (wave 1 D: the thought covered them)
    panel({ .rect = { 0.45f, 0, 0.55f, 0.6f }, .bg = img::wedding::phone_night, .focus = { 0.5803f, 0.4385f }, .zoom = 1.4859f });
    // 18:48 his time is 23:48 in Singapore (Moscow+5): «весь вечер молчал» is her evening over, not his night (w23 e)
    screen(sc::chat("18:48", { { "Мэй", "🎙 голосовое, 0:42" },
                               { "Мэй", "ты весь вечер молчал. вдруг устал. я немножко скучаю, кстати)" },
                               { "Мэй", "не пиши, если не хочется. просто знай, что я тут)" } }));
    screenArea(PHONE_SCREEN);
    // co_await narrate("Мэй из Сингапура. Голосовое. Ни одной просьбы.", Point { 0.87f, 0.15f }, 0.28f);   // a column top right, above his fingers, right of the screen: wider, it hid «голосовое, 0:42» (w20 c, w25 c)
    co_await sfx("вжжж", Point { 0.3f, 0.88f });   // on his sleeve under the phone: at the top-left corner it was cut by the page edge in both languages (layout pass 3)
    // her face down the whole left column: no thought of his over it, the choice reads straight off her messages
    panel({ .rect = { 0, 0, 0.45f, 0.6f }, .bg = img::care::mei_profile_night, .focus = { 0.53f, 0.45f }, .zoom = 1.4f, .ignoreValidationErrors = true });
    auto mei = co_await choose<world::care::MeiChat>(L, {
        { .text = "«И я скучаю»", .pick = world::care::MeiMissed {} },
        { .text = "«Давай не торопиться»", .pick = world::care::MeiSlow {} },
    });
    co_await answer(mei);
    co_return mei;
}

}   // namespace story

KN_SANDBOX(ch5_mei) {
    story::Ledger L;
    co_await story::ch5Mei(L);
}
// Kuni was here 😸
