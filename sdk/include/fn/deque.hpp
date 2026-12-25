#pragma once

// fn::Deque<T, A>: double-ended queue on a circular heap buffer (SAM-180 F-03).
// Power-of-two capacity, O(1) push/pop on both ends, index access without
// reallocation. Copying is deleted (Clone() is explicit); moving is cheap.
// Shared container contract: std + fn names, At(i) -> Option, FN_ASSERT
// bounds, mutation generation for checked iterators.

#include "fn/crt.hpp"
#include "fn/mem.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

namespace fn {

template <typename T, typename MemPolicy = QuotaPolicy>
class Deque {
    T* buf_ = nullptr;
    uint32_t cap_ = 0;
    uint32_t head_ = 0;
    uint32_t count_ = 0;
    uint32_t mut_ = 0;

    // What: physical slot of logical index i, no checks.
    // Low-level: masked add (capacity stays pow2), no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    uint32_t Phys(uint32_t i) const noexcept { return (head_ + i) & (cap_ - 1); }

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

    // What: move all elements onto a bigger pow2 buffer.
    // Low-level: policy Alloc/Free plus moves, no host verbs.
    // Cost: O(count) moves, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(count) moves, no locks.
    // Source: —
    // Since: —
    void Realloc(uint32_t new_cap) {
        FN_ASSERT(new_cap > cap_, "fn::Deque::Realloc requires growth");
        FN_ASSERT(new_cap > 0 && (new_cap & (new_cap - 1u)) == 0u, "fn::Deque capacity must stay pow2");
        FN_ASSERT(new_cap <= SIZE_MAX / sizeof(T), "fn::Deque size overflow");
        T* next = static_cast<T*>(MemPolicy::Alloc(new_cap * sizeof(T), alignof(T)));
        for (uint32_t i = 0; i < count_; ++i) {
            ::new (&next[i]) T(std::move((*this)[i]));
            (*this)[i].~T();
        }
        if (buf_) MemPolicy::Free(buf_, cap_ * sizeof(T), alignof(T));
        buf_ = next;
        cap_ = new_cap;
        head_ = 0;
        Bump();
    }

    // What: grow the buffer and append the new element, building it BEFORE
    // relocating the old ones (the new value may alias *this, e.g. PushBack(Front())).
    // Low-level: policy Alloc/Free plus moves, no host verbs.
    // Cost: O(count) moves on growth, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(count) moves on growth, no locks.
    // Source: —
    // Since: —
    template <typename... Args>
    T& GrowBack(Args&&... args) {
        const uint32_t next_cap = cap_ == 0 ? 8u : cap_ * 2u;
        FN_ASSERT(cap_ == 0 || cap_ <= UINT32_MAX / 2u, "fn::Deque capacity overflow");
        FN_ASSERT(next_cap <= SIZE_MAX / sizeof(T), "fn::Deque size overflow");
        T* next = static_cast<T*>(MemPolicy::Alloc(next_cap * sizeof(T), alignof(T)));
        T* slot = ::new (&next[count_]) T(std::forward<Args>(args)...);
        for (uint32_t i = 0; i < count_; ++i) {
            ::new (&next[i]) T(std::move((*this)[i]));
            (*this)[i].~T();
        }
        if (buf_) MemPolicy::Free(buf_, cap_ * sizeof(T), alignof(T));
        buf_ = next;
        cap_ = next_cap;
        head_ = 0;
        ++count_;
        Bump();
        return *slot;
    }

    // What: grow the buffer and prepend the new element, building it BEFORE
    // relocating the old ones (the new value may alias *this, e.g. PushFront(Back())).
    // Low-level: policy Alloc/Free plus moves, no host verbs.
    // Cost: O(count) moves on growth, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(count) moves on growth, no locks.
    // Source: —
    // Since: —
    template <typename... Args>
    T& GrowFront(Args&&... args) {
        const uint32_t next_cap = cap_ == 0 ? 8u : cap_ * 2u;
        FN_ASSERT(cap_ == 0 || cap_ <= UINT32_MAX / 2u, "fn::Deque capacity overflow");
        FN_ASSERT(next_cap <= SIZE_MAX / sizeof(T), "fn::Deque size overflow");
        T* next = static_cast<T*>(MemPolicy::Alloc(next_cap * sizeof(T), alignof(T)));
        T* slot = ::new (&next[0]) T(std::forward<Args>(args)...);
        for (uint32_t i = 0; i < count_; ++i) {
            ::new (&next[i + 1u]) T(std::move((*this)[i]));
            (*this)[i].~T();
        }
        if (buf_) MemPolicy::Free(buf_, cap_ * sizeof(T), alignof(T));
        buf_ = next;
        cap_ = next_cap;
        head_ = 0;
        ++count_;
        Bump();
        return *slot;
    }

public:
    // What: empty deque, no buffer allocated yet.
    // Low-level: null header, no host verbs.
    // Cost: no allocations, no locks.
    // Thread: any thread.
    constexpr Deque() noexcept = default;

    // What: destroy elements and release the heap buffer.
    // Low-level: T dtors plus one policy Free, no host verbs.
    // Cost: O(count) destructor calls, no locks.
    // Thread: owning thread only.
    ~Deque() noexcept {
        Clear();
        if (buf_) MemPolicy::Free(buf_, cap_ * sizeof(T), alignof(T));
    }

    Deque(const Deque&) = delete;
    Deque& operator=(const Deque&) = delete;

    // What: move the buffer over, source left empty.
    // Low-level: pointer steal, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    Deque(Deque&& o) noexcept
        : buf_(o.buf_), cap_(o.cap_), head_(o.head_), count_(o.count_), mut_(o.mut_) {
        o.buf_ = nullptr;
        o.cap_ = 0;
        o.head_ = 0;
        o.count_ = 0;
    }

    // What: move-assign, freeing the current buffer first.
    // Low-level: pointer steal, no host verbs.
    // Cost: O(count) destructor calls, no locks.
    // Thread: owning thread only.
    Deque& operator=(Deque&& o) noexcept {
        if (this != &o) {
            Clear();
            if (buf_) MemPolicy::Free(buf_, cap_ * sizeof(T), alignof(T));
            buf_ = o.buf_;
            cap_ = o.cap_;
            head_ = o.head_;
            count_ = o.count_;
            o.buf_ = nullptr;
            o.cap_ = 0;
            o.head_ = 0;
            o.count_ = 0;
            Bump();
        }
        return *this;
    }

    // What: explicit deep copy, fails to compile when T is not copyable.
    // Low-level: policy Alloc plus placement-copy, no host verbs.
    // Cost: O(count) copies plus one allocation, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Heavy — O(count) copies plus one allocation, no locks.
    // Source: —
    // Since: —
    Deque Clone() const noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        Deque out;
        if (count_ == 0) return out;
        out.Realloc(8u);
        while (out.cap_ < count_) out.Realloc(out.cap_ * 2u);
        for (uint32_t i = 0; i < count_; ++i) ::new (&out.buf_[i]) T((*this)[i]);
        out.count_ = count_;
        return out;
    }

    // What: destroy all elements, keep the buffer for reuse.
    // Low-level: T dtors only, no host verbs.
    // Cost: O(count) destructor calls, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(count) destructor calls, no locks.
    // Source: —
    // Since: —
    void Clear() noexcept {
        for (uint32_t i = 0; i < count_; ++i) (*this)[i].~T();
        if (count_ > 0) Bump();
        head_ = 0;
        count_ = 0;
    }

    // What: grow the buffer to at least want slots (pow2 rounded).
    // Low-level: policy Alloc/Free plus moves, no host verbs.
    // Cost: O(count) moves on growth, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(count) moves on growth, no locks.
    // Source: —
    // Since: —
    void Reserve(uint32_t want) {
        if (want <= cap_) return;
        uint32_t next = cap_ == 0 ? 8u : cap_;
        while (next < want) {
            FN_ASSERT(next <= UINT32_MAX / 2u, "fn::Deque::Reserve capacity overflow");
            next *= 2u;
        }
        Realloc(next);
    }

    // What: append at the back, growing the buffer when full.
    // Low-level: placement-copy plus policy growth, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void PushBack(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        if (count_ < cap_) {
            ::new (&buf_[Phys(count_)]) T(v);
            ++count_;
            Bump();
        } else {
            GrowBack(v);
        }
    }

    // What: append at the back by move, growing the buffer when full.
    // Low-level: placement-move plus policy growth, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void PushBack(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (count_ < cap_) {
            ::new (&buf_[Phys(count_)]) T(std::move(v));
            ++count_;
            Bump();
        } else {
            GrowBack(std::move(v));
        }
    }

    // What: std spelling of PushBack.
    // Low-level: forwards to PushBack, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void push_back(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        PushBack(v);
    }

    // What: std spelling of PushBack by move.
    // Low-level: forwards to PushBack, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void push_back(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        PushBack(std::move(v));
    }

    // What: prepend at the front, growing the buffer when full.
    // Low-level: placement-copy plus policy growth, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void PushFront(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        if (count_ < cap_) {
            head_ = (head_ + cap_ - 1u) & (cap_ - 1u);
            ::new (&buf_[head_]) T(v);
            ++count_;
            Bump();
        } else {
            GrowFront(v);
        }
    }

    // What: prepend at the front by move, growing the buffer when full.
    // Low-level: placement-move plus policy growth, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void PushFront(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        if (count_ < cap_) {
            head_ = (head_ + cap_ - 1u) & (cap_ - 1u);
            ::new (&buf_[head_]) T(std::move(v));
            ++count_;
            Bump();
        } else {
            GrowFront(std::move(v));
        }
    }

    // What: std spelling of PushFront.
    // Low-level: forwards to PushFront, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void push_front(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>)
        requires std::is_copy_constructible_v<T> {
        PushFront(v);
    }

    // What: std spelling of PushFront by move.
    // Low-level: forwards to PushFront, no host verbs.
    // Cost: amortized O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1), no locks.
    // Source: —
    // Since: —
    void push_front(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
        PushFront(std::move(v));
    }

    // What: build at the back in place, growing the buffer when full.
    // Low-level: placement-new plus policy growth, no host verbs.
    // Cost: amortized O(1) plus the T constructor, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1) plus the T constructor, no locks.
    // Source: —
    // Since: —
    template <typename... Args>
    T& EmplaceBack(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
        if (count_ < cap_) {
            T* p = ::new (&buf_[Phys(count_)]) T(std::forward<Args>(args)...);
            ++count_;
            Bump();
            return *p;
        }
        return GrowBack(std::forward<Args>(args)...);
    }

    // What: build at the front in place, growing the buffer when full.
    // Low-level: placement-new plus policy growth, no host verbs.
    // Cost: amortized O(1) plus the T constructor, no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — amortized O(1) plus the T constructor, no locks.
    // Source: —
    // Since: —
    template <typename... Args>
    T& EmplaceFront(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
        if (count_ < cap_) {
            head_ = (head_ + cap_ - 1u) & (cap_ - 1u);
            T* p = ::new (&buf_[head_]) T(std::forward<Args>(args)...);
            ++count_;
            Bump();
            return *p;
        }
        return GrowFront(std::forward<Args>(args)...);
    }

    // What: drop the back element, FN_ASSERT on empty.
    // Low-level: one T dtor, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    void PopBack() noexcept {
        FN_ASSERT(count_ > 0, "Deque::PopBack on empty deque");
        buf_[Phys(count_ - 1)].~T();
        --count_;
        Bump();
    }

    // What: drop the front element, FN_ASSERT on empty.
    // Low-level: one T dtor, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    void PopFront() noexcept {
        FN_ASSERT(count_ > 0, "Deque::PopFront on empty deque");
        buf_[head_].~T();
        head_ = (head_ + 1u) & (cap_ - 1u);
        --count_;
        Bump();
    }

    // What: unchecked logical element access, FN_ASSERT bounds in every build.
    // Low-level: masked index, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    T& operator[](size_t i) noexcept {
        FN_ASSERT(i < count_, "Deque index out of bounds");
        return buf_[Phys(static_cast<uint32_t>(i))];
    }

    // What: unchecked const logical element access, FN_ASSERT bounds.
    // Low-level: masked index, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the deque is not mutated.
    const T& operator[](size_t i) const noexcept {
        FN_ASSERT(i < count_, "Deque index out of bounds");
        return buf_[Phys(static_cast<uint32_t>(i))];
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
        if (i >= count_) return {};
        return Option<T*>{&buf_[Phys(static_cast<uint32_t>(i))]};
    }

    // What: checked const element access, empty Option when out of range.
    // Low-level: bounds compare, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the deque is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    Option<const T*> At(size_t i) const noexcept {
        if (i >= count_) return {};
        return Option<const T*>{&buf_[Phys(static_cast<uint32_t>(i))]};
    }

    // What: front element, FN_ASSERT on empty.
    // Low-level: head deref, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    T& Front() noexcept {
        FN_ASSERT(count_ > 0, "Deque::Front on empty deque");
        return buf_[head_];
    }

    // What: back element, FN_ASSERT on empty.
    // Low-level: masked tail deref, no host verbs.
    // Cost: O(1), no locks.
    // Thread: owning thread only.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    T& Back() noexcept {
        FN_ASSERT(count_ > 0, "Deque::Back on empty deque");
        return buf_[Phys(count_ - 1)];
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
    uint32_t Len() const noexcept { return count_; }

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
    size_t size() const noexcept { return count_; }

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
    uint32_t Size() const noexcept { return count_; }

    // What: allocated slots (always pow2 once allocated).
    // Low-level: header load, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    uint32_t Capacity() const noexcept { return cap_; }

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
    bool IsEmpty() const noexcept { return count_ == 0; }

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
    bool empty() const noexcept { return count_ == 0; }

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
        using DequeT = std::conditional_t<IsConst, const Deque, Deque>;
        DequeT* d_ = nullptr;
        uint32_t i_ = 0;
        uint32_t gen_ = 0;

        // What: trap on use after the deque was mutated.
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
            FN_ASSERT(d_ != nullptr, "Deque iterator is null");
            FN_ASSERT(gen_ == d_->mut_, "Deque iterator invalidated by mutation");
        }

        friend class Deque;
        friend class BasicIterator<true>;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = ptrdiff_t;

        constexpr BasicIterator() noexcept = default;
        BasicIterator(DequeT* d, uint32_t i) noexcept : d_(d), i_(i), gen_(d ? d->mut_ : 0) {}

        template <bool WasConst>
        requires (IsConst && !WasConst)
        BasicIterator(const BasicIterator<WasConst>& o) noexcept
            : d_(o.d_), i_(o.i_), gen_(o.gen_) {}

        // What: snapshot generation of this iterator for debug comparison.
        // Low-level: field load, no host verbs.
        // Cost: O(1), no locks.
        // Thread: any thread.
        uint32_t Gen() const noexcept { return gen_; }

        decltype(auto) operator*() const noexcept {
            Check();
            return (*d_)[i_];
        }

        auto operator->() const noexcept {
            Check();
            return &(*d_)[i_];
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
            return d_ == o.d_ && i_ == o.i_;
        }
    };

    using Iterator = BasicIterator<false>;
    using ConstIterator = BasicIterator<true>;

    // What: checked forward iterator over logical order.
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
    Iterator end() noexcept { return Iterator(this, count_); }

    // What: checked const forward iterator over logical order.
    // Low-level: index walk with a generation snapshot, no host verbs.
    // Cost: O(1) per step plus one generation compare, no locks.
    // Thread: any thread while the deque is not mutated.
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
    ConstIterator end() const noexcept { return ConstIterator(this, count_); }

    // What: const begin for explicit const iteration.
    // Low-level: forwards to begin, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread while the deque is not mutated.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }

    // What: const end for explicit const iteration.
    // Low-level: forwards to end, no host verbs.
    // Cost: O(1), no locks.
    // Thread: any thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(1), no locks.
    // Source: —
    // Since: —
    ConstIterator cend() const noexcept { return ConstIterator(this, count_); }
};

} // namespace fn
