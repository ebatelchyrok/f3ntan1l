# API: `sdk/include/dota/pred.hpp`

## `dota::pred::IsOrderedKind`

```cpp
constexpr bool IsOrderedKind(Kind k) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::ScoreOf`

```cpp
constexpr float ScoreOf(float v) noexcept { return v; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::ScoreOf`

```cpp
constexpr float ScoreOf(Percent v) noexcept { return v.value; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::ScoreOf`

```cpp
constexpr float ScoreOf(Distance v) noexcept { return v.units; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::ScoreOf`

```cpp
constexpr float ScoreOf(Health v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::ScoreOf`

```cpp
constexpr float ScoreOf(Mana v) noexcept { return v.value; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::dist`

```cpp
inline Expr<Kind::Dist, DistToUnit> dist(CEntity anchor) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::dist`

```cpp
inline Expr<Kind::Dist, DistToPos> dist(WorldPos anchor) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::Enemies`

```cpp
inline UnitStream<CHero, 32> Enemies(CEntity me, Distance radius) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::EvalSide`

```cpp
template <typename X, typename U> constexpr auto EvalSide(const X &x, const U &u) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::IsOrderedKind`

```cpp
template <typename L, typename R> concept CmpPair = (AnyExpr<L> && AnyExpr<R> && L::kKind == R::kKind && IsOrderedKind(L::kKind)) || (AnyExpr<L> && StrongValue<R> && ValueKindOf<R>::k == L::kKind && IsOrderedKind(L::kKind)) || (AnyExpr<R> &
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::IsOrderedKind`

```cpp
template <typename L, typename R> concept DivPair = (AnyExpr<L> && AnyExpr<R> && L::kKind == R::kKind && IsOrderedKind(L::kKind)) || (AnyExpr<L> && StrongValue<R> && ValueKindOf<R>::k == L::kKind && IsOrderedKind(L::kKind));
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::pred::NumSide`

```cpp
template <typename X, typename U> constexpr float NumSide(const X &x, const U &u) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
