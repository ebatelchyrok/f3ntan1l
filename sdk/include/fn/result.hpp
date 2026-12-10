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
#include "fn/option.hpp"

namespace fn {

template <typename T>
class Option;

template <typename T, typename E>
class Result;

template <typename T>
struct OkValue;

template <typename E>
struct ErrValue;

// Base vocabulary only (storage, factories, observers). Coroutine machinery
// (detail awaiters, promise_type, FromCoro) and monadic combinators live in
// fn/result_ops.hpp; include it (or dota/omni.hpp) to use them.
// The E = std::string_view default lives on the forward declaration in
// fn/option.hpp (a default argument may appear only once per TU).

template <typename T, typename E>
class Result {
    static constexpr size_t kAlign = alignof(T) > alignof(E) ? alignof(T) : alignof(E);
    static constexpr size_t kSize  = sizeof(T) > sizeof(E) ? sizeof(T) : sizeof(E);

    alignas(kAlign) uint8_t storage_[kSize]{};
    bool ok_ = false;

    T*       ValPtr() noexcept { return reinterpret_cast<T*>(storage_); }
    const T* ValPtr() const noexcept { return reinterpret_cast<const T*>(storage_); }
    E*       ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
    const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }

    void DestroyActive() noexcept {
        if constexpr (!(std::is_trivially_destructible_v<T> && std::is_trivially_destructible_v<E>)) {
            if (ok_) ValPtr()->~T();
            else ErrPtr()->~E();
        }
    }

    struct OkTag {};
    struct ErrTag {};
    Result(OkTag, T&& val) noexcept(std::is_nothrow_move_constructible_v<T>)
        : ok_(true) { ::new (storage_) T(std::move(val)); }
    Result(ErrTag, E&& err) noexcept(std::is_nothrow_move_constructible_v<E>)
        : ok_(false) { ::new (storage_) E(std::move(err)); }

public:
    using value_type = T;
    using error_type = E;

    static Result Ok(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
        return Result(OkTag{}, std::move(val));
    }
    static Result Err(E err) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }
    static Result MakeOk(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
        return Result(OkTag{}, std::move(val));
    }
    static Result MakeErr(E err) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }

    template <typename U>
    requires std::is_constructible_v<T, U&&>
    Result(OkValue<U>&& ok) noexcept(std::is_nothrow_constructible_v<T, U&&>)
        : ok_(true) { ::new (storage_) T(std::move(ok.value)); }

    template <typename U>
    requires std::is_constructible_v<T, const U&>
    Result(const OkValue<U>& ok) noexcept(std::is_nothrow_constructible_v<T, const U&>)
        : ok_(true) { ::new (storage_) T(ok.value); }

    template <typename G>
    requires std::is_constructible_v<E, G&&>
    Result(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>)
        : ok_(false) { ::new (storage_) E(std::move(err.error)); }

    template <typename G>
    requires std::is_constructible_v<E, const G&>
    Result(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>)
        : ok_(false) { ::new (storage_) E(err.error); }

    ~Result() requires (std::is_trivially_destructible_v<T> && std::is_trivially_destructible_v<E>) = default;
    ~Result() noexcept { DestroyActive(); }

    Result(const Result& o)
        requires (std::is_copy_constructible_v<T> && std::is_copy_constructible_v<E>)
        : ok_(o.ok_) {
        if (ok_) ::new (storage_) T(*o.ValPtr());
        else ::new (storage_) E(*o.ErrPtr());
    }

    Result(Result&& o) noexcept(
        std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>)
        requires (std::is_move_constructible_v<T> && std::is_move_constructible_v<E>)
        : ok_(o.ok_) {
        if (ok_) ::new (storage_) T(std::move(*o.ValPtr()));
        else ::new (storage_) E(std::move(*o.ErrPtr()));
    }

    Result& operator=(const Result& o)
        requires (std::is_copy_constructible_v<T> && std::is_copy_constructible_v<E>) {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (ok_) ::new (storage_) T(*o.ValPtr());
            else ::new (storage_) E(*o.ErrPtr());
        }
        return *this;
    }

    Result& operator=(Result&& o) noexcept(
        std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>)
        requires (std::is_move_constructible_v<T> && std::is_move_constructible_v<E>) {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (ok_) ::new (storage_) T(std::move(*o.ValPtr()));
            else ::new (storage_) E(std::move(*o.ErrPtr()));
        }
        return *this;
    }

    // Defined in fn/result_ops.hpp; include it (or dota/omni.hpp) for
    // coroutine support (promise, carrier, awaiters, FromCoro).
    struct promise_type;
    struct CoroCarrier;

    __declspec(noinline) static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept;

    // Defined in fn/result_ops.hpp.
    struct OptionBridgeConstAwaiter;
    struct OptionBridgeMutAwaiter;
    struct OptionBridgeMoveAwaiter;
    OptionBridgeConstAwaiter operator co_await() const& noexcept;
    OptionBridgeMutAwaiter   operator co_await() & noexcept;
    OptionBridgeMoveAwaiter  operator co_await() && noexcept;

    constexpr bool IsOk() const noexcept { return ok_; }
    constexpr bool IsErr() const noexcept { return !ok_; }
    constexpr explicit operator bool() const noexcept { return ok_; }

    T&       Value() noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); return *ValPtr(); }
    const T& Value() const noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); return *ValPtr(); }
    E&       Error() noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }
    const E& Error() const noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }

    T&       operator*() & noexcept { return Value(); }
    const T& operator*() const& noexcept { return Value(); }
    T&&      operator*() && noexcept { return std::move(Value()); }
    T*       operator->() noexcept { return &Value(); }
    const T* operator->() const noexcept { return &Value(); }

    T ValueOr(T fallback) const& noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        return ok_ ? *ValPtr() : std::move(fallback);
    }
    T ValueOr(T fallback) && noexcept(std::is_nothrow_move_constructible_v<T>) {
        return ok_ ? std::move(*ValPtr()) : std::move(fallback);
    }

    bool operator==(const Result& o) const noexcept(
        noexcept(*ValPtr() == *o.ValPtr()) && noexcept(*ErrPtr() == *o.ErrPtr()))
        requires (requires(const T& a, const T& b, const E& c, const E& d) {
            { a == b } -> std::convertible_to<bool>;
            { c == d } -> std::convertible_to<bool>;
        }) {
        if (ok_ != o.ok_) return false;
        return ok_ ? (*ValPtr() == *o.ValPtr()) : (*ErrPtr() == *o.ErrPtr());
    }
    template <typename U>
    bool operator==(const OkValue<U>& o) const noexcept(noexcept(*ValPtr() == o.value))
        requires (requires(const T& a, const U& b) { { a == b } -> std::convertible_to<bool>; }) {
        return ok_ && (*ValPtr() == o.value);
    }
    template <typename G>
    bool operator==(const ErrValue<G>& e) const noexcept(noexcept(*ErrPtr() == e.error))
        requires (requires(const E& c, const G& d) { { c == d } -> std::convertible_to<bool>; }) {
        return !ok_ && (*ErrPtr() == e.error);
    }

    Option<T> OkOption() const& noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        if (ok_) return Option<T>(*ValPtr());
        return {};
    }
    Option<T> OkOption() && noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (ok_) return Option<T>(std::move(*ValPtr()));
        return {};
    }
    Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>)
        requires std::is_copy_constructible_v<E> {
        if (!ok_) return Option<E>(*ErrPtr());
        return {};
    }
    Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
        if (!ok_) return Option<E>(std::move(*ErrPtr()));
        return {};
    }

    // Monadic combinators (defined in fn/result_ops.hpp; include it or
    // dota/omni.hpp to use them).
    template <typename FnT>
    auto Map(FnT&& fn) const&;
    template <typename FnT>
    auto Map(FnT&& fn) &&;

    template <typename FnT>
    auto MapErr(FnT&& fn) const&;
    template <typename FnT>
    auto MapErr(FnT&& fn) &&;

    template <typename FnT>
    auto AndThen(FnT&& fn) const&;
    template <typename FnT>
    auto AndThen(FnT&& fn) &&;

    template <typename FnT>
    auto OrElse(FnT&& fn) const&;
    template <typename FnT>
    auto OrElse(FnT&& fn) &&;

    template <typename FnT>
    const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>);
    template <typename FnT>
    Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>);

    template <typename FnT>
    const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>);
    template <typename FnT>
    Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>);
};

template <typename E>
class Result<void, E> {
    alignas(E) uint8_t storage_[sizeof(E)]{};
    bool ok_ = false;

    E*       ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
    const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }

    void DestroyActive() noexcept {
        if constexpr (!std::is_trivially_destructible_v<E>) {
            if (!ok_) ErrPtr()->~E();
        }
    }

    struct OkTag {};
    struct ErrTag {};
    constexpr Result(OkTag) noexcept : ok_(true) {}
    Result(ErrTag, E&& err) noexcept(std::is_nothrow_move_constructible_v<E>)
        : ok_(false) { ::new (storage_) E(std::move(err)); }

public:
    using value_type = void;
    using error_type = E;

    static constexpr Result Ok() noexcept { return Result(OkTag{}); }
    static Result Err(E err) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }
    static constexpr Result MakeOk() noexcept { return Result(OkTag{}); }
    static Result MakeErr(E err) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }

    constexpr Result(OkValue<void>) noexcept : ok_(true) {}

    template <typename G>
    requires std::is_constructible_v<E, G&&>
    Result(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>)
        : ok_(false) { ::new (storage_) E(std::move(err.error)); }

    template <typename G>
    requires std::is_constructible_v<E, const G&>
    Result(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>)
        : ok_(false) { ::new (storage_) E(err.error); }

    ~Result() requires std::is_trivially_destructible_v<E> = default;
    ~Result() noexcept { DestroyActive(); }

    Result(const Result& o)
        requires std::is_copy_constructible_v<E>
        : ok_(o.ok_) {
        if (!ok_) ::new (storage_) E(*o.ErrPtr());
    }

    Result(Result&& o) noexcept(std::is_nothrow_move_constructible_v<E>)
        requires std::is_move_constructible_v<E>
        : ok_(o.ok_) {
        if (!ok_) ::new (storage_) E(std::move(*o.ErrPtr()));
    }

    Result& operator=(const Result& o)
        requires std::is_copy_constructible_v<E> {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (!ok_) ::new (storage_) E(*o.ErrPtr());
        }
        return *this;
    }

    Result& operator=(Result&& o) noexcept(std::is_nothrow_move_constructible_v<E>)
        requires std::is_move_constructible_v<E> {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (!ok_) ::new (storage_) E(std::move(*o.ErrPtr()));
        }
        return *this;
    }

    struct promise_type;

    // Defined in fn/result_ops.hpp; include it (or dota/omni.hpp) for
    // coroutine support (promise, carrier, awaiters, FromCoro).
    struct promise_type;
    struct CoroCarrier;

    __declspec(noinline) static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept;

    struct OptionBridgeAwaiter {
        const Result& res;
        bool await_ready() const noexcept { return res.ok_; }
        void await_suspend(std::coroutine_handle<>) const noexcept {}
        void await_resume() const noexcept {}
    };
    // Defined in fn/result_ops.hpp.
    struct OptionBridgeAwaiter;
    OptionBridgeAwaiter operator co_await() const noexcept;

    constexpr bool IsOk() const noexcept { return ok_; }
    constexpr bool IsErr() const noexcept { return !ok_; }
    constexpr explicit operator bool() const noexcept { return ok_; }

    void     Value() const noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); }
    E&       Error() noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }
    const E& Error() const noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }

    bool operator==(const Result& o) const noexcept(noexcept(*ErrPtr() == *o.ErrPtr()))
        requires (requires(const E& c, const E& d) { { c == d } -> std::convertible_to<bool>; }) {
        if (ok_ != o.ok_) return false;
        return ok_ || (*ErrPtr() == *o.ErrPtr());
    }
    bool operator==(const OkValue<void>&) const noexcept { return ok_; }
    template <typename G>
    bool operator==(const ErrValue<G>& e) const noexcept(noexcept(*ErrPtr() == e.error))
        requires (requires(const E& c, const G& d) { { c == d } -> std::convertible_to<bool>; }) {
        return !ok_ && (*ErrPtr() == e.error);
    }

    Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>)
        requires std::is_copy_constructible_v<E> {
        if (!ok_) return Option<E>(*ErrPtr());
        return {};
    }
    Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
        if (!ok_) return Option<E>(std::move(*ErrPtr()));
        return {};
    }

    template <typename FnT>
    auto Map(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if constexpr (std::is_void_v<Ret>) {
            if (ok_) { fn(); return Result<void, E>::MakeOk(); }
            return Result<void, E>::MakeErr(*ErrPtr());
        } else {
            if (ok_) return Result<Ret, E>::MakeOk(fn());
            return Result<Ret, E>::MakeErr(*ErrPtr());
        }
    }
    template <typename FnT>
    auto Map(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if constexpr (std::is_void_v<Ret>) {
            if (ok_) { fn(); return Result<void, E>::MakeOk(); }
            return Result<void, E>::MakeErr(std::move(*ErrPtr()));
        } else {
            if (ok_) return Result<Ret, E>::MakeOk(fn());
            return Result<Ret, E>::MakeErr(std::move(*ErrPtr()));
        }
    }

    template <typename FnT>
    auto MapErr(FnT&& fn) const& {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, const E&>>;
        if (ok_) return Result<void, E2>::MakeOk();
        return Result<void, E2>::MakeErr(fn(*ErrPtr()));
    }
    template <typename FnT>
    auto MapErr(FnT&& fn) && {
        using E2 = std::remove_cvref_t<std::invoke_result_t<FnT, E&&>>;
        if (ok_) return Result<void, E2>::MakeOk();
        return Result<void, E2>::MakeErr(fn(std::move(*ErrPtr())));
    }

    template <typename FnT>
    auto AndThen(FnT&& fn) const& {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return fn();
        return Ret::MakeErr(*ErrPtr());
    }
    template <typename FnT>
    auto AndThen(FnT&& fn) && {
        using Ret = std::remove_cvref_t<std::invoke_result_t<FnT>>;
        if (ok_) return fn();
        return Ret::MakeErr(std::move(*ErrPtr()));
    }

    template <typename FnT>
    auto OrElse(FnT&& fn) const& {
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
    template <typename FnT>
    auto OrElse(FnT&& fn) && {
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

    template <typename FnT>
    const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>) {
        if (ok_) fn();
        return *this;
    }
    template <typename FnT>
    Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>) {
        if (ok_) fn();
        return std::move(*this);
    }

    template <typename FnT>
    const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
        if (!ok_) fn(*ErrPtr());
        return *this;
    }
    template <typename FnT>
    Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
        if (!ok_) fn(*ErrPtr());
        return std::move(*this);
    }
};

} // namespace fn
