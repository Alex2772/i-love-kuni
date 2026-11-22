#pragma once

#include <coroutine>
#include <exception>
#include <AUI/Common/AOptional.h>
#include <utility>

namespace kn {

namespace detail {

struct PromiseBase {
    std::coroutine_handle<> continuation = std::noop_coroutine();
    std::exception_ptr exception;

    std::suspend_always initial_suspend() noexcept { return {}; }

    struct FinalAwaiter {
        bool await_ready() noexcept { return false; }
        template <typename P>
        std::coroutine_handle<> await_suspend(std::coroutine_handle<P> h) noexcept {
            return h.promise().continuation;   // symmetric transfer back to the awaiting scene
        }
        void await_resume() noexcept {}
    };
    FinalAwaiter final_suspend() noexcept { return {}; }

    void unhandled_exception() noexcept { exception = std::current_exception(); }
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
        mHandle.promise().continuation = caller;
        return mHandle;
    }
    T await_resume() {
        if (auto e = mHandle.promise().exception) std::rethrow_exception(e);
        return mHandle.promise().take();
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
