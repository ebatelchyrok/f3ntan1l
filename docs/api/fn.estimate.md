# API: `sdk/include/fn/estimate.hpp`

## `fn::Estimate::Confidence`

```cpp
constexpr float Confidence() const noexcept { return confidence_; }
```

- **What:** доверие оценки в [0, 1] (NaN на входе хранится как 0).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::Estimate::Model`

```cpp
constexpr uint32_t Model() const noexcept { return model_; }
```

- **What:** источник модели (0 = неизвестен/смешанный).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::Estimate::Value`

```cpp
constexpr Option<T> Value(float min_confidence) const noexcept(std::is_nothrow_copy_constructible_v<T>) {
```

- **What:** значение, только если доверия хватает (иначе None).
- **Low-level:** сравнение float + копия T, ни во что не lowers.
- **Cost:** одна копия T при Some; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — одна копия T при Some; без аллокаций.
- **Source:** —
- **Since:** —

## `fn::Estimate::Combine`

```cpp
static constexpr Estimate Combine(const Estimate& a, const Estimate& b) noexcept {
```

- **What:** слияние двух независимых оценок: среднее взвешенное по доверию, доверие 1-(1-a)(1-b), модель общая или 0 при разных источниках.
- **Low-level:** константное число операций над T, ни во что не lowers.
- **Cost:** 0 байт в .obj; несколько регистров.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; несколько регистров.
- **Source:** —
- **Since:** —

## `fn::Estimate::WriteJson`

```cpp
template <typename Buf> void WriteJson(JsonWriter<Buf>& w) const {
```

- **What:** запись {"v":..,"c":..,"m":..} в JSON-строитель (вид, совместимый
- **Low-level:** только Append-вызовы JsonWriter, без аллокаций и файлов.
- **Cost:** O(1) добавлений; точность вещественных — 3 знака.
- **Thread:** any (строитель принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) добавлений; точность вещественных — 3 знака.
- **Source:** —
- **Since:** —

## `fn::Distribution::Push`

```cpp
constexpr void Push(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** положить выборку (переполнение затирает самую старую).
- **Low-level:** одна копия T в кольцевой слот, ни во что не lowers.
- **Cost:** O(1); без аллокаций.
- **Thread:** any (владелец синхронизирует сам).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `fn::Distribution::Size`

```cpp
constexpr uint32_t Size() const noexcept { return count_; }
```

- **What:** число хранимых выборок (0..Cap).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::Distribution::Mean`

```cpp
constexpr Option<T> Mean() const noexcept {
```

- **What:** среднее всех хранимых выборок (пусто -> None).
- **Low-level:** один проход сложением + деление, ни во что не lowers.
- **Cost:** O(n) операций над T; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n) операций над T; без аллокаций.
- **Source:** —
- **Since:** —

## `fn::Distribution::Quantile`

```cpp
constexpr Option<T> Quantile(float q) const noexcept {
```

- **What:** квантиль q в [0, 1] (0 = минимум, 1 = максимум; пусто -> None).
- **Low-level:** копия в локальный массив + сортировка вставками, ни во что не lowers (Cap малое, аллокаций нет).
- **Cost:** O(n^2) сравнений T; стек O(Cap).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n^2) сравнений T; стек O(Cap).
- **Source:** —
- **Since:** —

## `fn::Distribution::Sample`

```cpp
Option<T> Sample(Pcg32& rng) const noexcept {
```

- **What:** случайная хранимая выборка (пусто -> None).
- **Low-level:** одно число fn::Pcg32 + чтение слота, ни во что не lowers.
- **Cost:** O(1); без аллокаций.
- **Thread:** any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `fn::Distribution::At`

```cpp
constexpr const T& At(uint32_t i) const noexcept {
```

- **What:** i-я по порядку вставки выборка (0 = самая старая).
- **Low-level:** чтение кольцевого слота, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).