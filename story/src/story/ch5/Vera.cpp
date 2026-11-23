// 5.3 «Вера»: the room where time really stopped. Two cups, one with lipstick. His story (in full, through the door,
// or not at all — by Ch5Door). Then Vera writes «привет, как ты?» ⭐ reply / ignore / show Kuni.
#include "Scenes.h"
#include "story/Achievements.h"
#include "story/images/Ch5.h"

using namespace kn;

namespace story {

namespace {

const Screen VERA_MSG { .kind = ScreenKind::PHONE, .title = "02:14", .notifications = {
    { "Вера", "привет, как ты?" },
} };

/// The things in the room. Always: this is the part that needs no words.
Scene<> theRoom() {
    page();
    // the room from the door, the cups left out of the crop: they get their own frame below (wave 7 D: the cups twice)
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::ch5::door_open, .focus = { 0.55f, 0.36f }, .zoom = 1.4f });
    co_await narrate("Сюда просто никто не заходил.", Point { 0.8436f, 0.3005f });

    panel({ .rect = { 0.45f, 0.42f, 0.55f, 0.3f }, .bg = img::ch5::two_cups, .focus = { 0.27f, 0.58f }, .zoom = 1.4f });
    co_await narrate("Две чашки. На одной след помады.", Point { 0.74f, 0.24f });

    panel({ .rect = { 0, 0.42f, 0.45f, 0.3f }, .bg = img::ch5::door_open, .focus = { 0.72f, 0.6f }, .zoom = 2.f });
    // only what the frame shows (wave 2 D: «женская заколка» was not drawn)

    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::ch5::vera_room_kuni, .focus = { 0.55f, 0.63f } });   // she whole, head to shoes: cut at the shoulders she was a speck (w20 d, both readers)
    fx(Fx::DOTS);
    co_await narrate("Куня ничего не трогает.", Point { 0.84f, 0.2f });   // up on the wall, off the door knob (w20 d)
}

/// The rest of his story, told that night (ночью, as hisStory says) from the corridor (door_hall_night): he sits by the
/// door, she is inside.
Scene<> storyThroughDoor() {
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.32f }, .bg = img::ch5::door_hall_night, .focus = { 0.78f, 0.55f }, .zoom = 1.5f });   // 1.5, not 2: his face filled the frame and «А я ебашил…» broke into a letter column beside it
    // on his face, short tails to his head; a step down to the right (layout pass 1: one over the other they overlapped and
    // the first ran over the seam)
    co_await papik(Say { .text = "Пять лет вместе. Она как бы… существовала.", .at = Point { 0.5f, 0.18f }, .width = 0.9f, .tailAt = Point { 0.52f, 0.46f } });
    co_await papik(Say { .text = "А я ебашил как лошадь", .at = Point { 0.8f, 0.64f }, .join = true, .width = 0.38f, .tailAt = Point { 0.61f, 0.56f } });

    panel({ .rect = { 0, 0.4f, 0.5f, 0.32f }, .quad = { { 0, 0 }, { 1, 0.125f }, { 1, 1 }, { 0, 1 } }, .bg = img::ch5::two_cups_night, .focus = { 0.3356f, 0.5f } });
    // the cups alone: his voice from the corridor, off the right of the frame
    // inside the cups' frame (layout pass 1: at x 0.75 it ran over the gutter onto his frame)
    co_await papik(Say { .text = "Потом я понял, что отношения — пустая трата времени", .at = Point { 0.56f, 0.3f }, .width = 0.62f, .tailAt = Point { 1.05f, 0.3f } });
    co_await papik(Say { .text = "…ну, я так решил", .at = Point { 0.66f, 0.82f }, .tailAt = Point { 1.05f, 0.85f } });

    // the frame on the right ends higher: this one takes the whole row (the right half stood empty)
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::ch5::door_hall_night, .focus = { 0.75f, 0.55f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Она нормальная. Не думай. Просто я был не тут.", .at = Point { 0.35f, 0.35f }, .tailAt = Point { 0.6f, 0.5f } });   // to him on the corridor floor
}

/// The rest of his story on the floor by her bed. A silent frame of the cups after «существовала», before «ебашил»
/// (full-w8-D p. 55, both readers: four lines in a row with no breath).
Scene<> storyInTheRoom() {
    panel({ .rect = { 0.5f, 0.35f, 0.5f, 0.37f }, .quad = { { 0, 0 }, { 1, 0.1351f }, { 1, 1 }, { 0, 1 } }, .bg = img::ch5::floor_talk, .focus = { 0.36f, 0.32f }, .zoom = 1.7f });
    co_await papik(Say { .text = "Пять лет вместе. Она как бы… существовала.", .at = Point { 0.7f, 0.66f }, .tailAt = Point { 0.5f, 0.42f } });   // under his face, not on it

    panel({ .rect = { 0, 0.4f, 0.5f, 0.32f }, .quad = { { 0, 0 }, { 1, 0.125f }, { 1, 1 }, { 0, 1 } }, .bg = img::ch5::two_cups_night, .focus = { 0.3356f, 0.5f } });
    co_await beat();   // a click on the cups alone (Story.NoPanelIsPassedByTheCamera)

    // 1.4 (w14 d; 2.0 in w12 d EN: at 2.4 «Потом я понял…» lay on his chin)
    panel({ .rect = { 0.35f, 0.72f, 0.65f, 0.28f }, .bg = img::ch5::floor_talk, .focus = { 0.25f, 0.28f }, .zoom = 1.9f });   // wider, he at its right edge: his two lines in one chain on the wall left of him, not over him (w22 d)   // he smaller and on the right: the frame's left and bottom for his two lines (w14 d)
    // layout pass 2: narrower, right of his face (it covered his eye); the second wider, so the two don't meet in English
    co_await papik(Say { .text = "А я ебашил как лошадь", .at = Point { 0.23f, 0.2f }, .width = 0.42f, .tailAt = Point { 0.52f, 0.42f } });   // left of his face (w14 d); off his head (w22 d)
    // wider and higher: in English it ran out of the page bottom (layout pass 1)
    co_await papik(Say { .text = "Потом я понял, что отношения — пустая трата времени", .at = Point { 0.24f, 0.67f }, .join = true, .width = 0.46f, .noTail = true });   // a column on the wall left of him under «А я ебашил…»: wide, it covered him from the head down (w22 d)   // one cloud with «А я ебашил…», its tail; wide low, a narrow one ran out of the frame bottom over the first (w20 d)   // a column bottom left under «А я ебашил…»: a flat oval across his chest (w20 d)   // under his chin and «А я ебашил…», not a strip across the frame bottom (w14 d)

    panel({ .rect = { 0, 0.72f, 0.35f, 0.28f }, .bg = img::ch5::floor_talk, .focus = { 0.2766f, 0.4345f }, .zoom = 2.9996f });   // narrower: the row's room went to his frame on the right (w22 d)
    co_await papik(Say { .text = "…ну, я так решил", .at = Point { 0.42f, 0.2f }, .width = 0.8f, .tailAt = Point { 0.85f, 0.1125f } });   // w22 d
    co_await papik(Say { .text = "Она нормальная. Не думай. Просто я был не тут.", .at = Point { 0.45f, 0.62f }, .join = true, .width = 0.85f, .noTail = true });   // w22 d   // one cloud with «…ну, я так решил» above, one tail (w14 d)
}

/// His story, the canon lines, told that night (ночью, by one candle). `throughDoor`: he says it from the corridor, she is inside.
Scene<> hisStory(bool throughDoor) {
    page(Transition::FADE);   // time passes (w14: through the black)
    if (throughDoor) {   // ночь, as the narration says: the corridor is the night one
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch5::door_hall_night, .focus = { 0.65f, 0.55f }, .zoom = 1.4f });
        fx(Fx::DARK);
        co_await narrate("Ночь. Она так и сидит там, внутри. Он — в коридоре, спиной к косяку.", Point { 0.75f, 0.12f }, 0.45f);
        co_await papik(Say { .text = "Её зовут Вера.", .at = Point { 0.4f, 0.36f }, .tailAt = Point { 0.66f, 0.42f } });   // from the corridor, off the frame
    } else {
        panel({ .rect = { 0, 0, 1, 0.4f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0.7232f } }, .bg = img::ch5::floor_talk, .focus = { 0.5f, 0.45f } });
        co_await narrate("Ночь. Свечу он принёс сам.", Point { 0.84f, 0.17f }, 0.24f);   // layout pass 1: in English it ran off the page top
        co_await papik(Say { .text = "Её зовут Вера.", .at = Point { 0.55f, 0.42f }, .tailAt = Point { 0.3875f, 0.3f } });
    }
    co_await papik(Say { .text = "Первая, кто согласилась", .at = throughDoor ? Point { 0.42f, 0.62f } : Point { 0.1574f, 0.47f }, .width = 0.22f,   // !throughDoor up: it lay on his hand with the phone glow (w20 d)
                         .tailAt = throughDoor ? Point { 0.66f, 0.45f } : Point { 0.3625f, 0.3f } });   // a column: in English a one-line strip (w17 d)

    if (throughDoor) {
        co_await storyThroughDoor();
    } else {
        co_await storyInTheRoom();
    }

    if (throughDoor) {
        // the door opens on the last corridor frame, low left where the eye leaves the page: on the floor frame there
        // was no room for it off her face (FACE_ZONE), and a narrow column ran off the page top
        sound("door");
        co_await narrate("Дверь скрипит. Куня молча тянет его за рукав внутрь. На пол, рядом с собой.", Point { 0.25f, 0.885f }, 0.46f);
    }
    page();
    if (throughDoor) {
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch5::floor_talk, .focus = { 0.5f, 0.45f } });
        // layout pass 1: a wider box, the lines under it on one level (the box ran off the page top onto her line)
        // layout pass 2: narrower, in the top right corner: at 0.36 wide it covered her face
        co_await kuni(Say { .text = "а чашки-то зачем оставил, а?", .at = Point { 0.88f, 0.3f }, .width = 0.2f, .tailAt = Point { 0.79f, 0.4f } });   // a column right of her face: it covered it (layout pass 3)
        // his answer between them and her «знаешь.» under it: from his far left her reply on the right was read before it
        co_await papik(Say { .text = "…не знаю", .at = Point { 0.5f, 0.6f }, .width = 0.2f, .tailAt = Point { 0.4f, 0.32f } });
        co_await kuni(Say { .text = "знаешь.", .at = Point { 0.58f, 0.86f }, .tailAt = Point { 0.7f, 0.55f } });
        co_return;
    }
    // the crop further right: she moves in from the edge and the box stands right of her face, not on it (reader review w12 d)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch5::floor_talk, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
    co_await narrate("Куня молчит долго. Для неё — очень долго.", Point { 0.89f, 0.2f }, 0.2f);
    // her question on her apron, not on her mouth (reader review w11 d, all three readers); his answer and hers below it
    co_await kuni(Say { .text = "а чашки-то зачем оставил, а?", .at = Point { 0.86f, 0.72f }, .width = 0.24f, .tailAt = Point { 0.72f, 0.56f } });
    co_await papik(Say { .text = "…не знаю", .at = Point { 0.36f, 0.74f }, .width = 0.17f, .tailAt = Point { 0.16f, 0.42f } });   // two lines, not a flat strip (w22 d)
    co_await kuni(Say { .text = "знаешь.", .at = Point { 0.33f, 0.93f }, .tailAt = Point { 0.68f, 0.62f } });   // the tail up to her: short and flat it pointed at him (w20 d, both readers)
}

/// «Я был не тут» and the cups, said out loud: the answer to her «знаешь.», so it follows it at once (wave 1 D: after the
/// SMS and «Пока.» it read as lost). He was in the next room, in his head, and the second cup is the proof that it was not
/// over. Fills the page of «знаешь.» under it (0.4–1).
Scene<> whyCups() {
    // the cups first, right under her «знаешь.» (wave 2 D: «"Не тут"…» stood before the cups, the answer read torn off);
    // her «не только про чашки» opens the «не тут» that follows
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::ch5::floor_talk, .focus = { 0.26f, 0.32f }, .zoom = 1.8f });   // he further right: room on the left for his two clouds (w20 d)
    // higher and wider: in English it ran over the seam onto her «и не только» (layout pass 1)
    // two clouds of one breath, a step down to the left: one was a flat oval across the frame (w14 d, both readers)
    co_await papik(Say { .text = "А чашки…", .at = Point { 0.22f, 0.2f }, .tailAt = Point { 0.38f, 0.3f } });   // top left, the chain down the left of his face (w20 d)   // right of his face, touching the cloud below (w14 d)
    co_await papik(Say { .text = "Пока вторая стоит, как будто она вышла и вернётся.", .at = Point { 0.3f, 0.6f }, .join = true, .width = 0.6f, .noTail = true });   // under his chin (FaceZoneTest); left of him, wider: a column of 0.42 ran over the frame bottom (w20 d)
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::ch5::two_cups_night, .focus = { 0.35f, 0.6f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Уберу — значит, всё. А я не готов.", .at = Point { 0.62f, 0.8f }, .tailAt = Point { 1.05f, 0.8f } });   // he sits right of the cups' frame; low, read after his line on the right
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch5::floor_talk, .focus = { 0.5f, 0.3f }, .zoom = 1.1f });
    co_await kuni(Say { .text = "и не только про чашки, да?", .at = Point { 0.85f, 0.17f }, .tailAt = Point { 0.78f, 0.6f } });   // straight down to her face (wave 6 D: into the gap above the two heads it was nobody's); higher, above his chain (w17 d)
    // two clouds left of his face, a breath after «С работой» (reader review w11 d: one long cloud on his jaw)
    co_await papik(Say { .text = "«Не тут» — это я за стенкой. С работой.", .at = Point { 0.14f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.3f, 0.32f } });   // w20 d: a bit wider, the English pair read as one 9-line balloon   // lower than her question and wider: level with it, its top above hers, it was read first (w17 d)
    co_await papik(Say { .text = "Она говорит, я киваю. Не слышу.", .at = Point { 0.15f, 0.82f }, .join = true, .width = 0.32f, .noTail = true });   // w20 d   // under the lowered cloud (w17 d)   // one tail for the chain: its own one to his head read as a second cloud (w14 d)
}

/// «Не твоё дело»: no story. Just the room, the morning, and the two of them in it.
Scene<> noStory() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch5::floor_talk, .focus = { 0.5f, 0.45f } });
    // one box: two boxes on the left stood level with her line on the right and were read after it
    // the caption in two: whole, it was a column over her face; the day that passes closes the frame under his answer
    co_await narrate("Он ничего не рассказывает. Садится на пол у кровати. Она — рядом, не касаясь.", Point { 0.74f, 0.13f }, 0.48f);
    // short tails: hers to her head, his to his shoulder (to his head from the bottom corner it ran across the frame)
    co_await kuni(Say { .text = "а чашки-то зачем оставил, а?", .at = Point { 0.86f, 0.75f }, .width = 0.2f, .tailAt = Point { 0.74f, 0.45f } });
    co_await papik(Say { .text = "…не знаю", .at = Point { 0.2f, 0.64f }, .tailAt = Point { 0.34f, 0.45f } });
    co_await narrate("Так они сидят весь день и потом ещё вечер.", Point { 0.3f, 0.88f }, 0.4f);
}

Scene<> replied() {
    // layout pass 1: the box lower than his line (it stood higher and was read before what he sent)
    co_await papik(Say { .text = "норм. ты?", .at = Point { 0.883f, 0.167f }, .width = 0.2f, .tailAt = Point { 1.05f, 0.09f } });   // his hand holds the phone: he is below the frame
    co_await narrate("Отправил. Ответ приходит почти сразу.", Point { 0.867f, 0.533f }, 0.24f);
    screen({ .kind = ScreenKind::PHONE, .title = "02:16", .notifications = {
        { "Вера", "тоже. просто вспомнила. рада, что ты норм" },
        { "Вера", "привет, как ты?" },
    } });
    co_await narrate("Всё. Больше ничего. Он выдыхает так, будто держал этот воздух полтора года.", Point { 0.15f, 0.633f }, 0.28f);
}

Scene<> ignored() {
    co_await narrate("Он кладёт телефон экраном вниз. На пол, между ними.", Point { 0.85f, 0.15f }, 0.25f);
    co_await narrate("Куня кладёт свою руку поверх его руки. На телефоне. И не убирает.", Point { 0.15f, 0.72f }, 0.28f);
}

/// The two of them over the phone, each line on its speaker's face, in reading order, he on the right, she on the left
/// (wave 3 D: the four lines of the chapter's main exchange hung over a phone with no faces). `top`, `h`: the rows. The
/// second row is taller and her «а ты проверь» gets most of it: the chapter ends on her face (full-w8-D p. 57: the same
/// face grid twice).
Scene<> shown(float top, float h) {
    const float first = h * 0.4f, second = h - first;
    // he turns to her with the phone: his face on floor_talk closed the two pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0.5f, top, 0.5f, first }, .bg = img::ch5::floor_talk_ask, .focus = { 0.36f, 0.2f }, .zoom = 1.8f });
    // layout pass 1: both lines wider and lower: in the short row «…ответь» ran off the page edge, «Чё отвечать?» over the seam
    co_await papik(Say { .text = "Чё отвечать?", .at = Point { 0.82f, 0.66f }, .width = 0.36f, .tailAt = Point { 0.56f, 0.42f } });   // into the corner, off the right of his face, two lines, not a hyphenated column (w14 d)   // under his face on the right   // right of his head: at 0.745 the English cloud lay on his hair and eye   // off his face mark (layout pass 2)
    panel({ .rect = { 0, top, 0.5f, first }, .bg = img::ch5::floor_talk, .focus = { 0.63f, 0.3f }, .zoom = 2.2f });
    co_await kuni(Say { .text = "…ответь, что ты не один", .at = Point { 0.28f, 0.66f }, .width = 0.48f, .tailAt = Point { 0.45f, 0.456f } });   // narrower: a flat strip (w22 d)   // off her face (layout pass 2); wider and lower, level with «Чё отвечать?»: it stood above it, into the frame above (w14 d)
    panel({ .rect = { 0.64f, top + first, 0.36f, second }, .bg = img::ch5::floor_talk_close, .focus = { 0.5f, 0.62f }, .zoom = 1.1207f });   // his face higher: the English «Is that true?» lay on his mouth (w14 d)
    co_await papik(Say { .text = "Это правда?", .at = Point { 0.5f, 0.86f }, .width = 0.56f, .tailAt = Point { 0.5f, 0.66f } });   // two lines, not a flat strip (w22 d)
    panel({ .rect = { 0, top + first, 0.64f, second }, .bg = img::ch5::floor_kuni_check, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "а ты проверь", .at = Point { 0.18f, 0.78f }, .width = 0.4f, .tailAt = Point { 0.4f, 0.5f } });   // two lines, not a flat strip (w22 d)
}

}   // namespace

Scene<ch5::Vera> ch5VeraRoom(Ledger& L, const ch5::Door& door) {
    co_await theRoom();
    co_await match(door,
                   [](ch5::DoorTold) { return hisStory(false); },
                   [](ch5::DoorNotYours) { return noStory(); },
                   [](ch5::DoorSilent) { return hisStory(true); });

    // told: the cups explained under «знаешь.», then the buzz and the answer share a page; «Не твоё дело»: the buzz under
    // the day on the floor, the answer on a page of its own
    const bool told = !std::holds_alternative<ch5::DoorNotYours>(door);
    if (told) {
        co_await whyCups();
        page();
    }
    // told: the message is the chapter's cliffhanger, so the phone takes the whole width at the top of the page and his
    // shock is an eyes strip under it (wave 7 D, both readers: the key message sat in a small corner frame); «Не твоё
    // дело»: the phone and his face side by side under the day on the floor
    const float top = told ? 0.f : 0.4f, tall = told ? 0.36f : 0.6f;
    // told: the wide strip zooms in, a close-up of its own (ArtDensityTest)
    panel({ .rect = told ? Rect { 0, 0, 1, tall } : Rect { 0.45f, top, 0.55f, tall }, .bg = told ? img::ch5::phone_close : img::ch5::phone,
            .focus = told ? Point { 0.5175f, 0.4552f } : Point { 0.6345f, 0.42f }, .zoom = told ? 1.212f : 1.9997f });
    screen(VERA_MSG); screenArea(told ? Rect { 0.329f, -0.1283f, 0.4006f, 1.4871f } : Rect { 0.4847f, 0.2499f, 0.3105f, 0.4335f });
    sound("buzz");
    // layout pass 3: on the empty lower half of the screen: at the top it covered «привет, как ты?» and the English «bzzz» was cut by the page top right
    co_await sfx("вжжж", told ? Point { 0.56f, 0.62f } : Point { 0.56f, 0.66f });

    if (told) {
        panel({ .rect = { 0, tall, 1, 0.14f }, .bg = img::ch5::floor_talk_sweat, .focus = { 0.36f, 0.2f }, .zoom = 1.4f });
    } else {
        panel({ .rect = { 0, top, 0.45f, tall }, .bg = img::ch5::floor_talk_sweat, .focus = { 0.36f, 0.32f }, .zoom = 1.8115f });
    }
    co_await papik(Say { .text = "…ну охуеть теперь", .kind = BubbleKind::THOUGHT, .at = told ? Point { 0.16f, 0.5f } : Point { 0.5f, 0.9f },   // lower in the tall frame: its trail, visible now, ended on his chin (w17 a engine)
                         .tailAt = told ? Point { 0.4f, 0.4f } : Point { 0.42f, 0.55f } });

    auto vera = co_await choose<ch5::Vera>(L, {
        { .text = "Показать Куне", .pick = ch5::VeraShown {} },
        { .text = "Ответить", .pick = ch5::VeraReplied {} },
        { .text = "Не отвечать", .pick = ch5::VeraIgnored {} },
    });

    if (!told) page();
    // told: 0.36, the cups strip under it is 0.14 (layout pass 1: in 0.12 both of its boxes ran out of the page)
    const float answer = told ? 0.5f : 0.f, answerH = told ? 0.36f : 0.55f;
    const bool hand = std::holds_alternative<ch5::VeraIgnored>(vera);
    if (std::holds_alternative<ch5::VeraShown>(vera)) achievement(achievements::NO_SECRETS);
    if (!std::holds_alternative<ch5::VeraShown>(vera)) {   // shown: their faces, the phone is in the frame above
        // told: the wide strip zooms in, a close-up of its own (ArtDensityTest); both close-ups are one piece
        panel({ .rect = { 0, answer, 1, answerH }, .bg = told ? (hand ? img::ch5::hand_on_phone_close : img::ch5::phone_close) : (hand ? img::ch5::hand_on_phone : img::ch5::phone),
                .focus = told ? Point { 0.5267f, 0.5218f } : Point { 0.6415f, 0.4394f }, .zoom = told ? 1.1256f : 1.4859f });
        if (!hand) screen(VERA_MSG); screenArea(told ? Rect { 0.329f, -0.1314f, 0.3994f, 1.306f } : Rect { 0.4887f, 0.249f, 0.3056f, 0.3807f });
    }
    co_await match(vera,
                   [&](ch5::VeraShown) { return shown(answer, answerH); },
                   [](ch5::VeraReplied) { return replied(); },
                   [](ch5::VeraIgnored) { return ignored(); });

    // the cups from the floor where they sit, or in her hands: the side view stood on the two pages before (Story.NoFrameIsStuckForThreePages)
    const bool cupsTaken = std::holds_alternative<ch5::VeraReplied>(vera);
    panel({ .rect = { 0, answer + answerH, 1, 1 - answer - answerH }, .bg = cupsTaken ? img::ch5::two_cups_taken : img::ch5::two_cups_low, .focus = { 0.5f, 0.4f } });
    if (cupsTaken) {
        sound("dishes");
        co_await narrate("Куня молча забирает обе чашки и уносит мыть. Он не останавливает.", Point { 0.28f, 0.5f }, 0.44f);
    } else {
        co_await narrate("Чашки остаются на тумбочке. Пока.", Point { 0.14f, 0.5f }, 0.26f);   // in the dark on the left: right it covered the second cup (w20 d)   // right of the second cup, not on it (w14 d)   // layout pass 1: in the low strip it ran up onto «Это правда?» and out of the page
    }
    co_return vera;
}

}   // namespace story

KN_SANDBOX(ch5_vera) {
    story::Ledger L;
    co_await story::ch5VeraRoom(L, story::ch5::DoorTold {});
}

KN_SANDBOX(ch5_vera_not_yours) {
    story::Ledger L;
    co_await story::ch5VeraRoom(L, story::ch5::DoorNotYours {});
}

KN_SANDBOX(ch5_vera_silent) {
    story::Ledger L;
    co_await story::ch5VeraRoom(L, story::ch5::DoorSilent {});
}
