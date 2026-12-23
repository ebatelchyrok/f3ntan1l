# API: `sdk/include/dota/vscript_global.hpp`

## `dota::vscript::IsServer`

```cpp
inline constexpr bool IsServer() noexcept { return false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::vscript::IsDedicatedServer`

```cpp
inline constexpr bool IsDedicatedServer() noexcept { return false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::vscript::PrintLinkedConsoleMessage`

```cpp
inline void PrintLinkedConsoleMessage(std::string_view message, std::string_view command) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::vscript::DebugDrawBox`

```cpp
inline void DebugDrawBox(Vec3 origin, Vec3 mins, Vec3 maxs, int32_t r, int32_t g, int32_t b, int32_t a, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::vscript::DebugDrawBox`

```cpp
inline void DebugDrawBox(Vec3 origin, Vec3 mins, Vec3 maxs, int32_t r, int32_t g, int32_t b, int32_t a, float duration_seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::vscript::DebugDrawBoxDirection`

```cpp
inline void DebugDrawBoxDirection(Vec3 center, Vec3 mins, Vec3 maxs, Vec3 forward, Vec3 rgb, float alpha, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::vscript::DebugDrawBoxDirection`

```cpp
inline void DebugDrawBoxDirection(Vec3 center, Vec3 mins, Vec3 maxs, Vec3 forward, Vec3 rgb, float alpha, float duration_seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::vscript::DebugDrawText`

```cpp
inline void DebugDrawText(Vec3 origin, std::string_view text, bool view_check, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::vscript::DebugDrawText`

```cpp
inline void DebugDrawText(Vec3 origin, std::string_view text, bool view_check, float duration_seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*