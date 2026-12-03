#pragma once

#include <AUI/Common/AColor.h>
#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/Common/AStringView.h>
#include <AUI/Util/APreprocessor.h>

#include <cstdint>
#include <functional>
#include <vector>

/**
 * @file EditorHint.h
 * Lines for the author in the side panel of `--edit`: why the story took this road. Only the editor shows them (a
 * Debug build); the game never reads them, so they cannot change the story, and in a release build they cost nothing.
 *
 * ```cpp
 * KN_IF(L.moments.has(Moment::KUNI_KEPT_PINK_HAIR)) {   // every page of both branches carries
 *     ...                                            // «L.moments.has(…) = true / false»
 * }
 * EditorHintLineScope hint("она уже ушла от порога", editor_hint::YES);   // until the end of the block
 * ```
 */
namespace kn {

/// A line of the side panel. No colour: the default one.
struct EditorHint {
    AString text;
    AOptional<AColor> color;

    bool operator==(const EditorHint&) const = default;
};

namespace editor_hint {
inline const AColor YES = 0x3ddc84_rgb;   // the road is there, and why
inline const AColor NO = 0xff5555_rgb;    // the road is closed, and why
}   // namespace editor_hint

/// A tick of the side panel: a fact of the story (a Moment, a Note…) and whether it has happened by this page.
struct EditorToggle {
    AString name;
    bool on = false;

    bool operator==(const EditorToggle&) const = default;
};
using EditorToggleSource = std::function<std::vector<EditorToggle>()>;

namespace detail {
/// The story tells the editor where its facts live (the Ledger does it itself); the pages built from now on are
/// stamped with what the source says. `owner` is who may take it off again.
void setEditorToggles(const void* owner, EditorToggleSource source);
void clearEditorToggles(const void* owner);
uint64_t pushEditorHint(EditorHint hint);
void popEditorHint(uint64_t token);
}   // namespace detail

/// Every page built while it lives (and the one being built now) carries the line. RAII: the end of the block takes it off.
class EditorHintLineScope {
public:
    explicit EditorHintLineScope([[maybe_unused]] AString text, [[maybe_unused]] AOptional<AColor> color = std::nullopt) {
#if AUI_DEBUG
        mToken = detail::pushEditorHint({ std::move(text), color });
#endif
    }
    EditorHintLineScope(EditorHintLineScope&& o) noexcept : mToken(std::exchange(o.mToken, 0)) {}
    EditorHintLineScope(const EditorHintLineScope&) = delete;
    EditorHintLineScope& operator=(const EditorHintLineScope&) = delete;
    ~EditorHintLineScope() {
#if AUI_DEBUG
        detail::popEditorHint(mToken);
#endif
    }

private:
    uint64_t mToken = 0;
};

/// A condition and the line that tells what it came out as (KN_IF keeps it over both branches).
struct [[nodiscard]] EditorWhy {
    bool value;
    EditorHintLineScope hint;

    operator bool() const noexcept { return value; }   // implicit: KN_WHY reads as the bool it is in a release build
};

inline EditorWhy editorWhy(AStringView expression, bool value) {
    return { value, EditorHintLineScope(AString(expression) + (value ? " = true" : " = false"),
                                        value ? editor_hint::YES : editor_hint::NO) };
}

}   // namespace kn

/// `if` that tells the editor what the condition came out as: `KN_IF(cond) { … } else { … }`. Both branches (and the
/// pages in them) carry `cond = true` or `cond = false`. The line lives in a variable of the `if` itself, so it is
/// taken off when the whole statement ends. In a release build it is a plain `if`.
#if AUI_DEBUG
#define KN_IF(...) if (const auto AUI_PP_CAT(kn_editor_why_, __LINE__) = ::kn::editorWhy(#__VA_ARGS__, bool(__VA_ARGS__)))
#else
#define KN_IF(...) if (bool(__VA_ARGS__))
#endif

/// The value of a condition that several `if`s of one scene read: `const auto held = KN_WHY(bond >= Thresholds::x);`. Every
/// page built while the variable lives carries `cond = true` or `cond = false`, as with KN_IF. A plain bool in a release build.
#if AUI_DEBUG
#define KN_WHY(...) ::kn::editorWhy(#__VA_ARGS__, bool(__VA_ARGS__))
#else
#define KN_WHY(...) bool(__VA_ARGS__)
#endif
