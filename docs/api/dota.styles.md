# API: `sdk/include/dota/styles.hpp`

## `dota::styles::Describe`

```cpp
constexpr const char *Describe(Style s) noexcept {
```

- **What:** имя стиля для инспектора и choose-style (статика, никогда null).
- **Low-level:** чистый switch, без вербов.
- **Cost:** нет аллокаций, constexpr.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, constexpr.
- **Source:** —
- **Since:** —

## `dota::styles::LaneOf`

```cpp
constexpr Lane LaneOf(Style s) noexcept {
```

- **What:** дорожка формы (индекс — underlying Style).
- **Low-level:** чтение таблицы, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::styles::CanIssueOrders`

```cpp
constexpr bool CanIssueOrders(Lane lane) noexcept {
```

- **What:** разрешены ли форме приказы (только игровая дорожка; Y-20).
- **Low-level:** сравнение дорожки, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::styles::StyleCanIssueOrders`

```cpp
constexpr bool StyleCanIssueOrders(Style s) noexcept {
```

- **What:** разрешены ли форме стиля приказы (свёртка LaneOf; Y-20).
- **Low-level:** чтение таблицы + сравнение, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::styles::CanNest`

```cpp
constexpr bool CanNest(Style outer, Style inner) noexcept {
```

- **What:** структурное вложение (отмена outer через Defer-гард гасит inner).
- **Low-level:** чтение kCanNest, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::styles::PureByConstruction`

```cpp
constexpr bool PureByConstruction(Style s) noexcept {
```

- **What:** чиста ли форма по построению (копируется в ветвь без условий).
- **Low-level:** сравнение, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::styles::ReloadRule`

```cpp
constexpr const char *ReloadRule() noexcept {
```

- **What:** инвариант перезагрузки одной строкой для инспектора/документации.
- **Low-level:** статика, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::styles::StyleNodeOf`

```cpp
inline StyleNode StyleNodeOf(uint64_t name, Style style, const fn::Node &node) noexcept {
```

- **What:** строка инспектора из живой формы (последняя запись её Node).
- **Low-level:** чтение Name/Status/TraceAt(last), без вербов.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread формы.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).