// The end of every real ending: the credits roll (kn::credits), one for all of them, its text is CREDITS.md at the repo
// root (embedded by story/CMakeLists.txt, never copied here); then the stinger if Kuni lives (Stinger.cpp), then the
// ending card.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/99_endings/credits/Images.h"

#include <AUI/Common/AStringVector.h>
#include <story/CreditsMd.h>

using namespace kn;

namespace story {

Scene<> stinger(const Ledger& L, EndingId id);   // Stinger.cpp

AStringView creditsMd() { return generated::CREDITS_MD; }

AVector<CreditsLine> creditsRoll(AStringView md) {
    AVector<CreditsLine> lines;
    for (const auto& raw : md.split('\n')) {
        AStringView line = AStringView(raw).trim(" \t\r");
        const auto kind = line.startsWith("###") ? CreditsKind::HEADING : line.startsWith("##") ? CreditsKind::TITLE : CreditsKind::NAME;
        while (line.startsWith('#') || line.startsWith('-')) line = line.substr(1).trim(" \t");
        if (!line.empty()) lines.push_back({ .text = AString(line), .kind = kind });
    }
    return lines;
}

AVector<AString> creditsLines(AStringView md) {
    AVector<AString> texts;
    for (auto& line : creditsRoll(md)) texts.push_back(std::move(line.text));
    return texts;
}

Scene<> theEnd(const Ledger& L, EndingId id, KuniAfter kuni) {
    tell(L, EndingReached { .id = id, .kuniDeleted = kuni == KuniAfter::DELETED });
    // the roll is not a manga page (the author, 2026-11-21): the art over the whole window, the names scroll up by
    // themselves for exactly one play of their own song (`ending`, 166 bpm, Kuni's theme in the chorus); a click skips it.
    // The stinger after it is silent (Stinger.cpp); without one the song goes on under the ending card
    page();
    co_await credits({ .art = img::credits::credits_bell, .music = "ending", .lines = creditsRoll(creditsMd()) });
    if (kuni == KuniAfter::LIVES) co_await stinger(L, id);
    co_await ending(endingArgs(id));
}

}   // namespace story

/// 🐾 is reached only after the Friday he took her to (events/OneParty.cpp): the roll is shown on that ledger.
KN_SANDBOX(credits) {
    story::Ledger L;
    L.apply(story::finale_act::friday::FridayWithKuni {}, story::finale_act::friday::PartyAttended {});
    co_await story::theEnd(L, story::EndingId::PAW, story::KuniAfter::LIVES);
}
