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
#include "fn/mem.hpp"
#include "fn/option.hpp"

namespace fn {

// ==================== 5. SBO VECTOR WITH FLUENT SCRATCH PIPELINES ====================
template <typename T, size_t InlineN = 16, typename MemPolicy = QuotaPolicy>
class Vec {
    static_assert(InlineN > 0, "fn::Vec requires InlineN > 0 (zero inline storage cannot hold elements)");
    static_assert(InlineN <= static_cast<size_t>(UINT32_MAX), "fn::Vec InlineN exceeds uint32 capacity");

    alignas(T) uint8_t inline_buf_[InlineN * sizeof(T)]{};
    T*       data_ = reinterpret_cast<T*>(inline_buf_);
    uint32_t size_ = 0;
    uint32_t cap_  = static_cast<uint32_t>(InlineN);

    bool IsInline() const noexcept { return data_ == reinterpret_cast<const T*>(inline_buf_); }

    // Index of v when it borrows our own storage, else UINT32_MAX. Pure integer
    // arithmetic, so foreign pointers are safe to test. Lets Push survive Realloc.
    uint32_t OwnIndexOf(const T& v) const noexcept {
        const uintptr_t base = reinterpret_cast<uintptr_t>(data_);
        const uintptr_t addr = reinterpret_cast<uintptr_t>(std::addressof(v));
        const uintptr_t span = static_cast<uintptr_t>(size_) * sizeof(T);
        if (addr < base || addr >= base + span) return UINT32_MAX;
        return static_cast<uint32_t>((addr - base) / sizeof(T));
    }

    void GrowForInsert() {
        FN_ASSERT(cap_ > 0, "fn::Vec has zero capacity");
        FN_ASSERT(cap_ <= UINT32_MAX / 2u, "fn::Vec capacity overflow");
        Realloc(cap_ * 2u);
    }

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
    }

public:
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

    void Clear() noexcept {
        for (uint32_t i = 0; i < size_; ++i) data_[i].~T();
        size_ = 0;
    }

    void Reserve(uint32_t want) {
        if (want <= cap_) return;
        uint32_t next = cap_ <= UINT32_MAX / 2u ? cap_ * 2u : UINT32_MAX;
        if (next < want) next = want;
        Realloc(next);
    }

    template <typename... Args>
    T& Emplace(Args&&... args) {
        // NOTE: args must not borrow our storage across growth; Push guards T for that.
        if (size_ >= cap_) GrowForInsert();
        T* slot = ::new (&data_[size_++]) T(std::forward<Args>(args)...);
        return *slot;
    }

    void Push(const T& v) {
        const uint32_t idx = OwnIndexOf(v);
        if (size_ >= cap_) GrowForInsert();
        // data_[idx] is the relocated element; v itself may dangle past growth.
        ::new (&data_[size_]) T(idx != UINT32_MAX ? data_[idx] : v);
        ++size_;
    }

    void Push(T&& v) {
        const uint32_t idx = OwnIndexOf(v);
        if (size_ >= cap_) GrowForInsert();
        // Self-move keeps the element alive: copy, never move from ourselves.
        ::new (&data_[size_]) T(idx != UINT32_MAX ? data_[idx] : std::move(v));
        ++size_;
    }

    void Pop() {
        FN_ASSERT(size_ > 0, "Vec::Pop on empty vector");
        data_[--size_].~T();
    }

    T&       operator[](size_t i) { FN_ASSERT(i < size_, "Vec index out of bounds"); return data_[i]; }
    const T& operator[](size_t i) const { FN_ASSERT(i < size_, "Vec index out of bounds"); return data_[i]; }

    uint32_t Size() const noexcept { return size_; }
    size_t   size() const noexcept { return size_; }
    bool     Empty() const noexcept { return size_ == 0; }
    bool     empty() const noexcept { return size_ == 0; }

    T&       Front() noexcept { FN_ASSERT(size_ > 0, "Vec::Front on empty vector"); return data_[0]; }
    const T& Front() const noexcept { FN_ASSERT(size_ > 0, "Vec::Front on empty vector"); return data_[0]; }
    T&       Back() noexcept { FN_ASSERT(size_ > 0, "Vec::Back on empty vector"); return data_[size_ - 1]; }
    const T& Back() const noexcept { FN_ASSERT(size_ > 0, "Vec::Back on empty vector"); return data_[size_ - 1]; }

    T*       begin() noexcept { return data_; }
    T*       end() noexcept { return data_ + size_; }
    const T* begin() const noexcept { return data_; }
    const T* end() const noexcept { return data_ + size_; }
    operator std::span<T>() noexcept { return {data_, size_}; }
    operator std::span<const T>() const noexcept { return {data_, size_}; }
    std::span<const T> AsSpan() const noexcept { return {data_, size_}; }
    std::span<T>       AsMutSpan() noexcept { return {data_, size_}; }

    Option<T> First() const {
        if (size_ == 0) return {};
        return data_[0];
    }

    Option<T> Last() const noexcept(std::is_nothrow_copy_constructible_v<T>) {
        if (size_ == 0) return {};
        return data_[size_ - 1];
    }

    bool Contains(const T& val) const noexcept {
        for (uint32_t i = 0; i < size_; ++i) {
            if (data_[i] == val) return true;
        }
        return false;
    }

    template <typename Pred>
    Option<T> FindIf(Pred&& pred) const noexcept(
        std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) return data_[i];
        }
        return {};
    }

    template <typename Pred>
    uint32_t CountIf(Pred&& pred) const noexcept(std::is_nothrow_invocable_v<Pred, const T&>) {
        uint32_t count = 0;
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) ++count;
        }
        return count;
    }

    template <typename ScoreFn>
    float SumBy(ScoreFn&& fn) const noexcept(std::is_nothrow_invocable_v<ScoreFn, const T&>) {
        float sum = 0.0f;
        for (uint32_t i = 0; i < size_; ++i) {
            sum += static_cast<float>(fn(data_[i]));
        }
        return sum;
    }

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
        return removed;
    }

    Vec<T, 16, ScratchPolicy> Take(size_t max_n) const {
        Vec<T, 16, ScratchPolicy> out;
        uint32_t n = max_n < static_cast<size_t>(size_) ? static_cast<uint32_t>(max_n) : size_;
        out.Reserve(n);
        for (uint32_t i = 0; i < n; ++i) out.Push(data_[i]);
        return out;
    }

    template <typename CompareFn>
    static void InplaceMerge(T* a, uint32_t lo, uint32_t mid, uint32_t hi, CompareFn& cmp) noexcept(
        std::is_nothrow_invocable_v<CompareFn, const T&, const T&> &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(a[0], a[0]))) {
        // Stable in-place merge of [lo, mid) and [mid, hi) by single-element
        // rotation. Ties resolve left-first, so equal elements keep order.
        // Allocation-free by design; intended for script-sized ranges.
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

    template <typename CompareFn>
    Vec& StableMergeSort(CompareFn&& cmp) noexcept(
        std::is_nothrow_invocable_v<CompareFn, const T&, const T&> &&
        std::is_nothrow_move_constructible_v<T> &&
        noexcept(MoveSlot(data_[0], data_[0]))) {
        // Insertion runs of 32, then bottom-up in-place stable merges.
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
        return *this;
    }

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
            return *this;
        }
        return StableMergeSort(std::forward<CompareFn>(cmp));
    }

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

    template <typename FnT>
    const Vec& ForEach(FnT&& fn) const noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
        for (uint32_t i = 0; i < size_; ++i) {
            fn(data_[i]);
        }
        return *this;
    }

    template <typename Pred>
    Vec<T, 16, ScratchPolicy> Filter(Pred&& pred) const {
        Vec<T, 16, ScratchPolicy> out;
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) out.Push(data_[i]);
        }
        return out;
    }

    template <typename Mapper>
    auto Map(Mapper&& fn) const -> Vec<std::invoke_result_t<Mapper, const T&>, 16, ScratchPolicy> {
        Vec<std::invoke_result_t<Mapper, const T&>, 16, ScratchPolicy> out;
        out.Reserve(size_);
        for (uint32_t i = 0; i < size_; ++i) out.Push(fn(data_[i]));
        return out;
    }

    template <typename Pred>
    bool Any(Pred&& pred) const {
        for (uint32_t i = 0; i < size_; ++i) {
            if (pred(data_[i])) return true;
        }
        return false;
    }

    template <typename Pred>
    bool All(Pred&& pred) const {
        for (uint32_t i = 0; i < size_; ++i) {
            if (!pred(data_[i])) return false;
        }
        return true;
    }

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
};

template <typename T, size_t InlineN = 32>
using TempVec = Vec<T, InlineN, ScratchPolicy>;

// AGENTS.md section 3: canonical small-buffer vector alias. Semantically
// identical to Vec<T, N> (which already defaults to QuotaPolicy); the name
// documents the inline-first intent for COFF/.obj scripts.
template <typename T, size_t N>
using SmallVec = Vec<T, N, QuotaPolicy>;

} // namespace fn

namespace std::ranges {
template <typename T, size_t N, typename P>
inline constexpr bool enable_borrowed_range<::fn::Vec<T, N, P>> = true;
} // namespace std::ranges
