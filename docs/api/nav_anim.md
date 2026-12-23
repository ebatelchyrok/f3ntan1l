# API: `sdk/include/dota/nav_anim.hpp`

## `dota::nav::AddCircleBlocker`

```cpp
inline ObstacleHandle AddCircleBlocker(Vector center, float radius, float duration_sec) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::AddCircleBlocker`

```cpp
inline ObstacleHandle AddCircleBlocker(Vector center, Distance radius, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::AddSegmentBlocker`

```cpp
inline ObstacleHandle AddSegmentBlocker(Vector p1, Vector p2, float thickness, float duration_sec) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::AddSegmentBlocker`

```cpp
inline ObstacleHandle AddSegmentBlocker(Vector p1, Vector p2, Distance thickness, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::AddDangerZone`

```cpp
inline ObstacleHandle AddDangerZone( const gfx::WorldPolygon& poly, float traversal_cost_multiplier, float duration_sec) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::AddDangerZone`

```cpp
inline ObstacleHandle AddDangerZone( const gfx::WorldPolygon& poly, float traversal_cost_multiplier, Duration duration) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::RemoveObstacle`

```cpp
inline void RemoveObstacle(ObstacleHandle h) noexcept {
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

## `dota::nav::ScopedObstacle::Release`

```cpp
constexpr ObstacleHandle Release() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::ScopedObstacle::Handle`

```cpp
constexpr ObstacleHandle Handle() const noexcept { return handle_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::FindSafePath`

```cpp
inline std::span<const Vector> FindSafePath(CNPC mover, Vector goal, bool ignore_trees = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::AttachmentName`

```cpp
constexpr std::string_view AttachmentName(Attachment attach) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::EmulateAttachment`

```cpp
inline Vector EmulateAttachment( CNPC unit, std::string_view attach_name, Enum::GameActivity activity, float cycle_0_to_1, int32_t variant = 0) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::nav::EmulateAttachment`

```cpp
inline Vector EmulateAttachment( CNPC unit, Attachment attach, Enum::GameActivity activity, float cycle_0_to_1, int32_t variant = 0) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*