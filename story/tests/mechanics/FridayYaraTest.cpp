// «позвать Яру» on the Friday stays on every route where she called, the Nika move route included (the owner, 2026-12-06:
// hidden once by mistake, restored); «не приду» is the one option the move route does not offer (Barsuk learns it in person,
// TASK_side_cast_expansion.md decision 3).
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "infra/SharedWalk.h"

#include <algorithm>

namespace {

bool offers(const kn::Director& d, AStringView prefix) {
    return std::ranges::any_of(d.options(), [&](const AString& o) { return o.startsWith(prefix); });
}

/// The eve of the Friday with Nika's offer unanswered and Yara's call: the choice has «(позвать Яру)» — and «не приду» too,
/// the party is before the decision (owner, 2026-12-14), not his farewell.
AString moveRouteCheck(const kn::Director& d) {
    if (d.wait() != kn::Wait::CHOICE || !offers(d, "«пошли вместе»")) return {};
    if (!offers(d, "(позвать Яру)")) return "the Friday choice on the move route does not offer «(позвать Яру)»";
    if (!offers(d, "(написать Барсуку")) return "the Friday choice on the move route does not offer «не приду»: the party is not his farewell any more";
    if (offers(d, "(схожу один")) return "the removed Friday option is still offered";
    return {};
}

}   // namespace

const size_t MOVE_YARA = walk::add("FridayYara.OfferedOnTheMoveRoute", [] { return kn::ExploreCheck(&moveRouteCheck); },
                                   [](const AString& entry) { return entry == "c7_friday_thinking" || entry == "c7_friday_thinking_yara"; });

TEST(FridayYara, OfferedOnTheMoveRoute) {
    const auto& reports = walk::reports(MOVE_YARA);
    EXPECT_EQ(reports.size(), 2u) << "the move-route Friday sandboxes are gone";
    for (const auto& [entry, r] : reports) {
        for (const auto& e : r.errors) ADD_FAILURE() << walk::what(entry) << ": " << e;
        EXPECT_GT(r.paths, 0u) << walk::what(entry);
    }
}
