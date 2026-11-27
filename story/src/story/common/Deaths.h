#pragma once

/// Every way Kuni dies, one source of truth for «Осталось 5 жизней» (achievements::FIVE_LIVES_LEFT): each one opened on
/// this machine is a persistent kn::unlock, all of them give the achievement. **A new ending where she dies goes into
/// `Death` and DEATHS and gets its died() call** (docs/MECHANICS.md §12).

#include <array>

namespace story {

enum class Death {
    PERFECT,    // ch6 «Кризис»: he picked the perfect, convenient one → 💀 «Доброе утро, мой господин»
    WRONG,      // ch6: she read his notes and decided she was wrong all along → 💀
    FORGET,     // ch6: «забыть» → DELta, she wipes the disk herself
    SELF_LOW,   // before ch8: kunisCharacterDevelopment at the floor → 💀 anyway
};

inline constexpr std::array DEATHS { Death::PERFECT, Death::WRONG, Death::FORGET, Death::SELF_LOW };

/// She died this way: remembered on this machine; the last of DEATHS to be seen gives FIVE_LIVES_LEFT. Called the moment
/// the death is decided, not when it is shown: it also dooms the playthrough (kn::doom(), the bloody game menu).
void died(Death d);

}   // namespace story
