// out/game_balance.html: what the balance tests (GameBalanceTest.cpp) measured, for the author to read the routes of the
// game without playing them all. Each test writes its section to its own fragment, out/game_balance/<Test>.html, and the
// page is assembled again from all the fragments on disk: the suite runs in several processes (infra/TestMain.cpp), and a
// filtered run has only some of the tests, so no process knows every section. Self-contained: inline CSS and SVG.
#pragma once

#include "Balance.h"

#include <AUI/IO/APath.h>

#include <ctime>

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
/// `among`: only the playthroughs that passed every other condition of the outcome (see Funnel), so the part right of
/// the line is the share this check alone stops; none: all that came to the check.
struct CheckHistogram {
    Threshold threshold;
    AString title;
    double clickerCps = HUMAN_CPS;
    Predicate among = {};
    AString amongLabel;   // what `among` is, under the title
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
    Predicate among = {};   // as CheckHistogram::among
};
Html histogram(const Histogram& args);

/// An outcome that needs several conditions at once, as a funnel: a row per gate in story order, how many playthroughs
/// pass it together with every row above, the share of the row above and of all, a bar; the gate that lets through the
/// smallest part of the row above is marked. The last row is the outcome itself: its count must be `tile`'s (the share at
/// the head of the section; a conditional tile counts the same playthroughs among fewer), or the funnel says so in red.
struct Funnel {
    AString title;
    AVector<Gate> gates;
    Tile tile;
};
Html funnel(const Funnel& args);

/// The playthroughs of a share: the choices that set them apart (taken by most of them, rarely by others) and the whole
/// choice lists of the first `limit` ones.
Html routes(const Share& s, size_t limit = 3);

/// A saved route and what its replay came to.
Html route(AStringView title, const Replay& replay);

/// The playthroughs the story broke on (an exception: a broken invariant, KN_RECALLS), with the choices to each.
Html broken(const Sample& sample);

/// A paragraph of plain text.
Html note(AStringView text);

/// The page from its fragments; GameBalance tests go through section(), this is the machinery, open for its own test.
namespace page {

/// The fragment of the sample at the head of the page, written by every process that wrote a section.
constexpr AStringView SAMPLE = "_sample";

/// Writes `<dir>/<name>.html` atomically: a temp file, then a rename, so another process reads it whole or not at all.
void writeFragment(const APath& dir, AStringView name, AStringView html);

/// The page: the sample, then a section per test in `tests`' order from its fragment, «ещё не запускался» without one,
/// the date of the run on a fragment older than `binaryTime`. Removes the fragments of tests no longer in `tests`.
struct Page {
    APath dir;
    AString suite;
    AVector<AString> tests;
    std::time_t binaryTime = 0;
};
Html assemble(const Page& page);

}   // namespace page

}   // namespace balance::report
