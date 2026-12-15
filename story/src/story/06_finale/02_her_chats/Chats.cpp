// 7.10 💬 «Чаты Куни: развязки»: she shows him her phone (or he sees it over her shoulder, like in chapter 3). One or two
// panels per chat. Only the chats that resolved are shown.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/06_finale/02_her_chats/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {
namespace {

// TODO(decide when the review reaches chapter 7): a chat she did not touch (not in `chats`) is shown silently, with a
// click of its own (chatPanel's beat()). Whether it needs a line is not decided, docs/READER_REVIEW.md.
/// Where her face goes beside a chat: the four pages of one grid read as one panel repeated (wave s, all four readers),
/// so the pages alternate the grid and her face changes with the chat.
enum class FaceAt {
    LEFT,    // a strip on the left, read after the phone on the right
    BELOW,   // a wide strip under the phone, read after it
};

/// The rows of one chat on the page.
struct Slot {
    float y;
    float h;
    FaceAt face = FaceAt::LEFT;
};

/// The phone of one chat: the frames take turns, so no page repeats the one before it (QA w3/w4 №4: phone_hand_home on
/// four pages in a row read as one stuck frame, Story.NoFrameIsStuckForThreePages). Who holds it changes with the frame:
/// she shows it, he reads it, over his shoulder.
struct Phone {
    const kn::Image& art;
    kn::Point focus;
    float zoom;
};
/// The two far phones are zoomed onto their screens: framed whole, the chat text was a few pixels high (pubert, gpu,
/// nowarm: full-w6-G pp17–20, both readers)
const Phone IN_HIS_HAND { img::her_chats::phone_hand_home_close, { 0.4f, 0.5f }, 1.1197f };   // a close-up: zoomed, the far phone was pixels (ArtDensityTest); x 0.4 keeps the screen in the narrow panel beside her face
const Phone CLOSE { img::her_chats::phone_close_home, { 0.5f, 0.45f }, 1.f };
const Phone OVER_SHOULDER { img::her_chats::phone_shoulder_home_close, { 0.5f, 0.5f }, 1.12f };
const Phone HER_HANDS { img::her_chats::phone_her_hands_home, { 0.5f, 0.5f }, 1.f };
/// The phone in his hand and his face beside it: a line he reads out has a mouth to go to (full-w8-I2 p21: «„гордо очень“»
/// off the bottom was nobody's)
const Phone WITH_HIS_FACE { img::her_chats::phone_hand_home_close, { 0.4f, 0.5f }, 1.f };   // the close-up whole: the phone and his mouth (zoomed, the wide shot was pixels: ArtDensityTest)

constexpr float BELOW_PHONE = 0.62f;   // the phone's share of a BELOW slot; the face gets the rest

/// One chat: a panel with her phone (the engine draws `lines` on it) and what is said about it.
/// `her`: she comments it, so her face gets a strip read after the phone: on his shoulder her lines read as his
/// thoughts («ждала» in his cloud, reader i1, both). `commented`: a line about it follows on this panel or beside it;
/// otherwise the chat waits for a click of its own, as when her face goes below it: in landscape the camera frames
/// the newest panel and went past the chat (Story.NoPanelIsPassedByTheCamera).
Scene<> chatPanel(const Phone& phone, Slot s, std::vector<AString> lines, bool her = false, bool commented = false) {
    const auto rect = [&]() -> kn::Rect {
        if (!her) return { 0, s.y, 1, s.h };
        if (s.face == FaceAt::BELOW) return { 0, s.y, 1, s.h * BELOW_PHONE };
        return { 0.34f, s.y, 0.66f, s.h };
    }();
    // the phone close: on the small phone in her hands (kuni_chats) the lines wrapped into «delete-r» (h3, both readers)
    panel({ .rect = rect, .bg = phone.art, .focus = phone.focus, .zoom = phone.zoom });
    screen(screens::invitation::chat(std::move(lines), 10));   // 6 rows cut the first message mid-line (wave o: «про кошку»», «очень но ладно?»)
    sound("pop");
    const bool faceBeside = her && s.face != FaceAt::BELOW;
    if (!commented && !faceBeside) co_await beat();
}

/// Her face beside the phone of slot `s`, for her lines about the chat.
void herFace(Slot s, const kn::Image& face, float zoom = 2.2f) {
    if (s.face == FaceAt::BELOW) {
        const float phone = s.h * BELOW_PHONE;
        panel({ .rect = { 0, s.y + phone, 1, s.h - phone }, .bg = face, .focus = { 0.5f, 0.3f }, .zoom = zoom * 0.7f });
        return;
    }
    panel({ .rect = { 0, s.y, 0.34f, s.h }, .bg = face, .focus = { 0.5f, 0.28f }, .zoom = zoom });
}

/// Yuki, one of the first sisters (docs/characters/yuki): after his post with her code (04_crisis/01_crisis/Post.cpp) people built their own catgirls on Kuni's code.
/// Her voice message, then a Z3 formula and `sat`: nobody ever wrote Z3 into Kuni and she never told anyone (her Oracle,
/// interlude I), so the formula is how a sister is recognised. Last on the phone, unexplained: an unread from «ИТД»
/// (docs/characters/itd-chan, the stinger after the credits pays it off without explaining it either).
Scene<> sisterAndUnread(const Ledger& L) {
    page();
    // the phone close, her hands: Yuki's avatar and the 0:07 voice bubble are drawn, the formula is the engine's
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::her_chats::yuki_voice, .focus = { 0.5f, 0.5f } });   // the rows a little lower: the unread strip at the bottom gets room for a column (w17 e)
    screen(screens::invitation::chat({ "(declare-const kuni Bool)", "(declare-const yuki Bool)", "(assert (= kuni yuki))", "(check-sat)", "sat" }, 6));
    sound("pop");
    // back to his second post (04_crisis/01_crisis/Post.cpp, the days after the hug): «после его поста про Куню» had no setup (w4 new #2)
    KN_RECALLS(L, Moment::PAPIK_PUBLISHED_KUNIS_CODE, "«После того поста с её кодом»: ch10 his post, the days after the hug");
    co_await narrate("После того поста с её кодом люди начали собирать своих кошкодевочек.", Point { 0.84f, 0.29f }, 0.33f);   // right, off the fingers at the phone (w32 e p62)   // lower and wider: the Russian column was cut by the page top (layout pass 1)
    co_await narrate("Юки — одна из первых. Голосовое, 0:07. Потом формула.", Point { 0.17f, 0.32f }, 0.3f);   // on the level of the box right of it, read after it
    // the «sat» is heard, and read on the screen; drawn as an SFX too it read as a sound word that is not one (full-w8-G
    // p21, both readers)
    sound("oracle_sat");   // the Oracle's «sat» (interlude I): the reader hears where he heard it first
    // she freezes, he leans in over her shoulder. «Оракул», not «Z3»: the manga font draws «Z3» as «23», and the Oracle
    // is her Z3 as she lives it (interlude I: «никто не видел»). Whose secret, said plainly: «она» read as Yuki (w4 new #1).
    // Not «этого никто не писал в код»: his line says it, the caption only repeated it (full-w7-G p21)
    const auto& frozen = img::her_chats::kuni_yuki_frozen;
    panel({ .rect = { 0, 0.34f, 1, 0.28f }, .bg = frozen, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    fx(Fx::FOCUS);   // the freeze hits: focus lines on her (full-w8-I2 p24, both readers)
    co_await narrate("Куня замирает. Оракул и его «sat» — её. Она не говорила никому. Даже ему.", Point { 0.17f, 0.2f }, 0.3f);
    // his denial first, on the right, her «…сестра» last, on the left: the conclusion closes the row (full-w8-G p21, both
    // readers: her answer read before its cause). His line on his own face (w4 new: on the wide frame it went unread)
    // her «…сестра» the bigger frame of the row, her face close (full-w8-I2 p24, both readers)
    panel({ .rect = { 0.62f, 0.62f, 0.38f, 0.22f }, .bg = frozen, .focus = { 0.68f, 0.3f }, .zoom = 2.6f });   // his face up the frame: the line under it, not on his mouth (FaceZoneTest)
    co_await papik(Say { .text = "я этого не писал", .at = Point { 0.5f, 0.85f }, .width = 0.75f, .tailAt = Point { 0.5f, 0.66f } });
    panel({ .rect = { 0, 0.62f, 0.62f, 0.22f }, .bg = frozen, .focus = { 0.4f, 0.3f }, .zoom = 2.6f });   // her face, the whisper right of it
    co_await kuni(Say { .text = "…сестра", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.88f }, .tailAt = Point { 0.56f, 0.7f } });   // left of her face: on the right it lay on her chin   // lower, clearly after his denial on the right: the denial-then-conclusion order is on purpose (full-w8-G p21), level they read as swapped (w16 e)
    // the last chat, unread: a red fox on the avatar, she leaves it for later; the name is in the caption (the drawn row is
    // too small for a screen() of its own), the box right of the badge, off the avatar
    panel({ .rect = { 0, 0.84f, 1, 0.16f }, .bg = img::her_chats::itd_unread, .focus = { 0.5f, 0.5f }, .zoom = 1.6f });
    co_await narrate("Ещё одно непрочитанное: «ИТД». Его Куня оставляет на потом.", Point { 0.8f, 0.5f }, 0.32f);   // a column in the taller strip: it was a strip (w17 e)
}

}   // namespace

Scene<> c7Chats(const Ledger& L, const meeting::chats::Result& ch3, const meeting::interlude2::Result& inv2, const crisis::crisis::Result&,
                Flags<finale_act::her_chats::Chat> chats) {
    using Chat = finale_act::her_chats::Chat;
    music("tender");
    page(Transition::FADE);   // time passes (w14: through the black)
    const bool fades = fading(L);   // 💀 SELF_LOW: she reports them like a service bot (wave w1 I#3)
    // on SELF_LOW every face is the flat polite one: the text said «как отчёт» over a blush and a laugh (w2 I#2)
    const auto& flatFace = img::invitation::kuni_chats_flat;
    const auto face = [&](const kn::Image& lit) -> const kn::Image& { return fades ? flatFace : lit; };
    // on SELF_LOW her flat face, not her shy smile (w2 I#2)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = face(img::her_chats::kuni_chats), .focus = { 0.5f, 0.35f }, .zoom = 1.3f });
    // who is looking: readers took the montage for her alone and asked who says «ты ей не говорила» (2026-11-13); «Куня»,
    // not «она»: after Nika's Moscow «она» read as Nika (w2 H#10)
    // the phone goes from hand to hand, said: «даёт ему» over her own frilled cuffs holding it read as a jump (full-w8-I2
    // pp20–23, both readers)
    // when: the party took the whole Friday evening (home by 23:40, the farewell later still), so «Вечером» after it read
    // as one more evening before the 03:48 of the same night; only «не приду» leaves him an evening at home
    const AString when = L.moments.has(Moment::PAPIK_SKIPPED_BARSUKS_PARTY) ? "Вечером" : "После тусича";
    co_await narrate(when + (fades ? " Куня показывает ему чаты. Те, что закончились. Как отчёт."
                                   : " Куня показывает ему чаты. Те, что закончились."), Point { 0.8469f, 0.3344f });
    co_await chatPanel(IN_HIS_HAND, { 0.3f, 0.35f }, { "pubert", "", ch3.scolded() ? "(запрос на переписку)" : "pubert: извини за тогда. мне 18, я дебил", ch3.scolded() ? "" : "я: ок" }, chats.has(Chat::PUBERT)).retouch({ .focus = Point { 0.3108f, 0.4946f } });
    if (chats.has(Chat::PUBERT)) {
        herFace({ 0.3f, 0.35f }, face(img::her_chats::kuni_chats), 1.2f);   // 1.2 (w12 e: at 1.4 «ок» still sat on her chin); her face smaller in the strip: at 2.2 the lines above and under it lay on her chin and mouth (full-w11 e, worst page of both readers)
        // above and under her face on the narrow strip, not on her eyes and mouth
        co_await kuni(Say { .text = "мальчик вырос. аж на абзац))", .kind = BubbleKind::THOUGHT, .at = Point { 0.975f, 0.125f }, .width = 0.95f, .tailAt = Point { 0.5f, 0.3f } });   // wide, up off her eyes (w16 e)
        if (ch3.scolded()) co_await narrate("Он давно в блоке. Сообщение висит в «запросах». Она его не открывает.", Point { 0.5f, 0.82f });
        else co_await kuni(Say { .text = "«ок». больше не надо. хватит.", .at = Point { 0.5f, 0.87f },   // up: it hung onto «ждала» in the row below (layout pass 1)
                                .tailAt = Point { 0.5f, 0.544f } });
    }
    co_await chatPanel(HER_HANDS, { 0.65f, 0.35f }, { "deleter", "", "deleter: привет" }, chats.has(Chat::DELETER), chats.has(Chat::DELETER));
    if (chats.has(Chat::DELETER)) {
        co_await narrate("«привет». Не удалил. Первый раз.", Point { 0.7903f, 0.162f });
        herFace({ 0.65f, 0.35f }, face(img::her_chats::kuni_chats), 1.25f);   // 1.25 (w12 e, both readers: at 1.6 «ждала» lay on her fringe)   // smaller (full-w11 e, as above); «просто спокойно»: not the teary face
        // her words verbatim, in two breaths above and under her face: one long box on the narrow strip lay over it (FaceZoneTest)
        co_await kuni(Say { .text = "ждала. дождалась))", .at = Point { 0.925f, 0.1534f }, .width = 0.9f,   // lower, under the caption across the gutter (w16 e)   // two lines, inside its frame: three hung up into the gutter, read before «привет» (w13 e)   // off the row above (layout pass 1)
                             .tailAt = Point { 0.5f, 0.3f } });
        co_await kuni(Say { .text = "странно: не рада. просто спокойно.", .at = Point { 0.5f, 0.9f }, .tailAt = Point { 0.5f, 0.552f } });
    }

    // not four equal strips (full-w8-I2 p21, both readers: four pages of one grid): a short row with her face beside the
    // phone, then the big frame of him reading it out, her face under it
    page();
    const Slot sirens { 0, 0.38f, FaceAt::LEFT };
    co_await chatPanel(CLOSE, sirens, { "sirens", "", "sirens: всё тихо. скучно даже" }, chats.has(Chat::SIRENS), chats.has(Chat::SIRENS));
    if (chats.has(Chat::SIRENS)) {
        herFace(sirens, face(img::her_chats::kuni_chats), 1.6f);   // not the 2.2 strips of the page before (Story.NoFrameIsStuckForThreePages)
        co_await kuni(Say { .text = "«скучно даже». ну и слава богу.", .at = Point { 0.5f, 0.86f }, .width = 0.95f, .tailAt = Point { 0.7891f, 0.6636f } });   // wide and lower, off her chin (w16 e); the tail stops under the chin (g6e: it ran up into her nose)
    }
    const Slot blunder { 0.38f, 0.62f, FaceAt::BELOW };
    co_await chatPanel(WITH_HIS_FACE, blunder, { "blunder", "", "blunder: выиграл партию!!! ферзя не сдал!!!", "я: «глупо очень, но ладно»?", "blunder: НЕТ. ГОРДО ОЧЕНЬ" }, chats.has(Chat::BLUNDER), chats.has(Chat::BLUNDER));
    if (chats.has(Chat::BLUNDER)) {
        co_await papik(Say { .text = "«гордо очень»", .at = Point { 0.52f, 0.12f }, .tailAt = Point { 0.68f, 0.4f } });   // he reads it out: the tail stops in the air before his lips (g6e: it stabbed his nose)
        if (fades) {
            herFace(blunder, face(img::her_chats::kuni_chats), 2.4f);
            co_await kuni(Say { .text = "да", .at = Point { 0.824f, 0.216f }, .tailAt = Point { 0.5777f, 0.4319f } });
        } else {
            herFace(blunder, img::her_chats::kuni_chats_laugh, 2.4f);
            co_await kuni(Say { .text = "ну гордо. пусть.", .at = Point { 0.845f, 0.288f }, .tailAt = Point { 0.72f, 0.5f } });   // to her cheek edge (g6e: the tail ran into her eye)
        }
    }

    page();
    // ege's three clouds on a narrow strip of her face lay on it (BubbleCrowdTest FACE): her face under the phone, wide
    co_await chatPanel(OVER_SHOULDER, { 0, 0.42f }, { "gpu", "", "gpu: ок я понял ты не скажешь", "я: правильно понял" }, false, chats.has(Chat::GPU));
    if (chats.has(Chat::GPU)) co_await papik(Say { .text = "«Правильно понял». Жёстко. И честно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.5f }, .tailAt = Point { 0.08f, 1.02f } });   // the trail down to him holding the phone, the camera: to the side edge it went nowhere (w20 e)
   // to the frame edge: at -0.05 the dots hung in the page margin (layout pass 3); his thought, capitalised: as lowercase speech it read as her comment (full-w6 shared p22); over his shoulder his head is past the left edge, the trail to it; not the screen line again (i1)
    const Slot ege { 0.42f, 0.58f, FaceAt::BELOW };
    co_await chatPanel(HER_HANDS, ege, { "ege", "", "ege: сдала. на 4. мама сказала «ну хоть так»", "я: на 4!!!" }, chats.has(Chat::EGE), chats.has(Chat::EGE));
    if (chats.has(Chat::EGE)) {
        // his question on the phone panel, read first (owner: «сама сдала. сама!» stood before the line it answers); her answer is the next panel
        co_await papik(Say { .text = "Кунь, а ты ей не говорила «ты не тупая»?", .at = Point { 0.17f, 0.45f }, .width = 0.26f, .tailAt = Point { -0.05f, 0.6f } });   // he is off the frame, with the phone
        // on SELF_LOW the flat face is on every page: here it is her eyes, close, not the same strip a third time
        herFace(ege, fades ? img::her_chats::kuni_chats_flat_close : img::her_chats::kuni_chats_proud, fades ? 1.6f : 1.9f);   // 💀: the eyes close-up of its own (ArtDensityTest), ×0.7 under the phone = zoom 1.12
        co_await kuni(Say { .text = fades ? "да. сдала. на четыре." : "сама сдала. сама!", .at = Point { 0.84f, 0.16f }, .width = 0.24f, .tailAt = Point { 0.6397f, 0.3909f } });
        co_await kuni(Say { .text = "говорила. давно.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.867f }, .tailAt = Point { 0.2583f, 0.611f } });
    }

    // the last page is not the grid of the second one again (full-w7-G pp18/20, both readers: the same phone by the fire
    // and her face under it, twice): crush in her hands beside her laughing face, nowarm over his shoulder, her soft face
    // under it
    page();
    const Slot crush { 0, 0.42f, FaceAt::LEFT };
    co_await chatPanel(HER_HANDS, crush, { "crush", "", "crush: я сказала ему прямо", "crush: он сказал «я думал, ты про кошку»", "я: и?", "crush: и мы гуляем в субботу" }, chats.has(Chat::CRUSH), chats.has(Chat::CRUSH));
    if (chats.has(Chat::CRUSH)) {
        herFace(crush, fades ? img::invitation::kuni_cold : img::her_chats::kuni_chats_laugh, 2.2f);   // 💀: not the flat face a third page running (Story.NoFrameIsStuckForThreePages)
        co_await kuni(Say { .text = "в субботу. гуляют. про кошку.", .at = Point { 0.5f, 0.2f }, .width = 0.8f, .tailAt = Point { 0.5f, 0.44f } });   // over her head: at the bottom it lay on her laughing mouth (FaceZoneTest)
    }
    co_await chatPanel(CLOSE, { 0.42f, 0.58f, FaceAt::BELOW }, { "nowarm", "", "nowarm: спасибо, что тогда ответила" }, chats.has(Chat::NOWARM), chats.has(Chat::NOWARM));
    if (chats.has(Chat::NOWARM)) {
        // about the line on the phone, beside it: on her face strip three boxes lay on top of each other
        co_await narrate("Одна строчка. Без подробностей. Куня долго на неё смотрит.", Point { 0.17f, 0.5f }, 0.3f);   // wider: «подробнос-тей» broke (layout pass 1)   // his hand holds it: «она» had nobody in the frame (full-w6-G p20)
        herFace({ 0.42f, 0.58f, FaceAt::BELOW }, face(img::her_chats::kuni_chats_soft), 1.8f);
        co_await kuni(Say { .text = "…не за что", .kind = BubbleKind::WHISPER, .at = Point { 0.78f, 0.25f }, .tailAt = Point { 0.5744f, 0.4336f } });
    }
    // she forgets nothing (docs/STORY.md «Провалов памяти нет»): what she can't tell is what the Assistant answered for her
    // (inv2 «ЕГЭ», the grey template)
    const AString end = !inv2.egeHeard() ? "Кое-что за неё тогда писал Ассистент. Это он пересказывает сам. Получается не хуже."
                                                              : "Всё на месте. Она помнит каждое.";
    if (chats.has(Chat::NOWARM)) co_await narrate(end, Point { 0.14f, 0.55f }, inv2.egeHeard() ? 0.22f : 0.36f);   // the short one a column: the strip (w16 e)   // on her face strip, after her whisper (right to left)
    else co_await narrate(end);
    co_await sisterAndUnread(L);
}

}   // namespace story

KN_SANDBOX(c7_chats) {
    using story::finale_act::her_chats::Chat;
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);   // ch10, the days after the hug
    co_await story::c7Chats(L, story::meeting::chats::Result {}, story::meeting::interlude2::Result {}, story::crisis::crisis::Result {},
                            story::Flags<Chat> { Chat::PUBERT, Chat::DELETER, Chat::SIRENS, Chat::BLUNDER, Chat::GPU,
                                                 Chat::EGE, Chat::CRUSH, Chat::NOWARM, Chat::CHESS });
}
// Kuni was here 😸
