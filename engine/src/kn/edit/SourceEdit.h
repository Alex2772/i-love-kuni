#pragma once
// `--edit`: what the author dragged is written back into the story sources, so the change is kept. Pure text
// rewriting (no UI), tested by engine/tests/SourceEditTest.cpp.
//
// The story is C++, so a position is a literal in a call: `panel({ .rect = { 0, 0, 1, 0.3f }, ... })`,
// `narrate("...", Point { 0.82f, 0.14f })`, `kuni(Say { .text = "...", .at = Point { 0.5f, 0.4f }, .width = 0.3f })`.
// The call is found by the line the engine recorded (Panel::origin, Bubble::origin: std::source_location of the call).
// A rewrite never adds or removes a line, so the lines of the running game stay valid for the next edit.
//
// Where the panel() line has no literal (a helper takes the rect or the frame as a parameter, a ternary, a constant), the
// drag is still written (apply): the active branch of a ternary (told by the value the game had), the argument of the
// call of the helper (Panel::callers), or, when nothing there is a literal, a Retouch at that call
// (`meiChat(...); retouch({ ... });`, `co_await publish(...).retouch({ ... })`). A drag that can't be written anywhere goes
// to out/edit_pending.txt with its values, never lost.

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/IO/APath.h>

#include <ctime>
#include <map>
#include <set>
#include <vector>

#include "kn/Page.h"
#include "kn/edit/Callers.h"

namespace kn::edit {

struct PanelEdit {
    AString origin;   // "story/src/story/01_meeting/01_rain/Bell.cpp:46"
    Rect rect;
    Quad quad;   // a polygon panel: `.quad = { { 0, 0 }, ... }`, written only when it is not a rectangle
    AOptional<Point> focus;   // the picture was panned (Alt + drag): `.focus = { x, y }`; empty = leave the call as it is
    AOptional<float> zoom;    // the picture was zoomed (Alt + wheel): `.zoom = z`; empty = leave the call as it is
    bool reshaped = true;     // `rect` / `quad` are the author's (moved, resized, bent); false = leave them as they are
    AOptional<Framing> story; // what the code gave (Panel::story): tells the branch of a ternary, checks the line is not stale
    AString retouchOrigin;    // a Retouch already frames it: the drag is written there
    int sceneOrdinal = 0;     // Panel::sceneOrdinal (Retouch::panel of a Scene::retouch)
    std::vector<CallSite> callers;   // innermost first (callersOf)
    bool lastOfCall = true;   // no later panel of the page came from the same call (kn::retouch frames the last one)
};

struct BubbleEdit {
    AString origin;
    Point at;                 // center in panel fractions: a hand-placed box
    AOptional<float> width;   // in panel widths; empty = fitted to the text
    AOptional<BubbleKind> kind;   // the kind the box has now (empty = leave the call as it is)
    AString target;               // cast id the tail points to; empty = the speaker
    bool noTail = false;
    AOptional<Point> tailAt;      // the tail points at this place of the panel (panel fractions)
    AOptional<bool> join;         // merged into the previous box of the panel (`.join = true`); empty = leave the call as it is
    AOptional<Point> storyAt;     // `at` as the code gave it (Bubble::storyAt): a computed `.at` is written by it (a ternary)
};

struct ScreenEdit {
    AString origin;   // the first screen() of the panel
    Rect area;        // fractions of the image
    AOptional<Quad> corners;   // set by its corners (fractions of the image): written instead of `area`
};

/// Everything on a page that `--edit` hardcodes: any change turns the whole page into manual positioning.
struct PageEdit {
    std::vector<PanelEdit> panels;
    std::vector<BubbleEdit> bubbles;
    std::vector<ScreenEdit> screens;
    std::vector<AString> deletions;   // origins of text boxes and sound calls the author commented out (Del)
};

/// The repository root of this build: derived from the path of this file (Debug builds only).
[[nodiscard]] APath repositoryRoot();

/// The panels of a page the author touched since the last write, by index.
struct Touched {
    std::set<size_t> framed;     // the picture was panned or zoomed: `.focus` / `.zoom`
    std::set<size_t> reshaped;   // the panel was moved, resized or bent: `.rect` / `.quad`
};

/// What `--edit` writes back for a page: every hand-placed box and screen, and only the panels the author touched. An
/// untouched panel may be laid out by code (a loop, a computed rect: the cards of a tarot spread), there is nothing to
/// hardcode, and a write of it would only warn.
/// `root`: where the files of the stack frames of Panel::callers are looked up.
[[nodiscard]] PageEdit pageEditOf(const Page& page, const Touched& touched, const APath& root = repositoryRoot());

/// "0.515f", "0", "1": the shortest literal for a coordinate.
[[nodiscard]] AString formatCoordinate(float v);

/// Rewrites `.rect = { ... }` (and `.quad = { ... }`: added, replaced, or removed for a rectangle) of the `panel(...)` call at 1-based `line`. Empty if the call or the literal isn't there
/// (e.g. the rect comes from a variable).
[[nodiscard]] AOptional<AString> rewritePanel(const AString& source, int line, const Rect& rect, const Quad& quad = {});

/// Rewrites `.focus = { x, y }` and `.zoom = z` of the `panel({ ... })` call at 1-based `line` (what moves the picture inside the
/// panel, not the panel): a missing field is inserted where the field order of PanelArgs wants it, a field that goes back to
/// the default is removed. Empty if the call isn't there or a value is not a literal (a variable, a helper).
[[nodiscard]] AOptional<AString> rewritePanelFrame(const AString& source, int line, const AOptional<Point>& focus, const AOptional<float>& zoom);

/// Adds `screenArea({ x, y, w, h });` right after the `screen(...);` statement at `line`, or rewrites the one that is there.
[[nodiscard]] AOptional<AString> rewriteScreenArea(const AString& source, int line, const Rect& area);

/// Adds `screenCorners(Quad { ... });` right after the `screen(...);` statement at `line`, or rewrites the
/// `screenCorners(...)` or `screenArea(...)` that is there.
[[nodiscard]] AOptional<AString> rewriteScreenCorners(const AString& source, int line, const Quad& corners);

/// Rewrites the text box call at 1-based `line`: `Point` (and `width`) form, the kind (`papik.think(` <-> `papik.shout(`,
/// `narrate(` <-> `sfx(`), the tail target and `.join` (those need the `Say { ... }` form). Empty if there is no call there.
[[nodiscard]] AOptional<AString> rewriteBubble(const AString& source, int line, const BubbleEdit& edit);
[[nodiscard]] inline AOptional<AString> rewriteBubble(const AString& source, int line, Point at, AOptional<float> width) {
    return rewriteBubble(source, line, BubbleEdit { .at = at, .width = width });
}

/// Comments out the statement that starts on 1-based `line` (`co_await kuni("...");`, `sound("door");`) with `//` before each
/// of its lines (`/* */` if code follows the `;`): nothing is lost and the lines of the running game stay valid. Empty if the line is not a plain call statement.
[[nodiscard]] AOptional<AString> rewriteDelete(const AString& source, int line);

struct ApplyReport {
    size_t changed = 0;                // calls whose text changed
    std::vector<AString> warnings;     // what could not be written
    std::vector<AString> pending;      // the drags that could not be written, as appended to out/edit_pending.txt
};

/// The lines `--edit` writes to are the ones the running build recorded (std::source_location): a source changed after the
/// build (another session, the IDE) has its calls on other lines, and a write lands on the neighbours (2026-12-01: an
/// agent added a line to 02_world/05_second_week/NikaWatch.cpp under a running editor, and five calls below it got the values of the next
/// call). A file is written only while it is as the build saw it, or as this editor last wrote it.
class SourceGuard {
public:
    /// `builtAt`: when the running binary was linked; a file modified later is newer than its line numbers.
    explicit SourceGuard(time_t builtAt) : mBuiltAt(builtAt) {}

    /// Why `path` with its current `text` must not be written now; empty if it may.
    [[nodiscard]] AOptional<AString> refusal(const APath& path, const AString& text) const;
    void wrote(const APath& path, AString text) { mWritten[path] = std::move(text); }

    /// The frame this editor last wrote for a panel (`key`: its origin and call): the source has it now, not what the
    /// running build computed (Panel::story), so the next drag of it finds its branch by this.
    [[nodiscard]] AOptional<Framing> framed(const AString& key) const;
    void framed(const AString& key, Framing f) { mFramed[key] = f; }

private:
    time_t mBuiltAt;
    std::map<APath, AString> mWritten;   // what this editor last wrote, by file
    std::map<AString, Framing> mFramed;
};

/// Applies the edit to the files under `root` (the repository). Origins are paths relative to it. A file the guard
/// refuses is left as it is, with a warning. Whatever is not written is appended to `root`/out/edit_pending.txt.
ApplyReport apply(const APath& root, const PageEdit& edit, SourceGuard& guard);


}   // namespace kn::edit
