# API: `sdk/include/dota/reliability.hpp`

## `dota::SDK::ExposeVersioned`

```cpp
template <typename T> inline bool ExposeVersioned(const T* impl, SemVer version) noexcept {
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

## `dota::SDK::UseVersioned`

```cpp
template <typename T> inline const T* UseVersioned(SemVer min_version, SemVer* out_actual_ver = nullptr) noexcept {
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

## `dota::Watchdog::LastElapsedUs`

```cpp
inline uint32_t LastElapsedUs() noexcept {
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

## `dota::FlightRecorder::MakeChainId`

```cpp
static ChainId MakeChainId(uint32_t tag_hash, Handle actor, uint32_t tick) noexcept {
```

- **What:** собрать детерминированный id цепочки из тега, актёра и тика.
- **Low-level:** FNV-1a смешивание трёх полей, без вербов.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::OpenChain`

```cpp
static ChainId OpenChain(std::string_view tag, const CNPC& actor) noexcept {
```

- **What:** открыть цепочку для связки «событие → решение → ордер».
- **Low-level:** MakeChainId от тега, актёра, текущего тика (верб тика)
- **Cost:** один верб тика, без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один верб тика, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::OpenChain`

```cpp
template <fn::FixedString Name> static ChainId OpenChain(const CNPC& actor) noexcept {
```

- **What:** открыть цепочку с именем, захэшированным при компиляции.
- **Low-level:** как OpenChain, тег — NTTP (опечатка даёт другой id, не сборку).
- **Cost:** один верб тика, без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один верб тика, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::Record`

```cpp
static void Record(const FlightRecordEntry& entry) noexcept {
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

## `dota::FlightRecorder::RecordDecision`

```cpp
static void RecordDecision( std::string_view tag, const CNPC& actor, WorldPos pos, uint8_t channel_mask = 0, uint16_t priority = 100, Category cat = Category::Decision, ChainId chain_id = 0) noexcept {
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

## `dota::FlightRecorder::Decision`

```cpp
template <fn::FixedString Name> static void Decision( const CNPC& actor, WorldPos pos, uint8_t channel_mask = 0, uint16_t priority = 100, ChainId chain_id = 0) noexcept {
```

- **What:** решение с именем, захэшированным при компиляции (plan_v3 A-19: g.Rec().Decision<"name">). Строка живёт только в шаблоне, в коде её нет.
- **Low-level:** RecordDecision с Hash(Name) и тем же chain_id.
- **Cost:** как RecordDecision, без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — как RecordDecision, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::RecordEvent`

```cpp
static void RecordEvent( std::string_view tag, const CNPC& actor, WorldPos pos, ChainId chain_id, uint8_t channel_mask = 0) noexcept {
```

- **What:** записать наблюдаемое событие (вход плагина) в той же цепочке.
- **Low-level:** RecordDecision с категорией Anomaly и переданным chain_id.
- **Cost:** как RecordDecision, без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — как RecordDecision, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::RecordOrder`

```cpp
static void RecordOrder( std::string_view tag, const CNPC& actor, WorldPos pos, ChainId chain_id, uint16_t priority = 100) noexcept {
```

- **What:** записать исходящий ордер (выход плагина) в той же цепочке.
- **Low-level:** RecordDecision с категорией Cast и переданным chain_id.
- **Cost:** как RecordDecision, без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — как RecordDecision, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::Plot`

```cpp
static void Plot(std::string_view label, std::span<const float> values) noexcept {
```

- **What:** точка графика из рекордера в оверлей/профайлер (plan_v3 A-19: g.Plot<"mana">). Метка — compile-time имя, значений — сколько дали.
- **Low-level:** один верб Ui_PlotLines, без аллокаций.
- **Cost:** как Ui_PlotLines, без блокировок.
- **Thread:** игровой поток (отрисовка).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — как Ui_PlotLines, без блокировок.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::Plot`

```cpp
template <fn::FixedString Name> static void Plot(std::span<const float> values) noexcept {
```

- **What:** точка графика с именем, захэшированным при компиляции.
- **Low-level:** Plot с Name.view().
- **Cost:** как Plot, без аллокаций.
- **Thread:** игровой поток (отрисовка).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — как Plot, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::Mark`

```cpp
template <fn::FixedString Name> static void Mark(ChainId chain_id = 0) noexcept {
```

- **What:** метка на таймлайне replay (plan_v3 A-19: Mark<"combo_start">).
- **Low-level:** RecordDecision с категорией Preempt и пустым актёром.
- **Cost:** как RecordDecision, без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — как RecordDecision, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::FlightRecorder::RecentEntriesInto`

```cpp
static size_t RecentEntriesInto(std::span<FlightRecordEntry> out) noexcept {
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

## `dota::FlightRecorder::RecentEntriesStream`

```cpp
static fn::Vec<FlightRecordEntry, 128> RecentEntriesStream() noexcept {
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

## `dota::FlightRecorder::RecentEntries`

```cpp
[[deprecated( )]] static std::span<const FlightRecordEntry> RecentEntries() noexcept {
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

## `dota::FlightRecorder::DumpToFile`

```cpp
static bool DumpToFile(std::string_view file_path) noexcept {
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

## `dota::FlightRecorder::ChainInto`

```cpp
static size_t ChainInto(ChainId chain, std::span<FlightRecordEntry> buf) noexcept {
```

- **What:** найти записи цепочки в буфере вызывающего (восстановление «событие → решение → ордер» по id для replay/отладки). Читает последние min(buf, кольцо хоста) записей прямо в buf и уплотняет совпадения к началу (порядок хронологический); возвращает их число. Окно = размер buf: под всю глубину кольца (~2048) нужен буфер кольца, маленький буфер видит только свежий хвост — цепочки старше окна нет.
- **Low-level:** один верб Recorder_GetRecent + линейный проход in-place, без аллокаций и без внутренних статических буферов.
- **Cost:** O(buf.size()), без блокировок сверх верба чтения.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(buf.size()), без блокировок сверх верба чтения.
- **Source:** —
- **Since:** —

## `dota::RecRef::OpenChain`

```cpp
FlightRecorder::ChainId OpenChain(std::string_view tag, const CNPC& actor) const noexcept {
```

- **What:** открыть цепочку «событие → решение → ордер» от этого контекста.
- **Low-level:** FlightRecorder::OpenChain, один верб тика.
- **Cost:** без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — без аллокаций.
- **Source:** —
- **Since:** —

## `dota::RecRef::OpenChain`

```cpp
template <fn::FixedString Name> FlightRecorder::ChainId OpenChain(const CNPC& actor) const noexcept {
```

- **What:** открыть цепочку с compile-time именем.
- **Low-level:** FlightRecorder::OpenChain<Name>.
- **Cost:** без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — без аллокаций.
- **Source:** —
- **Since:** —

## `dota::RecRef::Decision`

```cpp
template <fn::FixedString Name> void Decision( const CNPC& actor, WorldPos pos, uint8_t channel_mask = 0, uint16_t priority = 100, FlightRecorder::ChainId chain_id = 0) const noexcept {
```

- **What:** решение с compile-time именем в цепочке.
- **Low-level:** FlightRecorder::Decision<Name>.
- **Cost:** как запись рекордера.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** как запись рекордера.
- **Source:** —
- **Since:** —

## `dota::RecRef::Event`

```cpp
void Event( std::string_view tag, const CNPC& actor, WorldPos pos, FlightRecorder::ChainId chain_id, uint8_t channel_mask = 0) const noexcept {
```

- **What:** событие-наблюдение в цепочке.
- **Low-level:** FlightRecorder::RecordEvent.
- **Cost:** как запись рекордера.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** как запись рекордера.
- **Source:** —
- **Since:** —

## `dota::RecRef::Order`

```cpp
void Order( std::string_view tag, const CNPC& actor, WorldPos pos, FlightRecorder::ChainId chain_id, uint16_t priority = 100) const noexcept {
```

- **What:** ордер в цепочке (вызывать сразу после Submit).
- **Low-level:** FlightRecorder::RecordOrder.
- **Cost:** как запись рекордера.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** как запись рекордера.
- **Source:** —
- **Since:** —

## `dota::RecRef::Plot`

```cpp
template <fn::FixedString Name> void Plot(std::span<const float> values) const noexcept {
```

- **What:** график из рекордера в оверлей/профайлер.
- **Low-level:** FlightRecorder::Plot<Name>.
- **Cost:** один верб отрисовки.
- **Thread:** игровой поток (отрисовка).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб отрисовки.
- **Source:** —
- **Since:** —

## `dota::RecRef::Mark`

```cpp
template <fn::FixedString Name> void Mark(FlightRecorder::ChainId chain_id = 0) const noexcept {
```

- **What:** метка на таймлайне replay.
- **Low-level:** FlightRecorder::Mark<Name>.
- **Cost:** как запись рекордера.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** как запись рекордера.
- **Source:** —
- **Since:** —

## `dota::Supervision::ReportComponentFault`

```cpp
inline bool ReportComponentFault(uint32_t failed, uint32_t total, uint32_t* out_begin, uint32_t* out_count) noexcept {
```

- **What:** заявить о сбое своего компонента (индекс failed из total своих). Верб считает сбой на единой лестнице и возвращает scope перезапуска по стратегии kManifest.restart (one_for_one/rest_for_one/one_for_all); на верху лестницы — false с пустым scope (out_begin/out_count = 0/0), сбой уже эскалирован в сбой модуля.
- **Low-level:** один верб Supervision_ReportComponentFault, без копирования.
- **Cost:** мьютекс таблицы модулей, без аллокаций.
- **Thread:** любой поток (верб резолвит вызывающий модуль сам).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — мьютекс таблицы модулей, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::Supervision::ReportFaultAndRestart`

```cpp
template <typename RestartOne> inline bool ReportFaultAndRestart(uint32_t failed, uint32_t total, RestartOne&& restart_one) noexcept {
```

- **What:** заявить о сбое и перезапустить возвращённый scope in-image. restart_one(i) вызывается для каждого индекса [begin, begin+count); компоненты — дерево образа, хост их не трогает. На верху лестницы ничего не перезапускается (false: образ мёртв, лестница уже пошла).
- **Low-level:** ReportComponentFault + вызовы читателя, без вербов.
- **Cost:** как ReportComponentFault плюс стоимость самих перезапусков.
- **Thread:** поток вызывающего (обычно тот же, что упал).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** как ReportComponentFault плюс стоимость самих перезапусков.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).