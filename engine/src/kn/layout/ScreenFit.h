#pragma once
// Cards of a phone screen (ScreenKind::PHONE) without a renderer: the game draws them from this layout and the story
// tests check that every card lies inside the screen (screenshot 13-33-18: six chat messages ran off the panel).
// Editor and terminal screens scroll to the cursor and wrap long lines: textScreenOverflowError() says when that hides
// the first lines or breaks a word with a hyphen (reader wave o: «вложим? я уже вложила» cut at the top, «после- дняя»).

#include <AUI/Common/AString.h>
#include <AUI/Font/AFontStyle.h>

#include <vector>

#include "kn/Page.h"
#include "kn/layout/BubblePlacer.h"

namespace kn::layout {

/// Screens of rows of text (textScreenMetrics): the monitors, and handwriting on a notebook page.
constexpr bool isTextScreen(ScreenKind k) {
    return k == ScreenKind::EDITOR || k == ScreenKind::TERMINAL || k == ScreenKind::NOTEBOOK;
}

/// Screens of message cards (layoutPhone): the lock screen and the messenger.
constexpr bool isCardScreen(ScreenKind k) { return k == ScreenKind::PHONE || k == ScreenKind::CHAT; }

/// A phone chat that does not fit shrinks its text down to this fraction of the normal size, no further.
inline constexpr float MIN_PHONE_SCALE = 0.6f;

struct PhoneCard {
    Box box;   // screen px, origin at the screen's top-left corner
    AString from;   // empty: no name line (unless there is a `time`)
    AString time;   // Notification::time, right-aligned on the name line
    std::vector<AString> lines;
    bool mine = false;     // his own: on the right, tinted
    bool status = false;   // CHAT: a grey line in the middle, no card
    AString image;         // a photo message: the picture fills `photo`, the lines go under it
    Box photo;             // screen px, inside `box`
};

/// A photo message of a chat is this wide for its height (a phone camera shot, landscape).
inline constexpr float PHOTO_ASPECT = 4.f / 3.f;

struct PhoneLayout {
    AFontStyle time, from, body;
    glm::vec2 timePos {};   // PHONE: the clock; CHAT: the contact's name in the header bar
    AFontStyle date;
    glm::vec2 datePos {};   // PHONE: Screen::date over the clock
    float header = 0;       // CHAT: the height of the header bar
    float scale = 1;   // 1 = normal text, down to MIN_PHONE_SCALE
    float pad = 0, inner = 0, lineHeight = 0, corner = 0;
    AFontStyle buttonFont;
    Box button;                     // Screen::button plate at the bottom; empty size = no button
    std::vector<PhoneCard> cards;   // all of them, in order; the last may end below the screen
};

/// The cards of a PHONE or CHAT screen.
[[nodiscard]] PhoneLayout layoutPhone(const Screen& screen, glm::vec2 size, const _<AFont>& font);

/// A video of a VIDEOS screen: the thumbnail on the left, the title (bold, up to a few lines) and the channel to its right.
struct VideoRow {
    Box thumb;   // screen px, origin at the screen's top-left corner
    AString image;
    std::vector<AString> title;
    glm::vec2 titlePos {};
    AString channel;
    glm::vec2 channelPos {};
};

struct VideosLayout {
    AFontStyle site, title, channel;
    float header = 0;        // the height of the header bar
    glm::vec2 sitePos {};    // the site's name, right of the logo
    Box logo;                // the paw print
    float titleLineHeight = 0;
    float rowH = 0;          // each row, the gaps between them not counted
    float textW = 0;         // px the title and the channel may take
    std::vector<VideoRow> rows;
};

/// The rows of a VIDEOS screen: they share the height under the header; a title too long for its row shrinks the text.
[[nodiscard]] VideosLayout layoutVideos(const Screen& screen, glm::vec2 size, const _<AFont>& font);

/// Empty if all cards of a PHONE or CHAT screen `size` px big fit into it (and every title of a VIDEOS screen into its row),
/// otherwise what is wrong. Other screens are always fine.
[[nodiscard]] AString screenOverflowError(const Screen& screen, glm::vec2 size, const _<AFont>& font);

/// Rows of an EDITOR or TERMINAL screen `size` px big (GameView::drawScreen draws with them, the check below measures
/// with them). The text is as big as `rows` allow, and smaller when its longest word would not fit the line: a word is
/// never cut by the screen edge (reader wave 1 D: the notes screen in ch5 showed «моет / голо / лучш / всех»).
struct TextScreenMetrics {
    AFontStyle font;       // the text
    AFontStyle tab;        // EDITOR: the tab name in the bar
    float rowH = 0;        // px per row
    float bar = 0;         // EDITOR: the height of the tab bar, 0 for a TERMINAL
    glm::vec2 first {};    // the top-left corner of the first row (the line numbers of an EDITOR start here)
    float gutter = 0;      // EDITOR: the line numbers column
    float width = 0;       // px a row of text may take
    float bottom = 0;      // no row starts below this
};

/// `strict`: round the font up (the reference page of the tests is smaller than the game's screen, where the floor of
/// the px gives relatively smaller text, wave o «последни-й»); the game rounds down.
[[nodiscard]] TextScreenMetrics textScreenMetrics(const Screen& screen, glm::vec2 size, const _<AFont>& mono, bool strict = false);

/// The part of an EDITOR, TERMINAL or CHAT screen a panel shows: `screen` (panel px) cut by the panel `0..panelSize`. Its rows
/// are laid out in this part, so the crop of the art never cuts a line at the panel edge (reader wave 2, full-w2-E #9:
/// «…сейчас поставлю чай и» lost its last letters at the right edge of the monitor panel in EdgeEvening). Other kinds,
/// and a screen with no part inside: `screen` as it is.
[[nodiscard]] Box visibleTextScreen(const Screen& s, const Box& screen, glm::vec2 panelSize);

/// Empty if every line of an EDITOR or TERMINAL screen `size` px big is seen whole with the mono font GameView draws it
/// with (the same rows as GameView::drawScreen): whole lines may scroll away, but the top row of a TERMINAL (a chat) never
/// starts in the middle of a wrapped line, and no word is broken by a hyphen or cut by the edge. Other kinds: empty.
[[nodiscard]] AString textScreenOverflowError(const Screen& screen, glm::vec2 size, const _<AFont>& mono);

}   // namespace kn::layout
