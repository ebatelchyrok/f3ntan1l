#pragma once

// fn::InplaceVec<T, N>: heapless fixed-capacity vector (SAM-180, plan v3 F-03).
// Owns N slots inline, never touches the heap: overflow is a Result error,
// never a silent drop or a panic. Copying is deleted (Clone() is explicit);
// moving is cheap. Follows the shared container contract: std + fn names,
// At(i) -> Option, FN_ASSERT bounds, mutation generation for iterators.

#include "fn/crt.hpp"
#include "fn/error_traits.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace fn {

enum class CapacityError : uint8_t { Full = 0, OutOfRange = 1 };

// What: human-readable text for the capacity error value.
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — no allocations, no locks, constexpr.
// Source: —
// Since: —
constexpr const char* Describe(CapacityError e) noexcept {
    switch (e) {
    case CapacityError::Full: return "inplace container full";
    case CapacityError::OutOfRange: return "index out of range";
    }
    return "unknown CapacityError";
}

template <> struct ErrorTraits<CapacityError> {
    // What: error standing in for an empty awaited Option.
    // Low-level: constant, no host verbs.
    // Cost: no allocations, no locks, constexpr.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocations, no locks, constexpr.
    // Source: —
    // Since: —
    static constexpr CapacityError EmptyOption() noexcept { return CapacityError::OutOfRange; }
    // What: error standing in for coroutine out-of-memory.
    // Low-level: constant, no host verbs.
    // Cost: no allocations, no locks, constexpr.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocations, no locks, constexpr.
    // Source: —
    // Since: —
    static constexpr CapacityError OutOfMemory() noexcept { return CapacityError::Full; }
};

template <typename T, size_t N>
class InplaceVec {
    static_assert(N > 0, "fn::InplaceVec capacity must be > 0");
    static_assert(N <= static_cast<size_t>(UINT32_MAX), "fn::InplaceVec capacity exceeds uint32");

    alignas(T) uint8_t buf_[N * sizeof(T)]{};
    uint32_t size_ = 0;
    uint32_t mut_ = 0;

    // What: address of slot i (live or reserved), no checks.
    // Low-level: pointer arithmetic, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    T* Slot(uint32_t i) noexcept { return reinterpret_cast<T*>(buf_) + i; }

    // What: const address of slot i (live or reserved), no checks.
    // Low-level: pointer arithmetic, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the vector is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    const T* Slot(uint32_t i) const noexcept { return reinterpret_cast<const T*>(buf_) + i; }

    // What: bump the mutation generation after a mutating op.
    // Low-level: counter increment, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    void Bump() noexcept { ++mut_; }

    // What: live index of v when it points into our own storage, else UINT32_MAX.
    // Low-level: address range compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    uint32_t OwnIndexOf(const T& v) const noexcept {
        const uintptr_t base = reinterpret_cast<uintptr_t>(buf_);
        const uintptr_t addr = reinterpret_cast<uintptr_t>(std::addressof(v));
        const uintptr_t span = static_cast<uintptr_t>(size_) * sizeof(T);
        if (addr < base || addr >= base + span) return UINT32_MAX;
        return static_cast<uint32_t>((addr - base) / sizeof(T));
    }

public:
    using value_type = T;

    // What: empty vector, no elements constructed.
    // Low-level: zero-fill of the inline header only, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread, any tick phase.
    constexpr InplaceVec() noexcept = default;

    // What: destroy live elements, keep capacity (trivial when T is trivially
    // destructible, so literal aggregates holding InplaceVec stay constexpr).
    // Low-level: runs T dtors inline, no host verbs.
    // Cost: O(size) destructor calls, no locks.
    // Thread: owning thread only.
    ~InplaceVec() requires std::is_trivially_destructible_v<T> = default;
    ~InplaceVec() noexcept { Clear(); }

    InplaceVec(const InplaceVec&) = delete;
    InplaceVec& operator=(const InplaceVec&) = delete;

    // What: move elements into a new vector, source left empty.
    // Low-level: placement-move inline, no host verbs.
    // Cost: O(size) moves, no locks.
    // Thread: owning thread only.
    InplaceVec(InplaceVec&& o) noexcept(std::is_nothrow_move_constructible_v<T>) {
        for (uint32_t i = 0; i < o.size_; ++i) ::new (Slot(i)) T(std::move(*o.Slot(i)));
        size_ = o.size_;
        o.Clear();
    }

    // What: move-assign, destroying current elements first.
    // Low-level: placement-move inline, no host verbs.
    // Cost: O(size) moves, no locks.
    // Thread: owning thread only.
    InplaceVec& operator=(InplaceVec&& o) noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (this != &o) {
            Clear();
            for (uint32_t i = 0; i < o.size_; ++i) ::new (Slot(i)) T(std::move(*o.Slot(i)));
            size_ = o.size_;
            o.Clear();
            Bump();
        }
        return *this;
    }

    // What: explicit deep copy, fails to compile when T is not copyable.
    // Low-level: placement-copy inline, no host verbs.
    // Cost: O(size) copies, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(size) copies, no locks.
    // Source: —
    // Since: —
    InplaceVec Clone() const noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        InplaceVec out;
        for (uint32_t i = 0; i < size_; ++i) ::new (out.Slot(i)) T(*Slot(i));
        out.size_ = size_;
        return out;
    }

    // What: destroy all elements, keep storage and generation bumped.
    // Low-level: runs T dtors inline, no host verbs.
    // Cost: O(size) destructor calls, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(size) destructor calls, no locks.
    // Source: —
    // Since: —
    void Clear() noexcept {
        for (uint32_t i = 0; i < size_; ++i) Slot(i)->~T();
        if (size_ > 0) Bump();
        size_ = 0;
    }

    // What: append a copy, Full error when no slot is left.
    // Low-level: placement-copy inline, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Result<void, CapacityError> Push(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        if (size_ >= N) return Result<void, CapacityError>::MakeErr(CapacityError::Full);
        ::new (Slot(size_)) T(v);
        ++size_;
        Bump();
        return Result<void, CapacityError>::MakeOk();
    }

    // What: append by move, Full error when no slot is left.
    // Low-level: placement-move inline, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Result<void, CapacityError> Push(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (size_ >= N) return Result<void, CapacityError>::MakeErr(CapacityError::Full);
        ::new (Slot(size_)) T(std::move(v));
        ++size_;
        Bump();
        return Result<void, CapacityError>::MakeOk();
    }

    // What: std spelling of Push (same overflow Result).
    // Low-level: forwards to Push, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Result<void, CapacityError> push_back(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        return Push(v);
    }

    // What: std spelling of Push by move (same overflow Result).
    // Low-level: forwards to Push, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Result<void, CapacityError> push_back(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        return Push(std::move(v));
    }

    // What: build an element in place, Full error when no slot is left.
    // Low-level: placement-new inline, no host verbs.
    // Cost: O(1) plus the T constructor, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) plus the T constructor, no locks.
    // Source: —
    // Since: —
    template <typename... Args>
    Result<T*, CapacityError> Emplace(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
        if (size_ >= N) return Result<T*, CapacityError>::MakeErr(CapacityError::Full);
        T* p = ::new (Slot(size_)) T(std::forward<Args>(args)...);
        ++size_;
        Bump();
        return Result<T*, CapacityError>::MakeOk(p);
    }

    // What: insert at index shifting the tail right, Full/OutOfRange errors.
    // Low-level: move-shift inline, no host verbs.
    // Cost: O(size - i) moves, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(size - i) moves, no locks.
    // Source: —
    // Since: —
    Result<void, CapacityError> Insert(uint32_t i, const T& v) noexcept(
        std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_move_constructible_v<T>)
        requires std::is_copy_constructible_v<T> && std::is_move_constructible_v<T> {
        if (i > size_) return Result<void, CapacityError>::MakeErr(CapacityError::OutOfRange);
        if (i == size_) return Push(v);
        if (OwnIndexOf(v) != UINT32_MAX) {
            T tmp(v);
            return Insert(i, tmp);
        }
        if (size_ >= N) return Result<void, CapacityError>::MakeErr(CapacityError::Full);
        ::new (Slot(size_)) T(std::move(*Slot(size_ - 1)));
        for (uint32_t j = size_ - 1; j > i; --j) {
            Slot(j)->~T();
            ::new (Slot(j)) T(std::move(*Slot(j - 1)));
        }
        Slot(i)->~T();
        ::new (Slot(i)) T(v);
        ++size_;
        Bump();
        return Result<void, CapacityError>::MakeOk();
    }

    // What: drop the last element, no-op guard via FN_ASSERT on empty.
    // Low-level: runs one T dtor inline, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    void Pop() noexcept {
        FN_ASSERT(size_ > 0, "InplaceVec::Pop on empty vector");
        Slot(--size_)->~T();
        Bump();
    }

    // What: unchecked element access, FN_ASSERT bounds in every build.
    // Low-level: pointer arithmetic, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    T& operator[](size_t i) noexcept {
        FN_ASSERT(i < size_, "InplaceVec index out of bounds");
        return *Slot(static_cast<uint32_t>(i));
    }

    // What: unchecked const element access, FN_ASSERT bounds in every build.
    // Low-level: pointer arithmetic, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the vector is not mutated.
    const T& operator[](size_t i) const noexcept {
        FN_ASSERT(i < size_, "InplaceVec index out of bounds");
        return *Slot(static_cast<uint32_t>(i));
    }

    // What: checked element access, empty Option when out of range.
    // Low-level: bounds compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Option<T*> At(size_t i) noexcept {
        if (i >= size_) return {};
        return Option<T*>{Slot(static_cast<uint32_t>(i))};
    }

    // What: checked const element access, empty Option when out of range.
    // Low-level: bounds compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the vector is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Option<const T*> At(size_t i) const noexcept {
        if (i >= size_) return {};
        return Option<const T*>{Slot(static_cast<uint32_t>(i))};
    }

    // What: live element count, fn spelling.
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    uint32_t Len() const noexcept { return size_; }

    // What: live element count, std spelling.
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    size_t size() const noexcept { return size_; }

    // What: live element count, sized spelling.
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    uint32_t Size() const noexcept { return size_; }

    // What: compile-time capacity.
    // Low-level: constant, no host verbs.
    // Cost: free.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: free.
    // Source: —
    // Since: —
    static constexpr size_t Capacity() noexcept { return N; }

    // What: pointer to the inline base; live prefix is [0, Size()).
    // Low-level: header address, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the vector is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    T* Data() noexcept { return reinterpret_cast<T*>(buf_); }

    // What: const pointer to the inline base.
    // Low-level: header address, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the vector is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    const T* Data() const noexcept { return reinterpret_cast<const T*>(buf_); }

    // What: true when no elements are live, fn spelling.
    // Low-level: header compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    bool IsEmpty() const noexcept { return size_ == 0; }

    // What: true when no elements are live, std spelling.
    // Low-level: header compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    bool empty() const noexcept { return size_ == 0; }

    // What: first element, FN_ASSERT on empty.
    // Low-level: pointer deref, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    T& Front() noexcept {
        FN_ASSERT(size_ > 0, "InplaceVec::Front on empty vector");
        return *Slot(0);
    }

    // What: last element, FN_ASSERT on empty.
    // Low-level: pointer deref, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    T& Back() noexcept {
        FN_ASSERT(size_ > 0, "InplaceVec::Back on empty vector");
        return *Slot(size_ - 1);
    }

    // What: copy of the first element, empty Option when empty.
    // Low-level: one copy, no host verbs.
    // Cost: O(1) plus the T copy, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) plus the T copy, no locks.
    // Source: —
    // Since: —
    Option<T> First() const {
        if (size_ == 0) return {};
        return *Slot(0);
    }

    // What: copy of the last element, empty Option when empty.
    // Low-level: one copy, no host verbs.
    // Cost: O(1) plus the T copy, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) plus the T copy, no locks.
    // Source: —
    // Since: —
    Option<T> Last() const noexcept(std::is_nothrow_copy_constructible_v<T>) {
        if (size_ == 0) return {};
        return *Slot(size_ - 1);
    }

    // What: true when an element compares equal to val.
    // Low-level: linear compare, no host verbs.
    // Cost: O(size) comparisons, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(size) comparisons, no locks.
    // Source: —
    // Since: —
    bool Contains(const T& val) const noexcept {
        for (uint32_t i = 0; i < size_; ++i) {
            if (*Slot(i) == val) return true;
        }
        return false;
    }

    // What: remove index i by moving the last element over it, order not kept.
    // Low-level: one move-assign inline, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Result<void, CapacityError> RemoveSwap(uint32_t i) noexcept(
        std::is_nothrow_move_assignable_v<T> || std::is_nothrow_move_constructible_v<T>) {
        if (i >= size_) return Result<void, CapacityError>::MakeErr(CapacityError::OutOfRange);
        if (i + 1 < size_) {
            if constexpr (std::is_move_assignable_v<T>) {
                *Slot(i) = std::move(*Slot(size_ - 1));
            } else {
                Slot(i)->~T();
                ::new (Slot(i)) T(std::move(*Slot(size_ - 1)));
            }
        }
        Slot(--size_)->~T();
        Bump();
        return Result<void, CapacityError>::MakeOk();
    }

    // What: append every element of a range, stops with Full at capacity.
    // Low-level: placement-copy loop inline, no host verbs.
    // Cost: O(n) copies, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(n) copies, no locks.
    // Source: —
    // Since: —
    template <typename U>
    Result<void, CapacityError> ExtendFrom(U&& src) noexcept(
        std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        const uint32_t start = size_;
        for (const T& v : src) {
            if (size_ >= N) {
                if (size_ != start) Bump();
                return Result<void, CapacityError>::MakeErr(CapacityError::Full);
            }
            ::new (Slot(size_)) T(v);
            ++size_;
        }
        if (size_ != start) Bump();
        return Result<void, CapacityError>::MakeOk();
    }

    // What: keep elements matching pred, drop the rest in place.
    // Low-level: predicate sweep with move-compact, no host verbs.
    // Cost: O(size) predicate calls plus moves, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(size) predicate calls plus moves, no locks.
    // Source: —
    // Since: —
    template <typename Pred>
    uint32_t RetainIf(Pred&& pred) noexcept(
        std::is_nothrow_invocable_v<Pred, const T&> &&
        (std::is_nothrow_move_assignable_v<T> || std::is_nothrow_move_constructible_v<T>)) {
        uint32_t kept = 0;
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(*Slot(i))) {
                if (kept != i) {
                    if constexpr (std::is_move_assignable_v<T>) {
                        *Slot(kept) = std::move(*Slot(i));
                    } else {
                        Slot(kept)->~T();
                        ::new (Slot(kept)) T(std::move(*Slot(i)));
                    }
                }
                ++kept;
            }
        }
        for (uint32_t i = kept; i < size_; ++i) Slot(i)->~T();
        if (kept != size_) Bump();
        size_ = kept;
        return kept;
    }

    // What: mutation generation, bumps on every mutating op.
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    uint32_t Mutation() const noexcept { return mut_; }

    template <bool IsConst>
    class BasicIterator {
        using VecT = std::conditional_t<IsConst, const InplaceVec, InplaceVec>;
        VecT* v_ = nullptr;
        uint32_t i_ = 0;
        uint32_t gen_ = 0;

        // What: trap on use after the vector was mutated.
        // Low-level: generation compare, no host verbs.
        // Cost: one branch, no locks.
        // Thread: owning thread only.
        // Unit: —
        // Thread level: Any
        // Phase: —
        // Price: Cheap — one branch, no locks.
        // Source: —
        // Since: —
        void Check() const noexcept {
            FN_ASSERT(v_ != nullptr, "InplaceVec iterator is null");
            FN_ASSERT(gen_ == v_->mut_, "InplaceVec iterator invalidated by mutation");
        }

        friend class InplaceVec;
        friend class BasicIterator<true>;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = ptrdiff_t;

        constexpr BasicIterator() noexcept = default;
        BasicIterator(VecT* v, uint32_t i) noexcept : v_(v), i_(i), gen_(v ? v->mut_ : 0) {}

        template <bool WasConst>
        requires (IsConst && !WasConst)
        BasicIterator(const BasicIterator<WasConst>& o) noexcept
            : v_(o.v_), i_(o.i_), gen_(o.gen_) {}

        // What: snapshot generation of this iterator for debug comparison.
        // Low-level: field load, no host verbs.
        // Cost: O(1), no locks.
        // Thread: any thread.
        uint32_t Gen() const noexcept { return gen_; }

        decltype(auto) operator*() const noexcept {
            Check();
            return (*v_)[i_];
        }

        auto operator->() const noexcept {
            Check();
            return &(*v_)[i_];
        }

        BasicIterator& operator++() noexcept {
            Check();
            ++i_;
            return *this;
        }

        BasicIterator operator++(int) noexcept {
            BasicIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const BasicIterator& o) const noexcept {
            return v_ == o.v_ && i_ == o.i_;
        }
    };

    using Iterator = BasicIterator<false>;
    using ConstIterator = BasicIterator<true>;

    // What: checked forward iterator over live elements.
    // Low-level: index walk with a generation snapshot, no host verbs.
    // Cost: O(1) per step plus one generation compare, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) per step plus one generation compare, no locks.
    // Source: —
    // Since: —
    Iterator begin() noexcept { return Iterator(this, 0); }

    // What: end sentinel matching begin().
    // Low-level: constant, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Iterator end() noexcept { return Iterator(this, size_); }

    // What: checked const forward iterator over live elements.
    // Low-level: index walk with a generation snapshot, no host verbs.
    // Cost: O(1) per step plus one generation compare, no locks.
    // Thread: any thread while the vector is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) per step plus one generation compare, no locks.
    // Source: —
    // Since: —
    ConstIterator begin() const noexcept { return ConstIterator(this, 0); }

    // What: const end sentinel matching begin().
    // Low-level: constant, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    ConstIterator end() const noexcept { return ConstIterator(this, size_); }

    // What: const end sentinel for explicit const iteration.
    // Low-level: constant, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }

    // What: const end sentinel for explicit const iteration.
    // Low-level: constant, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    ConstIterator cend() const noexcept { return ConstIterator(this, size_); }
};

} // namespace fn
