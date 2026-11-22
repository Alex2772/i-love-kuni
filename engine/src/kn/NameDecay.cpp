#include "NameDecay.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <string>

namespace kn {

namespace {

/// Windows-1251 characters of the bytes 0x80..0xBF: the second byte of every Cyrillic letter in UTF-8 lands here.
constexpr std::array<const char*, 64> CP1251_HIGH = {
    "Ђ",
    "Ѓ",
    "‚",
    "ѓ",
    "„",
    "…",
    "†",
    "‡",
    "€",
    "‰",
    "Љ",
    "‹",
    "Њ",
    "Ќ",
    "Ћ",
    "Џ",
    "ђ",
    "‘",
    "’",
    "“",
    "”",
    "•",
    "–",
    "—",
    "?",
    "™",
    "љ",
    "›",
    "њ",
    "ќ",
    "ћ",
    "џ",
    " ",
    "Ў",
    "ў",
    "Ј",
    "¤",
    "Ґ",
    "¦",
    "§",
    "Ё",
    "©",
    "Є",
    "«",
    "¬",
    "­",
    "®",
    "Ї",
    "°",
    "±",
    "І",
    "і",
    "ґ",
    "µ",
    "¶",
    "·",
    "ё",
    "№",
    "є",
    "»",
    "ј",
    "Ѕ",
    "ѕ",
    "ї"
};

/// 64-bit on every platform: in wasm32 size_t is 32 bits, the constants were cut and `h >> 32` shifted by 0, so `h ^= h`
/// zeroed the hash and the web plate always read «№уни» and never moved.
constexpr uint64_t mix(uint64_t a, uint64_t b) {
    uint64_t h = a * 0x9E3779B97F4A7C15ull + b * 0xC2B2AE3D27D4EB4Full + 0x165667B19E3779F9ull;
    h ^= h >> 29;
    h *= 0xBF58476D1CE4E5B9ull;
    h ^= h >> 32;
    return h;
}

/// UTF-8 bytes of the text read as Windows-1251. Only the Cyrillic block is mapped: the other letters stay as they are.
std::u32string mojibake(const std::u32string& s) {
    std::u32string out;
    for (char32_t ch : s) {
        if (ch >= 0x400 && ch <= 0x4FF) {
            const unsigned lead = 0xC0u | unsigned(ch >> 6), tail = 0x80u | unsigned(ch & 0x3F);
            out += lead == 0xD0 ? U'Р' : U'С';   // 0xD0 and 0xD1 in cp1251
            out += AString(CP1251_HIGH[tail - 0x80]).toUtf32();
        } else {
            out += ch;
        }
    }
    return out;
}

/// A Latin name has no encoding to be misread in (ASCII is the same everywhere): its bytes in hex, as a debugger shows a
/// string it can't print («Kuni» -> «4B 75 6E 69»).
std::u32string hexBytes(const AString& name) {
    static constexpr std::string_view DIGITS = "0123456789ABCDEF";
    std::u32string out;
    for (unsigned char c : name.toStdString()) {
        if (!out.empty()) out += U' ';
        out += char32_t(DIGITS[c >> 4]);
        out += char32_t(DIGITS[c & 0xF]);
    }
    return out;
}

bool hasCyrillic(const std::u32string& s) {
    return std::ranges::any_of(s, [](char32_t c) { return c >= 0x400 && c <= 0x4FF; });
}

}   // namespace

AString garbleName(const AString& name, int level, size_t tick) {
    if (level <= 0 || name.empty()) return name;
    const std::u32string src = name.toUtf32();
    const size_t n = src.size();
    if (level == 1) {
        // one or two letters are replaced by what the font happens to have, and it is not always the same ones
        static constexpr std::u32string_view JUNK = U"№¤§¶ЖЯ\uFFFDӂ";
        std::u32string r = src;
        r[mix(tick, 1) % n] = JUNK[mix(tick, 10) % JUNK.size()];
        if (mix(tick, 3) % 2 == 0) r[mix(tick, 2) % n] = JUNK[mix(tick, 11) % JUNK.size()];
        return AString::fromUtf32(r);
    }
    if (level == 2) {
        // the whole plate is mojibake; now and then the first letter of the real name shows through, as if the font remembered
        const bool cyrillic = hasCyrillic(src);
        std::u32string m = cyrillic ? mojibake(src) : hexBytes(name);
        if (mix(tick, 7) % 5 == 0) m.replace(0, 2, src.substr(0, 1));   // «Р°» or «4B» is the first letter
        return AString::fromUtf32(m);
    }
    std::u32string r;
    for (size_t i = 0; i < n; ++i) {
        r += mix(tick, 20 + i) % 4 == 0 ? U'?' : U'_';
        if (i + 1 < n) r += U' ';
    }
    return AString::fromUtf32(r);
}

}   // namespace kn
