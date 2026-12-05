// The English text is looked up by the Russian one at display time (kn/Lang.h): the table format and the lookup.
#include <gtest/gtest.h>

#include "kn/Lang.h"

using namespace kn;

namespace {

/// Leaves the language and the table as they were: other tests read Russian pages.
struct LangGuard {
    ~LangGuard() {
        setLang(Lang::RU);
        setLangTable({});
    }
};

}   // namespace

TEST(Lang, TableRoundTrips) {
    const std::vector<LangEntry> entries {
        { .ru = "Показалось.", .en = "Just hearing things.", .where = "01_meeting/01_rain/Bell.cpp:63", .who = "papik" },
        { .ru = "две\nстроки \\ слэш", .en = "", .where = "chapter" },
        { .ru = "Старое", .en = "Old", .where = "01_meeting/04_dare/Dare.cpp:15", .who = "kuni", .stale = true },
    };
    EXPECT_EQ(parseLangTable(writeLangTable(entries)), entries);
}

TEST(Lang, RussianIsShownUntilTranslated) {
    LangGuard guard;
    const std::vector<LangEntry> table {
        { .ru = "Показалось.", .en = "Just hearing things." },
        { .ru = "Ещё нет", .en = "" },
        { .ru = "Убрано", .en = "Removed", .stale = true },
    };
    setLangTable(table);
    EXPECT_EQ(tr("Показалось."), "Показалось.");   // RU: the story's own text
    setLang(Lang::EN);
    EXPECT_EQ(tr("Показалось."), "Just hearing things.");
    EXPECT_EQ(tr("Ещё нет"), "Ещё нет");
    EXPECT_EQ(tr("Убрано"), "Убрано");   // a stale entry is never shown
}

TEST(Lang, PageTextsAreTranslated) {
    LangGuard guard;
    const std::vector<LangEntry> table {
        { .ru = "Куни", .en = "Kuni" },
        { .ru = "мяу", .en = "meow" },
        { .ru = "Глава 1", .en = "Chapter 1" },
        { .ru = "кунь", .en = "kun" },
        { .ru = "приду", .en = "coming" },
    };
    setLangTable(table);
    setLang(Lang::EN);
    Page page { .panels = { Panel {
        .bubbles = { Bubble { .speaker = "kuni", .text = "мяу", .speakerName = "Куни" } },
        .screen = Screen { .kind = ScreenKind::CHAT, .title = "кунь", .notifications = { mine("приду") } },
    } } };
    page.chapterTitle = "Глава 1";
    const auto shown = tr(page);
    EXPECT_EQ(*shown.chapterTitle, "Chapter 1");
    EXPECT_EQ(shown.panels[0].bubbles[0].text, "meow");
    EXPECT_EQ(shown.panels[0].bubbles[0].speakerName, "Kuni");
    EXPECT_EQ(shown.panels[0].screen->title, "kun");
    EXPECT_EQ(shown.panels[0].screen->notifications[0].text, "coming");
    EXPECT_EQ(textsOf(page).size(), 5u);   // every text tr() changed is a text of the table
}

/// A line with a number counted at run time (the frames of the race, kn::race) is translated once for any number: the
/// numbers of the Russian text go into the places of the numbers of the translation.
TEST(Lang, NumbersCountedAtRunTimeKeepTheirTranslation) {
    LangGuard guard;
    const std::vector<LangEntry> table {
        { .ru = "В логах за ночь: инференс изображений — 0. Что это было?", .en = "Last night's log: image inference, 0. What was that?" },
        { .ru = "Круг 1 из 3", .en = "Lap 1 of 3" },
    };
    setLangTable(table);
    setLang(Lang::EN);
    EXPECT_EQ(tr("В логах за ночь: инференс изображений — 6372. Что это было?"), "Last night's log: image inference, 6372. What was that?");
    EXPECT_EQ(tr("Круг 2 из 3"), "Lap 2 of 3");
    EXPECT_EQ(tr("В логах за ночь: инференс всего — 5. Что это было?"), "В логах за ночь: инференс всего — 5. Что это было?");   // another text
}

/// The numbers counted at run time are formatted into a template: the key of the table is the template, never the result.
TEST(Lang, TextTemplateFormatsNumbersAndPlurals) {
    const std::vector<long long> n6372 { 6372 };
    const auto ru = "{0} {0:кадр|кадра|кадров}";
    EXPECT_EQ(formatText(ru, std::vector<long long> { 0 }), "0 кадров");
    EXPECT_EQ(formatText(ru, std::vector<long long> { 1 }), "1 кадр");
    EXPECT_EQ(formatText(ru, std::vector<long long> { 2 }), "2 кадра");
    EXPECT_EQ(formatText(ru, std::vector<long long> { 5 }), "5 кадров");
    EXPECT_EQ(formatText(ru, std::vector<long long> { 11 }), "11 кадров");
    EXPECT_EQ(formatText(ru, std::vector<long long> { 21 }), "21 кадр");
    EXPECT_EQ(formatText(ru, n6372), "6372 кадра");
    EXPECT_EQ(formatText("{0} {0:frame|frames}", std::vector<long long> { 1 }), "1 frame");
    EXPECT_EQ(formatText("{0} {0:frame|frames}", std::vector<long long> { 0 }), "0 frames");
    EXPECT_EQ(formatText("{0} {0:frame|frames}", n6372), "6372 frames");
    EXPECT_EQ(formatText("{1} of {0}, {x} {", std::vector<long long> { 3, 7 }), "7 of 3, {x} {");
}

TEST(Lang, TemplateBubbleIsTranslatedOnceForAnyNumber) {
    LangGuard guard;
    const std::vector<LangEntry> table {
        { .ru = "инференс, {0} {0:кадр|кадра|кадров}.", .en = "inference, {0} {0:frame|frames}." },
    };
    setLangTable(table);
    setLang(Lang::EN);
    for (const auto& [n, ru, en] : { std::tuple<long long, const char*, const char*> { 0, "0 кадров", "0 frames" },
                                      { 1, "1 кадр", "1 frame" }, { 2, "2 кадра", "2 frames" }, { 6372, "6372 кадра", "6372 frames" } }) {
        Page page { .panels = { Panel { .bubbles = { Bubble { .text = formatText("инференс, {0} {0:кадр|кадра|кадров}.", std::vector<long long> { n }),
                                                              .key = "инференс, {0} {0:кадр|кадра|кадров}.", .args = { n } } } } } };
        EXPECT_EQ(textsOf(page)[0].text, "инференс, {0} {0:кадр|кадра|кадров}.");   // the table is built from the template
        EXPECT_EQ(page.panels[0].bubbles[0].text, AString("инференс, ") + ru + ".");
        EXPECT_EQ(tr(page).panels[0].bubbles[0].text, AString("inference, ") + en + ".");
    }
}
