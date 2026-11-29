// 5.8б «Ника: ютуб на двоих»: no romance, no «ты мне нравишься». A tuesday evening, Nika in the dorm, he at the laptop,
// one screen shared over the call: they watch videos and laugh in sync. ⭐ Ch5Watch (what to watch), then she shows him her
// diploma, because there is nobody else to show it to. Why he might want a living person next to him at all.
// The closing shot of Kuni listening in the corridor is the night twin of `kuni_at_door` (the laugh is at night).
#include "Scenes.h"
#include "story/images/Ch5.h"

using namespace kn;

namespace story {

namespace {

/// Under the choice of her diploma: his answer on his frame (right), hers on her face (left) (wave 2 D: «Покажи» stood on Nika).
void hisFrame() {
    panel({ .rect = { 0.6f, 0.4f, 0.4f, 0.6f }, .bg = img::ch5::laptop_night, .focus = { 0.6f, 0.4f }, .zoom = 1.8f });
}

/// Her face follows her answer (the author: «на созвонах у Ники одно выражение»).
void herFrame(const Image& face) {
    panel({ .rect = { 0, 0.4f, 0.6f, 0.6f }, .bg = face, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
}

Screen feed(std::vector<AString> lines) {
    return { .kind = ScreenKind::EDITOR, .title = "ютуб", .lines = std::move(lines), .rows = 9 };
}

Scene<> hundred() {
    // a staircase, right-high to left-low: «плей» is read before her «стой» (wave 2 D: her cloud stood higher than the box)
    co_await narrate("Выпуск «+100400»: топ фейлов недели. Они жмут «плей» одновременно, считая вслух: «три, два, один».", Point { 0.833f, 0.15f });
    co_await nika(Say { .text = "стой. на пятом. мужик с ведром. смотри на ведро.", .at = Point { 0.84f, 0.56f }, .width = 0.28f, .tailAt = Point { 0.76f, 0.66f } });   // on her ear: at 0.68 the cloud lay on her eye (w12, FaceZoneTest)
    co_await narrate("Он смотрит на ведро. Смеётся на секунду раньше неё, и в динамике выходит эхо.", Point { 0.833f, 0.867f });
    co_await sfx("ха-ха!", Point { 0.3f, 0.64f });   // over the box, not on it: there its letters lay on the echo line (sfxCoverError)   // the two laughs, under the box about the echo (wave 7 D)
    co_await nika(Say { .text = "ты заржал первым. зафиксировано. ведро теперь твоё.", .at = Point { 0.17f, 0.86f }, .tailAt = Point { 0.36f, 0.62f } });
}

Scene<> blaster() {
    co_await narrate("Ваня Бластер ест просроченную тушёнку из бункера. Лицо — как у сапёра на последнем проводе.", Point { 0.817f, 0.15f }, 0.32f);
    co_await nika(Say { .text = "он каждый раз говорит «мы вернёмся к этому в следующем выпуске». никуда они не возвращаются.", .at = Point { 0.217f, 0.183f }, .tailAt = Point { 0.36f, 0.5f } });
    // his voice from his side of the call, not on her face (OffFrameVoiceTest)
    co_await papik(Say { .text = "Он жуёт так, будто подписывает капитуляцию", .at = Point { 0.18f, 0.68f }, .width = 0.32f, .tailAt = Point { -0.05f, 0.62f } });   // left of her chin: at 0.35 it lay on it
    co_await nika(Say { .text = "всё. я это использую. «подписываю капитуляцию» — в дипломе будет.", .at = Point { 0.233f, 0.883f }, .tailAt = Point { 0.4f, 0.62f } });
}

Scene<> horror() {
    co_await narrate("лучшийфнафер31 проходит хоррор и обещает «не страшно». Через три минуты — первый скример.", Point { 0.833f, 0.15f }, 0.28f);   // layout pass 1: at 0.2 wide it ran off the page top
    co_await narrate("Ника визжит в микрофон. Он вздрагивает так, что где-то за его спиной кот открывает один глаз.", Point { 0.2f, 0.117f }, 0.36f);
    co_await nika(Say { .text = "ты вскрикнул", .at = Point { 0.183f, 0.533f }, .width = 0.24f, .tailAt = Point { 0.44f, 0.57f } });
    co_await papik(Say { .text = "Я чихнул", .at = Point { 0.183f, 0.75f }, .tailAt = Point { 0, 0.65f } });
    co_await nika(Say { .text = "ага. чихнул. на три октавы.", .at = Point { 0.217f, 0.933f }, .tailAt = Point { 0.475f, 0.6375f } });
}

Scene<> look() {
    co_await papik(Say { .text = "Покажи", .at = Point { 0.7332f, 0.057f }, .tailAt = Point { 0.3759f, 0.41f } });
    herFrame(img::ch5::nika_call_soft);
    co_await nika(Say { .text = "ну… ладно. только не смейся. это общага. моя, только пустая.", .at = Point { 0.7273f, 0.1482f }, .tailAt = Point { 0.5f, 0.472f } });
    // the shared screen and the window she lit on purpose: a page of its own, so the frame above stays light
    page();
    // the render itself, the one lit window in it (wave 1 D: both readers wanted to see it)
    // the crop keeps the one lit window (upper right) in; it is high on the facade, not «on the third floor» (wave 2 D: «все окна тёмные»)
    // layout pass 1: the render gives 0.04 to the bottom row, where her long answer ran off the page in English; the box
    // sits lower, it ran off the page top
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::ch5::nika_diploma, .focus = { 0.55f, 0.4f } });
    co_await narrate("Она делится экраном. Пустой коридор, облупленная краска, лампы на потолке. Всё по миллиметру: она часами считала плитку.", Point { 0.85f, 0.42f }, 0.28f);
    // him, her, then the two of them: his question from his side of the call over all of her, her answer on her (wave 5 D:
    // «А там, наверху» hung on the render with its tail off the border, nobody's; full-w8-D pp. 33–38: the same grid of
    // two faces page after page)
    panel({ .rect = { 0.4f, 0.46f, 0.6f, 0.22f }, .bg = img::ch5::laptop_night, .focus = { 0.6f, 0.38f }, .zoom = 1.7f });
    co_await papik(Say { .text = "А там, наверху. В одном окне горит свет.", .at = Point { 0.24f, 0.24f }, .tailAt = Point { 0.5f, 0.42f } });
    panel({ .rect = { 0, 0.46f, 0.4f, 0.22f }, .bg = img::ch5::nika_call_soft, .focus = { 0.58f, 0.42f } });   // she on the left, the line by her chin (at 1.6 it lay on her mouth: FaceZoneTest)
    co_await nika(Say { .text = "…ты заметил", .at = Point { 0.72f, 0.78f }, .width = 0.54f, .tailAt = Point { 0.55f, 0.62f } });
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::ch5::nika_dorm, .focus = { 0.5f, 0.42f }, .zoom = 1.1f });
    co_await papik(Say { .text = "Там кто-то живёт?", .at = Point { 0.82f, 0.16f }, .tailAt = Point { 1.05f, 0.16f } });   // his voice from his side of the call
    // not «ты первый, кто заметил» (wave 2 D: the same template as Yara's «ты первый, кто так сказал»)
    co_await nika(Say { .text = "я нарочно. все смотрят на коридор. а ты на окно. Савельев полгода смотрит и не видит.", .at = Point { 0.24f, 0.56f }, .width = 0.42f, .tailAt = Point { 0.5f, 0.3f } });
}

Scene<> later() {
    co_await papik(Say { .text = "Давай завтра. Глаза слипаются.", .at = Point { 0.5f, 0.15f }, .tailAt = Point { 0.3759f, 0.41f } });
    panel({ .rect = { 0, 0.4f, 0.6f, 0.6f }, .bg = img::ch5::nika_call, .focus = { 0.5f, 0.3f }, .zoom = 1.1f });   // her face higher and smaller than herFrame: the long caption under it lay on her mouth
    co_await nika(Say { .text = "ага. давай. я всё равно ещё не дорисовала лестницу.", .at = Point { 0.733f, 0.15f }, .tailAt = Point { 0.5125f, 0.35f } });
    co_await narrate("Она не обижается. Просто закрывает окно с моделью, и в динамике слышно, как она отхлёбывает из кружки.", Point { 0.367f, 0.817f }, 0.7f);   // under her chin, not on her mouth; 0.62: at 0.92 it was over half the page wide (layout pass 1); 0.7 and higher: it ran off the page bottom (layout pass 2)
}

}   // namespace

Scene<ch5::NikaWatch> ch5NikaWatch(Ledger& L) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // all of her, not a head on the screen (wave 3 D: pp. 33–38 were one head): cross-legged on the dorm bed, dinner from
    // the packet. «смотрим одно и то же», not «по очереди» (wave 3 D: below they press play at the same time)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch5::nika_dorm, .focus = { 0.5f, 0.45f } });
    co_await narrate("Вторник, вечер. Ника пишет: «врубай ютуб».", Point { 0.86f, 0.3f }, 0.26f);
    co_await nika(Say { .text = "правила. смотрим вместе. смеёмся вслух. комментировать можно.", .at = Point { 0.17f, 0.26f }, .tailAt = Point { 0.475f, 0.3125f } });
    co_await narrate("Ужин дипломника: сухая лапша прямо из пачки. Носки разные.", Point { 0.17f, 0.76f }, 0.3f);   // layout pass 1: at 0.86 it ran over the seam
    // over his shoulder, smiling: the side shot of him at the laptop closed both pages of the call before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch5::laptop_night_shoulder, .focus = { 0.5f, 0.5f } });
    screen(feed({ "> +100400: ТОП ФЕЙЛОВ НЕДЕЛИ (мужик с ведром)", "> Ваня Бластер: ем еду из бункера",
                  "> лучшийфнафер31: проходим хоррор. не страшно (страшно)" }));
    co_await papik(Say { .text = "Мы просто смотрим ролики. Вместе смеёмся. Как же хорошо.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.2f }, .tailAt = Point { 0.2125f, 0.3125f } });   // over the shelves, the dots to his head

    auto watch = co_await choose<ch5::NikaWatch>(L, {
        { .text = "«+100400»", .pick = ch5::WatchHundred {} },
        { .text = "«Ваня Бластер»", .pick = ch5::WatchBlaster {} },
        { .text = "«лучшийфнафер31»", .pick = ch5::WatchHorror {} },
    });
    page();
    // her face follows the video: she laughs at the bucket, is unimpressed by Vanya, teases him over the scream
    const Image& face = match(watch, [](ch5::WatchHundred) -> const Image& { return img::ch5::nika_call_laugh; },
                              [](ch5::WatchBlaster) -> const Image& { return img::ch5::nika_call_skeptic; },
                              [](ch5::WatchHorror) -> const Image& { return img::ch5::nika_call; });
    panel({ .rect = { 0, 0, 1, 1 }, .bg = face, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await match(watch, [](ch5::WatchHundred) { return hundred(); }, [](ch5::WatchBlaster) { return blaster(); },
                   [](ch5::WatchHorror) { return horror(); });

    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.4f }, .bg = img::ch5::laptop_night, .focus = { 0.4f, 0.45f }, .zoom = 1.4f });
    co_await narrate("Два часа. Никакой хуйни. Они просто сидят в двух разных городах и смеются.", Point { 0.32f, 0.5f }, 0.55f);
    // her request on her own frame, not on his (wave 1 D)
    // the dorm frame: her face up top, the long request over her knees, not over her mouth (wave 3 D)
    panel({ .rect = { 0, 0, 0.45f, 0.4f }, .bg = img::ch5::nika_dorm, .focus = { 0.57f, 0.4f } });
    co_await nika(Say { .text = "слушай. у меня просьба. я диплом тащу уже полгода, а показать некому. хочешь?", .at = Point { 0.5f, 0.72f }, .width = 0.9f, .tailAt = Point { 0.5f, 0.25f } });
    auto diploma = co_await choose<ch5::NikaDiploma>(L, {
        { .text = "«Покажи»", .pick = ch5::DiplomaLook {} },
        { .text = "«Давай завтра»", .pick = ch5::DiplomaLater {} },
    });
    hisFrame();
    co_await match(diploma, [](ch5::DiplomaLook) { return look(); }, [](ch5::DiplomaLater) { return later(); });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch5::kuni_at_door_night, .focus = { 0.5f, 0.4f } });
    co_await narrate("В коридоре у стены сидит Куня, глаза закрыты. Из кабинета слышен его смех. Тот, который она слышит редко.", Point { 0.4126f, 0.2782f });
    // his thought in the study, where he is laughing (wave 1 D: on her frame it read as hers)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch5::laptop_night, .focus = { 0.35f, 0.4f }, .zoom = 1.3f });
    // width 0.46: at 0.42 the text stuck out of the cloud (layout pass 1)
    co_await papik(Say { .text = "С Куней надо быть осторожным: я не знаю, чего ей стоит каждое слово. С Никой можно просто ржать над ведром.", .kind = BubbleKind::THOUGHT, .at = Point { 0.32f, 0.3f }, .width = 0.46f, .tailAt = Point { 0.78f, 0.36f } });
    page();
    // a portrait of its own, not a zoomed landscape (wave 7 D: murky, and her closed eyes read as asleep): awake, the ear
    // and her head turned to the door, the line of his light under it
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::ch5::kuni_at_door_ear_night, .focus = { 0.5f, 0.5f } });
    co_await narrate("Она не заходит. Сидит и слушает, пока смех не стихает. Одно ухо повёрнуто к двери.", Point { 0.8474f, 0.1112f });
    co_return watch;
}

}   // namespace story

KN_SANDBOX(ch5_nika_watch) {
    story::Ledger L;
    co_await story::ch5NikaWatch(L);
}
// Kuni was here 😸
