#pragma once

// Non-owning read-only view over a contiguous array (ptr + size).
//
// Zero allocation, trivially copyable, noexcept throughout: safe to use in
// both Direct .dll and CRT-free COFF .obj plugins. This is the human-facing
// return type for small queries (e.g. human::Team::Players) where the storage
// lifetime is documented at the call site (caller buffer or thread-local
// scratch — see the producing function).
//
// Unlike std::span this type is default-constructible to empty, compares by
// (data, size), and converts to std::span<const T> for interop with the
// existing Into()/Stream() APIs.

#include "fn/option.hpp"

#include <cstddef>
#include <span>
#include <type_traits>

namespace fn {

template <typename T> class ArrayView {
  const T *ptr_ = nullptr;
  size_t n_ = 0;

public:
  constexpr ArrayView() noexcept = default;
  constexpr ArrayView(const T *ptr, size_t n) noexcept
      : ptr_((ptr != nullptr && n != 0) ? ptr : nullptr),
        n_((ptr != nullptr && n != 0) ? n : 0) {}
  template <size_t N>
  constexpr ArrayView(const T (&arr)[N]) noexcept : ptr_(arr), n_(N) {}
  constexpr ArrayView(std::span<const T> s) noexcept
      : ptr_(s.empty() ? nullptr : s.data()), n_(s.size()) {}

  constexpr const T *data() const noexcept { return ptr_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t size() const noexcept { return n_; }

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
  constexpr size_t Len() const noexcept { return n_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool empty() const noexcept { return n_ == 0; }
  constexpr explicit operator bool() const noexcept { return n_ != 0; }

  constexpr const T &operator[](size_t i) const noexcept { return ptr_[i]; }

  // What: checked element access, empty Option when out of range.
  // Low-level: bounds compare, no host verbs.
  // Cost: O(1), no locks.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no locks.
  // Source: —
  // Since: —
  Option<const T*> At(size_t i) const noexcept {
    if (i >= n_ || ptr_ == nullptr) return {};
    return Option<const T*>{&ptr_[i]};
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T &front() const noexcept { return ptr_[0]; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T &back() const noexcept { return ptr_[n_ - 1]; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T *begin() const noexcept { return ptr_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T *end() const noexcept {
    return ptr_ != nullptr ? ptr_ + n_ : nullptr;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::span<const T> span() const noexcept {
    return ptr_ != nullptr ? std::span<const T>(ptr_, n_)
                           : std::span<const T>{};
  }
  constexpr operator std::span<const T>() const noexcept { return span(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr ArrayView first(size_t m) const noexcept {
    return ArrayView(ptr_, m < n_ ? m : n_);
  }

  constexpr bool operator==(const ArrayView &) const noexcept = default;
};

static_assert(std::is_trivially_copyable_v<ArrayView<int>>,
              "fn::ArrayView must stay trivially copyable");
static_assert(sizeof(ArrayView<int>) == sizeof(void *) + sizeof(size_t),
              "fn::ArrayView must stay a ptr+size pair");

// Mutable non-owning view over a contiguous array (ptr + size).
// Same lifetime rules as ArrayView, but allows in-place mutation
// (sort, fill, transform targets). Trivially copyable, noexcept.
template <typename T> class Span {
  T *ptr_ = nullptr;
  size_t n_ = 0;

public:
  constexpr Span() noexcept = default;
  constexpr Span(T *ptr, size_t n) noexcept
      : ptr_((ptr != nullptr && n != 0) ? ptr : nullptr),
        n_((ptr != nullptr && n != 0) ? n : 0) {}
  template <size_t N> constexpr Span(T (&arr)[N]) noexcept : ptr_(arr), n_(N) {}
  constexpr Span(std::span<T> s) noexcept
      : ptr_(s.empty() ? nullptr : s.data()), n_(s.size()) {}

  constexpr T *data() const noexcept { return ptr_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t size() const noexcept { return n_; }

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
  constexpr size_t Len() const noexcept { return n_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool empty() const noexcept { return n_ == 0; }
  constexpr explicit operator bool() const noexcept { return n_ != 0; }

  constexpr T &operator[](size_t i) const noexcept { return ptr_[i]; }

  // What: checked element access, empty Option when out of range.
  // Low-level: bounds compare, no host verbs.
  // Cost: O(1), no locks.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no locks.
  // Source: —
  // Since: —
  Option<T*> At(size_t i) const noexcept {
    if (i >= n_ || ptr_ == nullptr) return {};
    return Option<T*>{&ptr_[i]};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T &front() const noexcept { return ptr_[0]; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T &back() const noexcept { return ptr_[n_ - 1]; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T *begin() const noexcept { return ptr_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T *end() const noexcept {
    return ptr_ != nullptr ? ptr_ + n_ : nullptr;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::span<T> span() const noexcept {
    return ptr_ != nullptr ? std::span<T>(ptr_, n_) : std::span<T>{};
  }
  constexpr operator std::span<T>() const noexcept { return span(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Span first(size_t m) const noexcept {
    return Span(ptr_, m < n_ ? m : n_);
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr Span subspan(size_t off, size_t m) const noexcept {
    if (off >= n_)
      return Span();
    const size_t rest = n_ - off;
    return Span(ptr_ + off, m < rest ? m : rest);
  }

  constexpr operator ArrayView<const T>() const noexcept {
    return ArrayView<const T>(ptr_, n_);
  }

  constexpr bool operator==(const Span &) const noexcept = default;
};

static_assert(std::is_trivially_copyable_v<Span<int>>,
              "fn::Span must stay trivially copyable");
static_assert(sizeof(Span<int>) == sizeof(void *) + sizeof(size_t),
              "fn::Span must stay a ptr+size pair");

// Fixed-size owning array (std::array replacement): inline storage, no heap,
// no exceptions. Bounds are the caller's responsibility, like ArrayView.
template <typename T, size_t N> class Array {
  static_assert(N > 0, "fn::Array size must be > 0");

  T items_[N]{};

public:
  constexpr Array() noexcept = default;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T *data() noexcept { return items_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T *data() const noexcept { return items_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr size_t size() noexcept { return N; }

  // What: slot count, fn spelling of size().
  // Low-level: constant, no host verbs.
  // Cost: free.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: free.
  // Source: —
  // Since: —
  static constexpr size_t Len() noexcept { return N; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr bool empty() noexcept { return false; }

  constexpr T &operator[](size_t i) noexcept { return items_[i]; }
  constexpr const T &operator[](size_t i) const noexcept { return items_[i]; }

  // What: checked element access, empty Option when out of range.
  // Low-level: bounds compare, no host verbs.
  // Cost: O(1), no locks.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no locks.
  // Source: —
  // Since: —
  Option<T*> At(size_t i) noexcept {
    if (i >= N) return {};
    return Option<T*>{&items_[i]};
  }

  // What: checked const element access, empty Option when out of range.
  // Low-level: bounds compare, no host verbs.
  // Cost: O(1), no locks.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no locks.
  // Source: —
  // Since: —
  Option<const T*> At(size_t i) const noexcept {
    if (i >= N) return {};
    return Option<const T*>{&items_[i]};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T &front() noexcept { return items_[0]; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T &front() const noexcept { return items_[0]; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T &back() noexcept { return items_[N - 1]; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T &back() const noexcept { return items_[N - 1]; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T *begin() noexcept { return items_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr T *end() noexcept { return items_ + N; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T *begin() const noexcept { return items_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr const T *end() const noexcept { return items_ + N; }

  constexpr operator std::span<T>() noexcept { return {items_, N}; }
  constexpr operator std::span<const T>() const noexcept { return {items_, N}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::span<const T> AsSpan() const noexcept { return {items_, N}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::span<T> AsMutSpan() noexcept { return {items_, N}; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr void Fill(const T &v) noexcept(
      std::is_nothrow_copy_assignable_v<T>) {
    for (size_t i = 0; i < N; ++i)
      items_[i] = v;
  }

  constexpr bool operator==(const Array &) const noexcept = default;
};

} // namespace fn

namespace fn::detail_smoke {

constexpr bool ArraySmoke() {
  ::fn::Array<int, 4> a;
  a.Fill(7);
  if (a[0] != 7 || a.back() != 7 || a.size() != 4)
    return false;
  a[2] = 3;
  if (a[2] != 3)
    return false;
  ::fn::Span<int> s(a.AsMutSpan());
  s[0] = 1;
  if (a.front() != 1 || s.size() != 4)
    return false;
  if (s.subspan(1, 2).size() != 2 || s.subspan(9, 2).size() != 0)
    return false;
  ::fn::ArrayView<const int> v = s;
  if (v.size() != 4 || v[0] != 1)
    return false;
  return true;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::ArraySmoke(), "fn::Array/Span smoke");
