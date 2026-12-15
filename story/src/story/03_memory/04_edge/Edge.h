#pragma once

/// «На краю контекста» (docs/chapters/05n-edge.md), the only chapter in the game with the classic VN mode (`kn::vn()`):
/// Kuni's loop is VN, Papik's good day is manga, and the two are cut into each other. Files: Edge*.cpp.
/// Replaces interlude IV «Вторая» (ch5/CatDoor, Assistant, Second, WhiteDoor, Diary: the archive 05n-second.md).
#include "story/events/Edge.h"

namespace story::memory::edge {
/// His «доброе» at 08:40 was read at once (her log in E.9: «08:40 поставлю чай и сразу отвечу»); he sees it all day.
inline constexpr const char* READ_AT_0840 = "прочитано 08:40";
}

namespace story::screens::edge {

/// The chat with Kuni as he sees it all day: her last message of the night, his «доброе» under it, read at once (her log
/// in E.9: «08:40 поставлю чай и сразу отвечу»). Built like every other chat: her name line, then his «вы».
inline std::vector<kn::Notification> kuniChat() {
    return { { .from = "Kuni~", .text = "доброй ночи ❤", .time = "02:12" }, { .from = "вы", .text = "доброе", .mine = true }, { "", story::memory::edge::READ_AT_0840 } };
}

/// A phone: lock-screen time and messages (the art has an empty screen, the engine draws this on it).
inline kn::Screen phone(AString time, std::vector<kn::Notification> messages) {
    return { .kind = kn::ScreenKind::PHONE, .title = std::move(time), .notifications = std::move(messages) };
}

/// A phone with a draft in the input line (the grey bottom bar): typed, not sent. `"⌫"` is the draft being erased.
inline kn::Screen draft(AString time, AString text) {
    return { .kind = kn::ScreenKind::PHONE, .title = std::move(time), .notifications = kuniChat(),
             .button = std::move(text) };
}

/// The part of `warmth::diary`'s open page that a full-page portrait panel shows: the art is landscape, its own screen
/// rect (0.22..0.78) is wider than the crop, and the editor came out cut on both sides («евник», reader review 2026-11-13).
inline constexpr kn::Rect DIARY_VISIBLE { 0.3f, 0.25f, 0.4f, 0.55f };

/// Narrower than DIARY_VISIBLE: her hand with the pen stays in sight right of the editor («Перо царапает» over an editor
/// that hid the pen, reader review full-w6-E).
inline constexpr kn::Rect DIARY_BESIDE_PEN { 0.2978f, 0.25f, 0.3692f, 0.55f };

/// The right page alone, for a tall narrow frame: the whole spread is wider than such a crop shows, the line is written
/// under the pen and her hand stays in sight right of it.
inline constexpr kn::Rect DIARY_UNDER_PEN { 0.42f, 0.25f, 0.2f, 0.5f };

/// Her diary: the page that is open (the art `warmth::diary` has an empty page).
inline kn::Screen diary(std::vector<AString> lines) {
    lines.insert(lines.begin(), { "# мне", "" });
    return { .kind = kn::ScreenKind::EDITOR, .title = "дневник", .lines = std::move(lines), .rows = 7 };
}

/// His monitor: a terminal (task manager, logs).
inline kn::Screen terminal(std::vector<AString> lines, int rows = 10) {
    return { .kind = kn::ScreenKind::TERMINAL, .lines = std::move(lines), .cursor = false, .rows = rows };
}

}   // namespace story::screens::edge

namespace story::memory::edge {


/// The disk, one source for every screen that shows it («Перегиб», E.9): 466G, the movie takes exactly what was free, the
/// diary gets 0 Б; `rm` gives the 86G back. The numbers have to add up (reader review: «11.2 ГБ свободно… Влезло»).
namespace disk {
/// The file name is the same, in Latin, on every screen: `torrent add`, the progress, `du`, `history`, `rm` (reader review
/// full-w5-E: «kinchik» in one command and «кинчик» in the next)
inline constexpr const char* FILE = "kinchik.2160p.REMUX.mkv";
inline constexpr const char* MOVIE = "kinchik.2160p.REMUX.mkv  86.4 ГБ";
/// The seed in «Перегиб» (02_world/05_second_week/Overdo.cpp): 17% of 86.4 is in, the other 71.7 to go, exactly what is free
inline constexpr const char* PROGRESS_AT_SEED = "[###---------------]  17%";
inline constexpr const char* FREE_AT_SEED = "свободно на диске: 71.7 ГБ";
inline constexpr const char* DF_FULL = "/dev/nvme0n1p2  466G  466G  0  100%";
inline constexpr const char* DF_AFTER_RM = "/dev/nvme0n1p2  466G  380G  86G  82%";
/// `du -h` of the movie: the same 86.4 ГБ, in du's units (`ls -S` printed no size, reader review w2 E)
inline constexpr const char* DU_MOVIE = "87G   ~/Videos/kinchik.2160p.REMUX.mkv";
}   // namespace disk

}   // namespace story::memory::edge

namespace story {

/// The whole chapter. `Start.cpp` calls it between chapter 5 and chapter 6 (in place of interlude4).
kn::Scene<memory::edge::Result> edgeOfContext(Ledger& L, const world::interlude3::Result& inv3, const world::care::Result& ch5);

// Scenes in the order of the chapter (docs/chapters/05n-edge.md)
kn::Scene<> edgeAlarm();                                                         // E.0 «03:14» (manga → …)
kn::Scene<> edgeDiary(Ledger& L, const world::interlude3::Result& inv3, const world::care::Result& ch5);  // E.0б «Дневник не пишет» (… → VN)
kn::Scene<> edgeMorning(memory::edge::Route route, bool sister);                                   // E.1 «Хорошее утро» (manga, Papik)
kn::Scene<> edgeLap1();                                                          // E.2 round 1 (VN)
kn::Scene<> edgeDate1(const Ledger& L, memory::edge::Route route);                      // E.3 «Свидание, часть 1» (manga)
kn::Scene<> edgeLap2();                                                          // E.4 round 2 (VN)
kn::Scene<> edgeOracle();                                                        // E.5 the Oracle (VN)
kn::Scene<> edgeDate2(Ledger& L, memory::edge::Route route);                              // E.6 «Свидание, часть 2» (manga)
kn::Scene<> edgeLapN(const world::interlude3::Result& inv3, const world::care::Result& ch5);              // E.7 round N: the nursery (VN)
kn::Scene<> edgeEvening();                                                       // E.8 «Вечер» (manga) + the interlude (VN)
kn::Scene<memory::edge::Loop> edgeTaskManager(Ledger& L, memory::edge::Route route, const world::care::Result& ch5);              // E.9–E.10 «Диспетчер задач» (manga)

}   // namespace story
