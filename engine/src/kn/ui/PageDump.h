#pragma once

#include <AUI/IO/APath.h>
#include <AUI/Image/AImage.h>
#include <AUI/Json/AJson.h>

#include "kn/ui/GameWindow.h"

namespace kn {

struct DumpedPage {
    Page page;                      // the final state of the page
    AString chapter;
    std::vector<AString> choices;   // options shown with the page
    std::vector<AString> tokens;    // what the page looks like to a reader (one per panel and bubble)
};

struct PageWalk {
    std::vector<DumpedPage> pages;   // distinct pages; with a route in the order the reader saw them
    AJson::Array route;              // every choice of a route walk: options and what was taken
    /// How a route walk ended, if with an ending card: the dump had no page for it, and a 🚫 «БАН» pseudo-ending read as
    /// if the next sandbox were the morning after it (reader review w10 c, both readers).
    AOptional<EndingArgs> ending;
    ExploreReport report;
    size_t states = 0;
};

/// Every dumped page is this big (px), whatever window the compositor gave the dump: one run used to mix 618×927 and
/// 497×746 pages (a window clamped to a smaller monitor), and the readers misread the small text (reader wave 2, w2a,
/// w2d, w2g). 2/3 of the page of a 1000×1560 window: light files, legible small caps (reports/reader-review/warmth.md).
inline constexpr glm::uvec2 DUMP_PAGE_SIZE { 618, 927 };

/// A rendered page (device px of the window) as a dump page: scaled to DUMP_PAGE_SIZE, a page of another aspect (a VN
/// screen is the whole window) fitted in on the desk colour.
[[nodiscard]] AImage toDumpPage(const AImage& page);

/**
 * @brief The walk of `dumpPages` without rendering: the distinct final pages of the story.
 * @details
 * Without `route` every path is explored and the pages come in story-tree order. With `route` the pages come in the
 * order the reader sees them (first visit of the final state): two scenes that start with the same panel (a shared
 * helper like 01_meeting/03_list/PhoneBed.h) must not be grouped together, the reader read them hours apart (reports/reader-review/
 * full-w1-B.md, inv2 «время идёт назад»).
 */
PageWalk walkPages(const Director::Entry& entry, const AOptional<std::vector<size_t>>& route = std::nullopt);

/**
 * @brief `--dump <dir>`: renders every page of the story as the reader sees it at the end of the page, one PNG per
 * page, for scanning the whole game with the eye.
 * @details
 * Walks the story like `exploreCoverage` (every option of every choice is taken once), keeps the final state of every
 * distinct page and renders each through the real window, so what you see is what the game draws.
 *
 * File names sort in reading order and carry the address of the page in the code:
 * `0143_ch2-Dare_k3f9a2.png` = running number in story order, source file of the page's first panel(), short hash of the
 * page content. Next to it `0143_ch2-Dare_k3f9a2.json` lists `panel()` call sites (`file:line`), bubbles and the
 * choices that lead to the page: give the name of the PNG to the author and they find the line at once.
 *
 * With `route` only one path is walked: the given option index at each choice in order (0 after they run out);
 * `route.json` in the folder lists every choice of the walk with its options. Use with a KN_SANDBOX entry.
 *
 * The folder is cleared first. Call from the main thread after the window has been shown.
 */
int dumpPages(GameWindow& window, const Director::Entry& entry, const APath& dir,
              const AOptional<std::vector<size_t>>& route = std::nullopt);

}   // namespace kn
