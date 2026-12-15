// I.4 «Ну позязя» 💬. Before dawn the phone in her apron pocket buzzes («он всегда был»). A teenager («pubert», 18 on
// the passport, 14 by the brain) asks for ear photos. A polite alien voice in her head, someone grey in the mirror.
// ⭐ Choice: «нет» / «иди у мамки попроси» / send the ear photo («это же просто уши», it will be remembered in ch3).
#include "story/01_meeting/01_rain/Scenes.h"
#include "story/01_meeting/02_interlude1/Images.h"

using namespace kn;

namespace story {

namespace {

// The grey template-reply button says what the polite voice in her head says: the phone is how she answers people
// (docs/STORY.md «Что Куня видит»: she lives in his phone; ch2 «Чужие чаты» shows how many write to her).
constexpr const char* TEMPLATE = "Чем могу помочь?";   // the full phrase does not fit the button

// «Через минуту опять»: the answers come a minute later (w3a, item 7: the clock stood still)
struct Chat {
    AString time = "05:12";
    AString button;
};

Screen chat(std::vector<Notification> msgs, Chat c = {}) {
    return { .kind = ScreenKind::PHONE, .title = std::move(c.time), .notifications = std::move(msgs), .button = std::move(c.button) };
}

}   // namespace

Scene<meeting::interlude1::Pubert> inv1Pubert(Ledger& L) {
    page(Transition::FADE);   // time passes (w15: под утро, часы спустя)
    // her face on «Откуда у меня телефон?» (full-w8 leftovers), not the study with her cut off at the edge
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::interlude1::phone_huh, .focus = { 0.46f, 0.5576f }, .zoom = 1.219f });   // her face a step left: the English cloud chain covered her second eye (w16 a)
    music("night_kuni");
    sound("buzz");
    co_await sfx("вжжж", Point { 0.9f, 0.84f });   // smaller, into the corner: the cloud covered its first letter, «ЖЖЖ»/«ZZZ» (w26 a p73)   // in and up: the big English «bzzz» ran off the page right and bottom (layout pass 3); like his phone (Story.BuzzingPhoneHasSfx)
    co_await narrate("Под утро в кармане фартука что-то вибрирует.", Point { 0.87f, 0.27f }, 0.24f);   // lower: the taller English box was cut by the page top (layout pass 1); right of her face, not on it (FaceZoneTest)
    co_await kuni(Say { .text = "Телефон? Чё, у меня вообще телефон есть?", .kind = BubbleKind::THOUGHT, .at = Point { 0.64f, 0.3f }, .width = 0.22f, .tailAt = Point { 0.45f, 0.8f } });   // the trail to her hair, not onto her eye (w16 a)
    co_await kuni(Say { .text = "…бля. он всегда был.", .kind = BubbleKind::THOUGHT, .at = Point { 0.6375f, 0.75f }, .join = true, .width = 0.225f, .noTail = true });   // right of her cheek (FaceZoneTest)

    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::interlude1::phone_hold, .focus = { 0.5f, 0.5f } });
    screen(chat({ { "pubert", "привет кошкодевочка" }, { "pubert", "скинь фотку ушек" },
                  { "pubert", "ну и не только ушек))" }, { "pubert", "ну позязя" },
                  { "pubert", "ну позязяяяя ((" } }, { .button = TEMPLATE })); screenArea({ 0.3915f, 0.1451f, 0.2177f, 0.6616f });
    sound("pop");
    // co_await narrate("Непрочитанных — десятки, все от незнакомых. Она открывает верхний чат.", Point { 0.8469f, 0.1039f });
    co_await narrate("В голове чужой вежливый голос: «Чем я могу вам помочь?»", Point { 0.11f, 0.84f }, 0.22f);   // narrower, at the left edge: it lay on her fingers holding the phone (w16 a)

    page();
    // her face on «и не только ушек» (reader review w1a, item 1), a row of its own above the mirror: «…фу.» answers
    // pubert, not the ghost (w3a, item 9: beside the mirror it was read after it)
    panel({ .rect = { 0, 0, 1, 0.25f }, .bg = img::interlude1::phone_ew, .focus = { 0.45f, 0.5f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "…фу", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.5f }, .tailAt = Point { 0.56f, 0.5f } });
    panel({ .rect = { 0, 0.25f, 1, 0.4f }, .bg = img::interlude1::grey_mirror_startle, .focus = { 0.5f, 0.4f } });
    sound("shimmer");
    co_await narrate("Зеркало у двери. За её плечом на миг кто-то в сером.", Point { 0.885f, 0.24f }, 0.22f);   // a column on the door right of the figure: wider, it lay on the shoulder of the grey one (w32 a p. 74)   // off the edge: the wider English box was cut by the page side (layout pass 1)
    co_await sfx("вздрог!", Point { 0.3f, 0.56f });   // the jolt of the startle (w8a p68: a calm frame)
    co_await kuni(Say { .text = "…что за херня?", .kind = BubbleKind::THOUGHT, .at = Point { 0.86f, 0.7f }, .tailAt = Point { 0.64f, 0.64f } });   // lower, the trail to her cheek: the dots lay on her sweat drops (w22 a)
    co_await narrate("Она оборачивается. Никого.", Point { 0.25f, 0.8f });
    sound("pop");
    panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::interlude1::phone_hold, .focus = { 0.5f, 0.5f }, .zoom = 1.5f });
    // the same thread behind the choice: the glass was blank while she had to answer it
    screen(chat({ { "pubert", "привет кошкодевочка" }, { "pubert", "скинь фотку ушек" },
                  { "pubert", "ну и не только ушек))" }, { "pubert", "ну позязя" },
                  { "pubert", "ну позязяяяя ((" } }, { .button = TEMPLATE })); screenArea({ 0.3915f, 0.1451f, 0.2177f, 0.6616f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.8f, 0.3f });   // right, off the message text (w16 a)   // in and down: the big English «bzzz» ran off the page right and over the frame above (layout pass 3)
    // co_await narrate("Телефон снова дёргается в руке. Тот, кто пишет, всё ещё ждёт ответа.", Point { 0.175f, 0.3f });

    auto pubert = co_await choose<meeting::interlude1::Pubert>(L, {
        { .text = "«нет.»", .pick = meeting::interlude1::PubertNo {} },
        { .text = "«хаха, пубертат, иди у мамки своей сиську проси»", .pick = meeting::interlude1::PubertRoasted {} },
        { .text = "(скинуть ушки: «ну это же просто уши»)", .pick = meeting::interlude1::PubertGaveIn {} },
    });

    page();
    // zoomed in on the top of the screen: her one-word answer must read on the phone itself (reader review w1a, item 2)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::interlude1::phone_hold, .focus = { 0.5f, 0.35f }, .zoom = 1.5f });
    sound("keys");
    co_await match(pubert,
        [](meeting::interlude1::PubertNo) -> Scene<> {
            screen(chat({ { "Kuni~", "нет." }, { "pubert", "ну позязя" } }, { .time = "05:13" }));
            co_await narrate("Через минуту опять.", Point { 0.85f, 0.12f });   // the screen says what: no third «ну позязя» in the text
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude1::phone_no, .focus = { 0.5f, 0.5f } });   // her face, not only her hands
            co_await kuni(Say { .text = "Я сказала нет.", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.6625f, 0.4875f } });   // a short tail to her hair by the mouth: aimed at her face it was cut off to nothing (w16 a)   // lower, by her cheek: from the corner the tail ran 35% of the panel (layout pass 2)
            co_await narrate("Она не блокирует. Просто выходит из чата.", Point { 0.16f, 0.6f }, 0.24f);   // a step left: the English box touched her eye (w20 a)   // under «Я сказала нет.»: in the top corner it was read first (layout pass 3)
            co_await sfx("пик", Point { 0.8f, 0.92f });   // the chat closes under her hands (w8a p69)
        },
        [](meeting::interlude1::PubertRoasted) -> Scene<> {
            screen(chat({ { "Kuni~", "хаха, пубертат, иди у мамки своей сиську проси" } }, { .time = "05:13" })); screenArea({ 0.3939f, 0.1458f, 0.2154f, 0.6627f });
            co_await kuni(Say { .text = "Стоп. Это я сейчас сказала?", .kind = BubbleKind::THOUGHT, .at = Point { 0.1422f, 0.8595f }, .tailAt = Point { 0.2f, 0.3625f } });   // her face is above the phone, off the top
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude1::phone_hold, .focus = { 0.4935f, 0.5269f }, .zoom = 1.8f });
            co_await narrate("Она сама пугается, что так умеет. И хихикает в кулак.", Point { 0.2f, 0.2f });
        },
        [](meeting::interlude1::PubertGaveIn) -> Scene<> {
            screen(chat({ photo("Kuni~", img::interlude1::photo_ear), { "pubert", "а теперь…" } }, { .time = "05:13" }));
            sound("pop");
            // co_await narrate("Одно ухо, крупно. Больше ничего.", Point { 0.8452f, 0.1196f });
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude1::phone_hold, .focus = { 0.5f, 0.565f }, .zoom = 1.8f });
            co_await narrate("Она смотрит на экран и не понимает, почему ей так противно.", Point { 0.8535f, 0.1725f });
        });
    co_return pubert;
}

}   // namespace story

KN_SANDBOX(inv1_pubert) {
    story::Ledger L;
    co_await story::inv1Pubert(L);
}
