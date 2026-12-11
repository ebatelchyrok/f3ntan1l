#pragma once

// Generational storage for COFF/.obj plugins (T1).
// A Handle<Tag> is an index plus a generation: erasing a slot bumps its
// generation, so a stale handle never aliases a reused slot. Handles from
// different Tag types are different C++ types and cannot be mixed.
// SlotMap<T, N> is fixed-capacity (N slots on the stack, no heap, no
// exceptions/RTTI/TLS): Insert/Erase/Get are O(1); a full map reports an
// empty Option instead of growing. Non-trivial T is supported (placement
// new on Insert, explicit destruction on Erase/Clear).

#include "fn/crt.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

namespace fn {

inline constexpr uint32_t kHandleInvalidIndex = 0xFFFFFFFFu;

// ---- generational handle: index + generation, tagged by owner ----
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

// ---- fixed-capacity slot map with generational handles ----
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

  T *At(size_t i) noexcept { return reinterpret_cast<T *>(slots_[i].mem); }
  const T *At(size_t i) const noexcept {
    return reinterpret_cast<const T *>(slots_[i].mem);
  }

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

  constexpr size_t Capacity() const noexcept { return N; }
  constexpr size_t Size() const noexcept { return count_; }
  constexpr bool Empty() const noexcept { return count_ == 0; }
  constexpr bool Full() const noexcept { return count_ == N; }

  // Copy-insert; empty Option when full. The slot keeps the current
  // generation, so the returned handle is unique for this occupancy.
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

  // Move-insert; empty Option when full.
  Option<Handle<Tag>> Insert(T &&v) noexcept(
      std::is_nothrow_move_constructible_v<T>) {
    if (Full())
      return Option<Handle<Tag>>{};
    const uint32_t i = free_[--nfree_];
    ::new (At(i)) T(std::move(v));
    live_[i] = true;
    ++count_;
    return Option<Handle<Tag>>{Handle<Tag>{i, gen_[i]}};
  }

  // Erase by handle; false for a stale handle (no-op). Bumps the slot
  // generation so the erased handle — and any older alias — stays stale
  // after the slot is reused. Generation 0 is skipped so a default
  // Handle (index invalid) can never compare equal to a live one.
  bool Erase(Handle<Tag> h) noexcept(std::is_nothrow_destructible_v<T>) {
    if (Stale(h))
      return false;
    At(h.index)->~T();
    live_[h.index] = false;
    if (++gen_[h.index] == 0)
      ++gen_[h.index];
    free_[nfree_++] = h.index;
    --count_;
    return true;
  }

  // Access by handle; empty Option for a stale handle.
  Option<T *> Get(Handle<Tag> h) noexcept {
    if (Stale(h))
      return Option<T *>{};
    return Option<T *>{At(h.index)};
  }
  Option<const T *> Get(Handle<Tag> h) const noexcept {
    if (Stale(h))
      return Option<const T *>{};
    return Option<const T *>{At(h.index)};
  }

  bool Contains(Handle<Tag> h) const noexcept { return !Stale(h); }

  // Destroys live values and invalidates every outstanding handle.
  void Clear() noexcept(std::is_nothrow_destructible_v<T>) {
    for (size_t i = 0; i < N; ++i) {
      if (!live_[i])
        continue;
      At(i)->~T();
      live_[i] = false;
      if (++gen_[static_cast<uint32_t>(i)] == 0)
        ++gen_[static_cast<uint32_t>(i)];
      free_[nfree_++] = static_cast<uint32_t>(i);
    }
    count_ = 0;
  }

  // ---- iteration over live slots (index order, not insertion order) ----
  class Iterator {
    SlotMap *m_ = nullptr;
    size_t i_ = 0;
    void SkipDead() noexcept {
      while (i_ < N && !m_->live_[i_])
        ++i_;
    }

  public:
    Iterator() noexcept = default;
    Iterator(SlotMap *m, size_t i) noexcept : m_(m), i_(i) { SkipDead(); }
    T &operator*() const noexcept { return *m_->At(i_); }
    T *operator->() const noexcept { return m_->At(i_); }
    Handle<Tag> Key() const noexcept {
      return Handle<Tag>{static_cast<uint32_t>(i_), m_->gen_[i_]};
    }
    Iterator &operator++() noexcept {
      ++i_;
      SkipDead();
      return *this;
    }
    bool operator==(const Iterator &o) const noexcept {
      return m_ == o.m_ && i_ == o.i_;
    }
  };

  class ConstIterator {
    const SlotMap *m_ = nullptr;
    size_t i_ = 0;
    void SkipDead() noexcept {
      while (i_ < N && !m_->live_[i_])
        ++i_;
    }

  public:
    ConstIterator() noexcept = default;
    ConstIterator(const SlotMap *m, size_t i) noexcept : m_(m), i_(i) {
      SkipDead();
    }
    const T &operator*() const noexcept { return *m_->At(i_); }
    const T *operator->() const noexcept { return m_->At(i_); }
    Handle<Tag> Key() const noexcept {
      return Handle<Tag>{static_cast<uint32_t>(i_), m_->gen_[i_]};
    }
    ConstIterator &operator++() noexcept {
      ++i_;
      SkipDead();
      return *this;
    }
    bool operator==(const ConstIterator &o) const noexcept {
      return m_ == o.m_ && i_ == o.i_;
    }
  };

  Iterator begin() noexcept { return Iterator(this, 0); }
  Iterator end() noexcept { return Iterator(this, N); }
  ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
  ConstIterator end() const noexcept { return ConstIterator(this, N); }
};

namespace detail_smoke {

struct SmokeTagA {};
struct SmokeTagB {};

// Handles are literal types, so tag separation and validity are checked at
// compile time; live map behavior (insert/stale/reuse) is runtime-covered
// in Suite 128 (the map owns non-trivial storage and is not a literal).
constexpr bool HandleSmoke() {
  static_assert(!std::is_same_v<Handle<SmokeTagA>, Handle<SmokeTagB>>,
                "handles with different tags must differ");
  static_assert(!Handle<SmokeTagA>{}.Valid());
  static_assert(Handle<SmokeTagA>{3, 7}.Valid());
  static_assert(Handle<SmokeTagA>{3, 7} == Handle<SmokeTagA>{3, 7});
  static_assert(!(Handle<SmokeTagA>{3, 7} == Handle<SmokeTagA>{3, 8}));
  return true;
}

} // namespace detail_smoke

static_assert(detail_smoke::HandleSmoke(), "fn::Handle smoke");

} // namespace fn
