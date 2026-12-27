# API: `sdk/include/dota/squad.hpp`

## `dota::squad::AssignTargets`

```cpp
template <size_t U, size_t T> Assignment AssignTargets(const Member (&units)[U], const Candidate (&)[T], const float (&score)[U][T]) noexcept {
```

- **What:** жадное назначение целей по приоритету M (I-24): юниты идут от
- **Low-level:** сортировка вставками + линейный проход по матрице, вербов нет.
- **Cost:** O(U^2 + U*T) времени, O(U) стека; без аллокаций.
- **Thread:** owning thread тика (обычно фаза решения).
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика (обычно фаза решения).
- **Price:** Cheap — O(U^2 + U*T) времени, O(U) стека; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::squad::Describe`

```cpp
inline const char *Describe(RunState s) noexcept {
```

- **What:** человекочитаемый текст состояния сценария (статическая строка).
- **Low-level:** чистый switch, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::squad::Scenario::Start`

```cpp
bool Start(bool enter) noexcept {
```

- **What:** стартовать при выполненном условии входа (иначе — Idle, false).
- **Low-level:** флаги, вербов нет.
- **Cost:** O(1); без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::squad::Scenario::Tick`

```cpp
void Tick(bool step_done, bool abort) noexcept {
```

- **What:** тик выполнения: abort — сразу Aborted (важнее шага); step_done —
- **Low-level:** флаги, вербов нет.
- **Cost:** O(1); без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::squad::Scenario::Reset`

```cpp
void Reset() noexcept {
```

- **What:** сбросить в Idle (шаги и имя сохраняются, курсор в ноль).
- **Low-level:** флаги, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::Scenario::State`

```cpp
RunState State() const noexcept { return state_; }
```

- **What:** текущее состояние сценария.
- **Low-level:** чтение поля, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::Scenario::At`

```cpp
size_t At() const noexcept { return at_; }
```

- **What:** индекс текущего шага (после Done — n_, после Aborted — шаг аборта).
- **Low-level:** чтение поля, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::Scenario::StepCount`

```cpp
size_t StepCount() const noexcept { return n_; }
```

- **What:** число шагов сценария.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::Scenario::Step`

```cpp
Hash64 Step() const noexcept {
```

- **What:** id текущего шага (0 — шагов нет или сценарий завершён).
- **Low-level:** индекс в массив, вербов нет.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::squad::Scenario::Name`

```cpp
Hash64 Name() const noexcept { return name_; }
```

- **What:** имя сценария (Hash64 из конструктора).
- **Low-level:** чтение поля, вербов нет.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::Describe`

```cpp
inline const char *Describe(Replan p) noexcept {
```

- **What:** человекочитаемый текст политики перепланирования (статическая строка).
- **Low-level:** чистый switch, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::Expect`

```cpp
void Expect(Handle target, uint32_t deadline_tick) noexcept {
```

- **What:** поставить ожидание: цель и дедлайн-тик (сторож взведён, Ok).
- **Low-level:** поля, вербов нет.
- **Cost:** O(1); без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::SetPolicy`

```cpp
void SetPolicy(Replan policy, uint32_t period_ticks = 0) noexcept {
```

- **What:** политика перепланирования (period — окно Repair и период Periodic,
- **Low-level:** поля, вербов нет.
- **Cost:** O(1); без аллокаций.
- **Thread:** owning thread (до/между тиками).
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread (до/между тиками).
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::Observe`

```cpp
WatchStatus Observe(uint32_t now_tick, bool target_ok) noexcept {
```

- **What:** сверить факт с ожиданием: цель потеряна (!target_ok) или дедлайн
- **Low-level:** сравнения + счётчики, вербов нет.
- **Cost:** O(1); без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::ReplanNow`

```cpp
void ReplanNow(Handle target, uint32_t deadline_tick) noexcept {
```

- **What:** перепланирование выполнено вызывателем: новое ожидание, сторож
- **Low-level:** поля, вербов нет.
- **Cost:** O(1); без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::Disarm`

```cpp
void Disarm() noexcept { armed_ = false; }
```

- **What:** разоружение: Observe становится no-op до следующего Expect.
- **Low-level:** флаг, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::Status`

```cpp
WatchStatus Status() const noexcept { return status_; }
```

- **What:** статус после последнего Observe (до первого — Ok невзведённого).
- **Low-level:** чтение поля, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::Diverged`

```cpp
bool Diverged() const noexcept { return status_ == WatchStatus::Diverged; }
```

- **What:** расходится ли план с фактом прямо сейчас.
- **Low-level:** чтение поля, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::Replans`

```cpp
uint32_t Replans() const noexcept { return replans_; }
```

- **What:** число насчитанных перепланирований (починки Repair включены).
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::squad::PlanWatch::Target`

```cpp
Handle Target() const noexcept { return target_; }
```

- **What:** ожидаемая цель (handle из Expect/ReplanNow).
- **Low-level:** чтение поля, вербов нет.
- **Cost:** ноль.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).