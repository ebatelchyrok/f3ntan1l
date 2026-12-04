#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <type_traits>

#include "fn/crt.hpp"
#include "fn/option.hpp"

namespace fn {

// ==================== 9. RINGBUFFER, ENUMFLAGS & SCRATCH KV/JSON PARSER ====================
template <typename T, size_t Capacity>
class RingBuffer {
    static_assert(Capacity > 0, "RingBuffer capacity must be > 0");
    T      items_[Capacity]{};
    size_t head_  = 0;
    size_t count_ = 0;

    T& ElemAt(size_t idx) noexcept {
        FN_ASSERT(idx < count_, "RingBuffer index out of bounds");
        size_t start = (count_ == Capacity) ? head_ : 0;
        return items_[(start + idx) % Capacity];
    }

    const T& ElemAt(size_t idx) const noexcept {
        FN_ASSERT(idx < count_, "RingBuffer index out of bounds");
        size_t start = (count_ == Capacity) ? head_ : 0;
        return items_[(start + idx) % Capacity];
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

    void Push(const T& val) noexcept {
        items_[head_] = val;
        head_ = (head_ + 1) % Capacity;
        if (count_ < Capacity) ++count_;
    }

    size_t Size() const noexcept { return count_; }
    static constexpr size_t MaxCapacity() noexcept { return Capacity; }
    bool   Empty() const noexcept { return count_ == 0; }
    bool   Full() const noexcept { return count_ == Capacity; }
    void   Clear() noexcept { head_ = 0; count_ = 0; }

    const T& Latest() const {
        FN_ASSERT(count_ > 0, "RingBuffer::Latest on empty buffer");
        return items_[(head_ + Capacity - 1) % Capacity];
    }

    const T& Oldest() const {
        FN_ASSERT(count_ > 0, "RingBuffer::Oldest on empty buffer");
        size_t idx = (count_ == Capacity) ? head_ : 0;
        return items_[idx];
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
