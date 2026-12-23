# API: `sdk/include/dota/phase.hpp`

## `dota::TickPhaseName`

```cpp
constexpr std::string_view TickPhaseName(TickPhase p) noexcept {
```

- **What:** What: имя фазы тика; оно же полоса профиля и подпись в журнале ядра.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::TickLate::LateByTicks`

```cpp
constexpr uint32_t LateByTicks(uint32_t now_tick) const noexcept {
```

- **What:** What: сколько тиков прошло с откладывания (0 — успели в свой тик).
- **Low-level:** Low-level: вычитание номеров тиков, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: игровой поток, фаза Decide.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::PhaseBeacon::Current`

```cpp
public: static TickPhase Current() noexcept { return s_phase_; }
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

## `dota::PhaseBeacon::SetCurrent`

```cpp
static void SetCurrent(TickPhase p) noexcept { s_phase_ = p; }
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

## `dota::Phase`

```cpp
template <TickPhase P> constexpr PhaseScheduler<P> Phase() noexcept {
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

## `dota::PhaseGate::SubmitPhased`

```cpp
public: template <typename PendingVec> static bool SubmitPhased(const OrderEvent& ev, PendingVec& pending, int32_t priority = 0, uint32_t ttl_ms = 500) noexcept {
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

## `dota::PhaseGate::FlushPhased`

```cpp
template <typename PendingVec> static size_t FlushPhased(PendingVec& pending, int32_t priority = 0, uint32_t ttl_ms = 500) noexcept {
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

## `dota::PhaseGate::Emit`

```cpp
private: static void Emit(const OrderEvent& ev, int32_t priority, uint32_t ttl_ms) noexcept {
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

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*