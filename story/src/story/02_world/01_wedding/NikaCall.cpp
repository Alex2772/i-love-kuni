// 4.3 «Созвон с Никой»: she complains, he decides what kind of listener he is. ⭐ Ch4NikaCall.
// If story::meeting::chats::Result.nika = none, he vanished after the prologue and she writes first herself (they already know each other).
#include "Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "Screens.h"
#include "story/02_world/01_wedding/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

namespace {

Scene<> forwards(Ledger& L) {
    page(Transition::FADE);   // time passes (w15: 19:02, вечер после дня с Мэй)
    panel({ .rect = { 0, 0, 1, 0.8f }, .bg = img::wedding::phone_night, .focus = { 0.533f, 0.398f }, .zoom = 1.4859f });
    screen(sc::chat("19:02", { { "Барсук", "ты Нике не писал? она спрашивала, куда ты делся" } }));
    sound("buzz");
    co_await narrate("Он ей больше не писал. Не со зла. Просто не знал, как второй раз.", Point { 0.2f, 0.825f });
    L.apply(world::wedding::BarsukForwards {});
    screen(sc::chat("19:20", { { "nika", "эй. ты пропал. живой?" }, { "nika", "созвонимся? мне надо выговориться" } }));
    sound("buzz");
    panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = img::wedding::phone_night_close, .focus = { 0.4905f, 0.5f }, .ignoreValidationErrors = true });   // close-up: the page was short
    // co_await narrate("Через двадцать минут она пишет сама.", Point { 0.8579f, 0.146f });
}

/// The answer page's call frame: her face follows the answer (author: one face for the whole call).
void answerFrame(const Image& face) { panel({ .rect = { 0, 0, 1, 0.4f }, .bg = face, .focus = { 0.5f, 0.4f }, .zoom = 1.2f }); }

Scene<> advice() {
    answerFrame(img::wedding::nika_call_sheepish);   // «кивает куда-то мимо камеры»
    co_await papik(Say { .text = "Напиши научруку письмо по пунктам, и…", .at = Point { 0.84f, 0.2f }, .tailAt = Point { 1.1f, 0.2f } });   // off the call
    co_await nika(Say { .text = "да. да, я знаю.", .at = Point { 0.16f, 0.12f }, .tailAt = Point { 0.325f, 0.2375f } });
    co_await narrate("Голос становится тише.", Point { 0.1548f, 0.4291f });
}

Scene<> heard() {
    answerFrame(img::wedding::nika_call_laugh);
    co_await papik(Say { .text = "Это пиздец", .at = Point { 0.8325f, 0.125f }, .tailAt = Point { 1.1f, 0.125f } });   // off the call, as in advice()
    co_await nika(Say { .text = "вот да!", .at = Point { 0.825f, 0.32f }, .tailAt = Point { 0.65f, 0.45f } });
    co_await narrate("Она говорит ещё десять минут. Он молчит и кивает.", Point { 0.775f, 0.7179f }, 0.375f);
    co_await nika(Say { .text = "спасибо. мне никто так не говорит.", .at = Point { 0.1905f, 0.79f }, .tailAt = Point { 0.3875f, 0.6375f } });   // higher: the English cloud ran over the frame bottom (layout pass 1)
}

Scene<> why() {
    answerFrame(img::wedding::nika_call_frown);   // «Она хмурится»
    co_await papik(Say { .text = "А зачем ты мне это рассказываешь?", .at = Point { 0.83f, 0.2f }, .tailAt = Point { 1.1f, 0.2f } });   // off the call, as in advice()
    co_await nika(Say { .text = "…не знаю. думала, тебе можно.", .at = Point { 0.15f, 0.15f }, .tailAt = Point { 0.3375f, 0.275f } });
    // co_await narrate("Она хмурится. Не обиженно. Будто проверяет, всё ли с ним в порядке.", Point { 0.1815f, 0.7174f });
}

}   // namespace

Scene<world::wedding::NikaCall> ch4NikaCall(Ledger& L, const meeting::chats::Result& ch3) {
    music("tender");
    if (ch3.noNika()) co_await forwards(L);

    page(Transition::FADE);   // time passes (w14: through the black)
    music("nika_call");   // the video call
    // her face follows what she says: venting, the sardonic «задроты», then embarrassed (author: one face for the whole call)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::wedding::nika_call_annoyed, .focus = { 0.5f, 0.4f } });
    co_await narrate("Вечер. Видеосвязь с Никой.", Point { 0.8568f, 0.1f });
    co_await nika(Say { .text = "научрук правит одно и то же третий раз. Савельев. ненавижу.", .at = Point { 0.18f, 0.17f }, .width = 0.36f, .tailAt = Point { 0.38f, 0.3f } });   // wider, and the joined one lower: the English second cloud covered «I hate him» (layout pass 1)
    co_await nika(Say { .text = "мать хочет «нормальную работу». фриланс платит «за спасибо».", .at = Point { 0.1377f, 0.725f }, .join = true, .tailAt = Point { 0.2f, 0.25f } });   // touching the first in Russian too: apart it read as a second, tailless cloud (w28 p10)
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::wedding::nika_call, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await nika(Say { .text = "а в дискорде ко мне слетаются задроты", .at = Point { 0.72f, 0.1f }, .width = 0.55f, .tailAt = Point { 0.55f, 0.275f } });
    co_await narrate("Он ведь тоже задрот. Она знает. Ей, кажется, норм.", Point { 0.68f, 0.84f }, 0.62f);   // a column, not a strip (letterer lz2)
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::wedding::nika_call_sheepish, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await nika(Say { .text = "…извини. я чё-то вывалила.", .at = Point { 0.3f, 0.1f }, .tailAt = Point { 0.44f, 0.24f } });

    auto call = co_await pick<world::wedding::NikaCall>(L, {
        { .text = "Дать совет", .pick = world::wedding::NikaAdvice {} },
        { .text = "«Это пиздец» и просто слушать", .pick = world::wedding::NikaHeard {} },
        { .text = "«А зачем ты мне это рассказываешь?»", .pick = world::wedding::NikaWhy {} },
    });
    page();
    co_await match(call,
                   [](world::wedding::NikaAdvice) { return advice(); },
                   [](world::wedding::NikaHeard) { return heard(); },
                   [](world::wedding::NikaWhy) { return why(); });

    // one wide frame: two crops of the same sleeping Nika side by side read as a mirrored double (reader wave w3-C, п. 7)
    // the corridor is a tall frame: in a strip her head was cut off and the light under the door was not in it
    // (reader wave w7-C)
    music("tender");   // she is asleep, the call is over: the house, the light under the door
    panel({ .rect = { 0.42f, 0.4f, 0.58f, 0.6f }, .bg = img::wedding::nika_asleep, .focus = { 0.48f, 0.55f }, .ignoreValidationErrors = true });
    // co_await narrate("Под конец она засыпает, не выключив камеру. Щека на руке, наушники съехали.", Point { 0.5f, 0.12f }, 0.8f);
    // co_await narrate("Он смотрит минуту.", Point { 0.72f, 0.1f }, 0.45f);   // the top of the right frame, read first: at its bottom it came after the corridor's caption (layout pass 1)
    panel({ .rect = { 0, 0.4f, 0.42f, 0.6f }, .bg = img::wedding::light_under_door, .focus = { 0.42f, 0.5f } });
    co_await narrate("Под дверью свет. Куня не стучит.", Point { 0.58f, 0.15f }, 0.66f);   // inside its own frame, level with «Он смотрит минуту» and left of it (layout pass 1); a column over the wall, not a strip (w13 c)
    // the screen goes off after she saw its light: «выключает сам» before the corridor frame put the light after it
    // (reader wave w8-C)
    co_await narrate("Потом он выключает сам.", Point { 0.47f, 0.935f }, 0.86f);   // wider and lower, off the light under the door (w33 c p12)
    co_return call;
}

}   // namespace story

KN_SANDBOX(ch4_nika) {
    story::Ledger L;
    co_await story::ch4NikaCall(L, story::meeting::chats::Result {});
}

KN_SANDBOX(ch4_nika_none) {
    story::Ledger L;
    co_await story::ch4NikaCall(L, story::meeting::chats::Result { .nika = story::meeting::chats::NikaNone {} });
}
