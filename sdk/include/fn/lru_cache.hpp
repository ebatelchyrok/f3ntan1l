#pragma once

// Fixed-size LRU cache for COFF/.obj plugins (T1).
// LruCache<K, V, N> holds at most N entries on the stack: no heap, no
// exceptions/RTTI/TLS. Get/Put/Remove are amortized O(1) (open-addressed
// index over 2N cells plus an intrusive MRU list); a Put past capacity
// evicts the least-recently-used entry and reports it. Get promotes the
// hit to most-recent; Contains only observes. Keys hash with fn::HashValue
// and compare with == (byte fallback like fn::FixedSet).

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
  // Recency links are mutable: promotion is a logical-const operation, so
  // even the const Get overload keeps LRU order exact.
  mutable uint32_t prev_[N]{};
  mutable uint32_t next_[N]{};
  uint32_t free_[N]{};
  size_t nfree_ = 0;
  size_t count_ = 0;
  mutable uint32_t head_ = kEnd; // most-recent
  mutable uint32_t tail_ = kEnd; // least-recent
  Cell tab_[kCells]{};

  K *KeyAt(uint32_t s) noexcept {
    return reinterpret_cast<K *>(keys_[s].mem);
  }
  const K *KeyAt(uint32_t s) const noexcept {
    return reinterpret_cast<const K *>(keys_[s].mem);
  }
  V *ValAt(uint32_t s) noexcept {
    return reinterpret_cast<V *>(vals_[s].mem);
  }
  const V *ValAt(uint32_t s) const noexcept {
    return reinterpret_cast<const V *>(vals_[s].mem);
  }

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

  // Cell holding key, or kCells when absent.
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

  // Cell for a missing key: first tombstone on the probe path, else the
  // first never-used cell. Callers guarantee the table is not full of
  // live entries (eviction runs before insert when the cache is full).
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

  void PushFront(uint32_t s) const noexcept {
    prev_[s] = kEnd;
    next_[s] = head_;
    if (head_ != kEnd)
      prev_[head_] = s;
    head_ = s;
    if (tail_ == kEnd)
      tail_ = s;
  }

  void MoveToFront(uint32_t s) const noexcept {
    if (s == head_)
      return;
    Unlink(s);
    PushFront(s);
  }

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

  constexpr size_t Capacity() const noexcept { return N; }
  constexpr size_t Size() const noexcept { return count_; }
  constexpr bool Empty() const noexcept { return count_ == 0; }
  constexpr bool Full() const noexcept { return count_ == N; }

  // Hit: promotes to most-recent and returns the value. Miss: empty Option.
  Option<V *> Get(const K &key) noexcept {
    const uint64_t h = HashValue(key);
    const size_t cell = FindCell(key, h);
    if (cell == kCells)
      return Option<V *>{};
    MoveToFront(tab_[cell].slot);
    return Option<V *>{ValAt(tab_[cell].slot)};
  }
  Option<const V *> Get(const K &key) const noexcept {
    const uint64_t h = HashValue(key);
    const size_t cell = FindCell(key, h);
    if (cell == kCells)
      return Option<const V *>{};
    MoveToFront(tab_[cell].slot);
    return Option<const V *>{ValAt(tab_[cell].slot)};
  }

  // Observe without promoting.
  bool Contains(const K &key) const noexcept {
    return FindCell(key, HashValue(key)) != kCells;
  }

  // Insert or assign; promotes to most-recent. Returns true when a live
  // entry was evicted to make room (never on update or on a cold insert
  // below capacity).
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
      // Erase the victim's index cell by re-probing (its cell may have
      // moved behind tombstones; the key still compares equal).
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

  bool Put(const K &key, V &&val) noexcept(
      std::is_nothrow_copy_constructible_v<K> &&
      std::is_nothrow_move_constructible_v<V>) {
    const uint64_t h = HashValue(key);
    const size_t at = FindCell(key, h);
    if (at != kCells) {
      const uint32_t s = tab_[at].slot;
      ValAt(s)->~V();
      ::new (ValAt(s)) V(std::move(val));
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
    ::new (ValAt(s)) V(std::move(val));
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

  // ---- MRU-to-LRU iteration ----
  class Iterator {
    LruCache *m_ = nullptr;
    uint32_t s_ = kEnd;

  public:
    constexpr Iterator() noexcept = default;
    Iterator(LruCache *m, uint32_t s) noexcept : m_(m), s_(s) {}
    V &operator*() const noexcept { return *m_->ValAt(s_); }
    V *operator->() const noexcept { return m_->ValAt(s_); }
    const K &Key() const noexcept { return *m_->KeyAt(s_); }
    Iterator &operator++() noexcept {
      s_ = m_->next_[s_];
      return *this;
    }
    bool operator==(const Iterator &o) const noexcept {
      return m_ == o.m_ && s_ == o.s_;
    }
  };

  class ConstIterator {
    const LruCache *m_ = nullptr;
    uint32_t s_ = kEnd;

  public:
    constexpr ConstIterator() noexcept = default;
    ConstIterator(const LruCache *m, uint32_t s) noexcept : m_(m), s_(s) {}
    const V &operator*() const noexcept { return *m_->ValAt(s_); }
    const V *operator->() const noexcept { return m_->ValAt(s_); }
    const K &Key() const noexcept { return *m_->KeyAt(s_); }
    ConstIterator &operator++() noexcept {
      s_ = m_->next_[s_];
      return *this;
    }
    bool operator==(const ConstIterator &o) const noexcept {
      return m_ == o.m_ && s_ == o.s_;
    }
  };

  Iterator begin() noexcept { return Iterator(this, head_); }
  Iterator end() noexcept { return Iterator(this, kEnd); }
  ConstIterator begin() const noexcept { return ConstIterator(this, head_); }
  ConstIterator end() const noexcept { return ConstIterator(this, kEnd); }

  // Most-recent key without promoting (empty Option when empty).
  Option<const K *> Newest() const noexcept {
    if (head_ == kEnd)
      return Option<const K *>{};
    return Option<const K *>{KeyAt(head_)};
  }
  Option<const K *> Oldest() const noexcept {
    if (tail_ == kEnd)
      return Option<const K *>{};
    return Option<const K *>{KeyAt(tail_)};
  }
};

// No header-level smoke: the cache owns non-trivial storage (not a literal
// type), so even default-state asserts cannot run at compile time. Full
// boundary coverage (empty/miss/evict/order/property-vs-model) lives in
// Suite 128.

} // namespace fn
