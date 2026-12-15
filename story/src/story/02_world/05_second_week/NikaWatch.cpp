// 5.8б «Ника: ютуб на двоих»: no romance, no «ты мне нравишься». A tuesday evening, Nika in the dorm, he at the laptop,
// one screen shared over the call: they watch videos and laugh in sync. ⭐ Ch5Watch (what to watch), then she shows him her
// diploma, because there is nobody else to show it to. Why he might want a living person next to him at all.
// The closing shot of Kuni listening in the corridor is the night twin of `kuni_at_door` (the laugh is at night).
#include "story/02_world/04_care/Scenes.h"
#include "story/02_world/04_care/Images.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;

namespace story {

namespace {

/// Under the choice of her diploma: his answer on his frame (right), hers on her face (left) (wave 2 D: «Покажи» stood on Nika).
void hisFrame() {
    panel({ .rect = { 0.6f, 0.4f, 0.4f, 0.6f }, .bg = img::second_week::laptop_night, .focus = { 0.6f, 0.4f }, .zoom = 1.8f });
}

/// Her face follows her answer (the author: «на созвонах у Ники одно выражение»).
void herFrame(const Image& face) {
    panel({ .rect = { 0, 0.4f, 0.6f, 0.6f }, .bg = face, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
}

/// The three channels to choose from: a thumbnail, the video and the channel each, big enough to be read before the choice.
Screen feed() {
    // the site is a parody too, as «+100400»: «тузик», not «ютуб»
    return { .kind = ScreenKind::VIDEOS, .title = "тузик",
             .notifications = { { .from = "+100400", .text = "ТОП ФЕЙЛОВ НЕДЕЛИ (мужик с ведром)", .image = img::second_week::yt_fails.id },
                                { .from = "Ваня Бластер", .text = "ем еду из бункера", .image = img::second_week::yt_bunker.id },
                                { .from = "лучшийфнафер31", .text = "ЧЕМОДАННЫЕ АНИМАТРОНИКИ", .image = img::second_week::yt_horror.id } } };
}

/// «+100400», the fifth place: the goose with a knife and the bucket guy, frames of the video between their faces, and
/// the «To be continued» freeze frame (JoJo, Roundabout) on the turn of a page (the author 2026-11-30: six pages of it, the host between the frames).
Scene<> hundred() {
    // the intro of the episode, the host on the tiger stripes (like +100500, the host is his own)
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::second_week::yt_host, .focus = { 0.5f, 0.5f } });
    co_await narrate("Выпуск «+100400». «Плей» — одновременно, на «три, два, один».", Point { 0.22f, 0.1142f }, 0.42f);
    co_await host(Say { .text = "здарова, бандиты! пятое место.", .at = Point { 0.22f, 0.42f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.4f } });
    co_await host(Say { .text = "гусь. с ножом. бежит резать челика.", .at = Point { 0.2f, 0.75f }, .join = true, .width = 0.3f, .tailAt = Point { 0.22f, 0.42f } });
    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::care::nika_call, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "гусь с ножом. всё, это лучший выпуск.", .at = Point { 0.7f, 0.075f }, .width = 0.55f, .tailAt = Point { 0.5125f, 0.425f } });
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::second_week::laptop_night, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "А первое место тогда какое?", .at = Point { 0.35f, 0.82f }, .width = 0.62f, .tailAt = Point { 0.4125f, 0.6f } });

    page();
    // the video: he does not see the goose, she does
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::second_week::vid_bucket_walk, .focus = { 0.5f, 0.5f } });
    // the goose's thought is the «peace was never an option» meme (the author 2026-11-30: instead of Nika's two bubbles)
    co_await goose(Say { .text = "мир никогда не был вариантом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.8f, 0.45f } });
    panel({ .rect = { 0.6f, 0.42f, 0.4f, 0.58f }, .bg = img::second_week::laptop_night, .focus = { 0.58f, 0.38f }, .zoom = 1.6f });
    co_await papik(Say { .text = "У гуся. Нож.", .at = Point { 0.3f, 0.8f }, .width = 0.4f, .tailAt = Point { 0.4425f, 0.6219f } });
    panel({ .rect = { 0, 0.42f, 0.6f, 0.58f }, .bg = img::second_week::vid_goose_knife, .focus = { 0.5f, 0.5f } });
    co_await sfx("ГА!", Point { 0.8f, 0.85f });

    page();
    // the host between the frames, on his tiger stripes (the author: «комментарии от ведущего»)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::second_week::yt_host_wince, .focus = { 0.5f, 0.5f } });
    co_await host(Say { .text = "так. внимание.", .at = Point { 0.75f, 0.14f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.36f } });   // he is on the left this time (the author: the host moves between the inserts)
    co_await host(Say { .text = "у гуся — план. у мужика — ведро.", .at = Point { 0.72f, 0.6f }, .join = true, .width = 0.28f, .tailAt = Point { 0.75f, 0.14f } });
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::care::nika_call, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await nika(Say { .text = "ставлю на гуся.", .at = Point { 0.72f, 0.12f }, .width = 0.5f, .tailAt = Point { 0.56f, 0.36f } });
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::second_week::laptop_night_shoulder, .focus = { 0.3f, 0.45f } });
    co_await papik(Say { .text = "Ведро ещё себя покажет.", .at = Point { 0.5f, 0.85f }, .width = 0.55f, .tailAt = Point { 0.4f, 0.65f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::second_week::vid_chase, .focus = { 0.5f, 0.5f } });
    co_await sfx("ГА-ГА-ГА", Point { 0.8f, 0.34f });   // at the goose
    co_await sfx("А-А-А!", Point { 0.2f, 0.1f });   // at the bucket
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::care::nika_call_laugh, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "БЕГИ, ВЕДРО!", .kind = BubbleKind::SHOUT, .at = Point { 0.75f, 0.15f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.5f } });
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::second_week::laptop_night_laugh, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Он же к пруду бежит…", .at = Point { 0.32f, 0.84f }, .width = 0.6f, .tailAt = Point { 0.475f, 0.5625f } });
    // the last moment before the freeze: the page turns on it. Tall enough for the water and his shadow under him (the
    // author 2026-12-01: it was unclear he runs into the pond)
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::second_week::vid_pond_jump, .focus = { 0.5f, 0.48f }, .ignoreValidationErrors = true });

    page();
    // the freeze frame on the turn of the page: yellowed, the arrow with «TO BE CONTINUED» in the art (English in both languages), the guitar
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::second_week::vid_tbc, .focus = { 0.5f, 0.5f } });
    co_await narrate("Стоп-кадр. И та самая гитара.", Point { 0.84f, 0.1f }, 0.26f);
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::second_week::laptop_night_laugh, .focus = { 0.5f, 0.3f }, .zoom = 1.3f });
    co_await narrate("Он ржёт на секунду раньше неё, и в динамике выходит эхо.", Point { 0.72f, 0.12f }, 0.5f);
    co_await sfx("ха-ха!", Point { 0.3f, 0.86f });   // lower, off his chin (w1c p171)
    // the echo answered: she is already back to her smirk
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::care::nika_call, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "ты заржал первым. зафиксировано. ведро теперь твоё.", .at = Point { 0.35f, 0.825f }, .width = 0.62f, .tailAt = Point { 0.5f, 0.62f } });

    page();
    // the host closes the fifth place, and it is «one more» till two at night
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::second_week::yt_host_laugh, .focus = { 0.5f, 0.5f } });
    co_await host(Say { .text = "ВОТ ЭТО ЗАПЛЫВ!", .kind = BubbleKind::SHOUT, .at = Point { 0.32f, 0.2f }, .width = 0.34f, .tailAt = Point { 0.6f, 0.36f } });
    // co_await host(Say { .text = "четвёртое место — после рекламы.", .at = Point { 0.2f, 0.66f }, .join = true, .width = 0.3f, .tailAt = Point { 0.32f, 0.2f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::care::nika_call_laugh, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await nika(Say { .text = "ещё один выпуск и спать.", .at = Point { 0.7f, 0.12f }, .width = 0.55f, .tailAt = Point { 0.56f, 0.36f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::second_week::laptop_night_shoulder, .focus = { 0.3f, 0.45f } });   // not laptop_night: it closes the next two pages
    co_await papik(Say { .text = "Ага. Ещё один.", .at = Point { 0.5f, 0.85f }, .width = 0.5f, .tailAt = Point { 0.4f, 0.625f } });
}

/// «Ваня Бластер»: a DIY guy cooks dinner in the bunker he welded himself, seven pages of the video (he makes his stove of two cans, chops the onion) between their faces, as
/// «+100400» (the author 2026-11-30). The prototype is a real DIY blogger the author knows: Vanya is the master here, never
/// the butt of the joke, he eats nothing gross. The first spoon is the last frame before the page turns, his «хорошо» behind it.
Scene<> blaster() {
    // the intro: Vanya by his hatch on the right, the wall on the left is free for his voice
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::second_week::vid_bunker_intro, .focus = { 0.5f, 0.5f } });
    co_await vanya(Say { .text = "всем привет, с вами Ваня Бластер.", .at = Point { 0.5f, 0.1f }, .width = 0.24f, .tailAt = Point { 0.667f, 0.0923f } });
    co_await vanya(Say { .text = "сегодня готовим ужин в бункере.", .at = Point { 0.14f, 0.35f }, .join = true, .width = 0.2f, .tailAt = Point { 0.5f, 0.1f } });
    // her voice from the call over the video, the tail down to her panel below (as «стой. мужик с ведром» in «+100400»)
    // the stove 1/5: two clean cans
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::second_week::vid_burner_cans, .focus = { 0.5f, 0.5f } });
    co_await vanya(Say { .text = "но сначала горелка.", .at = Point { 0.8f, 0.7605f }, .width = 0.3f, .tailAt = Point { 0.9125f, 0.4f } });
    co_await vanya(Say { .text = "две банки из-под тушёнки.", .at = Point { 0.225f, 0.7605f }, .join = true, .width = 0.28f, .tailAt = Point { 0.7875f, 0.8125f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::care::nika_call_skeptic, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "у него в бункере уютнее, чем у меня в общаге.", .at = Point { 0.32f, 0.86f }, .width = 0.6f, .tailAt = Point { 0.4875f, 0.6625f } });
    // co_await nika(Say { .text = "ужин через сорок минут, я поняла.", .at = Point { 0.75f, 0.14f }, .width = 0.4f, .tailAt = Point { 0.6f, 0.35f } });

    page();
    // 2/5: the snips; his face is above the frame
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::second_week::vid_burner_cut, .focus = { 0.5f, 0.5f } });
    co_await sfx("клац", Point { 0.6f, 0.3f });   // at the snips
    co_await vanya(Say { .text = "срезаем донышко. сантиметра три.", .at = Point { 0.15f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.32f, 0.5f } });
    // 3/5: a ring of holes
    panel({ .rect = { 0.5f, 0.38f, 0.5f, 0.36f }, .bg = img::second_week::vid_burner_holes, .focus = { 0.5f, 0.5f } });
    co_await sfx("тык", Point { 0.75f, 0.15f });   // at the nail head
    co_await vanya(Say { .text = "гвоздём — дырки по кругу.", .at = Point { 0.8f, 0.7f }, .width = 0.3f, .tailAt = Point { 0.975f, 0.925f } });   // at his hammer hand: he is off the frame
    panel({ .rect = { 0, 0.38f, 0.5f, 0.36f }, .bg = img::second_week::laptop_night, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Я бы уже без пальца остался.", .at = Point { 0.825f, 0.7391f }, .width = 0.42f, .tailAt = Point { 0.55f, 0.575f } });
    // 4/5: one half into the other
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::second_week::vid_burner_assemble, .focus = { 0.5f, 0.5f } });
    co_await sfx("щёлк", Point { 0.85f, 0.3f });   // right of the halves, not over them
    co_await vanya(Say { .text = "одну в другую. до щелчка.", .at = Point { 0.13f, 0.45f }, .width = 0.22f, .tailAt = Point { 0.2625f, 0.075f } });

    page();
    // 5/5: the spirit
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::second_week::vid_burner_fuel, .focus = { 0.5f, 0.5f } });
    co_await vanya(Say { .text = "спирт — в серединку.", .at = Point { 0.45f, 0.14f }, .width = 0.24f, .tailAt = Point { 0.66f, 0.2f } });
    // her face pushed right by the crop, her line on the room to the left of it
    panel({ .rect = { 0, 0.38f, 1, 0.25f }, .bg = img::care::nika_call, .focus = { 0.25f, 0.4f } });
    co_await nika(Say { .text = "у меня в общаге за такое выселяют.", .at = Point { 0.13f, 0.5f }, .width = 0.24f, .tailAt = Point { 0.38f, 0.6f } });
    // his stove of two cans lights up: the puff first, his recipe left of it
    panel({ .rect = { 0, 0.63f, 1, 0.37f }, .bg = img::second_week::vid_bunker_stove, .focus = { 0.5f, 0.5f } });
    co_await sfx("пшш", Point { 0.8f, 0.45f });   // at the ring of flame
    co_await vanya(Say { .text = "ножницы, гвоздь, пять минут.", .at = Point { 0.15f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.15f } });

    page();
    // the onion: fast, fine, onion tears
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::second_week::vid_bunker_onion, .focus = { 0.5f, 0.5f } });
    co_await vanya(Say { .text = "лучок. мелко.", .at = Point { 0.42f, 0.12f }, .width = 0.18f, .tailAt = Point { 0.66f, 0.22f } });
    co_await sfx("тук-тук-тук", Point { 0.4f, 0.82f });   // the knife on the board
    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.3f }, .bg = img::care::nika_call_laugh, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "он плачет!", .at = Point { 0.8f, 0.18f }, .width = 0.28f, .tailAt = Point { 0.62f, 0.35f } });
    panel({ .rect = { 0, 0.42f, 0.5f, 0.3f }, .bg = img::second_week::laptop_night, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Это лук.", .at = Point { 0.3f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.575f } });
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::second_week::vid_bunker_cook, .focus = { 0.5f, 0.4f } });
    co_await vanya(Say { .text = "ммм. вот это запах.", .at = Point { 0.2f, 0.25f }, .width = 0.22f, .tailAt = Point { 0.48f, 0.3f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.4f }, .bg = img::care::nika_call, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "блин. я тоже хочу.", .at = Point { 0.75f, 0.14f }, .width = 0.36f, .tailAt = Point { 0.6f, 0.35f } });
    panel({ .rect = { 0, 0, 0.5f, 0.4f }, .bg = img::second_week::laptop_night, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "У тебя лапша из пачки.", .at = Point { 0.775f, 0.775f }, .width = 0.42f, .tailAt = Point { 0.525f, 0.65f } });
    // the first spoon: the last frame before the page turns, his face is behind it
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::second_week::vid_bunker_bite, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });

    page();
    // the turn: cheeks full, eyes closed in bliss, thumbs up
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::second_week::vid_bunker_thumbsup, .focus = { 0.5f, 0.45f } });
    co_await vanya(Say { .text = "…хорошо.", .kind = BubbleKind::WHISPER, .at = Point { 0.55f, 0.1f }, .width = 0.16f, .tailAt = Point { 0.68f, 0.22f } });
    co_await vanya(Say { .text = "всем мира и добра.", .at = Point { 0.13f, 0.5f }, .join = true, .width = 0.22f, .tailAt = Point { 0.55f, 0.1f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::care::nika_call_laugh, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "он каждый раз так говорит!", .at = Point { 0.8f, 0.2f }, .width = 0.36f, .tailAt = Point { 0.5625f, 0.4125f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::second_week::laptop_night_laugh, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Я бы к нему в бункер переехал.", .at = Point { 0.275f, 0.75f }, .width = 0.45f, .tailAt = Point { 0.5125f, 0.5125f } });

    page();
    // after the sign-off, the tease of the next episode: his homemade still (the author's frame of a DIY video, 2026-11-30)
    panel({ .rect = { 0, 0, 1, 0.68f }, .bg = img::second_week::vid_bunker_still, .focus = { 0.5f, 0.5f } });
    co_await vanya(Say { .text = "а нас ещё самогонный аппарат ждёт.", .at = Point { 0.575f, 0.1302f }, .width = 0.3f, .tailAt = Point { 0.36f, 0.36f } });
    // her chain on the curtain right of her face: at full width the crop does not move her
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::care::nika_call, .focus = { 0.5f, 0.4f } });
    co_await nika(Say { .text = "всё. рисую себе бункер.", .at = Point { 0.86f, 0.22f }, .width = 0.2f, .tailAt = Point { 0.64f, 0.6f } });
    co_await nika(Say { .text = "вместо общаги. в дипломе будет.", .at = Point { 0.8f, 0.74f }, .join = true, .width = 0.24f, .tailAt = Point { 0.86f, 0.22f } });
}

/// «лучшийфнафер31», «ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: a let's play of a night-guard horror (the author 2026-11-30: his webcam
/// bottom left in every frame of the game, the jump scare on a page of its own). The law of the genre is that you never know
/// when it hits: two calm pages, cameras, donations, Nika yawns, «на первой всегда тихо», no build-up at all. The only seed
/// is silent, in the art: one strap of the suitcase on camera 3 comes loose while he reads the chat. The calmest frame, his
/// line cut mid-word, is the last before the page turns; the owl is behind it. His voice is by his webcam.
Scene<> horror() {
    // the intro: cocky, «не страшно»
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::second_week::vid_horror_intro, .focus = { 0.5f, 0.5f } });
    co_await fnafer(Say { .text = "всем бобра, дорогие друзья, с вами лучшийфнафер31!", .at = Point { 0.56f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.36f, 0.64f } });
    co_await fnafer(Say { .text = "«чемоданные аниматроники». спойлер: не страшно.", .at = Point { 0.16f, 0.36f }, .join = true, .width = 0.2f, .tailAt = Point { 0.56f, 0.3f } });
    // she says «орёт» and pulls the hood up anyway: the hood stays on until the scream knocks it off
    panel({ .rect = { 0.4f, 0.45f, 0.6f, 0.325f }, .bg = img::second_week::nika_call_hood_on, .focus = { 0.378f, 0.477f }, .zoom = 1.1041f });
    co_await nika(Say { .text = "он так в каждом выпуске говорит. и каждый раз орёт.", .at = Point { 0.125f, 0.3f }, .width = 0.55f, .tailAt = Point { 0.4875f, 0.4625f } });   // on her hoodie, under the chin
    panel({ .rect = { 0, 0.45f, 0.4f, 0.325f }, .bg = img::second_week::laptop_night, .focus = { 0.7039f, 0.5022f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Значит, будет весело.", .at = Point { 0.6f, 0.675f }, .width = 0.6f, .tailAt = Point { 0.25f, 0.4875f } });
    // camera 3: the suitcase, closed
    panel({ .rect = { 0, 0.775f, 1, 0.225f }, .bg = img::second_week::vid_horror_cam3, .focus = { 0.5f, 0.7535f } });
    co_await fnafer(Say { .text = "камера три. чемодан. скукота.", .at = Point { 0.775f, 0.575f }, .width = 0.22f, .tailAt = Point { 0.4f, 0.675f } });

    page();
    // the game stands, he reads the chat; one strap of the suitcase has come loose (the seed: nobody sees it)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::second_week::vid_horror_donate, .focus = { 0.5f, 0.5f } });
    co_await fnafer(Say { .text = "так, пока тихо — читаем донаты.", .at = Point { 0.62f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.36f, 0.64f } });
    co_await fnafer(Say { .text = "«ваня_2009, сто рублей: привет маме». привет, мама Вани!", .at = Point { 0.16f, 0.34f }, .join = true, .width = 0.22f, .tailAt = Point { 0.62f, 0.2f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::second_week::nika_call_hood_laugh, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await nika(Say { .text = "всё. теперь полчаса донатов.", .at = Point { 0.76f, 0.12f }, .width = 0.44f, .tailAt = Point { 0.6f, 0.34f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::second_week::laptop_night_shoulder, .focus = { 0.3f, 0.45f } });
    // co_await papik(Say { .text = "Привет, мама Вани.", .at = Point { 0.5f, 0.85f }, .width = 0.5f, .tailAt = Point { 0.25f, 0.5f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.4f }, .bg = img::second_week::nika_call_yawn, .focus = { 0.5f, 0.45f }, .zoom = 1.1f });
    co_await nika(Say { .text = "ну и где страшно? я сейчас усну.", .at = Point { 0.5f, 0.88f }, .width = 0.7f, .tailAt = Point { 0.5f, 0.6625f } });   // under her chin
    panel({ .rect = { 0, 0, 0.5f, 0.4f }, .bg = img::second_week::laptop_night, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Первая ночь. На первой всегда тихо.", .at = Point { 0.325f, 0.875f }, .width = 0.6f, .tailAt = Point { 0.4625f, 0.6625f } });
    // the calmest frame: the tablet down, both doorways empty, he stretches; his line breaks off on the turn of the page
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::second_week::vid_horror_calm, .focus = { 0.38f, 0.5f } });
    co_await fnafer(Say { .text = "ну всё, ночь первая — изи.", .at = Point { 0.64f, 0.26f }, .width = 0.26f, .tailAt = Point { 0.42f, 0.64f } });
    co_await fnafer(Say { .text = "досидим до шести, и кайф. я же говор—", .at = Point { 0.2f, 0.36f }, .join = true, .width = 0.26f, .tailAt = Point { 0.64f, 0.26f } });

    page();
    // the jump scare: a whole page, no frame
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::second_week::vid_horror_screamer, .focus = { 0.5f, 0.5f }, .border = false });
    sound("glitch");
    // the game hangs on the owl: the page freezes and smears, the glitch sticks on its last 50 ms, then the screech
    lag({});
    // one box: a page of one picture shows all its boxes at once (Director::isWholeArtPage); his scream is drawn in his webcam
    co_await sfx("КРРА-А-А!", Point { 0.6f, 0.08f }, 0.8f);   // the owl's screech, over its head

    page();
    // both ends of the call at the same moment
    panel({ .rect = { 0.5f, 0, 0.5f, 0.38f }, .bg = img::second_week::nika_call_scream, .focus = { 0.5f, 0.45f }, .zoom = 1.1f });
    co_await nika(Say { .text = "А-А-А-А!", .kind = BubbleKind::SHOUT, .at = Point { 0.82f, 0.14f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.36f } });
    panel({ .rect = { 0, 0, 0.5f, 0.38f }, .bg = img::second_week::laptop_night_flinch, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    co_await papik(Say { .text = "А!", .kind = BubbleKind::SHOUT, .at = Point { 0.275f, 0.375f }, .width = 0.18f, .tailAt = Point { 0.575f, 0.4125f } });
    co_await sfx("бах", Point { 0.2f, 0.88f });   // the chair legs
    // he laughs it off, a hand on his heart
    panel({ .rect = { 0, 0.38f, 1, 0.3f }, .bg = img::second_week::vid_horror_laugh, .focus = { 0.5f, 0.4f } });
    co_await fnafer(Say { .text = "ха-ха, родной", .at = Point { 0.85f, 0.179f }, .width = 0.24f, .tailAt = Point { 0.675f, 0.425f } });
    co_await fnafer(Say { .text = "я же говорил. вообще не страшно, хахах", .at = Point { 0.1405f, 0.575f }, .join = true, .width = 0.2f, .tailAt = Point { 0.35f, 0.6625f } });
    panel({ .rect = { 0.6f, 0.68f, 0.4f, 0.32f }, .bg = img::care::nika_call_laugh, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await nika(Say { .text = "ты вскрикнул.", .at = Point { 0.74f, 0.16f }, .width = 0.48f, .tailAt = Point { 0.55f, 0.3875f } });
    // his answer on his frame, hers back out of the laptop
    panel({ .rect = { 0, 0.68f, 0.6f, 0.32f }, .bg = img::second_week::laptop_night, .focus = { 0.6542f, 0.4841f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Я чихнул.", .at = Point { 0.825f, 0.2077f }, .width = 0.32f, .tailAt = Point { 0.55f, 0.325f } });
    co_await nika(Say { .text = "ага. чихнул. на три октавы.", .at = Point { 0.25f, 0.751f }, .width = 0.42f, .tailAt = Point { 0.7f, 0.725f } });
}

Scene<> look() {
    co_await papik(Say { .text = "Покажи", .at = Point { 0.7332f, 0.057f }, .tailAt = Point { 0.6625f, 0.2f } });
    herFrame(img::care::nika_call_soft);
    co_await nika(Say { .text = "ну… ладно. только не смейся. это общага. моя, только пустая.", .at = Point { 0.7273f, 0.1482f }, .tailAt = Point { 0.5346f, 0.4227f } });
    // the shared screen and the window she lit on purpose: a page of its own, so the frame above stays light
    page();
    // the render itself, the one lit window in it (wave 1 D: both readers wanted to see it)
    // the crop keeps the one lit window (upper right) in; it is high on the facade, not «on the third floor» (wave 2 D: «все окна тёмные»)
    // layout pass 1: the render gives 0.04 to the bottom row, where her long answer ran off the page in English; the box
    // sits lower, it ran off the page top
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::second_week::nika_diploma, .focus = { 0.55f, 0.4f } });
    // co_await narrate("Она делится экраном. Пустой коридор, облупленная краска, лампы на потолке. Всё по миллиметру: она часами считала плитку.", Point { 0.85f, 0.42f }, 0.28f);
    // him, her, then the two of them: his question from his side of the call over all of her, her answer on her (wave 5 D:
    // «А там, наверху» hung on the render with its tail off the border, nobody's; full-w8-D pp. 33–38: the same grid of
    // two faces page after page)
    panel({ .rect = { 0.4f, 0.46f, 0.6f, 0.22f }, .bg = img::second_week::laptop_night, .focus = { 0.6f, 0.38f }, .zoom = 1.7f });
    co_await papik(Say { .text = "А там, наверху. В одном окне горит свет.", .at = Point { 0.7309f, 0 }, .tailAt = Point { 0.55f, 0.4375f } });
    panel({ .rect = { 0, 0.46f, 0.4f, 0.22f }, .bg = img::care::nika_call_soft, .focus = { 0.58f, 0.42f } });   // she on the left, the line by her chin (at 1.6 it lay on her mouth: FaceZoneTest)
    co_await nika(Say { .text = "…ты заметил", .at = Point { 0.72f, 0.78f }, .width = 0.54f, .tailAt = Point { 0.4375f, 0.5375f } });
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::care::nika_dorm, .focus = { 0.5f, 0.42f }, .zoom = 1.1f });
    co_await papik(Say { .text = "Там кто-то живёт?", .at = Point { 0.85f, 0.375f }, .width = 0.2f, .tailAt = Point { 1.05f, 0.16f } });   // his voice from his side of the call
    // not «ты первый, кто заметил» (wave 2 D: the same template as Yara's «ты первый, кто так сказал»)
    co_await nika(Say { .text = "я нарочно. все смотрят на коридор. а ты на окно. Савельев полгода смотрит и не видит.", .at = Point { 0.24f, 0.56f }, .width = 0.42f, .tailAt = Point { 0.475f, 0.3625f } });
}

Scene<> later() {
    co_await papik(Say { .text = "Давай завтра. Глаза слипаются.", .at = Point { 0.5f, 0.15f }, .tailAt = Point { 0.3759f, 0.41f } });
    panel({ .rect = { 0, 0.4f, 0.6f, 0.6f }, .bg = img::care::nika_call, .focus = { 0.5f, 0.3f }, .zoom = 1.1f });   // her face higher and smaller than herFrame: the long caption under it lay on her mouth
    co_await nika(Say { .text = "ага. давай. я всё равно ещё не дорисовала лестницу.", .at = Point { 0.733f, 0.15f }, .tailAt = Point { 0.5125f, 0.35f } });
    co_await narrate("Она не обижается. Просто закрывает окно с моделью, и в динамике слышно, как она отхлёбывает из кружки.", Point { 0.367f, 0.817f }, 0.7f);   // under her chin, not on her mouth; 0.62: at 0.92 it was over half the page wide (layout pass 1); 0.7 and higher: it ran off the page bottom (layout pass 2)
}

}   // namespace

Scene<world::second_week::NikaWatch> ch5NikaWatch(Ledger& L) {
    music("nika_call");   // «смотрим вместе» on a call
    page(Transition::FADE);   // time passes (w14: through the black)
    // all of her, not a head on the screen (wave 3 D: pp. 33–38 were one head): cross-legged on the dorm bed, dinner from
    // the packet. «смотрим одно и то же», not «по очереди» (wave 3 D: below they press play at the same time)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::care::nika_dorm, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Вторник, вечер. Ника пишет: «врубай ютуб».", Point { 0.86f, 0.3f }, 0.26f);
    co_await nika(Say { .text = "правила. смотрим вместе. смеёмся вслух. комментировать можно.", .at = Point { 0.1793f, 0.2687f }, .tailAt = Point { 0.475f, 0.3125f } });
    // co_await narrate("Ужин дипломника: сухая лапша прямо из пачки. Носки разные.", Point { 0.17f, 0.76f }, 0.3f);   // layout pass 1: at 0.86 it ran over the seam
    // over his shoulder, smiling: the side shot of him at the laptop closed both pages of the call before (Story.NoFrameIsStuckForThreePages)
    // closer over his shoulder: the screen takes most of the panel, the three thumbnails are read before the choice
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::second_week::laptop_feed, .focus = { 0.47f, 0.5f } });
    screen(feed());
    screenArea({ 0.341f, 0.148f, 0.452f, 0.723f });   // the part of the screen the panel shows: its right edge is cropped with the art
    co_await papik(Say { .text = "нужно предложить ей мой любимый канал", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.8f }, .width = 0.26f, .tailAt = Point { 0.1625f, 0.55f } });   // by his head, left of the screen, the dots to it

    auto watch = co_await choose<world::second_week::NikaWatch>(L, {
        // the videos, as written on the screen above, not the channels; no «»: he clicks, he does not say it
        { .text = "ТОП ФЕЙЛОВ НЕДЕЛИ (мужик с ведром)", .pick = world::second_week::WatchHundred {} },
        { .text = "ем еду из бункера", .pick = world::second_week::WatchBlaster {} },
        { .text = "ЧЕМОДАННЫЕ АНИМАТРОНИКИ", .pick = world::second_week::WatchHorror {} },
    });
    page();
    // her face follows the video: unimpressed by Vanya, teasing him over the scream; «+100400» is four pages of its own
    co_await match(watch, [](world::second_week::WatchHundred) { return hundred(); }, [](world::second_week::WatchBlaster) { return blaster(); },
                   [](world::second_week::WatchHorror) { return horror(); });

    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.4f }, .bg = img::second_week::laptop_night, .focus = { 0.4f, 0.45f }, .zoom = 1.4f });
    co_await narrate("Два часа. Никакой хуйни. Они просто сидят в двух разных городах и смеются.", Point { 0.32f, 0.5f }, 0.55f);
    // her request on her own frame, not on his (wave 1 D)
    // the dorm frame: her face up top, the long request over her knees, not over her mouth (wave 3 D)
    panel({ .rect = { 0, 0, 0.45f, 0.4f }, .bg = img::care::nika_dorm, .focus = { 0.57f, 0.4f } });
    co_await nika(Say { .text = "слушай. у меня просьба. я диплом тащу уже полгода, а показать некому. хочешь?", .at = Point { 0.5f, 0.72f }, .width = 0.9f, .tailAt = Point { 0.5375f, 0.425f } });
    auto diploma = co_await choose<world::second_week::NikaDiploma>(L, {
        { .text = "«Покажи»", .pick = world::second_week::DiplomaLook {} },
        { .text = "«Давай завтра»", .pick = world::second_week::DiplomaLater {} },
    });
    hisFrame();
    co_await match(diploma, [](world::second_week::DiplomaLook) { return look(); }, [](world::second_week::DiplomaLater) { return later(); });

    // «а я пикми?» (author 2026-11-30): two buttons and he says the word; his question either way; her answer is the hair
    // she twirls, not a caption
    page();
    panel({ .rect = { 0, 0, 1, 0.48f }, .bg = img::care::nika_call, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "слушай, а я пикми?", .at = Point { 0.85f, 0.18f }, .width = 0.24f, .tailAt = Point { 0.64f, 0.4f } });
    const auto pickMe = co_await choose<world::second_week::PickMe>(L, {
        { .text = "«Да»", .pick = world::second_week::PickMeYes {} },
        { .text = "«Нет»", .pick = world::second_week::PickMeNo {} },
    });
    // his voice from his side of the call: off the left edge, under her question
    co_await papik(Say { .text = std::holds_alternative<world::second_week::PickMeYes>(pickMe) ? "Да." : "Нет.", .at = Point { 0.14f, 0.5f }, .tailAt = Point { -0.05f, 0.5f } });
    co_await papik(Say { .text = "А почему ты спрашиваешь?", .at = Point { 0.17f, 0.8f }, .join = true, .width = 0.32f, .tailAt = Point { 0.14f, 0.5f } });
    panel({ .rect = { 0, 0.48f, 1, 0.52f }, .bg = img::second_week::nika_call_twirl, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "да просто… не знаю", .at = Point { 0.84f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.64f, 0.42f } });

    page();
    music("daily");   // the call goes on behind the door: the corridor is Kuni's
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::second_week::kuni_at_door_night, .focus = { 0.5f, 0.4f } });
    co_await narrate("В коридоре у стены сидит Куня, глаза закрыты. Из кабинета слышен его смех. Тот, который она слышит редко.", Point { 0.2f, 0.625f });
    // his thought in the study, where he is laughing (wave 1 D: on her frame it read as hers)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::second_week::laptop_night, .focus = { 0.35f, 0.4f }, .zoom = 1.3f });
    // width 0.46: at 0.42 the text stuck out of the cloud (layout pass 1)
    co_await papik(Say { .text = "С Куней надо быть осторожным: я не знаю, чего ей стоит каждое слово. С Никой можно просто ржать над ведром.", .kind = BubbleKind::THOUGHT, .at = Point { 0.32f, 0.3f }, .width = 0.46f, .tailAt = Point { 0.78f, 0.36f } });
    page();
    // a portrait of its own, not a zoomed landscape (wave 7 D: murky, and her closed eyes read as asleep): awake, the ear
    // and her head turned to the door, the line of his light under it
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::second_week::kuni_at_door_ear_night, .focus = { 0.5f, 0.5f } });
    co_await narrate("Она не заходит. Сидит и слушает, пока смех не стихает. Одно ухо повёрнуто к двери.", Point { 0.85f, 0.15f });
    co_return watch;
}

}   // namespace story

KN_SANDBOX(ch5_nika_watch) {
    story::Ledger L;
    co_await story::ch5NikaWatch(L);
}
// Kuni was here 😸
