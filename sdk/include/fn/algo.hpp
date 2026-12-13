#pragma once

// fn:: allocation-free algorithms over std::span for COFF/.obj plugins.
// Header-only, no heap, no CRT/STL algorithms, noexcept where the element
// operations permit. Sorting is stable: equal elements keep their order.

#include "fn/option.hpp"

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
    noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  for (size_t i = 1; i < s.size(); ++i) {
    if (!cmp(s[i], s[i - 1]))
      continue;
    T key = std::move(s[i]);
    size_t j = i;
    do {
      detail_algo::ShiftMove(s[j], s[j - 1]);
      --j;
    } while (j > 0 && cmp(key, s[j - 1]));
    detail_algo::ShiftMove(s[j], key);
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
                                 noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  size_t i = lo;
  size_t j = mid;
  while (i < j && j < hi) {
    if (cmp(s[j], s[i])) {
      T tmp = std::move(s[j]);
      for (size_t k = j; k > i; --k)
        detail_algo::ShiftMove(s[k], s[k - 1]);
      detail_algo::ShiftMove(s[i], tmp);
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
    noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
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
        detail_algo::ShiftMove(s[j], s[j - 1]);
        --j;
      } while (j > base && cmp(key, s[j - 1]));
      detail_algo::ShiftMove(s[j], key);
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

// Default sort: stable, allocation-free. Same engine as StableSort,
// short name for the common case.
template <typename T, typename Cmp = Less>
constexpr void Sort(std::span<T> s, Cmp cmp = Cmp{}) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &> &&
    std::is_nothrow_move_constructible_v<T> &&
    noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  StableSort(s, cmp);
}

namespace detail_algo {

// Lomuto partition of [lo, hi) around the median of lo/mid/hi-1.
// Returns the pivot's final index. Move-only, no allocation.
template <typename T, typename Cmp>
constexpr size_t Lomuto(std::span<T> s, size_t lo, size_t hi,
                        Cmp &&cmp) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &> &&
    std::is_nothrow_move_constructible_v<T> &&
    std::is_nothrow_move_assignable_v<T>) {
  const size_t mid = lo + (hi - lo) / 2;
  if (cmp(s[mid], s[lo]))
    Swap(s[lo], s[mid]);
  if (cmp(s[hi - 1], s[lo]))
    Swap(s[lo], s[hi - 1]);
  if (cmp(s[hi - 1], s[mid]))
    Swap(s[mid], s[hi - 1]);
  Swap(s[mid], s[hi - 1]);
  size_t store = lo;
  for (size_t i = lo; i < hi - 1; ++i) {
    if (cmp(s[i], s[hi - 1])) {
      if (store != i)
        Swap(s[store], s[i]);
      ++store;
    }
  }
  if (store != hi - 1)
    Swap(s[store], s[hi - 1]);
  return store;
}

} // namespace detail_algo

// Quickselect: after the call s[n] holds the element that a full sort would
// place there, [0, n) <= s[n] <= (n, size). Average O(n), worst O(n^2) on
// adversarial input (median-of-three keeps sorted input linear). No-op when
// the span is empty or n is out of range.
template <typename T, typename Cmp = Less>
constexpr void NthElement(std::span<T> s, size_t n, Cmp cmp = Cmp{}) noexcept(
    std::is_nothrow_invocable_v<Cmp, const T &, const T &> &&
    std::is_nothrow_move_constructible_v<T> &&
    std::is_nothrow_move_assignable_v<T>) {
  if (s.size() < 2 || n >= s.size())
    return;
  size_t lo = 0;
  size_t hi = s.size();
  while (hi - lo > 1) {
    const size_t p = detail_algo::Lomuto(s, lo, hi, cmp);
    if (p == n)
      return;
    if (n < p)
      hi = p;
    else
      lo = p + 1;
  }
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

// ---- search: lower/upper bound + binary search (sorted spans) ----

template <typename T, typename V, typename Cmp = Less>
constexpr size_t LowerBound(std::span<const T> s, const V &v,
                            Cmp cmp = {}) noexcept(noexcept(cmp(s[0], v))) {
  size_t lo = 0, hi = s.size();
  while (lo < hi) {
    const size_t mid = lo + (hi - lo) / 2;
    if (cmp(s[mid], v))
      lo = mid + 1;
    else
      hi = mid;
  }
  return lo;
}

template <typename T, typename V, typename Cmp = Less>
constexpr size_t UpperBound(std::span<const T> s, const V &v,
                            Cmp cmp = {}) noexcept(noexcept(cmp(v, s[0]))) {
  size_t lo = 0, hi = s.size();
  while (lo < hi) {
    const size_t mid = lo + (hi - lo) / 2;
    if (cmp(v, s[mid]))
      hi = mid;
    else
      lo = mid + 1;
  }
  return lo;
}

template <typename T, typename V, typename Cmp = Less>
constexpr bool BinarySearch(std::span<const T> s, const V &v,
                            Cmp cmp = {}) noexcept(noexcept(cmp(s[0], v))) {
  const size_t i = LowerBound(s, v, cmp);
  return i < s.size() && !cmp(s[i], v) && !cmp(v, s[i]);
}

// ---- partition: [first, mid) satisfies pred, returns mid ----

template <typename T, typename Pred>
constexpr size_t Partition(std::span<T> s, Pred &&pred) noexcept(
    std::is_nothrow_invocable_v<Pred, const T &> &&
    noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  size_t w = 0;
  for (size_t r = 0; r < s.size(); ++r) {
    if (pred(s[r])) {
      if (r != w)
        detail_algo::ShiftMove(s[w], s[r]);
      ++w;
    }
  }
  return w;
}

// ---- score extrema (SAM-76, high sugar): argmax/argmin by projected score ----
//
// Low-level equivalent — ручной best-цикл, как в plugins/starter_script.cpp:59-66
// или plugins/sam68_ward_tri.cpp:74-83:
//
//   const T *best = nullptr; float best_s = 0.0f; bool have = false;
//   for (const T &e : s) {
//     const float v = score(e);
//     if (!have || best_s < v) { best = &e; best_s = v; have = true; }
//   }
//
// Sugar чинит три класса ошибок ручного цикла: (1) пустой спан даёт nullptr,
// а не индекс 0 (индексные MinElement/MaxElement ниже возвращают 0 на пустом
// спане — взятие span[0] после них OOB); (2) NaN-скор никогда не побеждает —
// такие элементы пропускаются (та же политика, что у dota::human::BestByOption
// и fn::par::BestBy); (3) направление живёт в имени (MaxOf/MinOf), а не в знаке
// сравнения, который легко перевернуть. Ничьи выигрывает первый элемент
// (stable, как сортировки выше). Компонуется с dota::pred-проекциями
// (MaxOf(creeps, pred::hp_pct)) и со стримами через AsSpan().
//
// Время жизни: возврат — указатель ВНУТРЬ переданного спана, он жив не дольше
// спана. Стрим обязательно привязать к именованной переменной и только потом
// брать AsSpan() (как в тестах: `auto foes = ...; MinOf(foes.AsSpan(), ...)`);
// `MinOf(World::Heroes().EnemiesOf(me).Alive().AsSpan(), ...)` — висячий
// указатель сразу по окончании выражения (временный стрим мёртв, спан и
// указатель — вместе с ним). Скор уже считает UnitStream::BestBy/MinBy —
// использовать их, а не этот дубль через AsSpan().
template <typename T, typename ScoreFn>
constexpr const T *MaxOf(std::span<const T> s, ScoreFn &&score) noexcept(
    noexcept(score(s[0])) && noexcept(score(s[0]) < score(s[0]))) {
  using S = std::remove_cvref_t<decltype(score(s[0]))>;
  S best_s{};
  const T *best = nullptr;
  for (const T &e : s) {
    S v = score(e);
    if constexpr (std::is_floating_point_v<S>) {
      if (!(v == v))
        continue; // NaN never wins, even as the only score
    }
    if (best == nullptr || best_s < v) {
      best = &e;
      best_s = v;
    }
  }
  return best;
}

template <typename T, typename ScoreFn>
constexpr const T *MinOf(std::span<const T> s, ScoreFn &&score) noexcept(
    noexcept(score(s[0])) && noexcept(score(s[0]) < score(s[0]))) {
  using S = std::remove_cvref_t<decltype(score(s[0]))>;
  S best_s{};
  const T *best = nullptr;
  for (const T &e : s) {
    S v = score(e);
    if constexpr (std::is_floating_point_v<S>) {
      if (!(v == v))
        continue; // NaN never wins, even as the only score
    }
    if (best == nullptr || v < best_s) {
      best = &e;
      best_s = v;
    }
  }
  return best;
}

// ---- extrema: index of min/max, s.size() when empty ----

template <typename T, typename Cmp = Less>
constexpr size_t MinElement(std::span<const T> s,
                            Cmp cmp = {}) noexcept(noexcept(cmp(s[0], s[0]))) {
  if (s.empty())
    return 0;
  size_t best = 0;
  for (size_t i = 1; i < s.size(); ++i) {
    if (cmp(s[i], s[best]))
      best = i;
  }
  return best;
}

template <typename T, typename Cmp = Less>
constexpr size_t MaxElement(std::span<const T> s,
                            Cmp cmp = {}) noexcept(noexcept(cmp(s[0], s[0]))) {
  if (s.empty())
    return 0;
  size_t best = 0;
  for (size_t i = 1; i < s.size(); ++i) {
    if (cmp(s[best], s[i]))
      best = i;
  }
  return best;
}

// ---- binary heap over a span (priority queue without allocation): ----
// MakeHeap once, then PopHeap (moves max to back, shrinks logical size)
// and PushHeap (extends logical size by one) keep the invariant.

template <typename T, typename Cmp = Less>
constexpr void PushHeap(std::span<T> s, size_t n,
                        Cmp cmp = {}) noexcept(noexcept(cmp(s[0], s[0])) &&
                                             noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  if (n == 0 || n > s.size())
    return;
  size_t i = n - 1;
  while (i > 0) {
    const size_t parent = (i - 1) / 2;
    if (cmp(s[parent], s[i])) {
      T tmp = std::move(s[i]);
      detail_algo::ShiftMove(s[i], s[parent]);
      detail_algo::ShiftMove(s[parent], tmp);
      i = parent;
    } else {
      break;
    }
  }
}

template <typename T, typename Cmp = Less>
constexpr void PopHeap(std::span<T> s, size_t n,
                       Cmp cmp = {}) noexcept(noexcept(cmp(s[0], s[0])) &&
                                            noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  if (n <= 1 || n > s.size())
    return;
  T tmp = std::move(s[0]);
  detail_algo::ShiftMove(s[0], s[n - 1]);
  detail_algo::ShiftMove(s[n - 1], tmp);
  size_t i = 0;
  for (;;) {
    const size_t left = 2 * i + 1;
    const size_t right = left + 1;
    size_t largest = i;
    if (left < n - 1 && cmp(s[largest], s[left]))
      largest = left;
    if (right < n - 1 && cmp(s[largest], s[right]))
      largest = right;
    if (largest == i)
      break;
    T t2 = std::move(s[i]);
    detail_algo::ShiftMove(s[i], s[largest]);
    detail_algo::ShiftMove(s[largest], t2);
    i = largest;
  }
}

template <typename T, typename Cmp = Less>
constexpr void MakeHeap(std::span<T> s,
                        Cmp cmp = {}) noexcept(noexcept(cmp(s[0], s[0])) &&
                                             noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
  for (size_t n = 2; n <= s.size(); ++n)
    PushHeap(s, n, cmp);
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

namespace fn::detail_smoke {

constexpr bool AlgoSortNthSmoke() {
  int a[9] = {5, 2, 8, 2, 9, 1, 5, 0, 3};
  ::fn::Sort(std::span<int>(a));
  for (int i = 1; i < 9; ++i) {
    if (a[i - 1] > a[i])
      return false;
  }
  int b[9] = {5, 2, 8, 2, 9, 1, 5, 0, 3};
  ::fn::NthElement(std::span<int>(b), 4);
  if (b[4] != 3)
    return false;
  for (int i = 0; i < 4; ++i) {
    if (b[i] > b[4])
      return false;
  }
  for (int i = 5; i < 9; ++i) {
    if (b[i] < b[4])
      return false;
  }
  ::fn::NthElement(std::span<int>(b), 0);
  if (b[0] != 0)
    return false;
  ::fn::NthElement(std::span<int>(b), 8);
  if (b[8] != 9)
    return false;
  return true;
}

constexpr bool AlgoSearchSmoke() {
  int a[7] = {1, 2, 2, 4, 5, 5, 9};
  const std::span<const int> s(a);
  if (::fn::LowerBound(s, 2) != 1)
    return false;
  if (::fn::UpperBound(s, 5) != 6)
    return false;
  if (!::fn::BinarySearch(s, 4))
    return false;
  if (::fn::BinarySearch(s, 3))
    return false;
  if (::fn::MinElement(s) != 0)
    return false;
  if (::fn::MaxElement(s) != 6)
    return false;
  return true;
}

constexpr bool AlgoPartitionHeapSmoke() {
  int a[6] = {5, 1, 4, 2, 3, 0};
  const size_t mid =
      ::fn::Partition(std::span<int>(a), [](const int &v) { return v < 3; });
  if (mid != 3)
    return false;
  for (size_t i = 0; i < mid; ++i) {
    if (!(a[i] < 3))
      return false;
  }
  int h[5] = {3, 1, 4, 1, 5};
  ::fn::MakeHeap(std::span<int>(h));
  if (h[0] != 5)
    return false;
  ::fn::PopHeap(std::span<int>(h), 5);
  if (h[4] != 5 || h[0] != 4)
    return false;
  ::fn::PushHeap(std::span<int>(h), 5);
  return h[0] == 5;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::AlgoSortNthSmoke(), "fn sort/nth smoke");
static_assert(::fn::detail_smoke::AlgoSearchSmoke(), "fn search smoke");
static_assert(::fn::detail_smoke::AlgoPartitionHeapSmoke(),
              "fn partition/heap smoke");
