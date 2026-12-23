# API: `sdk/include/dota/reliability.hpp`

## `dota::RecRef::OpenChain`

```cpp
FlightRecorder::ChainId OpenChain(std::string_view tag, const CNPC& actor) const noexcept {
```

- **What:** What: открыть цепочку «событие → решение → ордер» от этого контекста.
- **Low-level:** Low-level: FlightRecorder::OpenChain, один верб тика.
- **Cost:** Cost: без аллокаций.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::RecRef::OpenChain`

```cpp
template <fn::FixedString Name> FlightRecorder::ChainId OpenChain(const CNPC& actor) const noexcept {
```

- **What:** What: открыть цепочку с compile-time именем.
- **Low-level:** Low-level: FlightRecorder::OpenChain<Name>.
- **Cost:** Cost: без аллокаций.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::RecRef::Decision`

```cpp
template <fn::FixedString Name> void Decision( const CNPC& actor, WorldPos pos, uint8_t channel_mask = 0, uint16_t priority = 100, FlightRecorder::ChainId chain_id = 0) const noexcept {
```

- **What:** What: решение с compile-time именем в цепочке.
- **Low-level:** Low-level: FlightRecorder::Decision<Name>.
- **Cost:** Cost: как запись рекордера.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** как запись рекордера.
- **Source:** —
- **Since:** build 11300839

## `dota::RecRef::Event`

```cpp
void Event( std::string_view tag, const CNPC& actor, WorldPos pos, FlightRecorder::ChainId chain_id, uint8_t channel_mask = 0) const noexcept {
```

- **What:** What: событие-наблюдение в цепочке.
- **Low-level:** Low-level: FlightRecorder::RecordEvent.
- **Cost:** Cost: как запись рекордера.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** как запись рекордера.
- **Source:** —
- **Since:** build 11300839

## `dota::RecRef::Order`

```cpp
void Order( std::string_view tag, const CNPC& actor, WorldPos pos, FlightRecorder::ChainId chain_id, uint16_t priority = 100) const noexcept {
```

- **What:** What: ордер в цепочке (вызывать сразу после Submit).
- **Low-level:** Low-level: FlightRecorder::RecordOrder.
- **Cost:** Cost: как запись рекордера.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** как запись рекордера.
- **Source:** —
- **Since:** build 11300839

## `dota::RecRef::Plot`

```cpp
template <fn::FixedString Name> void Plot(std::span<const float> values) const noexcept {
```

- **What:** What: график из рекордера в оверлей/профайлер.
- **Low-level:** Low-level: FlightRecorder::Plot<Name>.
- **Cost:** Cost: один верб отрисовки.
- **Thread:** Thread: игровой поток (отрисовка). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб отрисовки.
- **Source:** —
- **Since:** build 11300839

## `dota::RecRef::Mark`

```cpp
template <fn::FixedString Name> void Mark(FlightRecorder::ChainId chain_id = 0) const noexcept {
```

- **What:** What: метка на таймлайне replay.
- **Low-level:** Low-level: FlightRecorder::Mark<Name>.
- **Cost:** Cost: как запись рекордера.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** как запись рекордера.
- **Source:** —
- **Since:** build 11300839

## `dota::Supervision::ReportComponentFault`

```cpp
inline bool ReportComponentFault(uint32_t failed, uint32_t total, uint32_t* out_begin, uint32_t* out_count) noexcept {
```

- **What:** What: заявить о сбое своего компонента (индекс failed из total своих).
- **Low-level:** Low-level: один верб Supervision_ReportComponentFault, без копирования.
- **Cost:** Cost: мьютекс таблицы модулей, без аллокаций.
- **Thread:** Thread: любой поток (верб резолвит вызывающий модуль сам). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** мьютекс таблицы модулей, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::Supervision::ReportFaultAndRestart`

```cpp
template <typename RestartOne> inline bool ReportFaultAndRestart(uint32_t failed, uint32_t total, RestartOne&& restart_one) noexcept {
```

- **What:** What: заявить о сбое и перезапустить возвращённый scope in-image.
- **Low-level:** Low-level: ReportComponentFault + вызовы читателя, без вербов.
- **Cost:** Cost: как ReportComponentFault плюс стоимость самих перезапусков.
- **Thread:** Thread: поток вызывающего (обычно тот же, что упал). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** как ReportComponentFault плюс стоимость самих перезапусков.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).