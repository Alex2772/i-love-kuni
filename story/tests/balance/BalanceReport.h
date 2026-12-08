// out/game_balance.html: what the balance tests (GameBalanceTest.cpp) measured, for the author to read the routes of the
// game without playing them all. Each test adds a section; the file is written again after every section, so it is whole
// whichever tests ran. Self-contained: inline CSS and SVG.
#pragma once

#include "Balance.h"

namespace balance::report {

/// A piece of a section, already HTML.
using Html = AString;

/// A section of the report under the running test's name: its heading, what it checks and why, and the blocks below.
struct Section {
    AString title;
    AString about;
    AVector<Html> blocks;
};
void section(Section s);

/// A share as a big number with its 95% interval, «count of of», at its pace; also printed to stdout.
struct Tile {
    AString label;
    Share share;
};
/// A row of share tiles.
Html shares(AVector<Tile> tiles);

/// A bar histogram of the bond at a threshold check over the sample: how many playthroughs came to the check with each
/// value, the passed part filled, the threshold as a line between the bars.
struct CheckHistogram {
    Threshold threshold;
    AString title;
    double clickerCps = HUMAN_CPS;
};
Html checkHistogram(const CheckHistogram& args);

/// A bar histogram of any integer over the playthroughs where `value` gives one, `marker` a line «≥ marker» passes.
struct Histogram {
    AString title;
    AString subtitle;
    std::function<AOptional<int>(const Playthrough&)> value;
    AOptional<int> marker;
    AString markerLabel;
    double clickerCps = HUMAN_CPS;
};
Html histogram(const Histogram& args);

/// The playthroughs of a share: the choices that set them apart (taken by most of them, rarely by others) and the whole
/// choice lists of the first `limit` ones.
Html routes(const Share& s, size_t limit = 3);

/// A saved route and what its replay came to.
Html route(AStringView title, const Replay& replay);

/// The playthroughs the story broke on (an exception: a broken invariant, KN_RECALLS), with the choices to each.
Html broken(const Sample& sample);

/// A paragraph of plain text.
Html note(AStringView text);

}   // namespace balance::report
