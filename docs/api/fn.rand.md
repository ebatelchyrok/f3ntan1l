# API: `sdk/include/fn/rand.hpp`

## `fn::Pcg32::Seed`

```cpp
constexpr void Seed(uint64_t seed, uint64_t seq = 1ULL) noexcept {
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

## `fn::Pcg32::NextU32`

```cpp
constexpr uint32_t NextU32() noexcept {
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

## `fn::Pcg32::NextU64`

```cpp
constexpr uint64_t NextU64() noexcept {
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

## `fn::Pcg32::NextFloat01`

```cpp
constexpr float NextFloat01() noexcept {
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

## `fn::Pcg32::NextFloat`

```cpp
constexpr float NextFloat(float lo, float hi) noexcept {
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

## `fn::Pcg32::Range`

```cpp
constexpr uint32_t Range(uint32_t lo, uint32_t hi) noexcept {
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
- **Since:** —

## `fn::Pcg32::Shuffle`

```cpp
template <typename T> constexpr void Shuffle(std::span<T> s) noexcept(std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_assignable_v<T>) {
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

## `fn::Pcg32::Stream`

```cpp
constexpr uint64_t Stream() const noexcept { return inc_; }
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

## `fn::Pcg32::State`

```cpp
constexpr uint64_t State() const noexcept { return state_; }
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

## `fn::Rng::RotL`

```cpp
static constexpr uint64_t RotL(uint64_t x, int k) noexcept {
```

- **What:** циклический сдвиг влево (ядро xoshiro).
- **Low-level:** два сдвига и or, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::SplitMix64`

```cpp
static constexpr uint64_t SplitMix64(uint64_t z) noexcept {
```

- **What:** один шаг splitmix64 (наполнение состояния из сида).
- **Low-level:** xor-mul-xor над копией счётчика, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::Fill`

```cpp
constexpr void Fill(uint64_t z) noexcept {
```

- **What:** наполнение 4 слов состояния из сида (защита от нуля внутри).
- **Low-level:** 4 x SplitMix64 + проверка всех-нулей, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::Seed`

```cpp
constexpr void Seed(uint64_t seed) noexcept { Fill(seed); }
```

- **What:** перезапуск потока с явным сидом.
- **Low-level:** 4 x splitmix64 + защита от нулевого состояния.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::NextU64`

```cpp
constexpr uint64_t NextU64() noexcept {
```

- **What:** следующее случайное uint64 (ядро xoshiro256++).
- **Low-level:** ротации/xor над 4 словами состояния, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::NextU32`

```cpp
constexpr uint32_t NextU32() noexcept {
```

- **What:** следующее случайное uint32 (старшие биты NextU64).
- **Low-level:** один NextU64 + сдвиг, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::NextFloat01`

```cpp
constexpr float NextFloat01() noexcept {
```

- **What:** равномерное [0, 1) с 24 битами точности.
- **Low-level:** старшие 24 бита NextU64, умноженные на 2^-24 в float32: степень двойки точна, максимум (2^24-1)/2^24 < 1 строго.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::NextFloat`

```cpp
constexpr float NextFloat(float lo, float hi) noexcept {
```

- **What:** равномерное [lo, hi).
- **Low-level:** NextFloat01, масштабированный на интервал.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::Range`

```cpp
constexpr uint32_t Range(uint32_t lo, uint32_t hi) noexcept {
```

- **What:** равномерное целое [lo, hi) без modulo-смещения.
- **Low-level:** старший-битный multiply-high от NextU32 (как у Pcg32::Range).
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::RangeN`

```cpp
constexpr size_t RangeN(size_t n) noexcept {
```

- **What:** равномерное целое [0, n) (n == 0 даёт 0; без modulo-смещения при n <= 2^32, при большем n — остаток от NextU64 со смещением).
- **Low-level:** multiply-high для n <= 2^32, иначе остаток от NextU64.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::Fork`

```cpp
constexpr Rng Fork(std::string_view branch) const noexcept {
```

- **What:** независимый поток ветки: тот же branch даёт тот же поток.
- **Low-level:** FNV-1a(branch) мешает состояние через splitmix64-наполнение.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (родитель и ветка принадлежат вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::Save`

```cpp
constexpr RngState Save() const noexcept {
```

- **What:** снимок состояния для replay.
- **Low-level:** копия 4 слов, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::Rng::Load`

```cpp
constexpr void Load(RngState st) noexcept {
```

- **What:** восстановление состояния из снимка.
- **Low-level:** копия 4 слов + та же защита от нуля, что в Seed.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).