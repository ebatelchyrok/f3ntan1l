#pragma once


#include "fn/hash.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

namespace fn {

namespace detail_fixed {

enum class SlotState : uint8_t { Empty = 0, Filled = 1, Tombstone = 2 };

} // namespace detail_fixed


template <typename T, size_t N> class FixedSet {
  static_assert(N > 0, "fn::FixedSet capacity must be > 0");

  alignas(T) uint8_t buf_[N * sizeof(T)]{};
  detail_fixed::SlotState state_[N]{};
  size_t count_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *Slot(size_t i) noexcept {
    return reinterpret_cast<T *>(buf_ + i * sizeof(T));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const T *Slot(size_t i) const noexcept {
    return reinterpret_cast<const T *>(buf_ + i * sizeof(T));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t StartIdx(const T &key) const noexcept {
    return static_cast<size_t>(HashValue(key) % static_cast<uint64_t>(N));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool KeyEq(const T &a, const T &b) const noexcept {
    if constexpr (requires(const T &x, const T &y) {
                    { x == y } -> std::convertible_to<bool>;
                  }) {
      return a == b;
    } else {
      const auto *pa = reinterpret_cast<const uint8_t *>(&a);
      const auto *pb = reinterpret_cast<const uint8_t *>(&b);
      for (size_t i = 0; i < sizeof(T); ++i) {
        if (pa[i] != pb[i])
          return false;
      }
      return true;
    }
  }

public:
  constexpr FixedSet() noexcept = default;

  ~FixedSet() noexcept { Clear(); }

  FixedSet(const FixedSet &) = delete;
  FixedSet &operator=(const FixedSet &) = delete;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Clear() noexcept {
    for (size_t i = 0; i < N; ++i) {
      if (state_[i] == detail_fixed::SlotState::Filled)
        Slot(i)->~T();
      state_[i] = detail_fixed::SlotState::Empty;
    }
    count_ = 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Contains(const T &key) const noexcept {
    if (count_ == 0)
      return false;
    size_t idx = StartIdx(key);
    for (size_t probe = 0; probe < N; ++probe) {
      if (state_[idx] == detail_fixed::SlotState::Empty)
        return false;
      if (state_[idx] == detail_fixed::SlotState::Filled &&
          KeyEq(*Slot(idx), key)) {
        return true;
      }
      idx = (idx + 1) % N;
    }
    return false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Insert(const T &key) noexcept(std::is_nothrow_copy_constructible_v<T>) {
    size_t idx = StartIdx(key);
    size_t first_tomb = N;
    for (size_t probe = 0; probe < N; ++probe) {
      if (state_[idx] == detail_fixed::SlotState::Empty) {
        size_t target = (first_tomb != N) ? first_tomb : idx;
        ::new (Slot(target)) T(key);
        state_[target] = detail_fixed::SlotState::Filled;
        ++count_;
        return true;
      }
      if (state_[idx] == detail_fixed::SlotState::Tombstone &&
          first_tomb == N) {
        first_tomb = idx;
      }
      if (state_[idx] == detail_fixed::SlotState::Filled &&
          KeyEq(*Slot(idx), key)) {
        return false;
      }
      idx = (idx + 1) % N;
    }
    if (first_tomb != N) {
      ::new (Slot(first_tomb)) T(key);
      state_[first_tomb] = detail_fixed::SlotState::Filled;
      ++count_;
      return true;
    }
    return false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Insert(T &&key) noexcept(std::is_nothrow_move_constructible_v<T>) {
    size_t idx = StartIdx(key);
    size_t first_tomb = N;
    for (size_t probe = 0; probe < N; ++probe) {
      if (state_[idx] == detail_fixed::SlotState::Empty) {
        size_t target = (first_tomb != N) ? first_tomb : idx;
        ::new (Slot(target)) T(std::move(key));
        state_[target] = detail_fixed::SlotState::Filled;
        ++count_;
        return true;
      }
      if (state_[idx] == detail_fixed::SlotState::Tombstone &&
          first_tomb == N) {
        first_tomb = idx;
      }
      if (state_[idx] == detail_fixed::SlotState::Filled &&
          KeyEq(*Slot(idx), key)) {
        return false;
      }
      idx = (idx + 1) % N;
    }
    if (first_tomb != N) {
      ::new (Slot(first_tomb)) T(std::move(key));
      state_[first_tomb] = detail_fixed::SlotState::Filled;
      ++count_;
      return true;
    }
    return false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Remove(const T &key) noexcept {
    size_t idx = StartIdx(key);
    for (size_t probe = 0; probe < N; ++probe) {
      if (state_[idx] == detail_fixed::SlotState::Empty)
        return false;
      if (state_[idx] == detail_fixed::SlotState::Filled &&
          KeyEq(*Slot(idx), key)) {
        Slot(idx)->~T();
        state_[idx] = detail_fixed::SlotState::Tombstone;
        --count_;
        return true;
      }
      idx = (idx + 1) % N;
    }
    return false;
  }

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
  static constexpr size_t Capacity() noexcept { return N; }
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
  constexpr bool Full() const noexcept { return count_ >= N; }
};

template <typename T, size_t N> using FlatSet = FixedSet<T, N>;


template <typename K, typename V, size_t N> class FixedMap {
  static_assert(N > 0, "fn::FixedMap capacity must be > 0");

  struct Bucket {
    alignas(K) uint8_t key_buf[sizeof(K)]{};
    alignas(V) uint8_t val_buf[sizeof(V)]{};
    detail_fixed::SlotState state = detail_fixed::SlotState::Empty;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    K *Key() noexcept { return reinterpret_cast<K *>(key_buf); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const K *Key() const noexcept {
      return reinterpret_cast<const K *>(key_buf);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    V *Val() noexcept { return reinterpret_cast<V *>(val_buf); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const V *Val() const noexcept {
      return reinterpret_cast<const V *>(val_buf);
    }
  };

  Bucket slots_[N]{};
  size_t count_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static size_t StartIdx(const K &key) noexcept {
    return static_cast<size_t>(HashValue(key) % static_cast<uint64_t>(N));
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

  struct Probe {
    size_t idx = N;
    bool found = false;
  };

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Probe ProbeFor(const K &key) noexcept {
    Probe p{};
    size_t idx = StartIdx(key);
    size_t first_tomb = N;
    for (size_t probe = 0; probe < N; ++probe) {
      if (slots_[idx].state == detail_fixed::SlotState::Empty) {
        p.idx = (first_tomb != N) ? first_tomb : idx;
        return p;
      }
      if (slots_[idx].state == detail_fixed::SlotState::Tombstone &&
          first_tomb == N) {
        first_tomb = idx;
      }
      if (slots_[idx].state == detail_fixed::SlotState::Filled &&
          KeyEq(*slots_[idx].Key(), key)) {
        p.idx = idx;
        p.found = true;
        return p;
      }
      idx = (idx + 1) % N;
    }
    p.idx = first_tomb;
    return p;
  }

public:
  FixedMap() noexcept = default;

  ~FixedMap() noexcept { Clear(); }

  FixedMap(const FixedMap &) = delete;
  FixedMap &operator=(const FixedMap &) = delete;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Clear() noexcept {
    for (size_t i = 0; i < N; ++i) {
      if (slots_[i].state == detail_fixed::SlotState::Filled) {
        slots_[i].Key()->~K();
        slots_[i].Val()->~V();
      }
      slots_[i].state = detail_fixed::SlotState::Empty;
    }
    count_ = 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  V *Find(const K &key) noexcept {
    size_t idx = StartIdx(key);
    for (size_t probe = 0; probe < N; ++probe) {
      if (slots_[idx].state == detail_fixed::SlotState::Empty)
        return nullptr;
      if (slots_[idx].state == detail_fixed::SlotState::Filled &&
          KeyEq(*slots_[idx].Key(), key)) {
        return slots_[idx].Val();
      }
      idx = (idx + 1) % N;
    }
    return nullptr;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const V *Find(const K &key) const noexcept {
    size_t idx = StartIdx(key);
    for (size_t probe = 0; probe < N; ++probe) {
      if (slots_[idx].state == detail_fixed::SlotState::Empty)
        return nullptr;
      if (slots_[idx].state == detail_fixed::SlotState::Filled &&
          KeyEq(*slots_[idx].Key(), key)) {
        return slots_[idx].Val();
      }
      idx = (idx + 1) % N;
    }
    return nullptr;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Contains(const K &key) const noexcept { return Find(key) != nullptr; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  V *InsertOrAssign(const K &key, const V &val) {
    Probe p = ProbeFor(key);
    if (p.idx == N)
      return nullptr;
    if (p.found) {
      *slots_[p.idx].Val() = val;
      return slots_[p.idx].Val();
    }
    ::new (slots_[p.idx].Key()) K(key);
    ::new (slots_[p.idx].Val()) V(val);
    slots_[p.idx].state = detail_fixed::SlotState::Filled;
    ++count_;
    return slots_[p.idx].Val();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  V *InsertOrAssign(const K &key, V &&val) {
    Probe p = ProbeFor(key);
    if (p.idx == N)
      return nullptr;
    if (p.found) {
      *slots_[p.idx].Val() = std::move(val);
      return slots_[p.idx].Val();
    }
    ::new (slots_[p.idx].Key()) K(key);
    ::new (slots_[p.idx].Val()) V(std::move(val));
    slots_[p.idx].state = detail_fixed::SlotState::Filled;
    ++count_;
    return slots_[p.idx].Val();
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Remove(const K &key) noexcept {
    size_t idx = StartIdx(key);
    for (size_t probe = 0; probe < N; ++probe) {
      if (slots_[idx].state == detail_fixed::SlotState::Empty)
        return false;
      if (slots_[idx].state == detail_fixed::SlotState::Filled &&
          KeyEq(*slots_[idx].Key(), key)) {
        slots_[idx].Key()->~K();
        slots_[idx].Val()->~V();
        slots_[idx].state = detail_fixed::SlotState::Tombstone;
        --count_;
        return true;
      }
      idx = (idx + 1) % N;
    }
    return false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  V GetOr(const K &key, V fallback) const noexcept {
    const V *p = Find(key);
    return p != nullptr ? *p : fallback;
  }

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
  static constexpr size_t Capacity() noexcept { return N; }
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
  constexpr bool Full() const noexcept { return count_ >= N; }
};


template <typename T, size_t N> class FixedStack {
  static_assert(N > 0, "fn::FixedStack capacity must be > 0");

  alignas(T) uint8_t buf_[N * sizeof(T)]{};
  size_t size_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *At(size_t i) noexcept {
    return reinterpret_cast<T *>(buf_ + i * sizeof(T));
  }

public:
  constexpr FixedStack() noexcept = default;

  ~FixedStack() noexcept { Clear(); }

  FixedStack(const FixedStack &) = delete;
  FixedStack &operator=(const FixedStack &) = delete;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Clear() noexcept {
    for (size_t i = 0; i < size_; ++i)
      At(i)->~T();
    size_ = 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Push(const T &v) noexcept(std::is_nothrow_copy_constructible_v<T>) {
    if (size_ >= N)
      return false;
    ::new (At(size_)) T(v);
    ++size_;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Push(T &&v) noexcept(std::is_nothrow_move_constructible_v<T>) {
    if (size_ >= N)
      return false;
    ::new (At(size_)) T(std::move(v));
    ++size_;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename... Args>
  T *Emplace(Args &&...args) noexcept(
      std::is_nothrow_constructible_v<T, Args &&...>) {
    if (size_ >= N)
      return nullptr;
    T *slot = ::new (At(size_)) T(std::forward<Args>(args)...);
    ++size_;
    return slot;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Pop() noexcept {
    if (size_ == 0)
      return false;
    At(size_ - 1)->~T();
    --size_;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *Top() noexcept { return size_ == 0 ? nullptr : At(size_ - 1); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const T *Top() const noexcept {
    return size_ == 0
               ? nullptr
               : reinterpret_cast<const T *>(buf_ + (size_ - 1) * sizeof(T));
  }

  T &operator[](size_t i) noexcept { return *At(i); }
  const T &operator[](size_t i) const noexcept {
    return *reinterpret_cast<const T *>(buf_ + i * sizeof(T));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *begin() noexcept { return reinterpret_cast<T *>(buf_); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *end() noexcept { return reinterpret_cast<T *>(buf_) + size_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const T *begin() const noexcept { return reinterpret_cast<const T *>(buf_); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const T *end() const noexcept {
    return reinterpret_cast<const T *>(buf_) + size_;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Size() const noexcept { return size_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr size_t Capacity() noexcept { return N; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Empty() const noexcept { return size_ == 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Full() const noexcept { return size_ >= N; }
};


template <typename T, size_t N> class FixedQueue {
  static_assert(N > 0, "fn::FixedQueue capacity must be > 0");

  alignas(T) uint8_t buf_[N * sizeof(T)]{};
  size_t head_ = 0;
  size_t size_ = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *At(size_t logical) noexcept {
    return reinterpret_cast<T *>(buf_ + ((head_ + logical) % N) * sizeof(T));
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const T *At(size_t logical) const noexcept {
    return reinterpret_cast<const T *>(buf_ +
                                       ((head_ + logical) % N) * sizeof(T));
  }

public:
  constexpr FixedQueue() noexcept = default;

  ~FixedQueue() noexcept { Clear(); }

  FixedQueue(const FixedQueue &) = delete;
  FixedQueue &operator=(const FixedQueue &) = delete;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Clear() noexcept {
    for (size_t i = 0; i < size_; ++i)
      At(i)->~T();
    head_ = 0;
    size_ = 0;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool PushBack(const T &v) noexcept(std::is_nothrow_copy_constructible_v<T>) {
    if (size_ >= N)
      return false;
    ::new (At(size_)) T(v);
    ++size_;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool PushBack(T &&v) noexcept(std::is_nothrow_move_constructible_v<T>) {
    if (size_ >= N)
      return false;
    ::new (At(size_)) T(std::move(v));
    ++size_;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename... Args>
  T *EmplaceBack(Args &&...args) noexcept(
      std::is_nothrow_constructible_v<T, Args &&...>) {
    if (size_ >= N)
      return nullptr;
    T *slot = ::new (At(size_)) T(std::forward<Args>(args)...);
    ++size_;
    return slot;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool PopFront() noexcept {
    if (size_ == 0)
      return false;
    At(0)->~T();
    head_ = (head_ + 1) % N;
    --size_;
    return true;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *Front() noexcept { return size_ == 0 ? nullptr : At(0); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const T *Front() const noexcept { return size_ == 0 ? nullptr : At(0); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  T *Back() noexcept { return size_ == 0 ? nullptr : At(size_ - 1); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  const T *Back() const noexcept {
    return size_ == 0 ? nullptr : At(size_ - 1);
  }

  T &operator[](size_t i) noexcept { return *At(i); }
  const T &operator[](size_t i) const noexcept { return *At(i); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Size() const noexcept { return size_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr size_t Capacity() noexcept { return N; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Empty() const noexcept { return size_ == 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Full() const noexcept { return size_ >= N; }
};

} // namespace fn

static_assert(::fn::FixedSet<int, 8>::Capacity() == 8, "fn::FixedSet capacity");
static_assert(::fn::FixedMap<int, int, 16>::Capacity() == 16,
              "fn::FixedMap capacity");
static_assert(::fn::FixedStack<int, 4>::Capacity() == 4,
              "fn::FixedStack capacity");
static_assert(::fn::FixedQueue<int, 4>::Capacity() == 4,
              "fn::FixedQueue capacity");
