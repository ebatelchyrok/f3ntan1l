#pragma once

// Monadic + co_await extensions over fn/result_core.hpp (SAM-103 split).
// Include this header (or dota/omni.hpp) for Result coroutines and
// Map/MapErr/AndThen/OrElse/Tap/TapErr; the base header stays lean.

#include "fn/error_traits.hpp"
#include "fn/fault.hpp"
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

    // Named early-exit adapters (SAM-184): same shape as ResAwait*/OptToResAwait*
    // plus a TraceErr(loc) after the error lands in the promise (a no-op
    // unless E is fn::Fault, where loc extends the async trace).
    template <typename U, typename E2, typename PromiseT>
    struct ResTryAwaitConst : ResAwaitConst<U, E2, PromiseT> {
        std::source_location loc{};
        void await_suspend(std::coroutine_handle<>) const noexcept {
            ResAwaitConst<U, E2, PromiseT>::await_suspend({});
            this->promise.TraceErr(loc);
        }
    };
    template <typename U, typename E2, typename PromiseT>
    struct ResTryAwaitMut : ResAwaitMut<U, E2, PromiseT> {
        std::source_location loc{};
        void await_suspend(std::coroutine_handle<>) const noexcept {
            ResAwaitMut<U, E2, PromiseT>::await_suspend({});
            this->promise.TraceErr(loc);
        }
    };
    template <typename U, typename E2, typename PromiseT>
    struct ResTryAwaitMove : ResAwaitMove<U, E2, PromiseT> {
        std::source_location loc{};
        void await_suspend(std::coroutine_handle<>) const noexcept {
            ResAwaitMove<U, E2, PromiseT>::await_suspend({});
            this->promise.TraceErr(loc);
        }
    };
    template <typename U, typename PromiseT>
    struct OptTryAwaitConst : OptToResAwaitConst<U, PromiseT> {
        std::source_location loc{};
        void await_suspend(std::coroutine_handle<>) const noexcept {
            OptToResAwaitConst<U, PromiseT>::await_suspend({});
            this->promise.TraceErr(loc);
        }
    };
    template <typename U, typename PromiseT>
    struct OptTryAwaitMut : OptToResAwaitMut<U, PromiseT> {
        std::source_location loc{};
        void await_suspend(std::coroutine_handle<>) const noexcept {
            OptToResAwaitMut<U, PromiseT>::await_suspend({});
            this->promise.TraceErr(loc);
        }
    };
    template <typename U, typename PromiseT>
    struct OptTryAwaitMove : OptToResAwaitMove<U, PromiseT> {
        std::source_location loc{};
        void await_suspend(std::coroutine_handle<>) const noexcept {
            OptToResAwaitMove<U, PromiseT>::await_suspend({});
            this->promise.TraceErr(loc);
        }
    };

    // Frame-OOM error: ErrorTraits wins, legacy E{} / E("coroutine oom") otherwise.
    template <typename E>
    inline constexpr bool kResOomFallback =
        HasErrorTraits<E> || std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>;

    template <typename E>
    E ResOomError() noexcept {
        if constexpr (HasErrorTraits<E>) {
            return ErrorTraits<E>::OutOfMemory();
        } else if constexpr (std::is_default_constructible_v<E>) {
            return E{};
        } else {
            return E("coroutine oom");
        }
    }

    template <typename E>
    E ResEmptyOptionError() noexcept {
        static_assert(HasErrorTraits<E>,
                      "co_await on fn::Option inside a Result<T, E> coroutine needs a "
                      "fn::ErrorTraits<E> specialization (EmptyOption/OutOfMemory); see fn/error_traits.hpp");
        return ErrorTraits<E>::EmptyOption();
    }

    template <typename ResT, typename E, bool HasOomFallback>
    struct ResAllocFailureBase {};

    template <typename ResT, typename E>
    struct ResAllocFailureBase<ResT, E, true> {
        static ResT get_return_object_on_allocation_failure() noexcept {
            return ResT::MakeErr(ResOomError<E>());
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
struct Result<T, E>::promise_type : detail::ResAllocFailureBase<Result<T, E>, E, detail::kResOomFallback<E>> {
    static constexpr bool kHasOomFallback = detail::kResOomFallback<E>;
    enum class State : uint8_t { Unsettled = 0, Ok = 1, Err = 2 };
    static constexpr size_t kPAlign = alignof(T) > alignof(E) ? alignof(T) : alignof(E);
    static constexpr size_t kPSize  = sizeof(T) > sizeof(E) ? sizeof(T) : sizeof(E);
    alignas(kPAlign) uint8_t pbuf_[kPSize]{};
    State state_ = State::Unsettled;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T* PVal() noexcept { return reinterpret_cast<T*>(pbuf_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }

    constexpr promise_type() noexcept = default;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ~promise_type() noexcept {
        if (state_ == State::Ok) PVal()->~T();
        else if (state_ == State::Err) PErr()->~E();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ErrArg>
    void SetErr(ErrArg&& e) noexcept {
        if (state_ == State::Ok) PVal()->~T();
        else if (state_ == State::Err) PErr()->~E();
        ::new (pbuf_) E(std::forward<ErrArg>(e));
        state_ = State::Err;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetDefaultErr() noexcept {
        if (state_ == State::Ok) PVal()->~T();
        else if (state_ == State::Err) PErr()->~E();
        ::new (pbuf_) E(detail::ResEmptyOptionError<E>());
        state_ = State::Err;
    }

    // What: append a Try() site to a Fault trace; no-op for other E.
    // Low-level: none (fixed array push).
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    void TraceErr(std::source_location loc) noexcept {
        if constexpr (std::is_same_v<std::remove_cvref_t<E>, Fault>) {
            if (state_ == State::Err) PErr()->TracePush(loc.file_name(), static_cast<uint32_t>(loc.line()));
        } else {
            (void)loc;
        }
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    CoroCarrier get_return_object() noexcept {
        return CoroCarrier{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::suspend_always initial_suspend() noexcept { return {}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::suspend_always final_suspend() noexcept { return {}; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        ::new (pbuf_) T(std::move(v));
        state_ = State::Ok;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U>
    requires std::is_constructible_v<T, U&&>
    void return_value(OkValue<U>&& ok) noexcept(std::is_nothrow_constructible_v<T, U&&>) {
        ::new (pbuf_) T(std::move(ok.value));
        state_ = State::Ok;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U>
    requires std::is_constructible_v<T, const U&>
    void return_value(const OkValue<U>& ok) noexcept(std::is_nothrow_constructible_v<T, const U&>) {
        ::new (pbuf_) T(ok.value);
        state_ = State::Ok;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename G>
    requires std::is_constructible_v<E, G&&>
    void return_value(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>) {
        ::new (pbuf_) E(std::move(err.error));
        state_ = State::Err;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename G>
    requires std::is_constructible_v<E, const G&>
    void return_value(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>) {
        ::new (pbuf_) E(err.error);
        state_ = State::Err;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void unhandled_exception() noexcept {}

    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
        return {r, *this};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
        return {r, *this};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename G>
    requires std::is_constructible_v<E, const G&>
    detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
        return {e.error, *this};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename G>
    requires std::is_constructible_v<E, G&&>
    detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
        return {std::move(e.error), *this};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResTryAwaitConst<U, E2, promise_type> await_transform(detail::ResTryConst<U, E2> t) noexcept {
        return {*t.r, *this, t.loc};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResTryAwaitMut<U, E2, promise_type> await_transform(detail::ResTryMut<U, E2> t) noexcept {
        return {*t.r, *this, t.loc};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U, typename E2>
    requires std::is_constructible_v<E, E2&&>
    detail::ResTryAwaitMove<U, E2, promise_type> await_transform(detail::ResTryMove<U, E2> t) noexcept {
        return {std::move(*t.r), *this, t.loc};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptTryAwaitConst<U, promise_type> await_transform(detail::OptTryConst<U> t) noexcept {
        return {*t.o, *this, t.loc};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptTryAwaitMut<U, promise_type> await_transform(detail::OptTryMut<U> t) noexcept {
        return {*t.o, *this, t.loc};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptTryAwaitMove<U, promise_type> await_transform(detail::OptTryMove<U> t) noexcept {
        return {std::move(*t.o), *this, t.loc};
    }
    // P0-11: no generic await_transform, foreign awaitables are a compile error here.
};

// What: drain a Result coroutine ramp into a value (CoroCarrier conversion).
// Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
// Cost: zero (one resume + destroy, no allocation).
// Thread: any (synchronous ramp: resumes inline on the caller thread).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — zero (one resume + destroy, no allocation).
// Source: —
// Since: —
template <typename T, typename E>
FN_NOINLINE Result<T, E> Result<T, E>::FromCoro(
    std::coroutine_handle<promise_type> h) noexcept {
    if (!h) {
        if constexpr (detail::kResOomFallback<E>) {
            return Result::MakeErr(detail::ResOomError<E>());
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
    // P0-11: Unsettled is a programming error, not E{}.
    h.destroy();
    detail::PanicAbort("Unsettled Result coroutine", __FILE__, __LINE__);
}

template <typename T, typename E>
struct Result<T, E>::OptionBridgeConstAwaiter {
    const Result& res;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return res.ok_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    const T& await_resume() const noexcept { return *res.ValPtr(); }
};

template <typename T, typename E>
struct Result<T, E>::OptionBridgeMutAwaiter {
    Result& res;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return res.ok_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    T& await_resume() noexcept { return *res.ValPtr(); }
};

template <typename T, typename E>
struct Result<T, E>::OptionBridgeMoveAwaiter {
    Result&& res;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return res.ok_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::MapErr(FnT&& fn) const& {
    using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
    if (ok_) return Result<T, E2>::MakeOk(*ValPtr());
    return Result<T, E2>::MakeErr(fn(*ErrPtr()));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::MapErr(FnT&& fn) && {
    using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
    if (ok_) return Result<T, E2>::MakeOk(std::move(*ValPtr()));
    return Result<T, E2>::MakeErr(fn(std::move(*ErrPtr())));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::AndThen(FnT&& fn) const& {
    using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>;
    if (ok_) return fn(*ValPtr());
    return Ret::MakeErr(*ErrPtr());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E>
template <typename FnT>
auto Result<T, E>::AndThen(FnT&& fn) && {
    using Ret = std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>;
    if (ok_) return fn(std::move(*ValPtr()));
    return Ret::MakeErr(std::move(*ErrPtr()));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E>
template <typename FnT>
const Result<T, E>& Result<T, E>::Tap(FnT&& fn) const& noexcept(
    std::is_nothrow_invocable_v<FnT, const T&>) {
    if (ok_) fn(*ValPtr());
    return *this;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E>
template <typename FnT>
Result<T, E>&& Result<T, E>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
    if (ok_) fn(*ValPtr());
    return std::move(*this);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E>
template <typename FnT>
const Result<T, E>& Result<T, E>::TapErr(FnT&& fn) const& noexcept(
    std::is_nothrow_invocable_v<FnT, const E&>) {
    if (!ok_) fn(*ErrPtr());
    return *this;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename E>
template <typename FnT>
Result<T, E>&& Result<T, E>::TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
    if (!ok_) fn(*ErrPtr());
    return std::move(*this);
}

// What: keep Ok only if pred holds, else Err(make_err(value)) (SAM-184).
// Low-level: none (direct call).
// Cost: one predicate + one error build on rejection.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one predicate + one error build on rejection.
// Source: —
// Since: —
template <typename T, typename E>
template <typename PredT, typename MakeErrT>
Result<T, E> Result<T, E>::Filter(PredT&& pred, MakeErrT&& make_err) const& {
    static_assert(requires(PredT& p, const T& v) {
        requires std::is_same_v<std::remove_cvref_t<decltype(p(v))>, bool>;
    }, "[SAM184-E02] Result::Filter predicate must be callable as bool(const T&)");
    static_assert(std::is_constructible_v<E, std::invoke_result_t<MakeErrT, const T&>>,
        "[SAM184-E02] Result::Filter make_err result must convert to E");
    if (!ok_) return *this;
    if (pred(*ValPtr())) return *this;
    return Result::MakeErr(make_err(*ValPtr()));
}
// What: keep Ok only if pred holds, else Err(make_err(std::move(value))) (SAM-184).
// Low-level: none (direct call). The predicate observes (const T&): it must
// not consume the value, or the returned Ok would be moved-from.
// Cost: one predicate + one error build on rejection.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: one predicate + one error build on rejection.
// Source: —
// Since: —
template <typename T, typename E>
template <typename PredT, typename MakeErrT>
Result<T, E> Result<T, E>::Filter(PredT&& pred, MakeErrT&& make_err) && {
    static_assert(requires(PredT& p, const T& v) {
        requires std::is_same_v<std::remove_cvref_t<decltype(p(v))>, bool>;
    }, "[SAM184-E02] Result::Filter predicate must be callable as bool(const T&)");
    static_assert(std::is_constructible_v<E, std::invoke_result_t<MakeErrT, T&&>>,
        "[SAM184-E02] Result::Filter make_err result must convert to E");
    if (!ok_) return std::move(*this);
    if (pred(static_cast<const T&>(*ValPtr()))) return std::move(*this);
    return Result::MakeErr(make_err(std::move(*ValPtr())));
}

// What: named early-exit point; co_await it to return the error (SAM-184).
// Low-level: promise await_transform; appends loc to a Fault trace.
// Cost: zero (one pointer + source_location).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (one pointer + source_location).
// Source: —
// Since: —
template <typename T, typename E>
detail::ResTryConst<T, E> Result<T, E>::Try(std::source_location loc) const& noexcept {
    return {this, loc};
}
// What: named early-exit point; co_await it to return the error (SAM-184).
// Low-level: promise await_transform; appends loc to a Fault trace.
// Cost: zero (one pointer + source_location).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (one pointer + source_location).
// Source: —
// Since: —
template <typename T, typename E>
detail::ResTryMut<T, E> Result<T, E>::Try(std::source_location loc) & noexcept {
    return {this, loc};
}
// What: named early-exit point; co_await it to return the error (SAM-184).
// Low-level: promise await_transform; appends loc to a Fault trace.
// Cost: zero (one pointer + source_location).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (one pointer + source_location).
// Source: —
// Since: —
template <typename T, typename E>
detail::ResTryMove<T, E> Result<T, E>::Try(std::source_location loc) && noexcept {
    return {this, loc};
}

// What: checked condition as Result<void, Fault>; Err carries the Fault.
// Low-level: none (pure value).
// Cost: zero.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero.
// Source: —
// Since: —
inline Result<void, Fault> Expect(bool cond, Fault fault) noexcept {
    return cond ? Result<void, Fault>::MakeOk() : Result<void, Fault>::MakeErr(fault);
}
// What: checked condition as Result<void, Fault>; message becomes an Assert Fault.
// Low-level: none (pure value).
// Cost: zero.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero.
// Source: —
// Since: —
inline Result<void, Fault> Expect(bool cond, const char* why,
    std::source_location loc = std::source_location::current()) noexcept {
    return cond ? Result<void, Fault>::MakeOk()
                : Result<void, Fault>::MakeErr(Fault::Make(FaultCode::Assert, why, loc));
}

template <typename E>
struct Result<void, E>::CoroCarrier {
    std::coroutine_handle<promise_type> h{};
    operator Result() && noexcept { return Result::FromCoro(h); }
    operator Result() const& noexcept { return Result::FromCoro(h); }
};

template <typename E>
struct Result<void, E>::promise_type : detail::ResAllocFailureBase<Result<void, E>, E, detail::kResOomFallback<E>> {
    static constexpr bool kHasOomFallback = detail::kResOomFallback<E>;
    enum class State : uint8_t { Unsettled = 0, Ok = 1, Err = 2 };
    alignas(E) uint8_t pbuf_[sizeof(E)]{};
    State state_ = State::Unsettled;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }

    constexpr promise_type() noexcept = default;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ~promise_type() noexcept {
        if (state_ == State::Err) PErr()->~E();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ErrArg>
    void SetErr(ErrArg&& e) noexcept {
        if (state_ == State::Err) PErr()->~E();
        ::new (pbuf_) E(std::forward<ErrArg>(e));
        state_ = State::Err;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetDefaultErr() noexcept {
        if (state_ == State::Err) PErr()->~E();
        ::new (pbuf_) E(detail::ResEmptyOptionError<E>());
        state_ = State::Err;
    }

    // What: append a Try() site to a Fault trace; no-op for other E.
    // Low-level: none (fixed array push).
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    void TraceErr(std::source_location loc) noexcept {
        if constexpr (std::is_same_v<std::remove_cvref_t<E>, Fault>) {
            if (state_ == State::Err) PErr()->TracePush(loc.file_name(), static_cast<uint32_t>(loc.line()));
        } else {
            (void)loc;
        }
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    CoroCarrier get_return_object() noexcept {
        return CoroCarrier{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::suspend_always initial_suspend() noexcept { return {}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::suspend_always final_suspend() noexcept { return {}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void return_void() noexcept { state_ = State::Ok; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void unhandled_exception() noexcept {}

    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
        return {r, *this};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
        return {r, *this};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename G>
    requires std::is_constructible_v<E, const G&>
    detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
        return {e.error, *this};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename G>
    requires std::is_constructible_v<E, G&&>
    detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
        return {std::move(e.error), *this};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResTryAwaitConst<void, E2, promise_type> await_transform(detail::ResVoidTryConst<E2> t) noexcept {
        return {*t.r, *this, t.loc};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResTryAwaitConst<U, E2, promise_type> await_transform(detail::ResTryConst<U, E2> t) noexcept {
        return {*t.r, *this, t.loc};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U, typename E2>
    requires std::is_constructible_v<E, const E2&>
    detail::ResTryAwaitMut<U, E2, promise_type> await_transform(detail::ResTryMut<U, E2> t) noexcept {
        return {*t.r, *this, t.loc};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename U, typename E2>
    requires std::is_constructible_v<E, E2&&>
    detail::ResTryAwaitMove<U, E2, promise_type> await_transform(detail::ResTryMove<U, E2> t) noexcept {
        return {std::move(*t.r), *this, t.loc};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptTryAwaitConst<U, promise_type> await_transform(detail::OptTryConst<U> t) noexcept {
        return {*t.o, *this, t.loc};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptTryAwaitMut<U, promise_type> await_transform(detail::OptTryMut<U> t) noexcept {
        return {*t.o, *this, t.loc};
    }
    template <typename U>
    requires (std::is_default_constructible_v<E> || std::is_constructible_v<E, const char*>)
    detail::OptTryAwaitMove<U, promise_type> await_transform(detail::OptTryMove<U> t) noexcept {
        return {std::move(*t.o), *this, t.loc};
    }
    // P0-11: no generic await_transform, foreign awaitables are a compile error here.
};

// What: drain a Result<void> coroutine ramp into a value (CoroCarrier conversion).
// Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
// Cost: zero (one resume + destroy, no allocation).
// Thread: any (synchronous ramp: resumes inline on the caller thread).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — zero (one resume + destroy, no allocation).
// Source: —
// Since: —
template <typename E>
FN_NOINLINE Result<void, E> Result<void, E>::FromCoro(
    std::coroutine_handle<promise_type> h) noexcept {
    if (!h) {
        if constexpr (detail::kResOomFallback<E>) {
            return Result::MakeErr(detail::ResOomError<E>());
        } else {
            detail::PanicAbort("Null Result coroutine handle", __FILE__, __LINE__);
        }
    }
    h.resume();
    auto& p = h.promise();
    if (p.state_ == promise_type::State::Ok) {
        h.destroy();
        return Result::MakeOk();
    }
    if (p.state_ == promise_type::State::Unsettled) {
        h.destroy();
        detail::PanicAbort("Unsettled Result<void> coroutine", __FILE__, __LINE__);
    }
    Result out = Result::MakeErr(std::move(*p.PErr()));
    h.destroy();
    return out;
}

template <typename E>
struct Result<void, E>::OptionBridgeAwaiter {
    const Result& res;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return res.ok_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    void await_resume() const noexcept {}
};

template <typename E>
typename Result<void, E>::OptionBridgeAwaiter Result<void, E>::operator co_await() const noexcept {
    return OptionBridgeAwaiter{*this};
}

// Result<void,E> monadic bodies (SAM-103: declarations in fn/result_core.hpp).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
template <typename FnT>
auto Result<void, E>::MapErr(FnT&& fn) const& {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
        if (ok_) return Result<void, E2>::MakeOk();
        return Result<void, E2>::MakeErr(fn(*ErrPtr()));
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
template <typename FnT>
auto Result<void, E>::MapErr(FnT&& fn) && {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
        if (ok_) return Result<void, E2>::MakeOk();
        return Result<void, E2>::MakeErr(fn(std::move(*ErrPtr())));
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
template <typename FnT>
auto Result<void, E>::AndThen(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return fn();
        return Ret::MakeErr(*ErrPtr());
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
template <typename FnT>
auto Result<void, E>::AndThen(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return fn();
        return Ret::MakeErr(std::move(*ErrPtr()));
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
template <typename FnT>
const Result<void, E>& Result<void, E>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>) {
        if (ok_) fn();
        return *this;
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
template <typename FnT>
Result<void, E>&& Result<void, E>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>) {
        if (ok_) fn();
        return std::move(*this);
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
template <typename FnT>
const Result<void, E>& Result<void, E>::TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
        if (!ok_) fn(*ErrPtr());
        return *this;
    }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
template <typename FnT>
Result<void, E>&& Result<void, E>::TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
        if (!ok_) fn(*ErrPtr());
        return std::move(*this);
    }

// What: named early-exit point; co_await it to return the error (SAM-184).
// Low-level: promise await_transform; appends loc to a Fault trace.
// Cost: zero (one pointer + source_location).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: zero (one pointer + source_location).
// Source: —
// Since: —
template <typename E>
detail::ResVoidTryConst<E> Result<void, E>::Try(std::source_location loc) const noexcept {
    return {this, loc};
}

} // namespace fn
