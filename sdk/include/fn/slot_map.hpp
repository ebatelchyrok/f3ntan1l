#pragma once


#include "fn/crt.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

namespace fn {

inline constexpr uint32_t kHandleInvalidIndex = 0xFFFFFFFFu;

template <typename Tag> struct Handle {
  uint32_t index = kHandleInvalidIndex;
  uint32_t gen = 0;

  constexpr Handle() noexcept = default;
  constexpr Handle(uint32_t i, uint32_t g) noexcept : index(i), gen(g) {}

  constexpr bool Valid() const noexcept { return index != kHandleInvalidIndex; }
  constexpr explicit operator bool() const noexcept { return Valid(); }

  constexpr bool operator==(const Handle &) const = default;
};

static_assert(std::is_trivially_copyable_v<Handle<struct SlotMapTagSmoke>>,
              "fn::Handle must stay trivially copyable");

template <typename T, size_t N, typename Tag> class SlotMap {
  static_assert(N > 0, "fn::SlotMap capacity must be > 0");
  static_assert(N <= kHandleInvalidIndex,
                "fn::SlotMap capacity must fit in a 32-bit index");

  union Slot {
    constexpr Slot() noexcept {}
    ~Slot() noexcept {}
    alignas(T) unsigned char mem[sizeof(T)]{};
  };

  Slot slots_[N]{};
  uint32_t gen_[N]{};
  bool live_[N]{};
  uint32_t free_[N]{};
  size_t nfree_ = N;
  size_t count_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *At(size_t i) noexcept { return reinterpret_cast<T *>(slots_[i].mem); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const T *At(size_t i) const noexcept {
    return reinterpret_cast<const T *>(slots_[i].mem);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Stale(Handle<Tag> h) const noexcept {
    return !h.Valid() || h.index >= N || !live_[h.index] ||
           gen_[h.index] != h.gen;
  }

public:
  SlotMap() noexcept {
    for (size_t i = 0; i < N; ++i)
      free_[i] = static_cast<uint32_t>(N - 1 - i);
  }

  SlotMap(const SlotMap &) = delete;
  SlotMap &operator=(const SlotMap &) = delete;

  ~SlotMap() noexcept { Clear(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Capacity() const noexcept { return N; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Size() const noexcept { return count_; }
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
  constexpr size_t Len() const noexcept { return count_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Empty() const noexcept { return count_ == 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Full() const noexcept { return count_ == N; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Option<Handle<Tag>> Insert(const T &v) noexcept(
      std::is_nothrow_copy_constructible_v<T>) {
    if (Full())
      return Option<Handle<Tag>>{};
    const uint32_t i = free_[--nfree_];
    ::new (At(i)) T(v);
    live_[i] = true;
    ++count_;
    return Option<Handle<Tag>>{Handle<Tag>{i, gen_[i]}};
  }

  // What: build a T in a free slot and hand out a generational handle.
  // Low-level: placement new into the free-list head slot.
  // Cost: O(1); null Option when full or T is not nothrow-constructible.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1); null Option when full or T is not nothrow-constructible.
  // Source: —
  // Since: —
  template <typename... Args>
  Option<Handle<Tag>> Emplace(Args &&...args) noexcept(
      std::is_nothrow_constructible_v<T, Args &&...>) {
    static_assert(std::is_nothrow_constructible_v<T, Args &&...>,
                  "fn::SlotMap::Emplace requires a nothrow-constructible T");
    if (Full())
      return Option<Handle<Tag>>{};
    const uint32_t i = free_[--nfree_];
    ::new (static_cast<void *>(At(i))) T(std::forward<Args>(args)...);
    live_[i] = true;
    ++count_;
    return Option<Handle<Tag>>{Handle<Tag>{i, gen_[i]}};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Erase(Handle<Tag> h) noexcept(std::is_nothrow_destructible_v<T>) {
    if (Stale(h))
      return false;
    At(h.index)->~T();
#ifndef NDEBUG
    // F-23: freed-slot trap (0xDD, same pattern as fn::mem::kFreedPattern).
    {
      uint8_t *slot = reinterpret_cast<uint8_t *>(At(h.index));
      for (size_t i = 0; i < sizeof(T); ++i)
        slot[i] = 0xDD;
    }
#endif
    live_[h.index] = false;
    if (++gen_[h.index] == 0)
      ++gen_[h.index];
    free_[nfree_++] = h.index;
    --count_;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Option<T *> Get(Handle<Tag> h) noexcept {
    if (Stale(h))
      return Option<T *>{};
    return Option<T *>{At(h.index)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Option<const T *> Get(Handle<Tag> h) const noexcept {
    if (Stale(h))
      return Option<const T *>{};
    return Option<const T *>{At(h.index)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Contains(Handle<Tag> h) const noexcept { return !Stale(h); }

  // What: weak view of a slot (never frees, only observes).
  // Low-level: wraps one generational handle; a distinct type so a strong
  // handle never silently passes where only observation is meant.
  // Cost: one handle copy.
  // Thread: owning thread only.
  struct WeakRef {
    Handle<Tag> h{};
    constexpr WeakRef() noexcept = default;
    // Implicit on purpose: observing a live handle needs no ceremony.
    constexpr WeakRef(Handle<Tag> v) noexcept : h(v) {}
  };
  // What: resolve a weak handle to a live object, empty when stale.
  // Low-level: index + generation compare on the wrapped handle, no lookup.
  // Cost: O(1), branch-predictable on live handles.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1), branch-predictable on live handles.
  // Source: —
  // Since: —
  Option<T *> Get(WeakRef w) noexcept { return Get(w.h); }
  // What: resolve a weak handle without mutable access, empty when stale.
  // Low-level: index + generation compare on the wrapped handle, no lookup.
  // Cost: O(1), branch-predictable on live handles.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1), branch-predictable on live handles.
  // Source: —
  // Since: —
  Option<const T *> Get(WeakRef w) const noexcept { return Get(w.h); }
  // What: true when the weak handle still names its live object.
  // Low-level: index + generation compare on the wrapped handle, no lookup.
  // Cost: O(1).
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool Contains(WeakRef w) const noexcept { return Contains(w.h); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Clear() noexcept(std::is_nothrow_destructible_v<T>) {
    for (size_t i = 0; i < N; ++i) {
      if (!live_[i])
        continue;
      At(i)->~T();
#ifndef NDEBUG
      {
        uint8_t *slot = reinterpret_cast<uint8_t *>(At(i));
        for (size_t k = 0; k < sizeof(T); ++k)
          slot[k] = 0xDD;
      }
#endif
      live_[i] = false;
      if (++gen_[static_cast<uint32_t>(i)] == 0)
        ++gen_[static_cast<uint32_t>(i)];
      free_[nfree_++] = static_cast<uint32_t>(i);
    }
    count_ = 0;
  }

  template <bool C> class Iter {
    using M = std::conditional_t<C, const SlotMap, SlotMap>;
    using R = std::conditional_t<C, const T, T>;
    M *m_ = nullptr;
    size_t i_ = 0;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SkipDead() noexcept {
      while (i_ < N && !m_->live_[i_])
        ++i_;
    }

  public:
    Iter() noexcept = default;
    Iter(M *m, size_t i) noexcept : m_(m), i_(i) { SkipDead(); }
    R &operator*() const noexcept { return *m_->At(i_); }
    R *operator->() const noexcept { return m_->At(i_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Handle<Tag> Key() const noexcept {
      return Handle<Tag>{static_cast<uint32_t>(i_), m_->gen_[i_]};
    }
    Iter &operator++() noexcept {
      ++i_;
      SkipDead();
      return *this;
    }
    bool operator==(const Iter &o) const noexcept {
      return m_ == o.m_ && i_ == o.i_;
    }
  };

  using Iterator = Iter<false>;
  using ConstIterator = Iter<true>;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Iterator begin() noexcept { return Iterator(this, 0); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Iterator end() noexcept { return Iterator(this, N); }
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
  ConstIterator end() const noexcept { return ConstIterator(this, N); }
};

} // namespace fn
