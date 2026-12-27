# API: `sdk/include/fn/manifest.hpp`

## `fn::caps::CapName`

```cpp
constexpr std::string_view CapName(uint64_t cap) noexcept {
```

- **What:** короткое имя одного бита права для текстов ошибок и журнала.
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::ModeAllowed`

```cpp
constexpr bool ModeAllowed(uint32_t modes, uint32_t mode) noexcept {
```

- **What:** работает ли плагин с маской `modes` в режиме хоста `mode`.
- **Low-level:** чистая битовая проверка, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::ModeName`

```cpp
constexpr std::string_view ModeName(uint32_t mode) noexcept {
```

- **What:** короткое имя одного бита режима для ошибок и журнала.
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::CheckEdition`

```cpp
constexpr EditionVerdict CheckEdition(uint32_t host_edition, bool plugin_has_edition, uint32_t plugin_edition) noexcept {
```

- **What:** сверить издание плагина с изданием хоста до выполнения кода.
- **Low-level:** чистое constexpr-сравнение, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::ManifestEditionMatch`

```cpp
constexpr bool ManifestEditionMatch(uint32_t edition_export, uint32_t manifest_edition) noexcept {
```

- **What:** экспорт DotaPluginEdition обязан повторять kManifest.edition.
- **Low-level:** чистое constexpr-сравнение, без вербов хоста.
- **Cost:** compile time only.
- **Thread:** compile time.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `fn::RestartName`

```cpp
constexpr std::string_view RestartName(RestartStrategy s) noexcept {
```

- **What:** короткое имя стратегии перезапуска для журнала и ошибок.
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::ManifestErrorName`

```cpp
constexpr std::string_view ManifestErrorName(ManifestError e) noexcept {
```

- **What:** текст кода проверки манифеста для ошибок и журнала.
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::CheckManifest`

```cpp
constexpr ManifestError CheckManifest(const Manifest &m) noexcept {
```

- **What:** проверить манифест плагина (имя, версия, биты прав, зависимости).
- **Low-level:** чистый constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::ManifestExportsMatch`

```cpp
constexpr bool ManifestExportsMatch(std::string_view name_export, std::string_view deps_export, const Manifest &m) noexcept {
```

- **What:** tie the raw pre-load exports (DotaPluginName/DotaPluginDeps, read by the host without executing code) to the single-source fn::Manifest: both strings must equal kManifest.name/deps, else the dep graph and the declared manifest silently diverge. Enforce with static_assert at the export site (see dota/coff_caps.hpp).
- **Low-level:** чистое constexpr-сравнение строк, без вербов хоста.
- **Cost:** compile time only.
- **Thread:** compile time.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `fn::ManifestOrderLinksMatch`

```cpp
constexpr bool ManifestOrderLinksMatch(std::string_view order_links_export, const Manifest &m) noexcept {
```

- **What:** tie the raw pre-load export (DotaPluginOrderLinks, read by the host without executing code) to the single-source fn::Manifest: the export text must equal kManifest.order_links, else the declared link order and the executed chain silently diverge. Enforce with static_assert at the export site, like ManifestExportsMatch for name/deps (a dllexport variable is not a constant expression, so compare the initializer literal).
- **Low-level:** чистое constexpr-сравнение строк, без вербов хоста.
- **Cost:** compile time only.
- **Thread:** compile time.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).