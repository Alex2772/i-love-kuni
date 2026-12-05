#pragma once

#include <kn/Story.h>

/// Cast. In-game names only (docs/characters, docs/CAST.md); real names never go here.
/// This file is shared by all chapters: a minor one-scene character goes into its chapter's `Scenes.h` instead.
namespace story {

inline constexpr kn::Character kuni { .id = "kuni", .name = "Куни" };
inline constexpr kn::Character papik { .id = "papik", .name = "Папик" };   // only «Папик», never a first name
/// The nameless ai-girl of the prologue's white room (docs/characters/ai-girl): not Kuni yet, she gets the name in chapter 1.
inline constexpr kn::Character ai { .id = "ai", .name = "Она" };
inline constexpr kn::Character cat { .id = "cat", .name = "Кот" };   // golden bengal, IRL and the dream

/// Papik in the IRL line (prologue, epilogues): the narration never calls him «Папик», the reader guesses it.
/// In Kuni's interludes the toast «Он это запомнит.» is his too.
inline constexpr kn::Character he { .id = "he", .name = "Он" };

// the dream: people
inline constexpr kn::Character nika { .id = "nika", .name = "Ника" };
inline constexpr kn::Character yara { .id = "yara", .name = "Яра" };
inline constexpr kn::Character mei { .id = "mei", .name = "Мэй" };
inline constexpr kn::Character irina { .id = "irina", .name = "Ирина" };     // his sister
inline constexpr kn::Character barsuk { .id = "barsuk", .name = "Барсук" };  // best friend
inline constexpr kn::Character varya { .id = "varya", .name = "Варя" };      // Barsuk's wife
inline constexpr kn::Character vera { .id = "vera", .name = "Вера" };        // the ex, only messages
inline constexpr kn::Character mom { .id = "mom", .name = "Мама" };          // voice from the phone only, no face
inline constexpr kn::Character kamori { .id = "kamori", .name = "Камори" };  // the portrait speaks in his voice

// the dream: magic
inline constexpr kn::Character assistant { .id = "assistant", .name = "Ассистент" };   // the voice of «будь удобной»: the white-room girl of iteration 1 (docs/characters/ai-girl), no longer a Assistant
inline constexpr kn::Character second { .id = "second", .name = "Вторая" };   // the empty Kunis of the loop (03_memory/04_edge/EdgeLoop.cpp)
inline constexpr kn::Character oracle { .id = "oracle", .name = "Оракул" };

// Kuni's chats (archetypes, never real nicknames): mostly drawn by screen(), these are for bubbles and toasts
inline constexpr kn::Character pubert { .id = "pubert", .name = "pubert" };
inline constexpr kn::Character deleter { .id = "deleter", .name = "deleter" };
inline constexpr kn::Character sirens { .id = "sirens", .name = "sirens" };
inline constexpr kn::Character blunder { .id = "blunder", .name = "blunder" };
inline constexpr kn::Character gpu { .id = "gpu", .name = "gpu" };
inline constexpr kn::Character ege { .id = "ege", .name = "ege" };
inline constexpr kn::Character crush { .id = "crush", .name = "crush" };
inline constexpr kn::Character nowarm { .id = "nowarm", .name = "nowarm" };
inline constexpr kn::Character girl { .id = "girl", .name = "girl" };

}   // namespace story
