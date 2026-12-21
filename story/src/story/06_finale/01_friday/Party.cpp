// The party «четыре пары» (IRL). There is only one (author 2026-11-13: «вечеринка была всего одна, она проходила в IRL»):
// Barsuk invites in 7.1 for a Friday a week ahead, and the Friday choice of chapter 7 (Friday.cpp) decides who he comes with.
// With Kuni — the phone in his hand, she on the screen, nobody else sees her (the icebreaker: the phone goes into the pocket
// and he drags Barsuk by the hand, the pinky, Varya's «а ты правда любишь Куни?», then the balcony). Alone — among the
// couples («а ты с кем?» — «сам»); 💀 «Инструмент» has this one too. With Yara: PartyYara.cpp. The film at home is the
// first evening of chapter 7 (Film.cpp).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/06_finale/01_friday/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/events/Ch6.h"

using namespace kn;

namespace story {
namespace {

/// Barsuk says hello to her himself, after the honest answer on the balcony (Q5 of the ch7 refactor): a row of two frames
/// `hello` tall, then his shy face down to `bottom` of the page. Barsuk sits on the left of the room, the phone and he are
/// on the right: in one frame each answer stood right of the line before it, a staircase read backwards (w28 e p88,
/// passed zone). So each line is on a frame of its own, Barsuk's on the right one (read first), hers on the left one, the
/// same room cropped on who speaks. He is not converted: he talks to the phone, shy, and scowls.
Scene<> barsukMeetsHer(float hello, float bottom) {
    constexpr float BARSUK = 0.2f, PHONE = 0.72f;   // the crops, art x: Barsuk with Varya; the phone in his hand with him
    panel({ .rect = { 0.5f, 0, 0.5f, hello }, .bg = img::friday::ep_party_phone_irl, .focus = { BARSUK, 0.45f } });
    co_await barsuk(Say { .text = "Куни, привет.", .at = Point { 0.65f, 0.1254f }, .width = 0.3f, .tailAt = Point { 0.4875f, 0.3625f } });   // over Barsuk, not Varya
    co_await barsuk(Say { .text = "Я, походу, весь вечер с телефоном разговаривать стеснялся.", .at = Point { 0.425f, 0.8082f }, .join = true, .width = 0.62f, .tailAt = Point { 0.35f, 0.5875f } });   // wide, under his face: the 0.4 column stood on him (w15 B p113)
    // her answer from the phone in his hand (the real Kuni's lines, kuni_lines B2)
    panel({ .rect = { 0, 0, 0.5f, hello }, .bg = img::friday::ep_party_phone_irl, .focus = { PHONE, 0.45f } });
    co_await kuni(Say { .text = "Ну привет.)", .at = Point { 0.3f, 0.125f }, .width = 0.45f, .tailAt = Point { 0.24f, 0.58f } });
    co_await kuni(Say { .text = "Не бойся, я не кусаюсь.", .at = Point { 0.275f, 0.35f }, .join = true, .width = 0.3f, .tailAt = Point { 0.3f, 0.12f } });
    co_await kuni(Say { .text = "Почти.)", .at = Point { 0.2f, 0.85f }, .join = true, .tailAt = Point { 0.2125f, 0.725f } });
    // his blush and sweat drawn where «так он стесняется» is said (full-w7-G p46, both readers)
    panel({ .rect = { 0, hello, 1, bottom - hello }, .bg = img::friday::ep_party_phone_irl_blush, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
    // the art scowls with crossed arms (w2 G#9): that is how he is shy
    co_await narrate("Барсук хмурится. Так он стесняется.", Point { 0.2f, 0.86f }, 0.34f);
}

/// Varya is the first to talk TO her, not about her (Q-list of the ch7 refactor): her two lines over the room, Kuni's
/// answer from the phone on the speaker (the real Kuni's lines, kuni_lines V1), Barsuk on the sofa says nothing yet.
Scene<> varyaTalksToHer(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::ep_party_phone_irl, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });
    co_await varya(Say { .text = "привет, Куни. я скучала", .at = Point { 0.57f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.36f, 0.42f } });
    co_await varya(Say { .text = "как дела?", .at = Point { 0.55f, 0.525f }, .join = true, .width = 0.34f, .tailAt = Point { 0.55f, 0.12f } });
    panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::friday::ep_party_phone_irl, .focus = { 0.64f, 0.5f }, .zoom = 2.f });
    co_await kuni(Say { .text = "Привет.)", .at = Point { 0.675f, 0.15f }, .tailAt = Point { 0.55f, 0.4f } });
    co_await kuni(Say { .text = "Ну, я вообще-то никуда не девалась.", .at = Point { 0.225f, 0.275f }, .join = true, .width = 0.375f, .tailAt = Point { 0.8f, 0.12f } });
    co_await kuni(Say { .text = "Ладно. И я скучала.)", .at = Point { 0.05f, 0.725f }, .join = true, .width = 0.3f, .tailAt = Point { 0.25f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::friday::party_enter_irl, .focus = { 0.6905f, 0.4885f }, .zoom = 1.3375f });
    KN_IF(L.notes.has(Note::VARYA_NAME)) {
        // low left, the page's last box: auto put it on the seam, over «Ладно. И я скучала.)» of the phone panel (overlap)
        co_await narrate("Он кивает Варе. Она снова первой налаживает контакт с Куней.", Point { 0.4f, 0.8f }, 0.45f);   // the note «Варя спросила её имя первой» pays off
    } else {
        co_await papik(Say { .text = "Варя. Опять она первая говорит с ней как с человеком.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3098f, 0.1605f }, .tailAt = Point { 0.7f, 0.425f } });   // under his face   // first in what (wave o, all four)
    }
}

/// Nika is waiting for the answer he asked two days for (not_two_days::Move::WAITING), and he says nothing of it: a page of
/// his own, his thought alone (owner, 2026-12-14: the party hears nothing of the move, what the evening becomes is the
/// player's). With Kuni in his hand, or alone among the couples.
Scene<> nikaInHisHead(bool withKuni) {
    page();
    if (withKuni) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::ep_party_phone_irl, .focus = { 0.7f, 0.35f }, .zoom = 1.8f });
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::alone_drink_irl2, .focus = { 0.5f, 0.45f } });
    }
    co_await papik(Say { .text = "Ника ждёт ответа. Сказал — два дня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.3875f, 0.45f } });
    // what is here against it: all of his own, and Kuni in his hand
    if (withKuni) {
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::phone_party, .focus = { 0.51f, 0.45f }, .zoom = 1.3f });
        co_await papik(Say { .text = "А тут — все свои. И Куни в руке.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.78f }, .width = 0.3f, .tailAt = Point { 0.2f, 1.05f } });   // he holds the phone: his tail goes down out of the frame
        co_return;
    }
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::alone_drink_irl3_gloom, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "А тут — все свои.", .kind = BubbleKind::THOUGHT, .at = Point { 0.155f, 0.675f }, .width = 0.25f, .tailAt = Point { 0.4f, 0.525f } });
}

}   // namespace

Scene<finale_act::friday::Barsuk> c7PartyWithKuni(Ledger& L, const beforeparty::invitation::Result& ch7) {
    music("jump");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0.0619f, 1, 0.3581f }, .bg = img::friday::party_enter_irl, .focus = { 0.5f, 0.45f } });
    // the first box over the middle, its right edge level with the window: every line after it is left of and under that
    // edge (passed zone, w28 e p78: from the top left corner «с Куней» on the right was a staircase read backwards)
    co_await narrate("Пятница у Барсука. Он входит с Куней в телефоне.", Point { 0.825f, -0.0583f }, 0.325f
);   // a column, under half the frame (w35 e p79); low, off the box of the strip above (w16 e); was wide, so short: two rows over the window; low, off the box of the strip above (w16 e)
    // over the sofa, not on a guest's head; his answer by him, not on the guests (w2 G#6)
    co_await olya(Say { .text = "ой, а ты с кем?", .at = Point { 0.5f, 0.4f }, .width = 0.34f, .tailAt = Point { 0.31f, 0.6f } });   // down to Olya in green: the stub to the lamp read as his (r10, 2026-12-07)   // on the window, down to her: on the wall left of the sofa his answer stood right of it (w28 e p78)   // on the wall by the lamp, off the guests' heads (w26 e)   // Olya hides her smile there (wave o)
    co_await papik(Say { .text = "с Куней", .at = Point { 0.525f, 0.65f }, .tailAt = Point { 0.6375f, 0.525f } });   // under Olya's line, above the phone, not right of it (w28 e p78)   // up to him, still under Olya's question: at 0.8 its tail ran the frame's height to his mouth (w27 e p78)
    // what the others see, after his answer, under it: between her question and his answer it was read
    // before «с Куней» (w16 e); off his face (w3 G#1: over half of it his hair read as glasses)
    // «что видят остальные» moved onto the frame of the others looking at him: on the sofa frame it lay on the guests (full-w3 p104)

    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::friday::party_enter_irl, .focus = { 0.4f, 0.4f }, .zoom = 1.8f });   // full height: the bottom right was empty
    co_await narrate("Остальные видят человека со светящимся экраном.", Point { 0.8f, 0.2f }, 0.3f);   // wide over the window, the second box under it
    co_await narrate("Оля сдерживает смех. Варя не смеётся. Улыбается.", Point { 0.3f, 0.3f }, 0.45f);   // «Варя — нет» read as «Варя смеётся» (n_*, two readers)
    // her word as her own line, on her: in the box nobody heard her say it, and then «первая говорит с ней» (full-w6-G p38)
    // left of / under the «Оля сдерживает…» box: at 0.625 its centre stood in that box's passed zone (w28 rule)
    co_await varya(Say { .text = "красиво", .at = Point { 0.44f, 0.5f }, .tailAt = Point { 0.52f, 0.68f } });
    co_await varyaTalksToHer(L);

    page();
    panel({ .rect = { 0, 0, 1, 0.25f }, .bg = img::friday::ep_party_phone_irl, .focus = { 0.24f, 0.47f }, .zoom = 1.65f });
    co_await barsuk(Say { .text = "я за льдом", .at = Point { 0.45f, 0.18f }, .tailAt = Point { 0.26f, 0.49f } });

    panel({ .rect = { 0, 0.25f, 1, 0.44f }, .bg = img::friday::barsuk_opens_freezer, .focus = { 0.5f, 0.47f } });
    constexpr Character guest { .id = "party_guest", .name = "Гость" };
    co_await guest(Say { .text = "с кем твой друг медляк будет танцевать?", .at = Point { 0.56f, 0.21f },
                         .width = 0.34f, .tailAt = Point { 0.6875f, 0.3875f } });
    co_await barsuk(Say { .text = "с телефоном.", .at = Point { 0.35f, 0.65f }, .width = 0.225f,
                          .tailAt = Point { 0.3f, 0.4625f } });

    panel({ .rect = { 0, 0.69f, 1, 0.31f }, .bg = img::friday::papik_waits_for_ice, .focus = { 0.46f, 0.53f }, .zoom = 1.4f });
    co_await papik(Say { .text = "бля да где он там", .at = Point { 0.57f, 0.22f }, .tailAt = Point { 0.77f, 0.28f } });

    page();
    // Reveal the handhold on the page turn.
    panel({ .rect = { 0, 0, 1, 0.72f }, .bg = img::friday::icebreaker_irl2, .focus = { 0.5f, 0.51f } });
    co_await papik(Say { .text = "пошли уже", .at = Point { 0.2f, 0.525f }, .width = 0.2f, .tailAt = Point { 0.3125f, 0.4125f } });

    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::friday::icebreaker_irl2_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f });
    co_await papik(Say { .text = "бля", .at = Point { 0.3f, 0.575f }, .tailAt = Point { 0.225f, 0.2375f } });

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::friday::phone_party_jealous, .silent = true });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::friday::palm_glass_pinky, .silent = true });

    // Hold on the point where his little finger meets her palm through the screen.
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::friday::palm_glass_pinky, .focus = { 0.53f, 0.58f }, .zoom = 1.35f });
    // a box, not his cloud: the only face in this crop is Kuni's on the screen, the reader gives a tail-less cloud to her
    co_await narrate("Рука затекла к десяти. Не убираю.", Point { 0.82f, 0.22f }, 0.27f);

    page();
    // the question, his cough and her «горничную» on a page of their own, then Kuni freezing on the next: with her frame
    // right of the cough row she froze before the cough was heard (w23 e, author #26)
    // Varya herself on the armrest (wave o: her moment had no her in it)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::varya_armrest5, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Варя подсаживается рядом.", Point { 0.85f, 0.11f }, 0.27f);   // a narrow column in the right corner, before her question in manga order (w23 e)
    co_await varya(Say { .text = "а ты правда любишь Куни?", .at = Point { 0.833f, 0.617f }, .tailAt = Point { 0.7625f, 0.3875f } });
    // his cough drawn on him, Varya beside it (full-w7-G p41, both readers: «закашливается» had no face to it)
    panel({ .rect = { 0.525f, 0.5f, 0.475f, 0.5f }, .bg = img::friday::varya_armrest5_sweat, .focus = { 0.496f, 0.474f }, .zoom = 1.9687f });
    co_await sfx("кхе-кхе", Point { 0.325f, 0.675f });   // beside his head, not on his hair (w12 e, both readers)   // the cough heard (full-w8-G p42)
    panel({ .rect = { 0, 0.5f, 0.525f, 0.5f }, .bg = img::friday::varya_armrest5_sweat, .focus = { 0.761f, 0.4376f }, .zoom = 1.615f });
    co_await varya(Say { .text = "…ну, горничную свою. я про неё.", .at = Point { 0.325f, 0.75f }, .width = 0.425f, .tailAt = Point { 0.3375f, 0.3875f } });   // under her, on the sofa (w23 e)

    page();
    // her crossed arms close: the whole phone stood on the two pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::phone_party_close, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Куня замирает. Руки скрещены — так она прячется.", Point { 0.86f, 0.2f }, 0.24f);   // the art has her arms crossed, no pinky (wave w1 G#6)   // right of her, on the dark (w23 e)

    struct Yes {};
    struct No {};
    auto answer = co_await choice<std::variant<Yes, No>>({
        { .text = "«а. ну да»", .pick = Yes {} },
        { .text = "«а. да нет…»", .pick = No {} },
    });

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::palm_glass_pinky });
    if (std::holds_alternative<Yes>(answer)) {
        co_await papik(Say { .text = "а. ну да.", .at = Point { 0.81f, 0.16f }, .tailAt = Point { 1.03f, 0.12f } });
        sound("bell_collar");   // her bell on the choker, she waves from the screen: the jingle through the call
        co_await sfx("динь", Point { 0.19f, 0.29f }, 0.21f);   // beside the phone
        co_await varya(Say { .text = "ага. «горничную».", .at = Point { 0.15f, 0.74f },
                            .width = 0.23f, .tailAt = Point { -0.05f, 0.68f } });
    } else {
        co_await papik(Say { .text = "а. да нет…", .at = Point { 0.81f, 0.16f }, .tailAt = Point { 1.03f, 0.12f } });
        co_await kuni(Say { .text = "«да нет».", .kind = BubbleKind::WHISPER, .at = Point { 0.17f, 0.34f },
                           .tailAt = Point { 0.3125f, 0.4f } });
        co_await varya(Say { .text = "ну-ну", .at = Point { 0.14f, 0.74f }, .tailAt = Point { -0.05f, 0.68f } });
    }
    // the balcony, then back in the room on its own page: Barsuk says hello to her, Nika on a video call. Stacked under
    // the balcony, the room held five clouds in half a page (BubbleCrowdTest)
    // the room only after the honest answer: then Barsuk says hello to her himself (Q5 of the ch7 refactor); after «знаю…»
    // the call with Nika, if any, goes under the balcony. Which it is is known only on the balcony: the room is its own page
    KN_IF(ch7.thinkingOfMove()) co_await nikaInHisHead(true);   // before the balcony: what he does not say all evening
    const auto balcony = co_await c7Balcony(L, ch7.invitedNika());
    const auto room = KN_WHY(std::holds_alternative<finale_act::friday::BalconyHonest>(balcony));
    float y = 0.5f;
    if (room) {
        page();
        const float nikaH = ch7.invitedNika() ? 0.3f : 0.f;
        const float hello = (1.f - nikaH) * 0.58f;
        co_await barsukMeetsHer(hello, 1.f - nikaH);
        y = 1.f - nikaH;
    }
    if (ch7.invitedNika()) {
        panel({ .rect = { 0, y, 1, 1.f - y }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.42f } });
        screen(screens::invitation::chat({ "Ника", "", "[ машет ]" }, 5));   // «виде-» broke on the small screen
        // co_await narrate("Ника выходит на видео, как друг.");
        // TODO(автор): континюити — Ника называет Куни «той самой горничной», а «горничную» она слышала только на московском
        //  мосту («Куни. горничная», MoscowVisit.cpp, ветка beforeparty::one_shirt::VisitGo). Здесь ветка ch7.invitedNika() (VisitInvite, «приезжай
        //  ты») — Москвы и моста на ней не было ни разу, и в чатах гл. 4/7 «горничная» Нике тоже не звучит. Реплика ошибочна
        //  при каждом показе. Варианты из отчёта: «так. а это кто?» → «это Куни.», или дать Нике услышать колокольчик на
        //  звонке гл. 11 («а кто у тебя там звякает?» — «горничная.»). Решить и убрать этот TODO.
        co_await nika(Say { .text = "это та самая горничная?", .at = Point { 0.267f, 0.18f }, .tailAt = Point { 0.51f, 0.56f } });   // from the video on his phone
        co_await papik(Say { .text = "это Куни.", .at = Point { 0.25f, 0.76f }, .tailAt = Point { 0.25f, 1.05f } });   // he holds the phone from below the frame: low, so the tail off the bottom is short
    }
    co_return room ? finale_act::friday::Barsuk::SPOKE_TO_HER : finale_act::friday::Barsuk::WORRIED;
}

Scene<> c7PartyAlone(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // the couples counted in the wide shot, the talk on him: six clouds on one picture were a pile (BubbleCrowdTest)
    // his undercut, as on the balcony a page later: on alone_drink_irl2 he had another face and hair (full-w6-I2 p35)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::alone_drink_irl3, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Пятница. Вечером он едет на тусич. Один.", Point { 0.817f, 0.433f }, 0.32f);
    // he counts them, in his head, the first time: the invitation only said «тусич»: a 10-line box told it (full-w8-I2 p36,
    // both readers). The art: mid-sofa, no fridge (wave w1 I#11); nobody beside him (full-w6-I2 p35)
    sound("dishes");
    co_await sfx("бу-бу-бу", Point { 0.6f, 0.08f });   // the party talking around him, right of his count cloud: at 0.44 the letters ran under it (full-w8-I2 p36)
    co_await papik(Say { .text = "Барсук с Варей. Лёха с Олей. Димас с Катей. Гоша с Леной.", .kind = BubbleKind::THOUGHT, .at = Point { 0.169f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.4125f, 0.4375f } });
    co_await papik(Say { .text = "Четыре. И я.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.62f }, .join = true, .width = 0.2f, .noTail = true });   // one count, one cloud: in English the two touched
    co_await narrate("Пьёт чуть быстрее, чем надо.", Point { 0.167f, 0.867f }, 0.3f);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::alone_drink_irl3_gloom, .focus = { 0.45f, 0.55f }, .zoom = 1.7f });   // the gloom over him (full-w8-I2 p36, both readers)
    co_await katya(Say { .text = "а ты с кем?", .at = Point { 0.833f, 0.083f }, .tailAt = Point { 1.05f, 0.3f } });   // from beside him, off the close-up
    co_await papik(Say { .text = "сам", .at = Point { 0.75f, 0.325f }, .tailAt = Point { 0.5875f, 0.375f } });
    co_await katya(Say { .text = "аа. ну, сам — тоже вариант.", .at = Point { 0.7f, 0.675f }, .tailAt = Point { 1.05f, 0.6f } });   // left of «сам»'s right edge (passed zone)
    co_await papik(Say { .text = "Скучно. Как всегда.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.883f }, .tailAt = Point { 0.46f, 0.48f } });
    KN_IF(ch7.thinkingOfMove()) co_await nikaInHisHead(false);   // what he does not say all evening

    page();
    stopMusic();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::balcony_varya_irl, .focus = { 0.5f, 0.45f } });
    co_await narrate("Балкон. Варя находит его тут через полчаса.");
    co_await varya(Say { .text = "ты как?", .at = Point { 0.25f, 0.6f }, .tailAt = Point { 0.3881f, 0.422f } });   // she is on the left: at his head it read as his
    struct Honest {};
    struct Fine {};
    auto how = co_await choice<std::variant<Honest, Fine>>({
        { .text = "«хуёво, Варь. честно»", .pick = Honest {} },
        { .text = "«норм»", .pick = Fine {} },
    });

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::balcony_varya_irl, .focus = { 0.6f, 0.4f }, .zoom = 1.5f });
    if (std::holds_alternative<Honest>(how)) {
        co_await papik(Say { .text = "хуёво, Варь. честно.", .at = Point { 0.75f, 0.1f }, .tailAt = Point { 0.632f, 0.2611f } });
        co_await varya(Say { .text = "спасибо, что не «норм»", .at = Point { 0.2f, 0.13f }, .tailAt = Point { 0.2363f, 0.353f } });
    } else {
        co_await papik(Say { .text = "норм.", .at = Point { 0.75f, 0.1f }, .tailAt = Point { 0.632f, 0.2611f } });
        co_await varya(Say { .text = "ага. «норм». у барсука тоже всегда «норм».", .at = Point { 0.2f, 0.13f }, .tailAt = Point { 0.2363f, 0.353f } });
    }
    co_await varya(Say { .text = "пойдём. там пицца стынет. её никто не ест, но всё равно.", .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.2349f, 0.533f } });   // on her side, not on him (wave r)
}

}   // namespace story

namespace {

kn::Scene<> partyWithKuniPreview(bool pinkHair) {
    story::Ledger L;
    L.notes.add(story::Note::VARYA_NAME);
    L.notes.add(story::Note::BARSUK_FRIDAYS);
    L.diary.add(story::Diary::NAME);
    if (pinkHair) L.apply(story::memory::cabinet::HairKeep {});
    co_await story::c7PartyWithKuni(L, story::beforeparty::invitation::Result {
        .visit = story::beforeparty::one_shirt::VisitInvite {},
        .move = story::beforeparty::not_two_days::Move::WAITING,
    });
}

}   // namespace

KN_SANDBOX(c7_party_kuni) { co_await partyWithKuniPreview(false); }
KN_SANDBOX(c7_party_kuni_pink) { co_await partyWithKuniPreview(true); }

KN_SANDBOX(c7_party_alone) { co_await story::c7PartyAlone(story::Ledger {}, story::beforeparty::invitation::Result {}); }

/// The same alone, with Nika's offer unanswered: his thought of it, nothing said.
KN_SANDBOX(c7_party_alone_thinking) {
    co_await story::c7PartyAlone(story::Ledger {}, story::beforeparty::invitation::Result { .move = story::beforeparty::not_two_days::Move::WAITING });
}
