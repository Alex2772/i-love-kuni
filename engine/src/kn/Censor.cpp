#include "Censor.h"

#include <AUI/Common/AOptional.h>

#include <algorithm>
#include <array>
#include <string_view>

namespace kn {

namespace {
using namespace std::string_view_literals;

constexpr bool isCyrillic(char32_t c) noexcept {
    return (c >= U'А' && c <= U'я') || c == U'Ё' || c == U'ё';
}

constexpr bool isLatin(char32_t c) noexcept { return (c >= U'a' && c <= U'z') || (c >= U'A' && c <= U'Z'); }

constexpr char32_t lower(char32_t c) noexcept {
    if (c >= U'A' && c <= U'Z') return c + (U'a' - U'A');
    if (c >= U'А' && c <= U'Я') return c + (U'а' - U'А');
    if (c == U'Ё') return U'ё';
    return c;
}

/// What can stand before хуй / ёб in one word: нахуй, охуеть, ахуенная, похуй, нихуя; заебал, наебать, уебан, съебись.
/// Not «с»: себе.
constexpr std::array PREFIXES = {
    U""sv,    U"на"sv,  U"о"sv,    U"а"sv,    U"по"sv,   U"ни"sv,  U"до"sv,   U"за"sv,   U"от"sv,
    U"у"sv,   U"вы"sv,  U"раз"sv,  U"рас"sv,  U"при"sv,  U"про"sv, U"об"sv,   U"пере"sv, U"недо"sv,
    U"под"sv, U"съ"sv,  U"въ"sv,   U"отъ"sv,  U"подъ"sv, U"разъ"sv, U"изъ"sv,  U"объ"sv,  U"взъ"sv,
};

/// Whole words (the root is at the start).
constexpr std::array WORDS = {
    U"сука"sv,  U"суки"sv,  U"суке"sv,  U"суку"sv,   U"сукой"sv, U"суками"sv,
    U"сучка"sv, U"сучки"sv, U"сучку"sv, U"сучара"sv,
};

/// Word starts (the root is at the start).
constexpr std::array STARTS = { U"мудак"sv, U"мудач"sv, U"мудил"sv };

/// English: roots found anywhere in a word (motherfucker, clusterfuck, fuckin').
constexpr std::array EN_INSIDE = { U"fuck"sv, U"asshole"sv };
/// English: word starts (bitches, bitchy, dickheads, twats; cunts, but not Scunthorpe).
constexpr std::array EN_STARTS = { U"bitch"sv, U"cunt"sv, U"dickhead"sv, U"twat"sv };

AOptional<size_t> obsceneEnglishRoot(std::u32string_view w) {
    for (auto root : EN_INSIDE) {
        if (auto at = w.find(root); at != std::u32string_view::npos) return at;
    }
    if (std::ranges::any_of(EN_STARTS, [&](auto s) { return w.starts_with(s); })) return 0;
    return std::nullopt;
}

/// Where the obscene root of a lowercase word starts; empty: the word is clean.
AOptional<size_t> obsceneRoot(std::u32string_view w) {
    if (!w.empty() && isLatin(w.front())) return obsceneEnglishRoot(w);
    if (auto at = w.find(U"пизд"); at != std::u32string_view::npos) return at;
    if (w.starts_with(U"бля") && !w.starts_with(U"бляш") && !w.starts_with(U"блях")) return 0;
    if (std::ranges::find(WORDS, w) != WORDS.end()) return 0;
    if (std::ranges::any_of(STARTS, [&](auto s) { return w.starts_with(s); })) return 0;
    for (auto prefix : PREFIXES) {
        if (!w.starts_with(prefix)) continue;
        const auto rest = w.substr(prefix.size());
        if (rest.size() >= 3 && rest.starts_with(U"ху") && U"йеёяию"sv.find(rest[2]) != std::u32string_view::npos) return prefix.size();
        if (rest.size() >= 2 && (rest[0] == U'е' || rest[0] == U'ё') && rest[1] == U'б') return prefix.size();
    }
    return std::nullopt;
}
}   // namespace

AString censorProfanity(AStringView text) {
    std::u32string s = AString(text).toUtf32();
    for (size_t i = 0; i < s.size();) {
        // a word is a run of letters of one alphabet
        const auto alphabet = isCyrillic(s[i]) ? isCyrillic : isLatin(s[i]) ? isLatin : nullptr;
        if (!alphabet) {
            ++i;
            continue;
        }
        const size_t begin = i;
        std::u32string word;
        for (; i < s.size() && alphabet(s[i]); ++i) word += lower(s[i]);
        if (auto root = obsceneRoot(word); root && *root + 1 < word.size()) s[begin + *root + 1] = U'*';
    }
    return AString(s);
}

Page censorProfanity(Page page) {
    auto censor = [](AString& t) { t = censorProfanity(t); };
    for (auto& panel : page.panels) {
        for (auto& b : panel.bubbles) censor(b.text);
        if (!panel.screen) continue;
        censor(panel.screen->title);
        censor(panel.screen->button);
        std::ranges::for_each(panel.screen->lines, censor);
        for (auto& n : panel.screen->notifications) censor(n.text);
    }
    return page;
}

}   // namespace kn
