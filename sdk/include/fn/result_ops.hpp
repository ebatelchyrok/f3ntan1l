#pragma once

// Monadic + co_await extensions over fn/result_core.hpp (SAM-103 split).
// Include this header (or dota/omni.hpp) for Result coroutines and
// Map/MapErr/AndThen/OrElse/Tap/TapErr; the base header stays lean.

#include "fn/result_core.hpp"

namespace fn {
namespace detail {
    template <typename T, typename E, typename PromiseT>
    struct ResAwaitConst {
        const Result<T, E>& res;
        PromiseT&           promise;

        bool await_ready() const noexcept { return res.IsOk(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetErr(res.Error());
        }
        decltype(auto) await_resume() const noexcept {
            if constexpr (!std::is_void_v<T>) {
                return res.Value();
            }
        }
    };

    template <typename T, typename E, typename PromiseT>
    struct ResAwaitMut {
        Result<T, E>& res;
        PromiseT&     promise;

        bool await_ready() const noexcept { return res.IsOk(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetErr(res.Error());
        }
        decltype(auto) await_resume() noexcept {
            if constexpr (!std::is_void_v<T>) {
                return res.Value();
            }
        }
    };

    template <typename T, typename E, typename PromiseT>
    struct ResAwaitMove {
        Result<T, E>&& res;
        PromiseT&      promise;

        bool await_ready() const noexcept { return res.IsOk(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetErr(std::move(res.Error()));
        }
        auto await_resume() noexcept(
            std::is_void_v<T> || std::is_nothrow_move_constructible_v<T>) {
            if constexpr (!std::is_void_v<T>) {
                return std::move(res.Value());
            }
        }
    };

    template <typename U, typename PromiseT>
    struct OptToResAwaitConst {
        const Option<U>& opt;
        PromiseT&        promise;

        bool await_ready() const noexcept { return opt.HasValue(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetDefaultErr();
        }
        const U& await_resume() const noexcept { return *opt; }
    };

    template <typename U, typename PromiseT>
    struct OptToResAwaitMut {
        Option<U>& opt;
        PromiseT&  promise;

        bool await_ready() const noexcept { return opt.HasValue(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetDefaultErr();
        }
        U& await_resume() noexcept { return *opt; }
    };

    template <typename U, typename PromiseT>
    struct OptToResAwaitMove {
        Option<U>&& opt;
        PromiseT&   promise;

        bool await_ready() const noexcept { return opt.HasValue(); }
        void await_suspend(std::coroutine_handle<>) const noexcept {
            promise.SetDefaultErr();
        }
        U await_resume() noexcept(std::is_nothrow_move_constructible_v<U>) {
            return std::move(*opt);
        }
    };

    template <typename EArg, typename PromiseT>
    struct ErrValueAwaiter {
        EArg      err;
        PromiseT& promise;

        bool await_ready() const noexcept { return false; }
        void await_suspend(std::coroutine_handle<>) noexcept {
            promise.SetErr(std::forward<EArg>(err));
        }
        void await_resume() const noexcept {}
    };

    template <typename ResT, typename E, bool HasDefaultErr, bool HasCstrErr>
    struct ResAllocFailureBase {};

    template <typename ResT, typename E, bool HasCstrErr>
    struct ResAllocFailureBase<ResT, E, true, HasCstrErr> {
        static ResT get_return_object_on_allocation_failure() noexcept {
            if constexpr ((std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) && HasCstrErr) {
                return ResT::MakeErr(E("coroutine oom"));
            } else {
                return ResT::MakeErr(E{});
            }
        }
    };

    template <typename ResT, typename E>
    struct ResAllocFailureBase<ResT, E, false, true> {
        static ResT get_return_object_on_allocation_failure() noexcept {
            return ResT::MakeErr(E("coroutine oom"));
        }
    };
} // namespace detail

template <typename T, typename E>
struct Result<T, E>::CoroCarrier {
    std::coroutine_handle<promise_type> h{};
    operator Result() && noexcept { return Result::FromCoro(h); }
    operator Result() const& noexcept { return Result::FromCoro(h); }
};

template <typename T, typename E>
struct Result<T, E>::promise_type : detail::ResAllocFailureBase<
                                        Result<T, E>,
                                        E,
                                        std::is_default_constructible_v<E>,
                                        std::is_constructible_v<E, const char*>> {
    static constexpr bool kHasOomFallback =
        std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>;
    enum class State : uint8_t { Unsettled = 0, Ok = 1, Err = 2 };
    static constexpr size_t kPAlign = alignof(T) > alignof(E) ? alignof(T) : alignof(E);
    static constexpr size_t kPSize  = sizeof(T) > sizeof(E) ? sizeof(T) : sizeof(E);
    alignas(kPAlign) uint8_t pbuf_[kPSize]{};
    State state_ = State::Unsettled;

    T* PVal() noexcept { return reinterpret_cast<T*>(pbuf_); }
    E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }

    constexpr promise_type() noexcept = default;
    ~promise_type() noexcept {
        if (state_ == State::Ok) PVal()->~T();
        else if (state_ == State::Err) PErr()->~E();
    }

    template <typename ErrArg>
    void SetErr(ErrArg&& e) noexcept {
        if (state_ == State::Ok) PVal()->~T();
        else if (state_ == State::Err) PErr()->~E();
        ::new (pbuf_) E(std::forward<ErrArg>(e));
        state_ = State::Err;
    }

    void SetDefaultErr() noexcept {
        if (state_ == State::Ok) PVal()->~T();
        else if (state_ == State::Err) PErr()->~E();
        if constexpr (std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) {
            ::new (pbuf_) E("empty option");
        } else if constexpr (std::is_default_constructible_v<E>) {
            ::new (pbuf_) E{};
        } else {
            ::new (pbuf_) E("empty option");
        }
        state_ = State::Err;
    }

    static void* operator new(std::size_t sz) noexcept {
        return detail::CoroFrameAlloc(sz, alignof(std::max_align_t), !kHasOomFallback);
    }
    static void* operator new(std::size_t sz, std::align_val_t al) noexcept {
        return detail::CoroFrameAlloc(sz, static_cast<size_t>(al), !kHasOomFallback);
    }
    static void operator delete(void* p, std::size_t sz) noexcept {
        detail::CoroFrameFree(p, sz, alignof(std::max_align_t));
    }
    static void operator delete(void* p, std::size_t sz, std::align_val_t al) noexcept {
        detail::CoroFrameFree(p, sz, static_cast<size_t>(al));
    }

    CoroCarrier get_return_object() noexcept {
        return CoroCarrier{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }

    void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        ::new (pbuf_) T(std::move(v));
        state_ = State::Ok;
    }
    void return_value(Result r) noexcept(
        std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>) {
        if (r.ok_) {
            ::new (pbuf_) T(std::move(*r.ValPtr()));
            state_ = State::Ok;
        } else {
            ::new (pbuf_) E(std::move(*r.ErrPtr()));
            state_ = State::Err;
        }
    }
    template <typename U>
    requires std::is_constructible_v<T, U&&>
    void return_value(OkValue<U>&& ok) noexcept(std::is_nothrow_constructible_v<T, U&&>) {
        ::new (pbuf_) T(std::move(ok.value));
        state_ = State::Ok;
    }
    template <typename U>
    requires std::is_constructible_v<T, const U&>
    void return_value(const OkValue<U>& ok) noexcept(std::is_nothrow_constructible_v<T, const U&>) {
        ::new (pbuf_) T(ok.value);
        state_ = State::Ok;
    }
    template <typename G>
    requires std::is_constructible_v<E, G&&>
    void return_value(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>) {
        ::new (pbuf_) E(std::move(err.error));
        state_ = State::Err;
    }
    template <typename G>
    requires std::is_constructible_v<E, const G&>
    void return_value(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>) {
        ::new (pbuf_) E(err.error);
        state_ = State::Err;
    }
    void unhandled_exception() noexcept {}

    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
        return {r, *this};
    }
    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
        return {r, *this};
    }
    template <typename U, typename E2>
    requires std::is_constructible_v<E, E2&&>
    detail::ResAwaitMove<U, E2, promise_type> await_transform(Result<U, E2>&& r) noexcept {
        return {std::move(r), *this};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptToResAwaitConst<U, promise_type> await_transform(const Option<U>& o) noexcept {
        return {o, *this};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptToResAwaitMut<U, promise_type> await_transform(Option<U>& o) noexcept {
        return {o, *this};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptToResAwaitMove<U, promise_type> await_transform(Option<U>&& o) noexcept {
        return {std::move(o), *this};
    }
    template <typename G>
    requires std::is_constructible_v<E, const G&>
    detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
        return {e.error, *this};
    }
    template <typename G>
    requires std::is_constructible_v<E, G&&>
    detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
        return {std::move(e.error), *this};
    }
    template <typename A>
    requires (!detail::IsFnOption<std::remove_cvref_t<A>>::value &&
              !detail::IsFnResult<std::remove_cvref_t<A>>::value &&
              !detail::IsFnErrValue<std::remove_cvref_t<A>>::value)
    decltype(auto) await_transform(A&& a) noexcept {
        return std::forward<A>(a);
    }
};

template <typename T, typename E>
__declspec(noinline) Result<T, E> Result<T, E>::FromCoro(
    std::coroutine_handle<promise_type> h) noexcept {
    if (!h) {
        if constexpr ((std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) &&
                      std::is_constructible_v<E, const char*>) {
            return Result::MakeErr(E("coroutine oom"));
        } else if constexpr (std::is_default_constructible_v<E>) {
            return Result::MakeErr(E{});
        } else if constexpr (std::is_constructible_v<E, const char*>) {
            return Result::MakeErr(E("coroutine oom"));
        } else {
            detail::PanicAbort("Null Result coroutine handle", __FILE__, __LINE__);
        }
    }
    h.resume();
    auto& p = h.promise();
    if (p.state_ == promise_type::State::Ok) {
        Result out = Result::MakeOk(std::move(*p.PVal()));
        h.destroy();
        return out;
    }
    if (p.state_ == promise_type::State::Err) {
        Result out = Result::MakeErr(std::move(*p.PErr()));
        h.destroy();
        return out;
    }
    h.destroy();
    if constexpr (std::is_default_constructible_v<E>) {
        return Result::MakeErr(E{});
    } else if constexpr (std::is_constructible_v<E, const char*>) {
        return Result::MakeErr(E("unsettled coroutine"));
    } else {
        detail::PanicAbort("Unsettled Result coroutine", __FILE__, __LINE__);
    }
}

template <typename T, typename E>
struct Result<T, E>::OptionBridgeConstAwaiter {
    const Result& res;
    bool await_ready() const noexcept { return res.ok_; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    const T& await_resume() const noexcept { return *res.ValPtr(); }
};

template <typename T, typename E>
struct Result<T, E>::OptionBridgeMutAwaiter {
    Result& res;
    bool await_ready() const noexcept { return res.ok_; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    T& await_resume() noexcept { return *res.ValPtr(); }
};

template <typename T, typename E>
struct Result<T, E>::OptionBridgeMoveAwaiter {
    Result&& res;
    bool await_ready() const noexcept { return res.ok_; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    T await_resume() noexcept { return std::move(*res.ValPtr()); }
};

template <typename T, typename E>
typename Result<T, E>::OptionBridgeConstAwaiter Result<T, E>::operator co_await() const& noexcept {
    return OptionBridgeConstAwaiter{*this};
}

template <typename T, typename E>
typename Result<T, E>::OptionBridgeMutAwaiter Result<T, E>::operator co_await() & noexcept {
    return OptionBridgeMutAwaiter{*this};
}

template <typename T, typename E>
typename Result<T, E>::OptionBridgeMoveAwaiter Result<T, E>::operator co_await() && noexcept {
    return OptionBridgeMoveAwaiter{std::move(*this)};
}

template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::Map(FnT&& fn) const& {
    using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>;
    if constexpr (std::is_void_v<Ret>) {
        if (ok_) { fn(*ValPtr()); return Result<void, E>::MakeOk(); }
        return Result<void, E>::MakeErr(*ErrPtr());
    } else {
        if (ok_) return Result<Ret, E>::MakeOk(fn(*ValPtr()));
        return Result<Ret, E>::MakeErr(*ErrPtr());
    }
}

template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::Map(FnT&& fn) && {
    using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>;
    if constexpr (std::is_void_v<Ret>) {
        if (ok_) { fn(std::move(*ValPtr())); return Result<void, E>::MakeOk(); }
        return Result<void, E>::MakeErr(std::move(*ErrPtr()));
    } else {
        if (ok_) return Result<Ret, E>::MakeOk(fn(std::move(*ValPtr())));
        return Result<Ret, E>::MakeErr(std::move(*ErrPtr()));
    }
}

template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::MapErr(FnT&& fn) const& {
    using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
    if (ok_) return Result<T, E2>::MakeOk(*ValPtr());
    return Result<T, E2>::MakeErr(fn(*ErrPtr()));
}

template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::MapErr(FnT&& fn) && {
    using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
    if (ok_) return Result<T, E2>::MakeOk(std::move(*ValPtr()));
    return Result<T, E2>::MakeErr(fn(std::move(*ErrPtr())));
}

template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::AndThen(FnT&& fn) const& {
    using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>;
    if (ok_) return fn(*ValPtr());
    return Ret::MakeErr(*ErrPtr());
}

template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::AndThen(FnT&& fn) && {
    using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>;
    if (ok_) return fn(std::move(*ValPtr()));
    return Ret::MakeErr(std::move(*ErrPtr()));
}

template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::OrElse(FnT&& fn) const& {
    if constexpr (std::is_invocable_v<FnT, const E&>) {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
        if (ok_) return Ret::MakeOk(*ValPtr());
        return fn(*ErrPtr());
    } else {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return Ret::MakeOk(*ValPtr());
        return fn();
    }
}

template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::OrElse(FnT&& fn) && {
    if constexpr (std::is_invocable_v<FnT, E&&>) {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
        if (ok_) return Ret::MakeOk(std::move(*ValPtr()));
        return fn(std::move(*ErrPtr()));
    } else {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return Ret::MakeOk(std::move(*ValPtr()));
        return fn();
    }
}

template <typename T, typename E>
template <typename FnT>
const Result<T, E>& Result<T, E>::Tap(FnT&& fn) const& noexcept(
    std::is_nothrow_invocable_v<FnT, const T&>) {
    if (ok_) fn(*ValPtr());
    return *this;
}

template <typename T, typename E>
template <typename FnT>
Result<T, E>&& Result<T, E>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
    if (ok_) fn(*ValPtr());
    return std::move(*this);
}

template <typename T, typename E>
template <typename FnT>
const Result<T, E>& Result<T, E>::TapErr(FnT&& fn) const& noexcept(
    std::is_nothrow_invocable_v<FnT, const E&>) {
    if (!ok_) fn(*ErrPtr());
    return *this;
}

template <typename T, typename E>
template <typename FnT>
Result<T, E>&& Result<T, E>::TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
    if (!ok_) fn(*ErrPtr());
    return std::move(*this);
}

template <typename E>
struct Result<void, E>::CoroCarrier {
    std::coroutine_handle<promise_type> h{};
    operator Result() && noexcept { return Result::FromCoro(h); }
    operator Result() const& noexcept { return Result::FromCoro(h); }
};

template <typename E>
struct Result<void, E>::promise_type : detail::ResAllocFailureBase<
                                           Result<void, E>,
                                           E,
                                           std::is_default_constructible_v<E>,
                                           std::is_constructible_v<E, const char*>> {
    static constexpr bool kHasOomFallback =
        std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>;
    enum class State : uint8_t { Unsettled = 0, Ok = 1, Err = 2 };
    alignas(E) uint8_t pbuf_[sizeof(E)]{};
    State state_ = State::Unsettled;

    E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }

    constexpr promise_type() noexcept = default;
    ~promise_type() noexcept {
        if (state_ == State::Err) PErr()->~E();
    }

    template <typename ErrArg>
    void SetErr(ErrArg&& e) noexcept {
        if (state_ == State::Err) PErr()->~E();
        ::new (pbuf_) E(std::forward<ErrArg>(e));
        state_ = State::Err;
    }

    void SetDefaultErr() noexcept {
        if (state_ == State::Err) PErr()->~E();
        if constexpr (std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) {
            ::new (pbuf_) E("empty option");
        } else if constexpr (std::is_default_constructible_v<E>) {
            ::new (pbuf_) E{};
        } else {
            ::new (pbuf_) E("empty option");
        }
        state_ = State::Err;
    }

    static void* operator new(std::size_t sz) noexcept {
        return detail::CoroFrameAlloc(sz, alignof(std::max_align_t), !kHasOomFallback);
    }
    static void* operator new(std::size_t sz, std::align_val_t al) noexcept {
        return detail::CoroFrameAlloc(sz, static_cast<size_t>(al), !kHasOomFallback);
    }
    static void operator delete(void* p, std::size_t sz) noexcept {
        detail::CoroFrameFree(p, sz, alignof(std::max_align_t));
    }
    static void operator delete(void* p, std::size_t sz, std::align_val_t al) noexcept {
        detail::CoroFrameFree(p, sz, static_cast<size_t>(al));
    }

    CoroCarrier get_return_object() noexcept {
        return CoroCarrier{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() noexcept { state_ = State::Ok; }
    void unhandled_exception() noexcept {}

    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
        return {r, *this};
    }
    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
        return {r, *this};
    }
    template <typename U, typename E2>
    requires std::is_constructible_v<E, E2&&>
    detail::ResAwaitMove<U, E2, promise_type> await_transform(Result<U, E2>&& r) noexcept {
        return {std::move(r), *this};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptToResAwaitConst<U, promise_type> await_transform(const Option<U>& o) noexcept {
        return {o, *this};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptToResAwaitMut<U, promise_type> await_transform(Option<U>& o) noexcept {
        return {o, *this};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptToResAwaitMove<U, promise_type> await_transform(Option<U>&& o) noexcept {
        return {std::move(o), *this};
    }
    template <typename G>
    requires std::is_constructible_v<E, const G&>
    detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
        return {e.error, *this};
    }
    template <typename G>
    requires std::is_constructible_v<E, G&&>
    detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
        return {std::move(e.error), *this};
    }
    template <typename A>
    requires (!detail::IsFnOption<std::remove_cvref_t<A>>::value &&
              !detail::IsFnResult<std::remove_cvref_t<A>>::value &&
              !detail::IsFnErrValue<std::remove_cvref_t<A>>::value)
    decltype(auto) await_transform(A&& a) noexcept {
        return std::forward<A>(a);
    }
};

template <typename E>
__declspec(noinline) Result<void, E> Result<void, E>::FromCoro(
    std::coroutine_handle<promise_type> h) noexcept {
    if (!h) {
        if constexpr ((std::is_same_v<E, std::string_view> || std::is_same_v<E, const char*>) &&
                      std::is_constructible_v<E, const char*>) {
            return Result::MakeErr(E("coroutine oom"));
        } else if constexpr (std::is_default_constructible_v<E>) {
            return Result::MakeErr(E{});
        } else if constexpr (std::is_constructible_v<E, const char*>) {
            return Result::MakeErr(E("coroutine oom"));
        } else {
            detail::PanicAbort("Null Result coroutine handle", __FILE__, __LINE__);
        }
    }
    h.resume();
    auto& p = h.promise();
    if (p.state_ == promise_type::State::Ok || p.state_ == promise_type::State::Unsettled) {
        h.destroy();
        return Result::MakeOk();
    }
    Result out = Result::MakeErr(std::move(*p.PErr()));
    h.destroy();
    return out;
}

template <typename E>
struct Result<void, E>::OptionBridgeAwaiter {
    const Result& res;
    bool await_ready() const noexcept { return res.ok_; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    void await_resume() const noexcept {}
};

template <typename E>
typename Result<void, E>::OptionBridgeAwaiter Result<void, E>::operator co_await() const noexcept {
    return OptionBridgeAwaiter{*this};
}

// Result<void,E> monadic bodies (SAM-103: declarations in fn/result_core.hpp).
template <typename E>
template <typename FnT>
auto Result<void, E>::Map(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if constexpr (std::is_void_v<Ret>) {
            if (ok_) { fn(); return Result<void, E>::MakeOk(); }
            return Result<void, E>::MakeErr(*ErrPtr());
        } else {
            if (ok_) return Result<Ret, E>::MakeOk(fn());
            return Result<Ret, E>::MakeErr(*ErrPtr());
        }
    }

template <typename E>
template <typename FnT>
auto Result<void, E>::Map(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if constexpr (std::is_void_v<Ret>) {
            if (ok_) { fn(); return Result<void, E>::MakeOk(); }
            return Result<void, E>::MakeErr(std::move(*ErrPtr()));
        } else {
            if (ok_) return Result<Ret, E>::MakeOk(fn());
            return Result<Ret, E>::MakeErr(std::move(*ErrPtr()));
        }
    }

template <typename E>
template <typename FnT>
auto Result<void, E>::MapErr(FnT&& fn) const& {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
        if (ok_) return Result<void, E2>::MakeOk();
        return Result<void, E2>::MakeErr(fn(*ErrPtr()));
    }

template <typename E>
template <typename FnT>
auto Result<void, E>::MapErr(FnT&& fn) && {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
        if (ok_) return Result<void, E2>::MakeOk();
        return Result<void, E2>::MakeErr(fn(std::move(*ErrPtr())));
    }

template <typename E>
template <typename FnT>
auto Result<void, E>::AndThen(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return fn();
        return Ret::MakeErr(*ErrPtr());
    }

template <typename E>
template <typename FnT>
auto Result<void, E>::AndThen(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return fn();
        return Ret::MakeErr(std::move(*ErrPtr()));
    }

template <typename E>
template <typename FnT>
auto Result<void, E>::OrElse(FnT&& fn) const& {
        if constexpr (std::is_invocable_v<FnT, const E&>) {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
            if (ok_) return Ret::MakeOk();
            return fn(*ErrPtr());
        } else {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
            if (ok_) return Ret::MakeOk();
            return fn();
        }
    }

template <typename E>
template <typename FnT>
auto Result<void, E>::OrElse(FnT&& fn) && {
        if constexpr (std::is_invocable_v<FnT, E&&>) {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
            if (ok_) return Ret::MakeOk();
            return fn(std::move(*ErrPtr()));
        } else {
            using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
            if (ok_) return Ret::MakeOk();
            return fn();
        }
    }

template <typename E>
template <typename FnT>
const Result<void, E>& Result<void, E>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>) {
        if (ok_) fn();
        return *this;
    }

template <typename E>
template <typename FnT>
Result<void, E>&& Result<void, E>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>) {
        if (ok_) fn();
        return std::move(*this);
    }

template <typename E>
template <typename FnT>
const Result<void, E>& Result<void, E>::TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
        if (!ok_) fn(*ErrPtr());
        return *this;
    }

template <typename E>
template <typename FnT>
Result<void, E>&& Result<void, E>::TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
        if (!ok_) fn(*ErrPtr());
        return std::move(*this);
    }

} // namespace fn
