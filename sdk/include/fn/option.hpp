#pragma once

#include <cstddef>
#include <cstdint>
#include <coroutine>
#include <new>
#include <optional>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#include "fn/crt.hpp"
#include "fn/mem.hpp"

namespace fn {

template <typename T>
class Option;

template <typename T, typename E = std::string_view>
class Result;

template <typename T>
struct OkValue;

template <typename E>
struct ErrValue;

// ==================== 3. MONADIC OPTION<T>, RESULT<T, E>, OK/ERR, ZIP & CO_AWAIT ====================
template <typename T>
struct OkValue {
    T value;
};

template <>
struct OkValue<void> {};

template <typename E>
struct ErrValue {
    E error;
};

template <typename T>
constexpr OkValue<std::decay_t<T>> Ok(T&& val) noexcept(
    std::is_nothrow_constructible_v<std::decay_t<T>, T&&>) {
    return OkValue<std::decay_t<T>>{std::forward<T>(val)};
}

constexpr OkValue<void> Ok() noexcept {
    return {};
}

template <typename E>
constexpr ErrValue<std::decay_t<E>> Err(E&& err) noexcept(
    std::is_nothrow_constructible_v<std::decay_t<E>, E&&>) {
    return ErrValue<std::decay_t<E>>{std::forward<E>(err)};
}

template <typename T>
class Option {
    alignas(T) uint8_t storage_[sizeof(T)]{};
    bool has_ = false;

    T*       Ptr() noexcept { return reinterpret_cast<T*>(storage_); }
    const T* Ptr() const noexcept { return reinterpret_cast<const T*>(storage_); }

public:
    using value_type = T;

    struct promise_type;

    struct CoroCarrier {
        std::coroutine_handle<promise_type> h{};
        operator Option() && noexcept { return Option::FromCoro(h); }
        operator Option() const& noexcept { return Option::FromCoro(h); }
    };

    struct promise_type {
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

    __declspec(noinline) static Option FromCoro(std::coroutine_handle<promise_type> h) noexcept {
        if (!h) return {};
        h.resume();
        Option out = std::move(h.promise().result);
        h.destroy();
        return out;
    }

    struct ConstAwaiter {
        const Option& opt;
        bool await_ready() const noexcept { return opt.has_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        const T& await_resume() const noexcept { return *opt.Ptr(); }
    };

    struct MutAwaiter {
        Option& opt;
        bool await_ready() const noexcept { return opt.has_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        T& await_resume() noexcept { return *opt.Ptr(); }
    };

    struct MoveAwaiter {
        Option&& opt;
        bool await_ready() const noexcept { return opt.has_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        T await_resume() noexcept(std::is_nothrow_move_constructible_v<T>) {
            return std::move(*opt.Ptr());
        }
    };

    ConstAwaiter operator co_await() const& noexcept { return ConstAwaiter{*this}; }
    MutAwaiter   operator co_await() & noexcept { return MutAwaiter{*this}; }
    MoveAwaiter  operator co_await() && noexcept { return MoveAwaiter{std::move(*this)}; }

    constexpr Option() noexcept = default;
    constexpr Option(std::nullopt_t) noexcept {}
    Option(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T>
        : has_(true) { ::new (storage_) T(v); }
    Option(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>)
        requires std::is_move_constructible_v<T>
        : has_(true) { ::new (storage_) T(std::move(v)); }
    Option(const std::optional<T>& o) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T>
        : has_(o.has_value()) {
        if (has_) ::new (storage_) T(*o);
    }
    Option(std::optional<T>&& o) noexcept(std::is_nothrow_move_constructible_v<T>)
        requires std::is_move_constructible_v<T>
        : has_(o.has_value()) {
        if (has_) ::new (storage_) T(std::move(*o));
    }
    ~Option() requires std::is_trivially_destructible_v<T> = default;
    ~Option() noexcept { Reset(); }

    Option(const Option& o) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T>
        : has_(o.has_) {
        if (has_) ::new (storage_) T(*o.Ptr());
    }
    Option(Option&& o) noexcept(std::is_nothrow_move_constructible_v<T>)
        requires std::is_move_constructible_v<T>
        : has_(o.has_) {
        if (has_) ::new (storage_) T(std::move(*o.Ptr()));
    }

    Option& operator=(const Option& o) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        if (this != &o) {
            Reset();
            if (o.has_) {
                ::new (storage_) T(*o.Ptr());
                has_ = true;
            }
        }
        return *this;
    }
    Option& operator=(Option&& o) noexcept(std::is_nothrow_move_constructible_v<T>)
        requires std::is_move_constructible_v<T> {
        if (this != &o) {
            Reset();
            if (o.has_) {
                ::new (storage_) T(std::move(*o.Ptr()));
                has_ = true;
            }
        }
        return *this;
    }
    Option& operator=(std::nullopt_t) noexcept {
        Reset();
        return *this;
    }

    void Reset() noexcept {
        if (has_) {
            Ptr()->~T();
            has_ = false;
        }
    }

    constexpr explicit operator bool() const noexcept { return has_; }
    constexpr bool HasValue() const noexcept { return has_; }

    T&       Value() noexcept { FN_ASSERT(has_, "Unwrapping empty Option"); return *Ptr(); }
    const T& Value() const noexcept { FN_ASSERT(has_, "Unwrapping empty Option"); return *Ptr(); }
    T&       operator*() noexcept { return Value(); }
    const T& operator*() const noexcept { return Value(); }
    T*       operator->() noexcept { return &Value(); }
    const T* operator->() const noexcept { return &Value(); }

    T ValueOr(T fallback) const& noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        return has_ ? *Ptr() : std::move(fallback);
    }
    T ValueOr(T fallback) && noexcept(std::is_nothrow_move_constructible_v<T>) {
        return has_ ? std::move(*Ptr()) : std::move(fallback);
    }

    bool operator==(const Option& o) const noexcept(noexcept(*Ptr() == *o.Ptr()))
        requires (requires(const T& a, const T& b) { { a == b } -> std::convertible_to<bool>; }) {
        if (has_ != o.has_) return false;
        return !has_ || (*Ptr() == *o.Ptr());
    }
    bool operator==(const T& v) const noexcept(noexcept(*Ptr() == v))
        requires (requires(const T& a, const T& b) { { a == b } -> std::convertible_to<bool>; }) {
        return has_ && (*Ptr() == v);
    }

    template <typename Pred>
    Option Filter(Pred&& pred) const& {
        if (has_ && pred(*Ptr())) return *Ptr();
        return {};
    }
    template <typename Pred>
    Option Filter(Pred&& pred) && {
        if (has_ && pred(*Ptr())) return std::move(*Ptr());
        return {};
    }

    template <typename FnT>
    auto Map(FnT&& fn) const& -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>> {
        if (has_) return fn(*Ptr());
        return {};
    }
    template <typename FnT>
    auto Map(FnT&& fn) && -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>> {
        if (has_) return fn(std::move(*Ptr()));
        return {};
    }

    template <typename FnT>
    auto AndThen(FnT&& fn) const& noexcept(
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
    template <typename FnT>
    auto AndThen(FnT&& fn) && noexcept(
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

    template <typename FnT>
    Option OrElse(FnT&& fn) const& noexcept(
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
    template <typename FnT>
    Option OrElse(FnT&& fn) && noexcept(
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

    template <typename FnT>
    const Option& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
        if (has_) fn(*Ptr());
        return *this;
    }
    template <typename FnT>
    Option&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
        if (has_) fn(*Ptr());
        return std::move(*this);
    }
};

namespace detail {
    template <typename T>
    struct IsFnOption : std::false_type {};
    template <typename T>
    struct IsFnOption<Option<T>> : std::true_type {};

    template <typename T>
    struct IsFnResult : std::false_type {};
    template <typename T, typename E>
    struct IsFnResult<Result<T, E>> : std::true_type {};

    template <typename T>
    struct IsFnErrValue : std::false_type {};
    template <typename E>
    struct IsFnErrValue<ErrValue<E>> : std::true_type {};

    template <typename T>
    constexpr const T& ForwardOptionVal(const Option<T>& o) noexcept { return *o; }
    template <typename T>
    constexpr T& ForwardOptionVal(Option<T>& o) noexcept { return *o; }
    template <typename T>
    constexpr T&& ForwardOptionVal(Option<T>&& o) noexcept { return std::move(*o); }
} // namespace detail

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
