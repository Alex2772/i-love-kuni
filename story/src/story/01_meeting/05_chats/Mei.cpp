// 3.4б «Мэй» ⭐: the evening after Nika she writes first, in Russian, kindly. Nothing about her looks like a scam: she asks
// about the cat, not about money. By his list of thirteen she fits better than Nika: that is the trap. ⭐ Ch3Mei.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

namespace {

Scene<> answered() {
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::phone_evening, .focus = { 0.4944f, 0.4916f }, .zoom = 1.2f });
    screen(sc::chat("19:20", { { "Вы", "Привет) не за что извиняться" }, { "Мэй", "Ура 😊 а кота как зовут?" },
                               { "Вы", "просто Кот" },
                               { "Мэй", "ахаха. у меня в детстве был Кот. тоже просто Кот" },
                               { "Мэй", "значит, у нас много общего))" } })); screenArea({ 0.3458f, 0.2821f, 0.3542f, 0.4177f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.175f, 0.025f });   // left of the screen, on his thumb: at 0.19 its last letter lay on «Вы / привет)» (letterer lz2)   // over the window, above his thumb: at the bottom it covered «Мэй» (full-w7-B p. 43)   // on his thumb left of the phone: under it on the right it hid Mei's last message (full-w6-B p. 43)   // under the phone: at the top it covered the clock (full-w5-B p. 43); the panel must be followed by a click, or the page turns past it
    // co_await narrate("Она отвечает сразу, и не про деньги и не про дом. Про кота.", Point { 0.85f, 0 });
    // co_await papik(Say { .text = "Обычно такие пишут «hi handsome» через минуту. Эта — про кота.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.775f }, .noTail = true });

    // his own face after the chat: stunned on the right, suspicious on the left
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 1 }, .bg = img::chats::papik_phone_eve, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "херасе.", .at = Point { 0.75f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.64f, 0.3f } });
    panel({ .rect = { 0, 0, 0.5f, 1 }, .bg = img::chats::papik_phone_eve_squint, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "с каких пор тянки первыми пишут?", .at = Point { 0.4f, 0.85f }, .width = 0.45f, .tailAt = Point { 0.525f, 0.5375f } });
}

Scene<> silence() {
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::phone_evening, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    screen(sc::chat("19:22", { { "Мэй", "если не хочешь — ничего страшного 🌸" }, { "Мэй", "хорошего вечера, и коту тоже" } }));
    co_await narrate("Он кладёт телефон экраном вниз. На стекле ещё секунду светится: «хорошего вечера, и коту тоже».");
    co_await narrate("Больше она не пишет. Ни в этот вечер, ни потом.");
}

/// «Пункты». Not a choice: he just catches himself counting, and the player sees how well she fits.
Scene<> counting(const meeting::chats::Nika& nika) {
    page(Transition::FADE);   // time passes (w14: through the black)
    // two full-width frames under one slanted gutter: the slanted left edges left two empty white triangles (w18 b, both readers)
    panel({ .rect = { 0, 0, 1, 0.6f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0.7f } }, .bg = img::chats::study_laptop, .focus = { 0.5f, 0.5f } });
    screen(sc::list13(13, 9));
    co_await narrate("Ночью он сверяет её со своим списком. Тринадцать пунктов.", Point { 0.71f, 0.16f }, 0.32f);   // wider to the right: the boxes under it stuck out past its right edge (passed zone, w28b2 p. 91)
    co_await narrate("Не курит. Пишет первой. Про деньги не спрашивает.", Point { 0.655f, 0.455f }, 0.3f);   // wider, not further right: its right edge is the limit for the thought under it (passed zone, w30 a p. 29)   // left, on the laptop screen: its right edge stuck out past the caption above (a staircase) and lay on his neck (w29b p. 91)   // higher: the thought under it ran over its lines (w18 b)
    // the screen with the list and its two boxes on a page with his thought; the score on the next page: on the list
    // the thought lay on the ends of points 10–15, and under it, on his desk frame, there was no room for three boxes (w33b p. 92)
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .quad = { { 0, 0 }, { 1, 0.31f }, { 1, 1 }, { 0, 1 } }, .bg = img::chats::study_night, .focus = { 0.5f, 0.55f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Мозг не выносит. За час ни одного «а почему ты не ответил».", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.45f }, .width = 0.34f, .tailAt = Point { 0.55f, 0.55f } });   // over the bookshelf left of him at the desk
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::chats::study_night, .focus = { 0.55f, 0.5f } });
    co_await narrate("Не из его города. Остальное сходится. Двенадцать из тринадцати.", Point { 0.78f, 0.12f }, 0.34f);   // top right, over the window wall
    if (!std::holds_alternative<meeting::chats::NikaNone>(nika)) {
        co_await papik(Say { .text = "У Ники — девять. Это ничего не значит. Это просто арифметика.", .kind = BubbleKind::THOUGHT, .at = Point { 0.27f, 0.4f }, .width = 0.38f, .tailAt = Point { 0.4875f, 0.5f } });   // under the caption and left of its right edge, the circles to him at the desk
    } else {
        co_await papik(Say { .text = "Это ничего не значит. Это просто арифметика.", .kind = BubbleKind::THOUGHT, .at = Point { 0.27f, 0.4f }, .width = 0.38f, .tailAt = Point { 0.58f, 0.56f } });
    }
}

}   // namespace

Scene<meeting::chats::MeiHello> ch3Mei(Ledger& L, const meeting::chats::Nika& nika) {
    music("daily");
    page(Transition::FADE);   // time passes (w15: 19:12, вечер после ночного созвона)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::mei_profile_evening, .focus = { 0.4941f, 0.4664f }, .zoom = 1.1041f });
    screen(sc::chat("19:12", { { "Мэй", "Привет! Извини, что пишу первая 🙈" },
                               { "Мэй", "увидела аватарку твою с котом и не смогла себя удержать" },
                               { "Мэй", "я Мэй. шью одежду в Сингапуре. русский у меня от бабушки, она в Томске преподавала" },
                               { "Мэй", "если путаю падежи — прости))" } })); screenArea({ 0.3502f, 0.2385f, 0.367f, 0.4606f });
    sound("buzz");
    // co_await narrate("Вечер. Инстаграм. Заявка от mei.designs.sg: девушка у окна, на подоконнике чашка и эскизы. Фото как фото, не каталог.", Point { 0.861f, 0.325f });
    // co_await narrate("Пишет по-русски. Чуть странно строит фразы. Это почему-то располагает.", Point { 0.1432f, 0.2254f });
    // co_await papik(Say { .text = "Ответить? Нет. Да. Нет. Кто так пишет, «не смогла себя удержать»?", .kind = BubbleKind::THOUGHT, .at = Point { 0.1923f, 0.6436f }, .tailAt = Point { 0.1923f, 1.05f } });   // his own look: he is the camera, off the bottom

    auto hello = co_await pick<meeting::chats::MeiHello>(L, {
        { .text = "«Привет) не за что извиняться»", .pick = meeting::chats::MeiAnswer {} },
        { .text = "(не отвечать)", .pick = meeting::chats::MeiSilence {} },
    });
    co_await match(hello,
                   [](meeting::chats::MeiAnswer) { return answered(); },
                   [](meeting::chats::MeiSilence) { return silence(); });
    if (!std::holds_alternative<meeting::chats::MeiSilence>(hello)) co_await counting(nika);
    co_return hello;
}

}   // namespace story

KN_SANDBOX(ch3_mei) {
    story::Ledger L;
    co_await story::ch3Mei(L, story::meeting::chats::Nika { story::meeting::chats::NikaStarted {} });
}
// Kuni was here 😸
