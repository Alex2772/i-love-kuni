#pragma once

#include "Director.h"
#include "Lang.h"

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/IO/APath.h>

#include <cstdint>
#include <map>
#include <set>
#include <vector>

namespace kn {

struct SaveSlot {
    AString entry;   // empty = main story, otherwise a sandbox name
    Position position;
    int64_t time = 0;   // unix seconds
    AString label;      // "Глава 1 · стр. 4"
    AString session;    // the playthrough of the save: session_id of the play statistics (docs/ANALYTICS.md)
    bool operator==(const SaveSlot&) const = default;
};

/// `a` and `b` lie on one path through the story: the choices of one start the choices of the other. A save of
/// another playthrough (the player went back and chose otherwise) is not on the path of this one.
[[nodiscard]] bool onOnePath(const Position& a, const Position& b);

/// The chapter saves (Persist::chapterSaves) of the playthrough at `here`, in the order the story reaches them: the
/// ones behind it and the ones ahead of it after a jump back. Another playthrough's chapters are not among them.
[[nodiscard]] std::vector<std::pair<AString, SaveSlot>> chaptersOnPath(const std::vector<std::pair<AString, SaveSlot>>& saves,
                                                                       const Position& here);

/// A manual slot keeps `here` or a later point of the same path: going back from `here` loses nothing.
[[nodiscard]] bool savedAtOrBeyond(const std::map<unsigned, SaveSlot>& slots, AStringView entry, const Position& here);

/// What a click shows, as a number that survives a rebuild and a story edit elsewhere: the newest text box (its source
/// file, speaker and text) and the panels of the page (an art-only click has no text box of its own). A chapter card is
/// its title. The key of Persist::seen.
uint64_t seenKey(const Page& page);

struct Settings {
    float musicVolume = 1;   // 0..1
    float soundVolume = 1;
    bool censorProfanity = false;   // mat is starred out on screen (kn::censorProfanity)
    bool censorNudity = false;      // the `censor` boxes of the art (docs/art) are painted black
    AOptional<Lang> lang;           // the language of the text on screen; empty: the system's (kn::systemLang)
    /// «Отправлять анонимную статистику»: every ending and every quit sends the session (docs/ANALYTICS.md). On by
    /// default; off, an ending asks to send that one playthrough.
    bool sendStats = true;
    bool operator==(const Settings&) const = default;
};

/// Autosave, save slots, settings and unlocked endings. A tiny line-based text file, human-readable on purpose.
struct Persist {
    static constexpr unsigned SLOTS_PER_PAGE = 6;
    static constexpr unsigned SLOT_PAGES = 5;
    static constexpr unsigned SLOTS = SLOTS_PER_PAGE * SLOT_PAGES;

    AOptional<SaveSlot> autosave;
    std::map<unsigned, SaveSlot> slots;   // 1-based slot number
    /// The first empty slot; none when all the SLOTS are taken.
    [[nodiscard]] AOptional<unsigned> freeSlot() const;
    /// A save at the start of every chapter, made by the game itself, in its own list (never in the manual slots).
    /// Key: the chapter card title; the value is rewritten every time that chapter starts.
    std::vector<std::pair<AString, SaveSlot>> chapterSaves;
    std::set<AString> endings;            // "BAD:Удобная"
    /// Extras opened for this machine by kn::unlock() (GameConfig::menuExtras shows them in the main menu). Not part of a
    /// save: it's a global storage. An empty set (a fresh machine) shows no extras.
    std::set<AString> unlocks;
    /// Achievements got on this machine (kn::achievement, Achievement::id): each card is shown once, in any playthrough.
    std::set<AString> achievements;
    /// Every click this machine has shown (seenKey()), in any playthrough: the skip mode passes only these.
    std::set<uint64_t> seen;
    Settings settings;
    /// The first launch is over: the content warning (GameConfig::contentWarning) and the settings were shown and the
    /// player left the settings. False on a fresh machine.
    bool welcomed = false;
    /// A random UUID of this machine for the play statistics (docs/ANALYTICS.md `install_id`): made on the first launch,
    /// kept by an import of saves. Empty in a save of an older version.
    AString installId;

    /// The skip mode (as in Ren'Py) opens with the first ending reached, whichever it is.
    [[nodiscard]] bool skipUnlocked() const noexcept { return !endings.empty(); }

    static Persist load();
    /// Writes the file. What only grows on this machine (endings, unlocks, achievements, seen) is first joined with the
    /// file on disk: another instance of the game (an older window, an aui-remote run without KN_SAVE_DIR) stores the
    /// set it loaded at its start, and the clicks seen in this one were lost (skip stopped on read pages).
    void store();
    /// store() without the join: the import replaces the saves on purpose.
    void storeReplacing() const;
    /// The machine-wide sets of `other` added to these (the slots, the autosave and the settings stay); its install id
    /// if this one has none.
    void join(const Persist& other);

    /// Screenshot of a slot (PNG), written next to the save file.
    static APath thumbnail(unsigned slot);

    static AString serialize(const Persist& p);
    static Persist parse(const AString& text);

    /// The saves of `text` (an exported file or someone's save.txt) in place of these: the slots, the autosave, the
    /// chapter saves, the endings, the extras opened and the clicks seen. The settings, the first-launch flag and the
    /// install id stay this machine's. Throws if `text` is not a save.
    [[nodiscard]] Persist imported(const AString& text) const;
};

}   // namespace kn
