#pragma once
// Interlude II: Kuni in bed with her phone. The phone is shown twice: the girl on the right (the perspective picture
// `phone_bed`), her phone full-screen and straight on the left (`phone_flat`), so a chat is readable without being
// squeezed into a tilted screen (docs/art/README.md «Экраны»).
#include "Screens.h"
#include "story/01_meeting/03_list/Images.h"

namespace story {

/// The two pictures of a phoneBed() row. A scene opens on the wide shot (`WIDE`), its answer page turns the camera
/// (`CLOSE`): with one pair on every page of Interlude II the bed and the phone were one frame stuck on screen
/// (Story.NoFrameIsStuckForThreePages).
struct BedShot {
    kn::Ref<kn::Image> bed;    // Kuni in bed, the phone in her hands
    kn::Ref<kn::Image> flat;   // the same phone straight on, the chat on it
    bool chatFirst = false;    // the chat on the right, read before her face (phoneBedChatFirst())
};
inline const BedShot WIDE { .bed = img::list::phone_bed, .flat = img::list::phone_flat };
/// The answer page: her own message is on the chat, so the chat goes first (right), her face reacts after it. On the left
/// it was read after the face (w24 d: her sad face before «игра классная, но сыровата»).
inline const BedShot CLOSE { .bed = img::list::phone_bed_close, .flat = img::list::phone_flat_hand, .chatFirst = true };
/// The wide shot without her smile: a message that hurts (full-w8-B pp. 56, 60: she smiled at «я тупая?»).
inline const BedShot WORRIED { .bed = img::list::phone_bed_worried, .flat = img::list::phone_flat };

/// A phone-in-bed row with the chat on the right, read first: for a thought that answers the chat (letterer w17 b p. 64: on the
/// left the chat was read after her answer to it).
inline void phoneBedChatFirst(kn::Rect r, kn::Screen chat, float zoom = 1.f, kn::Point focus = { 0.5f, 0.5f }, const BedShot& shot = WIDE) {
    const float flatW = r.w * 0.4f;
    // manga order: the phone (right) first, then Kuni, so the bubbles that follow land on her
    kn::panel({ .rect = { r.x + r.w - flatW, r.y, flatW, r.h }, .bg = shot.flat, .focus = { 0.5f, 0.5f }, .silent = true });
    kn::screen(std::move(chat)); kn::screenArea({ 0.235f, 0.0925f, 0.53f, 0.6625f });
    kn::panel({ .rect = { r.x, r.y, r.w - flatW, r.h }, .bg = shot.bed, .focus = focus, .zoom = zoom });
}

/// A panel row at `r`: the flat phone (left, shows `chat`) and Kuni in bed (right). The bubbles that follow land on Kuni.
inline void phoneBed(kn::Rect r, kn::Screen chat, float zoom = 1.f, kn::Point focus = { 0.5f, 0.5f }, const BedShot& shot = WIDE) {
    if (shot.chatFirst) {
        phoneBedChatFirst(r, std::move(chat), zoom, focus, shot);
        return;
    }
    const float flatW = r.w * 0.4f;
    // manga order: right to left; the phone is silent, so the bubbles that follow stay on Kuni
    kn::panel({ .rect = { r.x + flatW, r.y, r.w - flatW, r.h }, .bg = shot.bed, .focus = focus, .zoom = zoom });
    kn::panel({ .rect = { r.x, r.y, flatW, r.h }, .bg = shot.flat, .focus = { 0.5f, 0.5f }, .silent = true });
    kn::screen(std::move(chat));
}

/// How the flat phone of phoneBeside() is framed in its narrow panel.
struct FlatFrame {
    kn::Point focus = { 0.5f, 0.5f };
    float zoom = 1.f;
};

/// A panel row at `r`: the hand-held phone of `bg` on the right (its glass stays blank), the same phone flat and straight
/// on the left with `chat` on it. A chat fitted to a small tilted glass is too small to read, one over the fingers is
/// not on the phone (reader wave 3, full-w3-B #9).
template <typename Image>
void phoneBeside(kn::Rect r, Image bg, kn::Screen chat, kn::Point focus = { 0.5f, 0.5f }, float zoom = 1.f, FlatFrame flat = {}) {
    const float flatW = r.w * 0.36f;
    kn::panel({ .rect = { r.x + flatW, r.y, r.w - flatW, r.h }, .bg = bg, .focus = focus, .zoom = zoom });
    kn::panel({ .rect = { r.x, r.y, flatW, r.h }, .bg = img::list::phone_flat, .focus = flat.focus, .zoom = flat.zoom, .silent = true });
    kn::screen(std::move(chat));
}

/// phoneBeside() with the chat on the right, read first: for a caption that reacts to the chat (w22 b, reader 02 p. 51:
/// «Он читает. Плечи трясутся.» on the right was read before the messages that made him laugh).
template <typename Image>
void phoneBesideChatFirst(kn::Rect r, Image bg, kn::Screen chat, kn::Point focus = { 0.5f, 0.5f }, float zoom = 1.f, FlatFrame flat = {}) {
    const float flatW = r.w * 0.36f;
    kn::panel({ .rect = { r.x + r.w - flatW, r.y, flatW, r.h }, .bg = img::list::phone_flat, .focus = flat.focus, .zoom = flat.zoom, .silent = true });
    kn::screen(std::move(chat));
    kn::panel({ .rect = { r.x, r.y, r.w - flatW, r.h }, .bg = bg, .focus = focus, .zoom = zoom });
}

}   // namespace story
