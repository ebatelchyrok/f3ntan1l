# API: `sdk/include/dota/net.hpp`

## `dota::net::SendToServer`

```cpp
template <typename ProtoMsg> inline void SendToServer(const ProtoMsg& msg, bool reliable = true) noexcept {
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

## `dota::net::SpoofClientRecv`

```cpp
template <typename ProtoMsg> inline void SpoofClientRecv(const ProtoMsg& fake_server_msg) noexcept {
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

## `dota::net::InterceptSend`

```cpp
template <typename ProtoMsg, typename HandlerFn> inline uint64_t InterceptSend(HandlerFn&& handler, int32_t priority = 100) noexcept {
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

## `dota::net::InterceptRecv`

```cpp
template <typename ProtoMsg, typename HandlerFn> inline uint64_t InterceptRecv(HandlerFn&& handler, int32_t priority = 100) noexcept {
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

## `dota::net::InterceptSendView`

```cpp
template <typename Msg, typename HandlerFn> inline uint64_t InterceptSendView(HandlerFn&& handler, int32_t priority = 100) noexcept {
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

## `dota::net::InterceptRecvView`

```cpp
template <typename Msg, typename HandlerFn> inline uint64_t InterceptRecvView(HandlerFn&& handler, int32_t priority = 100) noexcept {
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

## `dota::net::Unintercept`

```cpp
inline void Unintercept(uint64_t id) noexcept {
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

## `dota::net::RequestGC`

```cpp
template <typename ReqProto, typename RespProto> inline Task<std::optional<RespProto>> RequestGC(uint32_t emsg_id, const ReqProto& req) noexcept {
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

## `dota::net::GetCurrentUserCmd`

```cpp
inline CUserCmd* GetCurrentUserCmd() noexcept {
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

## `dota::net::GetChannelStats`

```cpp
inline NetChannelStatsAbi GetChannelStats() noexcept {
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

## `dota::net::OrderAckTable`

```cpp
inline dota::order_pipe::LatencyTable<8, 16>& OrderAckTable() noexcept {
```

- **What:** общая таблица подтверждений Sent→Acked (M-03): хост и тесты складывают сюда каждый замер через NoteOrderAckSample, по-видовые оценки читаются через OrderLatencyFor. Владелец таблицы — вызывающий (как у LatencyTable).
- **Low-level:** function-local статика с constexpr-конструктором (без динамики CRT), без вербов хоста.
- **Cost:** O(1) на доступ.
- **Thread:** любой поток (синхронизирует владелец, как LatencyTable).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) на доступ.
- **Source:** —
- **Since:** —

## `dota::net::NoteOrderAckSample`

```cpp
inline void NoteOrderAckSample(Enum::UnitOrder kind, dota::Duration rtt) noexcept {
```

- **What:** записать замер Sent→Acked для вида ордера (M-03: сюда складывает подтверждения хост; неположительный замер и пустой вид — игнор).
- **Low-level:** LatencyTable::Observe, без вербов хоста.
- **Cost:** O(Kinds), без аллокаций.
- **Thread:** любой поток (синхронизирует владелец).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(Kinds), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::net::OrderLatency`

```cpp
inline fn::Estimate<dota::Duration> OrderLatency(float tick_hz = kNominalTickHz) noexcept {
```

- **What:** оценка задержки приказа как Estimate (M-03/O-22): фолбэк канала из Net_GetChannelStats, когда по-видовых замеров ещё нет. Значение — средняя задержка канала, квантованная вверх до целого тика (тот же идиом, что у
- **Low-level:** один верб Net_GetChannelStats, без аллокаций.
- **Cost:** O(1) на вызов.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1) на вызов.
- **Source:** —
- **Since:** —

## `dota::net::OrderLatencyFor`

```cpp
inline fn::Estimate<dota::Duration> OrderLatencyFor( Enum::UnitOrder kind, float tick_hz = kNominalTickHz) noexcept {
```

- **What:** по-видовая оценка задержки Sent→Acked (M-03): медиана подтверждений вида из общей таблицы, квантованная до тика, с доверием по заполненности. Замеров по виду ещё нет — честный фолбэк канала OrderLatency(tick_hz).
- **Low-level:** LatencyTable::EstimateFor + фолбэк выше, без аллокаций.
- **Cost:** O(Kinds + Cap^2), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(Kinds + Cap^2), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::net::Ping`

```cpp
inline fn::Estimate<dota::Duration> Ping() noexcept {
```

- **What:** пинг канала как Estimate (O-22/§24.36): сырое время сети из Net_GetChannelStats без квантования в тик (провод, не тики); доверие — из потерь канала (1 − avg_loss), как у OrderLatency. Без сигнала хоста — ноль с доверием 0. Живой GameRules_GetPing — мгновенный замер без доверия, сюда не входит.
- **Low-level:** один верб Net_GetChannelStats, без аллокаций.
- **Cost:** O(1) на вызов.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1) на вызов.
- **Source:** —
- **Since:** —

## `dota::net::Loss`

```cpp
inline fn::Estimate<float> Loss() noexcept {
```

- **What:** доля потерь канала как Estimate [0, 1] (O-22/§24.36): то же окно Net_GetChannelStats, что у Ping/OrderLatency. Валидный снимок — доверие 1 (замер, а не вывод); мусор/отсутствие сигнала — ноль с доверием 0.
- **Low-level:** один верб Net_GetChannelStats, без аллокаций.
- **Cost:** O(1) на вызов.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1) на вызов.
- **Source:** —
- **Since:** —

## `dota::net::TickRate`

```cpp
inline fn::Estimate<float> TickRate() noexcept {
```

- **What:** тикрейт сервера как Estimate (Гц, O-22): номинал движка kNominalTickHz — живого измерения хост не отдаёт, поэтому модель помечена nominal; доверие 1 — значение фиксировано движком, а не измерено.
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::net::InterpWindow`

```cpp
inline fn::Estimate<dota::Duration> InterpWindow(float tick_hz = kNominalTickHz) noexcept {
```

- **What:** окно интерполяции клиента как Estimate (O-22/§24.36): живых cl_interp* в реестре ConVarId нет (добавление — через кодоген, не руками), поэтому окно выводится из номинала тикрейта — один тик (1 / tick_hz). Модель та же nominal, доверие 1: это константа движка, а не замер.
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::net::NetRef::OrderLatency`

```cpp
fn::Estimate<dota::Duration> OrderLatency(float tick_hz = kNominalTickHz) const noexcept {
```

- **What:** оценка задержки приказа как Estimate (делегат net::OrderLatency).
- **Low-level:** делегат, без аллокаций.
- **Cost:** O(1) на вызов.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1) на вызов.
- **Source:** —
- **Since:** —

## `dota::net::NetRef::OrderLatencyFor`

```cpp
fn::Estimate<dota::Duration> OrderLatencyFor( Enum::UnitOrder kind, float tick_hz = kNominalTickHz) const noexcept {
```

- **What:** по-видовая оценка задержки Sent→Acked (делегат
- **Low-level:** делегат, без аллокаций.
- **Cost:** O(Kinds + Cap^2), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(Kinds + Cap^2), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::net::NetRef::Ping`

```cpp
fn::Estimate<dota::Duration> Ping() const noexcept { return net::Ping(); }
```

- **What:** пинг канала как Estimate (делегат net::Ping).
- **Low-level:** делегат, без аллокаций.
- **Cost:** O(1) на вызов.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1) на вызов.
- **Source:** —
- **Since:** —

## `dota::net::NetRef::Loss`

```cpp
fn::Estimate<float> Loss() const noexcept { return net::Loss(); }
```

- **What:** доля потерь канала как Estimate [0, 1] (делегат net::Loss).
- **Low-level:** делегат, без аллокаций.
- **Cost:** O(1) на вызов.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1) на вызов.
- **Source:** —
- **Since:** —

## `dota::net::NetRef::TickRate`

```cpp
fn::Estimate<float> TickRate() const noexcept { return net::TickRate(); }
```

- **What:** тикрейт сервера как Estimate, Гц (делегат net::TickRate).
- **Low-level:** делегат, без аллокаций.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::net::NetRef::InterpWindow`

```cpp
fn::Estimate<dota::Duration> InterpWindow(float tick_hz = kNominalTickHz) const noexcept {
```

- **What:** окно интерполяции клиента как Estimate (делегат
- **Low-level:** делегат, без аллокаций.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::net::Issue`

```cpp
inline void Issue(const StructuredOrder& ord, int32_t priority = 100) noexcept {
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