#pragma once


#include "fn/crt.hpp"
#include "fn/hash.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

namespace fn {

template <typename K, typename V, size_t N> class LruCache {
  static_assert(N > 0, "fn::LruCache capacity must be > 0");
  static constexpr uint32_t kEnd = 0xFFFFFFFFu;
  static constexpr size_t kCells = 2 * N;

  union KSlot {
    constexpr KSlot() noexcept {}
    ~KSlot() noexcept {}
    alignas(K) unsigned char mem[sizeof(K)]{};
  };
  union VSlot {
    constexpr VSlot() noexcept {}
    ~VSlot() noexcept {}
    alignas(V) unsigned char mem[sizeof(V)]{};
  };
  struct Cell {
    uint64_t hash = 0;
    uint32_t slot = kEnd;
    bool used = false;
    bool tomb = false;
  };

  KSlot keys_[N]{};
  VSlot vals_[N]{};
  uint64_t hash_[N]{};
  bool live_[N]{};
  mutable uint32_t prev_[N]{};
  mutable uint32_t next_[N]{};
  uint32_t free_[N]{};
  size_t nfree_ = 0;
  size_t count_ = 0;
  mutable uint32_t head_ = kEnd;
  mutable uint32_t tail_ = kEnd;
  Cell tab_[kCells]{};

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  K *KeyAt(uint32_t s) noexcept {
    return reinterpret_cast<K *>(keys_[s].mem);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const K *KeyAt(uint32_t s) const noexcept {
    return reinterpret_cast<const K *>(keys_[s].mem);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  V *ValAt(uint32_t s) noexcept {
    return reinterpret_cast<V *>(vals_[s].mem);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const V *ValAt(uint32_t s) const noexcept {
    return reinterpret_cast<const V *>(vals_[s].mem);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static bool KeyEq(const K &a, const K &b) noexcept {
    if constexpr (requires(const K &x, const K &y) {
                    { x == y } -> std::convertible_to<bool>;
                  }) {
      return a == b;
    } else {
      const auto *pa = reinterpret_cast<const uint8_t *>(&a);
      const auto *pb = reinterpret_cast<const uint8_t *>(&b);
      for (size_t i = 0; i < sizeof(K); ++i) {
        if (pa[i] != pb[i])
          return false;
      }
      return true;
    }
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t FindCell(const K &key, uint64_t h) const noexcept {
    size_t i = static_cast<size_t>(h % kCells);
    for (size_t n = 0; n < kCells; ++n) {
      const Cell &c = tab_[i];
      if (!c.used && !c.tomb)
        return kCells;
      if (c.used && c.hash == h && KeyEq(*KeyAt(c.slot), key))
        return i;
      i = (i + 1) % kCells;
    }
    return kCells;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t CellForInsert(uint64_t h, const K &key) noexcept {
    size_t first_tomb = kCells;
    size_t i = static_cast<size_t>(h % kCells);
    for (size_t n = 0; n < kCells; ++n) {
      Cell &c = tab_[i];
      if (!c.used) {
        if (!c.tomb)
          return first_tomb != kCells ? first_tomb : i;
        if (first_tomb == kCells)
          first_tomb = i;
      } else if (c.hash == h && KeyEq(*KeyAt(c.slot), key)) {
        return i;
      }
      i = (i + 1) % kCells;
    }
    FN_ASSERT(first_tomb != kCells, "fn::LruCache index table exhausted");
    return first_tomb;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Unlink(uint32_t s) const noexcept {
    const uint32_t p = prev_[s], n = next_[s];
    if (p != kEnd)
      next_[p] = n;
    else
      head_ = n;
    if (n != kEnd)
      prev_[n] = p;
    else
      tail_ = p;
    prev_[s] = next_[s] = kEnd;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void PushFront(uint32_t s) const noexcept {
    prev_[s] = kEnd;
    next_[s] = head_;
    if (head_ != kEnd)
      prev_[head_] = s;
    head_ = s;
    if (tail_ == kEnd)
      tail_ = s;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void MoveToFront(uint32_t s) const noexcept {
    if (s == head_)
      return;
    Unlink(s);
    PushFront(s);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void DropCell(size_t cell) noexcept {
    tab_[cell].used = false;
    tab_[cell].tomb = true;
    tab_[cell].slot = kEnd;
  }

public:
  LruCache() noexcept {
    for (size_t i = 0; i < N; ++i)
      free_[i] = static_cast<uint32_t>(N - 1 - i);
    nfree_ = N;
  }

  LruCache(const LruCache &) = delete;
  LruCache &operator=(const LruCache &) = delete;

  ~LruCache() noexcept { Clear(); }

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
  Option<V *> Get(const K &key) noexcept {
    const uint64_t h = HashValue(key);
    const size_t cell = FindCell(key, h);
    if (cell == kCells)
      return Option<V *>{};
    MoveToFront(tab_[cell].slot);
    return Option<V *>{ValAt(tab_[cell].slot)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Option<const V *> Get(const K &key) const noexcept {
    const uint64_t h = HashValue(key);
    const size_t cell = FindCell(key, h);
    if (cell == kCells)
      return Option<const V *>{};
    MoveToFront(tab_[cell].slot);
    return Option<const V *>{ValAt(tab_[cell].slot)};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Contains(const K &key) const noexcept {
    return FindCell(key, HashValue(key)) != kCells;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Put(const K &key, const V &val) noexcept(
      std::is_nothrow_copy_constructible_v<K> &&
      std::is_nothrow_copy_constructible_v<V>) {
    const uint64_t h = HashValue(key);
    const size_t at = FindCell(key, h);
    if (at != kCells) {
      const uint32_t s = tab_[at].slot;
      ValAt(s)->~V();
      ::new (ValAt(s)) V(val);
      MoveToFront(s);
      return false;
    }
    uint32_t s;
    bool evicted = false;
    if (Full()) {
      s = tail_;
      Unlink(s);
      const size_t victim = FindCell(*KeyAt(s), hash_[s]);
      FN_ASSERT(victim != kCells, "fn::LruCache victim missing from index");
      DropCell(victim);
      KeyAt(s)->~K();
      ValAt(s)->~V();
      evicted = true;
    } else {
      s = free_[--nfree_];
    }
    ::new (KeyAt(s)) K(key);
    ::new (ValAt(s)) V(val);
    hash_[s] = h;
    live_[s] = true;
    const size_t cell = CellForInsert(h, key);
    tab_[cell].hash = h;
    tab_[cell].slot = s;
    tab_[cell].used = true;
    tab_[cell].tomb = false;
    PushFront(s);
    if (!evicted)
      ++count_;
    return evicted;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Remove(const K &key) noexcept(std::is_nothrow_destructible_v<K> &&
                                     std::is_nothrow_destructible_v<V>) {
    const uint64_t h = HashValue(key);
    const size_t at = FindCell(key, h);
    if (at == kCells)
      return false;
    const uint32_t s = tab_[at].slot;
    DropCell(at);
    Unlink(s);
    KeyAt(s)->~K();
    ValAt(s)->~V();
    live_[s] = false;
    free_[nfree_++] = s;
    --count_;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Clear() noexcept(std::is_nothrow_destructible_v<K> &&
                        std::is_nothrow_destructible_v<V>) {
    for (size_t s = 0; s < N; ++s) {
      if (!live_[s])
        continue;
      KeyAt(static_cast<uint32_t>(s))->~K();
      ValAt(static_cast<uint32_t>(s))->~V();
      live_[s] = false;
      free_[nfree_++] = static_cast<uint32_t>(s);
    }
    for (size_t c = 0; c < kCells; ++c)
      tab_[c] = Cell{};
    head_ = tail_ = kEnd;
    count_ = 0;
  }

  template <bool C> class Iter {
    using M = std::conditional_t<C, const LruCache, LruCache>;
    using R = std::conditional_t<C, const V, V>;
    M *m_ = nullptr;
    uint32_t s_ = kEnd;

  public:
    constexpr Iter() noexcept = default;
    Iter(M *m, uint32_t s) noexcept : m_(m), s_(s) {}
    R &operator*() const noexcept { return *m_->ValAt(s_); }
    R *operator->() const noexcept { return m_->ValAt(s_); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const K &Key() const noexcept { return *m_->KeyAt(s_); }
    Iter &operator++() noexcept {
      s_ = m_->next_[s_];
      return *this;
    }
    bool operator==(const Iter &o) const noexcept {
      return m_ == o.m_ && s_ == o.s_;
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
  Iterator begin() noexcept { return Iterator(this, head_); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Iterator end() noexcept { return Iterator(this, kEnd); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ConstIterator begin() const noexcept { return ConstIterator(this, head_); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  ConstIterator end() const noexcept { return ConstIterator(this, kEnd); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Option<const K *> Newest() const noexcept {
    if (head_ == kEnd)
      return Option<const K *>{};
    return Option<const K *>{KeyAt(head_)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Option<const K *> Oldest() const noexcept {
    if (tail_ == kEnd)
      return Option<const K *>{};
    return Option<const K *>{KeyAt(tail_)};
  }
};

} // namespace fn
