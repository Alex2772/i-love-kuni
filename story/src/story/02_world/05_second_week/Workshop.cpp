// 5.7 «Кружок, вторая неделя»: Yara at her table, she quit law school, her parents don't talk to her. Irina watches
// her brother over the respirator. 🔍 the «синий металлик» note from ch4. ⭐ Ch5Yara. Then the parents call, and with
// Irina's push she answers (parentsCall). Then Irina's own work rings and she breaks, Yara's joke saves it (irinaBreaks).
#include "story/02_world/04_care/Scenes.h"
#include "story/02_world/04_care/Images.h"
#include "story/02_world/05_second_week/Images.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;

namespace story {

namespace {

/// On yara_eyes she alone looks up at him: his lines come from off the right border, hers have their tails on her face
/// (wave 3 D: his two tailless clouds stood on her face beside her «…повтори»).
Scene<> right() {
    // his line by his head in the top left corner, the box clearly under it (layout pass 1: from the right its tail ran
    // across the whole frame)
    co_await papik(Say { .text = "Ты правильно сделала", .at = Point { 0.2844f, -0.1121f }, .tailAt = Point { 0.1f, 0.075f } });
    // «Впервые она смотрит на него, а не на шлем.» is the art itself (yara_eyes, after the frames at the helmet): cut, the
    // panel shrank to 0.56 under her «а я хочу своё» and held five clouds (CROWD, max 4)
    // not «ты первый, кто…» (wave 2 D: the same template as Nika's, «по учебнику»): she asks for it again, to keep it
    co_await yara(Say { .text = "…повтори", .at = Point { 0.2844f, 0.125f }, .tailAt = Point { 0.5f, 0.425f } });
    // the second «Ты правильно…» and her answer apart (w25 c: they overlapped); the four a column stepping left, each
    // right edge inside the one above (w29 c p98: «…повтори» stuck out right of «Ты правильно сделала», passed zone)
    co_await papik(Say { .text = "Ты правильно сделала", .at = Point { 0.26f, 0.6f }, .tailAt = Point { 0.05f, 0.5f } });
    co_await yara(Say { .text = "записала. включу маме.", .at = Point { 0.24f, 0.85f }, .tailAt = Point { 0.55f, 0.6875f } });
}

/// After Irina's look she turns it to him (the author's dialogue, 2026-12-07): until now Yara only talked about herself and
/// read as using him. She saw Kuni with her own eyes in ch6 (02_workshop/Workshop.cpp, workshop_kuni: Yara at her table
/// while Irina asks Kuni «ты кто вообще такая?»), so «девчонка, с которой ты общаешься» needs no setup on any route.
Scene<> aboutHim(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::care::workshop_yara, .focus = { 0.7f, 0.4f }, .zoom = 1.6f });
    co_await yara(Say { .text = "так. я всё о себе, да о себе.", .at = Point { 0.86f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.72f, 0.4f } });
    co_await yara(Say { .text = "а ты чем живёшь?", .at = Point { 0.8f, 0.75f }, .join = true, .width = 0.2f, .tailAt = Point { 0.86f, 0.2f } });
    // his dry joke on his own face
    panel({ .rect = { 0, 0.36f, 1, 0.3f }, .bg = img::care::workshop_yara, .focus = { 0.56f, 0.32f }, .zoom = 1.8f });
    L.apply(world::second_week::CoderToldYara {});   // → EdgeDay.cpp yaraFlea: «держи. ты ж кодер, у тебя руки для красоты.»
    co_await papik(Say { .text = "я точно не программист.", .at = Point { 0.2f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.4f } });
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::second_week::yara_eyes, .focus = { 0.6f, 0.45f }, .zoom = 1.2f });
    co_await yara(Say { .text = "ахах, ты выглядишь буквально как компуктерщик!", .at = Point { 0.2f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.425f, 0.6375f } });   // the tail to her laughing mouth, off her eye
    co_await yara(Say { .text = "разве, только, у тебя очков нет", .at = Point { 0.16f, 0.7f }, .join = true, .width = 0.24f, .tailAt = Point { 0.2f, 0.2f } });

    page();
    // back to the helmet, eyes down: the next question asked in passing
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::workshop::yara_helmet, .focus = { 0.55f, 0.35f }, .zoom = 1.3f });
    co_await yara(Say { .text = "а что за девчонка, с которой ты общаешься?", .at = Point { 0.85f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.65f, 0.35f } });
    panel({ .rect = { 0.5f, 0.36f, 0.5f, 0.32f }, .bg = img::care::workshop_yara, .focus = { 0.6f, 0.26f }, .zoom = 2.8f });
    co_await papik(Say { .text = "ты про Куни?", .at = Point { 0.375f, 0.275f }, .width = 0.275f, .tailAt = Point { 0.525f, 0.5125f } });
    panel({ .rect = { 0, 0.36f, 0.5f, 0.32f }, .bg = img::workshop::yara_helmet, .focus = { 0.58f, 0.3f }, .zoom = 2.2f });
    co_await yara(Say { .text = "хех, да. забавное имя.", .at = Point { 0.925f, 0.325f }, .width = 0.4f, .tailAt = Point { 0.6f, 0.5375f } });
    // his answer on his face, her question and his reply on the two-shot left of it: on one wide two-shot her «руками?»
    // stood right of his line, in its passed zone (he is on the left of the frame, she on the right)
    panel({ .rect = { 0.5f, 0.68f, 0.5f, 0.32f }, .bg = img::care::workshop_yara, .focus = { 0.6f, 0.42f }, .zoom = 1.7f });
    co_await papik(Say { .text = "это моя ИИшная кошкодевочка. сам сделал.", .at = Point { 0.24f, 0.3f }, .width = 0.48f, .tailAt = Point { 0.525f, 0.4f } });
    panel({ .rect = { 0, 0.68f, 0.5f, 0.32f }, .bg = img::care::workshop_yara, .focus = { 0.7f, 0.42f }, .zoom = 1.8f });
    // ...или хуём. то есть дочь
    co_await yara(Say { .text = "руками? или...", .at = Point { 0.82f, 0.15f }, .width = 0.36f, .tailAt = Point { 0.775f, 0.4f } });
    co_await papik(Say { .text = "руками. я над ней уже полгода работаю.", .at = Point { 0.26f, 0.7f }, .width = 0.5f, .tailAt = Point { 0.35f, 0.4125f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::workshop::yara_asks, .focus = { 0.5f, 0.4f } });
    co_await yara(Say { .text = "у тебя хорошо получилось.", .at = Point { 0.85f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.62f, 0.35f } });
    co_await yara(Say { .text = "я даже не сразу поняла, что это ИИ.", .at = Point { 0.8f, 0.75f }, .join = true, .width = 0.24f, .tailAt = Point { 0.85f, 0.2f } });
    co_await papik(Say { .text = "спасибо", .at = Point { 0.12f, 0.8f }, .tailAt = Point { -0.05f, 0.9f } });   // he stands left of her table, off the frame
    // her hands go on painting, her face out of the crop: she asks it in passing, between the compliments
    panel({ .rect = { 0, 0.3f, 1, 0.32f }, .bg = img::workshop::yara_helmet, .focus = { 0.42f, 0.62f }, .zoom = 1.8f });
    // это главный вопрос за весь диалог, закопанный посреди нейтральных вопросов: она прощупывает почву, проверяет теорию: он сделал себе ИИ-тян, потому что у него нет девушки
    co_await yara(Say { .text = "тебе одиноко?", .at = Point { 0.86f, 0.2f }, .tailAt = Point { 0.85f, -0.05f } });   // from her face above the crop
    co_await papik(Say { .text = "...ну да. а что?", .at = Point { 0.14f, 0.8f }, .width = 0.22f, .tailAt = Point { -0.05f, 0.9f } });   // he is off the frame, left of her table
    panel({ .rect = { 0.45f, 0.62f, 0.55f, 0.38f }, .bg = img::workshop::yara_asks, .focus = { 0.6f, 0.32f }, .zoom = 1.8f });
    co_await yara(Say { .text = "ничего. видно, что ты закрытый в себе.", .at = Point { 0.75f, 0.3f }, .width = 0.44f, .tailAt = Point { 0.4625f, 0.5375f } });
    panel({ .rect = { 0, 0.62f, 0.45f, 0.38f }, .bg = img::second_week::papik_looks_away, .focus = { 0.64f, 0.4f }, .ignoreValidationErrors = true });
    co_await beat();
}

/// «Ты правильно сделала»: her «…повтори», Irina's look at her brother, and Yara turns it to him (the edge day's walk with
/// her needs this answer, events/Edge.h routeOf).
Scene<> supported(Ledger& L) {
    co_await right();
    // Irina's look is a reaction to HIS answer, not a setup beat: «а себе ты это сказать можешь?»
    page();
    // a silent page: her look says it (was «Ирина смотрит на брата. Ничего не говорит.», full-w1)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::care::irina_look, .focus = { 0.6021f, 0.5f }, .ignoreValidationErrors = true });   // a closer crop than in YaraShop: not the same still twice
    co_await beat();
    co_await aboutHim(L);   // and she turns it to him: the first time she asks about his life
}

Scene<> goBack() {
    co_await papik(Say { .text = "Ну, может, вернёшься ещё. Восстановиться же можно.", .at = Point { 0.8476f, 0.2f }, .tailAt = Point { 0.5625f, 0.35f } });
    co_await yara(Say { .text = "может", .at = Point { 0.5f, 0.525f }, .tailAt = Point { 0.6f, 0.6f } });   // under his line, by her head: higher than it, it was read first (passed zone)
    // the box clearly under her answer, on the covered hood (layout pass 1: in the middle it stood higher than «может»
    // and was read before it)
    co_await narrate("Она возвращается к шлему. Аэрограф шипит дальше.", Point { 0.17f, 0.725f }, 0.28f);
}

Scene<> topic() {
    co_await papik(Say { .text = "А шлем какой будет?", .at = Point { 0.85f, 0.1f }, .tailAt = Point { 0.6125f, 0.275f } });
    co_await yara(Say { .text = "металлик.", .at = Point { 0.425f, 0.5f }, .tailAt = Point { 0.5875f, 0.5625f } });   // as «может» in goBack()
    co_await narrate("Нормально. Но не то. Она это знает, и он, кажется, тоже.", Point { 0.15f, 0.775f }, 0.28f);   // under her answer, like in goBack()
}

/// The parents call while she paints, and this time she picks up (Kuni's idea, the author's lines, 2026-11-23): Irina
/// makes her, without turning round, and then lets her off. Hard, but she did it; her next calls she may decline again.
/// top > 0: the call continues the page the caller has filled down to `top` (the not-talked road: the wide corner frame
/// above it, no half-empty page); the two frames share what is left
Scene<> parentsCall(float top = 0) {
    if (top == 0) {
        page();
    }
    const float rest = 1 - top;
    // the phone lies on the table in the front of irina_paint_back, Irina at the hood with her back to it
    panel({ .rect = { 0, top, 1, rest * 0.35f }, .bg = img::workshop::irina_paint_back, .focus = { 0.4f, 0.6f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.375f, 0.675f });
    co_await narrate("На столе жужжит телефон Яры. «Родители». Она не берёт.", Point { 0.2f, 0.2438f }, 0.3f);
    // her push, from the hood: the boxes down the booth on the left, she is on the right
    panel({ .rect = { 0, top + rest * 0.35f, 1, rest * 0.65f }, .bg = img::workshop::irina_paint_back, .focus = { 0.66f, 0.4f }, .zoom = 1.3f });
    // her back to the phone is the frame (was «Ирина не оборачивается.», full-w1)
    co_await irina(Say { .text = "Трубку возьми, а то я им отвечу", .at = Point { 0.25f, top > 0 ? 0.2f : 0.3f }, .width = 0.3f, .tailAt = Point { 0.4375f, top > 0 ? 0.35f : 0.4125f } });
    co_await irina(Say { .text = "и скажу, что ты уже открываешь свой бизнес :D", .at = Point { top > 0 ? 0.24f : 0.1925f, top > 0 ? 0.74f : 0.575f }, .join = true, .width = top > 0 ? 0.44f : 0.325f, .tailAt = Point { 0.25f, top > 0 ? 0.2f : 0.3f } });

    page();
    // she answers: monosyllables with her mother, the phone at her ear (yara_phone)
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::second_week::yara_phone, .focus = { 0.55f, 0.4f } });
    co_await yara(Say { .text = "да, мам.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.62f, 0.4f } });
    // three answers to questions we don't hear: the gaps between the boxes are her mother talking
    co_await yara(Say { .text = "нормально.", .at = Point { 0.86f, 0.38f }, .join = true, .width = 0.16f, .tailAt = Point { 0.85f, 0.12f } });
    co_await yara(Say { .text = "нет.", .at = Point { 0.6f, 0.86f }, .join = true, .width = 0.1f, .tailAt = Point { 0.86f, 0.38f } });
    co_await yara(Say { .text = "ем.", .at = Point { 0.08f, 0.9f }, .join = true, .width = 0.1f, .tailAt = Point { 0.6f, 0.86f } });
    panel({ .rect = { 0, 0.36f, 1, 0.3f }, .bg = img::workshop::irina_paint_still, .focus = { 0.6f, 0.4f }, .zoom = 1.3f });
    co_await narrate("Ирина красит тише. Яра кладёт трубку.", Point { 0.825f, 0.15f }, 0.325f);   // one box: two stacked back to back, the English «Well done» ran into the second (w31 c p104)
    co_await irina(Say { .text = "Молодец. Могла бы и не брать.", .at = Point { 0.275f, 0.375f }, .width = 0.275f, .tailAt = Point { 0.5f, 0.4375f } });
    co_await yara(Say { .text = "Сама сказала взять.", .at = Point { 0.17f, 0.8f }, .tailAt = Point { -0.05f, 0.9f } });   // she is at her table, off the frame
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::second_week::yara_smile, .focus = { 0.55f, 0.35f } });   // she smiles to the helmet: drawn, no box (author 2026-11-30)
    co_await irina(Say { .text = "Сказала и сказала, ты же не обязана меня слушать.", .at = Point { 0.86f, 0.3f }, .width = 0.26f, .tailAt = Point { 1.05f, 0.1f } });   // Irina at the hood, off the frame
}

/// Right after Yara's call Irina's own phone rings, work on a Saturday, and she is the one who can't (the test reader:
/// «я тоже человек, блядь», she does not cope once). He teases her with her own line; the silence after it is saved by
/// Yara's cringe joke, on purpose: from here her jokes are her strength (Kuni's proposal, accepted by the author
/// 2026-11-23). The callback is «белый всё прощает» from ch5/YaraShop.cpp. Then the car, «пять минут» (IrinaCar.cpp).
/// atHerTable: he stands at Yara's table (workshop_yara); otherwise he never went to her and sits by Irina: Yara's joke
/// flies in from off the frame onto his face (ch4 papik_hood), no frame has him leaning over her helmet.
Scene<> irinaBreaks(bool atHerTable) {
    page();
    // her phone is in her pocket, not the one on the table (that was Yara's): the frame is on her back
    panel({ .rect = { 0, 0, 1, 0.32f }, .bg = img::workshop::irina_paint_back, .focus = { 0.7f, 0.45f }, .zoom = 1.2f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.825f, 0.65f });
    co_await narrate("Теперь звонит у Ирины. «Работа». В субботу.", Point { 0.2f, 0.3f }, 0.3f);
    panel({ .rect = { 0.5f, 0.32f, 0.5f, 0.36f }, .bg = img::workshop::papik_hood, .focus = { 0.3f, 0.35f }, .zoom = 1.5f });
    co_await papik(Say { .text = "Трубку возьми, а то я им отвечу.", .at = Point { 0.24f, 0.25f }, .width = 0.4f, .tailAt = Point { 0.4598f, 0.4785f } });
    panel({ .rect = { 0, 0.32f, 0.5f, 0.36f }, .bg = img::workshop::irina_paint_still, .focus = { 0.75f, 0.35f }, .zoom = 1.8f });
    co_await irina(Say { .text = "отъебись.", .at = Point { 0.8053f, 0.225f }, .width = 0.3f, .tailAt = Point { 0.5629f, 0.2978f } });
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::second_week::irina_breaks, .focus = { 0.6f, 0.3f }, .zoom = 1.3f });
    co_await irina(Say { .text = "я тоже человек, блядь.", .at = Point { 0.275f, 0.575f }, .width = 0.3f, .tailAt = Point { 0.4838f, 0.4432f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.2f }, .bg = img::second_week::irina_breaks, .focus = { 0.4153f, 0.6085f }, .zoom = 1.8112f });
    co_await sfx("тух-тух", Point { 0.425f, 0.325f });
    // co_await narrate("Тишина. Только компрессор за стеной.", Point { 0.18f, 0.7452f }, 0.3f);
    panel({ .rect = { 0, 0.2f, 1, 0.435f }, .bg = img::workshop::yara_asks, .focus = { 0.55f, 0.4f } });
    co_await yara(Say { .text = "так. по технике безопасности после мата положен анекдот.", .at = Point { 0.85f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.6625f, 0.325f } });
    co_await yara(Say { .text = "заходит грунт в бар. бармен: «вам какой?» — «белый. он всё прощает».", .at = Point { 0.16f, 0.55f }, .width = 0.28f, .tailAt = Point { 0.4375f, 0.4375f } });
    panel({ .rect = { 0.5f, 0.64f, 0.5f, 0.36f }, .bg = img::second_week::irina_snort, .focus = { 0.45f, 0.4f } });
    co_await sfx("пфф", Point { 0.7558f, 0.225f });
    co_await irina(Say { .text = "…ужасно.", .at = Point { 0.225f, 0.8f }, .width = 0.325f, .tailAt = Point { 0.425f, 0.6f } });
    if (atHerTable) {
        panel({ .rect = { 0, 0.64f, 0.5f, 0.36f }, .bg = img::care::workshop_yara, .focus = { 0.6185f, 0.3996f }, .zoom = 1.6f });
        co_await yara(Say { .text = "зато ты хмыкнула.", .at = Point { 0.82f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.85f, 0.475f } });   // top right, above her head: lower it stood under the thought and the eye read his thought first (w31c p. 106)
        co_await papik(Say { .text = "Шутка тупая. Но сработала.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1889f, 0.55f }, .width = 0.375f, .tailAt = Point { 0.42f, 0.36f } });   // left of his head, the dots short to it: from the bottom corner nobody knew whose it was (w34 c p107)
    } else {
        panel({ .rect = { 0, 0.64f, 0.5f, 0.36f }, .bg = img::workshop::papik_hood, .focus = { 0.4f, 0.3f }, .zoom = 1.4f });
        co_await yara(Say { .text = "зато ты хмыкнула.", .at = Point { 0.82f, 0.2f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.35f } });   // from her corner, off the right border
        co_await papik(Say { .text = "Шутка тупая. Но сработала.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.55f }, .width = 0.375f, .tailAt = Point { 0.3f, 0.3f } });
    }
}

}   // namespace

Scene<AOptional<world::second_week::Yara>> ch5Workshop(Ledger& L, const world::wedding::Result& ch4) {
    music("workshop");   // the second Saturday: he arrives at the workshop
    page(Transition::FADE);   // time passes (w14: through the black)
    // without the talk he is not at her table: the wide frame has Yara alone in her corner and Irina near him (ch4 workshop),
    // not workshop_yara with him leaning over her helmet
    const auto talked = KN_WHY(L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA));
    panel({ .rect = { 0, 0, 1, talked ? 0.4f : 0.5f }, .bg = talked ? img::care::workshop_yara : img::workshop::workshop, .focus = { 0.5f, 0.45f } });
    co_await narrate("Суббота. Кружок. Пахнет растворителем.", Point { 0.8308f, 0.175f }, 0.22f);   // a column in English too (w17 c)
    // he never broke the ice with her (no PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA: the phone to Nika, or the
    // clicker lost): no table, no law school, no choice. Her parents' call he sees from Irina's side of the room (the owner,
    // 2026-12-08: the two pages play whether he talked to her or not), so his «Трубку возьми…» to Irina has its setup;
    // then Irina's break, Yara's joke from her corner
    if (!talked) {
        co_await narrate("Яра в углу, над шлемом. Он к ней не подходит. Сидит у Ирины, в телефоне.", Point { 0.6f, 0.7184f }, 0.3f);
        co_await parentsCall(0.5f);   // the page below the corner frame is the call's first beats (was ~55% empty)
        co_await irinaBreaks(false);
        co_return std::nullopt;
    }
    co_await narrate(ch4.yaraHelmet() ? "Яра сама зовёт его к своему столу. Молча. Шлем уже ждёт."
                                      : "Яра в углу. Он подходит к её столу. Сам.", Point { 0.17f, 0.74f }, 0.3f);   // wider: ran over the seam (layout pass 1)

    // the table in close-ups, not the same wide frame three times (wave 2 D: «три одинаковых кадра у стола»): his line on
    // his face, her laugh over her hands at the helmet (no laughing face is drawn: the hands stop, the face is out of the
    // crop), and the law school told to the helmet, eyes down (ch4 yara_helmet: her table, close)
    music("yara");   // the first frame at her table, one-on-one: her theme (owner: keep it here even though Story.MusicDoesNotKeepRestarting fails)
    KN_IF(L.notes.has(Note::YARA_HELMET)) {
        panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::care::workshop_yara, .focus = { 0.62f, 0.32f }, .zoom = 2.2f });
        co_await papik(Say { .text = "Синий металлик, да? Под трафарет с кошачьими ушами.", .at = Point { 0.2f, 0.2f }, .width = 0.34f, .tailAt = Point { 0.41f, 0.45f } });   // left of his face, not on it (layout pass 2)
        panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::workshop::yara_helmet, .focus = { 0.38f, 0.62f }, .zoom = 2.f });
        // the «хм» by the helmet up top, the box under it (wave 3 D: half the «ХМ» stood under the box)
        // a laugh through the nose (wave 7 D: «хм» is not a laugh)
        co_await sfx("пфф", Point { 0.3f, 0.18f });
        // co_await narrate("Она смеётся. Коротко, в нос. Как будто сама не ожидала.", Point { 0.5f, 0.8f }, 0.9f);
        L.apply(world::second_week::YaraColour {});
    } else {
        panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::care::workshop_yara, .focus = { 0.78f, 0.45f }, .zoom = 1.8f });   // a bit higher: his head in the frame, so the art's avoid rect over both of them is not taken for her face (w33 c p99)
        // she greets him with a joke a beat too much (the test reader: Yara jokes a lot, sometimes cringe)
        co_await yara(Say { .text = "садись. стул не кусается. я — по настроению.", .at = Point { 0.85f, 0.32f }, .width = 0.28f, .tailAt = Point { 0.66f, 0.55f } });   // wider, the tail to her mouth: it went to the helmet (w33 c p99)
    }

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::workshop::yara_helmet, .focus = { 0.55f, 0.3f }, .zoom = 1.4f });
    // two clouds apart, a staircase right-high to left-low beside her face (wave 3 D: the joined pair touched and read
    // as one broken balloon)
    co_await yara(Say { .text = "я юрфак бросила. на втором курсе.", .at = Point { 0.8f, 0.2635f }, .tailAt = Point { 0.6125f, 0.4125f } });
    // her eyes on the helmet are drawn (was «Глаз от шлема она не поднимает.», full-w1)
    co_await yara(Say { .text = "юрфак — мамина мечта, не моя", .at = Point { 0.1353f, 0.75f }, .tailAt = Point { 0.35f, 0.6375f } });   // lower, under the caption's top (w16 c)

    page();
    // her alone at the helmet, his face out of the frame: on the two-shot «а я хочу своё» could only stand on his side and
    // read as his (w25 c); the first line right of her face over the shelves, the second left of it over the lamp
    // «только про восстановление»: the call she declined in the car (wave 5 D: «полгода не разговаривают» vs mom calling)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::yara_helmet, .focus = { 0.5f, 0.5f } });   // taller: the caption column under her line has room left of the helmet (w34 c p101)
    co_await yara(Say { .text = "родители со мной полгода только про восстановление. говорят, я себе жизнь сломала.", .at = Point { 0.83f, 0.3f }, .width = 0.32f, .tailAt = Point { 0.625f, 0.35f } });
    // what she wants herself, and the tab from the paint shop: without it ch7 «я всё-таки открываюсь» answered a doubt
    // nobody had heard (author 2026-11-20)
    KN_RECALLS(L, Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA, "«объявление неделю в кармане ношу»: the flyer at the paint shop he saw with her (ch7)");
    co_await yara(Say { .text = "а я хочу своё. бокс у Валеры есть. объявление неделю в кармане ношу.", .at = Point { 0.2f, 0.3f }, .width = 0.36f, .tailAt = Point { 0.4625f, 0.3375f } });
    // what the art shows: her palm on the helmet, not squeezing it (w13 c RU); low left, where the eye leaves the frame
    // her palm on the helmet is drawn; the choice is the wait (was «Яра не убирает ладонь со шлема…», full-w1)
    // co_await narrate("Яра не убирает ладонь со шлема. Ждёт ответа. Или нет.", Point { 0.2175f, 0.65f }, 0.375f);   // a column in the bottom-left corner, off the helmet and the jar: wide it lay on both (w34 c p101)   // wide and low, under the helmet: narrow at 0.8 it covered the helmet (w29 c p98)

    // the edge day reads this choice: only after «Ты правильно сделала» Yara asks him out (events/Edge.h routeOf, Edge.cpp)
    auto yaraChoice = co_await choose<world::second_week::Yara>(L, {
        { .text = "(Яре) «Ты правильно сделала»", .pick = world::second_week::YaraRight {} },
        { .text = "(Яре) «Ну может вернёшься»", .pick = world::second_week::YaraReturn {} },
        { .text = "Перевести тему", .pick = world::second_week::YaraTopic {} },
    });

    const bool eyes = std::holds_alternative<world::second_week::YaraRight>(yaraChoice);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = eyes ? img::second_week::yara_eyes : img::care::workshop_yara,
            .focus = { eyes ? 0.5f : 0.66f, 0.42f }, .zoom = eyes ? 1.f : 1.4f });   // both of them in, Yara sits at 0.76
    co_await match(yaraChoice,
                   [&](world::second_week::YaraRight) { return supported(L); },
                   [](world::second_week::YaraReturn) { return goBack(); },
                   [](world::second_week::YaraTopic) { return topic(); });
    co_await parentsCall();
    co_await irinaBreaks(true);
    co_return yaraChoice;
}

}   // namespace story

KN_SANDBOX(ch5_workshop) {
    story::Ledger L;
    L.notes.add(story::Note::YARA_HELMET);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // the table, law school and the parents' call: without it the sandbox showed only the corner
    co_await story::ch5Workshop(L, story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushGo { .yara = story::world::workshop::YaraHelmet {} } });
}

// he never talked to Yara: the corner, her parents' call seen from Irina's side, Irina's break
KN_SANDBOX(ch5_workshop_alone) {
    story::Ledger L;
    co_await story::ch5Workshop(L, story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushGo { .yara = story::world::workshop::YaraHelmet {} } });
}
