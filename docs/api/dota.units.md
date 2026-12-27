# API: `sdk/include/dota/units.hpp`

## `dota::Distance::Sqr`

```cpp
constexpr float Sqr() const noexcept { return units * units; }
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

## `dota::Distance::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return units > 0.0f; }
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

## `dota::Distance::Clamp`

```cpp
constexpr Distance Clamp(Distance lo, Distance hi) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Duration::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return seconds > 0.0f; }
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

## `dota::Duration::ToTicks`

```cpp
constexpr int32_t ToTicks(float tick_dt = 1.0f / 30.0f) const noexcept {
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

## `dota::Speed::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return ups > 0.0f; }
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

## `dota::AngleDeg::Normalized`

```cpp
constexpr AngleDeg Normalized() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** AngleDeg (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::AngleDeg::DeltaTo`

```cpp
constexpr AngleDeg DeltaTo(AngleDeg target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** AngleDeg (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Mana::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return value > 0.0f; }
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

## `dota::Mana::RatioTo`

```cpp
constexpr float RatioTo(Mana max_val) const noexcept { return max_val.value > 0.0f ? (value / max_val.value) : 0.0f; }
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

## `dota::Mana::PctOf`

```cpp
constexpr float PctOf(Mana max_val) const noexcept { return RatioTo(max_val) * 100.0f; }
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

## `dota::Health::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return value > 0; }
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

## `dota::Health::RatioTo`

```cpp
constexpr float RatioTo(Health max_val) const noexcept {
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

## `dota::Health::PctOf`

```cpp
constexpr float PctOf(Health max_val) const noexcept { return RatioTo(max_val) * 100.0f; }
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

## `dota::Damage::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return value > 0.0f; }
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

## `dota::Damage::RatioTo`

```cpp
constexpr float RatioTo(Damage max_val) const noexcept { return max_val.value > 0.0f ? (value / max_val.value) : 0.0f; }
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

## `dota::Damage::PctOf`

```cpp
constexpr float PctOf(Damage max_val) const noexcept { return RatioTo(max_val) * 100.0f; }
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

## `dota::Percent::FromRatio`

```cpp
static constexpr Percent FromRatio(float r) noexcept { return Percent{r * 100.0f}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Percent (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::Percent::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return value > 0.0f; }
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

## `dota::Gold::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return amount > 0; }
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

## `dota::Stacks::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return count > 0; }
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int prec, const Distance &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int prec, const Duration &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int prec, const Speed &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int prec, const AngleDeg &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int prec, const Mana &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int, const Health &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int prec, const Damage &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int prec, const Percent &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int, const Gold &d) {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int, const Stacks &d) {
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

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).