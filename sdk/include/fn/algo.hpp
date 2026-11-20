#pragma once

// fn:: allocation-free algorithms over std::span for COFF/.obj plugins.
// Header-only, no heap, no CRT/STL algorithms, noexcept where the element
// operations permit. Sorting is stable: equal elements keep their order.

#include "fn/core_stl.hpp"

#include <cstddef>
#include <span>
#include <type_traits>
#include <utility>

namespace fn {

struct Less {
  template <typename A, typename B>
  constexpr bool operator()(const A &a, const B &b) const
      noexcept(noexcept(a < b)) {
    return a < b;
  }
};

namespace detail_algo {

template <typename T>
constexpr void ShiftMove(T &dst, T &src) noexcept(
    std::is_move_assignable_v<T> ? std::is_nothrow_move_assignable_v<T>
                                 : std::is_nothrow_move_constructible_v<T>) {
  if constexpr (std::is_move_assignable_v<T>) {
    dst = std::move(src);
  } else {
    dst.~T();
    ::new (&dst) T(std::move(src));
  }
}

template <typename T, typename Cmp>
constexpr void InsertionSortSpan(std::span<T> s, Cmp &&cmp) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &> &&
    std::is_nothrow_move_constructible_v<T> &&
    noexcept(ShiftMove(s[0], s[0]))) {
  for (size_t i = 1; i < s.size(); ++i) {
    if (!cmp(s[i], s[i - 1]))
      continue;
    T key = std::move(s[i]);
    size_t j = i;
    do {
      ShiftMove(s[j], s[j - 1]);
      --j;
    } while (j > 0 && cmp(key, s[j - 1]));
    ShiftMove(s[j], key);
  }
}

// Stable in-place merge of [lo, mid) and [mid, hi) by single-element
// rotation. Equal elements are taken from the left run first.
template <typename T, typename Cmp>
constexpr void
InplaceMerge(std::span<T> s, size_t lo, size_t mid, size_t hi,
             Cmp &&cmp) noexcept(std::is_nothrow_invocable_v<Cmp, const T &,
                                                             const T &> &&
                                 std::is_nothrow_move_constructible_v<T> &&
                                 noexcept(ShiftMove(s[0], s[0]))) {
  size_t i = lo;
  size_t j = mid;
  while (i < j && j < hi) {
    if (cmp(s[j], s[i])) {
      T tmp = std::move(s[j]);
      for (size_t k = j; k > i; --k)
        ShiftMove(s[k], s[k - 1]);
      ShiftMove(s[i], tmp);
      ++i;
      ++j;
    } else {
      ++i;
    }
  }
}

template <typename T, typename Cmp>
constexpr void MergeSortImpl(std::span<T> s, Cmp &&cmp) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &> &&
    std::is_nothrow_move_constructible_v<T> &&
    noexcept(ShiftMove(s[0], s[0]))) {
  constexpr size_t kRun = 32;
  const size_t n = s.size();
  for (size_t base = 0; base < n; base += kRun) {
    size_t run_end = base + kRun < n ? base + kRun : n;
    for (size_t i = base + 1; i < run_end; ++i) {
      if (!cmp(s[i], s[i - 1]))
        continue;
      T key = std::move(s[i]);
      size_t j = i;
      do {
        ShiftMove(s[j], s[j - 1]);
        --j;
      } while (j > base && cmp(key, s[j - 1]));
      ShiftMove(s[j], key);
    }
  }
  for (size_t width = kRun; width < n;) {
    for (size_t lo = 0; lo < n; lo += 2 * width) {
      size_t mid = lo + width < n ? lo + width : n;
      size_t hi = lo + 2 * width < n ? lo + 2 * width : n;
      if (mid < hi)
        InplaceMerge(s, lo, mid, hi, cmp);
    }
    if (width > n / 2)
      break;
    width *= 2;
  }
}

} // namespace detail_algo

// ---- scalar helpers ----

template <typename T>
constexpr const T &Min(const T &a, const T &b) noexcept(noexcept(b < a)) {
  return b < a ? b : a;
}

template <typename T, typename Cmp>
constexpr const T &Min(const T &a, const T &b, Cmp &&cmp) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &>) {
  return cmp(b, a) ? b : a;
}

template <typename T>
constexpr const T &Max(const T &a, const T &b) noexcept(noexcept(a < b)) {
  return a < b ? b : a;
}

template <typename T, typename Cmp>
constexpr const T &Max(const T &a, const T &b, Cmp &&cmp) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &>) {
  return cmp(a, b) ? b : a;
}

template <typename T>
constexpr const T &Clamp(const T &v, const T &lo,
                         const T &hi) noexcept(noexcept(hi < v) &&
                                               noexcept(v < lo)) {
  return v < lo ? lo : (hi < v ? hi : v);
}

template <typename T, typename Cmp>
constexpr const T &
Clamp(const T &v, const T &lo, const T &hi, Cmp &&cmp) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &>) {
  return cmp(v, lo) ? lo : (cmp(hi, v) ? hi : v);
}

// Clamp into [lo, hi] in the source domain, then convert to Dst.
template <typename Dst, typename T>
constexpr Dst ClampTo(T v, T lo, T hi) noexcept {
  if (v < lo)
    v = lo;
  if (hi < v)
    v = hi;
  return static_cast<Dst>(v);
}

template <typename T, typename U>
constexpr auto Lerp(const T &a, const T &b,
                    U t) noexcept(noexcept(a + (b - a) * t)) {
  return a + (b - a) * t;
}

template <typename T> constexpr T Abs(T v) noexcept {
  return v < T{0} ? -v : v;
}

template <typename T>
constexpr void Swap(T &a,
                    T &b) noexcept(std::is_nothrow_move_constructible_v<T> &&
                                   std::is_nothrow_move_assignable_v<T>) {
  T tmp = std::move(a);
  a = std::move(b);
  b = std::move(tmp);
}

// ---- span helpers ----

template <typename T>
constexpr void
Reverse(std::span<T> s) noexcept(std::is_nothrow_move_assignable_v<T>) {
  if (s.empty())
    return;
  size_t i = 0;
  size_t j = s.size() - 1;
  while (i < j) {
    T tmp = std::move(s[i]);
    s[i] = std::move(s[j]);
    s[j] = std::move(tmp);
    ++i;
    --j;
  }
}

template <typename T>
constexpr T *Find(std::span<T> s,
                  const T &value) noexcept(noexcept(s[0] == value)) {
  for (auto &e : s) {
    if (e == value)
      return &e;
  }
  return nullptr;
}

template <typename T, typename Pred>
constexpr T *
FindIf(std::span<T> s,
       Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
  for (auto &e : s) {
    if (pred(e))
      return &e;
  }
  return nullptr;
}

template <typename T, typename Pred>
constexpr Option<size_t> FindIndexIf(std::span<T> s, Pred &&pred) noexcept(
    std::is_nothrow_invocable_v<Pred, T &> &&
    std::is_nothrow_copy_constructible_v<size_t>) {
  for (size_t i = 0; i < s.size(); ++i) {
    if (pred(s[i]))
      return Option<size_t>(i);
  }
  return {};
}

template <typename T, typename Pred>
constexpr size_t
CountIf(std::span<T> s,
        Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
  size_t n = 0;
  for (auto &e : s) {
    if (pred(e))
      ++n;
  }
  return n;
}

template <typename T, typename U, typename Op>
constexpr U
Accumulate(std::span<const T> s, U init,
           Op &&op) noexcept(std::is_nothrow_invocable_v<Op, U, const T &>) {
  for (const auto &e : s)
    init = op(init, e);
  return init;
}

// Element-wise map into a caller-provided destination. Returns items written.
template <typename T, typename U, typename F>
constexpr size_t
Transform(std::span<const T> src, std::span<U> dst,
          F &&f) noexcept(std::is_nothrow_invocable_v<F, const T &>) {
  const size_t n = src.size() < dst.size() ? src.size() : dst.size();
  for (size_t i = 0; i < n; ++i)
    dst[i] = f(src[i]);
  return n;
}

// In-place map of f(v) -> v.
template <typename T, typename F>
constexpr void Transform(std::span<T> s,
                         F &&f) noexcept(std::is_nothrow_invocable_v<F, T &>) {
  for (auto &e : s)
    e = f(e);
}

template <typename T, typename Pred>
constexpr bool
All(std::span<T> s,
    Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
  for (auto &e : s) {
    if (!pred(e))
      return false;
  }
  return true;
}

template <typename T, typename Pred>
constexpr bool
Any(std::span<T> s,
    Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
  for (auto &e : s) {
    if (pred(e))
      return true;
  }
  return false;
}

template <typename T, typename Pred>
constexpr bool
None(std::span<T> s,
     Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
  return !Any(s, pred);
}

template <typename T>
constexpr T *MinElement(std::span<T> s) noexcept(noexcept(s[0] < s[1])) {
  if (s.empty())
    return nullptr;
  T *best = &s[0];
  for (size_t i = 1; i < s.size(); ++i) {
    if (s[i] < *best)
      best = &s[i];
  }
  return best;
}

template <typename T>
constexpr T *MaxElement(std::span<T> s) noexcept(noexcept(s[0] < s[1])) {
  if (s.empty())
    return nullptr;
  T *best = &s[0];
  for (size_t i = 1; i < s.size(); ++i) {
    if (*best < s[i])
      best = &s[i];
  }
  return best;
}

// Stable sorts: equal elements keep their relative order, no allocations.
template <typename T, typename Cmp = Less>
constexpr void MergeSort(std::span<T> s, Cmp cmp = Cmp{}) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &> &&
    std::is_nothrow_move_constructible_v<T> &&
    noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  if (s.size() < 2)
    return;
  detail_algo::MergeSortImpl(s, cmp);
}

template <typename T, typename Cmp = Less>
constexpr void StableSort(std::span<T> s, Cmp cmp = Cmp{}) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &> &&
    std::is_nothrow_move_constructible_v<T> &&
    noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  MergeSort(s, cmp);
}

// Compacts consecutive duplicates in place, returns the surviving length.
// The caller shrinks its own view: s = s.subspan(0, Unique(s)).
template <typename T, typename Eq>
constexpr size_t Unique(std::span<T> s, Eq &&eq) noexcept(
    std::is_nothrow_invocable_v<Eq, const T &, const T &> &&
    std::is_nothrow_move_assignable_v<T>) {
  if (s.size() < 2)
    return s.size();
  size_t w = 1;
  for (size_t r = 1; r < s.size(); ++r) {
    if (!eq(s[r], s[w - 1])) {
      if (r != w)
        s[w] = std::move(s[r]);
      ++w;
    }
  }
  return w;
}

template <typename T>
constexpr size_t
Unique(std::span<T> s) noexcept(noexcept(s[0] == s[1]) &&
                                std::is_nothrow_move_assignable_v<T>) {
  if (s.size() < 2)
    return s.size();
  size_t w = 1;
  for (size_t r = 1; r < s.size(); ++r) {
    if (!(s[r] == s[w - 1])) {
      if (r != w)
        s[w] = std::move(s[r]);
      ++w;
    }
  }
  return w;
}

} // namespace fn

// Compile-time smoke: scalar helpers plus a stable sort over a tiny array.
static_assert(::fn::Min(3, 7) == 3, "fn::Min smoke");
static_assert(::fn::Max(3, 7) == 7, "fn::Max smoke");
static_assert(::fn::Clamp(9, 0, 5) == 5, "fn::Clamp smoke");
static_assert(::fn::Clamp(-2, 0, 5) == 0, "fn::Clamp low smoke");
static_assert(::fn::ClampTo<int>(9.5f, 0.0f, 5.0f) == 5, "fn::ClampTo smoke");
static_assert(::fn::Lerp(0.0f, 10.0f, 0.25f) == 2.5f, "fn::Lerp smoke");
static_assert(::fn::Abs(-4) == 4, "fn::Abs smoke");

namespace fn::detail_smoke {

constexpr bool AlgoSortSmoke() {
  int a[9] = {5, 2, 8, 2, 9, 1, 5, 0, 3};
  ::fn::StableSort(std::span<int>(a));
  for (int i = 1; i < 9; ++i) {
    if (a[i - 1] > a[i])
      return false;
  }
  return a[0] == 0 && a[8] == 9;
}

constexpr bool AlgoUniqueSmoke() {
  int a[6] = {1, 1, 2, 3, 3, 3};
  size_t n = ::fn::Unique(std::span<int>(a));
  return n == 3 && a[0] == 1 && a[1] == 2 && a[2] == 3;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::AlgoSortSmoke(), "fn::StableSort smoke");
static_assert(::fn::detail_smoke::AlgoUniqueSmoke(), "fn::Unique smoke");
