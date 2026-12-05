#pragma once
// The two jabs where the flirt is held by the player (EDITS «Романтическая ветка») share one layout: 2.2б «Подъём»
// (03_list/Banter.cpp) and 3.2б «Ревность» (05_chats/Jealous.cpp).
#include "Common.h"

namespace story {
namespace {

// Two tall half-pages, his on the right (read first), hers on the left: the faces fill the width, so the boxes sit in the free
// strip under the heads (the layout tests keep the boxes off the faces)
constexpr kn::Rect HIS = { 0.5f, 0, 0.5f, 1 };
constexpr kn::Rect HERS = { 0, 0, 0.5f, 1 };
constexpr kn::Point UNDER = { 0.5f, 0.84f };   // the box under the face
constexpr kn::Point SIDE = { 0.1f, 0.72f };    // for the long ones: the box fills the strip, the tail goes out of its side
constexpr kn::Point CHIN = { 0.5f, 0.72f };    // where its tail ends: below the chin, off the face

// her long jab in two joined bubbles on the body under the face (one very narrow column ran off the bottom of the frame, w38 b)
kn::Scene<> kuniTwo(AStringView first, AStringView second) {
    co_await kuni(kn::Say { .text = first, .at = kn::Point { 0.525f, 0.6827f }, .width = 0.7f, .tailAt = kn::Point { 0.6f, 0.5625f } });
    co_await kuni(kn::Say { .text = second, .at = kn::Point { 0.4f, 0.8901f }, .join = true, .width = 0.7f, .tailAt = kn::Point { 0.5625f, 0.6625f } });
}

}   // namespace
}   // namespace story
