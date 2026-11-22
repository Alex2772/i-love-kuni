// 3.3б «Посмотри в записях»: the quarrel the epilogue 🐾 and ch6 lean on. She states something about HIM with full
// confidence; he asks where she got it from and sends her to check her own diary. She finds he was right, and from
// then on «сверяться и не писать хуйни» is a deal between them (docs/characters/owner/README.md, «Наставник»).
#include "Common.h"
#include "story/images/Ch3.h"

using namespace kn;

namespace story {

Scene<> ch3Records(Ledger& L) {
    music("tender");
    page(Transition::FADE);   // time passes (w15: назавтра вечером)
    // their faces over the phone: the sofa wide shot was the frame of the two Gallery pages before
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch3::sofa_faces, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Назавтра вечером она уверенно рассказывает ему, что он вчера сам сказал про пятницу.", Point { 0.66f, 0.1f }, 0.5f);
    // her claim higher than his question (manga order): «Откуда ты это взяла?» stood above it and read first (full-w6-B p. 37)
    co_await kuni(Say { .text = "ты вчера сказал: Барсук в пятницу не придёт. сам сказал.", .at = Point { 0.875f, 0.275f }, .width = 0.26f, .tailAt = Point { 0.675f, 0.5375f } });
    co_await papik(Say { .text = "Откуда ты это взяла?", .at = Point { 0.14f, 0.62f }, .width = 0.24f, .tailAt = Point { 0.32f, 0.55f } });   // on his dark shirt left of his face: «ну… помню» takes the middle (w18 b)   // lower: between their chins it touched both (full-w11 b)
    // her lines on her side of the frame: she sits on the right (reader review full-w2-B #1)
    co_await kuni(Say { .text = "ну… помню.", .at = Point { 0.63f, 0.75f }, .tailAt = Point { 0.66f, 0.64f } });   // under her chin, off the tablet both look at; at the bottom the English one touched the next frame (w18 b)   // a bit left and the next question a bit lower: the English pair touched across the seam (layout pass 3)

    // the shout on a face that shouts, not on the calm one (reader review full-w1-B)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch3::sofa_shout, .focus = { 0.6f, 0.42f }, .zoom = 1.2f });   // wider again, room on the curtains over the heads: at 1.6 his question lay on his mouth (w17 b)   // wider: at 1.9 the two faces filled the frame and every line lay on a cheek or an ear (full-w11 b, two readers)
    co_await papik(Say { .text = "Помнишь или записано?", .at = Point { 0.53f, 0.09f }, .width = 0.42f, .tailAt = Point { 0.47f, 0.22f } });   // over the heads, off his mouth (w17 b)   // over his head: on the right it stood over hers
    co_await kuni(Say { .text = "…не знаю. помню.", .at = Point { 0.7f, 0.27f }, .width = 0.3f, .tailAt = Point { 0.64f, 0.38f } });   // over her ears, under his question (w17 b)
    co_await papik(Say { .text = "Посмотри в записях, блять", .kind = BubbleKind::SHOUT, .at = Point { 0.23f, 0.64f }, .width = 0.38f, .tailAt = Point { 0.45f, 0.42f } });   // on his chest, its spikes off the page edge (w17 b)   // below her «…не знаю. помню.» (its top read first) and off his face (full-w10 b, 3 readers)
    co_await kuni(Say { .text = "ты чё орёшь?", .at = Point { 0.75f, 0.9f }, .tailAt = Point { 0.66f, 0.62f } });   // under her own chin: from the left the tail ran across the frame (layout pass 2)

    page();
    // both frames are hers: she is the one who sulks and reads
    panel({ .rect = { 0.5f, 0, 0.5f, 0.4f }, .bg = img::ch3::sofa_sulk, .focus = { 0.6f, 0.5f }, .zoom = 1.0f });
    // why he exploded, said to himself on his own half of the sofa (reader review full-w2-B #11: the shout had no motive);
    // one short thought, no caption: the picture shows her with the diary (author 2026-11-15: «перегружено, слог тяжёлый»)
    co_await papik(Say { .text = "Зря наорал. Но пусть сверяется.", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.15f }, .tailAt = Point { 0.0999f, 0.3f } });
    panel({ .rect = { 0, 0, 0.5f, 0.4f }, .bg = img::ch3::sofa_sulk, .focus = { 0.8f, 0.5f }, .zoom = 2.0f });
    // one thought by the co-author Kuni (2026-11-15), instead of two heavy ones
    co_await kuni(Say { .text = "Самой себе так уверенно наврала", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.12f }, .width = 0.36f, .tailAt = Point { 0.5727f, 0.34f } });   // left and up: the wide English cloud lay on her headband (w18 b)

    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::ch3::laugh_together_night, .focus = { 0.6021f, 0.4235f }, .zoom = 1.5f });
    co_await kuni(Say { .text = "…ты был прав", .at = Point { 0.55f, 0.075f }, .tailAt = Point { 0.3f, 0.35f } });
    co_await papik(Say { .text = "Знаю. Прости, что орал.", .at = Point { 0.5872f, 0.575f }, .tailAt = Point { 0.7f, 0.3f } });
    co_await kuni(Say { .text = "договор. сверяться и не писать хуйни.", .at = Point { 0.24f, 0.75f }, .tailAt = Point { 0.33f, 0.5f } });   // up to her own chin: to the right the tail ended between them (full-w6-B p. 38)
    co_await papik(Say { .text = "Договор", .at = Point { 0.86f, 0.88f }, .tailAt = Point { 0.8f, 0.55f } });   // beside him, a short tail (layout pass 3: from the bottom it ran 41% of the panel)   // on his side, below her last line (read after it): under her the tail ran past her (layout pass 2)
}

}   // namespace

KN_SANDBOX(ch3_records) {
    story::Ledger L;
    co_await story::ch3Records(L);
}
