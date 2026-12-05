#include "Save.h"
#include "Paths.h"

#include <AUI/Logging/ALogger.h>

#include <algorithm>
#include <array>
#include <charconv>
#include <string_view>

namespace kn {

namespace {
APath file() { return saveDir().file("save.txt"); }

AString oneLine(AString s) {
    for (auto& c : s) {
        if (c == '\n' || c == '\r') c = ' ';
    }
    return s;
}

void writeSlot(AString& out, const AString& name, const SaveSlot& s) {
    out += "slot " + name + "\n";
    out += "entry " + oneLine(s.entry) + "\n";
    if (s.time) out += "time " + AString::number(s.time) + "\n";
    if (!s.label.empty()) out += "label " + oneLine(s.label) + "\n";
    if (!s.session.empty()) out += "session " + oneLine(s.session) + "\n";
    out += "steps " + AString::number(s.position.steps) + "\n";
    for (const auto& c : s.position.choices) {
        out += "choice " + AString::number(c.index) + " " + oneLine(c.text) + "\n";
    }
}

/// FNV-1a: the same number in every build, unlike std::hash.
constexpr uint64_t fnv(uint64_t h, std::string_view bytes) {
    for (unsigned char c : bytes) h = (h ^ c) * 0x100000001b3ull;
    return (h ^ 0xff) * 0x100000001b3ull;   // a separator: "ab"+"c" and "a"+"bc" differ
}
constexpr uint64_t FNV_BASIS = 0xcbf29ce484222325ull;

/// "story/src/story/01_meeting/04_dare/Dare.cpp:15" -> "story/src/story/01_meeting/04_dare/Dare.cpp": a line added above must not unsee the text.
std::string_view sourceFile(const AString& origin) {
    std::string_view o = origin.toStdString();
    return o.substr(0, o.rfind(':'));
}

const Bubble* newestBubble(const Page& page) {
    const Bubble* newest = nullptr;
    for (const auto& p : page.panels) {
        for (const auto& b : p.bubbles) {
            if (!newest || b.seq >= newest->seq) newest = &b;
        }
    }
    return newest;
}

AString number(float v) { return AString::number(int(v * 1000.f + 0.5f)); }   // permille, no locale issues
float fromNumber(AStringView v) { return float(v.toIntOrException()) / 1000.f; }
}   // namespace

bool onOnePath(const Position& a, const Position& b) {
    const auto& [shorter, longer] = std::minmax(a.choices, b.choices, [](const auto& x, const auto& y) { return x.size() < y.size(); });
    return std::equal(shorter.begin(), shorter.end(), longer.begin());
}

std::vector<std::pair<AString, SaveSlot>> chaptersOnPath(const std::vector<std::pair<AString, SaveSlot>>& saves,
                                                         const Position& here) {
    std::vector<std::pair<AString, SaveSlot>> path;
    for (auto it = saves.begin(); it != saves.end(); ++it) {
        // a chapter renumbered since: the save written later stands for it (the next pass through the card leaves one)
        const auto same = [name = chapterName(it->first)](const auto& s) { return chapterName(s.first) == name; };
        if (std::any_of(std::next(it), saves.end(), same)) continue;
        if (onOnePath(it->second.position, here)) path.push_back(*it);
    }
    std::ranges::stable_sort(path, {}, [](const auto& s) { return s.second.position.steps; });
    return path;
}

bool savedAtOrBeyond(const std::map<unsigned, SaveSlot>& slots, AStringView entry, const Position& here) {
    return std::ranges::any_of(slots, [&](const auto& s) {
        const auto& slot = s.second;
        return slot.entry == entry && slot.position.steps >= here.steps && onOnePath(slot.position, here);
    });
}

AOptional<unsigned> Persist::freeSlot() const {
    for (unsigned n = 1; n <= SLOTS; ++n) {
        if (!slots.contains(n)) return n;
    }
    return std::nullopt;
}

uint64_t seenKey(const Page& page) {
    if (page.chapterTitle) return fnv(fnv(FNV_BASIS, "card"), page.chapterTitle->toStdString());
    uint64_t h = FNV_BASIS;
    for (const auto& p : page.panels) h = fnv(h, p.bg.toStdString());
    if (const Bubble* b = newestBubble(page)) {
        h = fnv(h, sourceFile(b->origin));
        h = fnv(h, b->speaker.toStdString());
        h = fnv(h, b->text.toStdString());
    }
    return h;
}

AString Persist::serialize(const Persist& p) {
    AString out;
    out += "music_volume " + number(p.settings.musicVolume) + "\n";
    out += "sound_volume " + number(p.settings.soundVolume) + "\n";
    if (p.settings.censorProfanity) out += "censor_profanity\n";
    if (p.settings.censorNudity) out += "censor_nudity\n";
    if (p.settings.lang) out += "lang " + AString(toString(*p.settings.lang)) + "\n";
    if (!p.settings.sendStats) out += "send_stats 0\n";   // no line: on (the default, and every older save)
    if (p.welcomed) out += "welcomed\n";
    if (!p.installId.empty()) out += "install_id " + oneLine(p.installId) + "\n";
    for (const auto& e : p.endings) out += "ending " + oneLine(e) + "\n";
    for (const auto& u : p.unlocks) out += "unlock " + oneLine(u) + "\n";
    for (const auto& a : p.achievements) out += "achievement " + oneLine(a) + "\n";
    for (const auto key : p.seen) {
        std::array<char, 16> hex {};
        const auto end = std::to_chars(hex.data(), hex.data() + hex.size(), key, 16).ptr;
        out += "seen " + AString(std::string_view(hex.data(), end)) + "\n";
    }
    if (p.autosave) writeSlot(out, "auto", *p.autosave);
    for (const auto& [n, s] : p.slots) writeSlot(out, AString::number(n), s);
    for (const auto& [title, s] : p.chapterSaves) writeSlot(out, "chapter " + oneLine(title), s);
    return out;
}

Persist Persist::parse(const AString& text) {
    Persist p;
    SaveSlot* slot = nullptr;   // the slot the following lines belong to
    auto autosave = [&]() -> SaveSlot& {
        if (!p.autosave) p.autosave = SaveSlot {};
        return *p.autosave;
    };
    for (const auto& line : text.split('\n')) {
        if (line.empty() || line.startsWith('#')) continue;   // a comment: the header of an exported file
        AStringView l = line;
        auto sp = l.find(' ');
        auto key = l.substr(0, sp);
        auto value = sp == AStringView::NPOS ? AStringView {} : l.substr(sp + 1);
        // lines before any "slot" header belong to the autosave (the format of older versions)
        auto current = [&]() -> SaveSlot& { return slot ? *slot : autosave(); };
        if (key == "slot") {
            if (value == "auto") {
                slot = &autosave();
            } else if (value.startsWith("chapter ")) {
                p.chapterSaves.push_back({ AString(value.substr(8)), SaveSlot {} });
                slot = &p.chapterSaves.back().second;
            } else {
                slot = &p.slots[value.toUIntOrException()];
            }
        } else if (key == "entry") {
            current().entry = value;
        } else if (key == "time") {
            current().time = value.toLongOrException();
        } else if (key == "label") {
            current().label = value;
        } else if (key == "session") {
            current().session = value;
        } else if (key == "steps") {
            current().position.steps = value.toULongOrException();
        } else if (key == "choice") {
            auto sp2 = value.find(' ');
            current().position.choices.push_back({
                .index = value.substr(0, sp2).toUIntOrException(),
                .text = sp2 == AStringView::NPOS ? AString {} : AString(value.substr(sp2 + 1)),
            });
        } else if (key == "ending") {
            p.endings.insert(AString(value));
        } else if (key == "seen") {
            const std::string hex = AString(value).toStdString();
            uint64_t key = 0;
            if (std::from_chars(hex.data(), hex.data() + hex.size(), key, 16).ec == std::errc {}) p.seen.insert(key);
        } else if (key == "unlock") {
            p.unlocks.insert(AString(value));
        } else if (key == "achievement") {
            p.achievements.insert(AString(value));
        } else if (key == "music_volume") {
            p.settings.musicVolume = fromNumber(value);
        } else if (key == "sound_volume") {
            p.settings.soundVolume = fromNumber(value);
        } else if (key == "censor_profanity") {
            p.settings.censorProfanity = true;
        } else if (key == "censor_nudity") {
            p.settings.censorNudity = true;
        } else if (key == "lang") {
            p.settings.lang = langFromString(value);
        } else if (key == "welcomed") {
            p.welcomed = true;
        } else if (key == "send_stats") {
            p.settings.sendStats = value != "0";
        } else if (key == "install_id") {
            p.installId = value;
        }
    }
    return p;
}

Persist Persist::imported(const AString& text) const {
    Persist p = parse(text);
    if (!p.autosave && p.slots.empty() && p.chapterSaves.empty() && p.endings.empty() && p.seen.empty()) {
        throw AException("not a save of the game");
    }
    p.settings = settings;
    p.welcomed = welcomed;
    p.installId = installId;
    return p;
}

APath Persist::thumbnail(unsigned slot) { return saveDir().file("slot-" + AString::number(slot) + ".png"); }

Persist Persist::load() {
    if (!file().isRegularFileExists()) return {};
    try {
        return parse(readTextFile(file()));
    } catch (const std::exception& e) {
        ALogger::err("Save") << "corrupted save: " << e.what();
    }
    return {};
}

void Persist::join(const Persist& other) {
    endings.insert(other.endings.begin(), other.endings.end());
    unlocks.insert(other.unlocks.begin(), other.unlocks.end());
    achievements.insert(other.achievements.begin(), other.achievements.end());
    seen.insert(other.seen.begin(), other.seen.end());
    if (installId.empty()) installId = other.installId;
}

void Persist::store() {
    join(load());
    storeReplacing();
}

void Persist::storeReplacing() const {
    try {
        writeTextFile(file(), serialize(*this));
        persistSaves();
    } catch (const AException& e) {
        ALogger::err("Save") << "can't save: " << e;
    }
}

}   // namespace kn
