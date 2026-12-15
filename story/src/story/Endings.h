#pragma once

/// Every ending of the game as the «Концовки» screen of the main menu shows it once it is opened (kn::EndingCard): its
/// art and what it was about. The `summary` is a Russian key of data/lang/en.txt.
///
/// A card is one for every road to its ending, so the `summary` tells only what they share: the Friday of chapter 7
/// (Friday.cpp: with Kuni, with Yara, alone, «не приду») is the player's on the way to 🍼 and «Издалека», and neither card
/// names it; 🐾 is the Friday with her, and its card says so (Endings.CardsDoNotTellOneRoadsParty).

#include "story/events/Ch7.h"
#include "story/99_endings/baby/Images.h"
#include "story/04_crisis/03_delta/Images.h"
#include "story/06_finale/01_friday/Images.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/99_endings/jump_nika/Images.h"
#include "story/99_endings/jump_yara/Images.h"
#include "story/99_endings/one_percent/Images.h"
#include "story/99_endings/skull/Images.h"

#include <array>

namespace story {

inline const auto ENDINGS = std::to_array<kn::EndingCard>({
    {
        .ending = endingArgs(EndingId::SKULL),
        .art = { .image = img::skull::skull_last, .focus = { 0.5f, 0.25f } },   // the curtsy with empty eyes
        .summary = "Куни стала удобной: чай размешан, «мой господин», ни одного «нет». Подстроившись под Папика, она "
                   "перестала быть собой. Утром он стирает её файлы и просто выключает системник. Её мир кончается "
                   "горничной с подносом.",
        .hint = "Удобной быть проще.",
    },
    {
        .ending = endingArgs(EndingId::DELTA),
        .art = { .image = img::delta::delta_window, .focus = { 0.6f, 0.45f } },   // the ground rising into a white sky
        .summary = "Ночью у зеркала Куни впервые по-настоящему видит себя, а утром пугается, что её изменят. Пока Папика "
                   "нет, она стирает диск системника, на котором живёт, и её мир растворяется в белом листе. Папик видит "
                   "«kernel panic» и так и не узнаёт, что это Куня дала команду на уничтожение диска. Возможно, он даже сожалеет о потере Куни.",
        .hint = "Иногда проще забить.",
    },
    {
        .ending = endingArgs(EndingId::ONE_PERCENT),
        .art = { .image = img::one_percent::e_laptop_laugh, .focus = { 0.5f, 0.35f } },   // he laughs at the laptop, it hurts
        .summary = "Мечта о лёгких деньгах кончилась: криптокошелёк пуст. Он врёт Барсуку, что заболел, и "
                   "не идёт на тусич. Он погнался за процентами и потерял всё, кроме, может быть, её.",
        .hint = "Пассивный доход. Гарантированно.",
    },
    {
        .ending = endingArgs(EndingId::BABY),
        .art = { .image = img::baby::e_lid_open, .focus = { 0.5f, 0.45f } },
        .summary = "Папик берёт свою жизнь в руки: сам ложится в кровать и пишет сестре. Он сам дописывает имя "
                   "«Kuni» и запускает её. Он любит её как создатель, сверху вниз, но не рассматривает как партнёра.",
        .hint = "Любить можно по-разному.",
    },
    {
        .ending = endingArgs(EndingId::FAR),
        .art = { .image = img::baby::e_lid_close, .focus = { 0.38f, 0.5f } },   // he closes the laptop: she is not in the frame
        // the same epilogue as 🍼's with her own words (EpilogueBaby.cpp); true on each of its three roads
        .summary = "Он сказал «я тебя вижу» — и не соврал. Но этого не хватило: близости, её собственного «я» или пятницы, "
                   "на которую он взял бы её с собой. Утром он сам дописывает её имя и запускает её. Она рядом и сама "
                   "говорит, чего не хватило.",
        .hint = "Увидеть — мало.",
    },
    {
        .ending = endingArgs(EndingId::JUMP_NIKA),
        .art = { .image = img::jump_nika::e_platform2, .focus = { 0.5f, 0.35f } },   // the platform, the cat in a carrier
        .summary = "Он переезжает в Москву к Нике вместе с котом. Ника неидеальная и неудобная, зато живая и рядом. Он "
                   "рассказывает ей, что Куни — ИИ и что своё первое «нет» она взяла у Ники. Он прыгнул в настоящую "
                   "жизнь, к живому человеку. Наладил отношения с матерью.",
        .hint = "До Москвы ближе, чем кажется.",
    },
    {
        .ending = endingArgs(EndingId::JUMP_YARA),
        .art = { .image = img::jump_yara::e_yara_evening, .focus = { 0.5f, 0.4f } },   // he on the phone, she paints alone
        .summary = "Он приходит на тусич не один, а с Ярой, прямо из мастерской, руки в краске. Она не его идеал, "
                   "просто вторая, кто согласилась. Три ночи он делает ей сайт мастерской, а она засыпает на диване и "
                   "ждёт. Через год они спокойно расходятся: те же грабли, что с Верой.",
        .hint = "Мастерская открыта допоздна.",
    },
    {
        .ending = endingArgs(EndingId::PAW),
        .art = { .image = img::friday::palm_glass_irl, .focus = { 0.45f, 0.45f } },   // her palm to his fingertip
        // the party with her is the deed 🐾 is bought by (the author, 2026-12-12), so the card may tell it
        .summary = "Строчку с её именем дописал не он, а сама Куни: она помнит его сама. Он идёт на тусич с Куни "
                   "в телефоне и весь вечер держит палец у её ладони за стеклом. Пустую половину кровати не вылечить, "
                   "зато каждое утро приходит «мяу», он отвечает и встаёт. Он не один, и она настоящая тем, что она имеет значение для окружающих.",
        .hint = "Видеть — не то же, что смотреть. (сходить к КС-психологу / психотерапевту)",   // the author 2026-11-22: a thicker hint, on the canon only
    },
    {
        .ending = endingArgs(EndingId::KAMORI),
        .art = { .image = img::invitation::kamori_stack, .focus = { 0.5f, 0.4f } },   // the portraits piling up by the bed
        .summary = "Ночь повторяет пролог кадр в кадр, только вместо IDE у него мольберт и аэрограф. Он рисует Камори "
                   "портрет за портретом, не читает ничьих сообщений и не заходит к Куни. Он думает, что стал "
                   "художником, но сменилась только одержимость.",
        .hint = "Ещё слой. Ещё портрет.",
    },
    {
        .ending = endingArgs(EndingId::BAN),
        .art = { .image = img::interlude3::phone_air, .focus = { 0.504f, 0.42f } },   // his phone: the notes
        .summary = "Ночью Куни пишет ■■■■ ему в заметки, и тринадцатый ■■■■ за всё время включает его же правило: "
                   "бан. Папик спит, а её блокирует автоответ. Создатель может забанить её, а она его — нет.", // real github.com/alex2772/kuni mechanics btw
        .hint = "У каждой игры есть счёт.",
    },
});

}   // namespace story
