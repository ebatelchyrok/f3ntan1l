# API: `sdk/include/dota/coff_caps.hpp`

## `dota::coff::ValidateManifestOrderLinks`

```cpp
constexpr const char * ValidateManifestOrderLinks(std::string_view text) noexcept {
```

- **What:** предикат ошибки загрузки E1019 для экспорта звеньев — тот же код, что
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::coff::ValidateManifestModes`

```cpp
constexpr const char *ValidateManifestModes(uint32_t modes) noexcept {
```

- **What:** предикат ошибки загрузки E1019 для бит режимов — тот же код, что
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::coff::ModeAllowsOrders`

```cpp
constexpr bool ModeAllowsOrders(uint32_t mode) noexcept {
```

- **What:** разрешены ли глаголы ордеров в режиме хоста (plan_v3 K-15, SAM-220): allow-list Match|Test — только там ордера имеют смысл (Test собирает их, не отправляя). Menu (мира нет) и Lobby (только выбор/бан через интерфейс, не глаголы ордеров), Demo и Spectate — отказ: Orders_SubmitTagged кодом, void-вербы дропаются молча. Ноль, kModeAny и мультибиты — тоже отказ (fail closed: хост хранит один бит, SetHostMode мультибиты режет). Единое правило для хоста и плагинов (обработчик OnModeChanged гасит подачу сам).
- **Low-level:** чистое сравнение битов, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::coff::ValidateManifestRestart`

```cpp
constexpr const char *ValidateManifestRestart(uint32_t v) noexcept {
```

- **What:** предикат ошибки загрузки E1019 для стратегии супервизии из манифеста.
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::coff::ManifestRestartMatches`

```cpp
constexpr bool ManifestRestartMatches(uint32_t restart_export, const ::fn::Manifest &m) noexcept {
```

- **What:** сырой экспорт DotaPluginRestart обязан повторять kManifest.restart. Хост читает стратегию только из экспорта (без выполнения кода плагина),
- **Low-level:** чистое constexpr-сравнение, без вербов хоста.
- **Cost:** compile time only.
- **Thread:** compile time.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::coff::RightsToGroups`

```cpp
constexpr uint64_t RightsToGroups(uint64_t rights) noexcept {
```

- **What:** группы API, которые открывает набор прав.
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::coff::ValidateManifestCaps`

```cpp
constexpr const char *ValidateManifestCaps(uint64_t required, uint64_t optional) noexcept {
```

- **What:** предикат ошибки загрузки E1019 — тот же код, что хост выполняет в
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).