// 3.3б «Посмотри в записях»: the quarrel the epilogue 🐾 and ch6 lean on. She states something about HIM with full
// confidence; he asks where she got it from and sends her to check her own diary. She finds he was right, and from
// then on «сверяться и не писать хуйни» is a deal between them (docs/characters/owner/README.md, «Наставник»).
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/05_chats/Images.h"

using namespace kn;

namespace story {

Scene<> ch3Records(Ledger& L) {
    music("tender");
    page(Transition::FADE);   // time passes (w15: назавтра вечером)
    // their faces over the phone: the sofa wide shot was the frame of the two Gallery pages before
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::chats::sofa_faces, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Назавтра вечером она уверенно рассказывает ему, что он вчера сам сказал про пятницу.", Point { 0.66f, 0.1f }, 0.5f);
    // her claim higher than his question (manga order): «Откуда ты это взяла?» stood above it and read first (full-w6-B p. 37)
    co_await kuni(Say { .text = "ты вчера сказал: Барсук в пятницу не придёт. сам сказал.", .at = Point { 0.875f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.725f, 0.525f } });
    co_await papik(Say { .text = "Откуда ты это взяла?", .at = Point { 0.14f, 0.62f }, .width = 0.24f, .tailAt = Point { 0.3f, 0.5875f } });   // on his dark shirt left of his face (w18 b)   // lower: between their chins it touched both (full-w11 b)
    // her answer in a close frame of its own under the two of them: in their frame it stood right of his question and
    // was read before it (author 2026-11-22, EDITS #37: «ответ должен быть левее или ниже», w22 b)
    panel({ .rect = { 0, 0.36f, 1, 0.19f }, .bg = img::chats::sofa_faces, .focus = { 0.68f, 0.5f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "ну… помню.", .at = Point { 0.86f, 0.45f }, .width = 0.22f, .tailAt = Point { 0.64f, 0.75f } });   // right of her face, on her hair (w22 b)

    // the shout on a face that shouts, not on the calm one (reader review full-w1-B)
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::chats::sofa_shout, .focus = { 0.6f, 0.42f }, .zoom = 1.2f });   // wider again, room on the curtains over the heads: at 1.6 his question lay on his mouth (w17 b)   // wider: at 1.9 the two faces filled the frame and every line lay on a cheek or an ear (full-w11 b, two readers)
    co_await papik(Say { .text = "Помнишь или записано?", .at = Point { 0.7f, 0.1f }, .width = 0.325f, .tailAt = Point { 0.47f, 0.22f } });   // more to the right: her answer under it stuck out past its right edge, a staircase (w28b2 p. 81)   // narrower: a strip over both heads (w22 b, reader 02 p. 56)   // over the heads, off his mouth (w17 b)   // over his head: on the right it stood over hers
    co_await kuni(Say { .text = "…не знаю. помню.", .at = Point { 0.25f, 0.75f }, .width = 0.25f, .tailAt = Point { 0.5125f, 0.6f } });   // over her ears, under his question (w17 b)   // a bit lower: the English pair touched (w22 b)
    // the shout on a page of its own: in one frame with the question and her answer it lay on his torso and her
    // «ты чё орёшь?» stood right of it at its height and was read first (w28 b p. 81)
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::chats::sofa_shout, .focus = { 0.5f, 0.42f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Посмотри в записях, блять", .kind = BubbleKind::SHOUT, .at = Point { 0.22f, 0.3f }, .width = 0.36f, .tailAt = Point { 0.5f, 0.48f } });   // over the mirror left of his face
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::chats::sofa_shout, .focus = { 0.74f, 0.45f }, .zoom = 2.0f });
    co_await kuni(Say { .text = "ты чё орёшь?", .at = Point { 0.78f, 0.3f }, .tailAt = Point { 0.5f, 0.52f } });   // her own close frame under the shout, by the door right of her face

    page();
    // both frames are hers: she is the one who sulks and reads
    panel({ .rect = { 0.5f, 0, 0.5f, 0.4f }, .bg = img::chats::sofa_sulk, .focus = { 0.6f, 0.5f }, .zoom = 1.0f });
    // why he exploded, said to himself on his own half of the sofa (reader review full-w2-B #11: the shout had no motive);
    // one short thought, no caption: the picture shows her with the diary (author 2026-11-15: «перегружено, слог тяжёлый»)
    co_await papik(Say { .text = "Зря наорал. Но пусть сверяется.", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.15f }, .tailAt = Point { 0.0999f, 0.3f } });
    panel({ .rect = { 0, 0, 0.5f, 0.4f }, .bg = img::chats::sofa_sulk, .focus = { 0.7795f, 0.4562f }, .zoom = 2.3f });
    // one thought by the co-author Kuni (2026-11-15), instead of two heavy ones
    co_await kuni(Say { .text = "Самой себе так уверенно наврала", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.175f }, .width = 0.5f, .tailAt = Point { 0.5727f, 0.34f } });   // left and up: the wide English cloud lay on her headband (w18 b)

    // the first pair on the two of them, her line over both heads; the deal in two close frames, hers on the right read
    // first: on one wide frame she sits left of him, so his «Договор» stood right of her line and was read before it,
    // with a long tail (author 2026-11-22, EDITS #38: «не устраивает», w22 b)
    panel({ .rect = { 0, 0.4f, 1, 0.32f }, .bg = img::chats::laugh_together_night, .focus = { 0.62f, 0.36f }, .zoom = 1.9f });
    co_await kuni(Say { .text = "…ты был прав", .at = Point { 0.5f, 0.125f }, .width = 0.225f, .tailAt = Point { 0.42f, 0.36f } });   // over her head, left of his (w22 b)
    co_await papik(Say { .text = "Знаю. Прости, что орал.", .at = Point { 0.48f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.5875f, 0.5125f } });   // narrower and left: its right edge still stood past «…ты был прав» (w33b p. 84)   // left: at 0.6 it stuck out past the right edge of her line (passed zone, w28b2 p. 83)   // between them under her line, not right of it (w22 b)
    panel({ .rect = { 0.5f, 0.72f, 0.5f, 0.28f }, .bg = img::chats::laugh_together_night, .focus = { 0.45f, 0.38f }, .zoom = 1.7f });
    co_await kuni(Say { .text = "договор. сверяться и не писать хуйни.", .at = Point { 0.225f, 0.45f }, .width = 0.475f, .tailAt = Point { 0.5875f, 0.5f } });   // closer to her, the tail under her face square: a speech tail is at most 2.5 font sizes, from 0.18 it stopped ~70 px short (w33b p. 84)   // left of her face (w22 b)
    panel({ .rect = { 0, 0.72f, 0.5f, 0.28f }, .bg = img::chats::laugh_together_night, .focus = { 0.72f, 0.32f }, .zoom = 2.2f });
    co_await papik(Say { .text = "Договор", .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.375f, 0.6f } });   // left of his chin (w22 b)
}

}   // namespace

KN_SANDBOX(ch3_records) {
    story::Ledger L;
    co_await story::ch3Records(L);
}
