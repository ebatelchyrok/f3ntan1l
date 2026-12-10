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

// ==================== 9. RINGBUFFER, ENUMFLAGS & SCRATCH KV/JSON PARSER ====================
template <typename T, size_t Capacity>
class RingBuffer {
    static_assert(Capacity > 0, "RingBuffer capacity must be > 0");

    // Raw slots: non-trivial T is supported (no default construction or
    // assignment needed). Only the [0, count_) logical window holds live
    // objects; overwriting the oldest runs its destructor first.
    union Slot {
        constexpr Slot() noexcept {}
        ~Slot() noexcept {}
        alignas(T) unsigned char mem[sizeof(T)]{};
    };

    Slot   slots_[Capacity]{};
    size_t head_  = 0;
    size_t count_ = 0;

    T* SlotAt(size_t phys) noexcept {
        return reinterpret_cast<T*>(slots_[phys].mem);
    }
    const T* SlotAt(size_t phys) const noexcept {
        return reinterpret_cast<const T*>(slots_[phys].mem);
    }
    size_t PhysAt(size_t idx) const noexcept {
        size_t start = (count_ == Capacity) ? head_ : 0;
        return (start + idx) % Capacity;
    }

    T& ElemAt(size_t idx) noexcept {
        FN_ASSERT(idx < count_, "RingBuffer index out of bounds");
        return *SlotAt(PhysAt(idx));
    }

    const T& ElemAt(size_t idx) const noexcept {
        FN_ASSERT(idx < count_, "RingBuffer index out of bounds");
        return *SlotAt(PhysAt(idx));
    }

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
        constexpr BasicIterator(RbPtr rb, size_t idx) noexcept : rb_(rb), idx_(idx) {}

        template <bool OtherConst>
        requires (IsConst && !OtherConst)
        constexpr BasicIterator(const BasicIterator<OtherConst>& o) noexcept
            : rb_(o.rb_), idx_(o.idx_) {}

        reference operator*() const noexcept { return rb_->ElemAt(idx_); }
        pointer   operator->() const noexcept { return &rb_->ElemAt(idx_); }

        BasicIterator& operator++() noexcept { ++idx_; return *this; }
        BasicIterator  operator++(int) noexcept { auto tmp = *this; ++idx_; return tmp; }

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

    void Push(const T& val) noexcept(std::is_nothrow_copy_constructible_v<T>) {
        if (count_ == Capacity)
            SlotAt(head_)->~T();
        else
            ++count_;
        ::new (static_cast<void*>(SlotAt(head_))) T(val);
        head_ = (head_ + 1) % Capacity;
    }

    void Push(T&& val) noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (count_ == Capacity)
            SlotAt(head_)->~T();
        else
            ++count_;
        ::new (static_cast<void*>(SlotAt(head_))) T(std::move(val));
        head_ = (head_ + 1) % Capacity;
    }

    // Constructs in place, destroying the oldest element when full.
    // Never returns nullptr: the ring always has a slot (the oldest).
    template <typename... Args>
    T& Emplace(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
        if (count_ == Capacity)
            SlotAt(head_)->~T();
        else
            ++count_;
        T* p = ::new (static_cast<void*>(SlotAt(head_))) T(std::forward<Args>(args)...);
        head_ = (head_ + 1) % Capacity;
        return *p;
    }

    // Copies oldest-to-latest into dst, returns elements written.
    size_t CopyTo(std::span<T> dst) const noexcept(std::is_nothrow_copy_assignable_v<T>) {
        const size_t n = count_ < dst.size() ? count_ : dst.size();
        for (size_t i = 0; i < n; ++i)
            dst[i] = ElemAt(i);
        return n;
    }

    size_t Size() const noexcept { return count_; }
    static constexpr size_t MaxCapacity() noexcept { return Capacity; }
    bool   Empty() const noexcept { return count_ == 0; }
    bool   Full() const noexcept { return count_ == Capacity; }
    void   Clear() noexcept { DestroyAll(); head_ = 0; count_ = 0; }

    const T& Latest() const {
        FN_ASSERT(count_ > 0, "RingBuffer::Latest on empty buffer");
        return *SlotAt((head_ + Capacity - 1) % Capacity);
    }

    const T& Oldest() const {
        FN_ASSERT(count_ > 0, "RingBuffer::Oldest on empty buffer");
        size_t idx = (count_ == Capacity) ? head_ : 0;
        return *SlotAt(idx);
    }

    // Index 0 = oldest, Size()-1 = latest
    const T& operator[](size_t idx) const {
        return ElemAt(idx);
    }

    Iterator      begin() noexcept { return Iterator(this, 0); }
    Iterator      end() noexcept { return Iterator(this, count_); }
    ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
    ConstIterator end() const noexcept { return ConstIterator(this, count_); }
    ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }
    ConstIterator cend() const noexcept { return ConstIterator(this, count_); }

    template <typename Pred>
    Option<T> FindLastIf(Pred&& pred) const noexcept(
        std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
        for (size_t i = count_; i > 0; --i) {
            const T& item = ElemAt(i - 1);
            if (pred(item)) return item;
        }
        return {};
    }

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
