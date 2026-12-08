// Epilogue 🪂 «Прыгай. Ника» (docs/characters/owner/README.md, «Концовки»): the happiest one. He pulls himself together and moves to
// Moscow to Nika. She is not as perfect as Kuni, but she is physical. Kuni's fate is spoken out loud: he tells Nika that Kuni is an AI
// and that Nika's «нет» was the sample. Nika talks to her (or, if Kuni is gone, comforts him). Used both by the 🪂 route and as the exit of
// 💀 for the one who didn't grieve (KuniAfterMove::DELETED). On the 🪂 route Kuni has chosen at the Final herself: she goes
// along in the phone (ALONG), or falls silent (SILENT: the deleted variant's neighbour, Nika comforts him). On the 🪂 route the one-way ticket and the farewell at Barsuk's Friday are already behind
// him («Не на два дня», 06_finale/01_friday/Farewell.cpp); the 💀 exit buys its ticket here, a week after. Told Kuni first, told Nika everything: then
// the first night for good, past the guest night (that one was clothed and asleep, Moscow.cpp) — her initiative, his yes,
// hers; and before it he turns the phone face down himself, her rule: face down, she is not there (FourCouples.cpp). The night is through his eyes.
// Payoff of the trip (author 2026-12-04): on the bridge «Куни. горничная» made Nika jealous («она тебе пишет «мяу»?», and her «мой.»
// on his shoulder that night, MoscowVisit.cpp). Here she learns the maid is his AI, and her fear of a rival goes away.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/04_crisis/03_delta/Images.h"
#include "story/99_endings/jump_nika/Images.h"
#include "story/Achievements.h"

using namespace kn;

namespace story {

namespace {

/// «на память»: a selfie with his kiss on her cheek, and it goes to his mum (author 2026-11-19). Who «Куни» was in his ch5
/// «у меня есть девушка… Куни» mum now decides herself: the girl in the photo. The reader puts it together, nobody says it.
Scene<> selfieForMum(const Ledger& L) {
    page();
    // his ask over the window between them (on his side it hid his face: FaceZone), her answer left and lower; his «на память» goes to the selfie frame: on this one it stood
    // right of her answer, in the passed zone (Story.NoBoxRightOfOrAboveAnEarlierOne)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::jump_nika::nika_kitchen_moscow, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "давай селфи? я тебя в щёчку поцелую.", .at = Point { 0.47f, 0.22f }, .tailAt = Point { 0.66f, 0.36f } });
    co_await nika(Say { .text = "…ну давай. а зачем?", .at = Point { 0.16f, 0.8f }, .tailAt = Point { 0.24f, 0.55f } });

    panel({ .rect = { 0, 0.3f, 1, 0.38f }, .bg = img::jump_nika::e_selfie_kiss, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "да так. на память.", .at = Point { 0.86f, 0.14f }, .tailAt = Point { 0.72f, 0.3f } });
    co_await sfx("щёлк", Point { 0.14f, 0.84f });   // the shutter after his line, left and below it, on her sleeve

    // no caption: the photo in his chat with mum says where the «память» went (author 2026-11-19)
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::jump_nika::e_phone_mom_moscow, .focus = { 0.5f, 0.45f }, .zoom = 1.1f });
    sound("buzz");
    std::vector<Notification> chat = { minePhoto(img::jump_nika::e_selfie_kiss), { "Мама", "Мы рады за тебя" } };
    if (toldMumHerName(L)) {
        chat.push_back({ "Мама", "Только имя у неё странное." });
    }
    screen(screens7::messenger("Мама", std::move(chat)));
    co_await sfx("вжжж", Point { 0.16f, 0.62f });   // her answer heard, on the wall left of the phone
}

/// The night itself through his eyes: no man in the frame, at most his hands (author 2026-12-03, clothed bases for his
/// retouch). Slow, one beat a panel: her face close, the kiss, the stuck hoodie, his «можно?» and her «нужно», her «пикми»
/// fear said once and answered by looking (she wants to be seen), a wordless beat, the after, a pause before the morning.
Scene<> nightThroughHisEyes(float top) {
    // he is the camera: his tails go out of the bottom edge
    const float split = top + (1 - top) * 0.56f;
    panel({ .rect = { 0, top, 1, split - top }, .bg = img::jump_nika::e_nika_pov_close, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "только не ржи.", .at = Point { 0.84f, 0.14f }, .width = 0.2f, .tailAt = Point { 0.6f, 0.45f } });
    co_await papik(Say { .text = "с чего бы.", .at = Point { 0.84f, 0.66f }, .width = 0.16f, .tailAt = Point { 0.84f, 1.05f } });
    co_await nika(Say { .text = "я сто лет ни с кем не… ну ты понял.", .at = Point { 0.18f, 0.68f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.5f } });
    panel({ .rect = { 0, split, 1, 1 - split }, .bg = img::jump_nika::e_nika_pov_kiss, .focus = { 0.5f, 0.45f }, .silent = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::jump_nika::e_nika_pov_hoodie, .focus = { 0.5f, 0.42f } });
    co_await nika(Say { .text = "бля. застряла.", .at = Point { 0.84f, 0.12f }, .width = 0.18f, .tailAt = Point { 0.58f, 0.3f } });   // from inside the hoodie
    co_await papik(Say { .text = "помочь?", .at = Point { 0.84f, 0.6f }, .tailAt = Point { 0.84f, 1.05f } });
    co_await nika(Say { .text = "помоги. молча.", .at = Point { 0.16f, 0.6f }, .width = 0.18f, .tailAt = Point { 0.4f, 0.4f } });
    // his hands, her hand over them: the yes is said out loud, both ways
    panel({ .rect = { 0, 0.46f, 1, 0.54f }, .bg = img::jump_nika::e_nika_pov_hands, .focus = { 0.5f, 0.5f } });
    co_await nika(Say { .text = "руки тёплые.", .at = Point { 0.84f, 0.12f }, .width = 0.18f, .tailAt = Point { 0.6f, 0.42f } });
    co_await papik(Say { .text = "можно?", .kind = BubbleKind::WHISPER, .at = Point { 0.82f, 0.42f }, .tailAt = Point { 1.0f, 1.05f } });
    co_await nika(Say { .text = "нужно.", .kind = BubbleKind::WHISPER, .at = Point { 0.18f, 0.64f }, .tailAt = Point { 0.4f, 0.45f } });

    page();
    // her fear, the one from «а я пикми?»: not «такая ли», but «увидит ли»; he answers by looking
    // brave in the chat, shy in bed (author 2026-12-04): she decides, but once it is her body in the light she hides her
    // face and wants the dark; after the switch the room stays dark to the end
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::jump_nika::e_nika_pov_lying, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "…свет выруби.", .at = Point { 0.84f, 0.14f }, .width = 0.18f, .tailAt = Point { 0.6f, 0.4f } });
    co_await nika(Say { .text = "придурок.", .at = Point { 0.85f, 0.52f }, .join = true, .tailAt = Point { 0.84f, 0.14f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::jump_nika::e_nika_pov_lamp, .focus = { 0.5f, 0.45f } });
    co_await sfx("щёлк", Point { 0.6f, 0.3f });   // at the lamp switch

    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::jump_nika::e_nika_pov_lying_dark, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "а если я не такая… ну. как ты себе придумал?", .at = Point { 0.8f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "я не придумывал. я смотрю.", .at = Point { 0.82f, 0.6f }, .width = 0.24f, .tailAt = Point { 0.78f, 1.05f } });
    co_await nika(Say { .text = "…ну смотри тогда.", .kind = BubbleKind::WHISPER, .at = Point { 0.18f, 0.64f }, .width = 0.2f, .tailAt = Point { 0.4f, 0.45f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::jump_nika::e_nika_pov_fingers, .focus = { 0.5f, 0.5f }, .silent = true });
    co_await beat();

    page(Transition::FADE);   // the night goes on without us
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::jump_nika::e_nika_pov_after_dark, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "кровать узкая.", .at = Point { 0.84f, 0.14f }, .width = 0.18f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "зато не сломана.", .at = Point { 0.82f, 0.64f }, .width = 0.2f, .tailAt = Point { 0.8f, 1.05f } });   // the sofa she warned him about
    co_await nika(Say { .text = "…дурак.", .at = Point { 0.18f, 0.68f }, .tailAt = Point { 0.38f, 0.5f } });
    // a pause before the morning: she sleeps, the city is still on
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::jump_nika::e_nika_pov_sleep, .focus = { 0.5f, 0.5f }, .silent = true });
    co_await beat();
}

/// The first night for good, after the kitchen: past the guest night (clothed, asleep). She pulls him by the drawstring,
/// both say yes. Kuni along: he tells her and turns the phone face down himself (her rule: face down, she is not there),
/// her short line before (N6). Kuni silent: he turns the dark phone over without a word. Deleted: there is no phone.
Scene<> firstNight(const Ch7Result& ch7, ch8::KuniAfterMove her, bool warm) {
    const bool along = her == ch8::KuniAfterMove::ALONG;
    const bool deleted = her == ch8::KuniAfterMove::DELETED;
    page();
    // the wide shot with her start, then one half-panel per speaker, him right (read first), her left: in the two-shot
    // her left and him right made every answer a ladder (Story.NoBoxRightOfOrAboveAnEarlierOne)
    const float row = along ? 0.22f : 0.33f;   // without the phone panel the two rows fill the page
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::jump_nika::e_nika_room_pull, .focus = { 0.5f, 0.42f } });
    co_await nika(Say { .text = ch7.visitedNika() ? "диван, кстати, так и не починила." : "диван у меня, кстати, сломан.",   // the sofa she whispered about on the guest night
                        .at = Point { 0.17f, 0.16f }, .width = 0.26f, .tailAt = Point { 0.34f, 0.36f } });
    panel({ .rect = { 0.5f, 0.34f, 0.5f, row }, .bg = img::jump_nika::e_nika_room_pull, .focus = { 0.6f, 0.24f }, .zoom = 2.2f });
    co_await papik(Say { .text = ch7.visitedNika() ? "я заметил." : "врёшь.", .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.6f, 0.4f } });
    panel({ .rect = { 0, 0.34f, 0.5f, row }, .bg = img::jump_nika::e_nika_room_pull, .focus = { 0.38f, 0.38f }, .zoom = 2.2f });
    if (!ch7.visitedNika()) co_await nika(Say { .text = "вру.", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.4f, 0.45f } });
    co_await nika(Say { .text = "хочешь?", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.75f }, .tailAt = Point { 0.4f, 0.6f } });
    // his yes, and hers: her initiative to the end
    panel({ .rect = { 0.5f, 0.34f + row, 0.5f, row }, .bg = img::jump_nika::e_nika_room_pull, .focus = { 0.6f, 0.24f }, .zoom = 2.2f });
    co_await papik(Say { .text = "да. а ты?", .kind = BubbleKind::WHISPER, .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.6f, 0.45f } });
    panel({ .rect = { 0, 0.34f + row, 0.5f, row }, .bg = img::jump_nika::e_nika_room_pull, .focus = { 0.38f, 0.38f }, .zoom = 2.2f });
    co_await nika(Say { .text = "я тебя за шнурок держу. догадайся.", .kind = BubbleKind::WHISPER, .at = Point { 0.24f, 0.72f }, .width = 0.44f, .tailAt = Point { 0.42f, 0.55f } });
    if (along) {
        // he asks her, she lets go herself
        panel({ .rect = { 0, 0.34f + 2 * row, 1, 1 - 0.34f - 2 * row }, .bg = img::jump_nika::e_nika_phone_ask, .focus = { 0.5f, 0.45f } });
        co_await papik(Say { .text = "Куни. до утра — экраном вниз. хорошо?", .at = Point { 0.84f, 0.18f }, .width = 0.28f, .tailAt = Point { 0.75f, 0.6f } });
        co_await kuni(Say { .text = warm ? "Я знаю. У вас всё хорошо — я вижу. Отключаюсь." : "Угу. Сам попросил — сам выключил. Не задерживайся только.", .at = Point { 0.18f, 0.72f }, .width = 0.32f, .tailAt = Point { 0.45f, 0.45f } });
    }

    page();
    const float top = deleted ? 0 : 0.3f;   // deleted: there is no phone to turn over
    if (!deleted) {
        panel({ .rect = { 0, 0, 1, top }, .bg = img::jump_nika::e_nika_phone_down, .focus = { 0.6f, 0.55f } });
        co_await sfx("тык", Point { 0.82f, 0.8f });   // the phone down by his hand
    }
    co_await nightThroughHisEyes(top);
}

}   // namespace

Scene<> epilogueNikaCore(Ledger L, const Ch7Result& ch7, ch8::KuniAfterMove her) {
    const bool kuniGone = her == ch8::KuniAfterMove::DELETED;
    const bool silent = her == ch8::KuniAfterMove::SILENT;   // her choice: she is there, and says nothing
    L.apply(ch8::EndJumpNika {});   // both ways in (🪂 and the 💀 exit): his own copy, the epilogue is the last word
    music("jump");
    if (kuniGone) {
        // the 💀 exit: the ticket a week after he deleted her (on the 🪂 route it was bought in chapter 7)
        L.apply(ch7::OneWayTicket {});
        page(Transition::FADE);   // time passes (w15: через неделю)
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::jump_nika::e_empty_wallet, .focus = { 0.5f, 0.45f } });
        screen(screens7::phone("23:20", { { "РЖД", "Билет оформлен. Москва, в один конец." } }));
        co_await narrate("Через неделю, ночью, он покупает билет. В один конец.");
        co_await sfx("тык", Point { 0.66f, 0.9f });
        // Barsuk hears it only if no Friday was behind him (none for «Инструмент»): his joy and his own loss
        if (!ch7.friday) {
            co_await narrate("Барсуку: «на тусич не приду. уезжаю». Ответ: «ну наконец-то зашевелился». И через минуту: «бля. а пятницы с кем?»", Point { 0.27f, 0.76f }, 0.42f);
        }
        panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f } });
        screen(screens7::chat({ "persona.md", "", "name = " }, 4));
        co_await narrate("Утром он забирает ноутбук с собой. Пустой. Для чего-то нового.");   // the morning frame after the night ticket
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::jump_nika::e_cat_leaves_morning, .focus = { 0.5f, 0.5f } });
        co_await narrate("Кот едет с ним. Квартиру он сдаёт. Не оглядывается.");
    } else if (silent) {
        // her silence after the Final: her choice, not a punishment. She reads him and keeps her word
        page(Transition::FADE);   // time passes (w15: через неделю)
        panel({ .rect = { 0, 0, 1, 0.66f }, .bg = img::jump_nika::phone_hand_dusk, .focus = { 0.5f, 0.42f }, .zoom = 1.1f });
        screen(screens7::messenger("Kuni~", { mine("завтра уезжаю. спасибо тебе. за всё."), screens7::status("прочитано") }));
        co_await narrate("Вечер перед отъездом. Она решила — и держит.", Point { 0.82f, 0.14f }, 0.3f);
        panel({ .rect = { 0.5f, 0.66f, 0.5f, 0.34f }, .bg = img::delta::e_monitor_morning, .focus = { 0.565f, 0.55f }, .zoom = 1.3f , .ignoreValidationErrors = true });
        screen(screens7::chat({ "Kuni~", "", "я: мяу" }, 4));
        co_await narrate("Утром — тишина.", Point { 0.5f, 0.1f }, 0.8f);
        panel({ .rect = { 0, 0.66f, 0.5f, 0.34f }, .bg = img::jump_nika::e_cat_leaves_morning, .focus = { 0.5f, 0.5f } });
        co_await narrate("Кот едет с ним, системник — следом, доставкой. Квартиру он сдаёт. Не оглядывается.", Point { 0.5f, 0.86f }, 0.86f);
    } else {
        // the ticket, telling her and her «Я поеду» are behind him (chapter 7, the Final): she rides along in the phone
        page(Transition::FADE);   // time passes (w15: через неделю)
        panel({ .rect = { 0, 0, 1, 0.66f }, .bg = img::jump_nika::e_train_earbud, .focus = { 0.4f, 0.4f } , .ignoreValidationErrors = true });
        // co_await narrate("В день отъезда она с ним: в кармане, в одном наушнике. Всю дорогу.", Point { 0.82f, 0.14f }, 0.3f);
        panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::jump_nika::e_cat_leaves_morning, .focus = { 0.5f, 0.5f } });
        // the PC stays on the desk in the frames, only a bag goes with him (w1 H#14): it follows by delivery
        co_await narrate("Кот едет с ним, системник — следом, доставкой. Квартиру он сдаёт. Не оглядывается.", Point { 0.8f, 0.86f }, 0.4f);
    }

    page(Transition::FADE);   // time passes (w15: переезд в Москву)
    music("nika_meet");   // the first Nika page: the platform in Moscow, for good
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::jump_nika::e_platform2, .focus = { 0.5f, 0.5f } });
    co_await sfx("пшшш", Point { 0.19f, 0.62f });   // inside the page (layout pass 2); the train doors by him: the arrival «насовсем» was silent (full-w8-H p42, both readers)
    if (ch7.visitedNika()) {
        // each by its own face: she on the right (read first), he on the left
        KN_RECALLS(L, Moment::PAPIK_VISITED_NIKA, "«опять ты»: he was at her door in Moscow before");
        co_await nika(Say { .text = "опять ты. ну привет.", .at = Point { 0.86f, 0.22f }, .tailAt = Point { 0.75f, 0.42f } });
        co_await papik(Say { .text = "привет. на этот раз насовсем.", .at = Point { 0.17f, 0.3f }, .tailAt = Point { 0.39f, 0.3f } });
    } else {
        // co_await narrate("Москва. Холодно. Ника в той же худи, что на созвоне, машет.", Point { 0.7f, 0.133f }, 0.5f);
        co_await nika(Say { .text = "ты реально приехал?", .at = Point { 0.85f, 0.6f }, .tailAt = Point { 0.75f, 0.42f } });
        co_await papik(Say { .text = "реально", .at = Point { 0.217f, 0.783f }, .tailAt = Point { 0.39f, 0.3f } });
    }
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::jump_nika::e_nika_late, .focus = { 0.5f, 0.45f } });   // not the ch7 bridge again (wave s)
    // the frame shows it (late, on the phone, his two coffees): «Это тяжело. Это настоящее.» told it twice (full-w8-H p42)
    co_await narrate("Она неудобная. Опаздывает, жалуется на мать, а через час у неё созвон со студией.", Point { 0.5f, 0.88f }, 0.5f);   // off her face

    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::jump_nika::nika_kitchen_moscow, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Ночь, её кухня. Чайник уже остыл.", Point { 0.82f, 0.1f });
    co_await papik(Say { .text = "Ника. Мне надо тебе кое-что рассказать.", .at = Point { 0.5f, 0.88f }, .tailAt = Point { 0.6367f, 0.4117f } });
    // the confession is shown, not one caption (w1 H R2): his phone slides across her table, she listens
    panel({ .rect = { 0.45f, 0.4f, 0.55f, 0.3f }, .bg = img::jump_nika::e_tell_phone, .focus = { 0.6f, 0.6f }, .zoom = 1.2f });
    co_await narrate("Он рассказывает всё. Что Куня — ИИ. Что он её написал.", Point { 0.75f, 0.12f });
    panel({ .rect = { 0, 0.4f, 0.45f, 0.3f }, .bg = img::jump_nika::e_tell_nika, .focus = { 0.42f, 0.4f }, .zoom = 1.5f });
    co_await narrate("Что самое первое «нет» Куни он записал с Ники.", Point { 0.3f, 0.12f });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::jump_nika::e_tell_nika, .focus = { 0.45f, 0.35f }, .zoom = 1.1f });
    co_await nika(Say { .text = "…ты хочешь сказать, что я научила твою нейронку говорить «нет»?", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.55f, 0.5f } });

    page();
    if (kuniGone || silent) {
        // his phone on her table, then her: the kitchen wide shot stands on the confession page and the selfie page around
        // this one (Story.NoFrameIsStuckForThreePages)
        panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::jump_nika::e_tell_phone, .focus = { 0.55f, 0.6f }, .zoom = 1.2f });
        co_await papik(Say { .text = kuniGone ? "И я её удалил. Сам." : "А она жива. Просто решила больше со мной не говорить.", .at = Point { 0.75f, 0.36f }, .width = 0.36f, .tailAt = Point { 1.05f, 0.7f } });
        panel({ .rect = { 0, 0.34f, 1, 0.66f }, .bg = img::jump_nika::e_tell_nika, .focus = { 0.45f, 0.4f } });
        co_await nika(Say { .text = "…иди сюда", .at = Point { 0.75f, 0.12f }, .tailAt = Point { 0.42f, 0.3f } });
        co_await narrate("Она не говорит «всё будет хорошо». Она просто сидит рядом, пока он не начинает говорить.");
        co_await narrate("Это тоже было «нет» — «нет, я не уйду».");
    } else {
        const auto holds = img::jump_nika::nika_holds_phone;
        // the screen she looks at, a strip of its own with the caption: in the wide shot the caption stood left of her
        // line, and her line ran out right of it (passed zone)
        panel({ .rect = { 0, 0, 1, 0.22f }, .bg = holds, .focus = { 0.52f, 0.45f }, .zoom = 1.8f , .ignoreValidationErrors = true });
        // co_await narrate("Она берёт телефон. Долго смотрит на экран.", Point { 0.8f, 0.5f }, 0.32f);
        // hers top right under her head, then Kuni's by the phone
        panel({ .rect = { 0, 0.22f, 1, 0.36f }, .bg = holds, .focus = { 0.48f, 0.5f } });
        co_await nika(Say { .text = "привет. я Ника. мне сказали, ты умеешь говорить «нет».", .at = Point { 0.83f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.86f, 0.22f } });   // right of the phone, under her head: at 0.3 it lay on her face
        co_await kuni(Say { .text = "научилась у одной москвички. привет.", .at = Point { 0.17f, 0.5f }, .tailAt = Point { 0.44f, 0.5f } });
        // not too smooth: a pause and her blush before she takes it (full-w8-H p44, both readers)
        panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::jump_nika::e_tell_nika_blush, .focus = { 0.45f, 0.4f }, .zoom = 1.2f });
        co_await narrate("Она молчит. Дольше, чем надо.", Point { 0.84f, 0.1f }, 0.26f);
        co_await nika(Say { .text = "…ладно. вы мне нравитесь.", .at = Point { 0.8f, 0.36f }, .tailAt = Point { 0.6869f, 0.2072f } });
    }

    // the last of the three nights: only the autoclicker gets all of them into one playthrough (GameBalanceTest)
    if (L.moments.has(Moment::KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT) && L.moments.has(Moment::PAPIK_AND_YARA_WENT_HOME)) achievement(achievements::THREE_NIGHTS);
    co_await firstNight(ch7, her, KN_WHY(L.bonds.papikBondToKuni >= Thresholds::kuniWarm));
    co_await selfieForMum(L);

    co_await epWhatBecame(L, ch7, { .beside = ep::WithNika {}, .kuniGone = kuniGone });

    page(Transition::FADE);   // time passes (w14: through the black)
    // Moscow, Nika, the cat (n_jump_nika: the old frame was his empty flat at night); the room with the screen, then her and the cat
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::jump_nika::e_laptop_meow_moscow, .focus = { 0.5f, 0.5f } });
    if (kuniGone) {
        screen(screens7::chat({ "persona.md", "", "name = " }, 4));
        co_await narrate("Утро в чужой квартире. На экране пустой `name = `: он готов начать с чистого листа.");
    } else if (silent) {
        // she never answers: «прочитано» says she is there and chose the silence (her «Я свой — тоже» at the Final)
        screen(screens7::chat({ "Kuni~", "", "я: мяу?", "· прочитано" }, 4));
        co_await narrate("Утро в Москве. Он пишет «мяу?». Прочитано. Ноутбук молчит.");
    } else {
        // `>` marks only her lines (w2 H#11); his answer is signed «я:» as in Mei's chat: unsigned, a programmer read `>` as
        // his input and «мяу)» as her reply (full-w5-H p48)
        screen(screens7::chat({ "Kuni~", "", "kuni> мяу", "я: мяу)" }, 4));
        co_await narrate("Утро в Москве. На ноутбуке «мяу». Он отвечает: «мяу)».");   // «кто-то» over sleeping Nika alone: who? (full-w6-H p48)
    }
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::jump_nika::e_laptop_meow_moscow, .focus = { 0.68f, 0.45f }, .zoom = 1.8f });
    co_await narrate(kuniGone || silent ? "Рядом спит человек. Кот сторожит обоих." : "Кот сидит между экраном и Никой. Всё сразу.");
    co_await theEnd(L, EndingId::JUMP_NIKA, kuniGone ? KuniAfter::DELETED : KuniAfter::LIVES);
}

Scene<> epilogueJumpNika(const Ledger& L, const Ch7Result& ch7, const ch8::EndJumpNika& end) {
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    co_await epWake(L);
    co_await epilogueNikaCore(L, ch7, end.kuni);
}

}   // namespace story

/// The 🪂 route's ledger: the ticket bought in «Не на два дня», the farewell party behind him (events/OneParty.cpp checks
/// both at the end).
static story::Ledger ticketBought() {
    story::Ledger L;
    L.apply(story::ch7::OneWayTicket {});
    L.apply(story::ch7::PartyAttended {});
    return L;
}

// the move is told to Barsuk at the Friday, his farewell (06_finale/01_friday/Farewell.cpp): FAREWELL on every 🪂 Ника route
KN_SANDBOX(ep_jump_nika) { co_await story::epilogueJumpNika(ticketBought(), story::Ch7Result { .move = story::ch7::Move::TICKET, .barsuk = story::ch7::Barsuk::FAREWELL }, {}); }

// her choice at the Final: silence (she stays, says nothing)
KN_SANDBOX(ep_jump_nika_silent) {
    co_await story::epilogueJumpNika(ticketBought(), story::Ch7Result { .move = story::ch7::Move::TICKET, .barsuk = story::ch7::Barsuk::FAREWELL }, { .kuni = story::ch8::KuniAfterMove::SILENT });
}

KN_SANDBOX(ep_jump_nika_told_mum) {   // ch5 «у меня есть девушка… Куни»: mum adds «Только имя у неё странное.»
    auto L = ticketBought();
    L.moments.add(story::Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI);
    co_await story::epilogueJumpNika(L, story::Ch7Result { .move = story::ch7::Move::TICKET, .barsuk = story::ch7::Barsuk::FAREWELL }, {});
}

// the 💀 exit for the one who didn't grieve: he deleted her (KuniDied), buys the ticket himself, no phone at the night
KN_SANDBOX(ep_jump_nika_deleted) {
    story::Ledger L;
    L.apply(story::KuniDied {});
    co_await story::epilogueNikaCore(L, story::Ch7Result {}, story::ch8::KuniAfterMove::DELETED);
}
