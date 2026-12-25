#pragma once

// fn::FnRef<Sig>: non-owning reference to a callable (P0792 function_ref).
// Two pointers, no allocation, trivially copyable. The referenced callable
// must outlive the FnRef: take it as a parameter, never store it.
// fn::InplaceFunction<Sig, N>: owning callback without the heap (alias over
// fn::InplaceFn); an oversized capture fails to compile, never allocates.
// fn::UniqueFunction<Sig, A>: owning move-only callback on allocator A.

#include "fn/crt.hpp"
#include "fn/fn.hpp"
#include "fn/mem.hpp"

#include <cstddef>
#include <new>
#include <type_traits>
#include <utility>

namespace fn {

template <typename Sig> class FnRef;
template <typename Sig, typename MemPolicy = QuotaPolicy> class UniqueFunction;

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
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — no allocations, no locks.
// Source: —
// Since: —
template <typename R, typename... Args>
FnRef(R (*)(Args...)) -> FnRef<R(Args...)>;

static_assert(sizeof(FnRef<void()>) == 2 * sizeof(void*),
              "fn::FnRef must stay two pointers (16 bytes on x64)");

// What: plan-v3 spelling of the heapless owning callback.
// Low-level: alias over fn::InplaceFn, no host verbs.
// Cost: no allocations beyond the inline buffer, no locks.
// Thread: any thread, any tick phase.
template <typename Sig, size_t N>
using InplaceFunction = InplaceFn<Sig, N>;

// What: owning move-only callback on allocator Policy (heap fallback allowed).
// Low-level: type-erased vtable plus one policy Alloc/Free pair, no host verbs.
// Cost: one allocation per non-empty instance, no locks.
// Thread: owning thread for mutation, any thread for const call.
template <typename R, typename... Args, typename MemPolicy>
class UniqueFunction<R(Args...), MemPolicy> {
    struct VTable {
        R (*call)(void*, Args...);
        void (*destroy)(void*) noexcept;
    };

    // What: shared vtable for one stored callable type.
    // Low-level: function-local static, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocations, no locks.
    // Source: —
    // Since: —
    template <typename D>
    static const VTable* GetVTable() noexcept {
        static constexpr VTable kVt{
            [](void* o, Args... a) -> R {
                return static_cast<R>((*static_cast<D*>(o))(std::forward<Args>(a)...));
            },
            [](void* o) noexcept { static_cast<D*>(o)->~D(); },
        };
        return &kVt;
    }

    void* obj_ = nullptr;
    const VTable* vt_ = nullptr;
    size_t bytes_ = 0;
    size_t align_ = 0;

public:
    // What: empty function (operator bool is false).
    // Low-level: null header, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread.
    constexpr UniqueFunction() noexcept = default;

    // What: take ownership of any callable via one policy allocation.
    // Low-level: policy Alloc plus placement-move, no host verbs.
    // Cost: one allocation, no locks.
    // Thread: owning thread only.
    template <typename F>
        requires(!std::is_same_v<std::remove_cvref_t<F>, UniqueFunction> &&
                 std::is_invocable_r_v<R, F&, Args...>)
    UniqueFunction(F&& f) {
        using Decayed = std::decay_t<F>;
        static_assert(!std::is_same_v<Decayed, UniqueFunction>,
                      "fn::UniqueFunction must be moved, never wrapped");
        void* mem = MemPolicy::Alloc(sizeof(Decayed), alignof(Decayed));
        ::new (mem) Decayed(std::forward<F>(f));
        obj_ = mem;
        vt_ = GetVTable<Decayed>();
        bytes_ = sizeof(Decayed);
        align_ = alignof(Decayed);
    }

    UniqueFunction(const UniqueFunction&) = delete;
    UniqueFunction& operator=(const UniqueFunction&) = delete;

    // What: transfer ownership, source left empty.
    // Low-level: pointer steal, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    UniqueFunction(UniqueFunction&& o) noexcept
        : obj_(o.obj_), vt_(o.vt_), bytes_(o.bytes_), align_(o.align_) {
        o.obj_ = nullptr;
        o.vt_ = nullptr;
        o.bytes_ = 0;
        o.align_ = 0;
    }

    // What: transfer ownership, destroying the current target first.
    // Low-level: destroy plus policy Free, then pointer steal, no host verbs.
    // Cost: O(1) plus one T destructor, no locks.
    // Thread: owning thread only.
    UniqueFunction& operator=(UniqueFunction&& o) noexcept {
        if (this != &o) {
            Reset();
            obj_ = o.obj_;
            vt_ = o.vt_;
            bytes_ = o.bytes_;
            align_ = o.align_;
            o.obj_ = nullptr;
            o.vt_ = nullptr;
            o.bytes_ = 0;
            o.align_ = 0;
        }
        return *this;
    }

    // What: destroy the target and release the policy block.
    // Low-level: vtable destroy plus one policy Free, no host verbs.
    // Cost: O(1) plus one T destructor, no locks.
    // Thread: owning thread only.
    ~UniqueFunction() noexcept { Reset(); }

    // What: drop the target when one is held.
    // Low-level: vtable destroy plus one policy Free, no host verbs.
    // Cost: O(1) plus one T destructor, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) plus one T destructor, no locks.
    // Source: —
    // Since: —
    void Reset() noexcept {
        if (obj_ != nullptr) {
            vt_->destroy(obj_);
            MemPolicy::Free(obj_, bytes_, align_);
            obj_ = nullptr;
            vt_ = nullptr;
            bytes_ = 0;
            align_ = 0;
        }
    }

    // What: call the held target, FN_ASSERT on empty.
    // Low-level: one vtable indirection, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the owner does not mutate.
    R operator()(Args... a) const {
        FN_ASSERT(vt_ != nullptr, "Calling empty fn::UniqueFunction");
        return vt_->call(obj_, std::forward<Args>(a)...);
    }

    // What: true when a target is held.
    // Low-level: null compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    constexpr explicit operator bool() const noexcept { return vt_ != nullptr; }
};

} // namespace fn
