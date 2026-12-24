# API: `sdk/include/fn/algo.hpp`

## `fn::Min`

```cpp
template <typename T> constexpr const T &Min(const T &a, const T &b) noexcept(noexcept(b < a)) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Min`

```cpp
template <typename T, typename Cmp> constexpr const T &Min(const T &a, const T &b, Cmp &&cmp) noexcept( std::is_nothrow_invocable_v<Cmp, const T &, const T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Max`

```cpp
template <typename T> constexpr const T &Max(const T &a, const T &b) noexcept(noexcept(a < b)) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Max`

```cpp
template <typename T, typename Cmp> constexpr const T &Max(const T &a, const T &b, Cmp &&cmp) noexcept( std::is_nothrow_invocable_v<Cmp, const T &, const T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Clamp`

```cpp
template <typename T> constexpr const T &Clamp(const T &v, const T &lo, const T &hi) noexcept(noexcept(hi < v) && noexcept(v < lo)) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Clamp`

```cpp
template <typename T, typename Cmp> constexpr const T & Clamp(const T &v, const T &lo, const T &hi, Cmp &&cmp) noexcept( std::is_nothrow_invocable_v<Cmp, const T &, const T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::ClampTo`

```cpp
template <typename Dst, typename T> constexpr Dst ClampTo(T v, T lo, T hi) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Lerp`

```cpp
template <typename T, typename U> constexpr auto Lerp(const T &a, const T &b, U t) noexcept(noexcept(a + (b - a) * t)) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::InvLerp`

```cpp
template <typename T> constexpr T InvLerp(T a, T b, T v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Remap`

```cpp
template <typename T> constexpr T Remap(T v, T in_a, T in_b, T out_a, T out_b) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Abs`

```cpp
template <typename T> constexpr T Abs(T v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Swap`

```cpp
template <typename T> constexpr void Swap(T &a, T &b) noexcept(std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_assignable_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Reverse`

```cpp
template <typename T> constexpr void Reverse(std::span<T> s) noexcept(std::is_nothrow_move_assignable_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Find`

```cpp
template <typename T> constexpr T *Find(std::span<T> s, const T &value) noexcept(noexcept(s[0] == value)) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::FindIf`

```cpp
template <typename T, typename Pred> constexpr T * FindIf(std::span<T> s, Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::FindIndexIf`

```cpp
template <typename T, typename Pred> constexpr Option<size_t> FindIndexIf(std::span<T> s, Pred &&pred) noexcept( std::is_nothrow_invocable_v<Pred, T &> && std::is_nothrow_copy_constructible_v<size_t>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::CountIf`

```cpp
template <typename T, typename Pred> constexpr size_t CountIf(std::span<T> s, Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Accumulate`

```cpp
template <typename T, typename U, typename Op> constexpr U Accumulate(std::span<const T> s, U init, Op &&op) noexcept(std::is_nothrow_invocable_v<Op, U, const T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Fold`

```cpp
template <typename T, typename U, typename Op> constexpr U Fold(std::span<const T> s, U init, Op &&op) noexcept(std::is_nothrow_invocable_v<Op, U, const T &>) {
```

- **What:** What: fold left with op, same engine as Accumulate (F-08 name).
- **Low-level:** Low-level: none (plain loop).
- **Cost:** one op call per element.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one op call per element.
- **Source:** —
- **Since:** —

## `fn::Filter`

```cpp
template <typename T, typename Pred> constexpr size_t Filter(std::span<const T> in, std::span<T> out, Pred &&pred) noexcept( std::is_nothrow_invocable_v<Pred, const T &> && std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: copy matching elements into out; safe in place (SAM-184).
- **Low-level:** Low-level: none (plain loop).
- **Cost:** one predicate call per readable element.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one predicate call per readable element.
- **Source:** —
- **Since:** —

## `fn::Take`

```cpp
template <typename T> constexpr std::span<T> Take(std::span<T> s, size_t n) noexcept {
```

- **What:** What: first n elements as a span (eager O(1) slice, no allocation).
- **Low-level:** Low-level: none (pointer arithmetic).
- **Cost:** zero.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — zero.
- **Source:** —
- **Since:** —

## `fn::Skip`

```cpp
template <typename T> constexpr std::span<T> Skip(std::span<T> s, size_t n) noexcept {
```

- **What:** What: drop the first n elements, rest as a span (eager O(1) slice).
- **Low-level:** Low-level: none (pointer arithmetic).
- **Cost:** zero.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — zero.
- **Source:** —
- **Since:** —

## `fn::Transform`

```cpp
template <typename T, typename U, typename F> constexpr size_t Transform(std::span<const T> src, std::span<U> dst, F &&f) noexcept(std::is_nothrow_invocable_v<F, const T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Transform`

```cpp
template <typename T, typename F> constexpr void Transform(std::span<T> s, F &&f) noexcept(std::is_nothrow_invocable_v<F, T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Map`

```cpp
template <typename T, typename U, typename F> constexpr size_t Map(std::span<const T> src, std::span<U> dst, F &&f) noexcept(std::is_nothrow_invocable_v<F, const T &>) {
```

- **What:** What: eager transform into out (F-08 Map over spans, no lazy views).
- **Low-level:** Low-level: none (plain loop, same engine as Transform).
- **Cost:** one fn call per written element.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one fn call per written element.
- **Source:** —
- **Since:** —

## `fn::All`

```cpp
template <typename T, typename Pred> constexpr bool All(std::span<T> s, Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Any`

```cpp
template <typename T, typename Pred> constexpr bool Any(std::span<T> s, Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::None`

```cpp
template <typename T, typename Pred> constexpr bool None(std::span<T> s, Pred &&pred) noexcept(std::is_nothrow_invocable_v<Pred, T &>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::MinElement`

```cpp
template <typename T> constexpr T *MinElement(std::span<T> s) noexcept(noexcept(s[0] < s[1])) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::MaxElement`

```cpp
template <typename T> constexpr T *MaxElement(std::span<T> s) noexcept(noexcept(s[0] < s[1])) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Rotate`

```cpp
template <typename T> constexpr void Rotate(std::span<T> s, size_t mid) noexcept(std::is_nothrow_move_assignable_v<T>) {
```

- **What:** What: rotate left by mid ([0,mid) moves to the end, in place).
- **Low-level:** Low-level: none (three Reverse passes).
- **Cost:** one move per element.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one move per element.
- **Source:** —
- **Since:** —

## `fn::GroupBy`

```cpp
template <typename T, typename Eq> constexpr size_t GroupBy(std::span<const T> s, std::span<size_t> bounds, Eq &&eq) noexcept( std::is_nothrow_invocable_v<Eq, const T &, const T &>) {
```

- **What:** What: start offsets of consecutive-equal runs; returns the group count.
- **Low-level:** Low-level: none (plain loop).
- **Cost:** one eq call per adjacent pair.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one eq call per adjacent pair.
- **Source:** —
- **Since:** —

## `fn::Unique`

```cpp
template <typename T, typename Eq> constexpr size_t Unique(std::span<T> s, Eq &&eq) noexcept( std::is_nothrow_invocable_v<Eq, const T &, const T &> && std::is_nothrow_move_assignable_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Unique`

```cpp
template <typename T> constexpr size_t Unique(std::span<T> s) noexcept(noexcept(s[0] == s[1]) && std::is_nothrow_move_assignable_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Partition`

```cpp
template <typename T, typename Pred> constexpr size_t Partition(std::span<T> s, Pred &&pred) noexcept( std::is_nothrow_invocable_v<Pred, const T &> && noexcept(detail_algo::ShiftMove(s[0], s[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::MaxOf`

```cpp
template <typename T, typename ScoreFn> constexpr const T *MaxOf(std::span<const T> s, ScoreFn &&score) noexcept( noexcept(score(s[0])) && noexcept(score(s[0]) < score(s[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::MinOf`

```cpp
template <typename T, typename ScoreFn> constexpr const T *MinOf(std::span<const T> s, ScoreFn &&score) noexcept( noexcept(score(s[0])) && noexcept(score(s[0]) < score(s[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::MinBy`

```cpp
template <typename T, typename Proj> constexpr const T *MinBy(std::span<const T> s, Proj &&proj) noexcept( std::is_nothrow_invocable_v<Proj, const T &>) {
```

- **What:** What: element with the smallest projection (member pointer or scorer).
- **Low-level:** Low-level: none (plain loop; NaN scores never win, like MinOf).
- **Cost:** one projection call per element.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one projection call per element.
- **Source:** —
- **Since:** —

## `fn::MaxBy`

```cpp
template <typename T, typename Proj> constexpr const T *MaxBy(std::span<const T> s, Proj &&proj) noexcept( std::is_nothrow_invocable_v<Proj, const T &>) {
```

- **What:** What: element with the largest projection (member pointer or scorer).
- **Low-level:** Low-level: none (plain loop; NaN scores never win, like MaxOf).
- **Cost:** one projection call per element.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one projection call per element.
- **Source:** —
- **Since:** —

## `fn::SumBy`

```cpp
template <typename T, typename Proj> constexpr auto SumBy(std::span<const T> s, Proj &&proj) noexcept( std::is_nothrow_invocable_v<Proj, const T &>) {
```

- **What:** What: sum of projections (member pointer or scorer); S{} when empty.
- **Low-level:** Low-level: none (plain loop).
- **Cost:** one projection call per element.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one projection call per element.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).