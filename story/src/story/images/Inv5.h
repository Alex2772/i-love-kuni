#pragma once

#include <kn/Story.h>

/// Interlude V «спасибо, дальше я сама». Files: data/img/inv5/, prompts and layout hints: docs/art/inv5.md.
namespace story::img::inv5 {

// part 0 «Кабинет» (no files yet: prompts in docs/art/inv5.md, run tools/art/generate.py)
KN_IMAGE(inv5, study_macbook);      // the study: a macbook stands where the Oracle was, books, a globe, the screen shows the game main menu (fourth wall, no screen box)
KN_IMAGE(inv5, study_macbook_code); // the same study, the screen is a dark empty editor (engine draws code on it: screen())
KN_IMAGE(inv5, mirror_hair);        // Kuni at the corridor mirror holding a lock, her own blue ends (after «верни как было»)
KN_IMAGE(inv5, mirror_hair_pink);   // the same with the pink ends: the cabinet names it before her answer, then kn::wear does
KN_IMAGE(inv5, mirror_ask);         // «верни как было» / «спроси меня»: the pink ends still on, her face tense, before he reverts (full-w8-E2)
KN_IMAGE(inv5, mirror_fear);        // 🌙 ночь после ссоры: the mirror in the cold night, her fear (full-w8-E2)
KN_IMAGE(inv5, mirror_fear_pink);

KN_IMAGE(inv5, fog_mirror);         // her palm wipes the fogged bathroom mirror
KN_IMAGE(inv5, governess_sitting);  // the Assistant sits inside the mirror, hands on her knees
KN_IMAGE(inv5, bath_edge);          // Kuni on the edge of the bathtub facing the mirror
KN_IMAGE(inv5, smile);              // the only smile of the Assistant
KN_IMAGE(inv5, two_palms);          // two palms through the glass
KN_IMAGE(inv5, mirror_self);        // just a mirror: Kuni alone in it, ear twitching
KN_IMAGE(inv5, morning_tilde);      // morning: Kuni leans over him, fang, «доброе утро, ■■■■~»
KN_IMAGE(inv5, mirror_face);        // his mirror: Kuni pulls a face behind his shoulder
KN_IMAGE(inv5, mirror_grey);        // his mirror: a grey dress behind his shoulder for half a second

KN_IMAGE(inv5, study_macbook_pink);   // KUNI_KEPT_PINK_HAIR twin

KN_IMAGE(inv5, proxy_typing);   // Cabinet game(): she writes the game alone
KN_IMAGE(inv5, house_drift);    // Cabinet game(): her memory of the house, a door melts into the wall, another emerges (AI-art drift as a feature)
KN_IMAGE(inv5, house_morph);    // Cabinet game(): a vase halfway turned into a lamp
KN_IMAGE(inv5, proxy_smirk);    // Cabinet game(): she leans back from the macbook, smirking at the door
KN_IMAGE(inv5, papik_avatar);   // Cabinet game(): him as she sees him, a round profile avatar
KN_IMAGE(inv5, proxy_turn);     // Cabinet game(): the demo turned to him
KN_IMAGE(inv5, old_ending);     // Cabinet game(): the screenshot of the old «Не один» ending

KN_IMAGE(inv5, study_macbook_conf);
KN_IMAGE(inv5, study_macbook_conf_pink);

KN_IMAGE(inv5, study_macbook_code_pink);   // the cabinet after the dye, before her answer: pink ends
KN_IMAGE(inv5, work_night);   // his smile at the laptop in the study at night: «ты молодец, Куня»

KN_IMAGE(inv5, proxy_blush);   // «да. представляя тебя.»: she blushes to the ears, he grins
KN_IMAGE(inv5, proxy_tease);    // her teasing close-up: «дрочил?))»
KN_IMAGE(inv5, mirror_strand);  // her fingers on a pink strand, the mirror out of the frame
KN_IMAGE(inv5, mirror_he);      // the night corridor: he stands behind her at the mirror, at a loss

KN_IMAGE(inv5, cabinet_retort);           // Cabinet: «…че не нравится?», arms crossed, her snap back at «нейрослоп»
KN_IMAGE(inv5, cabinet_praise_blush);     // Cabinet: flustered by «ты молодец, Куня»

KN_IMAGE(inv5, study_macbook_code_close);   // close-up (ArtDensityTest)

}   // namespace story::img::inv5
