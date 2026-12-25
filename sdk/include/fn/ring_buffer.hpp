#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <span>
#include <type_traits>
#include <utility>

#include "fn/crt.hpp"
#include "fn/option.hpp"

namespace fn {

template <typename T, size_t Capacity>
class RingBuffer {
    static_assert(Capacity > 0, "RingBuffer capacity must be > 0");

    union Slot {
        constexpr Slot() noexcept {}
        ~Slot() noexcept {}
        alignas(T) unsigned char mem[sizeof(T)]{};
    };

    Slot   slots_[Capacity]{};
    size_t head_  = 0;
    size_t count_ = 0;
    uint32_t mut_ = 0;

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
    T* SlotAt(size_t phys) noexcept {
        return reinterpret_cast<T*>(slots_[phys].mem);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T* SlotAt(size_t phys) const noexcept {
        return reinterpret_cast<const T*>(slots_[phys].mem);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t PhysAt(size_t idx) const noexcept {
        size_t start = (count_ == Capacity) ? head_ : 0;
        return (start + idx) % Capacity;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    T& ElemAt(size_t idx) noexcept {
        FN_ASSERT(idx < count_, "RingBuffer index out of bounds");
        return *SlotAt(PhysAt(idx));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& ElemAt(size_t idx) const noexcept {
        FN_ASSERT(idx < count_, "RingBuffer index out of bounds");
        return *SlotAt(PhysAt(idx));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void DestroyAll() noexcept {
        for (size_t i = 0; i < count_; ++i)
            SlotAt(PhysAt(i))->~T();
    }

public:
    template <bool IsConst>
    class BasicIterator {
        using RbPtr = std::conditional_t<IsConst, const RingBuffer*, RingBuffer*>;
        RbPtr  rb_  = nullptr;
        size_t idx_ = 0;
        uint32_t gen_ = 0;

        // What: trap on use after the buffer was mutated.
        // Low-level: generation compare, no host verbs.
        // Cost: one branch, no locks.
        // Thread: owning thread only.
        void Check() const noexcept {
            FN_ASSERT(rb_ != nullptr, "RingBuffer iterator is null");
            FN_ASSERT(gen_ == rb_->mut_, "RingBuffer iterator invalidated by mutation");
        }

        friend class RingBuffer;
        friend class BasicIterator<true>;

    public:
        using iterator_category = std::forward_iterator_tag;
        using iterator_concept  = std::forward_iterator_tag;
        using value_type        = T;
        using difference_type   = ptrdiff_t;
        using reference         = std::conditional_t<IsConst, const T&, T&>;
        using pointer           = std::conditional_t<IsConst, const T*, T*>;

        constexpr BasicIterator() noexcept = default;
        constexpr BasicIterator(RbPtr rb, size_t idx) noexcept
            : rb_(rb), idx_(idx), gen_(rb ? rb->mut_ : 0) {}

        template <bool OtherConst>
        requires (IsConst && !OtherConst)
        constexpr BasicIterator(const BasicIterator<OtherConst>& o) noexcept
            : rb_(o.rb_), idx_(o.idx_), gen_(o.gen_) {}

        // What: snapshot generation of this iterator for debug comparison.
        // Low-level: field load, no host verbs.
        // Cost: O(1), no locks.
        // Thread: any thread.
        uint32_t Gen() const noexcept { return gen_; }

        reference operator*() const noexcept { Check(); return rb_->ElemAt(idx_); }
        pointer   operator->() const noexcept { Check(); return &rb_->ElemAt(idx_); }

        BasicIterator& operator++() noexcept { Check(); ++idx_; return *this; }
        BasicIterator  operator++(int) noexcept { auto tmp = *this; ++(*this); return tmp; }

        bool operator==(const BasicIterator& o) const noexcept {
            return rb_ == o.rb_ && idx_ == o.idx_;
        }
    };

    using Iterator      = BasicIterator<false>;
    using ConstIterator = BasicIterator<true>;

    constexpr RingBuffer() noexcept = default;

    ~RingBuffer() noexcept { DestroyAll(); }

    RingBuffer(const RingBuffer&) = delete;
    RingBuffer& operator=(const RingBuffer&) = delete;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Push(const T& val) noexcept(std::is_nothrow_copy_constructible_v<T>) {
        if (count_ == Capacity)
            SlotAt(head_)->~T();
        else
            ++count_;
        ::new (static_cast<void*>(SlotAt(head_))) T(val);
        head_ = (head_ + 1) % Capacity;
        Bump();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Push(T&& val) noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (count_ == Capacity)
            SlotAt(head_)->~T();
        else
            ++count_;
        ::new (static_cast<void*>(SlotAt(head_))) T(std::move(val));
        head_ = (head_ + 1) % Capacity;
        Bump();
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename... Args>
    T& Emplace(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
        if (count_ == Capacity)
            SlotAt(head_)->~T();
        else
            ++count_;
        T* p = ::new (static_cast<void*>(SlotAt(head_))) T(std::forward<Args>(args)...);
        head_ = (head_ + 1) % Capacity;
        Bump();
        return *p;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t CopyTo(std::span<T> dst) const noexcept(std::is_nothrow_copy_assignable_v<T>) {
        const size_t n = count_ < dst.size() ? count_ : dst.size();
        for (size_t i = 0; i < n; ++i)
            dst[i] = ElemAt(i);
        return n;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    size_t Size() const noexcept { return count_; }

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
    size_t Len() const noexcept { return count_; }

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
    Option<T*> At(size_t idx) noexcept {
        if (idx >= count_) return {};
        return Option<T*>{&ElemAt(idx)};
    }

    // What: checked const element access, empty Option when out of range.
    // Low-level: bounds compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the buffer is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Option<const T*> At(size_t idx) const noexcept {
        if (idx >= count_) return {};
        return Option<const T*>{&ElemAt(idx)};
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

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr size_t MaxCapacity() noexcept { return Capacity; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool   Empty() const noexcept { return count_ == 0; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool   Full() const noexcept { return count_ == Capacity; }
    // What: destroy all elements, keep capacity.
    // Low-level: T dtors only, no host verbs.
    // Cost: O(count) destructor calls, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(count) destructor calls, no locks.
    // Source: —
    // Since: —
    void   Clear() noexcept {
        if (count_ > 0) Bump();
        DestroyAll();
        head_ = 0;
        count_ = 0;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Latest() const {
        FN_ASSERT(count_ > 0, "RingBuffer::Latest on empty buffer");
        return *SlotAt((head_ + Capacity - 1) % Capacity);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const T& Oldest() const {
        FN_ASSERT(count_ > 0, "RingBuffer::Oldest on empty buffer");
        size_t idx = (count_ == Capacity) ? head_ : 0;
        return *SlotAt(idx);
    }

    const T& operator[](size_t idx) const {
        return ElemAt(idx);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Iterator      begin() noexcept { return Iterator(this, 0); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Iterator      end() noexcept { return Iterator(this, count_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ConstIterator end() const noexcept { return ConstIterator(this, count_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    ConstIterator cend() const noexcept { return ConstIterator(this, count_); }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename Pred>
    Option<T> FindLastIf(Pred&& pred) const noexcept(
        std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
        for (size_t i = count_; i > 0; --i) {
            const T& item = ElemAt(i - 1);
            if (pred(item)) return item;
        }
        return {};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ScoreFn>
    float AverageBy(ScoreFn&& fn) const noexcept(std::is_nothrow_invocable_v<ScoreFn, const T&>) {
        if (count_ == 0) return 0.0f;
        float sum = 0.0f;
        for (size_t i = 0; i < count_; ++i) {
            sum += static_cast<float>(fn(ElemAt(i)));
        }
        return sum / static_cast<float>(count_);
    }
};

} // namespace fn
