# API: `sdk/include/dota/vscript_global.hpp`

## `dota::vscript::IsServer`

```cpp
inline constexpr bool IsServer() noexcept { return false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::vscript::IsDedicatedServer`

```cpp
inline constexpr bool IsDedicatedServer() noexcept { return false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::vscript::PrintLinkedConsoleMessage`

```cpp
inline void PrintLinkedConsoleMessage(std::string_view message, std::string_view command) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::vscript::DebugDrawBox`

```cpp
inline void DebugDrawBox(Vec3 origin, Vec3 mins, Vec3 maxs, int32_t r, int32_t g, int32_t b, int32_t a, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::vscript::DebugDrawBox`

```cpp
inline void DebugDrawBox(Vec3 origin, Vec3 mins, Vec3 maxs, int32_t r, int32_t g, int32_t b, int32_t a, float duration_seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::vscript::DebugDrawBoxDirection`

```cpp
inline void DebugDrawBoxDirection(Vec3 center, Vec3 mins, Vec3 maxs, Vec3 forward, Vec3 rgb, float alpha, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::vscript::DebugDrawBoxDirection`

```cpp
inline void DebugDrawBoxDirection(Vec3 center, Vec3 mins, Vec3 maxs, Vec3 forward, Vec3 rgb, float alpha, float duration_seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::vscript::DebugDrawText`

```cpp
inline void DebugDrawText(Vec3 origin, std::string_view text, bool view_check, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::vscript::DebugDrawText`

```cpp
inline void DebugDrawText(Vec3 origin, std::string_view text, bool view_check, float duration_seconds) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
