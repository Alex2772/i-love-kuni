// What a chat on a screen looks like: his own messages on the right, a person's chat in a messenger, a file apart from
// Kuni's REPL. Reader review full-w9 (programmer, «БЛОК 3. ТЕХНИКА»): his «приду» to Barsuk on the left like an
// incoming one (p53), Mei's chat in monospace with a cursor (p60–61), «kuni> ну что, собираешься?» inside persona.md (p83).
// A photo in a chat is a picture (the author, 2026-12-08: «[фото: гриф]» as text is half-assed work).
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "infra/SharedWalk.h"

#include <algorithm>
#include <array>
#include <memory>
#include <set>
#include <string>
#include <string_view>

namespace {

/// "…/story/src/story/05_beforeparty/04_mei/Mei.cpp:76" -> "05_beforeparty/04_mei/Mei.cpp:76"
std::string shortOrigin(std::string s) {
    if (auto cut = s.find("story/src/story/"); cut != std::string::npos) s = s.substr(cut + 16);
    return s;
}

/// A line of a person's chat: «Мэй: …», «Ника:», a capitalised Cyrillic name and a colon. Kuni's chats are hers to be a
/// terminal (`kuni>`, «я:», latin nicknames).
bool personsLine(const std::string& line) {
    const auto colon = line.find(':');
    if (colon == std::string::npos || colon < 4) return false;
    const std::string_view name(line.data(), colon);
    // UTF-8 Cyrillic: А..Я are D0 90..D0 AF, Ё is D0 81; every letter is two bytes led by D0 or D1
    const auto byte = [&](size_t i) { return static_cast<unsigned char>(name[i]); };
    if (byte(0) != 0xD0 || !((byte(1) >= 0x90 && byte(1) <= 0xAF) || byte(1) == 0x81)) return false;
    for (size_t i = 0; i < name.size(); i += 2) {
        if (i + 1 >= name.size() || (byte(i) != 0xD0 && byte(i) != 0xD1)) return false;
    }
    return true;
}

/// Kuni's name in a chat (sender, contact, her terminal's window) other than the canon «Kuni~», in every language.
bool wrongKuniName(const AString& name) {
    static const std::set<std::string> WRONG = { "Куни", "Куня", "Kuni", "kuni", "Kuni ~", "Куни~" };
    return WRONG.contains(name.toStdString());
}

/// Empty if the screen is fine, otherwise what is wrong.
std::string problem(const kn::Screen& s) {
    const auto kuniName = [](const AString& name) {
        return "«" + name.toStdString() + "»: Kuni is «Kuni~» in every chat, in every language";
    };
    if (s.kind != kn::ScreenKind::EDITOR && wrongKuniName(s.title)) return kuniName(s.title);
    if (s.kind == kn::ScreenKind::TERMINAL && !s.lines.empty() && wrongKuniName(s.lines.front())) return kuniName(s.lines.front());
    for (const auto& n : s.notifications) {
        if (wrongKuniName(n.from)) return kuniName(n.from);
        const auto from = n.from.toStdString();
        if (!n.mine && (from == "Я" || from == "я" || from.starts_with("→"))) {
            return "his own message «" + n.text.toStdString() + "» (from «" + from + "») is not `mine`: it sits on the left "
                   "like an incoming one; use kn::mine(…)";
        }
    }
    if (s.kind != kn::ScreenKind::TERMINAL && s.kind != kn::ScreenKind::EDITOR) return {};
    if (s.title == "заметки") return {};   // his notes app: «Ника: спросила, я ли на аве» is a note about her, not her chat
    bool file = s.title == "persona.md", repl = false;
    for (size_t i = 0; i < s.lines.size(); ++i) {
        const auto line = s.lines[i].toStdString();
        if (i == 0 && line == "persona.md") file = true;   // screens::invitation::chat names its window in the first line
        if (line.starts_with("kuni>")) repl = true;
        if (personsLine(line)) {
            return "«" + line + "»: a person's chat drawn as a terminal; use a messenger (screens::invitation::messenger, ScreenKind::CHAT)";
        }
    }
    if (file && repl) return "persona.md with «kuni>» lines in it: a file and her REPL in one window; show them apart";
    return {};
}

/// A message that stands for a picture instead of being one: «[фото: гриф]», «[photo: …]», «[видео]».
bool placeholder(const AString& text) {
    static constexpr std::array<std::string_view, 9> MARKS = { "[фото", "[фотк", "[видео", "[скрин", "[картинк", "[photo", "[video", "[image", "[pic" };
    const auto lower = text.lowercase().toStdString();
    return std::ranges::any_of(MARKS, [&](std::string_view m) { return lower.find(m) != std::string::npos; });
}

/// Empty if no message of the screen is a placeholder, otherwise which one.
std::string photoProblem(const kn::Screen& s) {
    const auto found = [](const AString& text) {
        return "«" + text.toStdString() + "»: a photo written as text; send the picture (kn::minePhoto / kn::photo)";
    };
    for (const auto& n : s.notifications) {
        if (placeholder(n.text)) return found(n.text);
    }
    if (s.kind != kn::ScreenKind::TERMINAL) return {};
    for (const auto& line : s.lines) {
        if (placeholder(line)) return found(line);
    }
    return {};
}

struct Chats {
    std::shared_ptr<std::set<std::string>> found = std::make_shared<std::set<std::string>>();
    std::shared_ptr<std::set<std::string>> photos = std::make_shared<std::set<std::string>>();

    AString operator()(const kn::Director& d) const {
        for (const auto& p : d.page().panels) {
            if (!p.screen) continue;
            if (auto e = problem(*p.screen); !e.empty()) found->insert(shortOrigin(p.screenOrigin.toStdString()) + ": " + e);
            if (auto e = photoProblem(*p.screen); !e.empty()) photos->insert(shortOrigin(p.screenOrigin.toStdString()) + ": " + e);
        }
        return {};
    }
};

Chats& chats() {
    static Chats c;
    return c;
}

}   // namespace

const size_t CHATS = walk::add("Story.ChatsLookLikeChats", [] { return kn::ExploreCheck(chats()); });

TEST(Story, ChatsLookLikeChats) {
    walk::reports(CHATS);
    for (const auto& f : *chats().found) ADD_FAILURE() << f;
}

/// Every chat on every route: no message is a «[фото: …]» placeholder, a photo is drawn as a picture in its bubble
/// (kn::Notification::image). Checked by the same walk as Story.ChatsLookLikeChats.
TEST(Story, ChatPhotosArePictures) {
    walk::reports(CHATS);
    for (const auto& f : *chats().photos) ADD_FAILURE() << f;
}
