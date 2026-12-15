// 4.4 «Кружок аэрографии»: Saturday, the workshop, Irina meets Kuni. Same joke as Barsuk's «наконец-то его кормят».
#include "story/02_world/01_wedding/Scenes.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;

namespace story {

namespace {

/// The big sister, not a mother (the test reader, 2026-11-23): she turns the talk on him, argues, pushes, and in the end
/// lets him live as he likes, on one condition. «живой?» is her own first line of the day.
Scene<> kick() {
    page();
    // irina_kick, not workshop: 02_world/02_workshop/Yara.cpp opens on workshop two pages running (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::workshop::irina_kick, .focus = { 0.5f, 0.3f } });
    // one breath, one balloon: two joined halves touched in Russian and parted in English (Story.OneSpeakersTouchingBalloonsJoined)
    co_await irina(Say { .text = "так. хватит про меня. ты сам когда из дома выходил? суббота не считается.", .at = Point { 0.64f, 0.38f }, .width = 0.34f, .tailAt = Point { 0.42f, 0.3f } });
    // his answer on his own face, a strip; her verdict on her close-up under it, the face left, the lines right of it
    panel({ .rect = { 0, 0.38f, 1, 0.24f }, .bg = img::workshop::papik_hood, .focus = { 0.4f, 0.35f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Мне и дома нормально.", .at = Point { 0.775f, 0.425f }, .width = 0.25f, .tailAt = Point { 0.525f, 0.425f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::workshop::irina_kick, .focus = { 0.45f, 0.4f }, .zoom = 1.15f });
    co_await irina(Say { .text = "нормально — это когда тебя не надо спрашивать, живой ли ты.", .at = Point { 0.75f, 0.225f }, .width = 0.34f, .tailAt = Point { 0.3875f, 0.3625f } });
    co_await irina(Say { .text = "ладно. живи как знаешь. но по субботам — сюда. это не обсуждается.", .at = Point { 0.65f, 0.775f }, .join = true, .width = 0.34f, .tailAt = Point { 0.75f, 0.2125f } });   // right of her face; one breath with «нормально — это…»: touching they were two outlines (w31 c p23)
}

}   // namespace

Scene<> ch4Workshop(Ledger& L) {
    // she is in the first frame of the workshop: on Irina's page first she was not there at all (reader wave w6-C)
    music("workshop");   // he arrives at the workshop: its theme (docs/AUDIO.md)
    // why Kuni is here is played the night before (Sister.cpp, «я с тобой»); here only that she came, and that this place
    // is new to her. The jealous cat marks her territory (and that is why on the bumps she ends up on his lap, 4.6).
    page();
    // a wide establishing strip, then a taller frame on her: two equal halves were a monotone page (reader wave w7-C)
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::workshop::workshop_kuni, .focus = { 0.55f, 0.5f } });
    co_await narrate("Мастерская. Пахнет растворителем. На стойке капот его старого американца.", Point { 0.775f, 0.2f }, 0.4f);   // up under the ceiling lamps: on the floor it covered the hood it names (w31 c p17)   // on the ceiling between the two of them, over the hood, wide enough to stay short: on the floor it covered her in the back (w16 c)   // a column on the floor under the hood stand, between Irina and Kuni: the 4-line strip read as a banner, and between the three faces there is no room for a column (w20 c)
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::workshop::workshop_kuni, .focus = { 0.6f, 0.45f }, .zoom = 1.8f });   // close-up on her: she is here
    // Irina stands in this very frame: «на дверь, откуда выйдет сестра» read as a mistake, not a joke (reader wave w5-C)
    co_await narrate("Куня поехала с ним. Всю дорогу молчала.", Point { 0.82f, 0.14f }, 0.3f);
    co_await narrate("Смотрит не на капот. На Ирину: вот она какая, «сестра».", Point { 0.175f, 0.525f }, 0.32f);

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::workshop::workshop, .focus = { 0.35f, 0.5f } });
    co_await narrate("Ирине тридцать один.", Point { 0.85f, 0.175f }, 0.26f);
    co_await irina(Say { .text = "ну чё, живой? похудел, по роже видно", .at = Point { 0.55f, 0.533f }, .tailAt = Point { 0.4082f, 0.4016f } });
    // his answer on his own face (the tall right column, read first), her answer on her close-up above, his thought on
    // him and the hood below it: from her frame his tail ran across the gutter into his (w20 c, both readers and the
    // letterer); next to her face the thought read as hers, on the hood alone too (reader waves w1-C, w2-C, w3-C;
    // Story.ThoughtIsNotOnSomeoneElsesFace and Story.ThoughtHasItsThinker)
    panel({ .rect = { 0.64f, 0.45f, 0.36f, 0.55f }, .bg = img::workshop::papik_hood, .focus = { 0.36f, 0.3f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Я жру как обычно", .at = Point { 0.62f, 0.1f }, .width = 0.62f, .tailAt = Point { 0.5f, 0.24f } });   // on the wall over his shoulder, the tail to his mouth on his own frame (w20 c)
    panel({ .rect = { 0, 0.45f, 0.64f, 0.27f }, .bg = img::workshop::workshop, .focus = { 0.25f, 0.3f }, .zoom = 1.6f });   // a wide frame: her face no longer fills it (w20 c)
    co_await irina(Say { .text = "вот именно", .at = Point { 0.76f, 0.3f }, .width = 0.32f, .tailAt = Point { 0.6245f, 0.5171f } });   // right of her face, a step under his line across the gutter (w20 c)
    panel({ .rect = { 0, 0.72f, 0.64f, 0.28f }, .bg = img::workshop::papik_hood, .focus = { 0.45f, 0.4f } });
    // right of his face, over the hood
    co_await papik(Say { .text = "Третий месяц крашу. Можно за неделю. Но тогда суббот не будет.", .kind = BubbleKind::THOUGHT,
                         .at = Point { 0.74f, 0.5f }, .width = 0.48f, .tailAt = Point { 0.45f, 0.3f } });   // under her frame, not left of it: in the narrow frame left of hers it stood above her line (w20 c)

    page();
    panel({ .rect = { 0.35f, 0, 0.65f, 0.55f }, .bg = img::workshop::irina_who, .focus = { 0.5f, 0.4f } });
    // co_await narrate("Ирина оглядывает её с головы до ушей.", Point { 0.78f, 0.11f });
    co_await irina(Say { .text = "ты кто вообще такая?", .at = Point { 0.47f, 0.32f }, .tailAt = Point { 0.275f, 0.275f } });   // up between the two heads, the tail to her mouth: it lay on her crossed arms (w17 c)
    panel({ .rect = { 0, 0, 0.35f, 0.55f }, .bg = img::workshop::irina_who, .focus = { 0.6749f, 0.3575f } });   // her answer on her own close-up
    co_await kuni(Say { .text = "горничная. проверяю, что «сестра» — это сестра. а то мало ли.", .at = Point { 0.55f, 0.76f }, .width = 0.9f, .tailAt = Point { 0.5918f, 0.501f } });   // under her chin: on the close-up it lay on her face (FaceZoneTest)
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::workshop::workshop_kuni, .focus = { 0.4f, 0.5f }, .zoom = 1.3f });   // «Куня и Ирина смотрят друг на друга»: both in the frame
    co_await irina(Say { .text = "у моего брата?", .at = Point { 0.65f, 0.233f }, .tailAt = Point { 0.4625f, 0.2875f } });   // by her face, under the «тух-тух» (w27 p19: up on the right its tail never reached her)   // right on the ceiling, the «тух-тух» left of it over her head (w25 c)
    // co_await narrate("Обе молчат. Только компрессор за стеной.", Point { 0.6f, 0.52f }, 0.32f);   // the sound is named: the compressor is off the frame (reader review w10 c: «тук-тук-тук» without a source)
    co_await sfx("тух-тух", Point { 0.725f, 0.6f });   // the compressor heard, not only told (w7-C); two beats of a motor on the ceiling over her head, from behind the wall: on her respirator it read as a knock (w20 c); her line moved right, the English «CHUG-CHUG» ran over it (w25 c)
    // the suspicion is drawn on the frame above; here Irina already softens to the reader (w8-C: «с подозрением» under her smile)
    // co_await narrate("Потом обе смотрят на него.", Point { 0.594f, 0.8f });
    co_await irina(Say { .text = "…ну наконец-то хоть кто-то его кормит", .at = Point { 0.1702f, 0.8163f }, .tailAt = Point { 0.275f, 0.4875f } });   // clearly lower than «Потом обе…»: its top stood higher, it was read first (layout pass 1)

    // he stands up for her (EDITS «Романтическая ветка»: «она не горничная» — «а кто?» — тишина)
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.6f }, .bg = img::workshop::irina_who, .focus = { 0.27f, 0.4f } });
    co_await papik(Say { .text = "Она не горничная.", .at = Point { 0.325f, 0.125f }, .width = 0.45f, .tailAt = Point { -0.05f, 0.65f } });   // he is off the frame, left
    co_await irina(Say { .text = "а кто?", .at = Point { 0.255f, 0.45f }, .width = 0.325f, .tailAt = Point { 0.4625f, 0.325f } });
    // nobody answers: her frame and the wide shot stay silent, the empty space is the pause (mangaka §4, no «Тишина.»)
    panel({ .rect = { 0, 0, 0.5f, 0.6f }, .bg = img::workshop::workshop_kuni, .focus = { 0.581f, 0.5161f }, .zoom = 1.219f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::workshop::workshop, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::workshop::irina_paint_back, .focus = { 0.5f, 0.5f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.725f });   // over the floor by the stand, up-right of the phone: on 0.825 it covered the phone it is about (w26 p20)
    // co_await narrate("На верстаке жужжит её телефон. Рабочий чат: «Ирина, отчёт к понедельнику». Суббота.", Point { 0.2f, 0.22f }, 0.3f);   // off her head (her anchor was on the hood: w3-C)
    co_await irina(Say { .text = "работа. в субботу. ну конечно.", .at = Point { 0.525f, 0.75f }, .tailAt = Point { 0.5875f, 0.5375f } });
    // her line by her mask, left of the box it follows: a box at the far corner dragged its tail across the frame
    // the mask is already on in the art when she speaks (w8-C): no «натягивает» after her first line
    // co_await narrate("Она красит. Из-под респиратора говорит глухо, спиной к нему.", Point { 0.8f, 0.62f });
    co_await irina(Say { .text = "я думала, к тридцати буду знать, чего хочу", .at = Point { 0.25f, 0.8456f }, .join = true, .tailAt = Point { 0.475f, 0.725f } });   // left, off the airbrush nozzle the English one sat on (w34 c p20)   // up into the first: a hair apart with a tail of its own they read as two (w33 c p20)
    // the phone falls silent first (right, read first), then the airbrush hisses into his silence and he answers
    // (reader wave w6-C: the other way round the airbrush line was read before the phone)
    panel({ .rect = { 0.55f, 0.55f, 0.45f, 0.45f }, .bg = img::workshop::irina_paint_back, .focus = { 0.25f, 0.75f }, .zoom = 1.6f });
    co_await narrate("Телефон на верстаке замолкает.", Point { 0.7f, 0.85f });   // its screen still glows in the art (reader wave w5-C: «гаснет»)
    // the hiss on the frame where the spray is drawn (reader wave w7-C: «замолкает» stood over a flying cloud)
    panel({ .rect = { 0, 0.55f, 0.55f, 0.45f }, .bg = img::workshop::irina_paint_back, .focus = { 0.3f, 0.5f }, .zoom = 1.6f });
    co_await sfx("пшшш", Point { 0.7f, 0.55f });
    co_await narrate("Он не знает, что сказать. Но надо.", Point { 0.275f, 0.8613f }, 0.5f);
    auto answer = co_await choose<world::workshop::Irina30>(L, {
        { .text = "«я тоже не знаю»", .pick = world::workshop::IrinaToo {} },
        { .text = "«так уйди оттуда»", .pick = world::workshop::IrinaLeave {} },
        { .text = "«да нормально всё будет»", .pick = world::workshop::IrinaFine {} },
    });
    // the answer on his own face (right, read first), her reply on her back (left): his line on her frame with the tail
    // off the border read as hers (reader wave w7-C, both readers)
    // the answer on a page of its own: in a 0.27 row under three frames her reply and the narration grew taller than
    // their frames and lay on her mask (2026-11-21)
    page();
    const auto reply = [] { panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::workshop::papik_hood, .focus = { 0.4f, 0.4f }, .zoom = 1.3f }); };
    const auto after = [] { panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::workshop::irina_paint_back, .focus = { 0.85f, 0.3f }, .zoom = 1.2f }); };   // her head right, the lines left of it (FaceZoneTest)
    co_await match(
        answer,
        [&](world::workshop::IrinaToo) -> Scene<> {
            reply();
            co_await papik(Say { .text = "я тоже не знаю", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.57f, 0.35f } });
            // the airbrush stops: no spray on this frame (w13 c RU p16)
            panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::workshop::irina_paint_still, .focus = { 0.85f, 0.3f }, .zoom = 1.2f });
            // co_await narrate("Аэрограф замолкает. Она не оборачивается.", Point { 0.84f, 0.15f }, 0.26f);   // a column, not a strip; right edge past her line below (w16 c EN)
            co_await irina(Say { .text = "…ну хоть честно. первый раз за год.", .at = Point { 0.2f, 0.675f }, .width = 0.26f, .tailAt = Point { 0.375f, 0.475f } });   // on the hood over the airbrush, the tail to her mask (w27 p22: low, it pointed at her hand)   // a column under her arm, not a strip (w13 c)
        },
        [&](world::workshop::IrinaLeave) -> Scene<> {
            // three frames: he (right), she, his answer to himself on his own face again (Story.ThoughtHasItsThinker)
            panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::workshop::papik_hood, .focus = { 0.4f, 0.4f }, .zoom = 1.3f });
            co_await papik(Say { .text = "так уйди оттуда", .at = Point { 0.8f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.58f, 0.4f } });   // right of his face
            panel({ .rect = { 0, 0.3f, 1, 0.4f }, .bg = img::workshop::irina_paint_back, .focus = { 0.85f, 0.3f } });
            co_await irina(Say { .text = "легко тебе говорить", .at = Point { 0.455f, 0.2f }, .width = 0.25f, .tailAt = Point { 0.5875f, 0.35f } });   // left of her head
            co_await irina(Say { .text = "ты сам-то откуда-нибудь уходил?", .at = Point { 0.3f, 0.775f }, .join = true, .width = 0.325f, .tailAt = Point { 0.4625f, 0.2f } });   // wider, so shorter: the Russian bubble ran off the page bottom (layout pass 1)
            panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::workshop::papik_hood, .focus = { 0.42f, 0.38f }, .zoom = 1.7f });
            co_await papik(Say { .text = "Нет. Я только приходил.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.45f }, .width = 0.3f, .tailAt = Point { 0.56f, 0.35f } });
        },
        [&](world::workshop::IrinaFine) -> Scene<> {
            reply();
            co_await papik(Say { .text = "да нормально всё будет", .at = Point { 0.8f, 0.18f }, .width = 0.3f, .tailAt = Point { 0.57f, 0.35f } });
            after();
            co_await irina(Say { .text = "ага. в целом норм.", .at = Point { 0.25f, 0.2f }, .width = 0.34f, .tailAt = Point { 0.55f, 0.45f } });
            co_await narrate("Аэрограф шипит дальше.", Point { 0.25f, 0.85f }, 0.4f);
        });
    co_await kick();
}

}   // namespace story

KN_SANDBOX(ch4_workshop) {
    story::Ledger L;
    co_await story::ch4Workshop(L);
}
