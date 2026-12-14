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

  template <bool C> class Iter {
    using M = std::conditional_t<C, const SlotMap, SlotMap>;
    using R = std::conditional_t<C, const T, T>;
    M *m_ = nullptr;
    size_t i_ = 0;
    void SkipDead() noexcept {
      while (i_ < N && !m_->live_[i_])
        ++i_;
    }

  public:
    Iter() noexcept = default;
    Iter(M *m, size_t i) noexcept : m_(m), i_(i) { SkipDead(); }
    R &operator*() const noexcept { return *m_->At(i_); }
    R *operator->() const noexcept { return m_->At(i_); }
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

  Iterator begin() noexcept { return Iterator(this, 0); }
  Iterator end() noexcept { return Iterator(this, N); }
  ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
  ConstIterator end() const noexcept { return ConstIterator(this, N); }
};

} // namespace fn
