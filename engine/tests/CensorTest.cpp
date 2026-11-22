#include <gtest/gtest.h>

#include "kn/Censor.h"
#include "kn/Save.h"

using namespace kn;

TEST(Censor, StarsOutMat) {
    EXPECT_EQ(censorProfanity("бля"), "б*я");
    EXPECT_EQ(censorProfanity("Блядь, ну и что?"), "Б*ядь, ну и что?");
    EXPECT_EQ(censorProfanity("иди нахуй"), "иди нах*й");
    EXPECT_EQ(censorProfanity("пиздец"), "п*здец");
    EXPECT_EQ(censorProfanity("Охуеть."), "Ох*еть.");
    EXPECT_EQ(censorProfanity("хуёво"), "х*ёво");
    EXPECT_EQ(censorProfanity("нихуя"), "них*я");
    EXPECT_EQ(censorProfanity("ебать"), "е*ать");
    EXPECT_EQ(censorProfanity("заебал"), "зае*ал");
    EXPECT_EQ(censorProfanity("ебанутый еблан"), "е*анутый е*лан");
    EXPECT_EQ(censorProfanity("мудак"), "м*дак");
    EXPECT_EQ(censorProfanity("сука"), "с*ка");
}

TEST(Censor, KeepsTheRest) {
    for (const char* clean : { "тебе себе барсук барсука учебник учёба требует ребёнок перебивай волшебное скребёт",
                               "тихую плохую сухую хуже бледнеют рубля небо команда дебил херня жопу говнокод",
                               "бляха мудрый суккуб ■■■■~ чё" }) {
        EXPECT_EQ(censorProfanity(clean), clean);
    }
}

TEST(Censor, StarsOutEnglish) {
    EXPECT_EQ(censorProfanity("Oh, fuck!"), "Oh, f*ck!");
    EXPECT_EQ(censorProfanity("Fucking genius."), "F*cking genius.");
    EXPECT_EQ(censorProfanity("FUCK"), "F*CK");
    EXPECT_EQ(censorProfanity("Not fucking like that"), "Not f*cking like that");
    EXPECT_EQ(censorProfanity("motherfucker"), "motherf*cker");
    EXPECT_EQ(censorProfanity("you cunt"), "you c*nt");
    EXPECT_EQ(censorProfanity("bitches"), "b*tches");
    EXPECT_EQ(censorProfanity("asshole"), "a*shole");
    EXPECT_EQ(censorProfanity("Fucking critic. Бля."), "F*cking critic. Б*я.");
}

TEST(Censor, KeepsEnglishMildWords) {
    for (const char* clean : { "shit damn hell crap ass class assistant dick Scunthorpe classic passing buckle",
                               "fuchsia twain bitter dickens" }) {
        EXPECT_EQ(censorProfanity(clean), clean);
    }
}

TEST(Censor, KeepsTheLength) {
    const AString text = "Ну пиздец, бля. Охуеть.";
    EXPECT_EQ(censorProfanity(text).toUtf32().size(), text.toUtf32().size());   // letters, not UTF-8 bytes
}

TEST(Censor, PageTexts) {
    Page page { .panels = { Panel {
        .bubbles = { Bubble { .text = "бля" } },
        .screen = Screen { .kind = ScreenKind::CHAT, .notifications = { mine("пиздец") } },
    } } };
    const auto c = censorProfanity(page);
    EXPECT_EQ(c.panels[0].bubbles[0].text, "б*я");
    EXPECT_EQ(c.panels[0].screen->notifications[0].text, "п*здец");
}

TEST(Censor, SettingsSurviveTheSaveFile) {
    Persist p;
    EXPECT_EQ(Persist::parse(Persist::serialize(p)).settings, Settings {});
    p.settings.censorProfanity = true;
    EXPECT_TRUE(Persist::parse(Persist::serialize(p)).settings.censorProfanity);
    EXPECT_FALSE(Persist::parse(Persist::serialize(p)).settings.censorNudity);
    p.settings = { .censorNudity = true };
    EXPECT_TRUE(Persist::parse(Persist::serialize(p)).settings.censorNudity);
    EXPECT_FALSE(Persist::parse(Persist::serialize(p)).settings.censorProfanity);
}
