# API: `sdk/include/fn/rand.hpp`

## `fn::Pcg32::Seed`

```cpp
constexpr void Seed(uint64_t seed, uint64_t seq = 1ULL) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Pcg32::NextU32`

```cpp
constexpr uint32_t NextU32() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Pcg32::NextU64`

```cpp
constexpr uint64_t NextU64() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Pcg32::NextFloat01`

```cpp
constexpr float NextFloat01() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** float (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Pcg32::NextFloat`

```cpp
constexpr float NextFloat(float lo, float hi) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** float (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Pcg32::Range`

```cpp
constexpr uint32_t Range(uint32_t lo, uint32_t hi) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Pcg32::RangeN`

```cpp
constexpr size_t RangeN(size_t n) noexcept {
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
- **Since:** build 11300839

## `fn::Pcg32::Shuffle`

```cpp
template <typename T> constexpr void Shuffle(std::span<T> s) noexcept(std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_assignable_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Pcg32::Stream`

```cpp
constexpr uint64_t Stream() const noexcept { return inc_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Pcg32::State`

```cpp
constexpr uint64_t State() const noexcept { return state_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::RotL`

```cpp
static constexpr uint64_t RotL(uint64_t x, int k) noexcept {
```

- **What:** What: циклический сдвиг влево (ядро xoshiro).
- **Low-level:** Low-level: два сдвига и or, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::SplitMix64`

```cpp
static constexpr uint64_t SplitMix64(uint64_t z) noexcept {
```

- **What:** What: один шаг splitmix64 (наполнение состояния из сида).
- **Low-level:** Low-level: xor-mul-xor над копией счётчика, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::Fill`

```cpp
constexpr void Fill(uint64_t z) noexcept {
```

- **What:** What: наполнение 4 слов состояния из сида (защита от нуля внутри).
- **Low-level:** Low-level: 4 x SplitMix64 + проверка всех-нулей, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::Seed`

```cpp
constexpr void Seed(uint64_t seed) noexcept { Fill(seed); }
```

- **What:** What: перезапуск потока с явным сидом.
- **Low-level:** Low-level: 4 x splitmix64 + защита от нулевого состояния.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::NextU64`

```cpp
constexpr uint64_t NextU64() noexcept {
```

- **What:** What: следующее случайное uint64 (ядро xoshiro256++).
- **Low-level:** Low-level: ротации/xor над 4 словами состояния, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::NextU32`

```cpp
constexpr uint32_t NextU32() noexcept {
```

- **What:** What: следующее случайное uint32 (старшие биты NextU64).
- **Low-level:** Low-level: один NextU64 + сдвиг, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::NextFloat01`

```cpp
constexpr float NextFloat01() noexcept {
```

- **What:** What: равномерное [0, 1) с 24 битами точности.
- **Low-level:** Low-level: старшие 24 бита NextU64, умноженные на 2^-24 в float32:
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::NextFloat`

```cpp
constexpr float NextFloat(float lo, float hi) noexcept {
```

- **What:** What: равномерное [lo, hi).
- **Low-level:** Low-level: NextFloat01, масштабированный на интервал.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::Range`

```cpp
constexpr uint32_t Range(uint32_t lo, uint32_t hi) noexcept {
```

- **What:** What: равномерное целое [lo, hi) без modulo-смещения.
- **Low-level:** Low-level: старший-битный multiply-high от NextU32 (как у Pcg32::Range).
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::RangeN`

```cpp
constexpr size_t RangeN(size_t n) noexcept {
```

- **What:** What: равномерное целое [0, n) (n == 0 даёт 0; без modulo-смещения
- **Low-level:** Low-level: multiply-high для n <= 2^32, иначе остаток от NextU64.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::Fork`

```cpp
constexpr Rng Fork(std::string_view branch) const noexcept {
```

- **What:** What: независимый поток ветки: тот же branch даёт тот же поток.
- **Low-level:** Low-level: FNV-1a(branch) мешает состояние через splitmix64-наполнение.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (родитель и ветка принадлежат вызывающему);
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::Save`

```cpp
constexpr RngState Save() const noexcept {
```

- **What:** What: снимок состояния для replay.
- **Low-level:** Low-level: копия 4 слов, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Rng::Load`

```cpp
constexpr void Load(RngState st) noexcept {
```

- **What:** What: восстановление состояния из снимка.
- **Low-level:** Low-level: копия 4 слов + та же защита от нуля, что в Seed.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::PcgDeterminismSmoke`

```cpp
} namespace fn::detail_smoke { constexpr bool PcgDeterminismSmoke() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::PcgRangeSmoke`

```cpp
constexpr bool PcgRangeSmoke() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*