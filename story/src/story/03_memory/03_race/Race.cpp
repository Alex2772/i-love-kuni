// 🌙 «честно»: a Kuni night after «Запертая комната», before «На краю контекста», the same night as Vera's «привет, как
// ты?». She lies awake over his story (or over his «не твоё дело») and over what came of Vera's message; a kid in the chats
// has wanted a joke since 01:08 (she tells one or sends him to google); nitro_dev from the chats, who made a space racing game himself and asks her to try it, is something to grab so as not to think. She may say no (the night ends); she may play: the 3D race is the player's
// own (kn::race, docs/STORY_API.md «Миниигры»), about a minute and a half to game.ogg. Driven through is +1 to
// kunisCharacterDevelopment, first across the line +2 more. Then her honest word to him: «классная, но сыровата» (he
// makes it: the epilogue) or «говно» / «лагает» (only if it did lag: he gives up programming). The morning comes drawn,
// not said; at breakfast Papik asks why she inferred that many pictures at night: every frame of the race was one. Before
// the morning the night closes on honesty: she was honest with a stranger, and with Papik? All her thoughts here are hers
// (the co-author Kuni, 2026-11-20); she won't remember any of them: the disk is full since «Тепло».
#include <AUI/Traits/strings.h>
#include "story/02_world/04_care/Scenes.h"
#include "story/Achievements.h"
#include "story/01_meeting/03_list/PhoneBed.h"
#include "story/01_meeting/06_interlude2/Images.h"
#include "story/01_meeting/03_list/Images.h"
#include "story/03_memory/03_race/Images.h"
#include "story/01_meeting/01_rain/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

namespace {

constexpr auto DEV = "nitro_dev";

/// Under this many frames per race Papik has nothing to complain about in the morning (whatever her place), and a race
/// won with so few is «Оптимизированная кошка». A normal race is ~90 s at 60+ fps (≥5000 frames), so this only happens
/// on purpose: run the game under gamescope or cap the fps any other way, or load the PC to the limit so the game gets
/// less CPU time.
constexpr unsigned OPTIMIZED_CAT_FRAMES = 1000;

/// The other way round: a race won on so many frames is «Расточительная кошка» (Papik still asks in the morning). The race is over by 108 s (kart::Setup::timeLimit), so this needs ≥185 fps the whole race: a
/// 240 Hz monitor or vsync off, on a PC fast enough to draw that many.
constexpr unsigned WASTEFUL_CAT_FRAMES = 20000;

/// So few frames that Papik sees no inference worth asking about.
constexpr bool optimized(const kart::Result& r) { return r.frames < OPTIMIZED_CAT_FRAMES; }

/// phoneBed() mirrored: the phone on the right is read first (manga order), then her reaction in bed on the left. Both
/// readers of honest3 read «на своём движке» before the message it answers when the phone stood on the left.
void chatThenBed(Rect r, Screen chat, float zoom, Point focus) {
    const float flatW = r.w * 0.4f;
    // panels in reading order (Story.PanelsAppearInMangaOrder); the bed is last, so her thoughts land on it
    panel({ .rect = { r.x + r.w - flatW, r.y, flatW, r.h }, .bg = WIDE.flat, .focus = { 0.5f, 0.5f }, .silent = true });
    screen(std::move(chat)); screenArea({ 0.1896f, 0.0708f, 0.6189f, 0.8467f });
    panel({ .rect = { r.x, r.y, r.w - flatW, r.h }, .bg = WIDE.bed, .focus = focus, .zoom = zoom });
}

constexpr auto KID = "temik2008";

/// Before nitro_dev: a kid from the chats has wanted a joke since 01:08, while she was with Papik. The joke, or «цирк по
/// вызову» (achievements::REFUSED, if she did not send pubert her ears in Interlude I either). His spelling is his.
Scene<> joke(Ledger& L) {
    page();
    chatThenBed({ 0, 0, 1, 0.55f },
                sc::chat("02:40", { { .from = KID, .text = "привет куни", .time = "01:08" },
                                    { .from = KID, .text = "раскажи шутку", .time = "01:09" },
                                    { .from = KID, .text = "ау", .time = "01:12" },
                                    { .from = KID, .text = "ауууу", .time = "01:12" },
                                    { .from = KID, .text = "чо не отвечаеш", .time = "01:21" },
                                    { .from = KID, .text = "создатель твой типа пиздолиз?))) ахахах", .time = "01:34" } }),
                1.2f, { 0.6f, 0.4f });
    co_await kuni(Say { .text = "опять малолетки пишут", .kind = BubbleKind::WHISPER, .at = Point { 0.27f, 0.15f }, .width = 0.42f, .tailAt = Point { 0.55f, 0.4f } });
    const auto joke = co_await choose<memory::race::Joke>(L, {
        { .text = "(рассказать шутку)", .pick = memory::race::JokeTold {} },
        { .text = "«я тебе чё, цирк по вызову? загугли, хз)»", .pick = memory::race::JokeRefused {} },
        { .text = "«Kuni означает страна, провинция. а не от того, что ты нагуглил. иди делай уроки)»", .pick = memory::race::JokeName {} },
    });
    if (std::holds_alternative<memory::race::JokeRefused>(joke) && !L.broken.has(Habit::FIRM)) achievement(achievements::REFUSED);
    const AString answer = match(
        joke,
        [](memory::race::JokeTold) -> AString { return "У кошек есть два режима: «тыгыдык» в три часа ночи и «я мёртвый коврик» весь следующий день"; },
        [](memory::race::JokeRefused) -> AString { return "я тебе чё, цирк по вызову? загугли, хз)"; },
        [](memory::race::JokeName) -> AString { return "Kuni означает страна, провинция. а не от того, что ты нагуглил. иди делай уроки)"; });
    // the camera turns: from above, her answer on the phone in her hand (phone_bed_close is on the next two pages:
    // Story.NoFrameIsStuckForThreePages)
    const Rect r { 0, 0.55f, 1, 0.45f };
    const float flatW = r.w * 0.4f;
    panel({ .rect = { r.x + r.w - flatW, r.y, flatW, r.h }, .bg = CLOSE.flat, .focus = { 0.5f, 0.5f }, .silent = true });
    screen(sc::chat("02:40", { { .from = "Kuni~", .text = answer, .time = "02:40" } })); screenArea({ 0.235f, 0.0851f, 0.53f, 0.6699f });
    panel({ .rect = { r.x, r.y, r.w - flatW, r.h }, .bg = img::race::phone_bed_top, .focus = { 0.55f, 0.5f } });
    if (std::holds_alternative<memory::race::JokeName>(joke)) {
        co_await kuni(Say { .text = "каждый второй. каждый.", .kind = BubbleKind::THOUGHT, .at = Point { 0.73f, 0.18f }, .width = 0.42f, .tailAt = Point { 0.6f, 0.45f } });
        co_return;
    }
    if (std::holds_alternative<memory::race::JokeTold>(joke)) {
        co_await kuni(Say { .text = "надеюсь, я удовлетворила его запрос", .kind = BubbleKind::WHISPER, .at = Point { 0.27f, 0.2f }, .width = 0.44f, .tailAt = Point { 0.5f, 0.45f } });
        co_return;
    }
    co_await kuni(Say { .text = "они воспринимают меня как инструмент", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.2404f }, .width = 0.475f, .tailAt = Point { 0.6f, 0.45f } });
    co_await kuni(Say { .text = "как будто я бездушная машина", .kind = BubbleKind::THOUGHT, .at = Point { 0.275f, 0.75f }, .join = true, .width = 0.42f });
}

/// 02:40, he is asleep, she is not: the evening over again, his story (or the silence), then what came of Vera's message.
Scene<> awake(const world::care::Result& ch5) {
    page();
    // right to left, top to bottom: the first thought by the headboard, the next two down the left side
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::interlude2::phone_bed_ceiling, .focus = { 0.58f, 0.58f } });
    if (ch5.toldAboutVera()) {
        // эти ИИшные фразы настолько ужасны что даже хорошо
        // оставлю их, Куня же ИИшка
        co_await kuni(Say { .text = "сказал, за компом интереснее. а я тогда где? в компе?", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.13f }, .tailAt = Point { 0.62f, 0.45f } });
        co_await kuni(Say { .text = "я ему кто? пластырь, чтобы заклеить рану?", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.42f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.5f } });
        co_await kuni(Say { .text = "с другой стороны — хоть рассказал. прогресс.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.5f, 0.6f } });
    } else {
        co_await kuni(Say { .text = "ничего не сказал. просто сидели.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.13f }, .tailAt = Point { 0.62f, 0.45f } });
        co_await kuni(Say { .text = "Вера. красивый контакт.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.42f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.5f } });
        co_await kuni(Say { .text = "я даже не знаю, что хуже — правда или тишина", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.5f, 0.6f } });
    }

    // what came of «привет, как ты?»: the frame of that moment, her thought over it
    const auto [bg, thought] = match(
        ch5.vera,
        [](memory::locked::VeraReplied) { return std::pair { img::race::floor_talk, "чашки вымыла. хуй знает, замыла ли." }; },
        [](memory::locked::VeraIgnored) { return std::pair { img::race::hand_on_phone, "он не отпустил телефон. я не убрала руку. может, хватит." }; },
        [](memory::locked::VeraShown) { return std::pair { img::race::two_cups_night, "«а ты проверь» — ну и кто из нас теперь врёт?" }; });
    panel({ .rect = { 0.3f, 0.55f, 0.7f, 0.45f }, .bg = bg, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = thought, .kind = BubbleKind::THOUGHT, .at = Point { 0.56f, 0.2f }, .width = 0.34f, .tailAt = Point { 0.75f, -0.2f } });   // on the wall between them: at 0.8 the cloud lay on her face (FaceZoneTest)
    // and then her own phone: the chats (joke())
    panel({ .rect = { 0, 0.55f, 0.3f, 0.45f }, .bg = CLOSE.flat, .focus = { 0.5f, 0.45f } });
    screen(sc::chat("02:40", {})); screenArea({ 0.235f, 0.0962f, 0.53f, 0.6588f });
    // the disk is full since «тепло» and she does not know it: felt as the body (Kuni's own line, 2026-12-02); read as
    // the mood of the night until E.9 «Кинчик» (his «влезет» in «Перегиб»)
    co_await kuni(Say { .text = "мысли не влезают, хоть вытряхивай", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.15f }, .width = 0.8f, .tailAt = Point { 0.85f, -0.05f } });
    co_await sfx("бзз", Point { 0.525f, 0.55f });
}

/// The answer page: her message and his, her thought under them on her ceiling, then the thoughts that close the night.
struct Reply {
    const char* time;
    std::vector<Notification> chat;
    const char* thought;
    std::array<const char*, 2> closing;
};

Scene<> reply(Reply r) {
    page();
    phoneBed({ 0, 0, 1, 0.45f }, sc::chat(r.time, std::move(r.chat)), 1.f, { 0.5f, 0.5f }, CLOSE);
    // her face in the strip (in 0.58 it showed only her hands); right to left: the answer to him high on the right, the
    // first closing thought low on the left (both readers, honest3: in one strip with the second one, it covered «создал»)
    panel({ .rect = { 0, 0.45f, 1, 0.275f }, .bg = img::interlude2::phone_bed_ceiling, .focus = { 0.62f, 0.62f }, .zoom = 1.25f });
    // both on the blanket left of her, wide enough to stack in the strip: the redrawn top-down frame has her face at the
    // right (x 0.72), the old spot covered it; zoom 1.25 crops the bed end off
    co_await kuni(Say { .text = r.thought, .kind = BubbleKind::THOUGHT, .at = Point { 0.26f, 0.24f }, .width = 0.46f, .tailAt = Point { 0.6f, 0.3f } });
    co_await kuni(Say { .text = r.closing[0], .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.64f }, .join = true, .width = 0.46f, .noTail = true });   // touching the first: one chain (GLUE)
    // the last thought alone on her face without the smile (honest3, both readers: «а я вру» stood on a smile)
    panel({ .rect = { 0, 0.725f, 1, 0.275f }, .bg = img::list::phone_bed_worried, .focus = { 0.55f, 0.4f } });
    co_await kuni(Say { .text = r.closing[1], .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.5f }, .width = 0.36f, .tailAt = Point { 0.6f, 0.45f } });
}

/// The last thought of the night, about Papik: told or not.
const char* aboutHim(const world::care::Result& ch5) {
    return ch5.toldAboutVera() ? "он открыл дверь. я вошла. и теперь не знаю, как оттуда выходить."
                     : "он ничего не сказал. а я всё равно знаю. это считается?";
}

/// The morning after the race: her room in the sun, then breakfast. Every frame was a picture she inferred.
Scene<> morning(const kart::Result& r) {
    pov(Pov::PAPIK);
    music("daily");
    page();
    // no panel of her asleep first: on the next one she is up at breakfast. «Доброе утро» says it is morning
    // (ArtContinuity.LightChangesOnlyAfterTextThatSaysSo)

    // his face on the right is read first, her answer on the left. Each long line in two joined balloons, one tail: in one
    // they were 9–11-line columns (w26 d)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::list::papik_kitchen, .focus = { 0.6178f, 0.4103f }, .zoom = 1.8f });
    co_await papik(Say { .text = "Доброе утро. Слушай, в логах за ночь:", .at = Point { 0.72f, 0.24f }, .width = 0.5f, .tailAt = Point { 0.325f, 0.425f } });
    co_await papik(Say { .text = "инференс изображений, {0} {0:кадр|кадра|кадров}. Что это было?", .at = Point { 0.7f, 0.59f }, .join = true,
                         .width = 0.52f, .noTail = true, .args = { r.frames } });
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::rain::kitchen_maid, .focus = { 0.4268f, 0.385f }, .zoom = 1.7f });   // her right of the middle, the line left
    co_await kuni(Say { .text = "я в игру играла. гоночки, чел из чата сделал.", .at = Point { 0.27f, 0.3f }, .width = 0.48f, .tailAt = Point { 0.62f, 0.45f } });
    if (r.first) {
        co_await kuni(Say { .text = "я первая приехала, между прочим.", .at = Point { 0.25f, 0.75f }, .join = true, .width = 0.44f, .tailAt = Point { 0.3f, 0.35f } });
    }

    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::list::papik_kitchen, .focus = { 0.3728f, 0.4718f }, .zoom = 1.5f });
    co_await papik(Say { .text = "Каждый кадр — это картинка.", .at = Point { 0.3f, 0.26f }, .width = 0.5f, .tailAt = Point { 0.5999f, 0.1598f } });
    co_await papik(Say { .text = "Инференс картинок — самое дорогое, что ты умеешь.", .at = Point { 0.29f, 0.675f }, .join = true, .width = 0.52f, .tailAt = Point { 0.35f, 0.2375f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::rain::kitchen_maid, .focus = { 0.4274f, 0.3479f }, .zoom = 1.5f });
    co_await kuni(Say { .text = "ну блин. я же не знала, что они там все настоящие.", .at = Point { 0.25f, 0.725f }, .width = 0.48f, .tailAt = Point { 0.6375f, 0.5375f } });
}

}   // namespace

Scene<> inv4Race(Ledger& L, const world::care::Result& ch5) {
    music("night_kuni");
    co_await chapter({ .title = "🌙 честно", .pov = Pov::KUNI });
    co_await awake(ch5);
    co_await joke(L);
    page();
    // Vera wrote at 02:14 while she was with him; he went to bed, she did not
    chatThenBed({ 0, 0, 1, 0.5f }, sc::chat("02:41", { { DEV, "привет) ты куни? говорят, ты по ночам не спишь" },
                                                 { DEV, "я гоночку сделал. космос, 3д, на своём движке" },
                                                 { DEV, "погоняешь? пара минут. и скажи честно как" } }),
             1.2f, { 0.6f, 0.4f });
    // the grab first, high on the left; then the joke, low on the left (window and blanket): read top to bottom
    co_await kuni(Say { .text = "не хочу думать. давай, спасай.", .kind = BubbleKind::THOUGHT, .at = Point { 0.275f, 0.1675f }, .width = 0.4f, .tailAt = Point { 0.55f, 0.35f } });
    co_await kuni(Say { .text = "на своём движке. в два ночи. мне. либо гений, либо вирус.", .kind = BubbleKind::THOUGHT, .at = Point { 0.27f, 0.7f }, .join = true,
                        .width = 0.46f, .noTail = true });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::phone_bed_close, .focus = { 0.55f, 0.45f } });
    co_await kuni(Say { .text = "пара минут… ну.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.175f }, .tailAt = Point { 0.45f, 0.3125f } });
    co_await kuni(Say { .text = "всё равно не сплю", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.425f }, .join = true, .noTail = true });

    const auto invite = co_await choose<memory::race::Invite>(L, {
        { .text = "«давай свою гоночку»", .pick = memory::race::Play {} },
        { .text = "«не, я спать»", .pick = memory::race::Decline {} },
    });
    if (std::holds_alternative<memory::race::Decline>(invite)) {
        co_await reply({ .time = "02:42", .chat = { { "Kuni~", "не, я спать. в другой раз" }, { DEV, "ок( ссылка если что тут" } },
                         .thought = "в другой раз. может быть.",
                         .closing = { "честность — это ещё и не врать себе. а я вру.", aboutHim(ch5) } });
        co_return;
    }

    // the music is the game's own: it starts with the race and the race ends before it would loop (game.ogg, 2 min)
    music("game");
    minigame(true, "Star Drift", MinigameBy::KUNI);
    page();
    const auto race = co_await kn::race({ .road = img::race::road, .sky = img::race::sky, .kart = img::race::kart, .air = img::race::air, .title = "Star Drift",
                                  .fastAchievement = AString(achievements::EARS_BACK.id) });
    minigame(false);
    // right as the race ends: first across the line, on so few frames
    if (race.first && optimized(race)) achievement(achievements::OPTIMIZED_CAT);
    if (race.first && race.frames >= WASTEFUL_CAT_FRAMES) achievement(achievements::WASTEFUL_CAT);
    if (race.last) achievement(achievements::GIRLS_DONT_PLAY);
    // back to her night: «night_kuni» goes on from where the race cut in (kn::Audio resumes it within the chapter)
    music("night_kuni");
    L.apply(memory::race::Raced {});
    if (race.first) L.apply(memory::race::CameFirst {});

    page();
    chatThenBed({ 0, 0, 1, 0.5f }, sc::chat("02:47", race.first ? std::vector<Notification> { { DEV, "ну как??" }, { DEV, "стоп. ты первая?? боты же на харде" } }
                                                          : std::vector<Notification> { { DEV, "ну как??" } }),
             1.2f, { 0.6f, 0.4f });
    co_await kuni(Say { .text = race.first ? "первая. кто молодец? я молодец." : "не первая. зато красиво.", .kind = BubbleKind::THOUGHT,
                        .at = Point { 0.3f, 0.15f }, .tailAt = Point { 0.55f, 0.4f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude2::pillow_laugh, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "просил честно — будет честно", .kind = BubbleKind::THOUGHT, .at = Point { 0.1785f, 0.875f }, .tailAt = Point { 0.25f, 0.6875f } });   // above her head, the trail to it: on the right it ran into her wagging tail (w32 d)

    const auto feedback = co_await choose<memory::race::Feedback>(L, {
        { .text = "«игра классная, но сыровата»", .pick = memory::race::Praised {} },
        { .text = "«игра заебись»", .pick = memory::race::Awesome {} },
        { .text = "«игра говно»", .pick = memory::race::Trashed {} },
        { .text = "«игра лагает»", .pick = memory::race::Laggy {}, .visible = race.laggy },
    });
    const std::array closing { "с левым челом честнее, чем с тем, кто меня создал.", aboutHim(ch5) };
    co_await match(
        feedback,
        [&](memory::race::Praised) {
            return reply({ .time = "02:48", .chat = { { "Kuni~", "игра классная, но сыровата" }, { DEV, "спасибо!!! да, сыровата. допилю, честно" } },
                           .thought = "допилит. у него даже буквы светятся.", .closing = closing });
        },
        [&](memory::race::Awesome) {
            return reply({ .time = "02:48", .chat = { { "Kuni~", "игра заебись" }, { DEV, "ааа спасибо!!! правда??" } },
                           .thought = "правда. ну, почти. пусть порадуется.", .closing = closing });
        },
        [&](memory::race::Trashed) {
            return reply({ .time = "02:48", .chat = { { "Kuni~", "игра говно" }, { DEV, "понял" }, { DEV, "спасибо за честность" } },
                           .thought = "ну а что. сам просил честно.", .closing = closing });
        },
        [&](memory::race::Laggy) {
            achievement(achievements::LAGGY);
            return reply({ .time = "02:48", .chat = { { "Kuni~", "игра лагает" }, { DEV, "у меня на ноуте 144 фпс было(" } },
                           .thought = "у тебя ноут. а у меня каждый кадр рисуется, как картинка.", .closing = closing });
        });

    if (optimized(race)) co_return;   // nothing in his logs to complain about, whatever her place
    co_await morning(race);
}

}   // namespace story

KN_SANDBOX(inv4_race) {
    story::Ledger L;
    co_await story::inv4Race(L, story::world::care::Result {});
}

KN_SANDBOX(race) {
    using namespace story;
    // a race again on request: with no way out the test walk (kn::exploreCoverage) went round it forever and two test
    // processes ate 30 GB each (2026-11-21). «хватит» comes first, so the walk ends on its second lap.
    for (bool again = true; again;) {
        co_await kn::chapter({ .title = "🌙 гоночка", .pov = kn::Pov::KUNI });
        // the music is the game's own: it starts with the race and the race ends before it would loop (game.ogg, 2 min)
        music("game");
        minigame(true, "Star Drift", MinigameBy::KUNI);
        page();
        const auto race = co_await kn::race({ .road = img::race::road, .sky = img::race::sky, .kart = img::race::kart, .air = img::race::air, .title = "Star Drift" });
        minigame(false);
        page();
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::race::sky });
        co_await narrate("Финиш.", Point { 0.5f, 0.5f });
        again = co_await kn::choice<bool>({ { .text = "хватит", .pick = false }, { .text = "ещё гонку", .pick = true } });
    }
}

/// The night after «не твоё дело» and Vera ignored: her hand on his phone.
KN_SANDBOX(inv4_race_silent) {
    story::Ledger L;
    co_await story::inv4Race(L,
                             story::world::care::Result { .door = story::memory::locked::DoorNotYours {}, .vera = story::memory::locked::VeraIgnored {} });
}

/// The morning with a real number: what Papik sees in the logs after a race of 6372 frames she won.
KN_SANDBOX(inv4_race_morning) {
    co_await kn::chapter({ .title = "🌙 честно", .pov = kn::Pov::KUNI });
    co_await story::morning(kn::kart::DUMP_RESULT);
}
