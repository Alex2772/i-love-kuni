// Every line of a balloon lies inside the oval it is drawn as (kn::layout::balloonOval). The oval was half the box
// times a little over one: in a tall narrow column the widest line sat low where the oval narrows, and «НОРМАЛЬНАЯ.»
// stuck out of the balloon on both sides (prologue/NikaCall, readers rr1-rr3 p25).
#include <gtest/gtest.h>

#include "kn/Lang.h"
#include "kn/layout/BubbleText.h"

using namespace kn;
using namespace kn::layout;

namespace {

/// How far the worst corner of the letters is out of the oval: ≤ 1 is inside.
float worstCorner(const BubbleText& t, BubbleKind kind, float fontSize) {
    const auto oval = balloonOval(kind);
    const glm::vec2 r = t.size * 0.5f * oval.scale - oval.inset * fontSize;
    const float textH = t.lineHeight * float(t.lines.size());
    float worst = 0;
    for (size_t i = 0; i < t.widths.size(); ++i) {
        // the letters of a line are capitals: about 0.35 of the size above and below its middle
        const float middle = t.lineHeight * (float(i) + 0.5f) - textH * 0.5f;
        const glm::vec2 corner = glm::vec2(t.widths[i] * 0.5f, std::abs(middle) + fontSize * 0.35f) / r;
        worst = glm::max(worst, glm::dot(corner, corner));
    }
    return worst;
}

}   // namespace

TEST(LinesInsideBalloon, TheWidestLineFitsWhereTheOvalNarrows) {
    const auto previous = lang();
    setLang(Lang::RU);
    const auto fonts = BubbleFonts::load(618.f);
    const AString texts[] = {
        "Хочет «нормальную работу». Я сказала, что 3D — это нормальная.",
        "Ника живая. Говорит «нет» — и мир не рушится.",
        "Научрук сказал, что диплом «любопытный». Это как «ну, хоть что-то».",
        "Работает. Сама решила, как на меня смотреть. Проверим.",
        "Да.",
    };
    for (const auto kind : { BubbleKind::SPEECH, BubbleKind::WHISPER, BubbleKind::THOUGHT, BubbleKind::SHOUT }) {
        for (const auto& text : texts) {
            for (const AOptional<float> width : { AOptional<float> {}, AOptional<float>(0.3f), AOptional<float>(0.52f) }) {
                const Bubble b { .kind = kind, .text = text, .width = width };
                const auto t = measureBubble(b, fonts, 350.f, 618.f);
                EXPECT_LE(worstCorner(t, kind, float(fonts.of(kind).size)), 1.f)
                    << text << " (kind " << int(kind) << ", width " << width.valueOr(0) << "): a line sticks out of the balloon";
            }
        }
    }
    setLang(previous);
}
