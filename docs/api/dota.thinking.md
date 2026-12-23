# API: `sdk/include/dota/thinking.hpp`

## `dota::think::float`

```cpp
using EvalFn = float (*)(uint64_t action, float x, void *ctx) noexcept;
```

- **What:** What: подключаемая оценка кандидата автором (I-18): число, выше — лучше; What: x — входной признак (шум устойчивости применяется к нему).
- **Low-level:** Low-level: прямой вызов указателя, вербов нет.
- **Cost:** Cost: вызов, без аллокаций и локов.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** вызов, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Evaluator::Evaluate`

```cpp
float Evaluate(uint64_t action, float x) const noexcept {
```

- **What:** What: оценить кандидата (пустой — 0).
- **Low-level:** Low-level: прямой вызов fn, вербов нет.
- **Cost:** Cost: вызов, без аллокаций и локов.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** вызов, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Mix::Push`

```cpp
bool Push(EvalFn fn, void *ctx, float weight) noexcept {
```

- **What:** What: добавить слагаемое (false — смесь полна).
- **Low-level:** Low-level: запись в массив, вербов нет.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Mix::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** What: число слагаемых в смеси.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: любая. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Mix::Evaluate`

```cpp
float Evaluate(uint64_t action, float x) const noexcept {
```

- **What:** What: взвешенная сумма слагаемых (пустые fn пропущены при Push).
- **Low-level:** Low-level: цикл по слагаемым, вербов нет.
- **Cost:** Cost: O(слагаемых), без аллокаций и локов.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слагаемых), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Thinking::Push`

```cpp
bool Push(uint64_t action, float base) noexcept {
```

- **What:** What: добавить кандидата (false — таблица полна).
- **Low-level:** Low-level: запись в массив, вербов нет.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Thinking::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** What: число кандидатов в таблице.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: любая. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Thinking::Step`

```cpp
bool Step(Evaluator ev, uint32_t budget) noexcept {
```

- **What:** What: оценить до budget неоценённых кандидатов (I-19): каждый узел — What: один вызов оценщика; best/second обновляются строгим максимумом What: (равенство — первому), поэтому порядок и размер шагов на итог What: не влияют. Итог — true, если остался фронт работ.
- **Low-level:** Low-level: Evaluator::Evaluate + сравнения, вербов нет.
- **Cost:** Cost: O(budget) вызовов оценщика, без аллокаций и локов.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(budget) вызовов оценщика, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Thinking::Current`

```cpp
Best Current() const noexcept {
```

- **What:** What: лучший ответ прямо сейчас (I-19): валиден после первого узла, What: gap — отрыв от второго, confidence — относительный отрыв What: gap / (|best| + 1e-6) с зажимом в [0, 1].
- **Low-level:** Low-level: чтение полей + арифметика, вербов нет.
- **Cost:** Cost: копия Best (~24 Б), без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия Best (~24 Б), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Thinking::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: сбросить оценки, оставив кандидатов (новый тик — свежие базы What: поверх тех же Push; инкумбент прошлого тика вызыватель кладёт What: первым Push до Step).
- **Low-level:** Low-level: сброс счётчиков, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::think::Thinking::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: очистить таблицу кандидатов и оценки целиком.
- **Low-level:** Low-level: сброс счётчиков, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::think::CautiousScore`

```cpp
inline float CautiousScore(float mean, float worst, float lambda) noexcept {
```

- **What:** What: осторожная оценка варианта (I-09: MeanVariance с λ): среднее минус What: штраф за разброс (mean - worst); λ < 0 считается за 0.
- **Low-level:** Low-level: арифметика, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::ChooseCautious`

```cpp
inline RiskPick ChooseCautious(const RiskItem *first, const RiskItem *last, RiskCfg cfg) noexcept {
```

- **What:** What: выбор с учётом риска (I-09): отсев ниже min_mean/min_worst What: (Require — нарушитель не выбирается никогда), максимум осторожной What: оценки, равенство — первому; пусто — причина Empty/Blocked.
- **Low-level:** Low-level: два линейных прохода по массиву автора, вербов нет.
- **Cost:** Cost: O(N) без аллокаций и локов.
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(N) без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::think::CheckRobust`

```cpp
inline RobustReport CheckRobust(const Thinking &t, Evaluator ev, float eps, uint64_t seed, uint32_t probes) noexcept {
```

- **What:** What: проверка устойчивости решения к шуму входов (I-10): probes прогонов What: с равномерным шумом ±eps поверх base каждого кандидата (сид What: детерминирован: seed + номер пробы); stable — победитель без шума What: побеждает во всех пробах. Пустая задача — stable=false.
- **Low-level:** Low-level: fn::Rng + Evaluator::Evaluate, вербов нет.
- **Cost:** Cost: O(probes x кандидатов) вызовов оценщика, без аллокаций и локов.
- **Thread:** Thread: owning thread задачи. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(probes x кандидатов) вызовов оценщика, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).