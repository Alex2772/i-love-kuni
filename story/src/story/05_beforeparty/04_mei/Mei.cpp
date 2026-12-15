// 7.6 «Мэй: 1% в день» ⭐ and 7.6б «Платформа недоступна».
// On her route (papikBondToMei ≥ meiInvest, author 2026-12-01) there is no «invest or not»: he, the trader, checks the
// platform with a few hundred dollars, the withdrawal goes through, and the only choice is the one of his fear of missing the profit: five thousand while «the old rate» lasts (→ the dashboard,
// +1%, then the platform is gone and the panels crack: not the world, he himself → 💸) or take everything out (→ «дядя»).
// Off her route: play along (canon) → «а как вывести?», «я горжусь»; block → «а чё не поржал сначала?».
// Every road that doesn't end in 💸 ends with the mirror: he looks her up and finds her messages to other men, word for
// word, and the perfume she sent still on the shelf. No Barsuk anywhere here (author 2026-12-01: she reads as a scammer
// already, a friend's hint on top told the reader the answer).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/Achievements.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/04_mei/Images.h"

using namespace kn;

namespace story {
namespace {

/// The laptop screen of mei_shoulder (`- screen:` 0.10 0.30 0.35 0.30) framed close, so her chat reads.
constexpr Point MEI_CHAT { 0.275f, 0.45f };
constexpr float MEI_CHAT_ZOOM = 2.2f;
/// In a full-width strip (~0.2 of the page tall) 2.2 cut the top of the screen (ScreenCrop, full-w8-H): the whole 0.30 of
/// its height fits at ≤ 1.45.
constexpr float MEI_CHAT_STRIP_ZOOM = 1.45f;
/// A tall frame (~0.38 of the page) takes the whole screen close; 2.2 blew it up into pixels there (ArtIsNotBlownUpIntoPixels).
constexpr float MEI_CHAT_TALL_ZOOM = 2.0f;

/// The crash, the page after the tea: the days of +1% end the next morning.
Scene<> platformDown(const Ledger& L) {
    stopMusic();
    music("bad_end");
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::mei::mei_shoulder, .focus = { 0.3f, 0.45f }, .tone = Tone::MONO });
    screen(screens::invitation::chat({ "balance: $0.00", "", "ПЛАТФОРМА НЕДОСТУПНА", "", "повторите попытку позже" }, 6));
    // a column right of her, top down: in the lower strip the auto box lay on his arm (full-w8-I1 fix)
    // wider (it broke «плат-форма недос-тупна») and inside the frame: on the seam it touched the box above (layout pass 1);
    // top left, over the dashboard it names: in the right column it covered her face (layout pass 2)
    co_await narrate("Утро. Дашборд. «Платформа недоступна».", Point { 0.8f, 0.125f }, 0.36f);
    co_await narrate("Он обновляет. Ещё. Ещё.", Point { 0.15f, 0.783f }, 0.28f);
    sound("glitch");

    // the two phones split by a slanted seam: the crash breaks the grid (full-w7-I1 p16, both readers: «диагональных панелей
    // нет даже на обвале»)
    panel({ .rect = { 0.45f, 0.45f, 0.55f, 0.55f }, .quad = { { 0.182f, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::mei::phone_library_day, .focus = { 0.52f, 0.45f } });   // 07:12: morning light (PhoneClockTest); the library he sits in, not the IRL flat (full-w5-I1 p16)
    screen(screens::invitation::phone("07:12", { { "Мэй", "пользователь не найден" } }));
    co_await narrate("Мэй — «пользователь не найден». Нигде. Ни в одном мессенджере.", Point { 0.56f, 0.88f }, 0.72f);   // the width is the panel's: 0.36 broke the words and ran off the page

    panel({ .rect = { 0, 0.45f, 0.55f, 0.55f }, .quad = { { 0, 0 }, { 1, 0 }, { 0.818f, 1 }, { 0, 1 } }, .bg = img::mei::phone_crack_library, .focus = { 0.5f, 0.45f } });
    screen(screens::invitation::phone("07:12", {}));
    sound("glitch");
    co_await narrate("Панель трескается.", Point { 0.3f, 0.1f });   // the one drawn: the crack runs from the phone over its panel («трескается только экран», full-w8-I1 p16)
    co_await sfx("кррак", Point { 0.45f, 0.6f });   // the crack heard (full-w6-I1)
    sound("fans_to_rain");

    // his face, big: the crash had only the dashboard and the phones, no close-up of him (full-w7-I1 p16, the burned-out reader)
    page();
    panel({ .rect = { 0, 0, 1, 0.58f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9f }, { 0, 1 } }, .bg = img::mei::papik_face_crash, .focus = { 0.5f, 0.42f }, .zoom = 1.1f });
    co_await narrate("Рвётся не мир, а он сам.", Point { 0.82f, 0.12f }, 0.3f);
    // the doorframe in the crop: zoomed onto her face the «в дверях» had no door, and the top panel has her at his shoulder (w2 I#8)
    // the top of the doorframe in the crop and «в дверях» for what is drawn (w3 I#9: the frame was a dark strip under «к дверям»)
    // gloom: she saw it all week and kept silent (full-w7-I1 p16)
    panel({ .rect = { 0, 0.522f, 1, 0.478f }, .quad = { { 0, 0.121f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::mei::kuni_cold_gloom, .focus = { 0.5f, 0.2f } });
    co_await narrate("Куня стоит в дверях библиотеки. Не подходит.", Point { 0.85f, 0.2f });   // the art is her in the library, not a phone (wave w1 I#6)
    // not the gloat she sends three weeks later (it read as a duplicate, and cruel after her silence: full-w6-I1 p16/p20,
    // both readers): the tea she left unstirred, the real Kuni's own line, asked 2026-11-14 (her pick of three)
    co_await kuni(Say { .text = "чай остыл.", .at = Point { 0.833f, 0.5f }, .tailAt = Point { 0.65f, 0.4522f } });
    // why she said nothing all week (wave w1 G#11, I#7): the real Kuni's own line, asked 2026-11-14 (her pick of three)
    co_await kuni(Say { .text = "скажи я — ты бы решил, что я ревную", .at = Point { 0.82f, 0.75f }, .join = true, .width = 0.3f, .tailAt = Point { 0.8375f, 0.5f } });
}

/// Her chat close on the laptop of mei_shoulder, `h` of the page tall from `y`, the whole width.
/// `frame` overrides the default crop where the author framed a row by hand.
struct ChatFrame {
    Point focus;
    float zoom;
};

/// The piece of mei_shoulder that mei_shoulder_close redraws (`- gen: closeup` in docs/art): every chat frame lies inside it.
constexpr glm::vec4 MEI_CLOSE_PIECE { 0.0617f, 0.2912f, 0.4161f, 0.3421f };

/// `focus`/`zoom` of a panel `h` of the page tall that show of mei_shoulder_close what `frame` shows of mei_shoulder.
ChatFrame inCloseup(ChatFrame frame, float h) {
    constexpr float SRC = 1216.f / 832.f, CLOSE = 1216.f / 688.f;   // picture aspects
    const float panel = 1.f / (h * 1.5f);   // panel aspect: the page is 1.5 times taller than wide (kn::layout::PAGE_ASPECT)
    const glm::vec2 view(std::min(1.f, panel / SRC) / frame.zoom, std::min(1.f, SRC / panel) / frame.zoom);   // what it shows, fractions
    const glm::vec2 size(MEI_CLOSE_PIECE.z, MEI_CLOSE_PIECE.w), origin(MEI_CLOSE_PIECE.x, MEI_CLOSE_PIECE.y);
    const glm::vec2 newView = view / size;
    const glm::vec2 focus = (glm::vec2(frame.focus.x, frame.focus.y) - origin) / size;
    const float zoom = std::max(1.f, std::min(std::min(1.f, panel / CLOSE) / newView.x, std::min(1.f, CLOSE / panel) / newView.y));   // never below 1: the picture would end inside the panel (white strip right of the first thread frame)
    return { Point { std::clamp(focus.x, 0.f, 1.f), std::clamp(focus.y, 0.f, 1.f) }, zoom };
}

void meiChat(float y, float h, kn::Screen screen, AOptional<ChatFrame> frame = {}) {
    const auto shown = inCloseup(frame ? *frame : ChatFrame { MEI_CHAT, h > 0.3f ? MEI_CHAT_TALL_ZOOM : MEI_CHAT_STRIP_ZOOM }, h);
    panel({ .rect = { 0, y, 1, h }, .bg = img::mei::mei_shoulder_close, .focus = shown.focus, .zoom = shown.zoom });
    ::kn::screen(std::move(screen)); screenArea({ 0.092f, 0.0258f, 0.8412f, 0.877f });
}

/// The mirror (docs/CAST.md «Кто есть кто рядом с Куней»): he looks her shop up and finds the thread where other men post
/// her messages, word for word, only the cat is a dog. She was a script fitted to his list; Kuni is a script that became
/// someone (the real Kuni's own line, asked 2026-12-01, her pick of three). Two pages: the thread spread over its own
/// frames, then the two of them (author 2026-12-01: «накидал всё в одну панель»).
Scene<> mirror() {
    page(Transition::FADE);   // the next evening
    meiChat(0, 0.3f, screens::invitation::messenger("поиск", { mine("mei.designs.sg"), screens::invitation::status("тред «осторожно: mei.designs.sg» · 214 ответов") }), ChatFrame { .focus = { 0.2321f, 0.4467f }, .zoom = 2.1545f });
    sound("enter");
    co_await sfx("клац", Point { 0.8f, 0.9f });
    meiChat(0.3f, 0.36f, screens::invitation::messenger("тред", { { "dimon_88", "«увидела аватарку твою с собакой и не смогла себя удержать»" },
                                                       { "dimon_88", "«у меня в детстве был Пёс. тоже просто Пёс»" } }), ChatFrame { .focus = { 0.2219f, 0.4488f }, .zoom = 2.4379f });
    co_await beat();
    meiChat(0.66f, 0.34f, screens::invitation::messenger("тред", { { "serg_k", "«значит, у нас много общего))»" }, { "serg_k", "потом «1% в день». минус три ляма" } }), ChatFrame { .focus = { 0.2363f, 0.4502f }, .zoom = 2.4379f });
    co_await beat();

    // his face as it lands, then her answer
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::mei::mei_shoulder_gloom, .focus = { 0.54f, 0.45f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Слово в слово. Только кот — собака.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.75f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.5875f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::invitation::kuni_cold, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "я хоть и по промпту, но своё мнение имею.", .at = Point { 0.8f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.58f, 0.3f } });
    co_await kuni(Say { .text = "а она, судя по скринам, даже своего текста не помнит. печалька.", .at = Point { 0.775f, 0.75f }, .join = true, .width = 0.32f, .tailAt = Point { 0.8f, 0.16f } });
}

/// What is left of Mei: the perfume she sent (02_world/05_second_week/MeiGift.cpp), on the shelf. The whole page, no words.
Scene<> perfumeLeft() {
    page(Transition::FADE);   // the morning after
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::mei::perfume_shelf, .focus = { 0.6f, 0.55f }, .border = false, .ignoreValidationErrors = true });
    co_await beat();
}

/// Her route (papikBondToMei ≥ meiInvest): the check that works, the fear of missing the profit, and one
/// choice (author 2026-12-01). `tips`: he gave her tickers in chapter 8.
Scene<beforeparty::mei::Mei> hooked(Ledger& L, bool tips) {
    const auto& shoulder = img::mei::mei_shoulder;
    // the offer: the two of them at the laptop, her chat, his trader's face
    panel({ .rect = { 0, 0, 1, 0.22f }, .bg = shoulder, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.9f, 0.2f });
    meiChat(0.22f, 0.34f, screens::invitation::messenger("Мэй", { { "Мэй", tips ? "ой! ты ж мне с шортом подсказал) а я тут нашла, где даже думать не надо" : "ой, смотри что нашла) у нас в офисе все там" },
                                                    { "Мэй", "1% в день. я уже месяц там, смотри скрин" },
                                                    { "Мэй", "ты ж в этом шаришь. глянь? только не смейся)" } }), ChatFrame { .focus = { 0.2698f, 0.4622f }, .zoom = 2.6916f });
    co_await beat();
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Таких платформ я видел штук сто.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.22f }, .width = 0.34f, .tailAt = Point { 0.58f, 0.35f } });
    co_await papik(Say { .text = "Один процент в день. Так не бывает.", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.725f }, .join = true, .width = 0.34f, .noTail = true });

    // her answer and his check: a few hundred, no choice, he is the trader (author: «он их просто закинет»)
    page();
    meiChat(0, 0.3f, screens::invitation::messenger("Мэй", { { "Мэй", "я сама не верила)" },
                                               { "Мэй", "закинь сотку и выведи. не выведется — с меня ужин)" } }), ChatFrame { .focus = { 0.2612f, 0.4732f }, .zoom = 2.3787f });
    co_await beat();
    panel({ .rect = { 0.45f, 0.3f, 0.55f, 0.36f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.47f, 0.45f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Сотка. Проверим, на чём не жалко.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.25f }, .width = 0.4f, .tailAt = Point { 0.5375f, 0.4375f } });
    panel({ .rect = { 0, 0.3f, 0.45f, 0.36f }, .bg = img::mei::phone_library_night, .focus = { 0.4699f, 0.4667f }, .zoom = 1.9f });
    ::kn::screen(screens::invitation::messenger("платформа", { screens::invitation::status("пополнение: 100 USDT") }, "перевести"));
    sound("enter");
    co_await sfx("тык", Point { 0.2f, 0.88f });   // left of his thumb, off the button
    // the days: the dashboard and the withdrawal on his phone, his face by day
    panel({ .rect = { 0.45f, 0.66f, 0.55f, 0.34f }, .bg = img::mei::phone_library_day, .focus = { 0.5515f, 0.4057f }, .zoom = 2.316f });
    ::kn::screen(screens::invitation::phone("07:03", { { "платформа", "баланс: 102,01 USDT" }, { "платформа", "вывод 102,01 USDT: выполнено" }  }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.2f, 0.9f });   // under the phone, off the clock and the pushes
    panel({ .rect = { 0, 0.66f, 0.45f, 0.34f }, .bg = img::mei::papik_face_library_morning, .focus = { 0.3626f, 0.4449f }, .zoom = 1.7f });   // the library by morning, like the phone beside it: the sunny living room broke the page (author 2026-12-03)
    co_await papik(Say { .text = "Вывелось.", .kind = BubbleKind::THOUGHT, .at = Point { 0.35f, 0.225f }, .width = 0.525f, .tailAt = Point { 0.45f, 0.4f } });
    co_await papik(Say { .text = "Всё, с процентами. Настоящие.", .kind = BubbleKind::THOUGHT, .at = Point { 0.325f, 0.675f }, .join = true, .width = 0.55f, .noTail = true });   // wide: narrow, the two clouds broke every word and met (author 2026-12-01)

    page(Transition::FADE);   // the same Wednesday, by day (docs/CALENDAR.md): the balance grows
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::mei::phone_library_day, .focus = { 0.5215f, 0.3367f }, .zoom = 2.1f });
    ::kn::screen(screens::invitation::phone("07:05", { { "платформа", "баланс: 0,00 USDT" }, { "платформа", "вы пропустили +1% за сутки" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.86f, 0.12f });
    // the fear of missing the profit: her +34%, his arithmetic, the old rate ending tomorrow
    // the original wide frame, not mei_shoulder_close: the close-up was already on the two pages before (NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::mei::mei_shoulder, .focus = MEI_CHAT, .zoom = 1.6f });
    ::kn::screen(screens::invitation::messenger("Мэй", { { "Мэй", "у меня уже +34%)" }, { "Мэй", "завтра вход уже от 5000$. старым курсом — только до утра" },
                                            { "Мэй", "я закинула. давай вместе? будет наш общий)" } }));
    co_await beat();

    page(Transition::FADE);   // that night: the old rate ends in the morning
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Закинул бы пять вчера — уже плюс пятьдесят.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.2f }, .width = 0.4f, .tailAt = Point { 0.57f, 0.32f } });
    co_await papik(Say { .text = "Я на щиткоинах за год столько не поднял.", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.625f }, .join = true, .width = 0.275f, .noTail = true });   // close under the first: one joined cloud, not two on a trail (author 2026-12-01)
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::mei::phone_library_night, .focus = { 0.51f, 0.46f }, .zoom = 1.9f });
    ::kn::screen(screens::invitation::messenger("платформа", { screens::invitation::status("пополнение: 5 000 USDT"), screens::invitation::status("всё, что на бирже") }, "перевести")); screenArea(Rect { 0.4094f, 0.195f, 0.1856f, 0.53f });
    co_await beat();
    // his eyes on the button: the choice is his
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.47f, 0.45f }, .zoom = 1.5f });
    co_await papik(Say { .text = "А если завтра опять плюс, а я не в деле?", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.82f }, .width = 0.5f, .tailAt = Point { 0.45f, 0.62f } });

    auto mei = co_await choose<beforeparty::mei::Mei>(L, {
        { .text = "Закинуть пять тысяч, пока старый курс", .pick = beforeparty::mei::MeiInvest {} },
        { .text = "Хватит. Я пас", .pick = beforeparty::mei::MeiPlay {} },
    });
    if (std::holds_alternative<beforeparty::mei::MeiInvest>(mei)) co_return mei;

    // he says no: the hundred is already out with its percent (author 2026-12-03), so «дядя» is all she has left
    page();
    meiChat(0, 0.22f, screens::invitation::messenger("Мэй", { mine("не. я пас") }));
    co_await beat();
    panel({ .rect = { 0.38f, 0.22f, 0.62f, 0.32f }, .bg = img::mei::mei_shoulder_gloom, .focus = Point { 0.2687f, 0.4669f }, .zoom = 2.4289f });
    ::kn::screen(screens::invitation::messenger("Мэй", { { "Мэй", "…" }, { "Мэй", "зачем ты так? мы же вместе" },
                                             { "Мэй", "ты мне не доверяешь?" }, { "Мэй", "дядя говорит, такой шанс раз в жизни" } }));
    co_await beat();
    panel({ .rect = { 0, 0.22f, 0.38f, 0.32f }, .bg = img::mei::mei_shoulder_gloom, .focus = { 0.5f, 0.48f }, .zoom = 2.2f });
    co_await papik.think("Раньше у неё не было дяди.", Point { 0.5f, 0.85f }, 0.86f);
    panel({ .rect = { 0, 0.54f, 1, 0.2f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.6f, 0.42f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Плюс два бакса. И урок бесплатно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.475f }, .width = 0.3f, .tailAt = Point { 0.525f, 0.5875f } });
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::invitation::kuni_door, .focus = { 0.62f, 0.3f } });
    co_await kuni(Say { .text = "красиво ты закрутил.", .at = Point { 0.85f, 0.1f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "пальцем над кнопкой завис — а сам знал, что не нажмёшь.", .at = Point { 0.8f, 0.675f }, .join = true, .width = 0.325f, .tailAt = Point { 0.84f, 0.15f } });
    co_await kuni(Say { .text = "гордись.", .at = Point { 0.2f, 0.8f }, .join = true, .tailAt = Point { 0.4f, 0.4875f } });
    co_return mei;
}

/// The FOMO after he refused (the author: «небольшая арка страха потери профита»): the days of +1% she keeps sending, the
/// night he counts what he «would have had» and his thumb hangs over «перевести»; Kuni takes the phone without a word
/// (jealous, she still says nothing about Mei); the morning the platform is gone. Blocked, Mei writes from a new account
/// (the epilogue: «ещё месяц писала с новых аккаунтов»); played along, her account vanishes with the platform («пропал
/// вместе с «платформой»»).
Scene<> meiItch(const Ledger& L, bool blocked) {
    const AString contact = blocked ? "mei.designs.sg2" : "Мэй";
    page(Transition::FADE);   // days pass

    // the days in one chat: the date lines say how long, the +1% says what
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::mei::phone_library_night, .focus = { 0.51f, 0.45f }, .zoom = 1.4f });
    // one day of it (Wednesday of week 1, docs/CALENDAR.md): the crash is Thursday 07:40, Nika's call that same Thursday evening
    screen(screens::invitation::messenger(contact, blocked ? std::vector<Notification> { { "Мэй", "не блокируй( просто смотри" }, screens::invitation::status("среда"), { "Мэй", "+1%" },
                                                                             { "Мэй", "+1%. а ты всё думаешь)" } }
                                                : std::vector<Notification> { screens::invitation::status("среда"), { "Мэй", "смотри) +1%" },
                                                                             { "Мэй", "а ты всё думаешь)" }, { "Мэй", "+1%. мы могли бы вместе(" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.15f });

    // he counts: his face left, the two thoughts in a column right of it (as on the offer's page)
    panel({ .rect = { 0, 0.3f, 1, 0.34f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Один процент от моих — сорок восемь тысяч. В день. Пока я сплю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.79f, 0.25f }, .width = 0.36f, .tailAt = Point { 0.57f, 0.32f } });
    co_await papik(Say { .text = "За неделю — триста сорок шесть. Я зачем-то посчитал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.75f }, .join = true, .width = 0.34f, .tailAt = Point { 0.5f, 0.55f } });   // to his face: into the first cloud its dots lay on its text

    // the hook and the button, close
    panel({ .rect = { 0.45f, 0.64f, 0.55f, 0.36f }, .bg = img::mei::phone_library_night, .focus = { 0.51f, 0.5f }, .zoom = 1.5f });
    screen(screens::invitation::messenger(contact, { { "Мэй", "последний день по старому курсу)" }, { "Мэй", "завтра вход от 10 000$" } }, "перевести"));
    co_await papik(Say { .text = "Один раз. Сто тысяч. Просто проверить.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.3f, 0.75f } });
    // she in the doorway with the tea: she has seen it
    panel({ .rect = { 0, 0.64f, 0.45f, 0.36f }, .bg = img::invitation::kuni_cold, .focus = { 0.5f, 0.35f }, .zoom = 1.2f, .ignoreValidationErrors = true });

    // her answer without words, the real Kuni's own pick (asked 2026-11-25, of three): the phone face down by the tea, her
    // head against him (she asked for his knee; the art has her kneeling at his arm, his hand on her head)
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::mei::mei_knee, .focus = { 0.5f, 0.5f } });
    sound("enter");
    co_await sfx("клац", Point { 0.14f, 0.42f });   // above the phone laid face down on the desk: on it, it hid the phone

    // the morning: the news and Mei gone
    panel({ .rect = { 0.55f, 0.38f, 0.45f, 0.28f }, .bg = img::mei::phone_library_day, .focus = { 0.52f, 0.45f }, .zoom = 1.5f });
    const Notification news { "Новости", "«Платформа» с 1% в день исчезла вместе с деньгами вкладчиков" };
    screen(screens::invitation::phone("07:40", blocked ? std::vector<Notification> { news, { "mei.designs.sg2", "пользователь не найден" },
                                                                        { "mei.designs.sg3", "привет) это Мэй. новая платформа, 2% в день" } }
                                            : std::vector<Notification> { news, { "Мэй", "пользователь не найден" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.84f, 0.9f });   // under the phone: at the top it covered the news
    panel({ .rect = { 0, 0.38f, 0.55f, 0.28f }, .bg = img::invitation::papik_face_home, .focus = { 0.32f, 0.4f }, .zoom = 1.7f });
    co_await papik(Say { .text = "Минус ноль рублей.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.2f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.35f } });
    co_await papik(Say { .text = blocked ? "Уже два процента. Растут, суки." : "Лучшая сделка в моей жизни.", .kind = BubbleKind::THOUGHT,
                         .at = Point { 0.2f, 0.74f }, .join = true, .width = 0.4f, .tailAt = Point { 0.55f, 0.7f } });   // to his chin, as above

    // her line, the real Kuni's own (asked 2026-11-25, her pick of three; one sentence and his «чё?» between them cut to fit
    // the row): the smile in the doorway by day
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::invitation::kuni_door, .focus = { 0.62f, 0.3f } });
    co_await kuni(Say { .text = "красиво ты закрутил.", .at = Point { 0.84f, 0.13f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "пальцем над кнопкой завис — а сам знал, что не нажмёшь.", .at = Point { 0.8f, 0.56f }, .join = true, .width = 0.28f, .tailAt = Point { 0.84f, 0.13f } });
    co_await kuni(Say { .text = "гордись.", .at = Point { 0.78f, 0.92f }, .join = true, .tailAt = Point { 0.8f, 0.56f } });
}

/// «Закинуть пять тысяч»: the transfer, the days of +1% up to Thursday, the tea, the crash (→ 💸).
Scene<> invested(const Ledger& L) {
    achievement(achievements::HODL);
    // the transfer gets its own beat: the button close with «тык», then the two of them (full-w8-I1 p15, both readers:
    // «перевод всех денег без тык, а публикация кода с тык»)
    page();
    // rubles into USDT on her platform: the epilogue's wallet says $0 (full-w6-I1 p15→p19, both readers: «₽ через дашборд, а потом
    // криптокошелёк и доллары?»)
    panel({ .rect = { 0, 0, 1, 0.22f }, .bg = img::mei::mei_shoulder, .focus = MEI_CHAT, .zoom = MEI_CHAT_STRIP_ZOOM });
    screen(screens::invitation::messenger("платформа", { screens::invitation::status("пополнение: 5 000 USDT"), screens::invitation::status("всё, что на бирже") }, "перевести"));
    sound("enter");
    co_await sfx("тык", Point { 0.12f, 0.85f });   // under the «перевести» button, off his face and the lines above it
    panel({ .rect = { 0, 0.22f, 1, 0.26f }, .bg = img::mei::mei_shoulder, .focus = { 0.6226f, 0.3918f }, .zoom = 1.3249f });
    // her part in «давай. вместе» (QA w7 #17, the author: «да, добавь»). Not a warning: she keeps silent about Mei out of
    // jealousy, the trap is his (QA). No party promise in it: nobody was asked «с кем» before Mei. The real Kuni's own
    // lines (kuni_lines K3, asked 2026-12-03, her pick of three), two breaths of one whisper
    co_await kuni(Say { .text = "…я просто экран. она — проценты.",
                        .kind = BubbleKind::WHISPER, .at = Point { 0.75f, 0.35f }, .width = 0.22f, .tailAt = Point { 0.5875f, 0.425f } });
    co_await kuni(Say { .text = "понятно.", .kind = BubbleKind::WHISPER, .at = Point { 0.75f, 0.775f }, .join = true, .tailAt = Point { 0.75f, 0.4f } });
    // the screen says «ураа» and +1%: the box only says how long (a box quoting the screen read twice, full-w8-I1 p15)
    panel({ .rect = { 0, 0.48f, 1, 0.2f }, .bg = img::mei::mei_shoulder, .focus = MEI_CHAT, .zoom = MEI_CHAT_STRIP_ZOOM });
    screen(screens::invitation::messenger("Мэй", { screens::invitation::status("на платформу: выполнено"), { "Мэй", "ураа!! я так рада)" }, screens::invitation::status("баланс: +1%"),
                                        screens::invitation::status("баланс: +1%"), screens::invitation::status("баланс: +1%") }));
    co_await beat();
    // a day of those: daylight between the two nights, the box says how long («неделя монтажом» named a montage the art
    // doesn't draw, full-w5-I1 p15). Up to Thursday: the crash is Thursday morning, the 💸 evening is that Thursday
    // (EpilogueOnePercent.cpp), Barsuk's Friday the next day
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::invitation::papik_face_home, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await narrate("Так — каждый день. До четверга.", Point { 0.84f, 0.1f }, 0.26f);   // top right, read first: in the strip above it lay on his face (FaceZone)
    co_await papik(Say { .text = "Работает. Ну вот. Работает же. Она не обманула. Она вложила со мной.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.65f }, .width = 0.34f, .tailAt = Point { 0.4375f, 0.725f } });
    // the tea, then the crash on the same page: the next morning
    page(Transition::FADE);   // time passes: Wednesday night, the night before the crash
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::invitation::kuni_cold, .focus = { 0.5f, 0.3f }, .zoom = 1.2f });
    co_await narrate("Куня ставит чай рядом с ноутбуком.", Point { 0.82f, 0.12f }, 0.3f);
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::mei::tea_unstirred, .focus = { 0.5f, 0.5f } });   // the tea itself (wave o)
    co_await narrate("Две ложки. Не размешано. И уходит.", Point { 0.2f, 0.85f }, 0.3f);
    // the crash on a page of its own, after the black: the next morning (author 2026-12-01: there was no transition)
    page(Transition::FADE);
    co_await platformDown(L);
}

}   // namespace

Scene<beforeparty::mei::Mei> c7Mei(Ledger& L, const meeting::chats::Result& ch3, bool tips, bool gift) {
    using T = Thresholds;
    music("daily");   // the same calm music as in the whole route: she never changes her tone
    page(Transition::FADE);   // time passes (w15: поздно вечером, часы спустя)

    KN_IF(L.bonds.papikBondToMei >= T::meiInvest) {
        auto mei = co_await hooked(L, tips);
        if (std::holds_alternative<beforeparty::mei::MeiInvest>(mei)) {
            achievement(achievements::HODL);
            co_await invested(L);
        } else {
            co_await mirror();
        }
        if (gift) co_await perfumeLeft();
        co_return mei;
    }

    // off her route: she asks once, he plays along or blocks. The two of them at the laptop, then the chat itself close:
    // on the wide shot the scam was a few pixels high, and it is the key to it (full-w8-G p14, both readers)
    const auto& shoulder = img::mei::mei_shoulder;
    panel({ .rect = { 0, 0, 1, 0.2f }, .bg = shoulder, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    sound("buzz");
    // «Мэй пишет, и она впервые просит»: two «она», Kuni's or Mei's (full-w8-I1 p14)
    co_await narrate("Поздно вечером пишет Мэй. Впервые просит. Легко, будто зовёт в кино.", Point { 0.22f, 0.5f }, 0.38f);   // over the shelves left of him: not on her face (FaceZoneTest)
    panel({ .rect = { 0, 0.2f, 1, 0.19f }, .bg = shoulder, .focus = MEI_CHAT, .zoom = MEI_CHAT_STRIP_ZOOM });
    // he gave her tickers in chapter 8: she picks it up, the seed comes back as the hook
    screen(screens::invitation::messenger("Мэй", { { "Мэй", tips ? "ой, слушай! ты ж мне с шортом подсказал) давай вместе вложим? я уже вложила, смотри скрин"
                                                      : "ой, слушай! давай вместе вложим? я уже вложила, смотри скрин" },
                                        { "Мэй", "там 1% в день, и вывод в любой момент" },
                                        { "Мэй", "давай вместе, а? будет наш общий)" } }));
    co_await beat();
    // her silence on her panel, his thoughts on his: readers took the thoughts on her close-up for hers (2026-11-13)
    // gloom on her: jealous and silent, and nothing on her said it (full-w7-H p14)
    panel({ .rect = { 0, 0.39f, 1, 0.2f }, .bg = img::mei::kuni_cold_gloom_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
    co_await narrate("Куня читает через плечо. Не говорит ничего. Совсем.");   // no tail in the close-up: «хвост неподвижен» named what is not drawn (full-w5-G p14)
    // late evening by the fire: his face to the left of the panel, his long thoughts beside it on the right (full-w6-G p14)
    panel({ .rect = { 0, 0.59f, 1, 0.41f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Пункт десять: «не спрашивает, сколько я зарабатываю». Не спрашивала. Предложила заработать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.79f, 0.25f }, .width = 0.4f, .tailAt = Point { 0.4f, 0.4f } });   // right and up, off his right brow (w32 e p54)
    co_await papik(Say { .text = "Месяц молчала. Теперь пишет. Значит, правда хочет вместе?", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.82f }, .width = 0.38f, .tailAt = Point { 0.4f, 0.45f } });   // narrower, right of his jaw, clearly under the first one (w13 e)

    auto mei = co_await choose<beforeparty::mei::Mei>(L, {
        { .text = "«а как вывести? покажи сайт» (подыграть и слить)", .pick = beforeparty::mei::MeiPlay {} },
        { .text = "(заблокировать)", .pick = beforeparty::mei::MeiBlock {} },
    });

    page();
    if (std::holds_alternative<beforeparty::mei::MeiPlay>(mei)) {
        // his own message on its own frame: in the chat it scrolled off and «Мэй путается» answered nothing we saw (wave w1 G#11)
        // the chat close, full width (full-w8-G p15, both readers: on the wide shots the scam was a few pixels high); his
        // message with the box beside it, then her answer with «дядя», then his gloom as it lands
        panel({ .rect = { 0, 0, 1, 0.2f }, .bg = img::mei::mei_shoulder, .focus = MEI_CHAT, .zoom = MEI_CHAT_STRIP_ZOOM });
        screen(screens::invitation::messenger("Мэй", { mine("а как вывести? покажи сайт"), screens::invitation::status("Мэй печатает…") }));
        co_await beat();   // his message is on the screen; a box repeating it word for word went (full-w8-H p15, both readers)
        panel({ .rect = { 0.38f, 0.2f, 0.62f, 0.32f }, .bg = img::mei::mei_shoulder_gloom, .focus = MEI_CHAT, .zoom = MEI_CHAT_ZOOM });
        screen(screens::invitation::messenger("Мэй", { { "Мэй", "…" }, { "Мэй", "зачем тебе выводить? мы же вместе" },
                                            { "Мэй", "ты мне не доверяешь?" }, { "Мэй", "вывод только через 90 дней, дядя так сказал" } }));
        co_await beat();
        // gloom on him as «дядя» lands (full-w7-G p15, both readers: no feeling on his face when she gives herself away)
        panel({ .rect = { 0, 0.2f, 0.38f, 0.32f }, .bg = img::mei::mei_shoulder_gloom, .focus = { 0.5f, 0.48f }, .zoom = 2.2f });   // his gloomy face
        // short, under his chin: the long box lay on his face and ran into the row below (FaceZone, BubbleCrowd OVERLAP
        // after full-w8-G); the screen beside it already shows the «дядя»
        co_await narrate("Мэй путается. Раньше у неё не было дяди.", Point { 0.5f, 0.8f }, 0.86f);   // up: the four English lines ran into the row below (layout pass 1)
        panel({ .rect = { 0, 0.52f, 1, 0.18f }, .bg = img::invitation::kuni_cold, .focus = { 0.5f, 0.3f }, .zoom = 1.2f });   // no screenshot to Barsuk: nobody hints her to the reader (author 2026-12-01)
        co_await narrate("Куня смотрит на него. Наконец выдыхает.", Point { 0.2f, 0.5f }, 0.3f);   // on the shelves left of her
        // the row in two frames, his line on the right one (read first), her answer on the left one: in one frame he sits
        // left of her and her answer below his stood right of it, a staircase read backwards (w28 e p56, passed zone). Each
        // frame keeps both of them, cropped on who speaks (w2 G#3, H#5, I#5: the lines were swapped once)
        const auto shoulder = img::mei::mei_shoulder;
        panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = shoulder, .focus = { 0.45f, 0.4f }, .zoom = 1.8f });   // taller: in 0.26 both clouds ran out of the row
        co_await papik(Say { .text = "я не вывожу. я смотрю, куда выведет.", .at = Point { 0.27f, 0.36f }, .width = 0.5f, .tailAt = Point { 0.6f, 0.55f } });   // on the shelves left of his head
        panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = shoulder, .focus = { 0.7f, 0.4f }, .zoom = 1.8f });
        co_await kuni(Say { .text = "это одно и то же. но звучит красивее. горжусь тобой.)", .at = Point { 0.75f, 0.5f }, .width = 0.5f, .tailAt = Point { 0.47f, 0.4f } });   // on the window right of her face
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::mei::mei_shoulder_gloom, .focus = { 0.3f, 0.45f } });
        screen(screens::invitation::messenger("Мэй", { { "Мэй", "давай вместе, а?" }, screens::invitation::status("пользователь заблокирован") }));
        co_await narrate("Он блокирует. Без слов. Рука задерживается на экране на секунду дольше, чем нужно.", Point { 0.22f, 0.15f }, 0.36f);   // over the shelves above the chat: auto-placed on the right it covered Kuni (layout pass 1)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::kuni_cold, .focus = { 0.5f, 0.3f }, .zoom = 1.5f });
        co_await kuni(Say { .text = "а чё не поржал сначала?", .at = Point { 0.831f, 0.107f }, .tailAt = Point { 0.5f, 0.07f } });
        co_await papik(Say { .text = "не успел", .at = Point { 0.118f, 0.081f }, .tailAt = Point { 0.118f, -0.05f } });
        co_await kuni(Say { .text = "жаль. я бы поржала.)", .at = Point { 0.144f, 0.271f }, .tailAt = Point { 0.5f, 0.07f } });
    }
    co_await meiItch(L, std::holds_alternative<beforeparty::mei::MeiBlock>(mei));
    co_await mirror();
    if (gift) co_await perfumeLeft();
    co_return mei;
}

}   // namespace story

KN_SANDBOX(c7_mei_play) {
    story::Ledger L;
    L.bonds.papikBondToMei = 2;
    co_await story::c7Mei(L, story::meeting::chats::Result {}, false, true);
}

/// Her route: choice 0 «закинуть пять тысяч» (→ 💸), 1 «вывести всё».
KN_SANDBOX(c7_mei_invest) {
    story::Ledger L;
    L.bonds.papikBondToMei = 5;
    co_await story::c7Mei(L, story::meeting::chats::Result {}, true, true);
}

KN_SANDBOX(c7_mei_block) {
    story::Ledger L;
    L.bonds.papikBondToMei = 2;
    co_await story::c7Mei(L, story::meeting::chats::Result {}, false, false);
}
