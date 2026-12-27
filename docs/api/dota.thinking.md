# API: `sdk/include/dota/thinking.hpp`

## `dota::think::float`

```cpp
using EvalFn = float (*)(uint64_t action, float x, void *ctx) noexcept;
```

- **What:** подключаемая оценка кандидата автором (I-18): число, выше — лучше;
- **Low-level:** прямой вызов указателя, вербов нет.
- **Cost:** вызов, без аллокаций и локов.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — вызов, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::Evaluator::Evaluate`

```cpp
float Evaluate(uint64_t action, float x) const noexcept {
```

- **What:** оценить кандидата (пустой — 0).
- **Low-level:** прямой вызов fn, вербов нет.
- **Cost:** вызов, без аллокаций и локов.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — вызов, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::Mix::Push`

```cpp
bool Push(EvalFn fn, void *ctx, float weight) noexcept {
```

- **What:** добавить слагаемое (false — смесь полна).
- **Low-level:** запись в массив, вербов нет.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::Mix::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** число слагаемых в смеси.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** любая.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::think::Mix::Evaluate`

```cpp
float Evaluate(uint64_t action, float x) const noexcept {
```

- **What:** взвешенная сумма слагаемых (пустые fn пропущены при Push).
- **Low-level:** цикл по слагаемым, вербов нет.
- **Cost:** O(слагаемых), без аллокаций и локов.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(слагаемых), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::Thinking::Push`

```cpp
bool Push(uint64_t action, float base) noexcept {
```

- **What:** добавить кандидата (false — таблица полна).
- **Low-level:** запись в массив, вербов нет.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::Thinking::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** число кандидатов в таблице.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** любая.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::think::Thinking::Step`

```cpp
bool Step(Evaluator ev, uint32_t budget) noexcept {
```

- **What:** оценить до budget неоценённых кандидатов (I-19): каждый узел —
- **Low-level:** Evaluator::Evaluate + сравнения, вербов нет.
- **Cost:** O(budget) вызовов оценщика, без аллокаций и локов.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(budget) вызовов оценщика, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::Thinking::Current`

```cpp
Best Current() const noexcept {
```

- **What:** лучший ответ прямо сейчас (I-19): валиден после первого узла,
- **Low-level:** чтение полей + арифметика, вербов нет.
- **Cost:** копия Best (~24 Б), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия Best (~24 Б), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::Thinking::Reset`

```cpp
void Reset() noexcept {
```

- **What:** сбросить оценки, оставив кандидатов (новый тик — свежие базы
- **Low-level:** сброс счётчиков, вербов нет.
- **Cost:** нет.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::think::Thinking::Clear`

```cpp
void Clear() noexcept {
```

- **What:** очистить таблицу кандидатов и оценки целиком.
- **Low-level:** сброс счётчиков, вербов нет.
- **Cost:** нет.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::think::CautiousScore`

```cpp
inline float CautiousScore(float mean, float worst, float lambda) noexcept {
```

- **What:** осторожная оценка варианта (I-09: MeanVariance с λ): среднее минус
- **Low-level:** арифметика, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::ChooseCautious`

```cpp
inline RiskPick ChooseCautious(const RiskItem *first, const RiskItem *last, RiskCfg cfg) noexcept {
```

- **What:** выбор с учётом риска (I-09): отсев ниже min_mean/min_worst
- **Low-level:** два линейных прохода по массиву автора, вербов нет.
- **Cost:** O(N) без аллокаций и локов.
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** Cheap — O(N) без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::think::CheckRobust`

```cpp
inline RobustReport CheckRobust(const Thinking &t, Evaluator ev, float eps, uint64_t seed, uint32_t probes) noexcept {
```

- **What:** проверка устойчивости решения к шуму входов (I-10): probes прогонов
- **Low-level:** fn::Rng + Evaluator::Evaluate, вербов нет.
- **Cost:** O(probes x кандидатов) вызовов оценщика, без аллокаций и локов.
- **Thread:** owning thread задачи.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(probes x кандидатов) вызовов оценщика, без аллокаций и локов.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).