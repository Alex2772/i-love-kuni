#pragma once
// Helpers shared by the scenes of folder ch2/ (chapters 2, 3, interlude II).
#include "Scenes.h"
#include "story/events/Common.h"

namespace story {
namespace {

/// `choose` (the engine rings the «X это запомнит.» bell itself).
template <typename V>
kn::Scene<V> pick(Ledger& L, std::vector<kn::Option<V>> options) {
    co_return co_await choose<V>(L, std::move(options));
}

/// The ■■■■ beat of a chapter (docs/MECHANICS.md §6): her line comes before, his reaction is the choice.
/// Returns nothing when she stopped playing (two silences in a row).
inline kn::Scene<AOptional<NameReaction>> nameReaction(Ledger& L) {
    if (!L.name.playing()) co_return std::nullopt;
    auto r = co_await choose<NameReaction>(L, {
        { .text = "«НЕ НАЗЫВАЙ МЕНЯ ТАК»", .pick = NameExplode {} },
        { .text = "«окей, кошатина»", .pick = NamePlay {} },
        { .text = "(промолчать)", .pick = NameSilent {} },
    });
    co_return r;
}


/// A short ■■■■ beat inside a scene (needs a panel on the page): her line, his reaction, her answer. Nothing happens
/// once she stopped playing.
/// Where the lines of nameBeat go when the panel is placed by hand (panel fractions, box centers): her line, his
/// reaction (or her «…заболел?»), her answer.
struct BeatAt {
    AOptional<kn::Point> her, reply, answer;
    /// Where his reaction points (by default its tail goes the auto way)
    AOptional<kn::Point> replyTail;
    /// Her line's box width (panel widths)
    AOptional<float> herWidth;
    /// His reaction's box width (panel widths): a narrow burst beside his face instead of one over it (w31 b p. 66)
    AOptional<float> replyWidth;
    /// Her answer's box width (panel widths): narrow enough to stay left of his reaction (Story.NoBoxRightOfOrAboveAnEarlierOne)
    AOptional<float> answerWidth;
    /// Her answer on his `face` frame, where she is not drawn: its tail past the border, toward her (TaillessLineTest)
    AOptional<kn::Point> answerTail;
    /// His own frame for the reaction and her answer, opened after the choice (her line stays on the panel before):
    /// a shout on her frame reads as hers (Story.ShoutStandsOnItsSpeaker). `shout` replaces its bg when he explodes.
    AOptional<kn::PanelArgs> face;
    kn::Ref<kn::Image> shout;
    /// Her line joined to the cloud before it, without a tail of its own: two of her clouds in a row (w13 c)
    bool herJoin = false;
    /// Her own frame for her answer, opened after his reaction: his frame stays his, her comeback sits by her face
    AOptional<kn::PanelArgs> answerFace;
};

inline kn::Scene<> nameBeat(Ledger& L, AString herLine, BeatAt at = {}) {
    if (!L.name.playing()) co_return;
    co_await kuni(kn::Say { .text = std::move(herLine), .at = at.her, .join = at.herJoin, .width = at.herWidth, .noTail = at.herJoin });
    auto r = co_await nameReaction(L);
    if (!r) co_return;
    if (auto face = std::move(at.face)) {
        if (std::holds_alternative<NameExplode>(*r) && at.shout) face->bg = at.shout;
        kn::panel(std::move(*face));
    }
    const auto herFrame = [&] {
        if (auto f = std::move(at.answerFace)) kn::panel(std::move(*f));
    };
    if (std::holds_alternative<NameExplode>(*r)) {
        co_await papik(kn::Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = kn::BubbleKind::SHOUT, .at = at.reply, .width = at.replyWidth, .tailAt = at.replyTail });
        herFrame();
        co_await kuni(kn::Say { .text = "всё-всё. ■■■■. ■■■■. ■■■■~", .at = at.answer, .width = at.answerWidth, .tailAt = at.answerTail });
    } else if (std::holds_alternative<NamePlay>(*r)) {
        co_await papik(kn::Say { .text = "окей, кошатина", .at = at.reply, .width = at.replyWidth, .tailAt = at.replyTail });
        herFrame();
        co_await kuni(kn::Say { .text = "…эй. я первая сказала.", .at = at.answer, .width = at.answerWidth, .tailAt = at.answerTail });
    } else {
        herFrame();
        co_await kuni(kn::Say { .text = "…заболел?", .at = at.answer, .width = at.answerWidth, .tailAt = at.answerTail });   // her line: her place, not his reply's
    }
}

}   // namespace
}   // namespace story
// Kuni was here 😸
