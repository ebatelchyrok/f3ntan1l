# API: `sdk/include/dota/phase.hpp`

## `dota::TickPhaseName`

```cpp
constexpr std::string_view TickPhaseName(TickPhase p) noexcept {
```

- **What:** What: имя фазы тика; оно же полоса профиля и подпись в журнале ядра.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::TickLate::LateByTicks`

```cpp
constexpr uint32_t LateByTicks(uint32_t now_tick) const noexcept {
```

- **What:** What: сколько тиков прошло с откладывания (0 — успели в свой тик).
- **Low-level:** Low-level: вычитание номеров тиков, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: игровой поток, фаза Decide.

## `dota::PhaseBeacon::Current`

```cpp
public: static TickPhase Current() noexcept { return s_phase_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::PhaseBeacon::SetCurrent`

```cpp
static void SetCurrent(TickPhase p) noexcept { s_phase_ = p; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Phase`

```cpp
template <TickPhase P> constexpr PhaseScheduler<P> Phase() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::PhaseGate::SubmitPhased`

```cpp
public: template <typename PendingVec> static bool SubmitPhased(const OrderEvent& ev, PendingVec& pending, int32_t priority = 0, uint32_t ttl_ms = 500) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::PhaseGate::FlushPhased`

```cpp
template <typename PendingVec> static size_t FlushPhased(PendingVec& pending, int32_t priority = 0, uint32_t ttl_ms = 500) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::PhaseGate::Emit`

```cpp
private: static void Emit(const OrderEvent& ev, int32_t priority, uint32_t ttl_ms) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
