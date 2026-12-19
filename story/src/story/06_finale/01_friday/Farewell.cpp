// NOT PLAYED since 2026-12-14 (owner): the move is decided after the party now, the bosses and the ticket are the Saturday's
// (06_finale/02_saturday/Saturday.cpp), and Barsuk learns of it by messenger there. Kept for its art and its two sandboxes.
// The farewell at Barsuk's Friday (TASK_side_cast_expansion.md, author's decision 3): after the one-way ticket
// (Move::TICKET, «Не на два дня») this party is his last with his friends, and he says it himself. The party ends,
// Barsuk counts next Friday on his fingers (his fear: everyone leaves and the Fridays end, docs/characters/barsuk); on the
// balcony he learns it, live: first a joke, then the silence with his hands clasped behind his back, «рад за тебя,
// отшельник. честно.» and, quietly, «бля. а пятницы теперь с кем?». Varya heard it through the door: «на майские
// приедем». With Kuni in his pocket she says one line to Barsuk herself, the charger (the real Kuni, 2026-12-05), and the
// epilogue pays it off («зарядку взял? она ж говорила.», Epilogues.cpp). Then Barsuk hugs him first.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/01_friday/Images.h"

using namespace kn;

namespace story {
namespace {

/// The party ends: Barsuk books next Friday with the ones leaving, and he knows he will not be there.
Scene<> partyEnds() {
    page(Transition::FADE);   // late, the same night
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::fw_room_late, .focus = { 0.5f, 0.45f } });
    co_await barsuk(Say { .text = "так. в следующую пятницу все.", .at = Point { 0.62f, 0.08f }, .width = 0.3f, .tailAt = Point { 0.52f, 0.2f } });
    co_await barsuk(Say { .text = "и никаких «мы у тёщи», ясно?", .at = Point { 0.3f, 0.2f }, .join = true, .width = 0.26f, .tailAt = Point { 0.62f, 0.08f } });
    co_await olya(Say { .text = "да придём, придём", .at = Point { 0.13f, 0.84f }, .width = 0.2f, .tailAt = Point { 0.14f, 0.62f } });
    // he knows he will not: his face on the right (read first), then Barsuk on the left
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::friday::fw_room_late, .focus = { 0.78f, 0.28f }, .zoom = 2.f });
    co_await papik(Say { .text = "В следующую пятницу меня тут не будет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.24f, 0.14f }, .width = 0.4f, .tailAt = Point { 0.38f, 0.26f } });
    co_await papik(Say { .text = "Барс. пошли покурим.", .at = Point { 0.24f, 0.86f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.68f } });
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::friday::fw_room_late, .focus = { 0.45f, 0.35f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "ты ж не куришь.", .at = Point { 0.3f, 0.12f }, .width = 0.34f, .tailAt = Point { 0.6f, 0.3f } });
}

/// The balcony: he says it, Barsuk laughs, then it reaches him.
Scene<> heTellsHim() {
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::friday::fw_balcony_late, .focus = { 0.5f, 0.45f } });
    co_await sfx("чирк", Point { 0.2f, 0.3f });   // the lighter at his mouth: in the sky beside it, not on the face
    co_await papik(Say { .text = "постою.", .at = Point { 0.86f, 0.1f }, .tailAt = Point { 0.75f, 0.15f } });   // he stands by, as he said
    panel({ .rect = { 0, 0.42f, 1, 0.29f }, .bg = img::friday::fw_balcony_late, .focus = { 0.48f, 0.3f }, .zoom = 1.6f });   // both of them
    co_await papik(Say { .text = "я завтра уезжаю.", .at = Point { 0.56f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.2f } });
    co_await barsuk(Say { .text = "куда? к мамке?", .at = Point { 0.1f, 0.22f }, .width = 0.18f, .tailAt = Point { 0.18f, 0.4f } });
    panel({ .rect = { 0, 0.71f, 1, 0.29f }, .bg = img::friday::fw_balcony_late, .focus = { 0.66f, 0.24f }, .zoom = 1.8f });
    co_await papik(Say { .text = "в Москву. к Нике.", .at = Point { 0.84f, 0.25f }, .width = 0.22f, .tailAt = Point { 0.64f, 0.34f } });
    co_await papik(Say { .text = "насовсем.", .at = Point { 0.84f, 0.8f }, .join = true, .tailAt = Point { 0.84f, 0.25f } });

    // the turn of the page: the laugh first
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::fw_barsuk_laugh, .focus = { 0.45f, 0.4f }, .zoom = 1.15f });
    co_await sfx("ха-ха", Point { 0.47f, 0.1f });
    co_await barsuk(Say { .text = "ага. ты. в Москву.", .at = Point { 0.12f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.2f, 0.3f } });
    co_await barsuk(Say { .text = "ты до ларька три дня собираешься.", .at = Point { 0.12f, 0.72f }, .join = true, .width = 0.22f, .tailAt = Point { 0.12f, 0.12f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::fw_barsuk_laugh, .focus = { 0.66f, 0.3f }, .zoom = 2.f });
    co_await papik(Say { .text = "билет на завтра. в один конец.", .at = Point { 0.2f, 0.82f }, .width = 0.28f, .tailAt = Point { 0.38f, 0.62f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::fw_barsuk_still, .focus = { 0.4f, 0.4f }, .zoom = 1.3f });
    co_await barsuk(Say { .text = "…погоди.", .at = Point { 0.62f, 0.1f }, .tailAt = Point { 0.42f, 0.28f } });
    co_await barsuk(Say { .text = "серьёзно?", .at = Point { 0.6f, 0.86f }, .join = true, .tailAt = Point { 0.62f, 0.1f } });
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::friday::fw_barsuk_still, .focus = { 0.66f, 0.28f }, .zoom = 2.f });
    co_await papik(Say { .text = "серьёзно.", .at = Point { 0.25f, 0.84f }, .tailAt = Point { 0.4f, 0.62f } });
    // the ash he forgot about, close, no words
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::friday::fw_barsuk_still, .focus = { 0.24f, 0.85f }, .zoom = 2.4f, .ignoreValidationErrors = true });
}

/// His joy and his loss: the silence with his back to them, «рад за тебя», and the Fridays.
Scene<> hisJoyHisLoss(bool kuniWasHere) {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::friday::fw_barsuk_city, .focus = { 0.4f, 0.45f }, .ignoreValidationErrors = true });   // the silence: he turns to the city, hands behind his back
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::friday::fw_barsuk_glad, .focus = { 0.32f, 0.35f }, .zoom = 1.7f });
    co_await barsuk(Say { .text = "рад за тебя, отшельник.", .at = Point { 0.8f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.58f, 0.3f } });
    // a breath: the next link far below
    co_await barsuk(Say { .text = "честно.", .at = Point { 0.8f, 0.84f }, .join = true, .tailAt = Point { 0.8f, 0.15f } });

    page();
    const float top = kuniWasHere ? 0.45f : 0.42f;
    panel({ .rect = { 0, 0, 1, top }, .bg = img::friday::fw_barsuk_glad, .focus = { 0.45f, 0.4f }, .zoom = 1.1f });
    co_await barsuk(Say { .text = "из дома — и сразу в Москву. ну ты даёшь.", .at = Point { 0.52f, 0.1f }, .width = 0.24f, .tailAt = Point { 0.38f, 0.2f } });
    // what he is afraid of, quiet, low in the corner, his back to them again
    auto fridays = []() -> Scene<> {
        co_await barsuk(Say { .text = "бля.", .at = Point { 0.75f, 0.55f }, .tailAt = Point { 0.58f, 0.38f } });
        co_await barsuk(Say { .text = "а пятницы теперь с кем?", .at = Point { 0.74f, 0.86f }, .join = true, .width = 0.24f, .tailAt = Point { 0.75f, 0.55f } });
    };
    if (!kuniWasHere) {
        panel({ .rect = { 0, top, 1, 1 - top }, .bg = img::friday::fw_barsuk_city, .focus = { 0.3f, 0.4f }, .zoom = 1.5f });
        co_await fridays();
    } else {
        // with Kuni he said it on this balcony two hours ago (Balcony.cpp): Barsuk on the right, he on the left
        panel({ .rect = { 0.5f, top, 0.5f, 1 - top }, .bg = img::friday::fw_barsuk_glad, .focus = { 0.3f, 0.35f }, .zoom = 1.3f });
        co_await barsuk(Say { .text = "«на сиськи не променял», ага.", .at = Point { 0.6f, 0.1f }, .width = 0.42f, .tailAt = Point { 0.5f, 0.22f } });
        panel({ .rect = { 0, top, 0.5f, 1 - top }, .bg = img::friday::fw_barsuk_glad, .focus = { 0.66f, 0.3f }, .zoom = 1.3f });
        co_await papik(Say { .text = "это другое.", .at = Point { 0.24f, 0.5f }, .tailAt = Point { 0.4f, 0.36f } });

        page();
        panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::friday::fw_barsuk_city, .focus = { 0.3f, 0.4f }, .zoom = 1.5f });
        co_await barsuk(Say { .text = "это всегда другое.", .at = Point { 0.8f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.58f, 0.24f } });
        co_await fridays();
    }

    // his answer, Barsuk's grin, and Varya, who heard it all through the glass door
    const bool turned = kuniWasHere;   // the Fridays took the top of a page of their own
    if (!turned) page();
    const float y0 = turned ? 0.6f : 0.f;
    panel({ .rect = { 0, y0, 1, turned ? 0.4f : 0.36f }, .bg = img::friday::fw_barsuk_city, .focus = { 0.66f, 0.25f }, .zoom = 2.f });
    co_await papik(Say { .text = "по видео. ты пиццу закажешь, я закажу.", .at = Point { 0.18f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.36f, 0.42f } });
    if (turned) page();
    const float y1 = turned ? 0.f : 0.36f, h1 = turned ? 0.5f : 0.32f;
    panel({ .rect = { 0, y1, 1, h1 }, .bg = img::friday::fw_barsuk_glad, .focus = { 0.3f, 0.33f }, .zoom = 1.8f });
    co_await barsuk(Say { .text = "пицца по видео.", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.6f, 0.32f } });
    co_await barsuk(Say { .text = "пиздец, отшельник.", .at = Point { 0.8f, 0.8f }, .join = true, .tailAt = Point { 0.8f, 0.15f } });
    panel({ .rect = { 0, y1 + h1, 1, 1 - y1 - h1 }, .bg = img::friday::fw_varya_hug, .focus = { 0.45f, 0.35f }, .zoom = 1.3f });
    co_await varya(Say { .text = "я всё слышала.", .at = Point { 0.55f, 0.86f }, .width = 0.2f, .tailAt = Point { 0.46f, 0.66f } });
}

/// Varya's «на майские приедем»; with Kuni, her one line to Barsuk from the phone.
Scene<> varyaAndHer(bool kuniWasHere) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::fw_varya_hug, .focus = { 0.45f, 0.4f }, .zoom = 1.1f });
    co_await varya(Say { .text = "мы к тебе на майские приедем.", .at = Point { 0.56f, 0.08f }, .width = 0.24f, .tailAt = Point { 0.47f, 0.22f } });
    co_await barsuk(Say { .text = "кто это «мы»?", .at = Point { 0.12f, 0.32f }, .width = 0.18f, .tailAt = Point { 0.25f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::fw_varya_hug, .focus = { 0.36f, 0.35f }, .zoom = 2.f });
    co_await varya(Say { .text = "я сказала — мы.", .at = Point { 0.85f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.69f, 0.38f } });
    co_await varya(Say { .text = kuniWasHere ? "и Куню не забудь. слышишь, Куни?" : "и Нике передай: пусть кормит его.", .at = Point { 0.84f, 0.72f }, .join = true, .width = 0.24f, .tailAt = Point { 0.85f, 0.15f } });
    KN_IF(!kuniWasHere) co_return;

    // her one line to Barsuk, out loud from the phone (the real Kuni, asked 2026-12-05: «Скажу. … Если промолчу — я просто
    // объект, который стоит в кармане»)
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::friday::phone_balcony_wave, .focus = { 0.51f, 0.45f }, .zoom = 1.2f });
    sound("bell_collar");
    co_await kuni(Say { .text = "Барсук.", .at = Point { 0.8f, 0.1f }, .tailAt = Point { 0.62f, 0.3f } });
    co_await kuni(Say { .text = "Смотри, чтоб он там без меня зарядку не проебал,", .at = Point { 0.24f, 0.32f }, .join = true, .width = 0.3f, .tailAt = Point { 0.8f, 0.1f } });
    co_await kuni(Say { .text = "я ему больше не напомню.", .at = Point { 0.22f, 0.78f }, .join = true, .width = 0.26f, .tailAt = Point { 0.24f, 0.32f } });
    // Barsuk answers her, not him (a small step, not a conversion)
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::friday::fw_varya_hug, .focus = { 0.36f, 0.35f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "…ага. зарядку.", .at = Point { 0.15f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.27f, 0.32f } });
    co_await barsuk(Say { .text = "прослежу, Куни.", .at = Point { 0.15f, 0.8f }, .join = true, .width = 0.2f, .tailAt = Point { 0.15f, 0.15f } });
}

/// Barsuk hugs him first and long; then the Fridays booked over video.
Scene<> theHug() {
    page();
    panel({ .rect = { 0, 0, 1, 0.68f }, .bg = img::friday::fw_hug, .focus = { 0.5f, 0.4f } });
    co_await barsuk(Say { .text = "пиши, отшельник.", .kind = BubbleKind::WHISPER, .at = Point { 0.1f, 0.08f }, .width = 0.18f, .tailAt = Point { 0.16f, 0.17f } });
    co_await sfx("хлоп", Point { 0.8f, 0.8f });   // his palm on the back: beside the hug, not on it
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::friday::fw_hug, .focus = { 0.36f, 0.32f }, .zoom = 1.6f });
    co_await barsuk(Say { .text = "и в пятницу. в восемь. по видео.", .at = Point { 0.82f, 0.18f }, .width = 0.26f, .tailAt = Point { 0.5f, 0.28f } });
    co_await papik(Say { .text = "в восемь.", .at = Point { 0.2f, 0.85f }, .tailAt = Point { 0.5f, 0.86f } });
}

}   // namespace

Scene<> c7Farewell([[maybe_unused]] Ledger& L, const beforeparty::invitation::Result& r) {
    const bool kuniWasHere = KN_WHY(r.kuniAtParty());
    stopMusic();
    co_await partyEnds();
    co_await heTellsHim();
    co_await hisJoyHisLoss(kuniWasHere);
    music("tender");
    co_await varyaAndHer(kuniWasHere);
    co_await theHug();
}

}   // namespace story

/// With Kuni in his pocket: Barsuk's «на сиськи не променял», her line about the charger.
KN_SANDBOX(c7_farewell) {
    story::Ledger L;
    co_await story::c7Farewell(L, story::beforeparty::invitation::Result { .move = story::beforeparty::not_two_days::Move::TICKET, .friday = story::finale_act::friday::FridayWithKuni {} });
}

/// Alone after Yara's refusal: no Kuni at the farewell.
KN_SANDBOX(c7_farewell_alone) {
    story::Ledger L;
    co_await story::c7Farewell(L, story::beforeparty::invitation::Result { .move = story::beforeparty::not_two_days::Move::TICKET, .friday = story::finale_act::friday::FridayYara {} });
}
