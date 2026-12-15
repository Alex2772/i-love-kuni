#pragma once

/// Folder `ch5/` (one author): chapters 7 «Забота», 8 «Новая глава», 9 «Запертая комната» (+ «На краю контекста», see Edge.h). Ownership: docs/STORY_ARCH.md.
#include "story/events/Ch5.h"

namespace story {

/// A one-scene character of this folder (docs/STORY_ARCH.md: Cast.h is frozen): the paint shop owner.
inline constexpr kn::Character valera { .id = "valera", .name = "Валера" };
/// The host of «+100400» (5.8б): a voice from the video on the call, a face only on the screen.
inline constexpr kn::Character host { .id = "host", .name = "Ведущий" };
/// The goose of the video (5.8б): one thought, the «peace was never an option» meme.
inline constexpr kn::Character goose { .id = "goose", .name = "Гусь" };
/// «Ваня Бластер» (5.8б): eats rations from a bunker on his channel, a voice from the video, a face only on the screen.
inline constexpr kn::Character vanya { .id = "vanya", .name = "Ваня Бластер" };
/// «лучшийфнафер31» (5.8б): plays «ЧЕМОДАННЫЕ АНИМАТРОНИКИ» on his channel, a voice from his webcam in the corner of the video.
inline constexpr kn::Character fnafer { .id = "fnafer", .name = "лучшийфнафер31" };

/// Chapter 5 (docs/chapters/05-locked-room.md). Opens with the morning after «Невидимка» (04n Б.7, the choker).
/// 🌙 the second night visit: the warmth she cannot name (Kuni POV, after chapter 5, before «На краю контекста»).
kn::Scene<> inv4Warmth(Ledger& L);

kn::Scene<> ch5Overdo(Ledger& L);                                              // 5.7б the jab that goes too far (the crisis seed)
kn::Scene<> ch5Dostoevsky(Ledger& L);                                          // 5.9б she knows a fact her diary does not have (the seed of «Кабинет»)

/// Chapter 7 «Забота», the first week after «Невидимка»: the morning, the burnout, the first Saturday (Yara's paint shop),
/// Nika's check, Mei's voice message, ends on «ты мне как дочь». Returns the part of the result that is filled here.
kn::Scene<world::care::Result> chapter5(Ledger& L, const world::wedding::Result& ch4, const meeting::interlude2::Result& inv2,
                                        const world::interlude3::Result& inv3);

/// Chapter 8 «Новая глава», the second week: the bath and Mom's call, the second Saturday (the circle, Irina's five
/// minutes), Mei's «инвестируешь?», Nika's youtube evening, the jab that goes too far, Raskolnikov, the note. Right
/// before «Тепло». Fills the rest of `ch5`.
kn::Scene<> chapterSecondWeek(Ledger& L, const world::wedding::Result& ch4, world::care::Result& ch5);

/// Chapter 9 «Запертая комната»: another morning, the key, Vera. Right after the warmth, right before «На краю контекста»:
/// all of it happens after her last diary entry, so she forgets it. Fills `door` and `vera` of the result.
kn::Scene<> chapterLockedRoom(Ledger& L, world::care::Result& ch5);

kn::Scene<> ch5LockedMorning();

/// 🌙 «честно» (Kuni POV, after «Запертая комната», the same night, before «На краю контекста»): awake over his story
/// and Vera's message (`ch5.door`, `ch5.vera`), nitro_dev's space race (kn::race) and the morning after it, when Papik
/// asks why she inferred so many pictures at night.
kn::Scene<> inv4Race(Ledger& L, const world::care::Result& ch5);

// Chapter 5 scenes, in order (one .cpp each). They apply their choices to the ledger themselves (choose()).
kn::Scene<world::care::Choker> ch5Morning(Ledger& L, const world::interlude3::Result& inv3);                 // 5.1 + ■■■■
kn::Scene<memory::locked::Door> ch5Key(Ledger& L);                                              // 5.2
kn::Scene<memory::locked::Vera> ch5VeraRoom(Ledger& L, const memory::locked::Door& door);                  // 5.3
kn::Scene<world::care::Food> ch5Burnout(Ledger& L, bool& dentist);                           // 5.4
kn::Scene<world::second_week::Hair> ch5HairWash(Ledger& L);                                         // 5.5
kn::Scene<world::second_week::Parents> ch5Parents(Ledger& L, const world::wedding::Result& ch4, const world::second_week::Hair& hair);   // 5.6
kn::Scene<AOptional<world::second_week::Yara>> ch5Workshop(Ledger& L, const world::wedding::Result& ch4);                   // 5.7
kn::Scene<world::care::PaintDay> ch5YaraShop(Ledger& L);                                     // 5.6б «Краска» + «Нет цены»
kn::Scene<world::second_week::Five> ch5IrinaCar(Ledger& L);                                         // 5.7б «Пять минут»
kn::Scene<world::second_week::NikaWatch> ch5NikaWatch(Ledger& L);                                   // 5.8б
kn::Scene<world::care::Daughter> ch5Daughter(Ledger& L, const meeting::interlude2::Result& inv2);             // 5.8
kn::Scene<world::care::NikaCheck> ch5Nika(Ledger& L, const world::wedding::Result& ch4, const world::interlude3::Result& inv3,
                                  AOptional<world::care::Cover>& cover);                     // 5.9
kn::Scene<world::care::MeiChat> ch5Mei(Ledger& L);                                           // 5.9б
kn::Scene<> ch5MeiGift();                                                            // 5.11а «Посылка от Мэй»
kn::Scene<world::second_week::MeiAsk> ch5MeiAsk(Ledger& L);                                         // 5.11б «ты же трейдер»
kn::Scene<world::second_week::NoteChoice> ch5Note(Ledger& L, const world::care::Food& food, bool& dentist, bool workshop);   // 5.10 (Yara only after he talked to her at the workshop)

}   // namespace story
