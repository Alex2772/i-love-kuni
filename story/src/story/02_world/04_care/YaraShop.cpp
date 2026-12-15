// 5.6б «Краска» + «Нет цены» (one Saturday, one scene; it used to be YaraShop + YaraBench): «грунт кончился» — «о, и мне», her
// old car painted as an aquarium, «Мама» declined in the car (her stake), the paint shop: «серый всё показывает, белый всё
// прощает», the tab torn off «сдаётся бокс» (the «всё-таки» of ch7/Workshop.cpp), ⭐ YaraShop «а ты чё рисуешь?». Back at the
// hood «последний штрих — твой», and the phone buzzes in his pocket: Kuni, «ты где? суп стынет». ⭐ Stroke: glance (the line
// goes into a wave; paint on metal has no Ctrl+Z, and in her world everything rolls back) or not (straight; «кто там?» —
// «…дома ждут»). The theme, never said in one word: alive = without Ctrl+Z. At home Kuni smells the day on his sleeve.
#include "Scenes.h"
#include "story/02_world/04_care/Images.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;

namespace story {

namespace {

/// The night before the Saturday circle (its own function: its night light does not run into the shop's day).
Scene<> nightBefore() {
    // the night before the Saturday circle: in bed he finishes Kuni's sketch, the ch4 draft (study_draw_kamori), so that
    // in the shop Yara glimpses a finished drawing he has never shown anyone (author 2026-11-30: it stood on Nika's
    // night, which comes after the shop)
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::awake_sketch, .focus = { 0.5f, 0.42f }, .ignoreValidationErrors = true });   // his eyes: the pencil on her tail
    sound("pencil_strike");
    co_await beat();
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::care::night_sketch_aside, .focus = { 0.3f, 0.5f }, .ignoreValidationErrors = true });   // done: on the nightstand
    co_await beat();
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::care::night_eyes_closed, .focus = { 0.34f, 0.5f }, .ignoreValidationErrors = true });   // and he sleeps
    co_await beat();
}

Scene<> showKamori() {
    page();
    // one beat a frame in reading order (wave 2 D: his «перелистну» stood over Yara's face, the four frames read scrambled):
    // his line on his face, her look at the phone, her finger on the collar, then the two of them
    // two pages, not one: six boxes in three rows lay on his chin and on her face (w17 c)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::care::paint_shop, .focus = { 0.36f, 0.3f }, .zoom = 1.4f });   // his face smaller, the box under it (w12 c, both: it lay on his mouth and chin)
    co_await papik(Say { .text = "Горничную пролистну. Вот, в цвете. Камори. Рисую уже месяц.", .at = Point { 0.375f, 0.7817f }, .width = 0.66f, .tailAt = Point { 0.4375f, 0.525f } });   // on his chest under his face, inside the taller frame (w17 c)
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::care::kamori_phone, .focus = { 0.6f, 0.4f } });   // the whole height: the counter under the phone for her second line (w33 c p91)
    co_await yara(Say { .text = "о. снайперка.", .at = Point { 0.68f, 0.11f }, .tailAt = Point { 0.8262f, 0.22f } });
    // she doesn't play (docs/CAST.md): she knows Kamori from the helmets people order
    co_await yara(Say { .text = "мне с ней шлем три раза заказывали", .at = Point { 0.45f, 0.86f }, .width = 0.8f, .tailAt = Point { 0.7f, 0.66f } });   // on the counter under the phone: the column lay on her mouth and chin and ran out of the frame (w33 c p91)   // a column under her chin right of the phone: the strip lay on the phone's corner (w20 c, letterer and reader)   // on the counter under her face: by the phone it lay on her eye (w17 c)
    // her face in the crop and both clouds off it, tails to her mouth (wave 5 D: the second cloud lay on her face, the first
    // pointed at her bun, «ненавижу её воротник» read as his)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::care::kamori_phone, .focus = { 0.8f, 0.45f }, .zoom = 1.3f });   // her face left of the clouds (w12 c EN: both lay on her eye and cheek)
    co_await yara(Say { .text = "ненавижу её воротник", .at = Point { 0.865f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.7f, 0.4625f } });
    co_await yara(Say { .text = "вот. левая сторона выше. у всех, кто её рисует.", .at = Point { 0.725f, 0.775f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8875f, 0.15f } });   // off her cheek (reader review w11 c, both); higher, touching the first: in Russian the two stood apart, two tails (w13 c)
    // the argument on a page of its own: his face, then hers (w17 c)
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::paint_shop_close, .focus = { 0.5f, 0.22f } });
    co_await papik(Say { .text = "Это стиль", .at = Point { 0.6f, 0.18f }, .tailAt = Point { 0.38f, 0.4f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::care::kamori_phone, .focus = { 0.72f, 0.3f }, .zoom = 1.6f });
    co_await yara(Say { .text = "это перспектива. покажу, как считать.", .at = Point { 0.83f, 0.78f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.74f } });   // narrower, right against the frame: the English one reached her cheek (w20 c)
}

Scene<> showKuni() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::care::sketch_kuni, .focus = { 0.5f, 0.5f } });
    // his hands hold the notebook (the camera is him); she looks from his left, off the frame
    co_await papik(Say { .text = "Ну… вот. Набросок. По памяти.", .at = Point { 0.82f, 0.17f }, .width = 0.25f, .tailAt = Point { 1.05f, 0.1f } });
    co_await yara(Say { .text = "кошка. горничная. с хвостом.", .at = Point { 0.25f, 0.375f }, .tailAt = Point { 0, 0.2f } });
    co_await yara(Say { .text = "а хвост хороший. ты видишь, как он двигается. как ещё одна рука.", .at = Point { 0.2f, 0.775f }, .join = true, .width = 0.3f, .tailAt = Point { 0.25f, 0.3375f } });
    panel({ .rect = { 0.45f, 0.55f, 0.55f, 0.45f }, .bg = img::care::paint_shop, .focus = { 0.45f, 0.4f }, .zoom = 1.8f });
    co_await yara(Say { .text = "уши — как на моём трафарете. я брала с кота соседки.", .at = Point { 0.7f, 0.175f }, .tailAt = Point { 0.725f, 0.45f } });
    co_await papik(Say { .text = "А я — с неё", .at = Point { 0.1925f, 0.675f }, .width = 0.325f, .tailAt = Point { 0.175f, 0.4875f } });   // closer to his face (layout pass 1)
    panel({ .rect = { 0, 0.55f, 0.45f, 0.45f }, .bg = img::care::paint_shop_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1201f });
    co_await yara(Say { .text = "ну, значит, у нас один кот", .at = Point { 0.325f, 0.625f }, .width = 0.5f, .tailAt = Point { 0.85f, 0.5625f } });
    // co_await narrate("Первый зритель. Если не считать кота.", Point { 0.5f, 0.85f });
}

Scene<> nothing() {
    page();
    panel({ .rect = { 0.4f, 0, 0.6f, 0.5f }, .bg = img::care::paint_shop, .focus = { 0.45f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Да так. Ерунда.", .at = Point { 0.467f, 0.3f }, .tailAt = Point { 0.1363f, 0.26f } });
    co_await yara(Say { .text = "ладно. не хочешь — не показывай.", .at = Point { 0.317f, 0.8f }, .width = 0.4f, .tailAt = Point { 0.66f, 0.72f } });   // under her chin: at 0.7 it lay on her head and eyes (FaceZoneTest)
    panel({ .rect = { 0, 0, 0.4f, 0.5f }, .bg = img::care::sketch_kuni, .focus = { 0.4f, 0.75f }, .zoom = 2.f, .ignoreValidationErrors = true });
    // co_await narrate("Пальцы в графите. Их не спрячешь.", Point { 0.5f, 0.12f });
    // her look at his fingers, another side of the counter: the shop's wide shot at this crop stood on the two pages before
    // (Story.NoFrameIsStuckForThreePages); her lines on the right over the shelves, his first answer between the heads
    // (Story.NoBoxRightOfOrAboveAnEarlierOne: on the left it put her next line in its passed zone), the last on the left
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::care::paint_shop_fingers, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "но рисуешь. пальцы в графите.", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 0.72f, 0.4f } });   // lower: in English it lay on the last line of «fine. don't wanna…» sticking down from the frame above (w14 d)
    co_await papik(Say { .text = "Раньше рисовал", .at = Point { 0.567f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.37f, 0.25f } });
    co_await yara(Say { .text = "раньше — это когда? вчера?", .at = Point { 0.617f, 0.567f }, .tailAt = Point { 0.72f, 0.46f } });
    co_await papik(Say { .text = "…позавчера", .at = Point { 0.16f, 0.74f }, .width = 0.21f, .tailAt = Point { 0.34f, 0.32f } });
}

/// He glances at the phone: the hand follows the eyes, and grey primer shows everything.
Scene<> glance() {
    page();
    // the glance a thin strip, the wave the blow: the full width and most of the page, with the jerk of the hand
    // (full-w8-D p. 22: the wave shared its frame with the glance and got half a page)
    panel({ .rect = { 0, 0, 1, 0.16f }, .bg = img::care::bench_line, .focus = { 0.35f, 0.62f }, .zoom = 2.f });
    co_await narrate("Он косится на карман. На полсекунды.", Point { 0.8f, 0.5f }, 0.32f);   // wide enough to fit the strip (layout pass 1)
    panel({ .rect = { 0, 0.16f, 1, 0.46f }, .bg = img::care::bench_line_wave, .focus = { 0.5f, 0.55f }, .zoom = 1.1f });
    fx(Fx::FOCUS);
    co_await sfx("дёрг", Point { 0.3f, 0.7f });
    co_await narrate("На сером видно всё.", Point { 0.82f, 0.12f });
    panel({ .rect = { 0.45f, 0.62f, 0.55f, 0.38f }, .bg = img::care::workshop_yara, .focus = { 0.7f, 0.45f }, .zoom = 1.8f });
    // one breath, its tail on her (wave 2 D: two tailless clouds between the two heads)
    co_await yara(Say { .text = "ну вот. теперь это навсегда.", .at = Point { 0.725f, 0.15f }, .width = 0.45f, .tailAt = Point { 0.7744f, 0.4112f } });   // the tail by her cheek, not on her bun (w17 c)
    co_await yara(Say { .text = "перекрасить можно. сделать, чтобы не было, — нет.", .at = Point { 0.3f, 0.72f }, .width = 0.55f, .tailAt = Point { 0.675f, 0.675f } });
    panel({ .rect = { 0, 0.62f, 0.45f, 0.38f }, .bg = img::care::bench_line_wave, .focus = { 0.45f, 0.42f }, .zoom = 1.9f });   // the compressor wall over his knuckles in the frame: room for the thought (w26 p94)
    co_await papik(Say { .text = "У Куни я бы откатил. Ctrl+Z, и не было.", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.12f }, .width = 0.8f, .tailAt = Point { 1.05f, 0.2f } });   // his arm comes in from the upper right; up on the wall, off the back of his hand (w26 p94)
    // co_await narrate("Тут нет Ctrl+Z. Волна сохнет.", Point { 0.525f, 0.675f });
}

/// He doesn't: the line is straight, and she asks who it was.
Scene<> steady() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::bench_line, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.6f, 0.76f });   // in and up: the English «bzzz» ran off the page right and into the row below (layout pass 3)
    // co_await narrate("Телефон жужжит. Он не смотрит. Ведёт до конца.", Point { 0.8612f, 0.1725f });
    co_await narrate("Линия выходит ровной.", Point { 0.16f, 0.82f });   // on the hood, under the buzz: it stood higher than the box it follows (layout pass 1)
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::care::workshop_yara, .focus = { 0.7f, 0.45f }, .zoom = 1.8f });
    co_await yara(Say { .text = "вот. на сером и ровную видно.", .at = Point { 0.717f, 0.15f }, .tailAt = Point { 0.7217f, 0.366f } });
    co_await yara(Say { .text = "кто там?", .at = Point { 0.325f, 0.65f }, .join = true, .tailAt = Point { 0.7125f, 0.15f } });
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::care::workshop_yara, .focus = { 0.69f, 0.38f }, .zoom = 1.4f });   // «кот?» is hers: both in
    co_await papik(Say { .text = "…дома ждут", .at = Point { 0.825f, 0.175f }, .width = 0.475f, .tailAt = Point { 0.4875f, 0.4125f } });
    co_await yara(Say { .text = "кот?", .at = Point { 0.4f, 0.65f }, .tailAt = Point { 0.6375f, 0.65f } });
    co_await papik(Say { .text = "почти", .at = Point { 0.175f, 0.8f }, .tailAt = Point { 0.275f, 0.525f } });
}

/// At home: she smells the day on him. Kuni's jealousy, which he does not see; the soup waited or the «прочитано» did.
/// She does not learn about the sketch (author 2026-11-30: nothing in the day tells her; the bottom row with her guess is cut).
Scene<> homecoming(const world::care::PaintDay& day) {
    music("daily");   // home, Kuni's hall
    page(Transition::FADE);   // time passes (w15: из магазина домой, вечером); вечером: the hall is lit by the chandelier, the text says so below
    panel({ .rect = { 0.4f, 0, 0.6f, 1 }, .bg = img::care::kuni_sniff, .focus = { 0.5151f, 0.5321f }, .zoom = 1.3458f });
    // co_await narrate("Вечером Куня встречает его в холле.", Point { 0.5f, 0.06f });
    co_await sfx("нюх-нюх", Point { 0.6f, 0.175f });   // full-w8-D p. 24; one line over her head in English too: «SNIFF-SNIFF» stacked onto her ears and brow (w27 p96)
    // the joined cloud clearly under the first: at 0.65 its text was written over the first one's (layout pass 1)
    co_await kuni(Say { .text = "растворитель, шаурма. бля, колоритный ты у меня.", .at = Point { 0.225f, 0.475f }, .width = 0.45f, .tailAt = Point { 0.5375f, 0.4f } });   // off her cheek (w12 f)
    co_await kuni(Say { .text = "и чужая краска. синяя.", .at = Point { 0.175f, 0.75f }, .join = true, .width = 0.36f, .tailAt = Point { 0.2125f, 0.4625f } });   // up into the first one: a hair apart in Russian they read as two balloons (w16 c)
    if (std::holds_alternative<world::care::StrokeLook>(day.stroke)) {
        // his lie between them: «не ври мне» answered nothing he said (reader review w10 c, both readers). One frame per
        // line: three clouds of two speakers in one frame stood touching and read as one speech (w34 c p99); his lie on his
        // face, her answer on hers
        panel({ .rect = { 0, 0, 0.4f, 0.35f }, .bg = img::care::kuni_sniff_twitch, .focus = { 0.2037f, 0.6078f }, .zoom = 2.6817f });
        co_await kuni(Say { .text = "прочитал и не ответил. классика жанра.", .at = Point { 0.65f, 0.75f }, .width = 0.62f, .tailAt = Point { 0.95f, 0.4375f } });
        panel({ .rect = { 0, 0.35f, 0.4f, 0.28f }, .bg = img::care::kuni_sniff, .focus = { 0.8333f, 0.1212f }, .zoom = 3 });
        co_await papik(Say { .text = "Я не смотрел", .at = Point { 0.275f, 0.525f }, .width = 0.42f, .tailAt = Point { 0.6625f, 0.5375f } });
        panel({ .rect = { 0, 0.63f, 0.4f, 0.37f }, .bg = img::care::kuni_sniff, .focus = { 0.4276f, 0.4202f }, .zoom = 2.7602f });
        co_await kuni(Say { .text = "я, бля, «прочитано» видела. не ври мне.", .at = Point { 0.33f, 0.65f }, .width = 0.6f, .tailAt = Point { 0.775f, 0.5f } });
    } else {
        panel({ .rect = { 0, 0, 0.4f, 1 }, .bg = img::care::kuni_sniff_twitch, .focus = { 0.1471f, 0.6185f }, .zoom = 2.2f });
        co_await kuni(Say { .text = "суп остыл, между прочим", .at = Point { 0.475f, 0.575f }, .tailAt = Point { 0.95f, 0.4375f } });
        co_await kuni(Say { .text = "я его два раза грела", .at = Point { 0.4f, 0.825f }, .join = true, .tailAt = Point { 0.5375f, 0.5f } });
    }
}

}   // namespace

Scene<world::care::PaintDay> ch5YaraShop(Ledger& L) {
    music("daily");
    co_await nightBefore();
    music("workshop");   // he arrives at the workshop
    page(Transition::FADE);   // time passes (w15: суббота, кружок)
    L.apply(world::care::LeftKuniAtHome {});   // «Кружок аэрографии. Куня дома.»
    // днём, в мастерской: homecoming() above is the evening of this day (ArtContinuity reads the file top to bottom)
    // two rows on this page, the car on a page of its own: three rows were a crowd, the car's lines lay on him and on the
    // painted fish (w16 c)
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::care::workshop_yara, .focus = { 0.5f, 0.45f } });   // taller: the page has two rows now (w16 c)
    // who is who before anybody speaks (wave 1 D: «сестру твою я проверила» came before it was clear who the sister was)
    // the box over the top-left wall, not over Yara at her table
    // Irina gets her own box on her own frame (full-w8-D p. 15: one box brought in three people at once)
    co_await narrate("Кружок аэрографии. Куня дома. Рядом Яра, подруга сестры.", Point { 0.25f, 0.267f }, 0.3f);   // a column top left, not a strip (w16 c)
    // his line under his head, her «и мне» on the next frame by her (wave 3 D: the two stood on each other's side)
    // left of him and close under the box, the short tail up to his mouth (wave 5 D: from under the two heads it pointed
    // between them; wave 6 D: from 0.68 the clamped tail still ended in the gap)
    // layout pass 2: wider and right of the box, so it no longer lies on its bottom
    co_await papik(Say { .text = "Блин. Грунт кончился. Надо за краской сгонять.", .at = Point { 0.3f, 0.75f }, .width = 0.29f, .tailAt = Point { 0.5f, 0.55f } });   // the tail up to his mouth: it ended between him and Yara (w20 c, two readers)   // narrower: the English one was a strip (w13 c); under the column, not right of it (w16 c)
    // both heads in the crop; her lines right above and below her face, his left of his (wave 6 D: «о. и мне» from the
    // top corner tailed toward his head, both readers asked whose lines these were)
    panel({ .rect = { 0.425f, 0.38f, 0.575f, 0.62f }, .bg = img::care::workshop_yara, .focus = { 0.7f, 0.42f }, .zoom = 1.6f });   // the row takes the rest of the page (w16 c)
    co_await yara(Say { .text = "о. и мне. синий металлик на исходе.", .at = Point { 0.75f, 0.133f }, .tailAt = Point { 0.725f, 0.4f } });
    // her «го» under his question and inside the frame (layout pass 1: at 0.925 it ran over the seam onto the car)
    co_await papik(Say { .text = "Ну… погнали вместе?", .at = Point { 0.275f, 0.6081f }, .width = 0.44f, .tailAt = Point { 0.3125f, 0.4625f } });
    co_await yara(Say { .text = "го. только Ирине скажу.", .at = Point { 0.3f, 0.86f }, .tailAt = Point { 0.6375f, 0.7f } });   // the tail to her chin: it tailed into his hand (w28 p83); its centre left of his cloud (NoBoxRightOfOrAboveAnEarlierOne)
    // her face, not the coveralls: «не обидь её» has an owner
    panel({ .rect = { 0, 0.38f, 0.425f, 0.62f }, .bg = img::care::irina_look, .focus = { 0.62f, 0.5f } });   // the redrawn art has her at 0.7: the old crop showed the hood, her tails ended on it (w34 c p86)   // the row takes the rest of the page (w16 c)
    co_await irina(Say { .text = "через час. и это…", .at = Point { 0.275f, 0.15f }, .width = 0.42f, .tailAt = Point { 0.5625f, 0.275f } });   // a column in the corner over her shoulder, off her eye (w26 p83)
    // docs/CAST.md «Конфликт с Ириной»: her friend, and she is the one who will breathe paint with her afterwards
    co_await irina(Say { .text = "не обидь её. мне с ней потом краской дышать.", .at = Point { 0.225f, 0.7f }, .join = true, .width = 0.5f, .tailAt = Point { 0.275f, 0.125f } });   // higher, off her crossed arms (w28 p83)
    // co_await narrate("Ирина, его сестра.", Point { 0.2f, 0.725f }, 0.36f);
    // the car on a big frame of its own, its lines on the garage wall; his question on his face, her answer by her and the
    // octopus (w16 c: on the bottom strip «бабушкина…» lay on him, «она плывёт» on the fish of the hood)
    page();
    music("yara");   // the drive to the paint shop, the shop and the bench: just the two of them (Irina waits in her car)
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::care::oka_aquarium, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Её машина. Аквариум на колёсах.", Point { 0.3f, 0.15f }, 0.54f);
    co_await yara(Say { .text = "бабушкина. расписала, чтоб не угнали. сигналки нет.", .at = Point { 0.36f, 0.15f }, .width = 0.34f, .tailAt = Point { 0.62f, 0.27f } });   // on the garage wall (w16 c)
    panel({ .rect = { 0.45f, 0.56f, 0.55f, 0.44f }, .bg = img::care::oka_aquarium, .focus = { 0.81f, 0.3f }, .zoom = 1.8f });   // his face (w16 c)
    co_await papik(Say { .text = "Она едет?", .at = Point { 0.22f, 0.14f }, .width = 0.3f, .tailAt = Point { 0.4005f, 0.2699f } });   // on the sky left of his face (w16 c)
    panel({ .rect = { 0, 0.56f, 0.45f, 0.44f }, .bg = img::care::oka_aquarium, .focus = { 0.6f, 0.42f }, .zoom = 1.4f });   // her and the octopus (w16 c)
    co_await yara(Say { .text = "она плывёт", .at = Point { 0.24f, 0.16f }, .width = 0.44f, .tailAt = Point { 0.475f, 0.2875f } });   // the chain up by her face, the octopus free (w31 c p86)   // left of her face, lower than his question across the gutter (w16 c)
    // a pun on herself, the law school she dropped («плавать» on an exam): her jokes are a beat too much (the test reader)
    co_await yara(Say { .text = "как я на сессии", .at = Point { 0.25f, 0.775f }, .join = true, .width = 0.44f, .tailAt = Point { 0.2625f, 0.1625f } });

    // her stake: the parents. The declined call is the first time it shows; she says it out loud in 5.7 («Кружок»)
    page();
    // the map on the phone: the call comes on the next frame, with its «вжжж» (wave 7 D: the call screen came first)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::oka_behind_map, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "пристегнись. ремень работает. дверь нет.", .at = Point { 0.525f, 0.1355f }, .width = 0.32f, .tailAt = Point { 0.1923f, 0.2616f } });   // top middle, by her: from the right corner her tail ran across the frame; a column, not a strip (w13 c)
    co_await papik(Say { .text = "Дверь?", .at = Point { 0.5f, 0.37f }, .tailAt = Point { 0.7375f, 0.3875f } });   // under hers, its right edge not past her right edge (the passed zone, w28 p85)
    co_await yara(Say { .text = "держи рукой на поворотах. шучу. ну, почти.", .at = Point { 0.2f, 0.8f }, .tailAt = Point { 0.15f, 0.5f } });   // below «Дверь?»: level with it the answer was read before the question (full-w10 c, 2 readers)
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::care::oka_behind_close, .focus = { 0.4298f, 0.487f }, .zoom = 1.1206f, .ignoreValidationErrors = true });   // the box order: checked by the author (2026-11-30)
    sound("buzz");
    co_await sfx("вжжж", Point { 0.48f, 0.12f });   // in: at 0.62 the English «bzzz» ran off the page right (layout pass 3)
    co_await narrate("Яра сбрасывает не глядя.", Point { 0.225f, 0.475f }, 0.4f);   // the call screen in the art has no name (full-w8-D p. 16)
    co_await yara(Say { .text = "потом. она опять про восстановление.", .at = Point { 0.375f, 0.825f }, .width = 0.6f, .tailAt = Point { 0.025f, 0.75f } });   // at the wheel, left of the phone
    // his eyes in the frame: the thought hangs by his ear, not over his face (wave 2 D)
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::care::oka_behind, .focus = { 0.72f, 0.3f }, .zoom = 1.8f });
    // the radio first, a wide strip at the top (fitted, it ran off the page; his face is at the bottom), his thought under it
    // co_await narrate("По радио девяностые. На светофоре они подпевают. Оба мимо нот.", Point { 0.5f, 0.15f }, 0.9f);
    co_await papik(Say { .text = "Мои тоже звонят. Про «девушку».", .kind = BubbleKind::THOUGHT, .at = Point { 0.3062f, 0.875f }, .tailAt = Point { 0.5125f, 0.6f } });   // the dots stop before his profile, not on his nose (w12 f)

    page();
    // a taller first frame (layout pass 1: in 0.275 of the page the three boxes lay on each other and off the page in
    // English): her call at the top between the two of them, then his look over the glasses on the right, her answer
    // on its level to the left
    panel({ .rect = { 0, 0, 1, 0.335f }, .bg = img::care::paint_shop, .focus = { 0.6374f, 0.4401f }, .zoom = 1.4859f });
    // co_await narrate("Магазин красок.", Point { 0.82f, 0.1189f });
    // her lines over her own head, between him and the counter (wave 3 D: on his side at x 0.25 their tails ran into his
    // face; the two heads are 0.15 apart here, which FaceZoneTest's SIDE skipped)
    co_await yara(Say { .text = "дядь Валер! как обычно. и ему грунт.", .at = Point { 0.58f, 0.2f }, .width = 0.27f, .tailAt = Point { 0.36f, 0.42f } });   // between the two heads: on Valera's head it hid his crown and brow (w12 c); his answer under it, not right of it (passed zone); wider and left, the English column lay on his eyes (w13 c); a column, not a 2:1 strip (w16 c); left, the English one lay on his hand at his brow (w17 c)
    // Valera speaks in his own bubbles: in boxes he stood in the frame and read as a quote from nowhere (reader review w11 c, both readers)
    co_await valera(Say { .text = "Яра, это кто?", .at = Point { 0.545f, 0.675f }, .width = 0.2f, .tailAt = Point { 0.675f, 0.525f } });   // left of his apron, under her column (w16 c, w17 c, passed zone)
    co_await yara(Say { .text = "с кружка. красит капот.", .at = Point { 0.14f, 0.74f }, .width = 0.225f, .tailAt = Point { 0.275f, 0.5875f } });
    panel({ .rect = { 0.725f, 0.335f, 0.275f, 0.445f }, .bg = img::care::paint_shop, .focus = { 0.78f, 0.4f }, .zoom = 2.f });
    co_await valera(Say { .text = "Грунт серый или белый?", .at = Point { 0.6f, 0.183f }, .width = 0.8f, .tailAt = Point { 0.56f, 0.4f } });
    co_await papik(Say { .text = "А какой лучше?", .at = Point { 0.417f, 0.817f }, .tailAt = Point { -0.05f, 0.4f } });   // he stands left of the counter, off the crop
    panel({ .rect = { 0, 0.335f, 0.725f, 0.445f }, .bg = img::care::paint_shop, .focus = { 0.3846f, 0.5288f }, .zoom = 1.6407f });
    co_await yara(Say { .text = "серый. белый всё прощает. ты и не узнаешь, что накосячил.", .at = Point { 0.76f, 0.15f }, .width = 0.5f, .tailAt = Point { 0.76f, 0.36f } });   // over her head on the shelves: lower it hid her face behind his shoulder (w12 c), on her cheek or his before (w11 c)
    co_await yara(Say { .text = "серый всё показывает", .at = Point { 0.6f, 0.8f }, .width = 0.36f, .tailAt = Point { 0.675f, 0.5625f } });   // on her, under her face   // a tail of its own up to her chin: tailless and apart from the first it was nobody's (w20 c, two readers)
    panel({ .rect = { 0, 0.78f, 1, 0.22f }, .bg = img::care::tab_tear, .focus = { 0.45f, 0.5f }, .zoom = 1.2f });
    // what the flyer says, in words: a silent tab was a riddle, and ch7 «бокс у Валеры» came from nowhere (author 2026-11-20)
    co_await narrate("У кассы объявление: «Сдаётся бокс. 18 м². Валера». Яра тихо отрывает язычок. В карман.", Point { 0.78f, 0.45f }, 0.4f);
    // co_await narrate("Думает, он не видел.", Point { 0.4f, 0.85f });

    // she glimpses the finished sketch before he decides to show it: the author's 2026-11-30 pick (the sketch_doodle page of
    // 2026-11-29 lost the catgirl and the stimulus for her question)
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::care::paint_shop, .focus = { 0.45f, 0.5f }, .zoom = 1.5f });
    // co_await narrate("Яра косится на его блокнот.", Point { 0.8f, 0.1f });
    co_await yara(Say { .text = "а ты чё рисуешь вообще? у тебя пальцы в графите.", .at = Point { 0.82f, 0.82f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.58f } });   // to her chin; low right on the counter, off her hand at her chin (w16 c)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::care::sketch_kuni, .focus = { 0.5f, 0.6f }, .zoom = 1.3f });
    fx(Fx::FOCUS);
    co_await papik(Say { .text = "Показать? Я его никому не показывал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.62f, 0.9f }, .width = 0.3f, .tailAt = Point { 0.93f, 0.7f } });   // his own hands on the notebook; low on the dark table under the sketchbook, off the drawn girl (w37 c: at the top right it touched her head)

    world::care::PaintDay day;
    day.shop = co_await choose<world::care::YaraShop>(L, {
        { .text = "Показать портрет Камори", .pick = world::care::ShopKamori {} },
        { .text = "Показать набросок Куни", .pick = world::care::ShopKuni {} },
        { .text = "«Да так, ерунда»", .pick = world::care::ShopNothing {} },
    });
    co_await match(day.shop, [](world::care::ShopKamori) { return showKamori(); }, [](world::care::ShopKuni) { return showKuni(); },
                   [](world::care::ShopNothing) { return nothing(); });

    // back at the hood with the grey primer they bought: the shop's «серый всё показывает» is about to come true
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::care::bench_tape, .focus = { 0.6f, 0.45f }, .zoom = 1.2f });
    co_await narrate("Обратно с банками и шаурмой «за грунт». Капот уже серый.", Point { 0.875f, 0.2511f }, 0.26f);   // narrow and tall: still a strip (w20 c, letterer and reader)   // a column over his hand, not a strip (letterer lz3)
    // her hands with the tape come in from the upper right
    co_await yara(Say { .text = "скотч по краю. тяни и прижимай сразу. «потом поправлю» — потом не поправишь.", .at = Point { 0.76f, 0.76f }, .width = 0.4f, .tailAt = Point { 1.05f, 0.55f } });   // on the floor bottom right, off the tape strip (w28 p91)   // lower: at 0.57 it covered «серый.» of the box above (full-w10 c, 2 readers)   // left of the taller column above: in English they touched (w20 c)
    panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::care::workshop_yara, .focus = { 0.7f, 0.5f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Тут я ничей. Просто руки со скотчем.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.45f }, .width = 0.2f, .tailAt = Point { 0.4324f, 0.1201f } });   // a column, not a strip (w20 c)
    // the crop leaves room right of her face: the line stands by her and inside the page (it ran off the bottom)
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::care::workshop_yara, .focus = { 0.7f, 0.45f }, .zoom = 1.7f });
    co_await yara(Say { .text = "держи. последний штрих — твой. одна линия. не думай, просто веди.", .at = Point { 0.84f, 0.48f }, .width = 0.31f, .tailAt = Point { 0.6625f, 0.6625f } });

    // the ch4 hand over his hand comes back, without her hand this time; and the phone in his pocket
    page();
    // a memory: the sepia says it before the caption does (wave 1 D: «Сейчас — нет» stood on her hand over his); whose hand
    // and when, by name (wave 2 D: «чья рука?»)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::workshop::hand_over_hand, .focus = { 0.6f, 0.35f }, .tone = Tone::SEPIA });   // both hands: hers came in from the top (wave 3 D: the crop kept only his)
    // co_await narrate("В первый день Яра вела его руку: «ближе к металлу».", Point { 0.7054f, 0.1889f });
    // co_await narrate("Сейчас её руки нет. Он ведёт сам.", Point { 0.75f, 0.78f }, 0.46f);   // higher: the English ran out of the bottom (layout pass 1); a column like the English, not a strip (w17 c)
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::care::bench_line, .focus = { 0.35f, 0.6f }, .zoom = 1.6f });
    // co_await narrate("Куня: «ты где? суп стынет».", Point { 0.7076f, 0.1889f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::care::bench_line, .focus = { 0.5f, 0.5f }, .zoom = 1.3f });
    fx(Fx::FOCUS);
    sound("buzz");
    co_await sfx("вжжж", Point { 0.86f, 0.34f });   // at the frame edge by his shoulder, where his pocket is, off the airbrush: on the airbrush close-up it read as the airbrush (w20 c reader)
    co_await papik(Say { .text = "Глянуть? Одна секунда.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8466f, 0.107f }, .tailAt = Point { 1.05f, 0.2f } });   // his arm with the airbrush from the upper right
    day.stroke = co_await choose<world::care::Stroke>(L, {
        { .text = "Глянуть на телефон", .pick = world::care::StrokeLook {} },
        { .text = "Не глядеть. Вести", .pick = world::care::StrokeSteady {} },
    });
    co_await match(day.stroke, [](world::care::StrokeLook) { return glance(); }, [](world::care::StrokeSteady) { return steady(); });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::bench_thermos, .focus = { 0.5f, 0.5f } });
    // the box over the masks on the wall, her line under her own head (wave 2 D: both covered her)
    // «говорит капоту» and the cloud by her face: the line is hers (wave 5 D: it read as his thought)
    // co_await narrate("Потом чай из её термоса. Яра говорит капоту, не ему:", Point { 0.17f, 0.24f }, 0.32f);
    co_await yara(Say { .text = "странно. обычно к концу занятия мне хочется домой. сейчас нет.", .at = Point { 0.2f, 0.7f }, .width = 0.3f, .tailAt = Point { 0.375f, 0.4875f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::care::irina_look, .focus = { 0.5f, 0.4f } });
    // her weekday reaches into her one Saturday thing: the «дома отчёт» of IrinaCar is set up here (wave 2 D: «перед кем?»)
    co_await irina(Say { .text = "я в машине посижу. с ноутом. квартальный отчёт сам себя не напишет.", .at = Point { 0.3f, 0.28f }, .tailAt = Point { 0.6f, 0.3125f } });   // nearer her: the tail ended far from her mouth (w33 c p97)

    co_await homecoming(day);
    co_return day;
}

}   // namespace story

KN_SANDBOX(ch5_yara_shop) {
    story::Ledger L;
    co_await story::ch5YaraShop(L);
}
// Kuni was here 😸
