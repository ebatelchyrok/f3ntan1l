#pragma once

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <ranges>
#include <span>
#include <type_traits>
#include <utility>
#include <memory>

#include "fn/crt.hpp"
#include "fn/inplace_vec.hpp"
#include "fn/mem.hpp"
#include "fn/option.hpp"

namespace fn {

template <typename T, size_t InlineN = 16, typename MemPolicy = QuotaPolicy>
class Vec {
    static_assert(InlineN > 0, "fn::Vec requires InlineN > 0 (zero inline storage cannot hold elements)");
    static_assert(InlineN <= static_cast<size_t>(UINT32_MAX), "fn::Vec InlineN exceeds uint32 capacity");

    alignas(T) uint8_t inline_buf_[InlineN * sizeof(T)]{};
    T*       data_ = reinterpret_cast<T*>(inline_buf_);
    uint32_t size_ = 0;
    uint32_t cap_  = static_cast<uint32_t>(InlineN);
    uint32_t mut_  = 0;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsInline() const noexcept { return data_ == reinterpret_cast<const T*>(inline_buf_); }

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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t OwnIndexOf(const T& v) const noexcept {
        const uintptr_t base = reinterpret_cast<uintptr_t>(data_);
        const uintptr_t addr = reinterpret_cast<uintptr_t>(std::addressof(v));
        const uintptr_t span = static_cast<uintptr_t>(size_) * sizeof(T);
        if (addr < base || addr >= base + span) return UINT32_MAX;
        return static_cast<uint32_t>((addr - base) / sizeof(T));
    }

    // P0-14: build the new element in the fresh buffer BEFORE moving the old one (args may alias *this).
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename... Args>
    T& GrowAndEmplace(Args&&... args) {
        FN_ASSERT(cap_ > 0, "fn::Vec has zero capacity");
        FN_ASSERT(cap_ <= UINT32_MAX / 2u, "fn::Vec capacity overflow");
        const uint32_t new_cap = cap_ * 2u;
        FN_ASSERT(new_cap <= SIZE_MAX / sizeof(T), "fn::Vec size overflow");
        T* next = static_cast<T*>(MemPolicy::Alloc(new_cap * sizeof(T), alignof(T)));
        T* slot = ::new (&next[size_]) T(std::forward<Args>(args)...);
        for (uint32_t i = 0; i < size_; ++i) {
            ::new (&next[i]) T(std::move(data_[i]));
            data_[i].~T();
        }
        if (!IsInline()) MemPolicy::Free(data_, cap_ * sizeof(T), alignof(T));
        data_ = next;
        cap_  = new_cap;
        ++size_;
        Bump();
        return *slot;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static void MoveSlot(T& dst, T& src) noexcept(
        std::is_move_assignable_v<T> ? std::is_nothrow_move_assignable_v<T>
                                     : std::is_nothrow_move_constructible_v<T>) {
        if constexpr (std::is_move_assignable_v<T>) {
            dst = std::move(src);
        } else {
            dst.~T();
            ::new (&dst) T(std::move(src));
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Realloc(uint32_t new_cap) {
        FN_ASSERT(new_cap > cap_, "fn::Vec::Realloc requires growth");
        FN_ASSERT(new_cap <= SIZE_MAX / sizeof(T), "fn::Vec size overflow");
        T* next = static_cast<T*>(MemPolicy::Alloc(new_cap * sizeof(T), alignof(T)));
        for (uint32_t i = 0; i < size_; ++i) {
            ::new (&next[i]) T(std::move(data_[i]));
            data_[i].~T();
        }
        if (!IsInline()) MemPolicy::Free(data_, cap_ * sizeof(T), alignof(T));
        data_ = next;
        cap_  = new_cap;
        Bump();
    }

public:
    using value_type = T;
    constexpr Vec() noexcept = default;

    Vec(std::initializer_list<T> init) {
        FN_ASSERT(init.size() <= static_cast<size_t>(UINT32_MAX), "fn::Vec initializer too large");
        Reserve(static_cast<uint32_t>(init.size()));
        for (const T& v : init) Push(v);
    }

    ~Vec() noexcept {
        Clear();
        if (!IsInline()) MemPolicy::Free(data_, cap_ * sizeof(T), alignof(T));
    }

    Vec(const Vec& o) {
        Reserve(o.size_);
        for (uint32_t i = 0; i < o.size_; ++i) ::new (&data_[i]) T(o.data_[i]);
        size_ = o.size_;
    }

    Vec& operator=(const Vec& o) {
        if (this != &o) {
            Clear();
            Reserve(o.size_);
            for (uint32_t i = 0; i < o.size_; ++i) ::new (&data_[i]) T(o.data_[i]);
            size_ = o.size_;
        }
        return *this;
    }

    Vec(Vec&& o) noexcept {
        if (o.IsInline()) {
            data_ = reinterpret_cast<T*>(inline_buf_);
            cap_  = static_cast<uint32_t>(InlineN);
            size_ = o.size_;
            for (uint32_t i = 0; i < size_; ++i) {
                ::new (&data_[i]) T(std::move(o.data_[i]));
                o.data_[i].~T();
            }
        } else {
            data_ = o.data_;
            size_ = o.size_;
            cap_  = o.cap_;
            o.data_ = reinterpret_cast<T*>(o.inline_buf_);
            o.cap_  = static_cast<uint32_t>(InlineN);
        }
        o.size_ = 0;
    }

    Vec& operator=(Vec&& o) noexcept {
        if (this != &o) {
            Clear();
            if (!IsInline()) MemPolicy::Free(data_, cap_ * sizeof(T), alignof(T));
            if (o.IsInline()) {
                data_ = reinterpret_cast<T*>(inline_buf_);
                cap_  = static_cast<uint32_t>(InlineN);
                size_ = o.size_;
                for (uint32_t i = 0; i < size_; ++i) {
                    ::new (&data_[i]) T(std::move(o.data_[i]));
                    o.data_[i].~T();
                }
            } else {
                data_ = o.data_;
                size_ = o.size_;
                cap_  = o.cap_;
                o.data_ = reinterpret_cast<T*>(o.inline_buf_);
                o.cap_  = static_cast<uint32_t>(InlineN);
            }
            o.size_ = 0;
        }
        return *this;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Clear() noexcept {
        for (uint32_t i = 0; i < size_; ++i) data_[i].~T();
        if (size_ > 0) Bump();
        size_ = 0;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reserve(uint32_t want) {
        if (want <= cap_) return;
        uint32_t next = cap_ <= UINT32_MAX / 2u ? cap_ * 2u : UINT32_MAX;
        if (next < want) next = want;
        Realloc(next);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename... Args>
    T& Emplace(Args&&... args) {
        if (size_ >= cap_) return GrowAndEmplace(std::forward<Args>(args)...);
        T* slot = ::new (&data_[size_++]) T(std::forward<Args>(args)...);
        Bump();
        return *slot;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Push(const T& v) {
        if (size_ >= cap_) { GrowAndEmplace(v); return; }
        ::new (&data_[size_]) T(v);
        ++size_;
        Bump();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Push(T&& v) {
        // Self-push (v is our own element) copies: moving would empty the source slot.
        const bool own = OwnIndexOf(v) != UINT32_MAX;
        if (size_ >= cap_) {
            if (own) GrowAndEmplace(static_cast<const T&>(v));
            else GrowAndEmplace(std::move(v));
            return;
        }
        if (own) ::new (&data_[size_]) T(static_cast<const T&>(v));
        else ::new (&data_[size_]) T(std::move(v));
        ++size_;
        Bump();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Pop() {
        FN_ASSERT(size_ > 0, "Vec::Pop on empty vector");
        data_[--size_].~T();
        Bump();
    }

    T&       operator[](size_t i) { FN_ASSERT(i < size_, "Vec index out of bounds"); return data_[i]; }
    const T& operator[](size_t i) const { FN_ASSERT(i < size_, "Vec index out of bounds"); return data_[i]; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint32_t Size() const noexcept { return size_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t   size() const noexcept { return size_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool     Empty() const noexcept { return size_ == 0; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool     empty() const noexcept { return size_ == 0; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T&       Front() noexcept { FN_ASSERT(size_ > 0, "Vec::Front on empty vector"); return data_[0]; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Front() const noexcept { FN_ASSERT(size_ > 0, "Vec::Front on empty vector"); return data_[0]; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T&       Back() noexcept { FN_ASSERT(size_ > 0, "Vec::Back on empty vector"); return data_[size_ - 1]; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Back() const noexcept { FN_ASSERT(size_ > 0, "Vec::Back on empty vector"); return data_[size_ - 1]; }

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
        return Option<T*>{&data_[i]};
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
        return Option<const T*>{&data_[i]};
    }

    // What: std spelling of Push by copy.
    // Low-level: forwards to Push, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void push_back(const T& v) { Push(v); }

    // What: std spelling of Push by move.
    // Low-level: forwards to Push, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void push_back(T&& v) { Push(std::move(v)); }

    // What: raw pointer to the live range for C interop.
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    T* data() noexcept { return data_; }

    // What: const raw pointer to the live range for C interop.
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the vector is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    const T* data() const noexcept { return data_; }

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

    // What: insert a copy at index shifting the tail right, OutOfRange on bad index.
    // Low-level: Reserve plus move-shift inline, no host verbs.
    // Cost: O(size - i) moves, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(size - i) moves, no locks.
    // Source: —
    // Since: —
    Result<void, CapacityError> Insert(size_t i, const T& v)
        requires std::is_copy_constructible_v<T> && std::is_move_constructible_v<T> {
        if (i > size_) return Result<void, CapacityError>::MakeErr(CapacityError::OutOfRange);
        if (i == size_) {
            Push(v);
            return Result<void, CapacityError>::MakeOk();
        }
        if (OwnIndexOf(v) != UINT32_MAX) {
            T tmp(v);
            return Insert(i, tmp);
        }
        Reserve(size_ + 1);
        ::new (&data_[size_]) T(std::move(data_[size_ - 1]));
        for (uint32_t j = size_ - 1; j > static_cast<uint32_t>(i); --j) {
            data_[j].~T();
            ::new (&data_[j]) T(std::move(data_[j - 1]));
        }
        data_[i].~T();
        ::new (&data_[static_cast<uint32_t>(i)]) T(v);
        ++size_;
        Bump();
        return Result<void, CapacityError>::MakeOk();
    }

    // What: remove index i by moving the last element over it, order not kept.
    // Low-level: one MoveSlot inline, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Result<void, CapacityError> RemoveSwap(size_t i) noexcept(
        std::is_nothrow_move_assignable_v<T> || std::is_nothrow_move_constructible_v<T>) {
        if (i >= size_) return Result<void, CapacityError>::MakeErr(CapacityError::OutOfRange);
        if (i + 1 < size_) MoveSlot(data_[i], data_[size_ - 1]);
        data_[--size_].~T();
        Bump();
        return Result<void, CapacityError>::MakeOk();
    }

    // What: append every element of a range (must not alias this vector).
    // Low-level: Push loop, no host verbs.
    // Cost: O(n) pushes, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(n) pushes, no locks.
    // Source: —
    // Since: —
    template <typename U>
    void ExtendFrom(U&& src)
        requires std::is_copy_constructible_v<T> {
        for (auto&& e : src) Push(e);
    }

    // What: keep elements matching pred, drop the rest in place, returns kept count.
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
        std::is_nothrow_invocable_v<Pred, T&> && noexcept(MoveSlot(data_[0], data_[0]))) {
        uint32_t kept = 0;
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) {
                if (kept != i) MoveSlot(data_[kept], data_[i]);
                ++kept;
            }
        }
        for (uint32_t i = kept; i < size_; ++i) data_[i].~T();
        if (kept != size_) Bump();
        const uint32_t out = kept;
        size_ = kept;
        return out;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T*       begin() noexcept { return data_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T*       end() noexcept { return data_ + size_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T* begin() const noexcept { return data_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T* end() const noexcept { return data_ + size_; }
    operator std::span<T>() noexcept { return {data_, size_}; }
    operator std::span<const T>() const noexcept { return {data_, size_}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::span<const T> AsSpan() const noexcept { return {data_, size_}; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::span<T>       AsMutSpan() noexcept { return {data_, size_}; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Option<T> First() const {
        if (size_ == 0) return {};
        return data_[0];
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Option<T> Last() const noexcept(std::is_nothrow_copy_constructible_v<T>) {
        if (size_ == 0) return {};
        return data_[size_ - 1];
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Contains(const T& val) const noexcept {
        for (uint32_t i = 0; i < size_; ++i) {
            if (data_[i] == val) return true;
        }
        return false;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    Option<T> FindIf(Pred&& pred) const noexcept(
        std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) return data_[i];
        }
        return {};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    uint32_t CountIf(Pred&& pred) const noexcept(std::is_nothrow_invocable_v<Pred, const T&>) {
        uint32_t count = 0;
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) ++count;
        }
        return count;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ScoreFn>
    float SumBy(ScoreFn&& fn) const noexcept(std::is_nothrow_invocable_v<ScoreFn, const T&>) {
        float sum = 0.0f;
        for (uint32_t i = 0; i < size_; ++i) {
            sum += static_cast<float>(fn(data_[i]));
        }
        return sum;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    uint32_t RemoveIf(Pred&& pred) noexcept(
        std::is_nothrow_invocable_v<Pred, T&> && noexcept(MoveSlot(data_[0], data_[0]))) {
        uint32_t write_idx = 0;
        for (uint32_t i = 0; i < size_; ++i) {
            if (!pred(data_[i])) {
                if (write_idx != i) MoveSlot(data_[write_idx], data_[i]);
                ++write_idx;
            }
        }
        uint32_t removed = size_ - write_idx;
        for (uint32_t i = write_idx; i < size_; ++i) {
            data_[i].~T();
        }
        size_ = write_idx;
        if (removed > 0) Bump();
        return removed;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Vec<T, 16, ScratchPolicy> Take(size_t max_n) const {
        Vec<T, 16, ScratchPolicy> out;
        uint32_t n = max_n < static_cast<size_t>(size_) ? static_cast<uint32_t>(max_n) : size_;
        out.Reserve(n);
        for (uint32_t i = 0; i < n; ++i) out.Push(data_[i]);
        return out;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename CompareFn>
    static void InplaceMerge(T* a, uint32_t lo, uint32_t mid, uint32_t hi, CompareFn& cmp) noexcept(
        std::is_nothrow_invocable_v<CompareFn, const T&, const T&> &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(a[0], a[0]))) {
        uint32_t i = lo;
        uint32_t j = mid;
        while (i < j && j < hi) {
            if (cmp(a[j], a[i])) {
                T tmp = std::move(a[j]);
                for (uint32_t k = j; k > i; --k) MoveSlot(a[k], a[k - 1]);
                MoveSlot(a[i], tmp);
                ++i;
                ++j;
            } else {
                ++i;
            }
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename CompareFn>
    Vec& StableMergeSort(CompareFn&& cmp) noexcept(
        std::is_nothrow_invocable_v<CompareFn, const T&, const T&> &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(data_[0], data_[0]))) {
        constexpr uint32_t kRun = 32;
        for (uint32_t base = 0; base < size_; base += kRun) {
            uint32_t run_end = base + kRun < size_ ? base + kRun : size_;
            for (uint32_t i = base + 1; i < run_end; ++i) {
                if (!cmp(data_[i], data_[i - 1])) continue;
                T key = std::move(data_[i]);
                uint32_t j = i;
                do {
                    MoveSlot(data_[j], data_[j - 1]);
                    --j;
                } while (j > base && cmp(key, data_[j - 1]));
                MoveSlot(data_[j], key);
            }
        }
        for (uint32_t width = kRun; width < size_;) {
            for (uint32_t lo = 0; lo < size_; lo += 2 * width) {
                uint32_t mid = lo + width < size_ ? lo + width : size_;
                uint32_t hi = lo + 2 * width < size_ ? lo + 2 * width : size_;
                if (mid < hi) InplaceMerge(data_, lo, mid, hi, cmp);
            }
            if (width > size_ / 2) break;
            width *= 2;
        }
        Bump();
        return *this;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename CompareFn>
    Vec& Sort(CompareFn&& cmp) noexcept(
        std::is_nothrow_invocable_v<CompareFn, const T&, const T&> &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(data_[0], data_[0]))) {
        if (size_ <= 32) {
            for (uint32_t i = 1; i < size_; ++i) {
                if (!cmp(data_[i], data_[i - 1])) continue;
                T key = std::move(data_[i]);
                uint32_t j = i;
                do {
                    MoveSlot(data_[j], data_[j - 1]);
                    --j;
                } while (j > 0 && cmp(key, data_[j - 1]));
                MoveSlot(data_[j], key);
            }
            Bump();
            return *this;
        }
        return StableMergeSort(std::forward<CompareFn>(cmp));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename KeyFn>
    Vec& SortBy(KeyFn&& key_fn) noexcept(
        noexcept(key_fn(std::declval<const T&>()) < key_fn(std::declval<const T&>())) &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(data_[0], data_[0]))) {
        return Sort([&](const T& a, const T& b) noexcept(
                        noexcept(key_fn(a) < key_fn(b))) {
            return key_fn(a) < key_fn(b);
        });
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename FnT>
    const Vec& ForEach(FnT&& fn) const noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
        for (uint32_t i = 0; i < size_; ++i) {
            fn(data_[i]);
        }
        return *this;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    Vec<T, 16, ScratchPolicy> Filter(Pred&& pred) const {
        Vec<T, 16, ScratchPolicy> out;
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) out.Push(data_[i]);
        }
        return out;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Mapper>
    auto Map(Mapper&& fn) const -> Vec<std::invoke_result_t<Mapper, const T&>, 16, ScratchPolicy> {
        Vec<std::invoke_result_t<Mapper, const T&>, 16, ScratchPolicy> out;
        out.Reserve(size_);
        for (uint32_t i = 0; i < size_; ++i) out.Push(fn(data_[i]));
        return out;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    bool Any(Pred&& pred) const {
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) return true;
        }
        return false;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    bool All(Pred&& pred) const {
        for (uint32_t i = 0; i < size_; ++i) {
            if (!pred(data_[i])) return false;
        }
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ScoreFn>
    Option<T> MinBy(ScoreFn&& score_fn) const {
        if (size_ == 0) return {};
        uint32_t best_idx = 0;
        auto best_score = score_fn(data_[0]);
        for (uint32_t i = 1; i < size_; ++i) {
            auto s = score_fn(data_[i]);
            if (s < best_score) {
                best_score = s;
                best_idx = i;
            }
        }
        return data_[best_idx];
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ScoreFn>
    Option<T> MaxBy(ScoreFn&& score_fn) const {
        if (size_ == 0) return {};
        uint32_t best_idx = 0;
        auto best_score = score_fn(data_[0]);
        for (uint32_t i = 1; i < size_; ++i) {
            auto s = score_fn(data_[i]);
            if (s > best_score) {
                best_score = s;
                best_idx = i;
            }
        }
        return data_[best_idx];
    }

    template <bool IsConst>
    class CheckedIterator {
        using VecT = std::conditional_t<IsConst, const Vec, Vec>;
        VecT* vec_ = nullptr;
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
            FN_ASSERT(vec_ != nullptr, "Vec checked iterator is null");
            FN_ASSERT(gen_ == vec_->mut_, "Vec checked iterator invalidated by mutation");
        }

        friend class Vec;
        friend class CheckedIterator<true>;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = ptrdiff_t;

        constexpr CheckedIterator() noexcept = default;
        CheckedIterator(VecT* v, uint32_t i) noexcept : vec_(v), i_(i), gen_(v ? v->mut_ : 0) {}

        template <bool WasConst>
        requires (IsConst && !WasConst)
        CheckedIterator(const CheckedIterator<WasConst>& o) noexcept
            : vec_(o.vec_), i_(o.i_), gen_(o.gen_) {}

        // What: snapshot generation of this iterator for debug comparison.
        // Low-level: field load, no host verbs.
        // Cost: O(1), no locks.
        // Thread: any thread.
        uint32_t Gen() const noexcept { return gen_; }

        decltype(auto) operator*() const noexcept {
            Check();
            return (*vec_)[i_];
        }

        auto operator->() const noexcept {
            Check();
            return &(*vec_)[i_];
        }

        CheckedIterator& operator++() noexcept {
            Check();
            ++i_;
            return *this;
        }

        CheckedIterator operator++(int) noexcept {
            CheckedIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const CheckedIterator& o) const noexcept {
            return vec_ == o.vec_ && i_ == o.i_;
        }
    };

    using CheckedIter = CheckedIterator<false>;
    using CheckedConstIter = CheckedIterator<true>;

    // What: checked forward iterator trapping use after mutation.
    // Low-level: index walk with a generation snapshot, no host verbs.
    // Cost: O(1) per step plus one generation compare, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) per step plus one generation compare, no locks.
    // Source: —
    // Since: —
    CheckedIter CheckedBegin() noexcept { return CheckedIter(this, 0); }

    // What: end sentinel matching CheckedBegin().
    // Low-level: constant, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    CheckedIter CheckedEnd() noexcept { return CheckedIter(this, size_); }

    // What: checked const forward iterator trapping use after mutation.
    // Low-level: index walk with a generation snapshot, no host verbs.
    // Cost: O(1) per step plus one generation compare, no locks.
    // Thread: any thread while the vector is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1) per step plus one generation compare, no locks.
    // Source: —
    // Since: —
    CheckedConstIter CheckedBegin() const noexcept { return CheckedConstIter(this, 0); }

    // What: const end sentinel matching CheckedBegin().
    // Low-level: constant, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    CheckedConstIter CheckedEnd() const noexcept { return CheckedConstIter(this, size_); }
};

template <typename T, size_t InlineN = 32>
using TempVec = Vec<T, InlineN, ScratchPolicy>;

template <typename T, size_t N>
using SmallVec = Vec<T, N, QuotaPolicy>;

} // namespace fn

// P0-15: Vec owns its storage, NOT a borrowed_range.
static_assert(!std::ranges::borrowed_range<::fn::Vec<int>>,
              "fn::Vec must not be a borrowed_range: iterators die with the container");
