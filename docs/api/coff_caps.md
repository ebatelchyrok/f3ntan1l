# API: `sdk/include/dota/coff_caps.hpp`

## `dota::coff::ValidateManifestModes`

```cpp
constexpr const char *ValidateManifestModes(uint32_t modes) noexcept {
```

- **What:** What: предикат ошибки загрузки E1019 для бит режимов — тот же код, что
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::coff::ValidateManifestRestart`

```cpp
constexpr const char *ValidateManifestRestart(uint32_t v) noexcept {
```

- **What:** What: предикат ошибки загрузки E1019 для стратегии супервизии из манифеста.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::coff::ManifestRestartMatches`

```cpp
constexpr bool ManifestRestartMatches(uint32_t restart_export, const ::fn::Manifest &m) noexcept {
```

- **What:** What: сырой экспорт DotaPluginRestart обязан повторять kManifest.restart.
- **Low-level:** Low-level: чистое constexpr-сравнение, без вербов хоста.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: compile time.

## `dota::coff::RightsToGroups`

```cpp
constexpr uint64_t RightsToGroups(uint64_t rights) noexcept {
```

- **What:** What: группы API, которые открывает набор прав.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::coff::ValidateManifestCaps`

```cpp
constexpr const char *ValidateManifestCaps(uint64_t required, uint64_t optional) noexcept {
```

- **What:** What: предикат ошибки загрузки E1019 — тот же код, что хост выполняет в
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика.
