# API: `sdk/include/dota/combo.hpp`

## `dota::combo::PlanCombo`

```cpp
inline fn::Option<ComboPlan> PlanCombo(CHero me, CNPC target, std::span<const CAbility> pool) noexcept {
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

## `dota::combo::ReadyCount`

```cpp
inline size_t ReadyCount(CHero me, std::span<const CAbility> pool) noexcept {
```

- **What:** сколько заклинаний пула готово без учёта цели (§24.12).
- **Low-level:** CAbility::Ready (State() уже включает проверку маны), без новых вербов. Цель, дистанцию и суммарную ману пула считает PlanCombo через JudgeOn — ReadyCount лишь быстрая оценка.
- **Cost:** чтения состояния; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — чтения состояния; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::combo::CommitCombo`

```cpp
inline bool CommitCombo(CHero me, const ComboPlan &plan) noexcept {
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

## `dota::combo::Sequencer::Now`

```cpp
static float Now() noexcept {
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

## `dota::combo::Sequencer::Start`

```cpp
void Start(CHero me, CNPC target, std::span<const CAbility> pool) noexcept {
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

## `dota::combo::Sequencer::Tick`

```cpp
SeqState Tick(CHero me) noexcept {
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

## `dota::combo::Sequencer::Cancel`

```cpp
void Cancel() noexcept { armed = false; plan = ComboPlan{}; next = 0; ready_at = 0.0f; }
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

## `dota::combo::Sequencer::Active`

```cpp
bool Active() const noexcept { return armed; }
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