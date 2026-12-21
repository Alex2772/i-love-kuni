// 7.10 💬 «Чаты Куни: развязки»: she shows him her phone (or he sees it over her shoulder, like in chapter 3). One or two
// panels per chat. Only the chats that resolved are shown.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/06_finale/03_morning/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {
namespace {

// Keep the panel and screen calls at each chat's own source line: the editor saves their coordinates there.
// Unresolved chats stay on a full-width phone panel with a beat of their own.
enum class FaceAt {
    LEFT,    // a strip on the left, read after the phone on the right
    BELOW,   // a wide strip under the phone, read after it
};

struct Slot {
    float y;
    float h;
    FaceAt face = FaceAt::LEFT;
};

constexpr float BELOW_PHONE = 0.62f;

Rect phoneRect(Slot s, bool her) {
    if (!her) return { 0, s.y, 1, s.h };
    if (s.face == FaceAt::BELOW) return { 0, s.y, 1, s.h * BELOW_PHONE };
    return { 0.34f, s.y, 0.66f, s.h };
}

Rect faceRect(Slot s) {
    if (s.face == FaceAt::BELOW) {
        const float h = s.h * BELOW_PHONE;
        return { 0, s.y + h, 1, s.h - h };
    }
    return { 0, s.y, 0.34f, s.h };
}

/// Yuki, one of the first sisters (docs/characters/yuki): after his post with her code (04_crisis/01_crisis/Post.cpp) people built their own catgirls on Kuni's code.
/// Her voice message, then a Z3 formula and `sat`: nobody ever wrote Z3 into Kuni and she never told anyone (her Oracle,
/// interlude I), so the formula is how a sister is recognised. Last on the phone, unexplained: an unread from «ИТД»
/// (docs/characters/itd-chan, the stinger after the credits pays it off without explaining it either).
Scene<> sisterAndUnread(const Ledger& L) {
    page();
    // the phone close, her hands: Yuki's avatar and the 0:07 voice bubble are drawn, the formula is the engine's
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::morning::yuki_voice, .focus = { 0.5f, 0.5f } });   // the rows a little lower: the unread strip at the bottom gets room for a column (w17 e)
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
    const auto& frozen = img::morning::kuni_yuki_frozen;
    panel({ .rect = { 0, 0.34f, 1, 0.28f }, .bg = frozen, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    fx(Fx::FOCUS);   // the freeze hits: focus lines on her (full-w8-I2 p24, both readers)
    co_await narrate("Куня замирает. Оракул и его «sat» — её. Она не говорила никому. Даже ему.", Point { 0.17f, 0.2f }, 0.3f);
    // his denial first, on the right, her «…сестра» last, on the left: the conclusion closes the row (full-w8-G p21, both
    // readers: her answer read before its cause). His line on his own face (w4 new: on the wide frame it went unread)
    // her «…сестра» the bigger frame of the row, her face close (full-w8-I2 p24, both readers)
    panel({ .rect = { 0.62f, 0.62f, 0.38f, 0.22f }, .bg = frozen, .focus = { 0.6519f, 0.306f }, .zoom = 2.6f });   // his face up the frame: the line under it, not on his mouth (FaceZoneTest)
    co_await papik(Say { .text = "я этого не писал", .at = Point { 0.15f, 0.85f }, .width = 0.625f, .tailAt = Point { 0.3375f, 0.6375f } });   // higher, under his chin: its oval hung into the strip below, on «Ещё одно непрочитанное…» (layout pass fx4, RU 5% / EN 2%)
    panel({ .rect = { 0, 0.62f, 0.62f, 0.22f }, .bg = frozen, .focus = { 0.4f, 0.3f }, .zoom = 2.6f });   // her face, the whisper right of it
    co_await kuni(Say { .text = "…сестра", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.775f }, .tailAt = Point { 0.56f, 0.7f } });   // left of her face: on the right it lay on her chin   // lower, clearly after his denial on the right: the denial-then-conclusion order is on purpose (full-w8-G p21), level they read as swapped (w16 e)
    // the last chat, unread: a red fox on the avatar, she leaves it for later; the name is in the caption (the drawn row is
    // too small for a screen() of its own), the box right of the badge, off the avatar
    panel({ .rect = { 0, 0.84f, 1, 0.16f }, .bg = img::morning::itd_unread, .focus = { 0.5f, 0.5f }, .zoom = 1.6f });
    co_await narrate("Ещё одно непрочитанное: «ИТД». Его Куня оставляет на потом.", Point { 0.85f, 0.62f }, 0.325f);   // a column in the taller strip: it was a strip (w17 e)   // to the strip bottom, clear of «я этого не писал» above (layout pass fx4)
}

}   // namespace

Scene<> c7Chats(const Ledger& L, const meeting::chats::Result& ch3, const meeting::interlude2::Result& inv2, const crisis::crisis::Result&,
                Flags<finale_act::morning::Chat> chats) {
    using Chat = finale_act::morning::Chat;
    page();   // the same Sunday morning, after the tea and before he asks for her hand
    const bool fades = fading(L);   // 💀 SELF_LOW: she reports them like a service bot (wave w1 I#3)
    // on SELF_LOW every face is the flat polite one: the text said «как отчёт» over a blush and a laugh (w2 I#2)
    const auto& flatFace = img::morning::kuni_chats_flat;
    const auto face = [&](const kn::Image& lit) -> const kn::Image& { return fades ? flatFace : lit; };
    // on SELF_LOW her flat face, not her shy smile (w2 I#2)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = face(img::morning::kuni_chats), .focus = { 0.5f, 0.35f }, .zoom = 1.3f });
    // who is looking: readers took the montage for her alone and asked who says «ты ей не говорила» (2026-11-13); «Куня»,
    // not «она»: after Nika's Moscow «она» read as Nika (w2 H#10)
    // the phone goes from hand to hand, said: «даёт ему» over her own frilled cuffs holding it read as a jump (full-w8-I2
    // pp20–23, both readers)
    co_await narrate(fades ? "Куня показывает ему чаты. Те, что закончились. Как отчёт."
                           : "Куня показывает ему чаты. Те, что закончились.", Point { 0.8469f, 0.3344f });
    const Slot pubert { 0.3f, 0.35f };
    panel({ .rect = phoneRect(pubert, chats.has(Chat::PUBERT)), .bg = img::morning::phone_hand_home_close, .focus = { 0.2811f, 0.4959f }, .zoom = 1.2362f });
    screen(screens::invitation::chat({ "pubert", "", ch3.scolded() ? "(запрос на переписку)" : "pubert: извини за тогда. мне 18, я дебил",
                                     ch3.scolded() ? "" : "я: ок" }, 10));
    sound("pop");
    if (!chats.has(Chat::PUBERT)) co_await beat();
    if (chats.has(Chat::PUBERT)) {
        panel({ .rect = faceRect(pubert), .bg = face(img::morning::kuni_chats), .focus = { 0.5f, 0.28f }, .zoom = 1.2f });   // 1.2 (w12 e: at 1.4 «ок» still sat on her chin); her face smaller in the strip: at 2.2 the lines above and under it lay on her chin and mouth (full-w11 e, worst page of both readers)
        // above and under her face on the narrow strip, not on her eyes and mouth
        co_await kuni(Say { .text = "мальчик вырос. аж на абзац))", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.15f }, .width = 0.85f, .tailAt = Point { 0.5f, 0.3f } });   // beside the phone, above her eyes
        if (ch3.scolded()) co_await narrate("Он давно в блоке. Сообщение висит в «запросах». Она его не открывает.", Point { 0.5f, 0.82f });
        else co_await kuni(Say { .text = "«ок». больше не надо. хватит.", .at = Point { 0.5f, 0.85f },   // up: it hung onto «ждала» in the row below (layout pass 1)
                                .tailAt = Point { 0.5f, 0.544f } });
    }
    const Slot deleter { 0.65f, 0.35f };
    panel({ .rect = phoneRect(deleter, chats.has(Chat::DELETER)), .bg = img::morning::phone_her_hands_home });
    screen(screens::invitation::chat({ "deleter", "", "deleter: привет" }, 10));
    sound("pop");
    if (!chats.has(Chat::DELETER)) co_await beat();
    if (chats.has(Chat::DELETER)) {
        co_await narrate("«привет». Не удалил. Первый раз.", Point { 0.85f, 0.3f }, 0.32f);   // beside the glass in both outfits
        panel({ .rect = faceRect(deleter), .bg = face(img::morning::kuni_chats), .focus = { 0.5f, 0.28f }, .zoom = 1.25f });   // 1.25 (w12 e, both readers: at 1.6 «ждала» lay on her fringe)   // smaller (full-w11 e, as above); «просто спокойно»: not the teary face
        // her words verbatim, in two breaths above and under her face: one long box on the narrow strip lay over it (FaceZoneTest)
        co_await kuni(Say { .text = "ждала. дождалась))", .at = Point { 1.175f, 0.15f }, .width = 0.9f,   // lower, under the caption across the gutter (w16 e)   // two lines, inside its frame: three hung up into the gutter, read before «привет» (w13 e)   // off the row above (layout pass 1)
                             .tailAt = Point { 0.75f, 0.3125f } });
        co_await kuni(Say { .text = "странно: не рада. просто спокойно.", .at = Point { 0.5f, 0.825f }, .tailAt = Point { 0.5f, 0.552f } });
    }

    // not four equal strips (full-w8-I2 p21, both readers: four pages of one grid): a short row with her face beside the
    // phone, then the big frame of him reading it out, her face under it
    page();
    const Slot sirens { 0, 0.38f, FaceAt::LEFT };
    panel({ .rect = phoneRect(sirens, chats.has(Chat::SIRENS)), .bg = img::morning::phone_close_home, .focus = { 0.4766f, 0.4218f }, .zoom = 1.3458f });
    screen(screens::invitation::chat({ "sirens", "", "sirens: всё тихо. скучно даже" }, 10));
    sound("pop");
    if (!chats.has(Chat::SIRENS)) co_await beat();
    if (chats.has(Chat::SIRENS)) {
        panel({ .rect = faceRect(sirens), .bg = face(img::morning::kuni_chats), .focus = { 0.5f, 0.28f }, .zoom = 1.6f });   // not the 2.2 strips of the page before (Story.NoFrameIsStuckForThreePages)
        co_await kuni(Say { .text = "«скучно даже». ну и слава богу.", .at = Point { 1.1354f, 0.85f }, .width = 0.95f, .tailAt = Point { 0.6625f, 0.675f } });   // wide and lower, off her chin (w16 e); the tail stops under the chin (g6e: it ran up into her nose)
    }
    const Slot blunder { 0.38f, 0.62f, FaceAt::BELOW };
    panel({ .rect = phoneRect(blunder, chats.has(Chat::BLUNDER)), .bg = img::morning::phone_hand_home_close, .focus = { 0.4736f, 0.4847f }, .zoom = 1.1041f });
    screen(screens::invitation::chat({ "blunder", "", "blunder: выиграл партию!!! ферзя не сдал!!!",
                                     "я: «глупо очень, но ладно»?", "blunder: НЕТ. ГОРДО ОЧЕНЬ" }, 10));
    sound("pop");
    if (!chats.has(Chat::BLUNDER)) co_await beat();
    if (chats.has(Chat::BLUNDER)) {
        co_await papik(Say { .text = "«гордо очень»", .at = Point { 0.525f, 0.225f }, .tailAt = Point { 0.68f, 0.4f } });   // he reads it out: the tail stops in the air before his lips (g6e: it stabbed his nose)
        panel({ .rect = faceRect(blunder), .bg = face(img::morning::kuni_chats_laugh), .focus = { 0.5f, 0.3f }, .zoom = 2.4f * 0.7f });
        if (fades) {
            co_await kuni(Say { .text = "да", .at = Point { 0.824f, 0.216f }, .tailAt = Point { 0.5777f, 0.4319f } });
        } else {
            co_await kuni(Say { .text = "ну гордо. пусть.", .at = Point { 0.845f, 0.288f }, .tailAt = Point { 0.72f, 0.5f } });   // to her cheek edge (g6e: the tail ran into her eye)
        }
    }

    page();
    // ege's three clouds on a narrow strip of her face lay on it (BubbleCrowdTest FACE): her face under the phone, wide
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::morning::phone_shoulder_home_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f });
    screen(screens::invitation::chat({ "gpu", "", "gpu: ок я понял ты не скажешь", "я: правильно понял" }, 10));
    sound("pop");
    if (!chats.has(Chat::GPU)) co_await beat();
    if (chats.has(Chat::GPU)) co_await papik(Say { .text = "«Правильно понял». Жёстко. И честно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.575f }, .tailAt = Point { 0.08f, 1.02f } });   // the trail down to him holding the phone, the camera: to the side edge it went nowhere (w20 e)
   // to the frame edge: at -0.05 the dots hung in the page margin (layout pass 3); his thought, capitalised: as lowercase speech it read as her comment (full-w6 shared p22); over his shoulder his head is past the left edge, the trail to it; not the screen line again (i1)
    const Slot ege { 0.42f, 0.58f, FaceAt::BELOW };
    panel({ .rect = phoneRect(ege, chats.has(Chat::EGE)), .bg = img::morning::phone_her_hands_home });
    screen(screens::invitation::chat({ "ege", "", "ege: сдала. на 4. мама сказала «ну хоть так»", "я: на 4!!!" }, 10));
    sound("pop");
    if (!chats.has(Chat::EGE)) co_await beat();
    if (chats.has(Chat::EGE)) {
        // his question on the phone panel, read first (owner: «сама сдала. сама!» stood before the line it answers); her answer is the next panel
        co_await papik(Say { .text = "Кунь, а ты ей не говорила «ты не тупая»?", .at = Point { 0.84f, 0.3f }, .width = 0.26f, .tailAt = Point { 1, 0.2125f } });   // he is off the frame, with the phone
        // on SELF_LOW the flat face is on every page: here it is her eyes, close, not the same strip a third time
        panel({ .rect = faceRect(ege), .bg = fades ? img::morning::kuni_chats_flat_close : img::morning::kuni_chats_proud, .focus = { 0.5f, 0.3f }, .zoom = (fades ? 1.6f : 1.9f) * 0.7f });   // 💀: the eyes close-up of its own (ArtDensityTest), ×0.7 under the phone = zoom 1.12
        co_await kuni(Say { .text = fades ? "да. сдала. на четыре." : "сама сдала. сама!", .at = Point { 0.25f, -0.1405f }, .width = 0.24f, .tailAt = Point { 0.3625f, 0.375f } });
        co_await kuni(Say { .text = "говорила. давно.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.867f }, .tailAt = Point { 0.375f, 0.75f } });
    }

    // the last page is not the grid of the second one again (full-w7-G pp18/20, both readers: the same phone by the fire
    // and her face under it, twice): crush in her hands beside her laughing face, nowarm over his shoulder, her soft face
    // under it
    page();
    const Slot crush { 0, 0.42f, FaceAt::LEFT };
    panel({ .rect = phoneRect(crush, chats.has(Chat::CRUSH)), .bg = img::morning::phone_her_hands_home, .focus = { 0.4988f, 0.3365f }, .zoom = 1.4859f });
    screen(screens::invitation::chat({ "crush", "", "crush: я сказала ему прямо", "crush: он сказал «я думал, ты про кошку»",
                                     "я: и?", "crush: и мы гуляем в субботу" }, 10));
    sound("pop");
    if (!chats.has(Chat::CRUSH)) co_await beat();
    if (chats.has(Chat::CRUSH)) {
        panel({ .rect = faceRect(crush), .bg = fades ? img::morning::kuni_chats_cold : img::morning::kuni_chats_laugh, .focus = { 0.5f, 0.28f }, .zoom = 2.2f });   // 💀: a different flat expression in the same kitchen
        co_await kuni(Say { .text = "в субботу. гуляют. про кошку.", .at = Point { 0.5f, 0.2f }, .width = 0.8f, .tailAt = Point { 0.5f, 0.44f } });   // over her head: at the bottom it lay on her laughing mouth (FaceZoneTest)
    }
    const Slot nowarm { 0.42f, 0.58f, FaceAt::BELOW };
    panel({ .rect = phoneRect(nowarm, chats.has(Chat::NOWARM)), .bg = img::morning::phone_close_home, .focus = { 0.4983f, 0.4384f }, .zoom = 1.1041f });
    screen(screens::invitation::chat({ "nowarm", "", "nowarm: спасибо, что тогда ответила" }, 10));
    sound("pop");
    if (!chats.has(Chat::NOWARM)) co_await beat();
    if (chats.has(Chat::NOWARM)) {
        // about the line on the phone, beside it: on her face strip three boxes lay on top of each other
        co_await narrate("Одна строчка. Без подробностей. Куня долго на неё смотрит.", Point { 0.17f, 0.5f }, 0.3f);   // wider: «подробнос-тей» broke (layout pass 1)   // his hand holds it: «она» had nobody in the frame (full-w6-G p20)
        panel({ .rect = faceRect(nowarm), .bg = face(img::morning::kuni_chats_soft), .focus = { 0.5f, 0.3f }, .zoom = 1.8f * 0.7f });
        co_await kuni(Say { .text = "…не за что", .kind = BubbleKind::WHISPER, .at = Point { 0.775f, 0.3f }, .width = 0.15f, .tailAt = Point { 0.6f, 0.575f } });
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
    music("morning");
    using story::finale_act::morning::Chat;
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);   // ch10, the days after the hug
    co_await story::c7Chats(L, story::meeting::chats::Result {}, story::meeting::interlude2::Result {}, story::crisis::crisis::Result {},
                            story::Flags<Chat> { Chat::PUBERT, Chat::DELETER, Chat::SIRENS, Chat::BLUNDER, Chat::GPU,
                                                 Chat::EGE, Chat::CRUSH, Chat::NOWARM, Chat::CHESS });
}

namespace {

Scene<> fadingChatsPreview(bool pink) {
    using story::finale_act::morning::Chat;
    story::Ledger L;
    if (pink) L.apply(story::memory::cabinet::HairKeep {});
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    L.apply(story::crisis::crisis::PublishedKunisCode {});
    music("morning");
    co_await story::c7Chats(L, story::meeting::chats::Result {}, story::meeting::interlude2::Result {}, story::crisis::crisis::Result {},
                           story::Flags<Chat> { Chat::PUBERT, Chat::DELETER, Chat::SIRENS, Chat::BLUNDER, Chat::GPU,
                                                Chat::EGE, Chat::CRUSH, Chat::NOWARM, Chat::CHESS });
}

}   // namespace

KN_SANDBOX(c8_chats_standard_fading) { co_await fadingChatsPreview(false); }
KN_SANDBOX(c8_chats_fading_pink) { co_await fadingChatsPreview(true); }
// Kuni was here 😸
