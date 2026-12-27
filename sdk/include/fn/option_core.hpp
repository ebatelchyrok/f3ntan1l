#pragma once

// Lean Option<T> base (SAM-103): storage, factories, observers; no monadic/co_await.
// Full API: fn/option.hpp (auto-includes fn/option_ops.hpp). Design notes: docs/fn_runtime.md §7.

#include <cstddef>
#include <cstdint>
#include <coroutine>
#include <new>
#include <optional>
#include <source_location>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#include "fn/crt.hpp"
#include "fn/mem.hpp"

namespace fn {

template <typename T>
class Option;

namespace detail {
template <typename T>
struct OptTryConst;
template <typename T>
struct OptTryMut;
template <typename T>
struct OptTryMove;
template <typename T, typename E>
struct ResTryConst;
template <typename T, typename E>
struct ResTryMut;
template <typename T, typename E>
struct ResTryMove;
template <typename E>
struct ResVoidTryConst;
} // namespace detail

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
#if !defined(NDEBUG)
    // SAM-125: место создания (только dev; в release поля нет).
    std::source_location loc{};
#endif
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
constexpr OkValue<std::decay_t<T>> Ok(T&& val) noexcept(
    std::is_nothrow_constructible_v<std::decay_t<T>, T&&>) {
    return OkValue<std::decay_t<T>>{std::forward<T>(val)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr OkValue<void> Ok() noexcept {
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
constexpr ErrValue<std::decay_t<E>> Err(E&& err,
    std::source_location loc = std::source_location::current()) noexcept(
    std::is_nothrow_constructible_v<std::decay_t<E>, E&&>) {
#if !defined(NDEBUG)
    return ErrValue<std::decay_t<E>>{std::forward<E>(err), loc};
#else
    (void)loc;
    return ErrValue<std::decay_t<E>>{std::forward<E>(err)};
#endif
}

template <typename T>
class Option {
    // SAM-186: cv-квалифицированный payload запрещён. Option<const Setting<...>>
    // прячет контейнер от проверок бинарного кодека (тихо теряет данные) и
    // роняет MSVC C1001 при рефлексии таких полей, поэтому запрет стоит здесь
    // (на объявлении поля), а не только в fn/ser.hpp [SAM186-E01].
    static_assert(!std::is_const_v<T> && !std::is_volatile_v<T>,
                  "fn::Option<const/volatile T> is not supported: cv-qualified "
                  "payloads (incl. const/volatile Setting) hide containers from "
                  "the binary codec and lose data; use a plain payload type "
                  "[SAM186-E01]");
    alignas(T) uint8_t storage_[sizeof(T)]{};
    bool has_ = false;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T*       Ptr() noexcept { return reinterpret_cast<T*>(storage_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T* Ptr() const noexcept { return reinterpret_cast<const T*>(storage_); }

public:
    using value_type = T;

    // Coroutine machinery (promise, carrier, awaiters) is defined in
    // fn/option_ops.hpp (auto-included by fn/option.hpp).
    struct promise_type;
    struct CoroCarrier;
    struct ConstAwaiter;
    struct MutAwaiter;
    struct MoveAwaiter;

    // What: drain an Option coroutine ramp into a value (CoroCarrier conversion).
    // Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
    // Cost: zero (one resume + destroy, no allocation).
    // Thread: any (synchronous ramp: resumes inline on the caller thread).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — zero (one resume + destroy, no allocation).
    // Source: —
    // Since: —
    FN_NOINLINE static Option FromCoro(std::coroutine_handle<promise_type> h) noexcept;

    ConstAwaiter operator co_await() const& noexcept;
    MutAwaiter   operator co_await() & noexcept;
    MoveAwaiter  operator co_await() && noexcept;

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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reset() noexcept {
        if (has_) {
            Ptr()->~T();
            has_ = false;
        }
    }

    constexpr explicit operator bool() const noexcept { return has_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool HasValue() const noexcept { return has_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T&       Value() noexcept { FN_ASSERT(has_, "Unwrapping empty Option"); return *Ptr(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Value() const noexcept { FN_ASSERT(has_, "Unwrapping empty Option"); return *Ptr(); }
    T&       operator*() noexcept { return Value(); }
    const T& operator*() const noexcept { return Value(); }
    T*       operator->() noexcept { return &Value(); }
    const T* operator->() const noexcept { return &Value(); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T ValueOr(T fallback) const& noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        return has_ ? *Ptr() : std::move(fallback);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Monadic combinators (defined in fn/option_ops.hpp,
    // auto-included by fn/option.hpp).
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    Option Filter(Pred&& pred) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    Option Filter(Pred&& pred) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto Map(FnT&& fn) const& -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>>;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto Map(FnT&& fn) && -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>>;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto AndThen(FnT&& fn) const& noexcept(
        std::is_nothrow_invocable_v<FnT, const T&> &&
        detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>>::kNothrow);
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto AndThen(FnT&& fn) && noexcept(
        std::is_nothrow_invocable_v<FnT, T&&> &&
        detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>>::kNothrow);

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    Option OrElse(FnT&& fn) const& noexcept(
        std::is_nothrow_copy_constructible_v<T> &&
        std::is_nothrow_invocable_v<FnT> &&
        (std::is_void_v<std::invoke_result_t<FnT>> ||
         std::is_nothrow_constructible_v<Option, std::invoke_result_t<FnT>>));
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    Option OrElse(FnT&& fn) && noexcept(
        std::is_nothrow_move_constructible_v<T> &&
        std::is_nothrow_invocable_v<FnT> &&
        (std::is_void_v<std::invoke_result_t<FnT>> ||
         std::is_nothrow_constructible_v<Option, std::invoke_result_t<FnT>>));

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    const Option& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>);
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    Option&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>);

    // What: observe the value without changing it (Tap alias, SAM-184).
    // Low-level: none (direct call).
    // Cost: zero.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero.
    // Source: —
    // Since: —
    template <typename FnT>
    const Option& Inspect(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>);
    // What: observe the value without changing it (Tap alias, SAM-184).
    // Low-level: none (direct call).
    // Cost: zero.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero.
    // Source: —
    // Since: —
    template <typename FnT>
    Option&& Inspect(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>);

    // What: named early-exit point; co_await it to leave on empty (SAM-184).
    // Low-level: Option awaiter in Option coroutines, ErrorTraits default in Result ones.
    // Cost: zero (one pointer + source_location).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero (one pointer + source_location).
    // Source: —
    // Since: —
    detail::OptTryConst<T> Try(std::source_location loc = std::source_location::current()) const& noexcept;
    // What: named early-exit point; co_await it to leave on empty (SAM-184).
    // Low-level: Option awaiter in Option coroutines, ErrorTraits default in Result ones.
    // Cost: zero (one pointer + source_location).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero (one pointer + source_location).
    // Source: —
    // Since: —
    detail::OptTryMut<T> Try(std::source_location loc = std::source_location::current()) & noexcept;
    // What: named early-exit point; co_await it to leave on empty (SAM-184).
    // Low-level: Option awaiter in Option coroutines, ErrorTraits default in Result ones.
    // Cost: zero (one pointer + source_location).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero (one pointer + source_location).
    // Source: —
    // Since: —
    detail::OptTryMove<T> Try(std::source_location loc = std::source_location::current()) && noexcept;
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

    // Named early-exit adapters (SAM-184): `co_await opt.Try()` in an Option
    // coroutine suspends out with nullopt on empty; in a Result coroutine the
    // promise maps empty to ErrorTraits<E> and appends `loc` to a Fault
    // trace. Bodies (operator co_await) live in fn/option_ops.hpp.
    template <typename T>
    struct OptTryConst {
        const Option<T>* o{};
        std::source_location loc{};
        auto operator co_await() const noexcept;
    };
    template <typename T>
    struct OptTryMut {
        Option<T>* o{};
        std::source_location loc{};
        auto operator co_await() noexcept;
    };
    template <typename T>
    struct OptTryMove {
        Option<T>* o{};
        std::source_location loc{};
        auto operator co_await() noexcept;
    };
} // namespace detail
} // namespace fn
