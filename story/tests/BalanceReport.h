// out/game_balance.html: what the balance tests (GameBalanceTest.cpp) measured, for the author to read the routes of the
// game without playing them all. Each test adds a section; the file is written again after every section, so it is whole
// whichever tests ran. Self-contained: inline CSS and SVG.
#pragma once

#include "Balance.h"

#include <map>
#include <vector>

namespace balance::report {

/// A piece of a section, already HTML.
using Html = AString;

/// A section of the report: a test's heading, what it checks and why, and the blocks below.
void section(AStringView test, AStringView title, AStringView about, std::vector<Html> blocks);

/// Escaped for HTML text.
AString escape(AStringView text);

/// A share as a big number with its 95% interval, «count of of», at its pace.
Html share(AStringView label, const Share& s);

/// A bar histogram of a bond at a threshold check over the sample: how many playthroughs came to the check with each
/// value, the passed part filled, the threshold as a line between the bars.
Html checkHistogram(const Sample& sample, AStringView threshold, AStringView title);

/// A bar histogram of any integer over the playthroughs where `value` gives one, `marker` a line «≥ marker» passes.
struct Histogram {
    AString title;
    AString subtitle;
    std::function<AOptional<int>(const Playthrough&)> value;
    AOptional<int> marker;
    AString markerLabel;
};
Html histogram(const Sample& sample, const Histogram& args);

/// The endings of the samples side by side (each sample a series: «10 кликов/с», «50 кликов/с»).
Html endings(const std::vector<std::reference_wrapper<const Sample>>& samples);

/// The playthroughs of a share: the choices that set them apart (taken by most of them, rarely by others) and the whole
/// choice lists of the first `limit` ones.
Html routes(const Share& s, size_t limit = 3);

/// A saved route and what its replay came to.
Html route(AStringView title, const Route& r, const Replay& replay);

/// Every fight of a sample: how often it is met, beatable, won; the clicks a second it needs.
Html fights(const Sample& sample);

/// The playthroughs the story broke on (an exception: a broken invariant, KN_RECALLS), with the choices to each.
Html broken(const Sample& sample);

/// A paragraph of plain text.
Html note(AStringView text);

}   // namespace balance::report
