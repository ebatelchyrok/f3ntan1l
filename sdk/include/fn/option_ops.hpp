#pragma once

// Monadic + co_await extensions over fn/option_core.hpp (SAM-103 split).
// Included automatically at the bottom of fn/option.hpp, so the full Option
// API needs no extra include; including this header directly also works.

#include "fn/option_core.hpp"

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
#if defined(_MSC_VER)
__declspec(noinline)
#else
__attribute__((noinline))
#endif
Option<T> Option<T>::FromCoro(std::coroutine_handle<promise_type> h) noexcept {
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

// Pure C++20 aggregate Tuple (1..8 elements) so structured bindings inside coroutines
// stay member-wise and emit zero __CxxFrameHandler4 unwind tables in COFF .obj mode.
template <typename... Ts>
struct Tuple;

template <typename... Ts>
Tuple(Ts...) -> Tuple<Ts...>;

template <typename T0>
struct Tuple<T0> {
    T0 _0;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0> ToStdTuple() const& requires std::is_copy_constructible_v<T0> { return {_0}; }
    constexpr std::tuple<T0> ToStdTuple() && { return {std::move(_0)}; }
    constexpr operator std::tuple<T0>() const& requires std::is_copy_constructible_v<T0> { return ToStdTuple(); }
    constexpr operator std::tuple<T0>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1>
struct Tuple<T0, T1> {
    T0 _0; T1 _1;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1>) { return {_0, _1}; }
    constexpr std::tuple<T0, T1> ToStdTuple() && { return {std::move(_0), std::move(_1)}; }
    constexpr operator std::tuple<T0, T1>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1>) { return ToStdTuple(); }
    constexpr operator std::tuple<T0, T1>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2>
struct Tuple<T0, T1, T2> {
    T0 _0; T1 _1; T2 _2;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2>) { return {_0, _1, _2}; }
    constexpr std::tuple<T0, T1, T2> ToStdTuple() && { return {std::move(_0), std::move(_1), std::move(_2)}; }
    constexpr operator std::tuple<T0, T1, T2>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2>) { return ToStdTuple(); }
    constexpr operator std::tuple<T0, T1, T2>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3>
struct Tuple<T0, T1, T2, T3> {
    T0 _0; T1 _1; T2 _2; T3 _3;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3>) {
        return {_0, _1, _2, _3};
    }
    constexpr std::tuple<T0, T1, T2, T3> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4>
struct Tuple<T0, T1, T2, T3, T4> {
    T0 _0; T1 _1; T2 _2; T3 _3; T4 _4;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3, T4> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4>) {
        return {_0, _1, _2, _3, _4};
    }
    constexpr std::tuple<T0, T1, T2, T3, T4> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3), std::move(_4)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
struct Tuple<T0, T1, T2, T3, T4, T5> {
    T0 _0; T1 _1; T2 _2; T3 _3; T4 _4; T5 _5;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3, T4, T5> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5>) {
        return {_0, _1, _2, _3, _4, _5};
    }
    constexpr std::tuple<T0, T1, T2, T3, T4, T5> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3), std::move(_4), std::move(_5)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
struct Tuple<T0, T1, T2, T3, T4, T5, T6> {
    T0 _0; T1 _1; T2 _2; T3 _3; T4 _4; T5 _5; T6 _6;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6>) {
        return {_0, _1, _2, _3, _4, _5, _6};
    }
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3), std::move(_4), std::move(_5),
                std::move(_6)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5, T6>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5, T6>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
struct Tuple<T0, T1, T2, T3, T4, T5, T6, T7> {
    T0 _0; T1 _1; T2 _2; T3 _3; T4 _4; T5 _5; T6 _6; T7 _7;
    constexpr bool operator==(const Tuple&) const = default;
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6, T7> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6> && std::is_copy_constructible_v<T7>) {
        return {_0, _1, _2, _3, _4, _5, _6, _7};
    }
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6, T7> ToStdTuple() && {
        return {std::move(_0), std::move(_1), std::move(_2), std::move(_3), std::move(_4), std::move(_5),
                std::move(_6), std::move(_7)};
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5, T6, T7>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6> && std::is_copy_constructible_v<T7>) {
        return ToStdTuple();
    }
    constexpr operator std::tuple<T0, T1, T2, T3, T4, T5, T6, T7>() && { return std::move(*this).ToStdTuple(); }
};

template <typename... Opts>
requires (sizeof...(Opts) >= 1 && sizeof...(Opts) <= 8 &&
          (detail::IsFnOption<std::remove_cvref_t<Opts>>::value && ...))
constexpr auto Zip(Opts&&... opts) noexcept(
    noexcept(Tuple<std::remove_cvref_t<typename std::remove_cvref_t<Opts>::value_type>...>{
        detail::ForwardOptionVal(std::forward<Opts>(opts))...}) &&
    std::is_nothrow_move_constructible_v<
        Tuple<std::remove_cvref_t<typename std::remove_cvref_t<Opts>::value_type>...>>)
    -> Option<Tuple<std::remove_cvref_t<typename std::remove_cvref_t<Opts>::value_type>...>> {
    using TupleT = Tuple<std::remove_cvref_t<typename std::remove_cvref_t<Opts>::value_type>...>;
    if ((opts.HasValue() && ...)) {
        return Option<TupleT>(TupleT{detail::ForwardOptionVal(std::forward<Opts>(opts))...});
    }
    return {};
}

} // namespace fn
