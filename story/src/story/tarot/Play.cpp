// The tarot minigame (docs/art/tarot.md): she asks what he wants to ask, he assembles the question by the rules, picks a
// spread, she lays the cards and reads them fitted to the question. Cosmetic: nothing goes into the ledger.
// Its pages are flagged (`minigame`): not in `--dump`, not in the history. The only randomness is `kn::roll`.
#include "Deck.h"
#include "Scenes.h"
#include "story/Cast.h"
#include "story/images/Tarot.h"

#include <algorithm>
#include <array>
#include <numeric>
#include <span>

using namespace kn;

namespace story {
namespace {

/// Every choice of the minigame is the player's own voice (the fourth wall): Windows 95 buttons.
const ChoiceStyle PLAYER { .from = ChoiceFrom::PLAYER };

using namespace tarot;

/// A frame of her at the desk for the lower panel of a beat: what she does in it (docs/art/tarot.md, «Кадры Куни»).
/// `table_solo` is the default close-up of the desk; the others are framed whole.
struct Frame {
    const kn::Image& image;
    Point focus;
    float zoom;
};
const Frame DESK { img::tarot::table_solo, { 0.7f, 0.4f }, 1.8f };
const Frame DESK_CARDS { img::tarot::table_solo, { 0.5f, 0.7f }, 1.8f };   // the same desk under a spread: on the cards
const Frame SHUFFLE { img::tarot::shuffle, { 0.6f, 0.4f }, 1.f };
const Frame TURN { img::tarot::turn, { 0.65f, 0.45f }, 1.f };
const Frame THINK { img::tarot::think, { 0.5f, 0.45f }, 1.f };
const Frame LEAN { img::tarot::lean, { 0.47f, 0.45f }, 1.f };
const Frame SMILE { img::tarot::smile, { 0.62f, 0.45f }, 1.f };

/// One beat at her desk: an overview on top, her below, where the lines of the beat go. She talks to the player alone,
/// so Papik is cut out of the frame (`table_solo`).
void tableBeat(const Frame& below = DESK) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::tarot::table_solo_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1201f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = below.image, .focus = below.focus, .zoom = below.zoom });
}

constexpr AStringView whenOf(Horizon h) {
    switch (h) {
        case Horizon::MONTH: return " в ближайший месяц";
        case Horizon::YEAR: return " в этом году";
        case Horizon::NO_LIMIT: break;
    }
    return {};
}

/// The question as the player assembled it: open, about his own part, with a horizon. Never a «да/нет» and never about
/// somebody else's will (a bad one is turned around by Kuni before it gets here).
AString questionOf(const Spoken& q) {
    const AString where = AString(" ") + whereOf(q.area);
    const AString when = whenOf(q.horizon);
    switch (q.focus) {
        case Focus::MY_PART: return "Что мне стоит изменить в себе" + where + when + "?";
        case Focus::MY_FEELINGS: return "Что я на самом деле чувствую по поводу " + AString(aboutOf(q.area)) + when + "?";
        case Focus::OBSTACLE: return "Что мне мешает" + where + when + "?";
        case Focus::NEXT_STEP: return "Какой шаг мне сделать" + where + when + "?";
        case Focus::FOR_HIM: return "Что я могу сделать, чтобы лучше понять его чувства" + when + "?";
        case Focus::FOR_HER: return "Что я могу сделать, чтобы лучше понять её чувства" + when + "?";
    }
    return {};
}

Scene<Focus> askFocus(Area area) {
    tableBeat(THINK);
    co_await kuni(Say { .text = "теперь про что именно. и помни: спрашиваем про твою часть, а не про чужую голову.", .at = Point { 0.8147f, 0.2656f }, .tailAt = Point { 0.6375f, 0.3125f } });
    co_return co_await choice<Focus>({
        { .text = "Что мне изменить в себе", .pick = Focus::MY_PART },
        { .text = "Что я на самом деле чувствую", .pick = Focus::MY_FEELINGS },
        { .text = "Что мне мешает", .pick = Focus::OBSTACLE },
        { .text = "Какой шаг мне сделать", .pick = Focus::NEXT_STEP },
        { .text = "«А он меня любит?»", .pick = Focus::FOR_HIM, .visible = area == Area::LOVE },
        { .text = "«А она меня любит?»", .pick = Focus::FOR_HER, .visible = area == Area::LOVE },
    }, PLAYER);
}

Scene<Horizon> askHorizon() {
    tableBeat(LEAN);
    co_await kuni(Say { .text = "и на какой срок. карты любят рамки, без них они отвечают туманом.", .at = Point { 0.845f, 0.2127f }, .tailAt = Point { 0.65f, 0.325f } });
    co_return co_await choice<Horizon>({
        { .text = "В ближайший месяц", .pick = Horizon::MONTH },
        { .text = "В этом году", .pick = Horizon::YEAR },
        { .text = "Без срока", .pick = Horizon::NO_LIMIT },
    }, PLAYER);
}

/// He holds the question in his head: no words, no area.
Scene<Question> askInHisHead() {
    tableBeat(LEAN);
    co_await kuni("ладно, спрашивай про себя. только про себя, а не про соседа. и не «да или нет»~");
    co_await narrate("Он держит вопрос в голове. Слов не нужно.");
    co_return InHisHead {};
}

/// The question about an area, assembled by the rules and spoken aloud (in the menu reading there is no Papik: `solo`).
Scene<Question> askAloud(Area area, bool solo) {
    const Focus focus = co_await askFocus(area);
    if (focus == Focus::FOR_HIM || focus == Focus::FOR_HER) {
        tableBeat();
        co_await kuni(focus == Focus::FOR_HIM ? "стоп. карты не знают, что у него в голове. спросим про твою часть."
                                              : "стоп. карты не знают, что у неё в голове. спросим про твою часть.");
    }
    const Spoken spoken { .area = area, .focus = focus, .horizon = co_await askHorizon() };
    const AString question = questionOf(spoken);

    tableBeat();
    co_await kuni(Say { .text = "ну всё. говори вопрос вслух. громко и с выражением~", .at = Point { 0.8313f, 0.1598f }, .tailAt = Point { 0.7125f, 0.425f } });
    if (solo) co_await narrate("Ты говоришь вопрос вслух: «" + question + "»", Point { 0.183f, 0.2518f });
    else co_await papik(Say { .text = question, .at = Point { 0.425f, 0.225f }, .tailAt = Point { -0.05f, 0.25f } });   // he is the camera across the desk: off the left edge, not a tailless line by her (w14 debt)
    if (spoken.horizon == Horizon::NO_LIMIT) {
        co_await kuni("без срока, ну ладно. ответ будет с туманом. зато честно.");
    } else {
        co_await kuni(Say { .text = "хороший вопрос. открытый, про тебя и со сроком. мне нравится.", .at = Point { 0.225f, 0.75f }, .tailAt = Point { 0.4125f, 0.8f } });
    }
    co_return spoken;
}

/// `solo` is captured by value: a match() over scenes calls the lambda lazily, after this function has returned, so a
/// `[&]` read its dead parameter (the menu reading got Papik's voice, TarotTest.MenuReadingIsSoloOneSpreadAndEndsInTheMenu).
Scene<Question> askQuestion(Topic topic, bool solo) {
    return match(topic, [solo](Area area) { return askAloud(area, solo); }, [](InHisHead) { return askInHisHead(); });
}

/// A place in a spread: its name on the reading («Что мешает») and what the verdict says of a card that hit there.
struct Place {
    AStringView name;
    AStringView says;   // «вердикт: «Башня», на «что мешает»: <this>.»
};
constexpr std::array<Place, 3> THREE = {{
    { "Что было", "старое ещё с тобой" },
    { "Что сейчас", "это прямо сегодня" },
    { "Что дальше", "туда всё и идёт" },
}};
constexpr std::array<Place, 5> FIVE = {{
    { "Суть", "в ней весь вопрос" },
    { "Что мешает", "вот и помеха" },
    { "Что помогает", "на неё и обопрись" },
    { "Твой шаг", "шаг за тобой" },
    { "Чем кончится", "к этому всё идёт" },
}};
constexpr std::array<Place, 1> YES_NO = {{ { "Ответ", {} } }};   // the verdict says its «да» or «нет» instead

/// The places of a spread: their number is the number of cards.
constexpr std::span<const Place> placesOf(Spread spread) {
    switch (spread) {
        case Spread::THREE: return THREE;
        case Spread::FIVE: return FIVE;
        case Spread::YES_NO: break;
    }
    return YES_NO;
}

/// The single card's answer, said under it and again in the verdict.
AStringView yesNoOf(const Drawn& d) { return d.reversed ? "скорее «не сейчас»" : "скорее «можно»"; }

/// Where the hit card lay, for the verdict: «на «что мешает»: вот и помеха».
AString placeOf(Spread spread, size_t position, const Drawn& d) {
    if (spread == Spread::YES_NO) return "одна-единственная: " + AString(yesNoOf(d));
    const Place& place = placesOf(spread)[position];
    return "на «" + AString(place.name).lowercase() + "»: " + place.says;
}

/// The cards, drawn without repeats; each also gets its side up or down. The numbers go into the save (`roll`).
AVector<Drawn> drawCards(size_t count) {
    AVector<size_t> pool(CARDS);
    std::iota(pool.begin(), pool.end(), size_t(0));
    AVector<Drawn> drawn;
    for (size_t i = 0; i < count; ++i) {
        const size_t at = roll(uint32_t(pool.size()));
        const bool reversed = roll(2) == 1;
        drawn.push_back({ .index = pool[at], .reversed = reversed });
        pool.erase(pool.begin() + std::ptrdiff_t(at));
    }
    return drawn;
}

/// The spread as it lies now: `opened` cards face up, the rest face down, then the text panel under them. Rows of three
/// (a single card is bigger, five cards are smaller to leave the desk its room), manga order: right to left, top to
/// bottom. Under each row there is a strip of paper: the keywords of an open card are written there (upright). `below`:
/// what she does in the panel under the cards. `scale` shrinks the cards to leave the panel under them more room (the
/// last screen, where the whole verdict has to fit).
void spreadPage(std::span<const Drawn> cards, size_t opened, const Frame& below, float scale = 1.f) {
    page();
    const size_t count = cards.size();
    const float w = scale * [&] {
        if (count == 1) return 0.42f;
        if (count > 3) return 0.28f;
        return 1.f / 3.f;
    }();
    const float cardH = w / 0.68f / 1.5f;   // a card is about 0.68 as wide as tall; the page is 1 : 1.5
    const float CAPTION = 0.05f;             // two lines of keywords under the card
    const float h = cardH + CAPTION;
    const size_t rows = (count + 2) / 3;
    for (size_t row = 0; row < rows; ++row) {
        const size_t inRow = std::min<size_t>(3, count - row * 3);
        const float left = (1.f - float(inRow) * w) * 0.5f;
        for (size_t i = inRow; i-- > 0;) {
            const size_t n = row * 3 + i;
            const bool open = n < opened;
            panel({ .rect = { left + float(i) * w, float(row) * h, w, cardH },
                    .bg = open ? cards[n].card().face : img::tarot::card_back, .focus = { 0.5f, 0.5f }, .silent = true });
            if (open) screen(faceOf(cards[n]));
        }
    }
    const float top = float(rows) * h;
    panel({ .rect = { 0, top, 1, 1 - top }, .bg = below.image, .focus = below.focus, .zoom = below.zoom });
}

/// The third box of a card is a hypothesis fitted to the question (Interpretations.cpp). With no area («in his head») she
/// cannot fit it, and says so honestly: it is about what he asked.
AStringView interpretationLine(const Drawn& d, const Question& question, size_t position) {
    static constexpr auto ABOUT = std::to_array<AStringView>({
        "это про то, о чём ты спросил. о чём именно, я не знаю, так что примерь на свой вопрос сам.",
        "и снова про твой вопрос. ты знаешь, о чём он, а я только гадаю~",
        "может, это про тот самый вопрос, а может, про что-то рядом. тебе виднее.",
    });
    return match(question,
                 [&](const Spoken& s) { return interpretationOf(d, s.area, wantsOf(s.focus)); },
                 [&](InHisHead) { return ABOUT[position % ABOUT.size()]; });
}

/// The question said back to him on the last screen.
AString saidBackOf(const Question& question) {
    return match(question,
                 [](const Spoken& s) { return "твой вопрос: «" + questionOf(s) + "»"; },
                 [](InHisHead) { return AString("твой вопрос остался у тебя в голове. и правильно, он твой."); });
}

/// The verdict of the last screen, two boxes (each within 120 characters): where the card lay, then what it says to his
/// question.
struct VerdictBoxes {
    AString where;
    AString what;
};
VerdictBoxes verdictBoxesOf(std::span<const Drawn> cards, Spread spread, AOptional<size_t> hit, const Question& question) {
    if (!hit) return { "вердикт: ни одна карта не попала", missOf(question) };
    const Drawn& d = cards[*hit];
    return { "вердикт: " + d.title() + ", " + placeOf(spread, *hit, d) + ".", hitOf(d, question) };
}

Scene<Verdict> reading(Question question, Spread spread, bool explain) {
    const auto places = placesOf(spread);
    const auto cards = drawCards(places.size());

    spreadPage(cards, 0, SHUFFLE);
    sound("page");
    co_await kuni(Say { .text = spread == Spread::YES_NO ? "одна карта. карты не любят «да» и «нет», но ладно, спросим."
                                           : "тасую… раскладываю. не подглядывай, пока не открою~", .at = Point { 0.1968f, 0.1702f }, .tailAt = Point { 0.375f, 0.3f } });
    // every card of this deck is a major arcana (a strong card): she says so once, not before each card
    spreadPage(cards, 0, LEAN);
    co_await kuni(Say { .text = "в колоде только старшие арканы, сильные карты. просто так они не выпадают.", .at = Point { 0.1451f, 0.2337f }, .tailAt = Point { 0.35f, 0.3125f } });
    if (explain) co_await kuni(Say { .text = "и помни: я только подсказываю. что это значит, решаешь ты.", .at = Point { 0.1605f, 0.6374f }, .join = true });

    int mood = 0;
    for (size_t i = 0; i < cards.size(); ++i) {
        const Drawn& d = cards[i];
        mood += moodOf(d);
        spreadPage(cards, i + 1, TURN);
        sound("shimmer");
        co_await kuni(Say { .text = AString(places[i].name) + ": " + d.card().name + (d.reversed ? ", перевёрнутая." : "."), .at = Point { 0.3072f, 0.086f }, .width = 0.225f, .tailAt = Point { 0.475f, 0.2f } });
        co_await kuni(Say { .text = d.text(), .at = Point { 0.25f, 0.425f }, .join = true, .tailAt = Point { 0.3375f, 0.0875f } });
        // the box that depends on the area and on the question: a page of its own (three long boxes do not fit under the
        // cards), with the spread as it lies on top of it
        spreadPage(cards, i + 1, THINK);
        co_await kuni(Say { .text = interpretationLine(d, question, i), .at = Point { 0.225f, 0.45f }, .tailAt = Point { 0.4375f, 0.4125f } });
        if (spread == Spread::YES_NO) {
            co_await kuni(Say { .text = d.reversed ? "это скорее «нет». но не «никогда», а «не сейчас»." : "это скорее «да». но не «обязательно», а «можно»~", .join = true });
        }
    }

    // he has to lay it on himself, or the cards do not work: which card hit the closest
    const Verdict verdict = verdictOf(mood);
    spreadPage(cards, cards.size(), DESK_CARDS);
    co_await kuni(Say { .text = "а теперь примерь на себя. какая карта попала точнее всего?", .at = Point { 0.675f, 0.2f }, .tailAt = Point { 0.8875f, 0.1875f } });
    AVector<Option<AOptional<size_t>>> hits;
    for (size_t i = 0; i < cards.size(); ++i) hits.push_back({ .text = cards[i].title(), .pick = i });
    hits.push_back({ .text = "Ни одна не подошла", .pick = std::nullopt });
    const AOptional<size_t> hit = co_await choice<AOptional<size_t>>(std::move(hits), PLAYER);

    // The last screen of the reading is the one the player screenshots: his question, the cards that fell and what the
    // spread means, all on one page. Keep all three on it: every card face up, the question said back to him, and the
    // verdict (the card he picked × its place × his question, hitOf / missOf, then the mood of the whole spread, fitOf).
    spreadPage(cards, cards.size(), SMILE, 0.75f);
    co_await kuni(Say { .text = saidBackOf(question), .at = Point { 0.27f, 0.12f }, .width = 0.52f, .tailAt = Point { 0.5f, 0.25f } });
    const auto [where, what] = verdictBoxesOf(cards, spread, hit, question);
    co_await kuni(Say { .text = where, .at = Point { 0.225f, 0.35f }, .join = true, .width = 0.46f, .tailAt = Point { 0.275f, 0.125f } });
    co_await kuni(Say { .text = what, .at = Point { 0.285f, 0.614f }, .width = 0.42f, .tailAt = Point { 0.5125f, 0.4625f } });   // narrower, left: its right edge stood 8% past «where» read before it (passed zone, 2026-11-23)
    co_await kuni(Say { .text = "так что " + AString(fitOf(question, verdict)) + " решаешь всё равно ты",
                        .at = Point { 0.2f, 0.875f }, .join = true, .width = 0.42f, .tailAt = Point { 0.275f, 0.65f } });
    co_return verdict;
}

Scene<Spread> askSpread() {
    tableBeat();
    co_await kuni(Say { .text = "осталось выбрать расклад. сколько карт спрашиваем?", .at = Point { 0.1679f, 0.2166f }, .tailAt = Point { 0.325f, 0.45f } });
    co_return co_await choice<Spread>({
        { .text = "Три карты", .pick = Spread::THREE },
        { .text = "Пять карт", .pick = Spread::FIVE },
        { .text = "Да или нет", .pick = Spread::YES_NO },
    }, PLAYER);
}

/// The first choice of a reading, in the order of the menu.
struct TopicOption {
    AStringView text;
    Topic topic;
};
const std::array<TopicOption, 6> TOPICS = {{
    { "Работа", Area::WORK },
    { "Учёба", Area::STUDY },
    { "Отношения", Area::LOVE },
    { "Деньги", Area::MONEY },
    { "Здоровье и самочувствие", Area::HEALTH },
    { "Я озвучу вопрос у себя в голове", InHisHead {} },
}};

/// What the reading is about. A topic asked in an earlier reading is crossed out: the same question cannot be asked twice.
Scene<Topic> askTopic(const AVector<Topic>& asked) {
    AVector<Option<Topic>> options;
    for (const auto& [text, topic] : TOPICS) {
        options.push_back({ .text = text, .pick = topic, .visible = !asked.contains(topic), .crossedOut = true });
    }
    co_return co_await choice<Topic>(std::move(options), PLAYER);
}

/// The way out of the story reading: he comes back to the room as if she had been talking to the wall.
Scene<> wallJoke() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::tarot::table_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1199f });
    co_await papik(Say { .text = "ну что, закончила со стеной разговаривать?", .at = Point { 0.825f, 0.3f }, .tailAt = Point { 0.6f, 0.475f } });
    // her with the cards on the right (read first), his verdict on his own frame left of it: on her crop it had nobody
    // to come from (SpeakerInFrameTest, w14 debt)
    panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::tarot::table, .focus = { 0.65f, 0.6f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "неет! я разговаривала с внутренним голосом у себя в голове и делала для него расклад.", .at = Point { 0.25f, 0.3f }, .width = 0.475f, .tailAt = Point { 0.5625f, 0.325f } });   // left of her face, over the window (w14 debt)
    panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::tarot::table, .focus = { 0.2f, 0.3f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Куня, это называется шиза", .at = Point { 0.5f, 0.8f }, .tailAt = Point { 0.6f, 0.5875f } });   // under his crossed arms, the tail up to him (w14 debt)
}

/// Before the last of the three readings in the story.
Scene<> lastReadingJoke() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::tarot::table_solo, .focus = { 0.5f, 0.5f } });
    co_await kuni("третий расклад? вообще-то за это деньги берут!");
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::tarot::table_solo, .focus = { 0.8f, 0.4f }, .zoom = 1.8f });
    co_await kuni("ладно, для тебя ещё один. но последний, я тоже устаю~");
}

}   // namespace

Scene<Result> tarotPlay(TarotArgs args) {
    const int MAX_READINGS = args.solo ? 1 : 3;   // the menu reading is one spread
    minigame(true, "Расклад таро");
    music("tarot");

    Result result = Skipped {};
    AVector<Topic> asked;   // the topics of the earlier readings: closed, so that the same question cannot be asked twice
    for (int round = 0; round < MAX_READINGS; ++round) {
        tableBeat();
        if (round == 0) {
            co_await kuni(Say { .text = "садись. вопрос собираем по правилам: открытый, про твою часть и без «да» и «нет».", .at = Point { 0.25f, 0.575f }, .tailAt = Point { 0.425f, 0.7f } });
        } else {
            co_await kuni("тогда новый вопрос. о чём теперь?");
        }
        const Topic topic = co_await askTopic(asked);
        asked.push_back(topic);
        const Question question = co_await askQuestion(topic, args.solo);
        const Spread spread = co_await askSpread();
        const Verdict verdict = co_await reading(question, spread, !args.solo && round == 0);
        result = Done { spread, verdict };

        if (round + 1 == MAX_READINGS) break;   // three is enough, no more questions

        const bool more = co_await choice<bool>({
            { .text = "Круто, давай ещё расклад", .pick = true },
            { .text = "На сегодня хватит раскладов", .pick = false },
        }, PLAYER);
        if (!more) break;
        if (round + 2 == MAX_READINGS) co_await lastReadingJoke();
    }

    const bool done = std::holds_alternative<Done>(result);
    if (!args.solo && done) co_await wallJoke();
    if (args.offerMenu && done) co_await tarotOfferMenu();

    minigame(false);
    if (args.after.empty()) stopMusic();   // the next scene starts its own track (ch4: «fireplace» a few boxes later)
    else music(args.after);
    co_return result;
}

}   // namespace story
