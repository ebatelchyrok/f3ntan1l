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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Option get_return_object_on_allocation_failure() noexcept {
        return {};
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
        result = Option(std::move(v));
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void return_value(Option o) noexcept(std::is_nothrow_move_constructible_v<T>) {
        result = std::move(o);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void return_value(std::nullopt_t) noexcept {
        result.Reset();
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void unhandled_exception() noexcept {}
};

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
template <typename T>
FN_NOINLINE Option<T> Option<T>::FromCoro(std::coroutine_handle<promise_type> h) noexcept {
    if (!h) return {};
    h.resume();
    Option out = std::move(h.promise().result);
    h.destroy();
    return out;
}

template <typename T>
struct Option<T>::ConstAwaiter {
    const Option& opt;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return opt.has_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    const T& await_resume() const noexcept { return *opt.Ptr(); }
};

template <typename T>
struct Option<T>::MutAwaiter {
    Option& opt;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return opt.has_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    T& await_resume() noexcept { return *opt.Ptr(); }
};

template <typename T>
struct Option<T>::MoveAwaiter {
    Option&& opt;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return opt.has_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename Pred>
Option<T> Option<T>::Filter(Pred&& pred) const& {
    if (has_ && pred(*Ptr())) return *Ptr();
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename Pred>
Option<T> Option<T>::Filter(Pred&& pred) && {
    if (has_ && pred(*Ptr())) return std::move(*Ptr());
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
auto Option<T>::Map(FnT&& fn) const& -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>> {
    if (has_) return fn(*Ptr());
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
auto Option<T>::Map(FnT&& fn) && -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>> {
    if (has_) return fn(std::move(*Ptr()));
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
const Option<T>& Option<T>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
    if (has_) fn(*Ptr());
    return *this;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
Option<T>&& Option<T>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
    if (has_) fn(*Ptr());
    return std::move(*this);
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
template <typename T>
template <typename FnT>
const Option<T>& Option<T>::Inspect(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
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
template <typename T>
template <typename FnT>
Option<T>&& Option<T>::Inspect(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
    return std::move(*this).Tap(std::forward<FnT>(fn));
}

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
template <typename T>
detail::OptTryConst<T> Option<T>::Try(std::source_location loc) const& noexcept {
    return {this, loc};
}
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
template <typename T>
detail::OptTryMut<T> Option<T>::Try(std::source_location loc) & noexcept {
    return {this, loc};
}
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
template <typename T>
detail::OptTryMove<T> Option<T>::Try(std::source_location loc) && noexcept {
    return {this, loc};
}

namespace detail {
// What: await an OptTryConst inside an Option coroutine (SAM-184).
// Low-level: same suspend-out as awaiting the Option itself.
// Cost: zero.
// Thread: any.
template <typename T>
auto OptTryConst<T>::operator co_await() const noexcept {
    return o->operator co_await();
}
// What: await an OptTryMut inside an Option coroutine (SAM-184).
// Low-level: same suspend-out as awaiting the Option itself.
// Cost: zero.
// Thread: any.
template <typename T>
auto OptTryMut<T>::operator co_await() noexcept {
    return o->operator co_await();
}
// What: await an OptTryMove inside an Option coroutine (SAM-184).
// Low-level: same suspend-out as awaiting the Option itself.
// Cost: zero.
// Thread: any.
template <typename T>
auto OptTryMove<T>::operator co_await() noexcept {
    return std::move(*o).operator co_await();
}
} // namespace detail

// Reference-bound Option (SAM-184): absence without pointers or ownership.
// Binds a mutable lvalue only (temporaries/const are a compile error,
// [SAM184-E41]); rebinds on copy like a pointer. Monadic surface mirrors
// Option<T>; a reference has nothing to move, so && passes T& through.
// What: empty-or-borrowed reference without pointers (SAM-184).
// Low-level: none (one pointer).
// Cost: zero.
// Thread: any.
template <typename T>
class Option<T&> {
    T* p_ = nullptr;

public:
    using value_type = T&;

    struct promise_type;
    struct CoroCarrier;
    struct ConstAwaiter;
    struct MutAwaiter;
    struct MoveAwaiter;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Option FromCoro(std::coroutine_handle<promise_type> h) noexcept;

    ConstAwaiter operator co_await() const& noexcept;
    MutAwaiter operator co_await() & noexcept;
    MoveAwaiter operator co_await() && noexcept;

    constexpr Option() noexcept = default;
    constexpr Option(std::nullopt_t) noexcept {}
    constexpr Option(T& v) noexcept : p_(&v) {}
    template <typename U>
    requires (!detail::IsFnOption<std::remove_cvref_t<U>>::value &&
              !std::is_same_v<std::remove_cvref_t<U>, std::nullopt_t>)
    Option(U&& v) {
        static_assert(std::is_lvalue_reference_v<U> && std::is_convertible_v<U, T&>,
            "[SAM184-E41] Option<T&> needs a mutable lvalue; temporaries and const values do not bind");
        p_ = &v;
    }

    constexpr explicit operator bool() const noexcept { return p_ != nullptr; }
    // What: true when a reference is bound.
    // Low-level: none (pointer test).
    // Cost: zero.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero.
    // Source: —
    // Since: —
    constexpr bool HasValue() const noexcept { return p_ != nullptr; }

    // What: bound reference (checked; FN_ASSERT reports the site in release).
    // Low-level: none (pointer dereference).
    // Cost: zero.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero.
    // Source: —
    // Since: —
    T& Value() noexcept {
        FN_ASSERT(p_ != nullptr, "Unwrapping empty Option<T&>");
        return *p_;
    }
    // What: bound reference, read-only (checked).
    // Low-level: none (pointer dereference).
    // Cost: zero.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero.
    // Source: —
    // Since: —
    const T& Value() const noexcept {
        FN_ASSERT(p_ != nullptr, "Unwrapping empty Option<T&>");
        return *p_;
    }
    T& operator*() noexcept { return Value(); }
    const T& operator*() const noexcept { return Value(); }
    T* operator->() noexcept { return &Value(); }
    const T* operator->() const noexcept { return &Value(); }

    // What: bound reference or the fallback reference.
    // Low-level: none (pointer test).
    // Cost: zero.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: zero.
    // Source: —
    // Since: —
    T& ValueOr(T& fallback) const noexcept { return p_ != nullptr ? *p_ : fallback; }

    // What: compare bound values (empty equals empty).
    // Low-level: none (element ==).
    // Cost: one comparison.
    // Thread: any.
    bool operator==(const Option& o) const noexcept(noexcept(*p_ == *o.p_))
        requires (requires(const T& a, const T& b) { { a == b } -> std::convertible_to<bool>; }) {
        if ((p_ == nullptr) != (o.p_ == nullptr)) return false;
        return p_ == nullptr || (*p_ == *o.p_);
    }
    // What: compare the bound value with v (empty never equals).
    // Low-level: none (element ==).
    // Cost: one comparison.
    // Thread: any.
    bool operator==(const T& v) const noexcept(noexcept(*p_ == v))
        requires (requires(const T& a, const T& b) { { a == b } -> std::convertible_to<bool>; }) {
        return p_ != nullptr && (*p_ == v);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    Option Filter(Pred&& pred) const;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto Map(FnT&& fn) const -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>>;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto Map(FnT&& fn) -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&>>>;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto AndThen(FnT&& fn) const;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    auto AndThen(FnT&& fn);
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    Option OrElse(FnT&& fn) const;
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
    // What: observe the borrowed value without changing it (Tap alias).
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
    const Option& Inspect(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
        return Tap(std::forward<FnT>(fn));
    }
    // What: observe the borrowed value without changing it (Tap alias).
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
    Option&& Inspect(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
        return std::move(*this).Tap(std::forward<FnT>(fn));
    }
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
    detail::OptTryConst<T&> Try(std::source_location loc = std::source_location::current()) const& noexcept {
        return {this, loc};
    }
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
    detail::OptTryMut<T&> Try(std::source_location loc = std::source_location::current()) & noexcept {
        return {this, loc};
    }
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
    detail::OptTryMove<T&> Try(std::source_location loc = std::source_location::current()) && noexcept {
        return {this, loc};
    }
};

template <typename T>
struct Option<T&>::CoroCarrier {
    std::coroutine_handle<promise_type> h{};
    operator Option() && noexcept { return Option::FromCoro(h); }
    operator Option() const& noexcept { return Option::FromCoro(h); }
};

template <typename T>
struct Option<T&>::promise_type {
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Option get_return_object_on_allocation_failure() noexcept {
        return {};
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
    void return_value(T& v) noexcept {
        result = Option(v);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void return_value(Option o) noexcept {
        result = o;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void return_value(std::nullopt_t) noexcept {
        result = Option{};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void unhandled_exception() noexcept {}
};

// What: drain an Option<T&> coroutine ramp into a value (CoroCarrier conversion).
// Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
// Cost: zero (one resume + destroy, no allocation).
// Thread: any (synchronous ramp: resumes inline on the caller thread).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — zero (one resume + destroy, no allocation).
// Source: —
// Since: —
template <typename T>
FN_NOINLINE Option<T&> Option<T&>::FromCoro(std::coroutine_handle<promise_type> h) noexcept {
    if (!h) return {};
    h.resume();
    Option out = h.promise().result;
    h.destroy();
    return out;
}

template <typename T>
struct Option<T&>::ConstAwaiter {
    const Option& opt;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return opt.p_ != nullptr; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    const T& await_resume() const noexcept { return *opt.p_; }
};

template <typename T>
struct Option<T&>::MutAwaiter {
    Option& opt;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return opt.p_ != nullptr; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    T& await_resume() noexcept { return *opt.p_; }
};

template <typename T>
struct Option<T&>::MoveAwaiter {
    Option&& opt;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool await_ready() const noexcept { return opt.p_ != nullptr; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void await_suspend(std::coroutine_handle<>) const noexcept {}
    T& await_resume() noexcept { return *opt.p_; }
};

template <typename T>
typename Option<T&>::ConstAwaiter Option<T&>::operator co_await() const& noexcept {
    return ConstAwaiter{*this};
}

template <typename T>
typename Option<T&>::MutAwaiter Option<T&>::operator co_await() & noexcept {
    return MutAwaiter{*this};
}

template <typename T>
typename Option<T&>::MoveAwaiter Option<T&>::operator co_await() && noexcept {
    return MoveAwaiter{std::move(*this)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename Pred>
Option<T&> Option<T&>::Filter(Pred&& pred) const {
    if (p_ != nullptr && pred(static_cast<const T&>(*p_))) return *this;
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
auto Option<T&>::Map(FnT&& fn) const -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>> {
    if (p_ != nullptr) return fn(static_cast<const T&>(*p_));
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
auto Option<T&>::Map(FnT&& fn) -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&>>> {
    if (p_ != nullptr) return fn(*p_);
    return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
auto Option<T&>::AndThen(FnT&& fn) const {
    using RawRet = std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>;
    if constexpr (std::is_void_v<RawRet>) {
        if (p_ != nullptr) fn(static_cast<const T&>(*p_));
    } else if constexpr (detail::IsStdOptional<RawRet>::value) {
        using OutOpt = Option<typename RawRet::value_type>;
        if (p_ != nullptr) return OutOpt(fn(static_cast<const T&>(*p_)));
        return OutOpt{};
    } else {
        if (p_ != nullptr) return fn(static_cast<const T&>(*p_));
        return RawRet{};
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
auto Option<T&>::AndThen(FnT&& fn) {
    using RawRet = std::remove_cvref_t<std::invoke_result_t<FnT, T&>>;
    if constexpr (std::is_void_v<RawRet>) {
        if (p_ != nullptr) fn(*p_);
    } else if constexpr (detail::IsStdOptional<RawRet>::value) {
        using OutOpt = Option<typename RawRet::value_type>;
        if (p_ != nullptr) return OutOpt(fn(*p_));
        return OutOpt{};
    } else {
        if (p_ != nullptr) return fn(*p_);
        return RawRet{};
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
Option<T&> Option<T&>::OrElse(FnT&& fn) const {
    if (p_ != nullptr) return *this;
    using Ret = std::invoke_result_t<FnT>;
    if constexpr (std::is_void_v<Ret>) {
        fn();
        return {};
    } else {
        return fn();
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
const Option<T&>& Option<T&>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
    if (p_ != nullptr) fn(static_cast<const T&>(*p_));
    return *this;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
template <typename FnT>
Option<T&>&& Option<T&>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
    if (p_ != nullptr) fn(*p_);
    return std::move(*this);
}

// Pure C++20 aggregate Tuple (1..8 elements) so structured bindings inside coroutines
// stay member-wise and emit zero __CxxFrameHandler4 unwind tables in COFF .obj mode.
template <typename... Ts>
struct Tuple;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename... Ts>
Tuple(Ts...) -> Tuple<Ts...>;

template <typename T0>
struct Tuple<T0> {
    T0 _0;
    constexpr bool operator==(const Tuple&) const = default;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0> ToStdTuple() const& requires std::is_copy_constructible_v<T0> { return {_0}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0> ToStdTuple() && { return {std::move(_0)}; }
    constexpr operator std::tuple<T0>() const& requires std::is_copy_constructible_v<T0> { return ToStdTuple(); }
    constexpr operator std::tuple<T0>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1>
struct Tuple<T0, T1> {
    T0 _0; T1 _1;
    constexpr bool operator==(const Tuple&) const = default;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0, T1> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1>) { return {_0, _1}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0, T1> ToStdTuple() && { return {std::move(_0), std::move(_1)}; }
    constexpr operator std::tuple<T0, T1>() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1>) { return ToStdTuple(); }
    constexpr operator std::tuple<T0, T1>() && { return std::move(*this).ToStdTuple(); }
};

template <typename T0, typename T1, typename T2>
struct Tuple<T0, T1, T2> {
    T0 _0; T1 _1; T2 _2;
    constexpr bool operator==(const Tuple&) const = default;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0, T1, T2> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2>) { return {_0, _1, _2}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0, T1, T2, T3> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3>) {
        return {_0, _1, _2, _3};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0, T1, T2, T3, T4> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4>) {
        return {_0, _1, _2, _3, _4};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0, T1, T2, T3, T4, T5> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5>) {
        return {_0, _1, _2, _3, _4, _5};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6>) {
        return {_0, _1, _2, _3, _4, _5, _6};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6, T7> ToStdTuple() const&
        requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> &&
                  std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> &&
                  std::is_copy_constructible_v<T4> && std::is_copy_constructible_v<T5> &&
                  std::is_copy_constructible_v<T6> && std::is_copy_constructible_v<T7>) {
        return {_0, _1, _2, _3, _4, _5, _6, _7};
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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
