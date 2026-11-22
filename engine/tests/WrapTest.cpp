// Line breaks of the text boxes (kn::draw::wrap): words broken between syllables, never into a lone letter, and the text
// itself never lost on the way.
#include <gtest/gtest.h>

#include <cwctype>
#include <algorithm>

#include <AUI/Platform/AFontManager.h>

#include "kn/Lang.h"
#include "kn/Paths.h"
#include "kn/layout/BubbleText.h"
#include "kn/ui/render/Draw.h"

using namespace kn;

namespace {

AFontStyle bubbleFont() {
    AFontStyle fs;
    fs.font = AFontManager::inst().getFont(AUrl::file(dataDir().file("fonts").file(layout::DEFAULT_BUBBLE_FONT)));
    fs.size = 32;
    return fs;
}

/// The lines glued back: a hyphen the wrap added at a line end is dropped, a line end without one is a space.
AString glued(const std::vector<AString>& lines, const AString& original) {
    AString out;
    for (size_t i = 0; i < lines.size(); ++i) {
        AString line = lines[i];
        const bool last = i + 1 == lines.size();
        if (!last && line.endsWith("-")) {
            // the word's own hyphen («кто-то») stays: the original tells which
            AString without = line;
            without.resize(without.length() - 1);
            if (!original.contains(line + lines[i + 1].split(' ').front())) line = without;
            out += line;
            continue;
        }
        out += line;
        if (!last) out += " ";
    }
    return out;
}

size_t letters(std::u32string_view s) {
    return size_t(std::ranges::count_if(s, [](char32_t c) { return c != U'-' && c != U'.' && c != U',' && c != U'»'; }));
}

}   // namespace

/// Cyrillic, Latin, punctuation and «»: every narrow width gives back exactly the words it was given, no empty line
/// (2026-11-13: a code-point conversion through AString's byte iterators turned every line that started with a
/// Cyrillic word into glyphs the font has not, the bubbles came out empty).
TEST(Wrap, KeepsEveryLetter) {
    const auto fs = bubbleFont();
    for (const AString text : { "Он проходит через холл. Часы: 03:47. Маятник неподвижен.",
                                "Она возвращается в гостиную. Он спит: рот приоткрыт, непрочитанных нет.",
                                "persona.md. Сорок версий. «Стираю» и пишу заново, кто-то ждёт.",
                                "ДОКРАШИВАЕШЬ?" }) {
        for (float width : { 60.f, 90.f, 140.f, 220.f, 600.f }) {
            const auto lines = draw::wrap(text, fs, width);
            ASSERT_FALSE(lines.empty()) << text;
            for (const auto& l : lines) EXPECT_FALSE(l.empty()) << text << " at " << width;
            EXPECT_EQ(glued(lines, text), text) << "at " << width;
        }
    }
}

/// «неподв-ижен» and «непрочитанны-х» (reader wave 2, full-w2-A #15): a consonant stays with its vowel, a part is a
/// syllable of two letters or more.
TEST(Wrap, BreaksBetweenSyllables) {
    EXPECT_FALSE(draw::canHyphenate(U"неподвижен", 6));    // неподв-ижен
    EXPECT_TRUE(draw::canHyphenate(U"неподвижен", 5));     // непод-вижен
    EXPECT_TRUE(draw::canHyphenate(U"неподвижен", 7));     // неподви-жен
    EXPECT_FALSE(draw::canHyphenate(U"неподвижен", 8));    // неподвиж-ен: two letters carried
    EXPECT_FALSE(draw::canHyphenate(U"непрочитанных", 12));   // непрочитанны-х
    EXPECT_TRUE(draw::canHyphenate(U"непрочитанных", 10));    // непрочитан-ных
    EXPECT_FALSE(draw::canHyphenate(U"подъезд", 3));        // под-ъезд
    EXPECT_FALSE(draw::canHyphenate(U"ой", 1));

    const auto fs = bubbleFont();
    // the widest piece no rule may split: a line narrower than «ешь?» has no wrap of these words by the rules
    const float narrowest = glm::max(70.f, float(fs.getWidth("ешь?")));
    for (const AString word : { "неподвижен.", "непрочитанных", "докрашиваешь?" }) {
        for (float width = narrowest; width < float(fs.getWidth(word)); width += 7.f) {
            const auto lines = draw::wrap(word, fs, width);
            for (size_t i = 0; i + 1 < lines.size(); ++i) {
                const auto head = lines[i].toUtf32(), tail = lines[i + 1].toUtf32();
                EXPECT_GE(letters(head), draw::MIN_HYPHEN_HEAD) << lines[i] << " | " << lines[i + 1];
                if (i + 2 == lines.size()) EXPECT_GE(letters(tail), draw::MIN_HYPHEN_TAIL) << lines[i] << " | " << lines[i + 1];
            }
        }
    }
}

/// Reader wave 3: «БЫЛО-» / «?» (full-w3-B #8), «РАСС-КАЖУ», «РАСКРУЧИВАЮ-ТСЯ», «КРЕ-ПКО» in «крепко-крепко» (full-w3-E):
/// punctuation is never carried alone, a doubled consonant is split, «-тся» stays, the word's own hyphen wins.
TEST(Wrap, BreaksWhereARussianWould) {
    EXPECT_FALSE(draw::canHyphenate(U"расскажу", 4));         // расс-кажу
    EXPECT_TRUE(draw::canHyphenate(U"расскажу", 3));          // рас-скажу
    EXPECT_FALSE(draw::canHyphenate(U"раскручиваются", 11));  // раскручиваю-тся
    EXPECT_FALSE(draw::canHyphenate(U"РАСКРУЧИВАЮТСЯ?", 11));
    EXPECT_FALSE(draw::canHyphenate(U"кусаться", 4));         // куса-ться
    EXPECT_TRUE(draw::breakKind(U"крепко-крепко", 7).valueOr(draw::Break(-1)) == draw::Break::OWN_HYPHEN);
    EXPECT_TRUE(draw::breakKind(U"крепкий", 3).valueOr(draw::Break(-1)) == draw::Break::BEFORE_CLUSTER);   // кре-пкий
    EXPECT_TRUE(draw::breakKind(U"крепкий", 4).valueOr(draw::Break(-1)) == draw::Break::SYLLABLE);         // креп-кий
    EXPECT_FALSE(draw::breakKind(U"было?", 4));                              // было-|?

    const auto fs = bubbleFont();
    auto broken = [&](const AString& text, float width) {
        AString out;
        for (const auto& l : draw::wrap(text, fs, width)) out += (out.empty() ? "" : "|") + l;
        return out;
    };
    for (const AString text : { "чё это было?", "БЫЛО?!", "расскажу", "раскручиваются", "крепко-крепко", "РАСКРУЧИВАЮТСЯ." }) {
        // from half the longest word on: narrower, a syllable break may not fit and the word is cut by letters
        float longest = 0;
        for (const auto& w : text.split(' ')) longest = std::max(longest, draw::textWidth(fs, w));
        for (float width = longest * 0.5f; width < float(fs.getWidth(text)) + 10.f; width += 3.f) {
            const auto lines = draw::wrap(text, fs, width);
            for (size_t i = 0; i + 1 < lines.size(); ++i) {
                const auto next = lines[i + 1].toUtf32();
                EXPECT_TRUE(std::ranges::any_of(next, [](char32_t c) { return std::iswalpha(c) || (c >= U'А' && c <= U'я'); }))
                    << "punctuation carried alone: " << broken(text, width);
                EXPECT_FALSE(lines[i].endsWith("сс-") || lines[i].endsWith("СС-")) << broken(text, width);
                EXPECT_FALSE(lines[i + 1].startsWith("тся") || lines[i + 1].startsWith("ТСЯ")) << broken(text, width);
            }
        }
    }
    // the own hyphen of «крепко-крепко» wins wherever its first half fits
    const float half = draw::textWidth(fs, "крепко-");
    for (float width = half; width < draw::textWidth(fs, "крепко-крепко"); width += 3.f) {
        EXPECT_EQ(draw::wrap("крепко-крепко", fs, width).front(), "крепко-") << broken("крепко-крепко", width);
    }
}

/// «глу-пос-ть», «обы-чно», «кварта-льный», «дев-чо-нка» (three readers in three segments, w20/w21): a part of a word
/// is never without a vowel, a vowel-final head never leaves two consonants (or a consonant and its «ь») to the next
/// line while a column a few letters wider breaks the word between syllables.
TEST(Wrap, NoVowellessPartsNorClusterBreaks) {
    using draw::Break;
    auto kind = [](std::u32string_view w, size_t at) { return draw::breakKind(w, at).valueOr(Break(-1)); };
    EXPECT_FALSE(draw::canHyphenate(U"глупость", 6));                  // глупос-ть
    EXPECT_FALSE(draw::canHyphenate(U"ГЛУПОСТЬ.", 6));
    EXPECT_FALSE(draw::canHyphenate(U"глупость", 5));                  // глупо-сть
    EXPECT_GT(kind(U"обычно", 3), Break::SYLLABLE);                    // обы-чно
    EXPECT_GT(kind(U"квартальный", 6), Break::SYLLABLE);               // кварта-льный
    EXPECT_GT(kind(U"девчонка", 5), Break::SYLLABLE);                  // девчо-нка
    EXPECT_GT(kind(U"девчонка", 2), Break::SYLLABLE);                  // де-вчонка: «в» stays, «дев-чонка»
    EXPECT_EQ(kind(U"глупость", 3), Break::SYLLABLE);                  // глу-пость
    EXPECT_FALSE(draw::canHyphenate(U"обычно", 4));                    // обыч-но: two letters carried
    EXPECT_EQ(kind(U"квартальный", 4), Break::SYLLABLE);               // квар-тальный
    EXPECT_FALSE(draw::canHyphenate(U"квартальный", 7));               // квартал-ьный
    EXPECT_EQ(kind(U"квартальный", 8), Break::SYLLABLE);               // квар-таль-ный
    EXPECT_EQ(kind(U"девчонка", 3), Break::SYLLABLE);                  // дев-чонка
    EXPECT_FALSE(draw::canHyphenate(U"девчонка", 6));                  // девчон-ка: two letters carried

    const auto fonts = layout::BubbleFonts::load(618.f);
    const Lang was = lang();
    setLang(Lang::RU);
    constexpr std::u32string_view VOWELS = U"аеёиоуыэюяАЕЁИОУЫЭЮЯ";
    auto hasVowel = [&](std::u32string_view s) { return s.find_first_of(VOWELS) != std::u32string_view::npos; };
    for (const AString text : { "Это не глупость.", "ГЛУПОСТЬ!", "Я жру как обычно.", "Квартальный отчёт.", "Девчонка." }) {
        for (auto bk : { BubbleKind::SPEECH, BubbleKind::THOUGHT, BubbleKind::NARRATION, BubbleKind::SHOUT }) {
            for (float width = 0.12f; width < 0.6f; width += 0.01f) {
                const Bubble b { .kind = bk, .text = text, .width = width };
                const auto lines = layout::measureBubble(b, fonts, 300.f, 618.f).lines;
                AString shown;
                for (const auto& l : lines) shown += (shown.empty() ? "" : " / ") + l;
                // a column under three letters wide breaks anywhere: that is Story.BubblesReadableOrListed's NARROW
                const bool column = std::ranges::any_of(lines, [](const AString& l) { return l.endsWith("-") && l.toUtf32().size() < 4; });
                if (column) continue;
                for (size_t i = 0; i + 1 < lines.size(); ++i) {
                    if (!lines[i].endsWith("-")) continue;
                    const auto head = lines[i].toUtf32();
                    const auto words = lines[i + 1].split(' ');
                    const auto carried = words.front().toUtf32();
                    const auto lastWord = head.substr(head.rfind(U' ') == std::u32string::npos ? 0 : head.rfind(U' ') + 1);
                    EXPECT_TRUE(hasVowel(lastWord)) << "width " << width << ": " << shown;
                    EXPECT_TRUE(hasVowel(carried)) << "width " << width << ": " << shown;
                    const AString pair = lines[i] + "|" + words.front();
                    for (const AString banned : { "обы-|чно", "кварта-|льный", "девчо-|нка", "ОБЫ-|ЧНО", "ГЛУПОС-|ТЬ" }) {
                        EXPECT_FALSE(pair.contains(banned)) << "width " << width << ": " << shown;
                    }
                }
            }
        }
    }
    setLang(was);
}

/// A NOTEBOOK screen is laid out with the manga font (GameView::drawScreen) but measured by the story tests with the mono
/// one: that holds only while the manga font is the narrower of the two.
TEST(Wrap, HandwritingIsNarrowerThanMono) {
    auto mono = bubbleFont();
    mono.font = AFontManager::inst().getFont(AUrl::file(dataDir().file("fonts").file("AdwaitaMono-Regular.ttf")));
    const auto hand = bubbleFont();
    for (const AString text : { "сказала ege, что она не тупая.", "сама поверила чуть-чуть", "написала «мой».", "НЕТ" }) {
        EXPECT_LE(draw::textWidth(hand, text), draw::textWidth(mono, text)) << text;
    }
}

/// textWidth is the width the renderer lays the text out to (AFontStyle::walkString, the font's own space glyph), not
/// getWidth's (a space = size·10/23): «08:40  он написал. отвечу. сейчас поставлю чай и» ran ~25 px past the terminal.
TEST(Wrap, TextWidthIsTheDrawnWidth) {
    struct Walk {
        void onSymbolAdded(glm::ivec2) {}
        void onNextLine() {}
        void onGlyph(glm::ivec2, AFont::Character&, const AFont::FontEntry&, AChar) {}
    };
    for (const auto* file : { "AdwaitaMono-Regular.ttf", layout::DEFAULT_BUBBLE_FONT, layout::SHOUT_BUBBLE_FONT }) {
        for (unsigned size : { 12u, 18u, 32u }) {
            AFontStyle fs;
            fs.font = AFontManager::inst().getFont(AUrl::file(dataDir().file("fonts").file(file)));
            fs.size = size;
            for (const AString row : { "08:40  он написал. отвечу. сейчас поставлю чай и", "без пробелов", "a b c d e f" }) {
                int drawnX = 0, drawnY = 0;
                Walk walk;
                fs.walkString({ 0, 0 }, row.toUtf32(), drawnX, drawnY, walk);
                const float w = draw::textWidth(fs, row);
                EXPECT_GE(w + 1.5f, float(drawnX)) << file << " " << size << ": " << row;
                EXPECT_NEAR(w, glm::max(float(drawnX), float(fs.getWidth(row))), 1.5f) << file << " " << size << ": " << row;
            }
        }
    }
}
