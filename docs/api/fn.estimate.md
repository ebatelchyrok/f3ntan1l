# API: `sdk/include/fn/estimate.hpp`

## `fn::Distribution::Push`

```cpp
constexpr void Push(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** What: положить выборку (переполнение затирает самую старую).
- **Low-level:** Low-level: одна копия T в кольцевой слот, ни во что не lowers.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: any (владелец синхронизирует сам). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::Distribution::Size`

```cpp
constexpr uint32_t Size() const noexcept { return count_; }
```

- **What:** What: число хранимых выборок (0..Cap).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** build 11300839

## `fn::Distribution::Mean`

```cpp
constexpr Option<T> Mean() const noexcept {
```

- **What:** What: среднее всех хранимых выборок (пусто -> None).
- **Low-level:** Low-level: один проход сложением + деление, ни во что не lowers.
- **Cost:** Cost: O(n) операций над T; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n) операций над T; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::Distribution::Quantile`

```cpp
constexpr Option<T> Quantile(float q) const noexcept {
```

- **What:** What: квантиль q в [0, 1] (0 = минимум, 1 = максимум; пусто -> None).
- **Low-level:** Low-level: копия в локальный массив + сортировка вставками, ни во что не lowers (Cap малое, аллокаций нет).
- **Cost:** Cost: O(n^2) сравнений T; стек O(Cap).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n^2) сравнений T; стек O(Cap).
- **Source:** —
- **Since:** build 11300839

## `fn::Distribution::Sample`

```cpp
Option<T> Sample(Pcg32& rng) const noexcept {
```

- **What:** What: случайная хранимая выборка (пусто -> None).
- **Low-level:** Low-level: одно число fn::Pcg32 + чтение слота, ни во что не lowers.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: any (генератор принадлежит вызывающему). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::Distribution::At`

```cpp
constexpr const T& At(uint32_t i) const noexcept {
```

- **What:** What: i-я по порядку вставки выборка (0 = самая старая).
- **Low-level:** Low-level: чтение кольцевого слота, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).