#include "kn/ui/GameWindow.h"
#include "kn/ui/Widgets.h"
#include "kn/Lang.h"

#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/AScrollArea.h>
#include <AUI/View/AText.h>

using namespace declarative;
using namespace ass;

namespace kn {

namespace {
AString lineText(const Bubble& b) {
    switch (b.kind) {
        case BubbleKind::NARRATION: return tr(b.text);
        case BubbleKind::SFX: return "«" + tr(b.text) + "»";
        default: break;
    }
    return b.speakerName.empty() ? tr(b.text) : tr(b.speakerName) + ": " + tr(b.text);
}
}   // namespace

void GameWindow::rollbackToPage(size_t index, const Position& at) {
    confirmRollback(at, [this, index] { throughBlack([this, index] { jumpToPage(index); }); }, [this] { showHistory(); });
}

namespace {
/// A card of the history log: one page, or the pages [lo, hi] of one minigame folded together.
struct HistoryCard {
    size_t lo = 0;
    size_t hi = 0;
};

/// The cards of `pages`, newest first: the page the player is on is near the top, the story so far reads downwards.
std::vector<HistoryCard> historyCards(const std::vector<PageRecord>& pages) {
    std::vector<HistoryCard> cards;
    for (size_t i = pages.size(); i-- > 0;) {
        size_t lo = i;
        // a minigame is played by the player, not by Papik or Kuni: its pages fold into one card instead of being retold
        // line by line. One card per minigame: a fight that the next one follows at once (the boss after the boss,
        // kn::ClickerSequel) is a card of its own, to be replayed from its card without the one before it
        while (pages[i].minigame && lo > 0 && pages[lo - 1].minigame && pages[lo - 1].minigameTitle == pages[i].minigameTitle &&
               pages[lo - 1].minigameBy == pages[i].minigameBy) {
            --lo;
        }
        cards.push_back({ .lo = lo, .hi = i });
        i = lo;   // the loop goes on below the first page of the card
    }
    return cards;
}

}   // namespace

void GameWindow::showHistory() {
    mState = "history";
    // kept by the cards: a card looks its position up on the click, it keeps no copy of its own
    const auto pages = _new<const std::vector<PageRecord>>(history());
    const auto cards = historyCards(*pages);
    const size_t current = currentPage();
    // Kuni's pages (and a minigame the player plays for her): the night-blue textured card with a paw in the corner
    // (SPLIT_2X2)
    const auto kuniCard = [this](const AString& head, const std::vector<AString>& lines) {
        _<AViewContainer> card = Vertical {
            Label { head } AUI_OVERRIDE_STYLE { mFont, FontSize { 10_pt }, TextColor { ui::KUNI_TEXT }, Margin { 0, 0, 8_dp, 0 } },
        };
        for (const auto& line : lines) {
            card->addView(AText::fromString(line) AUI_OVERRIDE_STYLE { mFont, FontSize { 12_pt }, TextColor { ui::KUNI_TEXT }, Expanding { 1, 0 } });
        }
        return card AUI_OVERRIDE_STYLE {
            ui::kuniTexture(":img/ui/kuni_card.png"),
            Padding { 6_dp, 10_dp },
            Margin { 4_dp, 0 },
            Expanding { 1, 0 },
            ACursor::POINTER,
            // the card is as wide as the scroll area, a glow around it would be cut off: it glows inwards
            on_state::Hovered { BorderRadius { ui::KUNI_RADIUS }, BoxShadowInner { 0, 0, 24_dp, 2_dp, ui::KUNI_GLOW } },
            on_state::Activated { BorderRadius { ui::KUNI_RADIUS }, BoxShadowInner { 0, 2_dp, 20_dp, 4_dp, ui::KUNI_PRESSED_SHADE } },
        };
    };

    const auto makeCard = [this, pages, current, kuniCard](const HistoryCard& at) -> _<AView> {
        const auto& all = *pages;
        const size_t lo = at.lo;
        const size_t i = at.hi;
        const auto& page = all[i];
        // the position is looked up on the click: a card does not keep a copy of it
        const auto rollback = [this, pages, lo] { rollbackToPage(lo, (*pages)[lo].start); };
        if (page.minigame) {
            const bool here = lo <= current && current <= i;
            const bool ahead = lo > current;
            AString head = i == lo ? tr("Стр.") + " " + AString::number(i + 1) : tr("Стр.") + " " + AString::number(lo + 1) + "–" + AString::number(i + 1);
            if (!all[lo].chapter.empty()) head += " · " + tr(all[lo].chapter);
            if (here) head += " — " + tr("вы здесь");
            else if (ahead) head += " — " + tr("впереди");
            const AString name = all[lo].minigameTitle.empty() ? tr("Миниигра") : tr(all[lo].minigameTitle);
            if (all[lo].minigameBy == kn::MinigameBy::KUNI) {
                // the player plays for her (the tic-tac-toe): one card of her interludes, signed with her name
                auto card = kuniCard(head, { name + " (" + tr("Куни") + ")" });
                connect(card->clicked, this, rollback);
                return card;
            }
            if (all[lo].minigameBy == kn::MinigameBy::PAPIK) {
                // he fights it himself (the clicker): a paper card of his chapters, signed with his name
                _<AViewContainer> card = Vertical {
                    Label { head } AUI_OVERRIDE_STYLE { mFont, FontSize { 10_pt }, TextColor { AColor(0.45f, 0.45f, 0.45f) }, Margin { 0, 0, 2_dp, 0 } },
                    AText::fromString(name + " (" + tr("Папик") + ")") AUI_OVERRIDE_STYLE { mFont, FontSize { 12_pt }, TextColor { ui::INK }, Expanding { 1, 0 } },
                };
                card AUI_OVERRIDE_STYLE {
                    BackgroundSolid { ahead ? AColor(0.8f, 0.8f, 0.8f) : AColor::WHITE },
                    Border { here ? 3_dp : 1_dp, ui::INK },
                    Padding { 6_dp, 10_dp },
                    Margin { 4_dp, 0 },
                    Expanding { 1, 0 },
                    ACursor::POINTER,
                    on_state::Hovered { BackgroundSolid { ahead ? AColor(0.7f, 0.7f, 0.71f) : ui::PAPER_HOVER } },
                    on_state::Activated { BackgroundSolid { ahead ? AColor(0.6f, 0.6f, 0.62f) : ui::PAPER_PRESSED } },
                };
                connect(card->clicked, this, rollback);
                return card;
            }
            auto card = ui::win95Card(head, name + " (" + tr("Игрок") + ")", here);
            connect(card->clicked, this, rollback);
            return card AUI_OVERRIDE_STYLE { Padding { 8_dp, 12_dp }, Margin { 4_dp, 0 }, Expanding { 1, 0 } };
        }
        const bool future = i > current;
        // a chapter is signed with whose it is: «Глава 3 (Папик)», «🌙 III. жаль (Куни)»
        const AString who = page.pov == kn::Pov::KUNI ? " (" + tr("Куни") + ")" : " (" + tr("Папик") + ")";
        AString head = page.chapterCard ? tr(page.chapter) + who : tr("Стр.") + " " + AString::number(i + 1);
        if (!page.chapterCard && !page.chapter.empty()) head += " · " + tr(page.chapter);
        if (i == current) head += " — " + tr("вы здесь");
        else if (future) head += " — " + tr("впереди");

        if (page.pov == kn::Pov::KUNI) {
            std::vector<AString> lines;
            for (const auto& line : page.lines) lines.push_back(shown(lineText(line)));
            auto card = kuniCard(head, lines);
            connect(card->clicked, this, rollback);
            return card;
        }
        _<AViewContainer> card = Vertical {
            Label { head } AUI_OVERRIDE_STYLE { mFont, FontSize { 10_pt },
                                                TextColor { AColor(0.45f, 0.45f, 0.45f) },
                                                Margin { 0, 0, 2_dp, 0 } },
        };
        for (const auto& line : page.lines) {
            card->addView(AText::fromString(shown(lineText(line))) AUI_OVERRIDE_STYLE {
                mFont, FontSize { 12_pt }, TextColor { ui::INK }, Expanding { 1, 0 } });
        }
        card AUI_OVERRIDE_STYLE {
            BackgroundSolid { future ? AColor(0.8f, 0.8f, 0.8f) : AColor::WHITE },
            Border { i == current ? 3_dp : 1_dp, ui::INK },
            Padding { 6_dp, 10_dp },
            Margin { 4_dp, 0 },
            Expanding { 1, 0 },
            ACursor::POINTER,
            // the gray pages ahead go a step darker than the paper ones
            on_state::Hovered { BackgroundSolid { future ? AColor(0.7f, 0.7f, 0.71f) : ui::PAPER_HOVER } },
            on_state::Activated { BackgroundSolid { future ? AColor(0.6f, 0.6f, 0.62f) : ui::PAPER_PRESSED } },
        };
        connect(card->clicked, this, rollback);
        return card;
    };

    // newest first: the page the player is on is near the top, the story so far reads downwards. Every card is made
    // here, at once. A lazy list (AUI_DECLARATIVE_FOR) made them as they scrolled into view, and the scroll waited for
    // it: 40 wheel steps moved it 13 cards instead of 74, and after a jump back it crawled a screen a frame to the page
    _<AViewContainer> list = Vertical {};
    _<AView> currentCard;
    for (const auto& at : cards) {
        _<AView> card = makeCard(at);
        if (at.lo <= current && current <= at.hi) currentCard = card;
        list->addView(std::move(card));
    }

    auto scroll = AScrollArea::Builder().withContents(list).withExpanding().build();
    setOverlay(ui::screen(mFont, tr("История"),
                          Vertical {
                              Label { tr("Нажмите на страницу, чтобы вернуться к ней") } AUI_OVERRIDE_STYLE {
                                  mFont, FontSize { 10_pt }, TextColor { ui::DIM_TEXT }, ATextAlign::CENTER,
                                  Margin { 0, 0, 6_dp, 0 } },
                              scroll,
                          },
                          [this] { back(); }, { .fullscreen = true }));
    if (currentCard) {
        // after the layout is done
        getThread()->enqueue([scroll, currentCard] { scroll->scrollTo(currentCard, false); });
    }
}

}   // namespace kn
