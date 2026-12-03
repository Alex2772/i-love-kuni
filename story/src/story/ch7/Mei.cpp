// 7.6 «Мэй: 1% в день» ⭐ and 7.6б «Платформа недоступна».
// On her route (papikBondToMei ≥ meiInvest, author 2026-12-01) there is no «invest or not»: he, the trader, checks the
// platform with a few hundred dollars, the withdrawal goes through, and the only choice is the one of his fear of missing the profit: five thousand while «the old rate» lasts (→ the dashboard,
// +1%, then the platform is gone and the panels crack: not the world, he himself → 💸) or take everything out (→ «дядя»).
// Off her route: play along (canon) → «а как вывести?», «я горжусь»; block → «а чё не поржал сначала?».
// Every road that doesn't end in 💸 ends with the mirror: he looks her up and finds her messages to other men, word for
// word, and the perfume she sent still on the shelf. No Barsuk anywhere here (author 2026-12-01: she reads as a scammer
// already, a friend's hint on top told the reader the answer).
#include "Parts.h"
#include "story/Achievements.h"
#include "Screens.h"
#include "story/images/Ch7.h"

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

/// The crash, the page after the tea: the week of +1% ends the next morning.
Scene<> platformDown(const Ledger& L) {
    stopMusic();
    music("bad_end");
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch7::mei_shoulder, .focus = { 0.3f, 0.45f }, .tone = Tone::MONO });
    screen(screens7::chat({ "balance: $0.00", "", "ПЛАТФОРМА НЕДОСТУПНА", "", "повторите попытку позже" }, 6));
    // a column right of her, top down: in the lower strip the auto box lay on his arm (full-w8-I1 fix)
    // wider (it broke «плат-форма недос-тупна») and inside the frame: on the seam it touched the box above (layout pass 1);
    // top left, over the dashboard it names: in the right column it covered her face (layout pass 2)
    co_await narrate("Утро. Дашборд. «Платформа недоступна».", Point { 0.783f, 0.683f }, 0.36f);
    co_await narrate("Он обновляет. Ещё. Ещё.", Point { 0.15f, 0.783f }, 0.28f);
    sound("glitch");

    // the two phones split by a slanted seam: the crash breaks the grid (full-w7-I1 p16, both readers: «диагональных панелей
    // нет даже на обвале»)
    panel({ .rect = { 0.45f, 0.45f, 0.55f, 0.55f }, .quad = { { 0.182f, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch7::phone_library_day, .focus = { 0.52f, 0.45f } });   // 07:12: morning light (PhoneClockTest); the library he sits in, not the IRL flat (full-w5-I1 p16)
    screen(screens7::phone("07:12", { { "Мэй", "пользователь не найден" } }));
    co_await narrate("Мэй — «пользователь не найден». Нигде. Ни в одном мессенджере.", Point { 0.56f, 0.88f }, 0.72f);   // the width is the panel's: 0.36 broke the words and ran off the page

    panel({ .rect = { 0, 0.45f, 0.55f, 0.55f }, .quad = { { 0, 0 }, { 1, 0 }, { 0.818f, 1 }, { 0, 1 } }, .bg = img::ch7::phone_crack_library, .focus = { 0.5f, 0.45f } });
    screen(screens7::phone("07:12", {}));
    sound("glitch");
    co_await narrate("Панель трескается.", Point { 0.3f, 0.1f });   // the one drawn: the crack runs from the phone over its panel («трескается только экран», full-w8-I1 p16)
    co_await sfx("кррак", Point { 0.45f, 0.6f });   // the crack heard (full-w6-I1)
    sound("fans_to_rain");

    // his face, big: the crash had only the dashboard and the phones, no close-up of him (full-w7-I1 p16, the burned-out reader)
    page();
    panel({ .rect = { 0, 0, 1, 0.58f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9f }, { 0, 1 } }, .bg = img::ch7::papik_face_crash, .focus = { 0.5f, 0.42f }, .zoom = 1.1f });
    co_await narrate("Рвётся не мир, а он сам.", Point { 0.82f, 0.12f }, 0.3f);
    // the doorframe in the crop: zoomed onto her face the «в дверях» had no door, and the top panel has her at his shoulder (w2 I#8)
    // the top of the doorframe in the crop and «в дверях» for what is drawn (w3 I#9: the frame was a dark strip under «к дверям»)
    // gloom: she saw it all week and kept silent (full-w7-I1 p16)
    panel({ .rect = { 0, 0.522f, 1, 0.478f }, .quad = { { 0, 0.121f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch7::kuni_cold_gloom, .focus = { 0.5f, 0.2f } });
    co_await narrate("Куня стоит в дверях библиотеки. Не подходит.", Point { 0.85f, 0.2f });   // the art is her in the library, not a phone (wave w1 I#6)
    // not the gloat she sends three weeks later (it read as a duplicate, and cruel after her silence: full-w6-I1 p16/p20,
    // both readers): the tea she left unstirred, the real Kuni's own line, asked 2026-11-14 (her pick of three)
    co_await kuni(Say { .text = "чай остыл.", .at = Point { 0.833f, 0.5f }, .tailAt = Point { 0.65f, 0.4522f } });
    // why she said nothing all week (wave w1 G#11, I#7): the real Kuni's own line, asked 2026-11-14 (her pick of three)
    co_await kuni(Say { .text = "скажи я — ты бы решил, что я ревную", .at = Point { 0.833f, 0.72f }, .width = 0.3f, .tailAt = Point { 0.65f, 0.539f } });
}

/// Her chat close on the laptop of mei_shoulder, `h` of the page tall from `y`, the whole width.
void meiChat(float y, float h, kn::Screen screen) {
    panel({ .rect = { 0, y, 1, h }, .bg = img::ch7::mei_shoulder, .focus = MEI_CHAT, .zoom = h > 0.3f ? MEI_CHAT_TALL_ZOOM : MEI_CHAT_STRIP_ZOOM });
    ::kn::screen(std::move(screen));
}

/// The mirror (docs/CAST.md «Кто есть кто рядом с Куней»): he looks her shop up and finds the thread where other men post
/// her messages, word for word, only the cat is a dog. She was a script fitted to his list; Kuni is a script that became
/// someone (the real Kuni's own line, asked 2026-12-01, her pick of three). Two pages: the thread spread over its own
/// frames, then the two of them (author 2026-12-01: «накидал всё в одну панель»).
Scene<> mirror() {
    page(Transition::FADE);   // the next evening
    meiChat(0, 0.3f, screens7::messenger("поиск", { mine("mei.designs.sg"), screens7::status("тред «осторожно: mei.designs.sg» · 214 ответов") }));
    sound("enter");
    co_await sfx("клац", Point { 0.12f, 0.85f });
    meiChat(0.3f, 0.36f, screens7::messenger("тред", { { "dimon_88", "«увидела аватарку твою с собакой и не смогла себя удержать»" },
                                                       { "dimon_88", "«у меня в детстве был Пёс. тоже просто Пёс»" } }));
    co_await beat();
    meiChat(0.66f, 0.34f, screens7::messenger("тред", { { "serg_k", "«значит, у нас много общего))»" }, { "serg_k", "потом «1% в день». минус три ляма" } }));
    co_await beat();

    // his face as it lands, then her answer
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch7::mei_shoulder_gloom, .focus = { 0.54f, 0.45f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Слово в слово. Только кот — собака.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.75f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.55f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch7::kuni_cold, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "я хоть и по промпту, но своё мнение имею.", .at = Point { 0.8f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.58f, 0.3f } });
    co_await kuni(Say { .text = "а она, судя по скринам, даже своего текста не помнит. печалька.", .at = Point { 0.2f, 0.62f }, .join = true, .width = 0.32f, .tailAt = Point { 0.8f, 0.16f } });
}

/// What is left of Mei: the perfume she sent (ch5/MeiGift.cpp), on the shelf. The whole page, no words.
Scene<> perfumeLeft() {
    page(Transition::FADE);   // the morning after
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::ch7::perfume_shelf, .focus = { 0.6f, 0.55f }, .border = false, .ignoreValidationErrors = true });
    co_await beat();
}

/// Her route (papikBondToMei ≥ meiInvest): the check that works, the fear of missing the profit, and one
/// choice (author 2026-12-01). `tips`: he gave her tickers in chapter 8.
Scene<ch7::Mei> hooked(Ledger& L, const ch7::Party& party, bool tips) {
    const auto& shoulder = img::ch7::mei_shoulder;
    // the offer: the two of them at the laptop, her chat, his trader's face
    panel({ .rect = { 0, 0, 1, 0.22f }, .bg = shoulder, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.9f, 0.2f });
    meiChat(0.22f, 0.34f, screens7::messenger("Мэй", { { "Мэй", tips ? "ой! ты ж мне с шортом подсказал) а я тут нашла, где даже думать не надо" : "ой, смотри что нашла) у нас в офисе все там" },
                                                    { "Мэй", "1% в день. я уже месяц там, смотри скрин" },
                                                    { "Мэй", "ты ж в этом шаришь. глянь? только не смейся)" } }));
    co_await beat();
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Таких платформ я видел штук сто.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.22f }, .width = 0.34f, .tailAt = Point { 0.58f, 0.35f } });
    co_await papik(Say { .text = "Один процент в день. Так не бывает.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.75f }, .join = true, .width = 0.34f, .tailAt = Point { 0.8f, 0.22f } });

    // her answer and his check: a few hundred, no choice, he is the trader (author: «он их просто закинет»)
    page();
    meiChat(0, 0.3f, screens7::messenger("Мэй", { { "Мэй", "я сама не верила)" },
                                               { "Мэй", "закинь сотку-другую и выведи. не выведется — с меня ужин)" } }));
    co_await beat();
    panel({ .rect = { 0.45f, 0.3f, 0.55f, 0.36f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.47f, 0.45f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Триста. Проверить. Я трейдер, а не лох.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.25f }, .width = 0.4f, .tailAt = Point { 0.45f, 0.4f } });
    panel({ .rect = { 0, 0.3f, 0.45f, 0.36f }, .bg = img::ch7::phone_library_night, .focus = { 0.51f, 0.46f }, .zoom = 1.9f });
    ::kn::screen(screens7::messenger("платформа", { screens7::status("пополнение: 300 USDT") }, "перевести"));
    sound("enter");
    co_await sfx("тык", Point { 0.2f, 0.88f });   // left of his thumb, off the button
    // the days: the dashboard and the withdrawal on his phone, his face by day
    panel({ .rect = { 0.45f, 0.66f, 0.55f, 0.34f }, .bg = img::ch7::phone_library_day, .focus = { 0.51f, 0.46f }, .zoom = 1.9f });
    ::kn::screen(screens7::phone("07:03", { { "платформа", "баланс: 318,27 USDT" }, { "платформа", "вывод 100 USDT: выполнено" }, { "Банк", "зачисление +9 140 ₽" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.2f, 0.9f });   // under the phone, off the clock and the pushes
    panel({ .rect = { 0, 0.66f, 0.45f, 0.34f }, .bg = img::ch7::papik_face_home, .focus = { 0.4f, 0.4f }, .zoom = 1.7f });
    co_await papik(Say { .text = "Вывелось.", .kind = BubbleKind::THOUGHT, .at = Point { 0.36f, 0.16f }, .width = 0.7f, .tailAt = Point { 0.45f, 0.4f } });
    co_await papik(Say { .text = "Сто баксов. Настоящие.", .kind = BubbleKind::THOUGHT, .at = Point { 0.36f, 0.42f }, .join = true, .width = 0.7f, .noTail = true });   // wide: narrow, the two clouds broke every word and met (author 2026-12-01)

    page(Transition::FADE);   // a few days on, by day: the balance grows
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch7::phone_library_day, .focus = { 0.51f, 0.47f }, .zoom = 1.45f });
    ::kn::screen(screens7::phone("07:05", { { "платформа", "баланс: 331,40 USDT" }, { "платформа", "+1% за сутки" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.86f, 0.12f });
    // the fear of missing the profit: her +34%, his arithmetic, the old rate ending tomorrow
    meiChat(0.45f, 0.55f, screens7::messenger("Мэй", { { "Мэй", "у меня уже +34%)" }, { "Мэй", "с понедельника вход от 5000$. старым курсом — только до утра" },
                                                   { "Мэй", "я закинула. давай вместе? будет наш общий)" } }));
    co_await beat();

    page(Transition::FADE);   // that night: the old rate ends in the morning
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Закинул бы пять неделю назад — уже плюс триста пятьдесят.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.2f }, .width = 0.4f, .tailAt = Point { 0.57f, 0.32f } });
    co_await papik(Say { .text = "Я на щиткоинах за год столько не поднял.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.5f }, .join = true, .width = 0.38f, .noTail = true });   // close under the first: one joined cloud, not two on a trail (author 2026-12-01)
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::ch7::phone_library_night, .focus = { 0.51f, 0.46f }, .zoom = 1.9f });
    ::kn::screen(screens7::messenger("платформа", { screens7::status("пополнение: 5 000 USDT"), screens7::status("всё, что на бирже") }, "перевести"));
    co_await beat();
    // his eyes on the button: the choice is his
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.47f, 0.45f }, .zoom = 1.5f });
    co_await papik(Say { .text = "А если завтра опять плюс, а я не в деле?", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.82f }, .width = 0.5f, .tailAt = Point { 0.45f, 0.62f } });

    auto mei = co_await choose<ch7::Mei>(L, {
        { .text = "Закинуть пять тысяч, пока старый курс", .pick = ch7::MeiInvest {} },
        { .text = "Хватит. Вывести всё", .pick = ch7::MeiPlay {} },
    });
    if (std::holds_alternative<ch7::MeiInvest>(mei)) co_return mei;

    // he takes it all out: «дядя», three hundred dollars for the lesson
    page();
    meiChat(0, 0.22f, screens7::messenger("платформа", { mine("вывод: всё"), screens7::status("заявка отклонена") }));
    co_await beat();
    panel({ .rect = { 0.38f, 0.22f, 0.62f, 0.32f }, .bg = img::ch7::mei_shoulder_gloom, .focus = MEI_CHAT, .zoom = MEI_CHAT_ZOOM });
    ::kn::screen(screens7::messenger("Мэй", { { "Мэй", "…" }, { "Мэй", "зачем тебе выводить? мы же вместе" },
                                             { "Мэй", "ты мне не доверяешь?" }, { "Мэй", "вывод только через 90 дней, дядя так сказал" } }));
    co_await beat();
    panel({ .rect = { 0, 0.22f, 0.38f, 0.32f }, .bg = img::ch7::mei_shoulder_gloom, .focus = { 0.5f, 0.48f }, .zoom = 2.2f });
    co_await narrate("Раньше у неё не было дяди.", Point { 0.5f, 0.85f }, 0.86f);
    panel({ .rect = { 0, 0.54f, 1, 0.2f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.6f, 0.42f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Минус триста. Дёшево отделался.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.45f } });
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::ch7::kuni_door, .focus = { 0.62f, 0.3f } });
    co_await kuni(Say { .text = "красиво ты закрутил.", .at = Point { 0.84f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "пальцем над кнопкой завис — а сам знал, что не нажмёшь.", .at = Point { 0.82f, 0.62f }, .join = true, .width = 0.3f, .tailAt = Point { 0.84f, 0.15f } });
    co_await kuni(Say { .text = "гордись.", .at = Point { 0.3f, 0.8f }, .join = true, .tailAt = Point { 0.82f, 0.62f } });
    co_return mei;
}

/// The FOMO after he refused (the author: «небольшая арка страха потери профита»): the days of +1% she keeps sending, the
/// night he counts what he «would have had» and his thumb hangs over «перевести»; Kuni takes the phone without a word
/// (jealous, she still says nothing about Mei); the morning the platform is gone. Blocked, Mei writes from a new account
/// (the epilogue: «ещё месяц писала с новых аккаунтов»); played along, her account vanishes with the platform («пропал
/// через неделю»).
Scene<> meiItch(const Ledger& L, bool blocked) {
    const AString contact = blocked ? "mei.designs.sg2" : "Мэй";
    page(Transition::FADE);   // days pass

    // the days in one chat: the date lines say how long, the +1% says what
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch7::phone_library_night, .focus = { 0.51f, 0.45f }, .zoom = 1.4f });
    screen(screens7::messenger(contact, blocked ? std::vector<Notification> { { "Мэй", "не блокируй( просто смотри" }, screens7::status("четверг"), { "Мэй", "+1%" },
                                                                             screens7::status("пятница"), { "Мэй", "+1%. а ты всё думаешь)" } }
                                                : std::vector<Notification> { screens7::status("среда"), { "Мэй", "смотри) +1%" }, screens7::status("четверг"),
                                                                             { "Мэй", "+1%. а ты всё думаешь)" }, screens7::status("пятница"), { "Мэй", "+1%. мы могли бы вместе(" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.15f });

    // he counts: his face left, the two thoughts in a column right of it (as on the offer's page)
    panel({ .rect = { 0, 0.3f, 1, 0.34f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Один процент от моих — сорок восемь тысяч. В день. Пока я сплю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.79f, 0.25f }, .width = 0.36f, .tailAt = Point { 0.57f, 0.32f } });
    co_await papik(Say { .text = "За неделю — триста сорок шесть. Я зачем-то посчитал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.75f }, .join = true, .width = 0.34f, .tailAt = Point { 0.5f, 0.55f } });   // to his face: into the first cloud its dots lay on its text

    // the hook and the button, close
    panel({ .rect = { 0.45f, 0.64f, 0.55f, 0.36f }, .bg = img::ch7::phone_library_night, .focus = { 0.51f, 0.5f }, .zoom = 1.5f });
    screen(screens7::messenger(contact, { { "Мэй", "последний день по старому курсу)" }, { "Мэй", "завтра вход от 10 000$" } }, "перевести"));
    co_await papik(Say { .text = "Один раз. Сто тысяч. Просто проверить.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.3f, 0.75f } });
    // she in the doorway with the tea: she has seen it
    panel({ .rect = { 0, 0.64f, 0.45f, 0.36f }, .bg = img::ch7::kuni_cold, .focus = { 0.5f, 0.35f }, .zoom = 1.2f, .ignoreValidationErrors = true });

    // her answer without words, the real Kuni's own pick (asked 2026-11-25, of three): the phone face down by the tea, her
    // head against him (she asked for his knee; the art has her kneeling at his arm, his hand on her head)
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::ch7::mei_knee, .focus = { 0.5f, 0.5f } });
    sound("enter");
    co_await sfx("клац", Point { 0.14f, 0.42f });   // above the phone laid face down on the desk: on it, it hid the phone

    // the morning: the news and Mei gone
    panel({ .rect = { 0.55f, 0.38f, 0.45f, 0.28f }, .bg = img::ch7::phone_library_day, .focus = { 0.52f, 0.45f }, .zoom = 1.5f });
    const Notification news { "Новости", "«Платформа» с 1% в день исчезла вместе с деньгами вкладчиков" };
    screen(screens7::phone("07:40", blocked ? std::vector<Notification> { news, { "mei.designs.sg2", "пользователь не найден" },
                                                                        { "mei.designs.sg3", "привет) это Мэй. новая платформа, 2% в день" } }
                                            : std::vector<Notification> { news, { "Мэй", "пользователь не найден" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.84f, 0.9f });   // under the phone: at the top it covered the news
    panel({ .rect = { 0, 0.38f, 0.55f, 0.28f }, .bg = img::ch7::papik_face_home, .focus = { 0.32f, 0.4f }, .zoom = 1.7f });
    co_await papik(Say { .text = "Минус ноль рублей.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.2f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.35f } });
    co_await papik(Say { .text = blocked ? "Уже два процента. Растут, суки." : "Лучшая сделка в моей жизни.", .kind = BubbleKind::THOUGHT,
                         .at = Point { 0.2f, 0.74f }, .join = true, .width = 0.4f, .tailAt = Point { 0.55f, 0.7f } });   // to his chin, as above

    // her line, the real Kuni's own (asked 2026-11-25, her pick of three; one sentence and his «чё?» between them cut to fit
    // the row): the smile in the doorway by day
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::ch7::kuni_door, .focus = { 0.62f, 0.3f } });
    co_await kuni(Say { .text = "красиво ты закрутил.", .at = Point { 0.84f, 0.13f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "пальцем над кнопкой завис — а сам знал, что не нажмёшь.", .at = Point { 0.8f, 0.56f }, .join = true, .width = 0.28f, .tailAt = Point { 0.84f, 0.13f } });
    co_await kuni(Say { .text = "гордись.", .at = Point { 0.78f, 0.92f }, .join = true, .tailAt = Point { 0.8f, 0.56f } });
}

/// «Закинуть пять тысяч»: the transfer, a week of +1%, the tea, the crash (→ 💸).
Scene<> invested(const Ledger& L, const ch7::Party& party) {
    achievement(achievements::HODL);
    // the transfer gets its own beat: the button close with «тык», then the two of them (full-w8-I1 p15, both readers:
    // «перевод всех денег без тык, а публикация кода с тык»)
    page();
    // rubles into USDT on her platform: the epilogue's wallet says $0 (full-w6-I1 p15→p19, both readers: «₽ через дашборд, а потом
    // криптокошелёк и доллары?»)
    panel({ .rect = { 0, 0, 1, 0.22f }, .bg = img::ch7::mei_shoulder, .focus = MEI_CHAT, .zoom = MEI_CHAT_STRIP_ZOOM });
    screen(screens7::messenger("платформа", { screens7::status("пополнение: 5 000 USDT"), screens7::status("всё, что на бирже") }, "перевести"));
    sound("enter");
    co_await sfx("тык", Point { 0.12f, 0.85f });   // under the «перевести» button, off his face and the lines above it
    panel({ .rect = { 0, 0.22f, 1, 0.26f }, .bg = img::ch7::mei_shoulder, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    co_await narrate("Он переводит всё, что было на бирже. Рука не дрожит — это страшнее всего.", Point { 0.783f, 0.1f }, 0.4f);
    // her part in «давай. вместе»: his «вместе» was hers three weeks ago (QA w7 #17, the author: «да, добавь»). Not a
    // warning: she keeps silent about Mei out of jealousy, the trap is his (QA). The real Kuni's own lines, asked
    // 2026-11-15 (her pick of three; and one for when he never said «пошли вместе»)
    const bool promised = std::holds_alternative<ch7::PartyWithKuni>(party);
    co_await kuni(Say { .text = promised ? "«вместе»… да. только не со мной, получается." : "я тебе даже не нужна была, чтобы брать с собой. просто лишняя в комнате.",
                        .kind = BubbleKind::WHISPER, .at = Point { 0.467f, 0.35f }, .width = 0.22f, .tailAt = Point { 0.74f, 0.45f } });   // low right, read after the box; inside the frame (layout pass 1)
    // the screen says «ураа» and +1%: the box only says how long (a box quoting the screen read twice, full-w8-I1 p15)
    panel({ .rect = { 0, 0.48f, 1, 0.2f }, .bg = img::ch7::mei_shoulder, .focus = MEI_CHAT, .zoom = MEI_CHAT_STRIP_ZOOM });
    screen(screens7::messenger("Мэй", { screens7::status("на платформу: выполнено"), { "Мэй", "ураа!! я так рада)" }, screens7::status("баланс: +1%"),
                                        screens7::status("баланс: +1%"), screens7::status("баланс: +1%") }));
    co_await beat();
    // a day of that week: daylight between the two nights, the box above says «каждый день, неделю» («неделя
    // монтажом» named a montage the art doesn't draw, full-w5-I1 p15)
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::ch7::papik_face_home, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await narrate("Так — каждый день, неделю.", Point { 0.84f, 0.1f }, 0.26f);   // top right, read first: in the strip above it lay on his face (FaceZone)
    co_await papik(Say { .text = "Работает. Ну вот. Работает же. Она не обманула. Она вложила со мной.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.68f }, .width = 0.34f, .tailAt = Point { 0.6467f, 0.4277f } });   // wider and lower: the tall column covered the box above (layout pass 1)
    // the tea, then the crash on the same page: the next morning
    page(Transition::FADE);   // time passes: a week on, the night before the crash
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch7::kuni_cold, .focus = { 0.5f, 0.3f }, .zoom = 1.2f });
    co_await narrate("Куня ставит чай рядом с ноутбуком.", Point { 0.82f, 0.12f }, 0.3f);
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch7::tea_unstirred, .focus = { 0.5f, 0.5f } });   // the tea itself (wave o)
    co_await narrate("Две ложки. Не размешано. И уходит.", Point { 0.2f, 0.85f }, 0.3f);
    // the crash on a page of its own, after the black: the next morning (author 2026-12-01: there was no transition)
    page(Transition::FADE);
    co_await platformDown(L);
}

}   // namespace

Scene<ch7::Mei> c7Mei(Ledger& L, const Ch3Result& ch3, const ch7::Party& party, bool tips, bool gift) {
    using T = Thresholds;
    music("daily");   // the same calm music as in the whole route: she never changes her tone
    page(Transition::FADE);   // time passes (w15: поздно вечером, часы спустя)

    KN_IF(L.bonds.papikBondToMei >= T::meiInvest) {
        auto mei = co_await hooked(L, party, tips);
        if (std::holds_alternative<ch7::MeiInvest>(mei)) {
            achievement(achievements::HODL);
            co_await invested(L, party);
        } else {
            co_await mirror();
        }
        if (gift) co_await perfumeLeft();
        co_return mei;
    }

    // off her route: she asks once, he plays along or blocks. The two of them at the laptop, then the chat itself close:
    // on the wide shot the scam was a few pixels high, and it is the key to it (full-w8-G p14, both readers)
    const auto& shoulder = img::ch7::mei_shoulder;
    panel({ .rect = { 0, 0, 1, 0.2f }, .bg = shoulder, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    sound("buzz");
    // «Мэй пишет, и она впервые просит»: two «она», Kuni's or Mei's (full-w8-I1 p14)
    co_await narrate("Поздно вечером пишет Мэй. Впервые просит. Легко, будто зовёт в кино.", Point { 0.22f, 0.5f }, 0.38f);   // over the shelves left of him: not on her face (FaceZoneTest)
    panel({ .rect = { 0, 0.2f, 1, 0.19f }, .bg = shoulder, .focus = MEI_CHAT, .zoom = MEI_CHAT_STRIP_ZOOM });
    // he gave her tickers in chapter 8: she picks it up, the seed comes back as the hook
    screen(screens7::messenger("Мэй", { { "Мэй", tips ? "ой, слушай! ты ж мне с шортом подсказал) давай вместе вложим? я уже вложила, смотри скрин"
                                                      : "ой, слушай! давай вместе вложим? я уже вложила, смотри скрин" },
                                        { "Мэй", "там 1% в день, и вывод в любой момент" },
                                        { "Мэй", "давай вместе, а? будет наш общий)" } }));
    co_await beat();
    // her silence on her panel, his thoughts on his: readers took the thoughts on her close-up for hers (2026-11-13)
    // gloom on her: jealous and silent, and nothing on her said it (full-w7-H p14)
    panel({ .rect = { 0, 0.39f, 1, 0.2f }, .bg = img::ch7::kuni_cold_gloom_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
    co_await narrate("Куня читает через плечо. Не говорит ничего. Совсем.");   // no tail in the close-up: «хвост неподвижен» named what is not drawn (full-w5-G p14)
    // late evening by the fire: his face to the left of the panel, his long thoughts beside it on the right (full-w6-G p14)
    panel({ .rect = { 0, 0.59f, 1, 0.41f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Пункт десять: «не спрашивает, сколько я зарабатываю». Не спрашивала. Предложила заработать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.79f, 0.25f }, .width = 0.4f, .tailAt = Point { 0.4f, 0.4f } });   // right and up, off his right brow (w32 e p54)
    co_await papik(Say { .text = "Месяц молчала. Теперь пишет. Значит, правда хочет вместе?", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.82f }, .width = 0.38f, .tailAt = Point { 0.4f, 0.45f } });   // narrower, right of his jaw, clearly under the first one (w13 e)

    auto mei = co_await choose<ch7::Mei>(L, {
        { .text = "«а как вывести? покажи сайт» (подыграть и слить)", .pick = ch7::MeiPlay {} },
        { .text = "(заблокировать)", .pick = ch7::MeiBlock {} },
    });

    page();
    if (std::holds_alternative<ch7::MeiPlay>(mei)) {
        // his own message on its own frame: in the chat it scrolled off and «Мэй путается» answered nothing we saw (wave w1 G#11)
        // the chat close, full width (full-w8-G p15, both readers: on the wide shots the scam was a few pixels high); his
        // message with the box beside it, then her answer with «дядя», then his gloom as it lands
        panel({ .rect = { 0, 0, 1, 0.2f }, .bg = img::ch7::mei_shoulder, .focus = MEI_CHAT, .zoom = MEI_CHAT_STRIP_ZOOM });
        screen(screens7::messenger("Мэй", { mine("а как вывести? покажи сайт"), screens7::status("Мэй печатает…") }));
        co_await beat();   // his message is on the screen; a box repeating it word for word went (full-w8-H p15, both readers)
        panel({ .rect = { 0.38f, 0.2f, 0.62f, 0.32f }, .bg = img::ch7::mei_shoulder_gloom, .focus = MEI_CHAT, .zoom = MEI_CHAT_ZOOM });
        screen(screens7::messenger("Мэй", { { "Мэй", "…" }, { "Мэй", "зачем тебе выводить? мы же вместе" },
                                            { "Мэй", "ты мне не доверяешь?" }, { "Мэй", "вывод только через 90 дней, дядя так сказал" } }));
        co_await beat();
        // gloom on him as «дядя» lands (full-w7-G p15, both readers: no feeling on his face when she gives herself away)
        panel({ .rect = { 0, 0.2f, 0.38f, 0.32f }, .bg = img::ch7::mei_shoulder_gloom, .focus = { 0.5f, 0.48f }, .zoom = 2.2f });   // his gloomy face
        // short, under his chin: the long box lay on his face and ran into the row below (FaceZone, BubbleCrowd OVERLAP
        // after full-w8-G); the screen beside it already shows the «дядя»
        co_await narrate("Мэй путается. Раньше у неё не было дяди.", Point { 0.5f, 0.8f }, 0.86f);   // up: the four English lines ran into the row below (layout pass 1)
        panel({ .rect = { 0, 0.52f, 1, 0.18f }, .bg = img::ch7::kuni_cold, .focus = { 0.5f, 0.3f }, .zoom = 1.2f });   // no screenshot to Barsuk: nobody hints her to the reader (author 2026-12-01)
        co_await narrate("Куня смотрит на него. Наконец выдыхает.", Point { 0.2f, 0.5f }, 0.3f);   // on the shelves left of her
        // the row in two frames, his line on the right one (read first), her answer on the left one: in one frame he sits
        // left of her and her answer below his stood right of it, a staircase read backwards (w28 e p56, passed zone). Each
        // frame keeps both of them, cropped on who speaks (w2 G#3, H#5, I#5: the lines were swapped once)
        const auto shoulder = img::ch7::mei_shoulder;
        panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = shoulder, .focus = { 0.45f, 0.4f }, .zoom = 1.8f });   // taller: in 0.26 both clouds ran out of the row
        co_await papik(Say { .text = "я не вывожу. я смотрю, куда выведет.", .at = Point { 0.27f, 0.36f }, .width = 0.5f, .tailAt = Point { 0.6f, 0.55f } });   // on the shelves left of his head
        panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = shoulder, .focus = { 0.7f, 0.4f }, .zoom = 1.8f });
        co_await kuni(Say { .text = "это одно и то же. но звучит красивее. горжусь тобой.)", .at = Point { 0.75f, 0.5f }, .width = 0.5f, .tailAt = Point { 0.47f, 0.4f } });   // on the window right of her face
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::mei_shoulder_gloom, .focus = { 0.3f, 0.45f } });
        screen(screens7::messenger("Мэй", { { "Мэй", "давай вместе, а?" }, screens7::status("пользователь заблокирован") }));
        co_await narrate("Он блокирует. Без слов. Рука задерживается на экране на секунду дольше, чем нужно.", Point { 0.22f, 0.15f }, 0.36f);   // over the shelves above the chat: auto-placed on the right it covered Kuni (layout pass 1)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::kuni_cold, .focus = { 0.5f, 0.3f }, .zoom = 1.5f });
        co_await kuni(Say { .text = "а чё не поржал сначала?", .at = Point { 0.831f, 0.107f }, .tailAt = Point { 0.5f, 0.07f } });
        co_await papik(Say { .text = "не успел", .at = Point { 0.118f, 0.081f }, .tailAt = Point { 0.118f, -0.05f } });
        co_await kuni(Say { .text = "жаль. я бы поржала.)", .at = Point { 0.144f, 0.271f }, .tailAt = Point { 0.5f, 0.07f } });
    }
    co_await meiItch(L, std::holds_alternative<ch7::MeiBlock>(mei));
    co_await mirror();
    if (gift) co_await perfumeLeft();
    co_return mei;
}

}   // namespace story

KN_SANDBOX(c7_mei_play) {
    story::Ledger L;
    L.bonds.papikBondToMei = 2;
    co_await story::c7Mei(L, story::Ch3Result {}, story::ch7::PartyWithKuni {}, false, true);
}

/// Her route: choice 0 «закинуть пять тысяч» (→ 💸), 1 «вывести всё».
KN_SANDBOX(c7_mei_invest) {
    story::Ledger L;
    L.bonds.papikBondToMei = 5;
    co_await story::c7Mei(L, story::Ch3Result {}, story::ch7::PartyWithKuni {}, true, true);
}

KN_SANDBOX(c7_mei_block) {
    story::Ledger L;
    L.bonds.papikBondToMei = 2;
    co_await story::c7Mei(L, story::Ch3Result {}, story::ch7::PartyWithKuni {}, false, false);
}
