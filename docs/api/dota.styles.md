# API: `sdk/include/dota/styles.hpp`

## `dota::styles::Describe`

```cpp
constexpr const char *Describe(Style s) noexcept {
```

- **What:** What: имя стиля для инспектора и choose-style (статика, никогда null).
- **Low-level:** Low-level: чистый switch, без вербов.
- **Cost:** Cost: нет аллокаций, constexpr.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, constexpr.
- **Source:** —
- **Since:** build 11300839

## `dota::styles::LaneOf`

```cpp
constexpr Lane LaneOf(Style s) noexcept {
```

- **What:** What: дорожка формы (индекс — underlying Style).
- **Low-level:** Low-level: чтение таблицы, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::styles::CanIssueOrders`

```cpp
constexpr bool CanIssueOrders(Lane lane) noexcept {
```

- **What:** What: разрешены ли форме приказы (только игровая дорожка; Y-20).
- **Low-level:** Low-level: сравнение дорожки, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::styles::StyleCanIssueOrders`

```cpp
constexpr bool StyleCanIssueOrders(Style s) noexcept {
```

- **What:** What: разрешены ли форме стиля приказы (свёртка LaneOf; Y-20).
- **Low-level:** Low-level: чтение таблицы + сравнение, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::styles::CanNest`

```cpp
constexpr bool CanNest(Style outer, Style inner) noexcept {
```

- **What:** What: структурное вложение (отмена outer через Defer-гард гасит inner).
- **Low-level:** Low-level: чтение kCanNest, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::styles::PureByConstruction`

```cpp
constexpr bool PureByConstruction(Style s) noexcept {
```

- **What:** What: чиста ли форма по построению (копируется в ветвь без условий).
- **Low-level:** Low-level: сравнение, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::styles::ReloadRule`

```cpp
constexpr const char *ReloadRule() noexcept {
```

- **What:** What: инвариант перезагрузки одной строкой для инспектора/документации.
- **Low-level:** Low-level: статика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::styles::StyleNodeOf`

```cpp
inline StyleNode StyleNodeOf(uint64_t name, Style style, const fn::Node &node) noexcept {
```

- **What:** What: строка инспектора из живой формы (последняя запись её Node).
- **Low-level:** Low-level: чтение Name/Status/TraceAt(last), без вербов.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: owning thread формы. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).