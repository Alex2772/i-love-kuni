// 7.7 «Ника: приезжай» ⭐⭐ (only at nika ≥ Thresholds::nikaVisit): a video call, tired Nika; «приезжай». While she is off
// for the kettle Barsuk (and Irina, if the workshop) talk him into it: «да развейся». «приеду» (said to her face; he tells
// Kuni, she writes him a packing list herself, a return ticket, his black shirt goes into the bag → MoscowVisit.cpp),
// «посмотрим» (she's just tired of waiting), or «приезжай ты». No bosses on a visit.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/05_one_shirt/Images.h"

using namespace kn;

namespace story {

namespace {

/// While she is off for the kettle: he texts Barsuk, and Barsuk (and Irina, if the workshop got them talking again) talk
/// him into the trip (TASK: «бля, да развейся» — «погуляй с девчонкой» — «почему бы и нет?» — «увидишь Москву»). Then her
/// «ну?» and his answer.
Scene<> talkedInto(const Ledger& L) {
    const auto sister = KN_WHY(L.moments.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    // phone_hand's screen is 0.53 of the picture high: each chat panel is tall enough for the whole screen at its zoom
    const float h = sister ? 0.16f : 0.22f;   // a row less for Irina
    page();
    panel({ .rect = { 0, 0, 1, h }, .bg = img::one_shirt::nika_call_flat, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await nika(Say { .text = "погоди. чайник.", .at = Point { 0.6f, 0.4f }, .tailAt = Point { 0.4f, 0.5f } });
    float y = h;
    const float chat = sister ? 0.36f : 0.46f;
    panel({ .rect = { 0.525f, y, 0.475f, chat }, .bg = img::invitation::phone_hand, .focus = { 0.5127f, 0.4092f }, .zoom = sister ? 1.4018f : 1.3f });
    screen(screens::invitation::messenger("Барсук", { mine("ника зовёт в москву. на пару дней"), { "Барсук", "бля, да развейся" }, { "Барсук", "погуляй с девчонкой. москву хоть увидишь" },
                                          mine("а если херня выйдет?"), { "Барсук", "ну и вернёшься. билет же туда-обратно" } }));
    sound("buzz");
    co_await sfx("вжж", Point { 0.7246f, 0.075f });
    y += chat;
    if (sister) {
        panel({ .rect = { 0, y, 0.525f, 0.3f }, .bg = img::invitation::phone_hand, .focus = { 0.5085f, 0.4128f }, .zoom = 1.4859f });
        // typo is intentional.
        screen(screens::invitation::messenger("Ирина", { { "Ирина", "дружбан твой распиздел мне. почему бы и нет? :D" }, { "Ирина", "позвонишь оттуда" }, { "Ирина", "не ссы нтчего с тобой не случится" } }));
        y += 0.3f;
    }
    panel({ .rect = { 0, y, 1, 1 - y }, .bg = img::one_shirt::nika_call_flat_serious_close, .focus = { 0.5f, 0.36f }, .zoom = 1.12f });
    // the wide strip under Irina's chat: beside her face; the tall frame without it: below her cheek, on the hoodie
    co_await nika(Say { .text = "ну?", .at = sister ? Point { 0.72f, 0.3f } : Point { 0.8f, 0.64f }, .tailAt = sister ? Point { 0.6f, 0.35f } : Point { 0.62f, 0.5f } });
}

}   // namespace

Scene<beforeparty::one_shirt::Visit> c7NikaVisit(Ledger& L) {
    using T = Thresholds;
    KN_IF(L.bonds.papikBondToNika < T::nikaVisit) {
        page();
        // not the Yara page again (full-w5-G p13/p16, both readers: the same two frames): the phone close, then him in bed.
        // After midnight: Mei's «я ж говорил» came at 23:40, 22:15 here ran the clock backwards
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::invitation::phone_hand, .focus = { 0.51f, 0.42f }, .zoom = 1.6f });
        screen(screens::invitation::phone("00:20", { { "Ника", "ладно, я поняла" } }));
        sound("buzz");
        co_await sfx("вжжж", Point { 0.85f, 0.12f });   // the notification heard (full-w7-G p16)
        co_await narrate("Она устала ждать, что он позовёт. Больше не пишет.");   // her name: after Mei «она» read as Mei (i1)
        // his face after it (wave w1 G#12): what became of her he learns later, from the outside (epilogues «что стало с ними»)
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::one_shirt::papik_bed_phone_irl_gloom, .focus = { 0.5f, 0.45f } });   // no smile under it (w3 H#8); gloom on him (full-w7-G p16)
        co_await narrate("Он набирает «позвони». Стирает. «Как защита?» Стирает.", Point { 0.8f, 0.1f }, 0.3f);
        co_await papik(Say { .text = "Защиту она и без меня сдаст", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.84f }, .tailAt = Point { 0.4363f, 0.63f } });
        co_return beforeparty::one_shirt::VisitNotOffered {};
    }

    music("nika_call");   // the video call, tired Nika
    page();
    // one face per line (author 2026-11-14: one expression for the whole call): glad or flat about the defence, flat about her
    // mother, serious when she asks, sad on the last «просто приезжай»
    const auto passed = KN_WHY(L.bonds.papikBondToNika >= T::epilogueNika);
    panel({ .rect = { 0.4f, 0, 0.6f, 0.5f }, .bg = passed ? img::one_shirt::nika_call_flat_smile : img::one_shirt::nika_call_flat, .focus = { 0.5f, 0.45f } });
    sound("buzz");
    // co_await narrate("Видеозвонок. Ника усталая, за спиной чужая кухня.", Point { 0.6f, 0.167f }, 0.5f);
    // tailed to her on the laptop, not to his head (wave w1 H#2)
    co_await nika(Say { .text = passed ? "сдала! савельев чуть не плакал. по-настоящему." : "защиту перенесли. савельев сказал «ну, бывает». как будто это он перенёс.",
                        .at = Point { 0.425f, 0.825f }, .width = 0.6f, .tailAt = Point { 0.7f, 0.6375f } });   // inside the frame: it hung into the row below (layout pass 1)
    panel({ .rect = { 0, 0, 0.4f, 0.5f }, .bg = img::one_shirt::nika_call_flat_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1202f });
    co_await nika(Say { .text = "мать всё равно хочет «нормальную работу». мне в питере студию предлагали. или на фрилансе остаться.",
                        .at = Point { 0.5f, 0.7f }, .width = 0.84f, .tailAt = Point { 0.5f, 0.3375f } });   // up: the tall column lay on «слушай. приезжай.» in the row below (layout pass 1)

    // her face, in reading order (reader review 2026-11-13: the echo was read before what it echoes, on his face)
    panel({ .rect = { 0, 0.5f, 1, 0.27f }, .bg = img::one_shirt::nika_call_flat_serious_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });   // her face on the laptop: on his back her lines read as his
    // the tail level to her face on the laptop, not down to the cat (wave s) or the keyboard (full-w5-H p16, both readers)
    co_await nika(Say { .text = "слушай. приезжай на пару дней.", .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.6125f, 0.1625f } });
    // every line tailed to her face on the laptop (w3 H#4: the last one had no tail and «приезжай» was asked «чья?»)
    // he noted «зовёт приехать» (Note::NIKA_COME): she reminds him of his answer to her «приезжай как-нибудь» in ch7
    // (02_world/04_care/Nika.cpp): «Посмотрим.» (Moment::PAPIK_TOLD_NIKA_LETS_SEE), or his runaway «А если я перееду к тебе?»
    const AStringView again = [&] {
        KN_IF(!L.notes.has(Note::NIKA_COME)) return AStringView("я серьёзно. я устала писать «как-нибудь».");
        KN_IF(L.moments.has(Moment::PAPIK_TOLD_NIKA_LETS_SEE)) return AStringView("только не говори опять «посмотрим»");
        return AStringView("ты сам тогда про переезд спрашивал. вот и посмотришь, как тут.");
    }();
    co_await nika(Say { .text = again, .at = Point { 0.7f, 0.7f }, .join = true, .tailAt = Point { 0.7875f, 0.1875f } });
    panel({ .rect = { 0, 0.77f, 1, 0.23f }, .bg = img::one_shirt::nika_call_flat_sad_close, .focus = { 0.5247f, 0.387f }, .zoom = 1.3652f });
    co_await nika(Say { .text = "не «как-нибудь». просто приезжай.", .at = Point { 0.8f, 0.5f }, .tailAt = Point { 0.6f, 0.4375f } });

    // the author's framing (--edit) is for the page with Irina's chat (four panels: the retouches' ordinals); without Irina
    // the page has three, and the same rects laid the face over the top row and left white under the page: there the two
    // tall panels run from the top row (0.22) to the bottom
    KN_IF(L.moments.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH)) {
        co_await talkedInto(L).retouch({ .panel = 1, .rect = Rect { 0.525f, 0.16f, 0.475f, 0.66f }, .focus = Point { 0.5171f, 0.4181f }, .zoom = 1.4018f }).retouch({ .panel = 2, .rect = Rect { 0, 0.16f, 0.525f, 0.66f }, .focus = Point { 0.5008f, 0.4333f }, .zoom = 1.3458f });
    } else {
        co_await talkedInto(L).retouch({ .panel = 1, .rect = Rect { 0.525f, 0.22f, 0.475f, 0.78f }, .focus = Point { 0.5171f, 0.4181f }, .zoom = 1.2f }).retouch({ .panel = 2, .rect = Rect { 0, 0.22f, 0.525f, 0.78f }, .focus = Point { 0.5008f, 0.4333f }, .zoom = 1.1f });
    }
    const auto m = co_await choose<beforeparty::one_shirt::Visit>(L, {
        { .text = "«приеду»", .pick = beforeparty::one_shirt::VisitGo {} },
        { .text = "«посмотрим»", .pick = beforeparty::one_shirt::VisitLater {} },
        { .text = "«приезжай ты»", .pick = beforeparty::one_shirt::VisitInvite {} },
    });

    page();
    if (std::holds_alternative<beforeparty::one_shirt::VisitGo>(m)) {
        const auto warm = KN_WHY(L.bonds.papikBondToKuni >= T::kuniWarm);
        // his answer said on the call, on his own face; her joy from the laptop
        panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::invitation::papik_face2, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
        co_await papik(Say { .text = "приеду.", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.3375f, 0.425f } });
        co_await nika(Say { .text = "серьёзно?? всё. встречаю.", .at = Point { 0.17f, 0.72f }, .width = 0.26f, .tailAt = Point { -0.05f, 0.7f } });
        // he tells Kuni before the ticket: her reaction by how he has treated her (N1)
        music("jump");   // the call is over: he tells Kuni, the ticket
        panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.42f } });
        co_await papik(Say { .text = "Куни. я в Москву. к Нике, на два дня.", .at = Point { 0.82f, 0.1f }, .width = 0.28f, .tailAt = Point { 1.05f, 0.24f } });   // he holds the phone: off the frame
        co_await kuni(Say { .text = warm ? "Ну давай, удачно съездить." : "Поняла.", .at = Point { 0.17f, 0.14f }, .width = 0.28f, .tailAt = Point { 0.42f, 0.3f } });
        co_await kuni(Say { .text = warm ? "Чтоб она без меня с тобой не нянчилась — ты ж без присмотра развалишься." : "Ну, удачи. Билеты есть — значит, едешь.", .at = Point { 0.17f, 0.5f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.1125f } });
        // co_await kuni(Say { .text = warm ? "Возвращайся, в общем." : "Возвращайся, если что.", .at = Point { 0.17f, 0.8f }, .width = 0.28f, .tailAt = Point { 0.2f, 0.55f } });

        page();
        // her own initiative: the packing list in the chat (X4)
        panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::invitation::phone_hand, .focus = { 0.51f, 0.42f }, .zoom = 1.5f });
        screen(screens::invitation::messenger("Kuni~", { { "Kuni~", "[ ] паспорт/деньги (а то уедешь без штанов)" }, { "Kuni~", "[ ] зарядка на телефон (на меня хватит?)" } }));
        sound("buzz");
        co_await sfx("вжж", Point { 0.825f, 0.15f });
        co_await kuni(Say { .text = "Смотри и не спорь.", .at = Point { 0.2f, 0.675f }, .width = 0.2f, .tailAt = Point { 0.35f, 0.4625f } });
        // co_await kuni(Say { .text = "Если что-то забудешь — я тебя на вокзале не буду ждать с трусами.", .at = Point { 0.18f, 0.7f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.5f } });
        // the ticket itself on the screen: ticket_phone has her on it and no ticket (wave w1 H#9). After midnight: Mei's
        // «я ж говорил» came at 23:40, 22:31 here ran the clock backwards (full-w6-H p15→p17, both)
        panel({ .rect = { 0, 0.3f, 1, 0.24f }, .bg = img::invitation::phone_hand, .focus = { 0.4987f, 0.3311f }, .zoom = 1.8284f });
        screen(screens::invitation::phone("00:12", { { "Билет оплачен", "Москва · сегодня 21:40 · туда-обратно" } })); screenArea({ 0.4271f, 0.1908f, 0.167f, 0.53f });
        co_await narrate("Покупает сразу, пока не передумал. Она видит.", Point { 0.84f, 0.24f }, 0.28f);   // the ticket on the same screen as her
        co_await sfx("тык", Point { 0.175f, 0.85f });   // in: it ran off the page left (layout pass 2); the finger on the button, the sound the readers missed (full-w6-H)
        co_await sfx("дзынь", Point { 0.82f, 0.84f });   // paid; «динь» is Kuni's bell only
        // two rows, not four boxes in one: her question beside the caption, his answer and her «угу» under it
        // his head in the frame too (cut off above, his «один.» had nobody to come from)
        panel({ .rect = { 0, 0.54f, 1, 0.26f }, .bg = img::one_shirt::ticket_phone, .focus = { 0.7f, 0.3f }, .zoom = 1.4f });
        co_await kuni(Say { .text = "Один едешь?", .at = Point { 0.55f, 0.25f }, .tailAt = Point { 0.4375f, 0.5125f } });   // on the dark screen above her, under the caption (w14 debt)
        co_await papik(Say { .text = "один.", .at = Point { 0.55f, 0.65f }, .tailAt = Point { 0.75f, 0.35f } });   // under her question, not right of it: on the right it stood past «…один?» shown before it (w14 debt)
        co_await kuni(Say { .text = "Угу.", .at = Point { 0.18f, 0.84f }, .tailAt = Point { 0.3574f, 0.7513f } });
        // the guest packing: the shirt for the first impression (N2); «когда живой» waits for the move (tellKuniMove)
        panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = img::one_shirt::bag_phone, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
        co_await kuni(Say { .text = "Чёрную рубашку возьми — первое впечатление, всё такое.", .at = Point { 0.78f, 0.3f }, .width = 0.38f, .tailAt = Point { 0.5f, 0.3625f } });
    } else if (std::holds_alternative<beforeparty::one_shirt::VisitLater>(m)) {
        // her sad face for «ну да» (the whole page was one flat frame)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::one_shirt::nika_call_flat_sad, .focus = { 0.4f, 0.45f } });
        co_await papik(Say { .text = "посмотрим.", .at = Point { 0.717f, 0.25f }, .tailAt = Point { 0.3742f, 0.309f } });
        co_await nika(Say { .text = "ну да.", .at = Point { 0.817f, 0.467f }, .tailAt = Point { 0.7075f, 0.4141f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::one_shirt::nika_call_flat_sad_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1253f });
        co_await narrate("Она не обижается. Она просто устала ждать — это слышно по паузе.", Point { 0.8f, 0.2f }, 0.34f);
        co_await nika(Say { .text = "ладно. не пропадай совсем.", .at = Point { 0.35f, 0.7f }, .tailAt = Point { 0.525f, 0.425f } });
    } else {
        // she laughs into her fist at «ебанутый», smiles at the tea (one face per line)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::one_shirt::nika_call_flat_laugh, .focus = { 0.4f, 0.45f } });
        // his lines by his head (upper left), hers by the laptop (right of it)
        co_await papik(Say { .text = "приезжай ты. у меня однушка, зато кот.", .at = Point { 0.7f, 0.183f }, .tailAt = Point { 0.3742f, 0.2975f } });
        // layout pass 3: her reply clearly lower: the tall English bubble of his stood level with hers, the right one was read first
        co_await nika(Say { .text = "в твою однушку? ты ебанутый?", .at = Point { 0.73f, 0.7f }, .tailAt = Point { 0.7496f, 0.5299f } });
        co_await narrate("Пауза. Камера дёргается — она смеётся в кулак.", Point { 0.2f, 0.66f }, 0.3f);
        panel({ .rect = { 0.55f, 0.5f, 0.45f, 0.5f }, .bg = img::one_shirt::nika_call_flat_smile_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
        co_await nika(Say { .text = "…а чай там хоть нормальный?", .at = Point { 0.25f, 0.5f }, .width = 0.46f, .tailAt = Point { 0.5f, 0.36f } });   // under her face on the left: at the top it lay on her fringe   // top, right of his answer: low it was read after his «три сорта» (layout pass 3)
        panel({ .rect = { 0, 0.5f, 0.55f, 0.5f }, .bg = img::invitation::papik_face, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });   // not face2: Friday shows it on the two pages before (Story.NoFrameIsStuckForThreePages)
        co_await papik(Say { .text = "три сорта. и один из них даже не просрочен.", .at = Point { 0.66f, 0.14f }, .tailAt = Point { 0.3473f, 0.2301f } });
        co_await nika(Say { .text = "ну тогда я подумаю", .at = Point { 0.74f, 0.86f }, .tailAt = Point { 1.f, 0.8f } });   // to the frame edge, not into the next frame (layout pass 3); from the laptop on the right, not from his face
    }
    co_return m;
}


}   // namespace story

KN_SANDBOX(c7_nika_visit) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    co_await story::c7NikaVisit(L);
}

KN_SANDBOX(c7_nika_none) {
    story::Ledger L;
    co_await story::c7NikaVisit(L);
}

// he noted «зовёт приехать» and in ch7 answered her «приезжай как-нибудь» with «Посмотрим.»
KN_SANDBOX(c7_nika_visit_lets_see) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    L.notes.add(story::Note::NIKA_COME);
    L.apply(story::world::care::MoveLater {});
    co_await story::c7NikaVisit(L);
}

// … and with the runaway «А если я перееду к тебе?»
KN_SANDBOX(c7_nika_visit_move) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    L.notes.add(story::Note::NIKA_COME);
    co_await story::c7NikaVisit(L);
}
