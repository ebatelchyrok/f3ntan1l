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
- **Since:** build 11300839

## `dota::combo::ReadyCount`

```cpp
inline size_t ReadyCount(CHero me, std::span<const CAbility> pool) noexcept {
```

- **What:** What: сколько заклинаний пула готово без учёта цели (§24.12).
- **Low-level:** Low-level: CAbility::Ready (State() уже включает проверку маны),
- **Cost:** Cost: чтения состояния; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** чтения состояния; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::combo::CommitCombo`

```cpp
inline bool CommitCombo(CHero me, const ComboPlan &plan) noexcept {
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

## `dota::combo::Sequencer::Now`

```cpp
static float Now() noexcept {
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

## `dota::combo::Sequencer::Start`

```cpp
void Start(CHero me, CNPC target, std::span<const CAbility> pool) noexcept {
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
- **Since:** build 11300839

## `dota::combo::Sequencer::Cancel`

```cpp
void Cancel() noexcept { armed = false; plan = ComboPlan{}; next = 0; ready_at = 0.0f; }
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

## `dota::combo::Sequencer::Active`

```cpp
bool Active() const noexcept { return armed; }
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