# API: `sdk/include/fn/clock.hpp`

## `fn::Tick::ToDuration`

```cpp
constexpr Duration ToDuration() const noexcept {
```

- **What:** What: тик в длительность через частоту тика хоста (30 тиков/с).
- **Low-level:** Low-level: чистое constexpr-умножение, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::Tick::FromDuration`

```cpp
static constexpr Tick FromDuration(Duration d) noexcept {
```

- **What:** What: длительность в тик с округлением до ближайшего (RoundToTicks).
- **Low-level:** Low-level: чистое constexpr-умножение, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::GameTime::FromSeconds`

```cpp
static constexpr GameTime FromSeconds(float seconds) noexcept {
```

- **What:** What: точка из секунд матча (чтение GameRules_GetGameTime на стороне хоста).
- **Low-level:** Low-level: тонкая обёртка, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::GameTime::ToTick`

```cpp
constexpr Tick ToTick() const noexcept {
```

- **What:** What: точка в номер тика через частоту тика хоста (округление RoundToTicks).
- **Low-level:** Low-level: чистое constexpr-умножение, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::GameTime::FromTick`

```cpp
static constexpr GameTime FromTick(Tick t) noexcept {
```

- **What:** What: номер тика в точку матча (тик k = k/30 с).
- **Low-level:** Low-level: чистое constexpr-деление, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::EngineTime::FromSeconds`

```cpp
static constexpr EngineTime FromSeconds(float seconds) noexcept {
```

- **What:** What: точка из секунд движка (чтение Clock_GetEngineTime на стороне хоста).
- **Low-level:** Low-level: тонкая обёртка, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::WallTime::FromSeconds`

```cpp
static constexpr WallTime FromSeconds(double seconds) noexcept {
```

- **What:** What: точка из секунд монотонных часов ОС (чтение NanoTime на стороне хоста).
- **Low-level:** Low-level: тонкая обёртка, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any (обычно поток профайлера/логов); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).