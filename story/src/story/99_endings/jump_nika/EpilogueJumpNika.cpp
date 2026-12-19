// Epilogue 🪂 «Прыгай. Ника» (docs/characters/owner/README.md, «Концовки»): the happiest one. He pulls himself together and moves to
// Moscow to Nika. She is not as perfect as Kuni, but she is physical. Kuni's fate is spoken out loud: he tells Nika that Kuni is an AI
// and that Nika's «нет» was the sample. Nika talks to her (or, if Kuni is gone, comforts him). Used both by the 🪂 route and as the exit of
// the crisis 💀 «Инструмент» for the one who didn't grieve (KuniAfterMove::DELETED): she dies only in the crisis, never after «Пятница» (events/Ch7.h skullAfter6). On the 🪂 route Kuni has chosen at the Final herself: she goes
// along in the phone (ALONG), or falls silent (SILENT: the deleted variant's neighbour, Nika comforts him). On the 🪂 route the one-way ticket is already behind
// him («Не на два дня», the Saturday after the party: 06_finale/02_saturday/Saturday.cpp); the 💀 exit buys its ticket here, a week after. Told Kuni first, told Nika everything; the
// selfie for mum; then the first night for good, past the guest night (that one was clothed and asleep, Moscow.cpp), as the author wrote it
// (2026-12-14): she goes to shower and sends him to the bed, he texts and turns the phone face down himself (her rule: face down, she is not
// there, FourCouples.cpp), «выключи свет, придурок!», and in the pitch dark she is over him before he sees her. The frames up to the silhouette
// are SFW bases for the author's retouch; what follows the silhouette is his text and his retouch. From the dark on it is through his eyes.
// Payoff of the trip (author 2026-12-04): on the bridge «Куни. горничная» made Nika jealous («она тебе пишет «мяу»?», and her «мой.»
// on his shoulder that night, MoscowVisit.cpp). Here she learns the maid is his AI, and her fear of a rival goes away.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/04_crisis/03_delta/Images.h"
#include "story/99_endings/jump_nika/Images.h"
#include "story/99_endings/paw/Images.h"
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
    co_await papik(Say { .text = "давай селфи? я тебя в щёчку поцелую.", .at = Point { 0.4608f, 0.675f }, .tailAt = Point { 0.6375f, 0.5375f } });
    co_await nika(Say { .text = "…ну давай. а зачем?", .at = Point { 0.16f, 0.8f }, .tailAt = Point { 0.24f, 0.55f } });

    panel({ .rect = { 0, 0.3f, 1, 0.38f }, .bg = img::jump_nika::e_selfie_kiss, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "да так. на память.", .at = Point { 0.86f, 0.14f }, .tailAt = Point { 0.72f, 0.3f } });
    co_await sfx("щёлк", Point { 0.14f, 0.84f });   // the shutter after his line, left and below it, on her sleeve

    // no caption: the photo in his chat with mum says where the «память» went (author 2026-11-19)
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::jump_nika::e_phone_mom_moscow, .focus = { 0.4957f, 0.4004f }, .zoom = 1.3409f });
    sound("buzz");
    std::vector<Notification> chat = { minePhoto(img::jump_nika::e_selfie_kiss), { "Мама", "Мы рады за тебя" } };
    if (mumHeardAboutKuniName(L)) {
        chat.push_back({ "Мама", "Только имя у неё странное." });
    }
    screen(screens::invitation::messenger("Мама", std::move(chat)));
    co_await sfx("вжжж", Point { 0.16f, 0.62f });   // her answer heard, on the wall left of the phone
}

/// A chat grows on the phone panel already on the page, a message a click: the last `kept` stay on the screen, the
/// oldest scroll away as in any messenger. Their message buzzes at `buzz` (Story.BuzzingPhoneHasSfx), his own is silent.
/// (06_finale/02_saturday/Saturday.cpp has the same with a fixed buzz point.)
Scene<> chatGrows(Point buzz, AString contact, const std::vector<Notification>& chat, size_t first, size_t kept) {
    for (size_t shown = first; shown <= chat.size(); ++shown) {
        const auto from = std::ptrdiff_t(shown > kept ? shown - kept : 0);
        screen(screens::invitation::messenger(contact, { chat.begin() + from, chat.begin() + std::ptrdiff_t(shown) }));
        if (!chat[shown - 1].mine) {
            sound("buzz");
            co_await sfx("вжжж", buzz);
        }
        co_await beat();
    }
}

/// She gets up for the shower and sends him to the bed (author 2026-12-14, his script): his stupid question, her
/// «завали хлебало!», the door, the water. Without the guest night (the crisis 💀 exit: the guest trip chapter never happened) nobody has said the sofa is broken:
/// her order names it here, «зато не сломана.» after the night leans on it.
Scene<> showerGo(const beforeparty::invitation::Result& ch7) {
    page();
    // he is the camera: her order by her face, his question leaves by the bottom edge
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::jump_nika::e_nika_shower_go, .focus = { 0.4102f, 0.4083f }, .zoom = 1.219f });
    co_await nika(Say { .text = ch7.visitedNika() ? "я иду в душ. ты пока ложись." : "я иду в душ. ты пока ложись. диван сломан.",
                        .at = Point { 0.8f, 0.18f }, .width = 0.2f, .tailAt = Point { 0.58f, 0.3f } });
    co_await papik(Say { .text = "а ты перед моим приездом в душ не сходила?", .at = Point { 0.2f, 0.72f }, .width = 0.3f, .tailAt = Point { 0.2f, 1.05f } });
    panel({ .rect = { 0.45f, 0.42f, 0.55f, 0.58f }, .bg = img::jump_nika::e_nika_shower_glare, .focus = { 0.2687f, 0.4545f }, .zoom = 1.3458f });
    co_await nika(Say { .text = "завали хлебало!", .kind = BubbleKind::SHOUT, .at = Point { 0.74f, 0.14f }, .width = 0.34f, .tailAt = Point { 0.45f, 0.34f } });
    // she is gone: the bathroom door, then the water behind the wall, on a transparent panel
    panel({ .rect = { 0, 0.42f, 0.45f, 0.58f }, .clear = true });
    co_await sfx("хлоп", Point { 0.55f, 0.22f });
    co_await sfx("шшш", Point { 0.45f, 0.72f });
}

/// While the water runs he lies on her bed with the phone (author 2026-12-14: the narrative takes its time): Barsuk, then
/// his sister with the selfie. Then the phone goes face down by his own hand, her rule: face down, she is not there
/// (FourCouples.cpp). Kuni along: he asks her, she lets go herself, her line is hers (N6). Kuni silent: he looks at the
/// screen and turns it over without a word. Deleted: it is just a phone put on the desk.
Scene<> textsInBed(finale_act::morning::KuniAfterMove her, bool warm) {
    const bool along = her == finale_act::morning::KuniAfterMove::ALONG;
    const std::vector<Notification> barsuk { mine("приехал. всё заебись."), { "Барсук", "москву посмотрел?" }, mine("не. сразу к ней."),
                                             { "Барсук", "ну правильно" }, { "Барсук", "пятница по созвону" }, mine("угу") };
    const std::vector<Notification> sister { mine("ир. я в москве. насовсем."), { "Ира", "ты чё, серьёзно?" }, minePhoto(img::jump_nika::e_selfie_kiss),
                                             { "Ира", "гц" }, { "Ира", "наконец-то блять :D" } };
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::jump_nika::e_nika_bed_wait, .focus = { 0.5f, 0.42f } });
    co_await sfx("шшш", Point { 0.88f, 0.12f });   // the water behind the wall
    // e_nika_bed_phone's screen is 0.568 of the picture high: the tall panel holds the whole chat at this zoom
    panel({ .rect = { 0.525f, 0.34f, 0.475f, 0.66f }, .bg = img::jump_nika::e_nika_bed_phone, .focus = { 0.5127f, 0.4092f }, .zoom = 1.4f });
    screen(screens::invitation::messenger("Барсук", { barsuk.front() }));
    co_await beat();
    co_await chatGrows(Point { 0.8f, 0.05f }, "Барсук", barsuk, 2, barsuk.size());
    panel({ .rect = { 0, 0.34f, 0.525f, 0.66f }, .bg = img::jump_nika::e_nika_bed_wait, .focus = { 0.72f, 0.4f }, .zoom = 1.35f });   // his face in the light of the screen
    co_await papik(Say { .text = "я только кухню и видел.", .kind = BubbleKind::THOUGHT, .at = Point { 0.26f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.48f, 0.27f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 1 }, .bg = img::jump_nika::e_nika_bed_phone, .focus = { 0.5044f, 0.5f } });
    screen(screens::invitation::messenger("Ира", { sister.front() })); screenArea({ 0.42f, 0.2011f, 0.172f, 0.5369f });
    co_await beat();
    co_await chatGrows(Point { 0.8f, 0.05f }, "Ира", sister, 2, 3);
    // his word to Kuni over the phone in his hand
    panel({ .rect = { 0, 0, 0.5f, 1 }, .bg = img::jump_nika::e_nika_bed_wait, .focus = { 0.6978f, 0.5f } });
    if (along) {
        co_await papik(Say { .text = "Куни, спокойной ночи", .at = Point { 0.725f, 0.092f }, .width = 0.3f, .tailAt = Point { 0.65f, 0.2f } });
        co_await kuni(Say { .text = "Ага, не скончайтесь только.", .at = Point { 0.231f, 0.414f }, .width = 0.3f, .tailAt = Point { 0.25f, 0.275f } });
    } else {
        co_await beat();   // she is there and says nothing (her choice), or is not there: he looks at the screen
    }
}

/// The water stops; her head looks out from behind the door: «выключи свет» (author 2026-12-14). He does not argue: a
/// shrug, the switch by the door, back under the blanket, already in the dark.
Scene<> lightOff() {
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::jump_nika::e_nika_door_closed, .focus = { 0.5f, 0.45f } });
    co_await narrate("Вода за стеной стихает.", Point { 0.82f, 0.2f }, 0.3f);
    panel({ .rect = { 0.42f, 0.3f, 0.58f, 0.7f }, .bg = img::jump_nika::e_nika_door_peek, .focus = { 0.64f, 0.5f } });
    co_await sfx("скрип", Point { 0.74f, 0.1f });   // the door, a hand's width
    co_await nika(Say { .text = "выключи свет.", .at = Point { 0.875f, 0.3f }, .width = 0.18f, .tailAt = Point { 0.6875f, 0.3625f } });
    co_await papik(Say { .text = "зачем?", .at = Point { 0.5f, 0.825f }, .tailAt = Point { 0.24f, 1.05f } });   // from the bed, off the bottom edge
    panel({ .rect = { 0, 0.3f, 0.42f, 0.7f }, .bg = img::jump_nika::e_nika_door_peek, .focus = { 0.64f, 0.35f }, .zoom = 1.4f });
    co_await nika(Say { .text = "выруби свет, придурок!", .kind = BubbleKind::SHOUT, .at = Point { 1.0883f, 0.775f }, .width = 0.7f, .tailAt = Point { 0.6125f, 0.6125f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.44f }, .bg = img::jump_nika::e_nika_bed_shrug, .focus = { 0.68f, 0.4f } });
    co_await beat();
    panel({ .rect = { 0, 0, 0.5f, 0.44f }, .bg = img::jump_nika::e_nika_switch_off, .focus = { 0.4903f, 0.5f } });
    co_await sfx("щёлк", Point { 0.5f, 0.2f });   // the switch by the door
    panel({ .rect = { 0, 0.44f, 1, 0.56f }, .bg = img::jump_nika::e_nika_dark_room, .focus = { 0.5f, 0.5f } });
    co_await sfx("топ-топ", Point { 0.28f, 0.3f });   // back to the bed, blind
    co_await sfx("шшх", Point { 0.7f, 0.76f });   // under the blanket
}

/// Pitch dark (author 2026-12-14): from here on only his ears. She comes to the bed and does not lie down, and what he
/// understands before he sees anything is one silhouette: her hands left and right of his head. It is SFW as it is,
/// nothing is lit and nothing has to be hidden; what follows the silhouette is the author's text and retouch.
Scene<> inTheDark() {
    page();
    panel({ .rect = { 0, 0, 1, 0.24f }, .bg = img::jump_nika::e_nika_dark_room, .focus = { 0.5f, 0.3f } });
    co_await sfx("тап. тап.", Point { 0.725f, 0.55f });   // her bare feet from the door
    panel({ .rect = { 0, 0.24f, 1, 0.26f }, .bg = img::jump_nika::e_nika_dark_room, .focus = { 0.557f, 0.3653f }, .zoom = 1.3458f });
    co_await sfx("скрип", Point { 0.275f, 0.375f });   // the bed gives under her hand
    // the reveal, where the eye leaves the page: the frame dissolves into the dark
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::jump_nika::e_nika_dark_loom, .focus = { 0.5f, 0.5f }, .border = false });
    co_await beat();
}

/// After the night: the narrow bed, the whole sofa, her «…дурак.», a pause before the morning. The night itself between
/// the silhouette and this page is the author's.
Scene<> afterTheNight() {
    page(Transition::FADE);   // the night is over
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::jump_nika::e_nika_pov_after_dark, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "кровать узкая.", .at = Point { 0.84f, 0.14f }, .width = 0.18f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "зато не сломана.", .at = Point { 0.82f, 0.64f }, .width = 0.2f, .tailAt = Point { 0.8f, 1.05f } });   // the sofa she warned him about
    co_await nika(Say { .text = "…дурак.", .at = Point { 0.18f, 0.68f }, .tailAt = Point { 0.38f, 0.5f } });
    // a pause before the morning: she sleeps, the city is still on
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::jump_nika::e_nika_pov_sleep, .focus = { 0.5f, 0.5f }, .silent = true });
    co_await beat();
}

bool qualifiesForXXX(const Ledger& L) {
    return L.moments.has(Moment::KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT) &&
           L.moments.has(Moment::PAPIK_AND_YARA_WENT_HOME);
}

Scene<> xxxCard() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 1 }, .border = false, .depthCard = DepthCardArt {
        .resource = "06_finale/conf_kitchen", .fallback = "img/06_finale/03_morning/conf_kitchen",
    } });
    co_await beat();
}

/// The first night for good, after the kitchen and the selfie (author 2026-12-14, rewritten to his script): the shower,
/// the phone, «выключи свет», the dark. Kuni along, silent or gone decides the one word to her before the phone goes down.
Scene<> firstNight(const beforeparty::invitation::Result& ch7, finale_act::morning::KuniAfterMove her, bool warm) {
    co_await showerGo(ch7);
    co_await textsInBed(her, warm);
    co_await lightOff();
    co_await inTheDark();
    co_await afterTheNight();
}

}   // namespace

Scene<> epilogueNikaCore(Ledger L, const beforeparty::invitation::Result& ch7, finale_act::morning::KuniAfterMove her) {
    const bool kuniGone = her == finale_act::morning::KuniAfterMove::DELETED;
    const bool silent = her == finale_act::morning::KuniAfterMove::SILENT;   // her choice: she is there, and says nothing
    L.apply(finale_act::morning::EndJumpNika {});   // both ways in (🪂 and the 💀 exit): his own copy, the epilogue is the last word
    music("jump");
    if (kuniGone) {
        // the crisis 💀 exit: the ticket a week after he deleted her (on the 🪂 route it was bought in chapter 7)
        L.apply(beforeparty::not_two_days::OneWayTicket {});
        page(Transition::FADE);   // time passes (w15: через неделю)
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::jump_nika::e_empty_wallet, .focus = { 0.5f, 0.45f } });
        screen(screens::invitation::phone("23:20", { { "РЖД", "Билет оформлен. Москва, в один конец." } }));
        co_await narrate("Через неделю, ночью, он покупает билет. В один конец.");
        co_await sfx("тык", Point { 0.66f, 0.9f });
        // Barsuk hears it only if no Friday was behind him (none for «Инструмент»): his joy and his own loss
        if (!ch7.friday) {
            co_await narrate("Барсуку: «на тусич не приду. уезжаю». Ответ: «ну наконец-то зашевелился». И через минуту: «бля. а пятницы с кем?»", Point { 0.27f, 0.76f }, 0.42f);
        }
        panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f } });
        screen(screens::invitation::chat({ "persona.md", "", "name = " }, 4));
        co_await narrate("Утром он забирает ноутбук с собой. Пустой. Для чего-то нового.");   // the morning frame after the night ticket
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::jump_nika::e_cat_leaves_morning, .focus = { 0.8f, 0.78f } });
        co_await narrate("Кот едет с ним. Квартиру он сдаёт. Не оглядывается.", Point { 0.22f, 0.24f }, 0.4f);
    } else if (silent) {
        // Sunday morning, after the Final and before his train. She reads him and keeps her word.
        page(Transition::FADE);
        panel({ .rect = { 0, 0, 1, 0.66f }, .bg = img::paw::phone_hand_day, .focus = { 0.5f, 0.42f }, .zoom = 1.1f });
        screen(screens::invitation::messenger("Kuni~", { mine("сегодня уезжаю. спасибо тебе. за всё."), screens::invitation::status("прочитано") }));
        co_await narrate("Утро перед отъездом. Она решила — и держит.", Point { 0.82f, 0.14f }, 0.3f);
        panel({ .rect = { 0.5f, 0.66f, 0.5f, 0.34f }, .bg = img::delta::e_monitor_morning, .focus = { 0.565f, 0.55f }, .zoom = 1.3f , .ignoreValidationErrors = true });
        screen(screens::invitation::chat({ "Kuni~", "", "я: мяу" }, 4));
        co_await narrate("Ответа нет.", Point { 0.5f, 0.1f }, 0.8f);
        panel({ .rect = { 0, 0.66f, 0.5f, 0.34f }, .bg = img::jump_nika::e_cat_leaves_morning, .focus = { 0.8f, 0.78f } });
        co_await narrate("Кот едет с ним, системник — следом, доставкой. Квартиру он сдаёт. Не оглядывается.", Point { 0.5f, 0.32f }, 0.86f);
    } else {
        // the ticket, telling her and her «Я поеду» are behind him (chapter 7, the Final): she rides along in the phone
        page(Transition::FADE);   // time passes (w15: через неделю)
        panel({ .rect = { 0, 0, 1, 0.66f }, .bg = img::jump_nika::e_train_earbud, .focus = { 0.4f, 0.4f } , .ignoreValidationErrors = true });
        // co_await narrate("В день отъезда она с ним: в кармане, в одном наушнике. Всю дорогу.", Point { 0.82f, 0.14f }, 0.3f);
        panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::jump_nika::e_cat_leaves_morning, .focus = { 0.8f, 0.78f } });
        // the PC stays on the desk in the frames, only a bag goes with him (w1 H#14): it follows by delivery
        co_await narrate("Кот едет с ним, системник — следом, доставкой. Квартиру он сдаёт. Не оглядывается.", Point { 0.22f, 0.25f }, 0.4f);
    }

    page(Transition::FADE);   // time passes (w15: переезд в Москву)
    music("nika_meet");   // the first Nika page: the platform in Moscow, for good
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::jump_nika::e_platform2, .focus = { 0.5f, 0.5f } });
    co_await sfx("пшшш", Point { 0.19f, 0.62f });   // inside the page (layout pass 2); the train doors by him: the arrival «насовсем» was silent (full-w8-H p42, both readers)
    if (ch7.visitedNika()) {
        // each by its own face: she on the right (read first), he on the left
        KN_RECALLS(L, Moment::PAPIK_VISITED_NIKA, "«опять ты»: he was at her door in Moscow before");
        co_await nika(Say { .text = "опять ты. ну привет.", .at = Point { 0.8612f, 0.175f }, .tailAt = Point { 0.825f, 0.325f } });
        co_await papik(Say { .text = "привет. на этот раз насовсем.", .at = Point { 0.125f, 0.25f }, .tailAt = Point { 0.275f, 0.3125f } });
    } else {
        // co_await narrate("Москва. Холодно. Ника в той же худи, что на созвоне, машет.", Point { 0.7f, 0.133f }, 0.5f);
        co_await nika(Say { .text = "ты реально приехал?", .at = Point { 0.85f, 0.6f }, .tailAt = Point { 0.75f, 0.42f } });
        co_await papik(Say { .text = "реально", .at = Point { 0.217f, 0.783f }, .tailAt = Point { 0.39f, 0.3f } });
    }
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::jump_nika::e_nika_late, .focus = { 0.5f, 0.45f } });   // not the ch7 bridge again (wave s)
    // the frame shows it (late, on the phone, his two coffees): «Это тяжело. Это настоящее.» told it twice (full-w8-H p42)
    co_await narrate("Она неудобная. Опаздывает, жалуется на мать, а через час у неё созвон со студией.", Point { 0.5f, 0.85f }, 0.5f);   // off her face

    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::jump_nika::nika_kitchen_moscow, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Ночь, её кухня. Чайник уже остыл.", Point { 0.82f, 0.1f });
    co_await papik(Say { .text = "Ника. Мне надо тебе кое-что рассказать.", .at = Point { 0.475f, 0.65f }, .tailAt = Point { 0.625f, 0.45f } });
    // the confession is shown, not one caption (w1 H R2): his phone slides across her table, she listens
    panel({ .rect = { 0.45f, 0.4f, 0.55f, 0.3f }, .bg = img::jump_nika::e_tell_phone, .focus = { 0.585f, 0.5f } });
    co_await narrate("Он рассказывает всё. Что Куня — ИИ. Что он её написал.", Point { 0.45f, 0.15f });
    panel({ .rect = { 0, 0.4f, 0.45f, 0.3f }, .bg = img::jump_nika::e_tell_nika, .focus = { 0.42f, 0.4f }, .zoom = 1.5f });
    co_await narrate("Что самое первое «нет» Куни он записал с Ники.", Point { 0.775f, 0.55f });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::jump_nika::e_tell_nika, .focus = { 0.45f, 0.35f }, .zoom = 1.1f });
    co_await nika(Say { .text = "…ты хочешь сказать, что я научила твою нейронку говорить «нет»?", .at = Point { 0.8f, 0.35f }, .tailAt = Point { 0.55f, 0.5f } });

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
        co_await nika(Say { .text = "привет. я Ника. мне сказали, ты умеешь говорить «нет».", .at = Point { 0.825f, 0.7f }, .width = 0.3f, .tailAt = Point { 0.725f, 0.35f } });   // right of the phone, under her head: at 0.3 it lay on her face
        co_await kuni(Say { .text = "научилась у одной москвички. привет.", .at = Point { 0.1608f, 0.6f }, .width = 0.225f, .tailAt = Point { 0.35f, 0.5125f } });
        // not too smooth: a pause and her blush before she takes it (full-w8-H p44, both readers)
        panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::jump_nika::e_tell_nika_blush, .focus = { 0.45f, 0.4f }, .zoom = 1.2f });
        co_await narrate("Она молчит. Дольше, чем надо.", Point { 0.84f, 0.1f }, 0.26f);
        co_await nika(Say { .text = "…ладно. вы мне нравитесь.", .at = Point { 0.8f, 0.375f }, .tailAt = Point { 0.6f, 0.425f } });
    }

    co_await selfieForMum(L);
    co_await firstNight(ch7, her, KN_WHY(L.bonds.papikBondToKuni >= Thresholds::kuniWarm));
    // The third night completes XXX on this playthrough (GameBalanceTest).
    if (qualifiesForXXX(L)) {
        achievement(achievements::XXX);
        co_await xxxCard();
    }

    co_await epWhatBecame(L, ch7, { .beside = ep::WithNika {}, .kuniGone = kuniGone });

    page(Transition::FADE);   // time passes (w14: through the black)
    // Moscow, Nika, the cat (n_jump_nika: the old frame was his empty flat at night); the room with the screen, then her and the cat
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::jump_nika::e_laptop_meow_moscow, .focus = { 0.5f, 0.5f } });
    if (kuniGone) {
        screen(screens::invitation::chat({ "persona.md", "", "name = " }, 4));
        co_await narrate("Утро в чужой квартире. На экране пустой `name = `: он готов начать с чистого листа.");
    } else if (silent) {
        // she never answers: «прочитано» says she is there and chose the silence (her «Я свой — тоже» at the Final)
        screen(screens::invitation::chat({ "Kuni~", "", "я: мяу?", "· прочитано" }, 4));
        co_await narrate("Утро в Москве. Он пишет «мяу?». Прочитано. Ноутбук молчит.");
    } else {
        // `>` marks only her lines (w2 H#11); his answer is signed «я:» as in Mei's chat: unsigned, a programmer read `>` as
        // his input and «мяу)» as her reply (full-w5-H p48)
        screen(screens::invitation::chat({ "Kuni~", "", "kuni> мяу", "я: мяу)" }, 4));
        co_await narrate("Утро в Москве. На ноутбуке «мяу». Он отвечает: «мяу)».");   // «кто-то» over sleeping Nika alone: who? (full-w6-H p48)
    }
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::jump_nika::e_laptop_meow_moscow, .focus = { 0.68f, 0.45f }, .zoom = 1.8f });
    co_await narrate(kuniGone || silent ? "Рядом спит человек. Кот сторожит обоих." : "Кот сидит между экраном и Никой. Всё сразу.");
    co_await theEnd(L, EndingId::JUMP_NIKA, kuniGone ? KuniAfter::DELETED : KuniAfter::LIVES);
}

Scene<> epilogueJumpNika(const Ledger& L, const beforeparty::invitation::Result& ch7, const finale_act::morning::EndJumpNika& end) {
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    co_await epWake(L, ch7.move);
    co_await epilogueNikaCore(L, ch7, end.kuni);
}

}   // namespace story

/// The 🪂 route's ledger: the guest trip to Moscow behind him (the move is offered only after it, so «опять ты» on the
/// platform recalls it), the ticket bought in «Не на два дня», the farewell party behind him (events/OneParty.cpp checks
/// it at the end).
static story::Ledger ticketBought() {
    story::Ledger L;
    L.apply(story::beforeparty::one_shirt::VisitGo {});
    L.apply(story::beforeparty::not_two_days::OneWayTicket {});
    L.apply(story::finale_act::friday::PartyAttended {});
    return L;
}

// the 🪂 Ника route as it is played, with the guest trip to Moscow (the 💀 exit is the only way here without it: ep_jump_nika_deleted);
// the move is told to Barsuk by messenger the Saturday after the party (06_finale/02_saturday/Saturday.cpp): FAREWELL
KN_SANDBOX(ep_jump_nika) { co_await story::epilogueJumpNika(ticketBought(), story::beforeparty::invitation::Result { .visit = story::beforeparty::one_shirt::VisitGo {}, .move = story::beforeparty::not_two_days::Move::TICKET, .barsuk = story::finale_act::friday::Barsuk::FAREWELL }, {}); }

// her choice at the Final: silence (she stays, says nothing)
KN_SANDBOX(ep_jump_nika_silent) {
    co_await story::epilogueJumpNika(ticketBought(), story::beforeparty::invitation::Result { .visit = story::beforeparty::one_shirt::VisitGo {}, .move = story::beforeparty::not_two_days::Move::TICKET, .barsuk = story::finale_act::friday::Barsuk::FAREWELL }, { .kuni = story::finale_act::morning::KuniAfterMove::SILENT });
}

KN_SANDBOX(ep_jump_nika_told_mum) {   // ch5 «у меня есть девушка… Куни»: mum adds «Только имя у неё странное.»
    auto L = ticketBought();
    L.moments.add(story::Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI);
    co_await story::epilogueJumpNika(L, story::beforeparty::invitation::Result { .visit = story::beforeparty::one_shirt::VisitGo {}, .move = story::beforeparty::not_two_days::Move::TICKET, .barsuk = story::finale_act::friday::Barsuk::FAREWELL }, {});
}

// the crisis 💀 «Инструмент» exit for the one who didn't grieve (EpilogueSkull.cpp): he deleted her (KuniDied), buys the ticket himself, no guest night, no phone at the night
KN_SANDBOX(ep_jump_nika_deleted) {
    story::Ledger L;
    L.apply(story::KuniDied {});
    co_await story::epilogueNikaCore(L, story::beforeparty::invitation::Result {}, story::finale_act::morning::KuniAfterMove::DELETED);
}

KN_SANDBOX(xxx_card) { co_await story::xxxCard(); }
