#pragma once

#include <coroutine>
#include <exception>
#include <source_location>
#include <type_traits>
#include <AUI/Common/AOptional.h>
#include <utility>
#include <vector>

#include "kn/Page.h"

namespace kn {

template <typename T>
class Scene;

namespace detail {

template <typename T>
struct IsScene : std::false_type {};
template <typename T>
struct IsScene<Scene<T>> : std::true_type {};

struct PromiseBase;

/// The scene whose body runs now (the innermost of the chain of co_awaits), on this thread. The Director restores it
/// before it resumes the story (Director::run), a scene sets it when it starts and gives it back to its parent when it
/// ends. kn::panel() counts the panels of the scene by it (Retouch::panel) and `--edit` reads the chain of calls.
inline thread_local PromiseBase* gRunning = nullptr;

struct PromiseBase {
    std::coroutine_handle<> continuation = std::noop_coroutine();
    std::exception_ptr exception;
    PromiseBase* parent = nullptr;           // the scene that co_awaits this one
    std::source_location awaitedAt;          // where (the co_await of the parent); line 0 = the root
    int panels = 0;                          // the panels this scene made so far (Panel::sceneOrdinal)
    struct Retouched {
        Retouch retouch;
        std::source_location where;
    };
    std::vector<Retouched> retouches;        // Scene::retouch

    std::suspend_always initial_suspend() noexcept { return {}; }

    struct FinalAwaiter {
        bool await_ready() noexcept { return false; }
        template <typename P>
        std::coroutine_handle<> await_suspend(std::coroutine_handle<P> h) noexcept {
            gRunning = h.promise().parent;
            return h.promise().continuation;   // symmetric transfer back to the awaiting scene
        }
        void await_resume() noexcept {}
    };
    FinalAwaiter final_suspend() noexcept { return {}; }

    void unhandled_exception() noexcept { exception = std::current_exception(); }

    /// Every `co_await` of a story scene passes here: a scene learns where it was awaited (`--edit` writes a drag of a
    /// panel made by a helper scene at that call). Other awaitables pass through as they are.
    template <typename A>
    A&& await_transform(A&& awaitable, std::source_location where = std::source_location::current()) noexcept {
        if constexpr (IsScene<std::remove_cvref_t<A>>::value) awaitable.handle().promise().awaitedAt = where;
        return std::forward<A>(awaitable);
    }
};

template <typename T>
struct PromiseValue : PromiseBase {
    AOptional<T> value;
    template <typename U = T>
    void return_value(U&& v) {
        value.emplace(std::forward<U>(v));
    }
    T take() { return std::move(*value); }
};

template <>
struct PromiseValue<void> : PromiseBase {
    void return_void() noexcept {}
    void take() {}
};

}   // namespace detail

/**
 * @brief A piece of story: a lazy coroutine that returns `T` (an event token) to the scene that awaits it.
 * @details
 * ```cpp
 * kn::Scene<Act1Result> act1(Prologue p) {
 *     co_await kuni("…мяу?");
 *     auto night = co_await choice<Night1>({ ... });
 *     co_return Act1Result { .night = night };
 * }
 * Act1Result r = co_await act1(p);
 * ```
 * Always `co_await` a scene right where it is created: arguments taken by reference must outlive it. A lambda that
 * returns a scene must not be a coroutine itself (its captures would dangle); let it *call* a scene function instead.
 */
template <typename T = void>
class [[nodiscard]] Scene {
public:
    struct promise_type : detail::PromiseValue<T> {
        Scene get_return_object() { return Scene { std::coroutine_handle<promise_type>::from_promise(*this) }; }
    };
    using Handle = std::coroutine_handle<promise_type>;

    Scene(Scene&& o) noexcept : mHandle(std::exchange(o.mHandle, {})) {}
    Scene& operator=(Scene&& o) noexcept {
        if (this != &o) {
            reset();
            mHandle = std::exchange(o.mHandle, {});
        }
        return *this;
    }
    Scene(const Scene&) = delete;
    ~Scene() { reset(); }

    // awaitable from another scene
    bool await_ready() const noexcept { return false; }
    std::coroutine_handle<> await_suspend(std::coroutine_handle<> caller) noexcept {
        auto& promise = mHandle.promise();
        promise.continuation = caller;
        promise.parent = std::exchange(detail::gRunning, &promise);
        return mHandle;
    }
    T await_resume() {
        if (auto e = mHandle.promise().exception) std::rethrow_exception(e);
        return mHandle.promise().take();
    }

    /// The frame the author set in `--edit` for a panel of this scene, where the scene computes it from its arguments:
    /// `co_await publish({ .rect = r }).retouch({ .focus = Point { 0.45f, 0.33f }, .zoom = 4.8f });`. `--edit` writes it.
    Scene&& retouch(Retouch r, std::source_location where = std::source_location::current()) && {
        mHandle.promise().retouches.push_back({ std::move(r), where });
        return std::move(*this);
    }

    /// For the Director: root handle.
    [[nodiscard]] Handle handle() const noexcept { return mHandle; }

private:
    Handle mHandle;
    explicit Scene(Handle h) : mHandle(h) {}
    void reset() {
        if (mHandle) mHandle.destroy();
        mHandle = {};
    }
};

}   // namespace kn
