// Pseudo-endings 🖼 «Камори» and 🚫 «БАН» (docs/chapters/09-epilogues.md).
// The ending card returns to the menu; the player continues from a save («хм, ну ладно»).
#include "Parts.h"
#include "Screens.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

// 🖼 the author: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Out of her world into
// his flat, and the prologue's night again, frame for frame (00_prologue/Night.cpp, Loop.cpp): every picture is an edit of a
// prologue frame with its camera, a brush and a canvas instead of the IDE; the captions quote the prologue. He thinks he
// has changed («я теперь художник»), the pictures say he has not. The ending card returns to the save: «хм, ну ладно».
Scene<> pseudoKamori(const Ledger& L, const world::care::Result& ch5) {
    stopMusic();
    const Screen phone { .kind = ScreenKind::PHONE, .title = "03:12", .notifications = {   // newest on top, as in Loop
        { "Ника", "ты живой вообще? неделю молчишь" },
        { "Барсук", "тусич прошёл. ты так и не ответил" },   // a week after his evening, as Nika's «неделю молчишь» (full-w6-I1 p30): the Friday went by, his «ближе к делу скажу» never came
        // the circle asks either way; Yara only if she would write to him at all (yaraCalls: talked at the workshop, a warm
        // bond; a cold Yara has no reason to, owner 2026-12-06), otherwise his sister
        yaraCalls(L) ? Notification { "Яра", "в субботу кружок. тебя ждать?" } : Notification { "Ира", "в субботу кружок. опять не придёшь? :D" },
        // the prologue's text word for word, unless he named her a girl in ch8 «Родители»: mum knows there is one
        ch5.namedAGirlToParents() ? Notification { "Мама", "ну как там твоя девушка? привёз бы хоть раз" } : Notification { "Мама", "ну как, нашёл кого-нибудь?" },
    } };

    // the rhyme in one spread: the same chair, the same pose, the same night
    page(Transition::FADE);   // time passes (w15: недели за мольбертом)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::prologue::room, .focus = { 0.5f, 0.45f }, .tone = Tone::MONO });
    co_await narrate("В самом начале было так. Ночь. Однушка. Стол. Монитор.", Point { 0.2f, 0.14f }, 0.34f);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::kamori_room_rest, .focus = { 0.5f, 0.45f } });
    co_await narrate("Теперь так. Ночь. Однушка. Стол. Мольберт.", Point { 0.2f, 0.14f }, 0.34f);

    // 00_prologue/Night.cpp page 2: the face, the hands («тык. тык-тык.» / «Так.»), the cold plate («Потом.»)
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::invitation::kamori_face, .focus = { 0.55f, 0.45f } });
    co_await narrate("Белая майка. Мешки под глазами. Краска на щеке.", Point { 0.2f, 0.16f }, 0.34f);
    panel({ .rect = { 0, 0.4f, 1, 0.32f }, .bg = img::invitation::kamori_hands, .focus = { 0.5f, 0.6f } });
    co_await sfx("пшш-пшш", Point { 0.7f, 0.15f });
    co_await papik(Say { .text = "Так", .kind = BubbleKind::THOUGHT, .at = Point { 0.24f, 0.12f }, .tailAt = Point { 0.1f, 0.22f } });   // over his shoulder: to his head at the left edge
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::invitation::kamori_desk, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Потом", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.8f }, .tailAt = Point { -0.02f, 0.95f } });   // from his chair off the frame

    // 00_prologue/Loop.cpp: the phone buzzes, he doesn't open it; and Kuni is not among them
    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.34f }, .bg = img::prologue::phone_lock, .focus = { 0.4685f, 0.4689f }, .zoom = 2.6912f });
    screen(phone); screenArea({ 0.3492f, 0.3067f, 0.1733f, 0.3444f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.825f, 0.15f });   // low right, off the screen: at 0.04 the lettering stood above the page top (layout pass 3)
    panel({ .rect = { 0, 0, 0.45f, 0.34f }, .bg = img::prologue::face_wistful, .focus = { 0.64f, 0.42f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Не сейчас", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.12f }, .tailAt = Point { 0.42f, 0.3f } });   // over his head, off the face
    // closer and taller: at 1.45 in a 0.26 strip the four messages were too small to read (full-w8-I1 p31)
    panel({ .rect = { 0, 0.34f, 1, 0.3f }, .bg = img::prologue::phone_lock, .focus = { 0.4206f, 0.4691f }, .zoom = 2.7f });
    screen(phone); screenArea({ 0.3084f, 0.3072f, 0.1973f, 0.2367f });
    co_await narrate("Четыре непрочитанных. Он знает, что в них. Поэтому не открывает.", Point { 0.875f, 0.375f });
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::prologue::cat, .focus = { 0.55f, 0.4f } });
    co_await narrate("От Куни ничего. Она там, в системнике, под спящим котом. К ней он тоже больше не заходит.", Point { 0.2f, 0.5f }, 0.34f);

    // the portraits piling up; his thought against the pictures; the loop without break
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::invitation::kamori_stack, .focus = { 0.5f, 0.45f } });
    co_await narrate("Камори. Ещё Камори. Ещё.", Point { 0.13f, 0.12f }, 0.22f);
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.25f }, .bg = img::invitation::kamori_face, .focus = { 0.6f, 0.45f }, .zoom = 1.3f });
    co_await papik(Say { .text = "я теперь художник", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.2f }, .tailAt = Point { 0.45f, 0.4f } });
    co_await papik(Say { .text = "не то что раньше", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.72f }, .join = true });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.25f }, .bg = img::prologue::clock, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "утром отвечу. всем.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.2f }, .tailAt = Point { -0.05f, 0.1f } });   // he is off the frame, left
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::invitation::kamori_room_rest, .focus = { 0.84f, 0.38f }, .zoom = 1.8f });
    co_await kamori(Say { .text = "ну ещё один слой", .at = Point { 0.85f, 0.233f }, .tailAt = Point { 0.68f, 0.3f } });   // the portrait speaks in his voice
    // his «хм» answers the portrait right under it, then the prologue's line by the airbrush in his hand (w5 I1: a box stood between them)
    co_await narrate("А он: «хм, ну ладно».", Point { 0.375f, 0.425f }, 0.3f);
    // co_await narrate("Аэрограф снова в руке. Начинать без сил он умеет. С «хватит» у него хуже.", Point { 0.325f, 0.6615f }, 0.36f);
    tell(L, EndingReached { EndingId::KAMORI });
    co_await ending(endingArgs(EndingId::KAMORI));
}

// Out of interlude III: she is invisible at his phone in his bedroom, he sleeps. The block is his rule, an auto-reply
// he built in himself, not him awake (reader wave w6-C: «всё. бан.» in his voice while he slept, and on a dressed Kuni in
// the library: who banned her and why was unclear; the black block also stuck out past the phone).
Scene<> pseudoBan(const Ledger& L) {
    stopMusic();
    page();
    // the blow: the whole page is the phone, close, with focus lines, and the «бзз» is on the phone (w8 leftovers: the
    // wide room frame had no hit, and «БЗЗ» by the window read as the rain)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::interlude3::phone_air, .focus = { 0.504f, 0.42f }, .zoom = 2.4f });
    fx(Fx::FOCUS);
    screen(Screen { .kind = ScreenKind::PHONE, .title = "03:40", .notifications = {
        { "автоответ", "всё. бан." },
        { "система", "Вы были заблокированы" },
    } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.55f, 0.6f });   // the ban lands with a sound (reader wave w7-C), on the phone: in the empty screen under the notifications (layout pass 3: at the corner it covered «03:40» and ran off the page right in English)
    // the count is every ■■■■ since the first day, aloud ones too, not the lines of this note (reader wave w7-C, both
    // readers counted 12 lines against «тринадцатый раз»)
    co_await narrate("Тринадцатый ■■■■ за всё время. Он спит. Отвечает его же правило: на тринадцатый — бан.", Point { 0.8f, 0.1f }, 0.36f);   // which rule (reader review w10 c: «why do notes ban?»)
    // the blow felt, not only explained: the author's line (2026-11-21)
    co_await kuni(Say { .text = "ой… меня забанил создатель.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.5f }, .width = 0.28f, .tailAt = Point { 1.05f, 0.56f } });   // invisible: the trail leaves the frame
    // two joined clouds, not one of eight lines on the bottom frame (w17 c)
    co_await kuni(Say { .text = "он же сам так всё устроил:", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.71f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.72f } });   // invisible: the trail leaves the frame
    co_await kuni(Say { .text = "я его забанить не могу, а он меня — запросто. честно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.7911f, 0.85f }, .join = true, .width = 0.34f, .noTail = true });
    tell(L, EndingReached { EndingId::BAN });
    co_await ending(endingArgs(EndingId::BAN));
}

}   // namespace story

KN_SANDBOX(ep_kamori) { co_await story::pseudoKamori(story::Ledger {}, story::world::care::Result {}); }

// he told mum «у меня есть девушка… Ника» in ch8: her text on his phone asks about the girl
KN_SANDBOX(ep_kamori_named) { co_await story::pseudoKamori(story::Ledger {}, story::world::care::Result { .parents = story::world::second_week::ParentsNika {} }); }
KN_SANDBOX(ep_ban) { co_await story::pseudoBan(story::Ledger {}); }
