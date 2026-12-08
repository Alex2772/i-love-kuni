// 7.11 the Friday with Yara (FridayYara and her «давай»): they come in together, Varya and Barsuk ship them at the door
// («ты нам не говорил, что придёшь не один!», «отшельник, ты где её нашёл?»), she takes him out on the balcony herself, a
// beer each and no more, and draws a cat on his wrist with her marker (the hold gesture, Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST).
// On the move route (the one-way ticket) she asks too and gets the truth, then the farewell to Barsuk happens right there
// (c7Farewell, between the balcony and the door; the owner, 2026-12-06: Yara stays on every route). If he went to Moscow she asks about «та, из Москвы» and he answers it himself (Q4 of the ch7 refactor: a deed instead of
// the old Clash of two numbers). At the door Barsuk slips him two condoms — «так ты спроси хотя бы» — and he asks
// «…поедешь ко мне?» or walks her to the taxi; her «поеду» only if he went to her gym (gymWithYara, ch7::GymYes: her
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
    co_await varya(Say { .text = "ты нам не говорил, что придёшь не один!", .at = Point { 0.58f, 0.1f }, .width = 0.26f, .tailAt = Point { 0.47f, 0.26f } });
    // the same room cropped on who speaks: Barsuk on the sofa, a strip; then the two of them at the door, her first
    panel({ .rect = { 0, 0.4f, 1, 0.28f }, .bg = img::friday::py_arrive, .focus = { 0.2f, 0.5f }, .zoom = 2.f });   // his grin at the left, the room right of it free
    co_await barsuk(Say { .text = "отшельник, ты где её нашёл?", .at = Point { 0.3f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.34f, 0.5f } });
    co_await barsuk(Say { .text = "она ж пиздец красотка.", .at = Point { 0.12f, 0.7f }, .join = true, .width = 0.2f, .tailAt = Point { 0.3f, 0.2f } });
    // the two of them at the door, three narrow frames right to left: her, him, her grin closer (one wide strip hid her
    // face under her own box)
    panel({ .rect = { 0.67f, 0.68f, 0.33f, 0.32f }, .bg = img::friday::py_arrive, .focus = { 0.88f, 0.26f }, .zoom = 2.8f });
    co_await yara(Say { .text = "в кружке. сидел в углу, пришлось забрать.", .at = Point { 0.5f, 0.15f }, .width = 0.84f, .tailAt = Point { 0.5f, 0.4f } });
    panel({ .rect = { 0.34f, 0.68f, 0.33f, 0.32f }, .bg = img::friday::py_arrive, .focus = { 0.74f, 0.255f }, .zoom = 2.8f });
    co_await papik(Say { .text = "я вообще-то сам подошёл.", .at = Point { 0.5f, 0.15f }, .width = 0.75f, .tailAt = Point { 0.5f, 0.4f } });
    panel({ .rect = { 0, 0.68f, 0.34f, 0.32f }, .bg = img::friday::py_arrive, .focus = { 0.9f, 0.26f }, .zoom = 2.8f });
    co_await yara(Say { .text = "ага. после того как стоял и мялся.", .at = Point { 0.5f, 0.15f }, .width = 0.84f, .tailAt = Point { 0.5f, 0.4f } });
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
    L.apply(ch7::YaraCat {});
    co_await yara(Say { .text = "маркер по металлу. не сотрёшь.", .at = Point { 0.16f, 0.88f }, .width = 0.26f, .tailAt = Point { 0.27f, 0.5f } });   // to her shoulder, under the cap in her teeth
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::friday::py_wrist, .focus = { 0.36f, 0.62f }, .zoom = 2.f });
    co_await papik(Say { .text = "кошка на руке. ты это специально?", .at = Point { 0.75f, 0.15f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.3f } });   // his arm runs off the right edge: not onto the cat
    co_await yara(Say { .text = "чтоб не забыл, что ты не один дома сидишь.", .at = Point { 0.22f, 0.8f }, .width = 0.32f, .tailAt = Point { 0.25f, -0.05f } });   // her face is above the crop
}

/// Q4: «а та, из Москвы?» — only if he went there; he answers it himself: «не знаю» keeps tonight open, «она мне
/// нравится» says Nika out loud (what she was afraid nobody would, ch5 «пикми») and Yara steps back to friends.
Scene<bool> moscow(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::py_balcony_ask, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "а та, из Москвы?", .at = Point { 0.57f, 0.12f }, .tailAt = Point { 0.38f, 0.26f } });
    const auto answer = co_await choose<ch7::MoscowAsked>(L, {
        { .text = "«ездил к ней в гости. что дальше — не знаю»", .pick = ch7::MoscowHonest {} },
        { .text = "«она мне нравится. по-настоящему»", .pick = ch7::MoscowLikesHer {} },
    });
    const bool honest = std::holds_alternative<ch7::MoscowHonest>(answer);
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::friday::py_balcony_ask, .focus = { 0.8f, 0.3f }, .zoom = 1.8f });
    co_await papik(Say { .text = honest ? "ездил к ней в гости. что дальше — не знаю. честно." : "она мне нравится. по-настоящему.", .at = Point { 0.3f, 0.6f }, .width = 0.4f, .tailAt = Point { 0.55f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::friday::py_balcony_ask, .focus = { 0.32f, 0.35f }, .zoom = 1.8f });
    if (honest) {
        co_await yara(Say { .text = "ок. спасибо, что не наврал.", .at = Point { 0.5f, 0.1f }, .width = 0.6f, .tailAt = Point { 0.5f, 0.3f } });
        co_await yara(Say { .text = "я тебе не жена. мне просто надо знать, куда я крашу.", .at = Point { 0.45f, 0.82f }, .join = true, .width = 0.7f, .tailAt = Point { 0.5f, 0.1f } });
        co_return true;
    }
    co_await yara(Say { .text = "ага. значит, я тут просто кошек рисую.", .at = Point { 0.5f, 0.1f }, .width = 0.6f, .tailAt = Point { 0.5f, 0.3f } });
    co_await yara(Say { .text = "норм. спасибо, что сразу сказал.", .at = Point { 0.45f, 0.82f }, .join = true, .width = 0.6f, .tailAt = Point { 0.5f, 0.1f } });
    co_return false;   // she stepped back: friends tonight, whatever he asks at the door
}

/// The move route (the one-way ticket is bought): her «а та, из Москвы?» gets the truth, no menu; she takes it her way and
/// keeps tonight open without promises. Barsuk learns it later on the balcony (Farewell.cpp), from him.
Scene<> movingAsked() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::friday::py_balcony_ask, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "а та, из Москвы?", .at = Point { 0.57f, 0.12f }, .tailAt = Point { 0.38f, 0.26f } });
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::friday::py_balcony_ask, .focus = { 0.8f, 0.3f }, .zoom = 1.8f });
    co_await papik(Say { .text = "завтра еду к ней. билет уже есть. насовсем.", .at = Point { 0.3f, 0.6f }, .width = 0.4f, .tailAt = Point { 0.55f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::friday::py_balcony_ask, .focus = { 0.32f, 0.35f }, .zoom = 1.8f });
    co_await yara(Say { .text = "…ясно. спасибо, что сам сказал.", .at = Point { 0.5f, 0.1f }, .width = 0.6f, .tailAt = Point { 0.5f, 0.3f } });
    co_await yara(Say { .text = "тогда сегодня без обещаний. и без «потом».", .at = Point { 0.45f, 0.82f }, .join = true, .width = 0.7f, .tailAt = Point { 0.5f, 0.1f } });
}

/// The door: Barsuk's two foil squares and «спроси хотя бы», his question, her answer. → she goes home with him.
/// `open`: she did not step back on the balcony (he did not say he likes Nika).
Scene<bool> leave(Ledger& L, bool open) {
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::friday::py_condoms, .focus = { 0.5f, 0.45f } });
    co_await barsuk(Say { .text = "держи. на всякий случай.", .kind = BubbleKind::WHISPER, .at = Point { 0.86f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.3f } });
    co_await papik(Say { .text = "ты ебанулся?", .kind = BubbleKind::WHISPER, .at = Point { 0.15f, 0.14f }, .tailAt = Point { 0.28f, 0.28f } });
    // his answer on a strip of his grin: on the wide frame it stood right of «ты ебанулся?», read before it
    panel({ .rect = { 0, 0.34f, 1, 0.2f }, .bg = img::friday::py_condoms, .focus = { 0.62f, 0.25f }, .zoom = 2.f });
    co_await barsuk(Say { .text = "немножко.", .kind = BubbleKind::WHISPER, .at = Point { 0.88f, 0.22f }, .tailAt = Point { 0.66f, 0.5f } });
    // under it, right of his face: on the left the chain's tail ran across his eyes and the box onto the other face
    co_await barsuk(Say { .text = "так ты спроси хотя бы, поедет она с тобой или нет.", .kind = BubbleKind::WHISPER, .at = Point { 0.8f, 0.68f }, .join = true, .width = 0.36f, .tailAt = Point { 0.88f, 0.22f } });

    panel({ .rect = { 0, 0.54f, 1, 0.46f }, .bg = img::friday::py_hall, .focus = { 0.5f, 0.45f } });
    const auto exit = co_await choose<ch7::YaraExit>(L, {
        { .text = "«…поедешь ко мне?»", .pick = ch7::YaraAsk {} },
        { .text = "«до такси провожу»", .pick = ch7::YaraWalk {} },
    });
    const bool ask = std::holds_alternative<ch7::YaraAsk>(exit);
    co_await papik(Say { .text = ask ? "…поедешь ко мне?" : "до такси провожу.", .at = Point { 0.88f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.75f, 0.2f } });
    // gymWithYara ← ch7::GymYes «давай. буду в семь» (05_beforeparty/06_homebody/Homebody.cpp yaraOffer): without her
    // mornings at the gym the Friday stays friendly, «не сегодня» below
    const auto yes = KN_WHY(ask && open && gymWithYara(L) && L.bonds.papikBondToYara >= Thresholds::yaraGoesHome);
    if (yes) {
        L.apply(ch7::YaraHome {});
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

Scene<bool> c7PartyYara(Ledger& L, Ch7Result& r) {
    KN_RECALLS(L, Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA, "«в кружке. сидел в углу, пришлось забрать»: how they met at the workshop");
    co_await arrive();
    co_await balcony(L);
    bool open = true;
    if (r.movedToNika()) {
        co_await movingAsked();
        co_await c7Farewell(L, r);   // the party ends, he says it to Barsuk; then the door
    } else {
        KN_IF(L.moments.has(Moment::PAPIK_VISITED_NIKA)) open = co_await moscow(L);
    }
    co_return co_await leave(L, open);
}

}   // namespace story

KN_SANDBOX(c7_party_yara) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // ch7::GymYes: her «поеду» needs it
    story::Ch7Result r { .yara = story::ch7::YaraCalled {}, .friday = story::ch7::FridayYara {} };
    co_await story::c7PartyYara(L, r);
}

/// The farewell route: the one-way ticket is bought, the party holds the farewell between the balcony and the door.
KN_SANDBOX(c7_party_yara_moving) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // ch7::GymYes: her «поеду» needs it
    story::Ch7Result r { .yara = story::ch7::YaraCalled {}, .move = story::ch7::Move::TICKET, .friday = story::ch7::FridayYara {}, .yaraCame = true };
    co_await story::c7PartyYara(L, r);
}

/// The same party after the guest trip to Nika: «а та, из Москвы?»
KN_SANDBOX(c7_party_yara_moscow) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // ch7::GymYes: her «поеду» needs it
    L.moments.add(story::Moment::PAPIK_VISITED_NIKA);
    story::Ch7Result r { .yara = story::ch7::YaraCalled {}, .friday = story::ch7::FridayYara {} };
    co_await story::c7PartyYara(L, r);
}
