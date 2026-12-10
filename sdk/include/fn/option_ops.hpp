#pragma once

// Monadic + co_await extensions over fn/option.hpp (SAM-103 diet: untiered,
// like fn/variant.hpp — include explicitly; fn/option.hpp stays the T0 base).
// Including this header changes nothing for TUs that use only the base API.

#include "fn/option.hpp"

namespace fn {

template <typename T>
struct Option<T>::CoroCarrier {
    std::coroutine_handle<promise_type> h{};
    operator Option() && noexcept { return Option::FromCoro(h); }
    operator Option() const& noexcept { return Option::FromCoro(h); }
};

template <typename T>
struct Option<T>::promise_type {
    Option result{};

    static void* operator new(std::size_t sz) noexcept {
        return detail::CoroFrameAlloc(sz, alignof(std::max_align_t), false);
    }
    static void* operator new(std::size_t sz, std::align_val_t al) noexcept {
        return detail::CoroFrameAlloc(sz, static_cast<size_t>(al), false);
    }
    static void operator delete(void* p, std::size_t sz) noexcept {
        detail::CoroFrameFree(p, sz, alignof(std::max_align_t));
    }
    static void operator delete(void* p, std::size_t sz, std::align_val_t al) noexcept {
        detail::CoroFrameFree(p, sz, static_cast<size_t>(al));
    }
    static Option get_return_object_on_allocation_failure() noexcept {
        return {};
    }

    CoroCarrier get_return_object() noexcept {
        return CoroCarrier{std::coroutine_handle<promise_type>::from_promise(*this)};
    }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }

    void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        result = Option(std::move(v));
    }
    void return_value(Option o) noexcept(std::is_nothrow_move_constructible_v<T>) {
        result = std::move(o);
    }
    void return_value(std::nullopt_t) noexcept {
        result.Reset();
    }
    void unhandled_exception() noexcept {}
};

template <typename T>
__declspec(noinline) Option<T> Option<T>::FromCoro(std::coroutine_handle<promise_type> h) noexcept {
    if (!h) return {};
    h.resume();
    Option out = std::move(h.promise().result);
    h.destroy();
    return out;
}

template <typename T>
struct Option<T>::ConstAwaiter {
    const Option& opt;
    bool await_ready() const noexcept { return opt.has_; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    const T& await_resume() const noexcept { return *opt.Ptr(); }
};

template <typename T>
struct Option<T>::MutAwaiter {
    Option& opt;
    bool await_ready() const noexcept { return opt.has_; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    T& await_resume() noexcept { return *opt.Ptr(); }
};

template <typename T>
struct Option<T>::MoveAwaiter {
    Option&& opt;
    bool await_ready() const noexcept { return opt.has_; }
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    T await_resume() noexcept(std::is_nothrow_move_constructible_v<T>) {
        return std::move(*opt.Ptr());
    }
};

template <typename T>
auto Option<T>::operator co_await() const& noexcept -> ConstAwaiter {
    return ConstAwaiter{*this};
}

template <typename T>
auto Option<T>::operator co_await() & noexcept -> MutAwaiter {
    return MutAwaiter{*this};
}

template <typename T>
auto Option<T>::operator co_await() && noexcept -> MoveAwaiter {
    return MoveAwaiter{std::move(*this)};
}

template <typename T>
template <typename Pred>
Option<T> Option<T>::Filter(Pred&& pred) const& {
    if (has_ && pred(*Ptr())) return *Ptr();
    return {};
}

template <typename T>
template <typename Pred>
Option<T> Option<T>::Filter(Pred&& pred) && {
    if (has_ && pred(*Ptr())) return std::move(*Ptr());
    return {};
}

template <typename T>
template <typename FnT>
auto Option<T>::Map(FnT&& fn) const& -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>> {
    if (has_) return fn(*Ptr());
    return {};
}

template <typename T>
template <typename FnT>
auto Option<T>::Map(FnT&& fn) && -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>> {
    if (has_) return fn(std::move(*Ptr()));
    return {};
}

template <typename T>
template <typename FnT>
auto Option<T>::AndThen(FnT&& fn) const& noexcept(
    std::is_nothrow_invocable_v<FnT, const T&> &&
    detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>>::kNothrow) {
    using RawRet = std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>;
    if constexpr (std::is_void_v<RawRet>) {
        if (has_) fn(*Ptr());
    } else if constexpr (detail::IsStdOptional<RawRet>::value) {
        using OutOpt = Option<typename RawRet::value_type>;
        if (has_) return OutOpt(fn(*Ptr()));
        return OutOpt{};
    } else {
        if (has_) return fn(*Ptr());
        return RawRet{};
    }
}

template <typename T>
template <typename FnT>
auto Option<T>::AndThen(FnT&& fn) && noexcept(
    std::is_nothrow_invocable_v<FnT, T&&> &&
    detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>>::kNothrow) {
    using RawRet = std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>;
    if constexpr (std::is_void_v<RawRet>) {
        if (has_) fn(std::move(*Ptr()));
    } else if constexpr (detail::IsStdOptional<RawRet>::value) {
        using OutOpt = Option<typename RawRet::value_type>;
        if (has_) return OutOpt(fn(std::move(*Ptr())));
        return OutOpt{};
    } else {
        if (has_) return fn(std::move(*Ptr()));
        return RawRet{};
    }
}

template <typename T>
template <typename FnT>
Option<T> Option<T>::OrElse(FnT&& fn) const& noexcept(
    std::is_nothrow_copy_constructible_v<T> &&
    std::is_nothrow_invocable_v<FnT> &&
    (std::is_void_v<std::invoke_result_t<FnT>> ||
     std::is_nothrow_constructible_v<Option, std::invoke_result_t<FnT>>)) {
    if (has_) return *this;
    using Ret = std::invoke_result_t<FnT>;
    if constexpr (std::is_void_v<Ret>) {
        fn();
        return {};
    } else {
        return fn();
    }
}

template <typename T>
template <typename FnT>
Option<T> Option<T>::OrElse(FnT&& fn) && noexcept(
    std::is_nothrow_move_constructible_v<T> &&
    std::is_nothrow_invocable_v<FnT> &&
    (std::is_void_v<std::invoke_result_t<FnT>> ||
     std::is_nothrow_constructible_v<Option, std::invoke_result_t<FnT>>)) {
    if (has_) return std::move(*this);
    using Ret = std::invoke_result_t<FnT>;
    if constexpr (std::is_void_v<Ret>) {
        fn();
        return {};
    } else {
        return fn();
    }
}

template <typename T>
template <typename FnT>
const Option<T>& Option<T>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
    if (has_) fn(*Ptr());
    return *this;
}

template <typename T>
template <typename FnT>
Option<T>&& Option<T>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
    if (has_) fn(*Ptr());
    return std::move(*this);
}

} // namespace fn
