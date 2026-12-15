// 7.11 the Friday with Yara (FridayYara and her «давай»): they come in together, Varya and Barsuk ship them at the door
// («ты нам не говорил, что придёшь не один!», «отшельник, ты где её нашёл?»), she takes him out on the balcony herself, a
// beer each and no more, and draws a cat on his wrist with her marker (the hold gesture, Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST).
// Yara knows nothing of Nika and asks nothing (the owner, 2026-12-14): with Nika's offer unanswered he only thinks of it on
// this balcony and says nothing — what the evening becomes is the player's; the bosses come after the party, 06_finale/03_morning).
// At the door Barsuk slips him two condoms — «так ты спроси хотя бы» — and he asks
// «…поедешь ко мне?» or walks her to the taxi; her «поеду» only if he went to her gym (gymWithYara, beforeparty::homebody::GymYes: her
// mornings before her night, the owner 2026-12-09) and at yara ≥ Thresholds::yaraGoesHome (→ YaraHome, the night in
// YaraNight.cpp, 🪂 Яра), else «не сегодня»: friends. Both decide: his question, her answer.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/01_friday/Images.h"

using namespace kn;

namespace story {
namespace {

/// The door: the two of them, the friends see it.
Scene<> arrive() {
    music("jump");
    page(Transition::FADE);   // the next evening
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::friday::py_arrive, .focus = { 0.5f, 0.45f } });
    co_await varya(Say { .text = "ты нам не говорил, что придёшь не один!", .at = Point { 0.575f, 0.175f }, .width = 0.26f, .tailAt = Point { 0.4375f, 0.4125f } });
    // the same room cropped on who speaks: Barsuk on the sofa, a strip; then the two of them at the door, her first
    panel({ .rect = { 0, 0.4f, 1, 0.28f }, .bg = img::friday::py_arrive, .focus = { 0.2f, 0.5f }, .zoom = 2.f });   // his grin at the left, the room right of it free
    co_await barsuk(Say { .text = "отшельник, ты где её нашёл?", .at = Point { 0.275f, 0.125f }, .width = 0.22f, .tailAt = Point { 0.325f, 0.4625f } });
    co_await barsuk(Say { .text = "она ж пиздец красотка.", .at = Point { 0.12f, 0.7f }, .join = true, .width = 0.2f, .tailAt = Point { 0.3f, 0.2f } });
    // the two of them at the door, three narrow frames right to left: her, him, her grin closer (one wide strip hid her
    // face under her own box)
    panel({ .rect = { 0.67f, 0.68f, 0.33f, 0.32f }, .bg = img::friday::py_arrive, .focus = { 0.88f, 0.26f }, .zoom = 2.8f });
    co_await yara(Say { .text = "в кружке. сидел в углу, пришлось забрать.", .at = Point { 0.55f, 0.175f }, .width = 0.84f, .tailAt = Point { 0.5f, 0.5125f } });
    panel({ .rect = { 0.34f, 0.68f, 0.33f, 0.32f }, .bg = img::friday::py_arrive, .focus = { 0.74f, 0.255f }, .zoom = 2.8f });
    co_await papik(Say { .text = "я вообще-то сам подошёл.", .at = Point { 0.425f, 0.15f }, .width = 0.75f, .tailAt = Point { 0.525f, 0.4875f } });
    panel({ .rect = { 0, 0.68f, 0.34f, 0.32f }, .bg = img::friday::py_arrive, .focus = { 0.9f, 0.26f }, .zoom = 2.8f });
    co_await yara(Say { .text = "ага. после того как стоял и мялся.", .at = Point { 0.5f, 0.225f }, .width = 0.84f, .tailAt = Point { 0.45f, 0.525f } });
}

/// Their own moment on the balcony, hers: a beer each, the marker cat on his wrist.
Scene<> balcony(Ledger& L) {
    page();
    music("yara");   // the balcony: the two of them away from the party
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::py_balcony, .focus = { 0.5f, 0.45f } });
    sound("dishes");
    co_await sfx("пшш", Point { 0.1f, 0.14f });   // her bottle opened: one each, and that is all
    co_await yara(Say { .text = "садись. там Варя на нас смотрит, как на сериал.", .at = Point { 0.5f, 0.09f }, .width = 0.2f, .tailAt = Point { 0.4f, 0.22f } });   // between the two heads, off his
    co_await papik(Say { .text = "пусть смотрит.", .at = Point { 0.56f, 0.6f }, .width = 0.16f, .tailAt = Point { 0.66f, 0.31f } });   // to his mouth: at 0.22 the tail ended on his eye (w15)
    co_await yara(Say { .text = "одна бутылка — и всё. мне завтра шлем красить, а пьяная я крашу как Пикассо.", .at = Point { 0.15f, 0.72f }, .width = 0.26f, .tailAt = Point { 0.27f, 0.42f } });
    // her «дай руку» on her face, his «зачем?» on his: the row read right to left, she first
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::friday::py_balcony, .focus = { 0.31f, 0.35f }, .zoom = 2.f });
    co_await yara(Say { .text = "дай руку.", .at = Point { 0.75f, 0.1f }, .tailAt = Point { 0.6f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::friday::py_balcony, .focus = { 0.66f, 0.2f }, .zoom = 2.f });
    co_await papik(Say { .text = "зачем?", .at = Point { 0.25f, 0.12f }, .tailAt = Point { 0.4f, 0.28f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::friday::py_wrist_half, .focus = { 0.5f, 0.5f } });
    // «надо.» on her own frame, the start of her drawing: on his crop it stood where she was cut out
    co_await yara(Say { .text = "надо.", .at = Point { 0.88f, 0.08f }, .tailAt = Point { 0.5f, 0.2f } });
    co_await yara(Say { .text = "не дёргайся.", .at = Point { 0.84f, 0.28f }, .join = true, .tailAt = Point { 0.88f, 0.08f } });
    // ✋ his part is to keep still (kn::interact): the player holds the wrist while she draws
    co_await interact(gesture::Hold { .zone = { 0.53f, 0.58f, 0.16f, 0.16f }, .seconds = 2.f, .frames = { img::friday::py_wrist }, .sound = "pencil_strike" },
                      "не двигать рукой");
    L.apply(finale_act::friday::YaraCat {});
    co_await yara(Say { .text = "маркер по металлу. не сотрёшь.", .at = Point { 0.16f, 0.88f }, .width = 0.26f, .tailAt = Point { 0.27f, 0.5f } });   // to her shoulder, under the cap in her teeth
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::friday::py_wrist, .focus = { 0.36f, 0.62f }, .zoom = 2.f });
    co_await papik(Say { .text = "кошка на руке. ты это специально?", .at = Point { 0.75f, 0.15f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.3f } });   // his arm runs off the right edge: not onto the cat
    co_await yara(Say { .text = "чтоб не забыл, что ты не один дома сидишь.", .at = Point { 0.22f, 0.8f }, .width = 0.32f, .tailAt = Point { 0.25f, -0.05f } });   // her face is above the crop
}

/// Nika is waiting for the answer he asked two days for (not_two_days::Move::WAITING), and he says nothing of it to Yara: a
/// page of his own, his thought alone on the balcony (owner, 2026-12-14: the party hears nothing of the move, what the
/// evening becomes is the player's).
Scene<> nikaInHisHead() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::py_balcony_ask, .focus = { 0.5f, 0.17f }, .zoom = 1.8f });
    co_await papik(Say { .text = "Ника ждёт ответа. Сказал — два дня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.32f } });
    // the cat she drew on his wrist an hour ago: what he is not telling her
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::py_wrist_half, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "А Яре про это — ни слова.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.15f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.3f } });   // his arm runs off the right edge: the tail with it
}

/// The door: Barsuk's two foil squares and «спроси хотя бы» on a page of their own, then his question and her answer on the
/// next. → she goes home with him.
Scene<bool> leave(Ledger& L) {
    page();   // the condoms alone: with «поеду» on the same page the two read as one crammed beat (the owner, 2026-12-14)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::py_condoms, .focus = { 0.5f, 0.45f } });
    co_await barsuk(Say { .text = "держи. на всякий случай.", .kind = BubbleKind::WHISPER, .at = Point { 0.86f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.3f } });
    co_await papik(Say { .text = "ты ебанулся?", .kind = BubbleKind::WHISPER, .at = Point { 0.15f, 0.14f }, .tailAt = Point { 0.28f, 0.28f } });
    // his answer on a strip of his grin: on the wide frame it stood right of «ты ебанулся?», read before it
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::py_condoms, .focus = { 0.7f, 0.25f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "немножко.", .kind = BubbleKind::WHISPER, .at = Point { 0.8f, 0.32f }, .tailAt = Point { 0.52f, 0.42f } });   // by his grin: higher, its tail ran across the coats
    // under it, right of his face: on the left the chain's tail ran across his eyes and the box onto the other face
    co_await barsuk(Say { .text = "так ты спроси хотя бы, поедет она с тобой или нет.", .kind = BubbleKind::WHISPER, .at = Point { 0.8f, 0.68f }, .join = true, .width = 0.36f, .tailAt = Point { 0.8f, 0.32f } });

    // her on the bench, lacing her boot, silent: he is still to ask
    page();
    panel({ .rect = { 0, 0, 1, 0.54f }, .bg = img::friday::py_hall, .focus = { 0.3f, 0.5f }, .zoom = 1.5f });
    panel({ .rect = { 0, 0.54f, 1, 0.46f }, .bg = img::friday::py_hall, .focus = { 0.5f, 0.45f } });
    const auto exit = co_await choose<finale_act::friday::YaraExit>(L, {
        { .text = "«…поедешь ко мне?»", .pick = finale_act::friday::YaraAsk {} },
        { .text = "«до такси провожу»", .pick = finale_act::friday::YaraWalk {} },
    });
    const bool ask = std::holds_alternative<finale_act::friday::YaraAsk>(exit);
    co_await papik(Say { .text = ask ? "…поедешь ко мне?" : "до такси провожу.", .at = Point { 0.88f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.75f, 0.2f } });
    // gymWithYara ← beforeparty::homebody::GymYes «давай. буду в семь» (05_beforeparty/06_homebody/Homebody.cpp yaraOffer): without her
    // mornings at the gym the Friday stays friendly, «не сегодня» below
    const auto yes = KN_WHY(ask && gymWithYara(L) && L.bonds.papikBondToYara >= Thresholds::yaraGoesHome);
    if (yes) {
        L.apply(finale_act::friday::YaraHome {});
        co_await yara(Say { .text = "поеду.", .at = Point { 0.2f, 0.3f }, .tailAt = Point { 0.34f, 0.48f } });
        co_return true;
    }
    if (ask) {
        co_await yara(Say { .text = "не сегодня.", .at = Point { 0.2f, 0.18f }, .tailAt = Point { 0.34f, 0.48f } });
        co_await yara(Say { .text = "но спасибо, что спросил. по-человечески.", .at = Point { 0.16f, 0.5f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.18f } });
    } else {
        co_await yara(Say { .text = "давай. спасибо, что позвал.", .at = Point { 0.18f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.34f, 0.48f } });
    }
    co_await narrate("Друзья. И это тоже нормально.", Point { 0.17f, 0.92f }, 0.3f);
    co_return false;
}

}   // namespace

Scene<bool> c7PartyYara(Ledger& L, beforeparty::invitation::Result& r) {
    KN_RECALLS(L, Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA, "«в кружке. сидел в углу, пришлось забрать»: how they met at the workshop");
    co_await arrive();
    co_await balcony(L);
    KN_IF(r.thinkingOfMove()) co_await nikaInHisHead();   // what he does not say
    co_return co_await leave(L);
}

}   // namespace story

KN_SANDBOX(c7_party_yara) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // beforeparty::homebody::GymYes: her «поеду» needs it
    story::beforeparty::invitation::Result r {.yara = story::beforeparty::yara_garage::YaraCalled {},
                                              .friday = story::finale_act::friday::FridayYara {}};
    co_await story::c7PartyYara(L, r);
}

/// The same with Nika's offer unanswered: his thought on the balcony, nothing said.
KN_SANDBOX(c7_party_yara_thinking) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // beforeparty::homebody::GymYes: her «поеду» needs it
    L.moments.add(story::Moment::PAPIK_VISITED_NIKA);
    story::beforeparty::invitation::Result r { .yara = story::beforeparty::yara_garage::YaraCalled {}, .move = story::beforeparty::not_two_days::Move::WAITING, .friday = story::finale_act::friday::FridayYara {}, .yaraCame = true };
    co_await story::c7PartyYara(L, r);
}
