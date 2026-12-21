// out/game_balance.html: what the balance tests (GameBalanceTest.cpp) measured, for the author to read the routes of the
// game without playing them all. Each test writes its section to its own fragment, out/game_balance/<Test>.html, and the
// page is assembled again from all the fragments on disk: the suite runs in several processes (infra/TestMain.cpp), and a
// filtered run has only some of the tests, so no process knows every section. Self-contained: inline CSS and SVG.
#pragma once

#include "Balance.h"

#include <AUI/IO/APath.h>

#include <ctime>
#include <variant>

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

// THE RULE OF A TILE AND ITS CHART. A chart drawn next to a tile shows the tile's own playthroughs and the tile's own
// outcome, nothing else: the population is the tile's denominator (`Share::measured.among`, all whole playthroughs
// without it), blue is the tile's outcome (`Share::measured.outcome`) and grey is the rest of the same population, so the
// blue area IS the tile's share. A threshold line is only a reference, never the colour: «right of the line» is one gate
// of several, and a chart coloured by it next to a 3 % tile read as 50/50 (the owner). When the blue is too thin to see,
// a second view zooms to the blue playthroughs alone, under its own title; one population is never drawn with another's
// numbers. histogram() and checkHistogram() take the Tile, so they cannot draw another population, and say in red if
// their blue is not the tile's count; funnel() does the same for its last row.

/// What a tile with zero hits means. Said in words, never a bare «0 %» with an interval from zero: that reads as «impossible».
struct ZeroUnexplained {};   // nobody said: the tile says so
struct ZeroByDesign {};      // «0 — так задумано»: a test demands it
struct ZeroNotAssembled {    // possible, the sample never assembles it: where the proof is (the tile next to it, a route)
    AString proof;
};
using Zero = std::variant<ZeroUnexplained, ZeroByDesign, ZeroNotAssembled>;

/// A share as a big number with its 95% interval, «count of of», at its pace; also printed to stdout.
struct Tile {
    AString label;
    Share share;
    Zero zero = {};
    AString who = "случайных";   // the players of the sample, «ни разу из 20000 случайных»
};
/// A row of share tiles.
Html shares(AVector<Tile> tiles);

/// A yes/no fact proved by a test (a route replays), as a tile.
struct Fact {
    AString label;
    bool yes = false;
    AString detail;
};
Html facts(AVector<Fact> facts);

/// What blue and grey mean in a chart of a tile: «ночь была» / «ночи не было».
struct Legend {
    AString yes;
    AString no;
};

/// A bar histogram of any integer over the playthroughs of `tile` (see THE RULE above): a bar per value, blue the ones
/// with the tile's outcome, grey the others; the population without a value (never came to it) is its own bar «—»,
/// `missing` says who they are. `marker`: a dashed line «≥ marker», a reference only.
struct Histogram {
    AString title;
    AString subtitle;
    Tile tile;
    Legend legend;
    std::function<AOptional<int>(const Playthrough&)> value;
    AString missing;
    AOptional<int> marker;
    AString markerLabel;
};
Html histogram(const Histogram& args);

/// The same for the bond at a threshold check (the first one of the playthrough), the line at «≥ threshold».
struct CheckHistogram {
    Threshold threshold;
    AString title;
    Tile tile;
    Legend legend;
    AString missing;
};
Html checkHistogram(const CheckHistogram& args);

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

/// A numbered list of buttons in story order: the ones a road can't do without.
Html buttons(AStringView title, AStringView about, std::span<const AString> texts);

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
