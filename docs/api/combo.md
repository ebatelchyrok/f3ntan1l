# API: `sdk/include/dota/combo.hpp`

## `dota::combo::PlanCombo`

```cpp
inline fn::Option<ComboPlan> PlanCombo(CHero me, CNPC target, std::span<const CAbility> pool) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::combo::ReadyCount`

```cpp
inline size_t ReadyCount(CHero me, std::span<const CAbility> pool) noexcept {
```

- **What:** What: сколько заклинаний пула готово без учёта цели (§24.12).
- **Low-level:** Low-level: CAbility::Ready (State() уже включает проверку маны),
- **Cost:** Cost: чтения состояния; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::combo::CommitCombo`

```cpp
inline bool CommitCombo(CHero me, const ComboPlan &plan) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::combo::Sequencer::Now`

```cpp
static float Now() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::combo::Sequencer::Start`

```cpp
void Start(CHero me, CNPC target, std::span<const CAbility> pool) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::combo::Sequencer::Tick`

```cpp
SeqState Tick(CHero me) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::combo::Sequencer::Cancel`

```cpp
void Cancel() noexcept { armed = false; plan = ComboPlan{}; next = 0; ready_at = 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::combo::Sequencer::Active`

```cpp
bool Active() const noexcept { return armed; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
