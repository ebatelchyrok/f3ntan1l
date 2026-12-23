# API: `sdk/include/dota/coff_caps.hpp`

## `dota::coff::ValidateManifestOrderLinks`

```cpp
constexpr const char * ValidateManifestOrderLinks(std::string_view text) noexcept {
```

- **What:** What: предикат ошибки загрузки E1019 для экспорта звеньев — тот же код, что
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::coff::ValidateManifestModes`

```cpp
constexpr const char *ValidateManifestModes(uint32_t modes) noexcept {
```

- **What:** What: предикат ошибки загрузки E1019 для бит режимов — тот же код, что
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::coff::ModeAllowsOrders`

```cpp
constexpr bool ModeAllowsOrders(uint32_t mode) noexcept {
```

- **What:** What: разрешены ли глаголы ордеров в режиме хоста (plan_v3 K-15, SAM-220):
- **Low-level:** allow-list Match|Test — только там ордера имеют смысл (Test собирает их, Low-level: чистое сравнение битов, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::coff::ValidateManifestRestart`

```cpp
constexpr const char *ValidateManifestRestart(uint32_t v) noexcept {
```

- **What:** What: предикат ошибки загрузки E1019 для стратегии супервизии из манифеста.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::coff::ManifestRestartMatches`

```cpp
constexpr bool ManifestRestartMatches(uint32_t restart_export, const ::fn::Manifest &m) noexcept {
```

- **What:** What: сырой экспорт DotaPluginRestart обязан повторять kManifest.restart.
- **Low-level:** Low-level: чистое constexpr-сравнение, без вербов хоста.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: compile time. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::coff::RightsToGroups`

```cpp
constexpr uint64_t RightsToGroups(uint64_t rights) noexcept {
```

- **What:** What: группы API, которые открывает набор прав.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::coff::ValidateManifestCaps`

```cpp
constexpr const char *ValidateManifestCaps(uint64_t required, uint64_t optional) noexcept {
```

- **What:** What: предикат ошибки загрузки E1019 — тот же код, что хост выполняет в
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).