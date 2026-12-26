#pragma once

// Lean Result<T,E> + Result<void,E> base (SAM-103): storage, factories, observers;
// no monadic/co_await bodies. Full API: fn/result.hpp (auto-includes fn/result_ops.hpp).
// Design notes: docs/fn_runtime.md §7.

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
#include "fn/option_core.hpp"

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
#if !defined(NDEBUG)
    // SAM-125: место создания ошибки (только dev; в release члена нет и
    // размер не меняется). Валидно только при !ok_; Ok-путь его не трогает.
    std::source_location err_loc_{};
#endif

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T*       ValPtr() noexcept { return reinterpret_cast<T*>(storage_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T* ValPtr() const noexcept { return reinterpret_cast<const T*>(storage_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    E*       ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result Ok(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
        return Result(OkTag{}, std::move(val));
    }
#if !defined(NDEBUG)
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result Err(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
        Result r(ErrTag{}, std::move(err));
        r.err_loc_ = loc;
        return r;
    }
#else
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result Err(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }
#endif
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result MakeOk(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
        return Result(OkTag{}, std::move(val));
    }
#if !defined(NDEBUG)
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result MakeErr(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
        Result r(ErrTag{}, std::move(err));
        r.err_loc_ = loc;
        return r;
    }
#else
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result MakeErr(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }
#endif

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
        : ok_(false) { ::new (storage_) E(std::move(err.error));
#if !defined(NDEBUG)
        err_loc_ = err.loc;
#endif
    }

    template <typename G>
    requires std::is_constructible_v<E, const G&>
    Result(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>)
        : ok_(false) { ::new (storage_) E(err.error);
#if !defined(NDEBUG)
        err_loc_ = err.loc;
#endif
    }

    ~Result() requires (std::is_trivially_destructible_v<T> && std::is_trivially_destructible_v<E>) = default;
    ~Result() noexcept { DestroyActive(); }

    Result(const Result& o)
        requires (std::is_copy_constructible_v<T> && std::is_copy_constructible_v<E>)
        : ok_(o.ok_) {
        if (ok_) ::new (storage_) T(*o.ValPtr());
        else ::new (storage_) E(*o.ErrPtr());
#if !defined(NDEBUG)
        err_loc_ = o.err_loc_;
#endif
    }

    Result(Result&& o) noexcept(
        std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>)
        requires (std::is_move_constructible_v<T> && std::is_move_constructible_v<E>)
        : ok_(o.ok_) {
        if (ok_) ::new (storage_) T(std::move(*o.ValPtr()));
        else ::new (storage_) E(std::move(*o.ErrPtr()));
#if !defined(NDEBUG)
        err_loc_ = o.err_loc_;
#endif
    }

    Result& operator=(const Result& o)
        requires (std::is_copy_constructible_v<T> && std::is_copy_constructible_v<E>) {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (ok_) ::new (storage_) T(*o.ValPtr());
            else ::new (storage_) E(*o.ErrPtr());
#if !defined(NDEBUG)
            err_loc_ = o.err_loc_;
#endif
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
#if !defined(NDEBUG)
            err_loc_ = o.err_loc_;
#endif
        }
        return *this;
    }

    // Coroutine bodies live in fn/result_ops.hpp (auto-included by fn/result.hpp).
    struct promise_type;
    struct CoroCarrier;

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
    FN_NOINLINE static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept;

    // Defined in fn/result_ops.hpp.
    struct OptionBridgeConstAwaiter;
    struct OptionBridgeMutAwaiter;
    struct OptionBridgeMoveAwaiter;
    OptionBridgeConstAwaiter operator co_await() const& noexcept;
    OptionBridgeMutAwaiter   operator co_await() & noexcept;
    OptionBridgeMoveAwaiter  operator co_await() && noexcept;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsOk() const noexcept { return ok_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsErr() const noexcept { return !ok_; }
    constexpr explicit operator bool() const noexcept { return ok_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T&       Value() noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); return *ValPtr(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Value() const noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); return *ValPtr(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    E&       Error() noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const E& Error() const noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }
    // SAM-125: место создания ошибки (фабрики Err/MakeErr, fn::Err).
    // Dev: файл/строка вызова; release: пустой source_location, размер тот же.
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::source_location where() const noexcept {
#if !defined(NDEBUG)
        return err_loc_;
#else
        return {};
#endif
    }

    T&       operator*() & noexcept { return Value(); }
    const T& operator*() const& noexcept { return Value(); }
    T&&      operator*() && noexcept { return std::move(Value()); }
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
        return ok_ ? *ValPtr() : std::move(fallback);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Option<T> OkOption() const& noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        if (ok_) return Option<T>(*ValPtr());
        return {};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Option<T> OkOption() && noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (ok_) return Option<T>(std::move(*ValPtr()));
        return {};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>)
        requires std::is_copy_constructible_v<E> {
        if (!ok_) return Option<E>(*ErrPtr());
        return {};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
        if (!ok_) return Option<E>(std::move(*ErrPtr()));
        return {};
    }

    // Monadic combinators (defined in fn/result_ops.hpp; include it or
    // dota/omni.hpp to use them).
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto Map(FnT&& fn) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto Map(FnT&& fn) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto MapErr(FnT&& fn) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto MapErr(FnT&& fn) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto AndThen(FnT&& fn) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto AndThen(FnT&& fn) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto OrElse(FnT&& fn) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto OrElse(FnT&& fn) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>);
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>);

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>);
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>);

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
    const Result& Inspect(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
        return Tap(std::forward<FnT>(fn));
    }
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
    Result&& Inspect(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
        return std::move(*this).Tap(std::forward<FnT>(fn));
    }
    // What: observe the error without changing it (TapErr alias, SAM-184).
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
    const Result& InspectErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
        return TapErr(std::forward<FnT>(fn));
    }
    // What: observe the error without changing it (TapErr alias, SAM-184).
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
    Result&& InspectErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
        return std::move(*this).TapErr(std::forward<FnT>(fn));
    }

    // What: value as Option (Some on Ok, empty on Err).
    // Low-level: none (small copy/move).
    // Cost: one move/copy of T.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: one move/copy of T.
    // Source: —
    // Since: —
    Option<T> Ok() const& { return OkOption(); }
    // What: value as Option (Some on Ok, empty on Err).
    // Low-level: none (small copy/move).
    // Cost: one move/copy of T.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: one move/copy of T.
    // Source: —
    // Since: —
    Option<T> Ok() && { return std::move(*this).OkOption(); }
    // What: error as Option (Some on Err, empty on Ok).
    // Low-level: none (small copy/move).
    // Cost: one move/copy of E.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: one move/copy of E.
    // Source: —
    // Since: —
    Option<E> Err() const& { return ErrOption(); }
    // What: error as Option (Some on Err, empty on Ok).
    // Low-level: none (small copy/move).
    // Cost: one move/copy of E.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: one move/copy of E.
    // Source: —
    // Since: —
    Option<E> Err() && { return std::move(*this).ErrOption(); }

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
    template <typename PredT, typename MakeErrT>
    Result Filter(PredT&& pred, MakeErrT&& make_err) const&;
    // What: keep Ok only if pred holds, else Err(make_err(std::move(value))) (SAM-184).
    // Low-level: none (direct call). The predicate observes (const T&).
    // Cost: one predicate + one error build on rejection.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: one predicate + one error build on rejection.
    // Source: —
    // Since: —
    template <typename PredT, typename MakeErrT>
    Result Filter(PredT&& pred, MakeErrT&& make_err) &&;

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
    detail::ResTryConst<T, E> Try(std::source_location loc = std::source_location::current()) const& noexcept;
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
    detail::ResTryMut<T, E> Try(std::source_location loc = std::source_location::current()) & noexcept;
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
    detail::ResTryMove<T, E> Try(std::source_location loc = std::source_location::current()) && noexcept;
};

template <typename E>
class Result<void, E> {
    alignas(E) uint8_t storage_[sizeof(E)]{};
    bool ok_ = false;
#if !defined(NDEBUG)
    std::source_location err_loc_{};
#endif

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    E*       ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr Result Ok() noexcept { return Result(OkTag{}); }
#if !defined(NDEBUG)
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result Err(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
        Result r(ErrTag{}, std::move(err));
        r.err_loc_ = loc;
        return r;
    }
#else
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result Err(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }
#endif
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr Result MakeOk() noexcept { return Result(OkTag{}); }
#if !defined(NDEBUG)
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result MakeErr(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
        Result r(ErrTag{}, std::move(err));
        r.err_loc_ = loc;
        return r;
    }
#else
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Result MakeErr(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
        return Result(ErrTag{}, std::move(err));
    }
#endif

    constexpr Result(OkValue<void>) noexcept : ok_(true) {}

    template <typename G>
    requires std::is_constructible_v<E, G&&>
    Result(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>)
        : ok_(false) { ::new (storage_) E(std::move(err.error));
#if !defined(NDEBUG)
        err_loc_ = err.loc;
#endif
    }

    template <typename G>
    requires std::is_constructible_v<E, const G&>
    Result(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>)
        : ok_(false) { ::new (storage_) E(err.error);
#if !defined(NDEBUG)
        err_loc_ = err.loc;
#endif
    }

    ~Result() requires std::is_trivially_destructible_v<E> = default;
    ~Result() noexcept { DestroyActive(); }

    Result(const Result& o)
        requires std::is_copy_constructible_v<E>
        : ok_(o.ok_) {
        if (!ok_) ::new (storage_) E(*o.ErrPtr());
#if !defined(NDEBUG)
        err_loc_ = o.err_loc_;
#endif
    }

    Result(Result&& o) noexcept(std::is_nothrow_move_constructible_v<E>)
        requires std::is_move_constructible_v<E>
        : ok_(o.ok_) {
        if (!ok_) ::new (storage_) E(std::move(*o.ErrPtr()));
#if !defined(NDEBUG)
        err_loc_ = o.err_loc_;
#endif
    }

    Result& operator=(const Result& o)
        requires std::is_copy_constructible_v<E> {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (!ok_) ::new (storage_) E(*o.ErrPtr());
#if !defined(NDEBUG)
            err_loc_ = o.err_loc_;
#endif
        }
        return *this;
    }

    Result& operator=(Result&& o) noexcept(std::is_nothrow_move_constructible_v<E>)
        requires std::is_move_constructible_v<E> {
        if (this != &o) {
            DestroyActive();
            ok_ = o.ok_;
            if (!ok_) ::new (storage_) E(std::move(*o.ErrPtr()));
#if !defined(NDEBUG)
            err_loc_ = o.err_loc_;
#endif
        }
        return *this;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::source_location where() const noexcept {
#if !defined(NDEBUG)
        return err_loc_;
#else
        return {};
#endif
    }

    // Coroutine bodies live in fn/result_ops.hpp (auto-included by fn/result.hpp).
    struct promise_type;
    struct CoroCarrier;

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
    FN_NOINLINE static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept;

    // Defined in fn/result_ops.hpp (single definition; see SAM-103 owner fix).
    struct OptionBridgeAwaiter;
    OptionBridgeAwaiter operator co_await() const noexcept;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsOk() const noexcept { return ok_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsErr() const noexcept { return !ok_; }
    constexpr explicit operator bool() const noexcept { return ok_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void     Value() const noexcept { FN_ASSERT(ok_, "Unwrapping Result::Err"); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    E&       Error() noexcept { FN_ASSERT(!ok_, "Reading Error from Result::Ok"); return *ErrPtr(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>)
        requires std::is_copy_constructible_v<E> {
        if (!ok_) return Option<E>(*ErrPtr());
        return {};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
        if (!ok_) return Option<E>(std::move(*ErrPtr()));
        return {};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto Map(FnT&& fn) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto Map(FnT&& fn) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto MapErr(FnT&& fn) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto MapErr(FnT&& fn) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto AndThen(FnT&& fn) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto AndThen(FnT&& fn) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto OrElse(FnT&& fn) const&;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto OrElse(FnT&& fn) &&;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>);
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>);

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>);
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>);

    // What: observe success without changing it (Tap alias, SAM-184).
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
    const Result& Inspect(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>) {
        return Tap(std::forward<FnT>(fn));
    }
    // What: observe success without changing it (Tap alias, SAM-184).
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
    Result&& Inspect(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>) {
        return std::move(*this).Tap(std::forward<FnT>(fn));
    }
    // What: observe the error without changing it (TapErr alias, SAM-184).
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
    const Result& InspectErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
        return TapErr(std::forward<FnT>(fn));
    }
    // What: observe the error without changing it (TapErr alias, SAM-184).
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
    Result&& InspectErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
        return std::move(*this).TapErr(std::forward<FnT>(fn));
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
    detail::ResVoidTryConst<E> Try(std::source_location loc = std::source_location::current()) const noexcept;
};

namespace detail {
// Named early-exit adapters (SAM-184): `co_await res.Try()` in a matching
// Result coroutine stores the error into the promise and suspends out;
// `loc` is appended to a Fault trace (no-op for other E).
template <typename T, typename E>
struct ResTryConst {
    const Result<T, E>* r{};
    std::source_location loc{};
};
template <typename T, typename E>
struct ResTryMut {
    Result<T, E>* r{};
    std::source_location loc{};
};
template <typename T, typename E>
struct ResTryMove {
    Result<T, E>* r{};
    std::source_location loc{};
};
template <typename E>
struct ResVoidTryConst {
    const Result<void, E>* r{};
    std::source_location loc{};
};
} // namespace detail

} // namespace fn
