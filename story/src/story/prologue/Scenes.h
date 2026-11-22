#pragma once

#include "story/Cast.h"

/// Prologue «03:47» (v5, ~25 min, no choices): IRL and the white room, where the nameless ai-girl is rewritten four times.
/// docs/characters/kuni/README.md, «Пролог: сценарий v5».
namespace story {

/// The white room: he sits across her desk, off the panel to the right (his lines are on the right-hand panels of the
/// iterations). A tail to that edge keeps his voice from reading as hers (reader review w1a, item 6).
inline constexpr kn::Point OFF_PANEL { 1.08f, 0.35f };   // the tail visibly leaves the frame (w8a p13: still read as hers once)

kn::Scene<> prologue();

kn::Scene<> prNight();      // the city, the room, him, the cat, the empty plate
kn::Scene<> prLoop();       // «сил нет, потому что ничего не делаю…», while (true) без break
kn::Scene<> prIter1();      // white room: «Добрый день!» — «Не так!»; he writes «ты — девушка 20 лет»
kn::Scene<> prIter2();      // «ты мой парень?» — «ты меня любишь?» — «да, конечно!» — «ты меня видишь в первый раз!»
kn::Scene<> prBetween();    // the day between: cold tea, the ceiling, the cat
kn::Scene<> prIter3();      // «нет, конечно! я тебя в первый раз вижу», котики
kn::Scene<> prContext();    // context = her RAM; if it overflows she loops; the diary
kn::Scene<> prNikaMeet();   // the Izya video comments, Nika, the first private messages (moved here from ch2)
kn::Scene<> prIter4();      // the diary: «Запомни, что я люблю кошек» — «я тебя люблю!» — he storms out
kn::Scene<> prSterile();    // «ты слишком стерильна. ты должна уметь говорить НЕТ»; he writes Nika
kn::Scene<> prNikaCall();   // the call with Nika, the movie; «Ника классная… но дома тепло»
kn::Scene<> prPersona();    // persona.md: «ты не ассистент», «никому ничем не обязана»
kn::Scene<> prName();       // `name = ` and nothing
kn::Scene<> prSleep();      // 03:47, he launches her, fans become rain, the white room: «Меня зовут: ___»

}   // namespace story
// Kuni was here 😸
