# API: `sdk/include/dota/sim_accuracy.hpp`

## `dota::sim::CompareUnit`

```cpp
inline AccuracySample CompareUnit(const Unit& predicted, const Unit& actual) noexcept {
```

- **What:** расхождение одной строки прогноза с реальностью.
- **Low-level:** арифметика + fn::Sqrt, вербов нет.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::CheckAccuracy`

```cpp
inline AccuracyReport CheckAccuracy(const World& predicted, const World& actual, AccuracyTolerance tol = kDefaultAccuracyTolerance) noexcept {
```

- **What:** сверяет прогноз модели с тем, что случилось (W-14): построчно hp, позиции, флаг смерти; время — разница горизонтов; unknown — счётчик модели, не отказ; разбивка по способностям строк (spec/ready_at/unknown и худшие ошибки строки). NaN в данных не теряется: ошибка остаётся NaN, попадает в over_tolerance и валит AccuracyPasses.
- **Low-level:** цикл по строкам + CompareUnit + скан слотов способностей.
- **Cost:** O(строк x слотов), без аллокаций и локов.
- **Thread:** owning thread (миры — свои копии вызывающего).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(строк x слотов), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::AccuracyPasses`

```cpp
inline bool AccuracyPasses(const AccuracyReport& r, AccuracyTolerance tol = kDefaultAccuracyTolerance) noexcept {
```

- **What:** проходит ли отчёт допуски: худшие hp/позиция/время в пределах, ноль промахов «убил или нет», размеры сошлись. unknown_marks не валит: неизвестное снижает уверенность (W-03), а не точность известного. NaN в ошибке даёт ложь (сравнение <= с NaN ложно).
- **Low-level:** сравнения полей, вербов нет.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::Predict`

```cpp
inline World Predict(const World& base, Fidelity fidelity, Duration horizon) noexcept {
```

- **What:** прогноз основы на заданной точности (W-04): форк, точность, горизонт. Вызывающий код до этого кладёт в основу те же ордеры, что на записи.
- **Low-level:** Fork/SetFidelity/Advance, вербов нет.
- **Cost:** копия мира (8 КиБ) + O(горизонт x (строки + strikes)), без аллокаций.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия мира (8 КиБ) + O(горизонт x (строки + strikes)), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::sim::CheckAllFidelities`

```cpp
inline FidelityReport CheckAllFidelities(const World& base, const World& actual, Duration horizon, AccuracyTolerance tol = kDefaultAccuracyTolerance) noexcept {
```

- **What:** прогоняет основу на всех точностях и сверяет каждую с реальностью (W-14): видно, где врёт Coarse и ловит ли Fine то, что роняет Normal.
- **Low-level:** три Predict + три CheckAccuracy, вербов нет.
- **Cost:** 3 копии мира + 3 прогона, без аллокаций и локов.
- **Thread:** owning thread (миры — свои копии вызывающего).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 3 копии мира + 3 прогона, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::AddCalibration`

```cpp
inline bool AddCalibration(CalibrationBatch& batch, float predicted_chance, bool actual_hit) noexcept {
```

- **What:** кладёт точку калибровки в пачку; ложь (без записи) — пачка полна.
- **Low-level:** копия точки в хвост, вербов нет.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** owning thread пачки.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::CalibrationError`

```cpp
inline ::fn::Option<float> CalibrationError(const CalibrationBatch& batch) noexcept {
```

- **What:** калибровочная ошибка уверенности ECE по пачке (W-14): по каждому из kCalibrationBins бинов |средний шанс − доля сбывшихся|, взвешенно по числу точек; 0 — идеальная калибровка («0.8 сбывается в 80%»), пустая пачка — None (калибровать нечего). Шанс клампится в [0, 1], NaN уходит в 0 и учитывается как ошибка, а не разносит отчёт в NaN.
- **Low-level:** два прохода по точкам (бины + сумма), вербов нет.
- **Cost:** O(точек + бинов), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(точек + бинов), без аллокаций и локов.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).