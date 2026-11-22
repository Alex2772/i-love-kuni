#pragma once

#include <AUI/Common/AString.h>

namespace kn {

/**
 * @brief The name plate of a VN speaker as it looks while the name leaves her context window («На краю контекста»).
 * @param level 0 intact; 1 a few letters rot (the name is still readable); 2 mojibake, the UTF-8 bytes read as
 *              Windows-1251 (Куни -> РљСѓРЅРё), a Latin name
 *              (no encoding misreads ASCII) as its bytes in hex (Kuni -> 4B 75 6E 69); 3 nothing is left of it: only underscores and question marks.
 * @param tick  changes a few times a second: at levels 1..3 the plate never holds still, so it looks alive and sick.
 * @details Pure function, the same arguments give the same string (the engine test relies on it).
 */
[[nodiscard]] AString garbleName(const AString& name, int level, size_t tick);

}   // namespace kn
