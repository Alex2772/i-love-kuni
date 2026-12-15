// 5.4 «Выгорание»: a montage of days, the tooth, he wakes up with his head on her lap (📚), the soup. ⭐ Ch5Food.
// After the soup at care ≥ dentistCare he books the dentist himself: one small panel, no comment.
#include "Scenes.h"
#include "story/02_world/04_care/Images.h"
#include "story/01_meeting/05_chats/Images.h"

using namespace kn;

namespace story {

namespace {

Scene<> ate() {
    // co_await narrate("Он ест. Медленно. На одну сторону.", Point { 0.5f, 0.13f });   // between their heads: the frame is shorter now (w20 c)
    co_await narrate("Она смотрит, как он ест. Как кошка на мышь.", Point { 0.42f, 0.75f });   // under the first, on the table between them (w20 c)
    // the exchange gets two close-ups under the wide frame, his on the right (read first): across the wide frame her tail ran half the panel to her (w20 c, author)
    panel({ .rect = { 0.5f, 0.8f, 0.5f, 0.2f }, .bg = img::care::soup_eat, .focus = { 0.3f, 0.4f }, .zoom = 1.2f });   // both heads stay in: a lone head turns the whole frame into its face
    co_await papik(Say { .text = "Чё", .at = Point { 0.6f, 0.45f }, .tailAt = Point { 0.45f, 0.6f } });   // between their faces (w20 c)
    panel({ .rect = { 0, 0.8f, 0.5f, 0.2f }, .bg = img::care::soup_eat, .focus = { 0.7f, 0.3f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "ничё. жуй.", .at = Point { 0.375f, 0.7501f }, .width = 0.2f, .tailAt = Point { 0.5625f, 0.5f } });   // under her face, a short tail (w20 c)
}

/// Two frames: the refusal, then the soup coming back until he gives in.
Scene<> snapped() {
    panel({ .rect = { 0, 0.4155f, 1, 0.3345f }, .bg = img::care::soup_stare, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Я не хочу.", .at = Point { 0.55f, 0.15f }, .tailAt = Point { 0.375f, 0.325f } });
    co_await kuni(Say { .text = "ок.", .at = Point { 0.5f, 0.5f }, .tailAt = Point { 0.6125f, 0.35f } });
    // co_await narrate("Она уносит тарелку. Через час приносит снова. Через час — снова. Тот же суп, горячий.", Point { 0.5f, 0.86f }, 0.5f);
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::care::soup_stare, .focus = { 0.6f, 0.35f }, .zoom = 1.4f });
    co_await narrate("На третий раз он ест. Чтобы она отстала.", Point { 0.9f, 0.25f });
    co_await kuni(Say { .text = "ну вот. видишь. живой. почти.", .at = Point { 0.325f, 0.675f }, .tailAt = Point { 0.5125f, 0.3875f } });
}

/// His question, her pause, her answer: a close frame of the two of them; the shared bowl gets its own frame below.
Scene<> askedIfAte() {
    panel({ .rect = { 0, 0.4155f, 1, 0.3345f }, .bg = img::care::soup_stare, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await papik(Say { .text = "А сама-то ела?", .at = Point { 0.55f, 0.175f }, .tailAt = Point { 0.3875f, 0.3375f } });
    // co_await narrate("Она замирает. Её об этом никто никогда не спрашивал.", Point { 0.5f, 0.45f }, 0.3f);
    co_await kuni(Say { .text = "…а я не знаю, положено ли мне", .at = Point { 0.5f, 0.7f }, .tailAt = Point { 0.6625f, 0.325f } });
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::care::one_bowl, .focus = { 0.5f, 0.5f } });
    co_await narrate("Он молча двигает к ней вторую ложку.", Point { 0.84f, 0.25f });
    co_await narrate("Они едят из одной тарелки. Молча. Она — осторожно, как будто суп может укусить.", Point { 0.175f, 0.575f }, 0.325f);   // wider: the column ran out of the panel bottom
}

}   // namespace

Scene<world::care::Food> ch5Burnout(Ledger& L, bool& dentist) {
    music("tension");
    page(Transition::FADE);   // time passes (w15: дни слипаются)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::care::laptop_day, .focus = { 0.5f, 0.45f } });
    sound("keys");
    co_await narrate("Потом дни слипаются.", Point { 0.8754f, 0.1566f });

    panel({ .rect = { 0.5f, 0.3f, 0.5f, 0.24f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.1f, 1 } }, .bg = img::care::plates_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f, .ignoreValidationErrors = true });
    // co_await narrate("Тарелка. Не тронута.", Point { 0.775f, 0.175f });

    panel({ .rect = { 0, 0.3f, 0.55f, 0.24f }, .quad = { { 0, 0 }, { 0.9091f, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::care::plates, .focus = { 0.4395f, 0.7991f }, .zoom = 3.5325f });
    co_await narrate("Она уносит. Приносит новую.", Point { 0.757f, 0.2381f });

    // the new plate right, read first: it answers «Приносит новую» of the row above (w16 c: the laptop right came between)
    panel({ .rect = { 0.65f, 0.54f, 0.35f, 0.22f }, .bg = img::care::plates, .focus = { 0.5196f, 0.7447f }, .zoom = 1.9997f, .ignoreValidationErrors = true });
    // co_await narrate("Новая. Не тронута.", Point { 0.7f, 0.2012f });   // the panel moved right (w16 c)

    panel({ .rect = { 0, 0.54f, 0.65f, 0.22f }, .bg = img::care::laptop_day, .focus = { 0.6614f, 0.4798f }, .zoom = 1.4767f, .ignoreValidationErrors = true });
    // co_await narrate("Два часа дня. Он в ноуте.", Point { 0.775f, 0.38f }, 0.425f);   // lower than «Новая» across the gutter (w16 c)

    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = img::care::tooth, .focus = { 0.5f, 0.45f } });
    // the box up in the corner, his «потом» clearly under its top, the punchline under that (layout pass 1: his line
    // stood higher than the box and was read first)
    co_await narrate("Зуб болит вторую неделю. Жуёт на одну сторону.", Point { 0.8584f, 0.32f });
    co_await papik(Say { .text = "Потом схожу", .at = Point { 0.1762f, 0.425f }, .width = 0.2f, .tailAt = Point { 0.3015f, 0.5715f } });
    co_await narrate("«Потом» не наступает.", Point { 0.1564f, 0.78f });

    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::care::laptop_day, .focus = { 0.45f, 0.5f }, .zoom = 1.3f });
    // the text says what laptop_day and wake_lap draw (wave 3 D: «лицо на руке» over him typing with both hands, «голова
    // не на руке» over his cheek on his own palm in her lap)
    co_await narrate("Серый день. Глаза слипаются. Код плывёт.", Point { 0.9f, 0.17f }, 0.19f);   // a column on the window right of his head: it lay on his hair (w28 p72)
    co_await papik(Say { .text = "Ещё одну функцию. И спать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.445f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.6375f, 0.4f } });   // by his head over the shelves: low left it floated far off him (w34 c p75)

    panel({ .rect = { 0, 0.34f, 1, 0.46f }, .bg = img::care::wake_lap, .focus = { 0.5f, 0.5f } });
    music("tender");
    co_await narrate("Он не помнит, как уснул. Просыпается утром.", Point { 0.2647f, 0.2196f });   // wake_lap is a grey morning: «до рассвета» under daylight (full-w10 c, 2 readers)

    panel({ .rect = { 0.5f, 0.8f, 0.5f, 0.2f }, .bg = img::care::wake_lap, .focus = { 0.75f, 0.5f }, .zoom = 2.f, .ignoreValidationErrors = true });   // the closed laptop close up: the frame says it

    panel({ .rect = { 0, 0.8f, 0.5f, 0.2f }, .bg = img::care::wake_lap, .focus = { 0.35f, 0.4f }, .zoom = 2.f });
    // not the box once more (full-w8-D p. 7: «Я не помню…» repeated «Он не помнит, как уснул»)
    co_await papik(Say { .text = "Не вставать. Ещё минуту.", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.275f }, .tailAt = Point { 0.75f, 0.7375f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4155f }, .bg = img::care::soup_stare, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    sound("dishes");
    // co_await narrate("Потом она приносит суп. Встаёт рядом, руки скрещены.", Point { 0.905f, 0.3f }, 0.18f);   // a column top right, off her crossed arms (w16 c)
    // co_await narrate("Смотрит.", Point { 0.1059f, 0.5f });

    auto food = co_await choose<world::care::Food>(L, {
        { .text = "Принять", .pick = world::care::FoodAte {} },
        { .text = "Огрызнуться", .pick = world::care::FoodSnap {} },
        { .text = "«А сама-то ела?»", .pick = world::care::FoodAskedIfAte {} },
    });

    if (std::holds_alternative<world::care::FoodAte>(food)) {   // the other two answers lay out their own two frames
        panel({ .rect = { 0, 0.4155f, 1, 0.3845f }, .bg = img::care::soup_eat, .focus = { 0.5f, 0.3f } });   // the spoon in his hand: «Он ест» (wave 6 D)   // shorter: her answer got its own frame below (w20 c)
    }
    co_await match(food,
                   [](world::care::FoodAte) { return ate(); },
                   [](world::care::FoodSnap) { return snapped(); },
                   [](world::care::FoodAskedIfAte) { return askedIfAte(); });

    KN_IF(L.bonds.papikSelfCare >= Thresholds::dentistCare) {
        page();
        panel({ .rect = { 0.4f, 0, 0.6f, 0.3f }, .bg = img::chats::phone, .focus = { 0.53f, 0.36f }, .zoom = 1.9f });   // day: the 11:02 phone in daylight (second_week::phone is the candlelit guest room)
        screen({ .kind = ScreenKind::PHONE, .title = "11:02", .notifications = {
            { "Стоматология", "Запись подтверждена: четверг, 10:30" },
        } }); screenArea({ 0.34f, 0.15f, 0.38f, 0.54f });
        sound("buzz");
        co_await sfx("вжжж", Point { 0.18f, 0.85f });   // the confirmation comes in (full-w8-D p. 9)
        co_await narrate("Записался сам.", Point { -0.4846f, 0.848f });   // left onto the screen, off the thumb holding the phone (w16 c)   // whose booking (wave 5 D: a bare «…» left it to Kuni); under the card: top right it covered «подтверждена» (layout pass 3)
        // his face at the laptop, then the wide shot under it (wave 7 D: the tooth still from the page before, again, with a
        // differently drawn face)
        panel({ .rect = { 0, 0, 0.4f, 0.3f }, .bg = img::care::laptop_day, .focus = { 0.57f, 0.36f }, .zoom = 2.4f });
        // co_await narrate("Без комментариев.", Point { 0.6365f, 0.1365f });
        panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::care::laptop_day, .focus = { 0.5f, 0.5f } });
        co_await narrate("Сегодня он сам закроет ноут вовремя. Впервые за две недели.", Point { 0.8524f, 0.1039f });
        L.apply(world::care::DentistBooked {});
        dentist = true;
    }
    co_return food;
}

}   // namespace story

KN_SANDBOX(ch5_burnout) {
    story::Ledger L;
    bool dentist = false;
    co_await story::ch5Burnout(L, dentist);
}
