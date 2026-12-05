#pragma once

#include <kn/Story.h>

/// The racing minigame of the guy from the chat (kn::race, story/src/story/03_memory/03_race/Race.cpp): the textures of its 3D,
/// not panels. Files: data/img/race/, prompts: docs/art/race.md.
namespace story::img::race {

KN_IMAGE(race, road);   // the road surface, tiled along the track
KN_IMAGE(race, sky);    // the space around, an equirectangular panorama
KN_IMAGE(race, kart);   // the paint of the karts, seen from above
KN_IMAGE(race, air);    // the alpha map of the rings of the air pocket (white = seen), tiled around them

}   // namespace story::img::race
