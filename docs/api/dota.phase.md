# API: `sdk/include/dota/phase.hpp`

## `dota::TickPhaseName`

```cpp
constexpr std::string_view TickPhaseName(TickPhase p) noexcept {
```

- **What:** What: имя фазы тика; оно же полоса профиля и подпись в журнале ядра.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::TickLate::LateByTicks`

```cpp
constexpr uint32_t LateByTicks(uint32_t now_tick) const noexcept {
```

- **What:** What: сколько тиков прошло с откладывания (0 — успели в свой тик).
- **Low-level:** Low-level: вычитание номеров тиков, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** игровой поток, фаза Decide.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Decide.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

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
- **Since:** —

## `dota::PhaseBeacon::SetCurrent`

```cpp
static void SetCurrent(TickPhase p) noexcept { s_phase_ = p; }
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

## `dota::PhaseScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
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
- **Since:** —

## `dota::PhaseGate::SubmitPhased`

```cpp
public: template <typename PendingVec> static bool SubmitPhased(const OrderEvent& ev, PendingVec& pending, int32_t priority = 0, uint32_t ttl_ms = 500) noexcept {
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
- **Since:** —

## `dota::PhaseGate::Emit`

```cpp
private: static void Emit(const OrderEvent& ev, int32_t priority, uint32_t ttl_ms) noexcept {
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
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).