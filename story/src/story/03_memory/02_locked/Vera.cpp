// 5.3 «Вера»: the room where time really stopped. Two cups, one with lipstick. His story (in full, through the door,
// or not at all — by Ch5Door). Then Vera writes «привет, как ты?» ⭐ reply / ignore / show Kuni.
#include "story/02_world/04_care/Scenes.h"
#include "story/Achievements.h"
#include "story/03_memory/02_locked/Images.h"

using namespace kn;

namespace story {

namespace {

const Screen VERA_MSG { .kind = ScreenKind::PHONE, .title = "14:12", .notifications = {
    { "Вера", "привет, как ты?" },
} };

/// The things in the room. Always: this is the part that needs no words. She steps in, sees the cups, her hand stops
/// above the one with the lipstick (author 2026-12-01: three captions told what the frames showed).
Scene<> theRoom() {
    page();
    panel({ .rect = { 0, 0, 1, 0.32f }, .bg = img::locked::door_open, .focus = { 0.55f, 0.36f }, .zoom = 1.4f });
    co_await narrate("Сюда просто никто не заходил.", Point { 0.8436f, 0.3005f });
    panel({ .rect = { 0, 0.32f, 1, 0.34f }, .bg = img::locked::vera_room_kuni, .focus = { 0.55f, 0.5f }, .ignoreValidationErrors = true });
    fx(Fx::DOTS);
    co_await beat();
    panel({ .rect = { 0.5f, 0.66f, 0.5f, 0.34f }, .bg = img::locked::two_cups, .focus = { 0.4f, 0.55f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.66f, 0.5f, 0.34f }, .bg = img::locked::kuni_hand_hover, .focus = { 0.5f, 0.5f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    co_await beat();
}

/// The frames of the floor by her bed in daylight (floor_talk_day): his face, her face. One speaker's chain per frame,
/// each line on its speaker (author 2026-12-01: balloons of the two of them tangled on one frame).
constexpr Point HIM { 0.3f, 0.3f }, HER { 0.72f, 0.33f };

/// The rest of his story from the corridor (door_hall_sit): he sits by the door, she is inside. By day: there is no night
/// in the chapter (author 2026-12-01).
Scene<> storyThroughDoor() {
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::locked::door_hall_sit, .focus = { 0.65f, 0.55f }, .zoom = 1.4f });
    co_await narrate("Она так и сидит там, внутри.", Point { 0.8f, 0.1f }, 0.28f);
    co_await papik(Say { .text = "Её зовут Вера.", .at = Point { 0.4f, 0.3f }, .tailAt = Point { 0.62f, 0.42f } });
    co_await papik(Say { .text = "Первая, кто согласилась", .at = Point { 0.3f, 0.7f }, .join = true, .width = 0.32f, .tailAt = Point { 0.4f, 0.3f } });
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::locked::door_hall_sit, .focus = { 0.78f, 0.55f }, .zoom = 1.5f });
    co_await papik(Say { .text = "Пять лет вместе. Она как бы… существовала.", .at = Point { 0.5f, 0.15f }, .width = 0.8f, .tailAt = Point { 0.55f, 0.42f } });
    co_await papik(Say { .text = "А я ебашил как лошадь", .at = Point { 0.05f, 0.825f }, .join = true, .width = 0.4f, .tailAt = Point { 0.5375f, 0.1f } });
    // the cups alone: his voice from the corridor, off the right of the frame
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::locked::two_cups, .focus = { 0.35f, 0.5f } });
    co_await papik(Say { .text = "Потом я понял, что отношения — пустая трата времени", .at = Point { 0.5f, 0.2f }, .width = 0.6f, .tailAt = Point { 1.05f, 0.25f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.28f }, .bg = img::locked::two_cups_low_empty, .focus = { 0.5f, 0.35f } });   // nobody by the cups: he is in the corridor
    co_await papik(Say { .text = "…ну, я так решил", .at = Point { 0.82f, 0.25f }, .width = 0.25f, .tailAt = Point { 1.05f, 0.4f } });
    panel({ .rect = { 0, 0.28f, 1, 0.3f }, .bg = img::locked::door_hall_sit, .focus = { 0.8f, 0.6f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Она нормальная. Не думай. Просто мы не подошли друг другу.", .at = Point { 0.3f, 0.35f }, .width = 0.4f, .tailAt = Point { 0.55f, 0.5f } });
    // the door opens on its own frame: her hand pulls him in (author 2026-12-01: it was a caption)
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::locked::sleeve_tug_day, .focus = { 0.5f, 0.45f } });
    sound("door");
    co_await sfx("скри-ип", Point { 0.5f, 0.1f });   // over the top of the brown door swung into the room, above both heads
}

/// The rest of his story on the floor by her bed: his lines on his face, her face listening under them; the cups and
/// «…ну, я так решил» on a page of their own (w24 d).
Scene<> storyInTheRoom() {
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.6f }, .bg = img::locked::floor_talk_close_day, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "Пять лет вместе. Она как бы… существовала.", .at = Point { 0.5f, 0.9f }, .width = 0.6f, .tailAt = Point { 0.4875f, 0.7f } });   // under his face, not on it
    panel({ .rect = { 0, 0, 0.5f, 0.6f }, .bg = img::locked::floor_talk_day, .focus = HIM, .zoom = 1.4f });
    co_await papik(Say { .text = "А я ебашил как лошадь", .at = Point { 0.3f, 0.62f }, .width = 0.5f, .tailAt = Point { 0.5375f, 0.4375f } });
    co_await papik(Say { .text = "Потом я понял, что отношения — пустая трата времени", .at = Point { 0.45f, 0.84f }, .join = true, .width = 0.8f, .tailAt = Point { 0.3f, 0.62f } });
    // her face while he talks: the breath before the cups
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::locked::floor_kuni_listen_day, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::locked::two_cups, .focus = { 0.4f, 0.5f } });
    co_await beat();   // a click on the cups alone (Story.NoPanelIsPassedByTheCamera)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::locked::floor_talk_down_day, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "…ну, я так решил", .at = Point { 0.325f, 0.2869f }, .width = 0.3f, .tailAt = Point { 0.5375f, 0.4625f } });
    co_await papik(Say { .text = "Она нормальная. Не думай. Просто мы не подошли друг другу.", .at = Point { 0.2f, 0.675f }, .join = true, .width = 0.34f, .tailAt = Point { 0.325f, 0.2625f } });
}

/// «а чашки-то зачем оставил, а?» — «…не знаю» — «знаешь.»: each line on its speaker's own frame. `pause`: her long
/// silence before it (told in the room).
Scene<> askCups(bool pause) {
    page();
    float top = 0;
    if (pause) {
        panel({ .rect = { 0, 0, 1, 0.25f }, .bg = img::locked::floor_talk_day, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
        // co_await narrate("Куня молчит долго. Для неё — очень долго.", Point { 0.23f, 0.75f }, 0.4f);
        top = 0.25f;
    }
    const float row = (1 - top) / 3;
    // full-width strips, one speaker each: a half-width frame squeezed her line into a column of syllables
    panel({ .rect = { 0, top, 1, row }, .bg = img::locked::floor_kuni_listen_day, .focus = { 0.5f, 0.38f } });
    co_await kuni(Say { .text = "а чашки-то зачем оставил, а?", .at = Point { 0.175f, 0.475f }, .width = 0.26f, .tailAt = Point { 0.4125f, 0.4125f } });
    panel({ .rect = { 0, top + row, 1, row }, .bg = img::locked::floor_talk_close_day, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "…не знаю", .at = Point { 0.125f, 0.8f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.825f } });
    panel({ .rect = { 0, top + 2 * row, 1, row }, .bg = img::locked::floor_kuni_check_day, .focus = { 0.5f, 0.38f } });
    co_await kuni(Say { .text = "знаешь.", .at = Point { 0.2f, 0.5f }, .width = 0.2f, .tailAt = Point { 0.38f, 0.5f } });
}

/// His story, the canon lines, told right away by day. `throughDoor`: he says it from the corridor, she is inside.
Scene<> hisStory(bool throughDoor) {
    if (throughDoor) {
        co_await storyThroughDoor();
        co_await askCups(false);
        co_return;
    }
    page();
    // he steps over the threshold he would not cross a minute ago and sits down by her
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::locked::papik_step_in, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::locked::floor_talk_day, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "Её зовут Вера.", .at = Point { 0.12f, 0.15f }, .tailAt = Point { 0.25f, 0.25f } });
    co_await papik(Say { .text = "Первая, кто согласилась", .at = Point { 0.17f, 0.55f }, .join = true, .width = 0.3f, .tailAt = Point { 0.12f, 0.15f } });
    co_await storyInTheRoom();
    co_await askCups(true);
}

/// «Не подошли» taken back as «просто за компом было интереснее», and the cups, said out loud: the answer to her «знаешь.» (wave 1 D). One chain per frame (author
/// 2026-12-01).
Scene<> whyCups() {
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::locked::floor_talk_day, .focus = HIM, .zoom = 1.3f });
    co_await papik(Say { .text = "А чашки…", .at = Point { 0.7638f, 0.175f }, .tailAt = Point { 0.5625f, 0.3f } });
    co_await papik(Say { .text = "Пока вторая стоит, мне кажется, как будто она вышла...", .at = Point { 0.6855f, 0.675f }, .join = true, .width = 0.3f, .tailAt = Point { 0.7625f, 0.175f } });
    co_await papik(Say { .text = "...и скоро вернётся.", .at = Point { 0.225f, 0.85f }, .join = true, .width = 0.3f, .tailAt = Point { 0.6855f, 0.675f } });   // close under the 2nd: a tail across the frame read as one to his mouth (w2d, both readers)
    panel({ .rect = { 0, 0.36f, 1, 0.3f }, .bg = img::locked::two_cups, .focus = { 0.4f, 0.5f } });
    co_await papik(Say { .text = "Уберу — значит, всё. А я не готов.", .at = Point { 0.8f, 0.3f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.5f } });
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::locked::floor_kuni_check_day, .focus = { 0.5f, 0.38f } });
    co_await kuni(Say { .text = "и не только про чашки, да?", .at = Point { 0.2f, 0.4f }, .width = 0.26f, .tailAt = Point { 0.38f, 0.45f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::locked::floor_talk_down_day, .focus = { 0.5f, 0.45f } });
    // after «знаешь.» the cliché gives way: «не подошли» was a nice word for «за компом было интереснее» (the motif of Race, EpilogueJumpYara; author 2026-12-07: «просто компик интереснее», no AI «не тут»)
    co_await papik(Say { .text = "«Не подошли» — это я красиво сказал.", .at = Point { 0.225f, 0.175f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.4f } });
    co_await papik(Say { .text = "Просто за компом было интереснее.", .at = Point { 0.2f, 0.45f }, .join = true, .width = 0.3f, .tailAt = Point { 0.22f, 0.13f } });
    co_await papik(Say { .text = "Она говорит, я киваю. Не слышу.", .at = Point { 0.2f, 0.77f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.45f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::locked::two_cups_low_day, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    co_await beat();
}

/// «Не твоё дело»: no story. Just the room, the day on the floor, and the two of them in it.
Scene<> noStory() {
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::locked::floor_talk_day, .focus = { 0.5f, 0.45f } });
    co_await narrate("Он ничего не рассказывает.", Point { 0.5f, 0.1f }, 0.3f);
    panel({ .rect = { 0, 0.3f, 1, 0.23f }, .bg = img::locked::floor_kuni_listen_day, .focus = { 0.5f, 0.38f } });
    co_await kuni(Say { .text = "а чашки-то зачем оставил, а?", .at = Point { 0.8f, 0.35f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.45f } });
    panel({ .rect = { 0, 0.53f, 1, 0.23f }, .bg = img::locked::floor_talk_close_day, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "…не знаю", .at = Point { 0.15f, 0.6f }, .width = 0.2f, .tailAt = Point { 0.32f, 0.6f } });
    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = img::locked::two_cups, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    // co_await narrate("Так они и сидят. Долго.", Point { 0.2f, 0.75f }, 0.3f);
}

/// What he sends and what comes back: each on its own frame of the phone (author 2026-12-01: three boxes over one screen).
Scene<> replied() {
    co_await papik(Say { .text = "норм. ты?", .at = Point { 0.86f, 0.2f }, .width = 0.2f, .tailAt = Point { 1.05f, 0.09f } });   // his hand holds the phone: he is below the frame
    co_await narrate("Отправил.", Point { 0.14f, 0.8f }, 0.2f);
    panel({ .rect = { 0, 0.36f, 1, 0.36f }, .bg = img::locked::phone_close_day, .focus = { 0.5267f, 0.5218f }, .zoom = 1.1256f });
    screen({ .kind = ScreenKind::PHONE, .title = "14:14", .notifications = {
        { "Вера", "тоже. просто вспомнила. рада, что ты норм" },   // her answer alone: above it the old message read as sent later (author 2026-12-01)
    } }); screenArea({ 0.329f, -0.1314f, 0.3994f, 1.306f });
    screenArea(Rect { 0.329f, -0.1314f, 0.3994f, 1.306f });
    sound("buzz");
    co_await narrate("Всё. Больше ничего. Он выдыхает так, будто держал этот воздух полтора года.", Point { 0.15f, 0.5f }, 0.27f);
}

Scene<> ignored() {
    co_await narrate("Он кладёт телефон экраном вниз. На пол, между ними.", Point { 0.85f, 0.15f }, 0.25f);
    // co_await narrate("Куня кладёт свою руку поверх его руки. На телефоне. И не убирает.", Point { 0.15f, 0.72f }, 0.28f);
}

/// The two of them over the phone, each line on its speaker's face, in reading order, he on the right, she on the left
/// (wave 3 D: the four lines of the chapter's main exchange hung over a phone with no faces). `top`, `h`: the rows. The
/// second row is taller and her «а ты проверь» gets most of it: the chapter ends on her face (full-w8-D p. 57: the same
/// face grid twice).
Scene<> shown(float top, float h) {
    const float first = h * 0.4f, second = h - first;
    // he turns to her with the phone: his face on floor_talk closed the two pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0.5f, top, 0.5f, first }, .bg = img::locked::floor_talk_ask_day, .focus = { 0.36f, 0.2f }, .zoom = 1.8f });
    // layout pass 1: both lines wider and lower: in the short row «…ответь» ran off the page edge, «Чё отвечать?» over the seam
    co_await papik(Say { .text = "Чё отвечать?", .at = Point { 0.82f, 0.66f }, .width = 0.36f, .tailAt = Point { 0.6125f, 0.5375f } });   // into the corner, off the right of his face, two lines, not a hyphenated column (w14 d)   // under his face on the right   // right of his head: at 0.745 the English cloud lay on his hair and eye   // off his face mark (layout pass 2)
    panel({ .rect = { 0, top, 0.5f, first }, .bg = img::locked::floor_talk_day, .focus = { 0.63f, 0.3f }, .zoom = 2.2f });
    co_await kuni(Say { .text = "…ответь, что ты не один", .at = Point { 0.28f, 0.66f }, .width = 0.48f, .tailAt = Point { 0.625f, 0.625f } });   // narrower: a flat strip (w22 d)   // off her face (layout pass 2); wider and lower, level with «Чё отвечать?»: it stood above it, into the frame above (w14 d)
    panel({ .rect = { 0.64f, top + first, 0.36f, second }, .bg = img::locked::floor_talk_close_day, .focus = { 0.5f, 0.62f }, .zoom = 1.1207f });   // his face higher: the English «Is that true?» lay on his mouth (w14 d)
    co_await papik(Say { .text = "Это правда?", .at = Point { 0.5f, 0.86f }, .width = 0.56f, .tailAt = Point { 0.5f, 0.66f } });   // two lines, not a flat strip (w22 d)
    panel({ .rect = { 0, top + first, 0.64f, second }, .bg = img::locked::floor_kuni_check_day, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "а ты проверь", .at = Point { 0.225f, 0.575f }, .width = 0.35f, .tailAt = Point { 0.525f, 0.5f } });   // two lines, not a flat strip (w22 d)
}

}   // namespace

Scene<memory::locked::Vera> ch5VeraRoom(Ledger& L, const memory::locked::Door& door) {
    co_await theRoom();
    co_await match(door,
                   [](memory::locked::DoorTold) { return hisStory(false); },
                   [](memory::locked::DoorNotYours) { return noStory(); },
                   [](memory::locked::DoorSilent) { return hisStory(true); });
    if (!std::holds_alternative<memory::locked::DoorNotYours>(door)) co_await whyCups();

    // the quiet, then the buzz breaks it: the phone, his shock under it
    page();
    panel({ .rect = { 0, 0, 1, 0.28f }, .bg = img::locked::two_cups_low_day, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.28f, 1, 0.36f }, .bg = img::locked::phone_close_day, .focus = { 0.5267f, 0.5218f }, .zoom = 1.1256f });
    screen(VERA_MSG); screenArea(Rect { 0.329f, -0.1314f, 0.3994f, 1.306f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.56f, 0.62f });
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::locked::floor_talk_sweat_day, .focus = { 0.36f, 0.25f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…ну охуеть теперь", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.3f }, .tailAt = Point { 0.3f, 0.3f } });

    auto vera = co_await choose<memory::locked::Vera>(L, {
        { .text = "Показать Куне", .pick = memory::locked::VeraShown {} },
        { .text = "Ответить", .pick = memory::locked::VeraReplied {} },
        { .text = "Не отвечать", .pick = memory::locked::VeraIgnored {} },
    });

    page();
    if (std::holds_alternative<memory::locked::VeraShown>(vera)) achievement(achievements::NO_SECRETS);
    float cupsTop = 0.62f;
    if (std::holds_alternative<memory::locked::VeraShown>(vera)) {
        co_await shown(0, 0.62f);   // their faces, the phone is in the frame above
    } else if (std::holds_alternative<memory::locked::VeraReplied>(vera)) {
        panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::locked::phone_close_day, .focus = { 0.5267f, 0.5218f }, .zoom = 1.1256f });
        screen(VERA_MSG); screenArea({ 0.329f, -0.1314f, 0.3994f, 1.306f });
        co_await replied();
        cupsTop = 0.72f;
    } else {
        panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::locked::hand_on_phone_close, .focus = { 0.5267f, 0.5218f }, .zoom = 1.1256f });
        co_await ignored();
    }

    // the cups from the floor where they sit, or in her hands
    const bool cupsTaken = std::holds_alternative<memory::locked::VeraReplied>(vera);
    panel({ .rect = { 0, cupsTop, 1, 1 - cupsTop }, .bg = cupsTaken ? img::locked::two_cups_taken_day : img::locked::two_cups_low_day, .focus = { 0.5f, 0.4f } });
    if (cupsTaken) {
        sound("dishes");
        // co_await narrate("Куня молча забирает обе чашки и уносит мыть. Он не останавливает.", Point { 0.15f, 0.45f }, 0.275f);
    } else {
        co_await narrate("Чашки остаются на тумбочке. Пока.", Point { 0.14f, 0.5f }, 0.26f);
    }
    co_return vera;
}

}   // namespace story

KN_SANDBOX(ch5_vera) {
    story::Ledger L;
    co_await story::ch5VeraRoom(L, story::memory::locked::DoorTold {});
}

KN_SANDBOX(ch5_vera_not_yours) {
    story::Ledger L;
    co_await story::ch5VeraRoom(L, story::memory::locked::DoorNotYours {});
}

KN_SANDBOX(ch5_vera_silent) {
    story::Ledger L;
    co_await story::ch5VeraRoom(L, story::memory::locked::DoorSilent {});
}
