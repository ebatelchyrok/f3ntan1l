#pragma once

// fn::FnRef<Sig>: non-owning reference to a callable (P0792 function_ref).
// Two pointers, no allocation, trivially copyable. The referenced callable
// must outlive the FnRef: take it as a parameter, never store it.

#include <type_traits>
#include <utility>

namespace fn {

template <typename Sig> class FnRef;

// What: non-owning reference to a callable or function pointer.
// Low-level: pure header code, no host verbs.
// Cost: no allocations beyond the container policy, no locks.
// Thread: any thread, any tick phase.
template <typename R, typename... Args>
class FnRef<R(Args...)> {
    void* obj_ = nullptr;
    R (*thunk_)(void*, Args...) = nullptr;

public:
    // What: empty reference (operator bool is false).
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    constexpr FnRef() noexcept = default;

    template <typename F>
        requires(!std::is_same_v<std::remove_cvref_t<F>, FnRef> &&
                 std::is_invocable_r_v<R, F&, Args...>)
    // What: bind to any callable (kept by reference).
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    constexpr FnRef(F&& f) noexcept
        : obj_(const_cast<void*>(static_cast<const volatile void*>(&f))),
          thunk_([](void* o, Args... a) -> R {
              return static_cast<R>((*static_cast<std::remove_reference_t<F>*>(o))(std::forward<Args>(a)...));
          }) {}

    // Plain function pointer.
    // What: bind to a plain function pointer.
    // Low-level: pure header code, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    constexpr FnRef(R (*fp)(Args...)) noexcept
        : obj_(reinterpret_cast<void*>(fp)),
          thunk_([](void* o, Args... a) -> R {
              return reinterpret_cast<R (*)(Args...)>(o)(std::forward<Args>(a)...);
          }) {}

    R operator()(Args... a) const {
        return thunk_(obj_, std::forward<Args>(a)...);
    }
    constexpr explicit operator bool() const noexcept { return thunk_ != nullptr; }
};

// What: deduction guide for plain function pointers.
// Low-level: pure header code, no host verbs.
// Cost: no allocations, no locks.
// Thread: any thread, any tick phase.
template <typename R, typename... Args>
FnRef(R (*)(Args...)) -> FnRef<R(Args...)>;

} // namespace fn
