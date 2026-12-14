# API: `sdk/include/dota/phase.hpp`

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
