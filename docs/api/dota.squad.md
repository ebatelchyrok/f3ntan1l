# API: `sdk/include/dota/squad.hpp`

## `dota::squad::AssignTargets`

```cpp
template <size_t U, size_t T> Assignment AssignTargets(const Member (&units)[U], const Candidate (&)[T], const float (&score)[U][T]) noexcept {
```

- **What:** What: жадное назначение целей по приоритету M (I-24): юниты идут от What: большего priority к меньшему (ничья — меньший индекс раньше), каждый What: забирает свободную цель с максимальным score (ничья — меньший индекс What: цели); занятые цели пропускаются, лишним юнитам — kNoTarget.
- **Low-level:** Low-level: сортировка вставками + линейный проход по матрице, вербов нет.
- **Cost:** Cost: O(U^2 + U*T) времени, O(U) стека; без аллокаций.
- **Thread:** Thread: owning thread тика (обычно фаза решения). Thread level: Any Phase: owning thread тика (обычно фаза решения).
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика (обычно фаза решения).
- **Price:** O(U^2 + U*T) времени, O(U) стека; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Describe`

```cpp
inline const char *Describe(RunState s) noexcept {
```

- **What:** What: человекочитаемый текст состояния сценария (статическая строка).
- **Low-level:** Low-level: чистый switch, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Scenario::Start`

```cpp
bool Start(bool enter) noexcept {
```

- **What:** What: стартовать при выполненном условии входа (иначе — Idle, false). What: Пустой сценарий стартует и сразу Done (делать нечего).
- **Low-level:** Low-level: флаги, вербов нет.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Scenario::Tick`

```cpp
void Tick(bool step_done, bool abort) noexcept {
```

- **What:** What: тик выполнения: abort — сразу Aborted (важнее шага); step_done — What: следующий шаг (после последнего — Done). Вне Running — no-op.
- **Low-level:** Low-level: флаги, вербов нет.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Scenario::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: сбросить в Idle (шаги и имя сохраняются, курсор в ноль).
- **Low-level:** Low-level: флаги, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Scenario::State`

```cpp
RunState State() const noexcept { return state_; }
```

- **What:** What: текущее состояние сценария.
- **Low-level:** Low-level: чтение поля, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Scenario::At`

```cpp
size_t At() const noexcept { return at_; }
```

- **What:** What: индекс текущего шага (после Done — n_, после Aborted — шаг аборта).
- **Low-level:** Low-level: чтение поля, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Scenario::StepCount`

```cpp
size_t StepCount() const noexcept { return n_; }
```

- **What:** What: число шагов сценария.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Scenario::Step`

```cpp
Hash64 Step() const noexcept {
```

- **What:** What: id текущего шага (0 — шагов нет или сценарий завершён).
- **Low-level:** Low-level: индекс в массив, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Scenario::Name`

```cpp
Hash64 Name() const noexcept { return name_; }
```

- **What:** What: имя сценария (Hash64 из конструктора).
- **Low-level:** Low-level: чтение поля, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::Describe`

```cpp
inline const char *Describe(Replan p) noexcept {
```

- **What:** What: человекочитаемый текст политики перепланирования (статическая строка).
- **Low-level:** Low-level: чистый switch, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::Expect`

```cpp
void Expect(Handle target, uint32_t deadline_tick) noexcept {
```

- **What:** What: поставить ожидание: цель и дедлайн-тик (сторож взведён, Ok).
- **Low-level:** Low-level: поля, вербов нет.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::SetPolicy`

```cpp
void SetPolicy(Replan policy, uint32_t period_ticks = 0) noexcept {
```

- **What:** What: политика перепланирования (period — окно Repair и период Periodic, What: в тиках; для Never/OnDiverge игнорируется).
- **Low-level:** Low-level: поля, вербов нет.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: owning thread (до/между тиками). Thread level: Any Phase: owning thread (до/между тиками).
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread (до/между тиками).
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::Observe`

```cpp
WatchStatus Observe(uint32_t now_tick, bool target_ok) noexcept {
```

- **What:** What: сверить факт с ожиданием: цель потеряна (!target_ok) или дедлайн What: прошёл — переход Ok→Diverged. OnDiverge считает каждое расхождение, What: Repair чинит первое (re-arm на окно, +1), второе подряд ждёт What: ручного Replan; Periodic считает плановые срабатывания каждые What: period тиков поверх надзора. Возврат — статус после тика.
- **Low-level:** Low-level: сравнения + счётчики, вербов нет.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::ReplanNow`

```cpp
void ReplanNow(Handle target, uint32_t deadline_tick) noexcept {
```

- **What:** What: перепланирование выполнено вызывателем: новое ожидание, сторож What: снова Ok, починка Repair сброшена.
- **Low-level:** Low-level: поля, вербов нет.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::Disarm`

```cpp
void Disarm() noexcept { armed_ = false; }
```

- **What:** What: разоружение: Observe становится no-op до следующего Expect.
- **Low-level:** Low-level: флаг, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::Status`

```cpp
WatchStatus Status() const noexcept { return status_; }
```

- **What:** What: статус после последнего Observe (до первого — Ok невзведённого).
- **Low-level:** Low-level: чтение поля, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::Diverged`

```cpp
bool Diverged() const noexcept { return status_ == WatchStatus::Diverged; }
```

- **What:** What: расходится ли план с фактом прямо сейчас.
- **Low-level:** Low-level: чтение поля, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::Replans`

```cpp
uint32_t Replans() const noexcept { return replans_; }
```

- **What:** What: число насчитанных перепланирований (починки Repair включены).
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::squad::PlanWatch::Target`

```cpp
Handle Target() const noexcept { return target_; }
```

- **What:** What: ожидаемая цель (handle из Expect/ReplanNow).
- **Low-level:** Low-level: чтение поля, вербов нет.
- **Cost:** Cost: ноль.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).