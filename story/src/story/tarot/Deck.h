#pragma once

/// The deck of the tarot minigame: data only, no story. The 22 major arcana, what each says upright and reversed (in
/// Kuni's voice, one box each), and how she fits it to the question.
#include "story/events/Tarot.h"

#include <kn/Page.h>
#include <kn/Story.h>

#include <array>

namespace story::tarot {

/// The deck is the 22 major arcana only. Every table of a card's texts has this size.
inline constexpr size_t CARDS = 22;

struct Card {
    AStringView name;
    AStringView numeral;
    std::array<AStringView, 2> keywords;   // on the face, at the bottom
    AStringView upright;                    // what Kuni says: <= 120 characters
    AStringView reversed;
    int mood;                               // +1 warm, 0 mixed, -1 cold (upright); a reversed card turns it over
    const kn::Image& face;                  // the face art (img::tarot::card_*): the picture in the common frame
};

const std::array<Card, CARDS>& deck();

/// A card as it fell on the desk: which one and which side up.
struct Drawn {
    size_t index;   // in deck()
    bool reversed;

    const Card& card() const { return deck()[index]; }
    /// What Kuni says about it (Deck.cpp): the upright or the reversed text.
    AStringView text() const { return reversed ? card().reversed : card().upright; }
    /// «Башня», перевёрнутая: how the player and Kuni name it.
    AString title() const;
};

/// The card as a `screen()`: the numeral, the name and the keywords; a reversed card writes them upside down.
kn::Screen faceOf(const Drawn& drawn);

/// The mood of a drawn card, reversed turns it over.
constexpr int moodOf(int mood, bool reversed) { return reversed ? -mood : mood; }
inline int moodOf(const Drawn& drawn) { return moodOf(drawn.card().mood, drawn.reversed); }

/// The sum of the moods: warm if it is positive, cold if negative.
constexpr Verdict verdictOf(int sum) {
    if (sum > 0) return Verdict::WARM;
    if (sum < 0) return Verdict::COLD;
    return Verdict::MIXED;
}

/// «на работе», «в учёбе»: the question's place in a sentence.
constexpr AStringView whereOf(Area area) {
    switch (area) {
        case Area::WORK: return "на работе";
        case Area::STUDY: return "в учёбе";
        case Area::LOVE: return "в отношениях";
        case Area::MONEY: return "с деньгами";
        case Area::HEALTH: return "со здоровьем";
    }
    return {};
}

/// «работы», «учёбы»: the topic in a sentence («по поводу …»).
constexpr AStringView aboutOf(Area area) {
    switch (area) {
        case Area::WORK: return "работы";
        case Area::STUDY: return "учёбы";
        case Area::LOVE: return "отношений";
        case Area::MONEY: return "денег";
        case Area::HEALTH: return "здоровья";
    }
    return {};
}

/// How the reading is fitted to the question: one line by the verdict of the whole spread.
AStringView fitOf(const Question& question, Verdict verdict);

/// What the question wants: a step («какой шаг», «что изменить», «как понять его») or a state («что мешает», «что я
/// чувствую»).
enum class Wants { STATE, STEP };
constexpr Wants wantsOf(Focus focus) {
    if (focus == Focus::OBSTACLE || focus == Focus::MY_FEELINGS) return Wants::STATE;
    return Wants::STEP;
}

/// The third box of a card: what it may mean for the area of the question and for what it wants. A hypothesis in Kuni's
/// voice («возможно…»), written by hand for each of 22 cards × 2 positions × 5 areas × 2 kinds (Interpretations.cpp). A
/// question in his head has no table: the caller says it is about what he asked.
AStringView interpretationOf(const Drawn& drawn, Area area, Wants wants);

/// How many ways a spoken question about `area` can be put: love also has «понять его / её чувства».
constexpr size_t focusesOf(Area area) { return area == Area::LOVE ? size_t(Focus::FOR_HER) + 1 : size_t(Focus::NEXT_STEP) + 1; }

/// The first formulation of `area`: the areas follow each other in their order.
constexpr size_t firstFormulationOf(size_t area) {
    size_t first = 0;
    for (size_t a = 0; a < area; ++a) first += focusesOf(Area(a));
    return first;
}

/// The question as the player put it, without the horizon: work, study, money and health have four each, love has six,
/// the question in his head is the last one. The key of hitOf / missOf.
constexpr size_t formulationOf(const Question& question) {
    return std::visit(kn::Overloaded {
        [](const Spoken& s) {
            const size_t focus = size_t(s.focus) < focusesOf(s.area) ? size_t(s.focus) : size_t(Focus::MY_PART);
            return firstFormulationOf(size_t(s.area)) + focus;
        },
        [](InHisHead) { return firstFormulationOf(AREAS); },
    }, question);
}
inline constexpr size_t FORMULATIONS = formulationOf(InHisHead {}) + 1;

/// The verdict of the last screen: the card the player himself picked as the closest, read against the very question he
/// asked. Written by hand for each of 22 cards × 2 positions × 23 formulations (Hits.cpp), in Kuni's voice, 40..100
/// characters. On the screen it goes after «вердикт: «Карта», где она легла.» and before `fitOf`.
AStringView hitOf(const Drawn& drawn, const Question& question);

/// The verdict when no card hit («Ни одна не подошла»): one line per formulation.
AStringView missOf(const Question& question);

}   // namespace story::tarot
