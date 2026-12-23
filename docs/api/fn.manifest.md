# API: `sdk/include/fn/manifest.hpp`

## `fn::caps::CapName`

```cpp
constexpr std::string_view CapName(uint64_t cap) noexcept {
```

- **What:** What: короткое имя одного бита права для текстов ошибок и журнала.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::caps::ModeAllowed`

```cpp
constexpr bool ModeAllowed(uint32_t modes, uint32_t mode) noexcept {
```

- **What:** What: работает ли плагин с маской `modes` в режиме хоста `mode`.
- **Low-level:** Low-level: чистая битовая проверка, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::caps::ModeName`

```cpp
constexpr std::string_view ModeName(uint32_t mode) noexcept {
```

- **What:** What: короткое имя одного бита режима для ошибок и журнала.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::caps::RestartName`

```cpp
constexpr std::string_view RestartName(RestartStrategy s) noexcept {
```

- **What:** What: короткое имя стратегии перезапуска для журнала и ошибок.
- **Low-level:** Low-level: чистый constexpr, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::caps::ManifestErrorName`

```cpp
constexpr std::string_view ManifestErrorName(ManifestError e) noexcept {
```

- **What:** What: текст кода проверки манифеста для ошибок и журнала.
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