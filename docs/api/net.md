# API: `sdk/include/dota/net.hpp`

## `dota::net::OrderAckTable`

```cpp
inline dota::order_pipe::LatencyTable<8, 16>& OrderAckTable() noexcept {
```

- **What:** What: общая таблица подтверждений Sent→Acked (M-03): хост и тесты
- **Low-level:** Low-level: function-local статика с constexpr-конструктором (без динамики
- **Cost:** Cost: O(1) на доступ.
- **Thread:** Thread: любой поток (синхронизирует владелец, как LatencyTable).

## `dota::net::NoteOrderAckSample`

```cpp
inline void NoteOrderAckSample(Enum::UnitOrder kind, dota::Duration rtt) noexcept {
```

- **What:** What: записать замер Sent→Acked для вида ордера (M-03: сюда складывает
- **Low-level:** Low-level: LatencyTable::Observe, без вербов хоста.
- **Cost:** Cost: O(Kinds), без аллокаций.
- **Thread:** Thread: любой поток (синхронизирует владелец).

## `dota::net::OrderLatency`

```cpp
inline fn::Estimate<dota::Duration> OrderLatency(float tick_hz = kNominalTickHz) noexcept {
```

- **What:** What: оценка задержки приказа как Estimate (M-03/O-22): фолбэк канала из
- **Low-level:** Low-level: один верб Net_GetChannelStats, без аллокаций.
- **Cost:** Cost: O(1) на вызов.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::OrderLatencyFor`

```cpp
inline fn::Estimate<dota::Duration> OrderLatencyFor( Enum::UnitOrder kind, float tick_hz = kNominalTickHz) noexcept {
```

- **What:** What: по-видовая оценка задержки Sent→Acked (M-03): медиана подтверждений
- **Low-level:** Low-level: LatencyTable::EstimateFor + фолбэк выше, без аллокаций.
- **Cost:** Cost: O(Kinds + Cap^2), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::Ping`

```cpp
inline fn::Estimate<dota::Duration> Ping() noexcept {
```

- **What:** What: пинг канала как Estimate (O-22/§24.36): сырое время сети из
- **Low-level:** Low-level: один верб Net_GetChannelStats, без аллокаций.
- **Cost:** Cost: O(1) на вызов.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::Loss`

```cpp
inline fn::Estimate<float> Loss() noexcept {
```

- **What:** What: доля потерь канала как Estimate [0, 1] (O-22/§24.36): то же окно
- **Low-level:** Low-level: один верб Net_GetChannelStats, без аллокаций.
- **Cost:** Cost: O(1) на вызов.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::TickRate`

```cpp
inline fn::Estimate<float> TickRate() noexcept {
```

- **What:** What: тикрейт сервера как Estimate (Гц, O-22): номинал движка
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::InterpWindow`

```cpp
inline fn::Estimate<dota::Duration> InterpWindow(float tick_hz = kNominalTickHz) noexcept {
```

- **What:** What: окно интерполяции клиента как Estimate (O-22/§24.36): живых
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::NetRef::OrderLatency`

```cpp
fn::Estimate<dota::Duration> OrderLatency(float tick_hz = kNominalTickHz) const noexcept {
```

- **What:** What: оценка задержки приказа как Estimate (делегат net::OrderLatency).
- **Low-level:** Low-level: делегат, без аллокаций.
- **Cost:** Cost: O(1) на вызов.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::NetRef::OrderLatencyFor`

```cpp
fn::Estimate<dota::Duration> OrderLatencyFor( Enum::UnitOrder kind, float tick_hz = kNominalTickHz) const noexcept {
```

- **What:** What: по-видовая оценка задержки Sent→Acked (делегат
- **Low-level:** Low-level: делегат, без аллокаций.
- **Cost:** Cost: O(Kinds + Cap^2), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::NetRef::Ping`

```cpp
fn::Estimate<dota::Duration> Ping() const noexcept { return net::Ping(); }
```

- **What:** What: пинг канала как Estimate (делегат net::Ping).
- **Low-level:** Low-level: делегат, без аллокаций.
- **Cost:** Cost: O(1) на вызов.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::NetRef::Loss`

```cpp
fn::Estimate<float> Loss() const noexcept { return net::Loss(); }
```

- **What:** What: доля потерь канала как Estimate [0, 1] (делегат net::Loss).
- **Low-level:** Low-level: делегат, без аллокаций.
- **Cost:** Cost: O(1) на вызов.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::NetRef::TickRate`

```cpp
fn::Estimate<float> TickRate() const noexcept { return net::TickRate(); }
```

- **What:** What: тикрейт сервера как Estimate, Гц (делегат net::TickRate).
- **Low-level:** Low-level: делегат, без аллокаций.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::NetRef::InterpWindow`

```cpp
fn::Estimate<dota::Duration> InterpWindow(float tick_hz = kNominalTickHz) const noexcept {
```

- **What:** What: окно интерполяции клиента как Estimate (делегат
- **Low-level:** Low-level: делегат, без аллокаций.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::net::Issue`

```cpp
inline void Issue(const StructuredOrder& ord, int32_t priority = 100) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
