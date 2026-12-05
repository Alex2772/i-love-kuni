// Б.1–Б.2 «Зелье "Не смотри"» 🪄 (v3): the vial has always been in her apron pocket (her own, not from the Oracle's
// drawer: the study is locked), the Assistant's handwriting, the clothes don't vanish, then everything off, the
// choker last, left on the floor at the study door. Chaste camera: only clothes and things, never her body.
#include "story/02_world/01_wedding/Scenes.h"
#include "story/02_world/03_interlude3/Images.h"

using namespace kn;

namespace story {

Scene<> inv3Potion() {
    music("mystery");
    page();
    panel({ .rect = { 0, 0, 1, 0.525f }, .bg = img::interlude3::vial, .focus = { 0.5f, 0.5f } });   // from the page top: it started lower and left a blank band
    sound("shimmer");
    co_await narrate("В кармане фартука пузырёк. Он всегда там был. Сегодня она его достала.", Point { 0.18f, 0.22f }, 0.28f);   // narrower: the English one was a strip (w20 c)
    co_await narrate("Этикетка от руки. Почерк Ассистента.", Point { 0.16f, 0.78f }, 0.22f);   // a column, not a strip (w20 c reader)
    panel({ .rect = { 0, 0.525f, 1, 0.475f }, .bg = img::interlude3::vial, .focus = { 0.4213f, 0.5208f }, .zoom = 1.8f });   // close-up: the page was short
    // the label is read, not said: a tail-less bubble beside a blank tag read as nobody's line (reader wave w3-C)
    co_await narrate("На этикетке: «Не смотри. Хорошую горничную не замечают. Тебя не увидят, пока ты сама не захочешь».", Point { 0.2f, 0.35f });
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::interlude3::vial, .focus = { 0.4745f, 0.5884f }, .zoom = 1.2147f });
    fx(Fx::DOTS);
    co_await kuni(Say { .text = "звучит как пользовательское соглашение. значит, где-то наёбка.", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.2406f }, .width = 0.32f, .tailAt = Point { 0.75f, 0.2125f } });   // a column over the hall ceiling: at 0.44 it was a strip (w34 c p45)   // wider and higher, off the fingers with the cork (w31 c p44)   // she holds the vial, off the frame; wider and left, up off the cork (w16 c); a column by her hair, inside the page top: it was a strip (w17 c)
    // the swallow under the emptied vial: under the full one readers did not see she drank it (w13 c p32)
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::interlude3::vial_empty, .focus = { 0.4745f, 0.5884f }, .zoom = 1.2147f });
    co_await sfx("глоть", Point { 0.7f, 0.45f });   // the swallow heard (reader wave w8-C)
    co_await narrate("Вкус дождя.", Point { 0.175f, 0.85f });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::interlude3::empty_uniform_tremble, .focus = { 0.5f, 0.42f } });   // it trembles: her shock without a face (w8 leftovers)
    // no hands, the bell swings by itself: drawn and heard (was «Рук нет. Колокольчик качается сам.», full-w1)
    sound("bell_collar");
    co_await sfx("тинь", Point { 0.84f, 0.2f });
    co_await kuni(Say { .text = "бля", .kind = BubbleKind::THOUGHT, .at = Point { 0.133f, 0.2f }, .tailAt = Point { 0.3375f, 0.1625f } });   // inside the height of «Рук нет…», not level with its top: any reader takes the right box first (UNSURE, layout pass 2)
    co_await narrate("Подвох первый: одежда не исчезает.", Point { 0.133f, 0.45f });

    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::interlude3::floor_stack, .focus = { 0.4f, 0.75f } });
    co_await narrate("Горничная даже сейчас.", Point { 0.7f, 0.2142f });   // the folding is drawn; the irony stays (full-w1)
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::interlude3::choker_air, .focus = { 0.5f, 0.5f } });
    sound("bell_collar");
    // the choker in the air is the frame (was «Последним — чокер.», full-w1)
    co_await sfx("динь", Point { 0.75f, 0.3f });   // right of her whisper: its «д» was under it (sfxCoverError)   // her bell heard, not only told (reader wave w7-C), under the bell   // further left: its end crossed the gutter into the next frame (layout pass 3)
    co_await kuni(Say { .text = "колокольчик меня спалит. чё уж, снимаю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.36f, 0.545f }, .tailAt = Point { 0.725f, 0.4f } });   // higher, apart from the whisper: a hair apart they read as one broken cloud (w33 c p45)   // further in: the cloud was cut by the page's left edge (layout pass 1)
    co_await kuni(Say { .text = "…а без него я кто?", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.8915f }, .tailAt = Point { 0.575f, 0.7625f } });

    page();
    // the choker on the folded uniform: door_stack is floor_stack plus the choker, the same pile at the same door (reader
    // wave w5-C: p33 had it at the door with the shoes, p34 mid-runner without them)
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::interlude3::door_stack, .focus = { 0.5f, 0.74f } });   // the wide look smaller, the pile in it, the close-up the beat (w8 leftovers: two equal halves)
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    panel({ .rect = { 0, 0.38f, 1, 0.62f }, .bg = img::interlude3::door_stack, .focus = { 0.42f, 0.78f }, .zoom = 1.8f });   // close-up: the page was short
    sound("bell_collar");
    co_await sfx("динь…", Point { 0.5f, 0.6601f });   // the last quiet ring as it lies down, before «замолкает» (reader wave w8-C)
    co_await narrate("Чокер — сверху. У двери кабинета. Туда она одна не ходит.", Point { 0.875f, 0.075f });   // «одна», not «нельзя»: in ch6 she goes in freely (w20 c, author)
    page();
    // the same corridor mirror as empty_uniform, now empty: one tall frame (two near-identical crops read as «где зеркало?»)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::interlude3::mirror_empty, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "странное чувство. как будто меня стёрли. только я ещё тут.", .kind = BubbleKind::THOUGHT, .at = Point { 0.625f, 0.2165f }, .tailAt = Point { 0.55f, 0.3875f } });   // she stands before the mirror: off the bottom; the dots stop at the frame edge, below it they hung off the page (layout pass 1)
}

}   // namespace story

KN_SANDBOX(inv3_potion) { co_await story::inv3Potion(); }
