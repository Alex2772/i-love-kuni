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
//
// A hot reload (AHotCodeReload) links a rebuilt scene into the running game: its lines are the ones of the source again.
// SourceGuard::rebase() takes that in, and a drag the guard refused before (the source was ahead of the code) is written
// again from out/edit_pending.txt by remap(): its items are found on the replayed page by what they are, not by their lines.

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/IO/APath.h>

#include <ctime>
#include <map>
#include <set>
#include <variant>
#include <vector>

#include "kn/Page.h"
#include "kn/edit/Callers.h"

namespace kn::edit {

struct PanelEdit {
    AString origin;   // "story/src/story/01_meeting/01_rain/Bell.cpp:47"
    size_t panel = 0;   // its index on the page (remap)
    AString bg;         // its picture: remap checks it is the same panel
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
    // what the box is, for remap: its panel, its place in the reading order, who says what
    size_t panel = 0;
    size_t seq = 0;
    AString speaker;
    AString text;
};

struct ScreenEdit {
    AString origin;   // the first screen() of the panel
    size_t panel = 0;   // the index of the panel on the page (remap)
    Rect area;        // fractions of the image
    AOptional<Quad> corners;   // set by its corners (fractions of the image): written instead of `area`
};

/// A text box or a sound call the author commented out (Del), and what it was on the page (remap).
struct Deletion {
    struct Box {
        size_t panel = 0;
        size_t seq = 0;
        AString speaker;
        AString text;
    };
    struct Cue {
        AString id;
        size_t seq = 0;
    };
    AString origin;
    std::variant<Box, Cue> what;
};

/// Everything on a page that `--edit` hardcodes: any change turns the whole page into manual positioning.
struct PageEdit {
    std::vector<PanelEdit> panels;
    std::vector<BubbleEdit> bubbles;
    std::vector<ScreenEdit> screens;
    std::vector<Deletion> deletions;
    size_t panelCount = 0;   // panels on the page (remap: a page of another shape is not this page)

    [[nodiscard]] bool empty() const { return panels.empty() && bubbles.empty() && screens.empty() && deletions.empty(); }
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
    PageEdit refused;                  // the items the guard refused (the source is ahead of the code): written again after a reload
    AString pendingBlock;              // the header of the block appended to out/edit_pending.txt (removePending); empty = none
};

/// Where the lines the running code knows (std::source_location) are in a source as it is now.
class LineMap {
public:
    LineMap() = default;   // the same lines
    explicit LineMap(std::vector<int> to) : mTo(std::move(to)) {}

    /// The line `line` of the running code has now; 0 = it was changed or removed (someone edited that call itself).
    [[nodiscard]] int at(int line) const {
        if (mTo.empty()) return line;
        return line >= 1 && size_t(line) <= mTo.size() ? mTo[size_t(line) - 1] : 0;
    }
    [[nodiscard]] bool identity() const noexcept { return mTo.empty(); }

private:
    std::vector<int> mTo;   // mTo[line - 1]: the line now; empty = the same lines
};

/// The lines of `from` in `to` (a line diff: the longest common subsequence): a line that is not in `to` unchanged is 0.
[[nodiscard]] LineMap mapLines(std::string_view from, std::string_view to);

/// The lines `--edit` writes to are the ones the running build recorded (std::source_location): a source changed after the
/// build (another session, the IDE) has its calls on other lines, and a write lands on the neighbours (2026-12-01: an
/// agent added a line to 02_world/05_second_week/NikaWatch.cpp under a running editor, and five calls below it got the values of the next
/// call). So the guard keeps the baseline of each source: its text with the lines the running code knows (as compiled,
/// with what this editor wrote since: a rewrite keeps the lines). A source changed by someone else is written through a
/// line diff against it (2026-12-08: another session added a scene above the bubbles the author was dragging in
/// 05_beforeparty/08_hood/Hood.cpp); only a changed line itself, or a source changed before the guard saw it, waits for
/// the rebuild (F9).
class SourceGuard {
public:
    /// `builtAt`: when the running binary was linked; a file modified later is newer than its line numbers.
    /// `objects`: source -> its object file, for the sources a hot reload links in again (registerObjects).
    explicit SourceGuard(time_t builtAt, std::map<APath, APath> objects = registeredObjects());

    /// Where the lines of the running code are in `path` with its current `text`; the error says why it can't be written.
    [[nodiscard]] std::variant<LineMap, AString> lines(const APath& path, const AString& text) const;
    /// `path` was read with the same lines (LineMap::identity): its text is the baseline from now on, if there was none.
    void seen(const APath& path, const AString& text);
    /// This editor wrote `text` to `path`, read with `lines`: the baseline takes the lines it changed.
    void wrote(const APath& path, const AString& text, const LineMap& lines);

    /// A hot reload linked the rebuilt object files in: a source is as new as its object file now, and the baseline of a
    /// rebuilt one is gone (the code has the lines of the source again).
    void rebase();

    /// What the guard learns off the UI thread (~250 sources): the sources ahead of the running code, and the baselines
    /// of the sources it had none of, read while they are still as compiled.
    struct Probe {
        std::vector<APath> ahead;   // edited after their object file was linked in, not by this editor: F9 links them in
        std::map<APath, _<const AString>> baselines;
        size_t generation = 0;      // a reload since makes its baselines stale: adopt() drops them
    };
    [[nodiscard]] Probe probe() const;
    void adopt(Probe probe);
    [[nodiscard]] std::vector<APath> ahead() const { return probe().ahead; }

    /// How many reloads it has taken in: a refused drag is worth retrying only after one.
    [[nodiscard]] size_t generation() const noexcept { return mGeneration; }

    /// The object files of the story (generated by CMakeLists.txt for the hot reload): `sourceDir` is the directory of
    /// the target, `objects` its `$<TARGET_OBJECTS>` separated by `;`.
    static void registerObjects(AStringView sourceDir, AStringView objects);
    [[nodiscard]] static const std::map<APath, APath>& registeredObjects();

    /// The frame this editor last wrote for a panel (`key`: its origin and call): the source has it now, not what the
    /// running build computed (Panel::story), so the next drag of it finds its branch by this.
    [[nodiscard]] AOptional<Framing> framed(const AString& key) const;
    void framed(const AString& key, Framing f) { mFramed[key] = f; }

private:
    /// When the code of `path` running now was compiled.
    [[nodiscard]] time_t builtAt(const APath& path) const;
    void takeObjectTimes();

    time_t mBuiltAt;
    std::map<APath, APath> mObjects;     // source -> object file
    std::map<APath, time_t> mCompiled;   // source -> when its object file running now was written
    size_t mGeneration = 0;
    std::map<APath, _<const AString>> mBaseline;   // the text with the lines the running code knows, by file (shared: probe() copies the guard)
    std::map<AString, Framing> mFramed;
};

/// How a hot reload build rebuilds the story (CMakeLists.txt): `cmake --build <buildDir> --target <target>`. Its object
/// files are rewritten, and AHotCodeReload links them into the running game. `--edit`: F9.
struct StoryBuild {
    APath cmake;
    APath buildDir;
    AString target;
};
void registerStoryBuild(StoryBuild build);
/// Empty outside a hot reload build.
[[nodiscard]] const AOptional<StoryBuild>& storyBuild();

struct ApplyOptions {
    bool savePending = true;   // append what is not written to out/edit_pending.txt (a retry has its block there already)
};

/// Applies the edit to the files under `root` (the repository). Origins are paths relative to it. A file the guard
/// refuses is left as it is, with a warning. Whatever is not written is appended to `root`/out/edit_pending.txt.
ApplyReport apply(const APath& root, const PageEdit& edit, SourceGuard& guard, ApplyOptions options = {});

/// Removes a block appended by apply() (ApplyReport::pendingBlock) from `root`/out/edit_pending.txt, once it is written;
/// the file goes when nothing is left in it.
void removePending(const APath& root, AStringView block);

/// `edit` (made on a page of an older build) for `fresh`, the same page replayed by the reloaded code: every item gets the
/// origin, the call stack and the code values it has now. Empty if the page is not the same any more (another number of
/// panels, another picture, a text box that is not there).
/// `root`: where the files of the stack frames of Panel::callers are looked up.
[[nodiscard]] AOptional<PageEdit> remap(const PageEdit& edit, const Page& fresh, const APath& root = repositoryRoot());


}   // namespace kn::edit
