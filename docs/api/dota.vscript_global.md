# API: `sdk/include/dota/vscript_global.hpp`

## `dota::vscript::AxisAngleToQuaternion`

```cpp
inline Quaternion AxisAngleToQuaternion(Vec3 axis, AngleDeg angle) noexcept {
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
- **Since:** —

## `dota::vscript::AxisAngleToQuaternion`

```cpp
inline Quaternion AxisAngleToQuaternion(Vec3 axis, float angle_degrees) noexcept {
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
- **Since:** —

## `dota::vscript::RotateQuaternionByAxisAngle`

```cpp
inline Quaternion RotateQuaternionByAxisAngle(const Quaternion &orientation, Vec3 axis, AngleDeg angle) noexcept {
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
- **Since:** —

## `dota::vscript::RotateQuaternionByAxisAngle`

```cpp
inline Quaternion RotateQuaternionByAxisAngle(const Quaternion &orientation, Vec3 axis, float angle_degrees) noexcept {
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
- **Since:** —

## `dota::vscript::SplineVectors`

```cpp
inline Vec3 SplineVectors(Vec3 from, Vec3 to, float t) noexcept {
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
- **Since:** —

## `dota::vscript::SplineQuaternions`

```cpp
inline Quaternion SplineQuaternions(const Quaternion &from, const Quaternion &to, float t) noexcept {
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
- **Since:** —

## `dota::vscript::ExponentialDecay`

```cpp
inline float ExponentialDecay(float value, float scale, float exponent) noexcept {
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
- **Since:** —

## `dota::vscript::RotatePosition`

```cpp
inline Vec3 RotatePosition(Vec3 position, QAngle angles, Vec3 pivot) noexcept {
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
- **Since:** —

## `dota::vscript::RotateOrientation`

```cpp
inline QAngle RotateOrientation(QAngle orientation, QAngle rotation) noexcept {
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
- **Since:** —

## `dota::vscript::RotationDelta`

```cpp
inline QAngle RotationDelta(QAngle from, QAngle to) noexcept {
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
- **Since:** —

## `dota::vscript::RotationDeltaAsAngularVelocity`

```cpp
inline Vec3 RotationDeltaAsAngularVelocity(QAngle from, QAngle to) noexcept {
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
- **Since:** —

## `dota::vscript::VectorToAngles`

```cpp
inline QAngle VectorToAngles(Vec3 vector) noexcept {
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
- **Since:** —

## `dota::vscript::EntIndexToHScript`

```cpp
inline CEntity EntIndexToHScript(int32_t index) noexcept {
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
- **Since:** —

## `dota::vscript::IsValidEntity`

```cpp
inline bool IsValidEntity(CEntity entity) noexcept {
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
- **Since:** —

## `dota::vscript::GetPhysVelocity`

```cpp
inline Vec3 GetPhysVelocity(CEntity entity) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_vecAbsVelocity (server)
- **Since:** —

## `dota::vscript::CalcClosestPointOnEntityOBB`

```cpp
inline Vec3 CalcClosestPointOnEntityOBB(CEntity entity, Vec3 point) noexcept {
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
- **Since:** —

## `dota::vscript::CalcDistanceBetweenEntityOBB`

```cpp
inline Distance CalcDistanceBetweenEntityOBB(CEntity a, CEntity b) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::vscript::IsClient`

```cpp
inline constexpr bool IsClient() noexcept { return true; }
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
- **Since:** —

## `dota::vscript::IsServer`

```cpp
inline constexpr bool IsServer() noexcept { return false; }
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
- **Since:** —

## `dota::vscript::IsDedicatedServer`

```cpp
inline constexpr bool IsDedicatedServer() noexcept { return false; }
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
- **Since:** —

## `dota::vscript::PrintLinkedConsoleMessage`

```cpp
inline void PrintLinkedConsoleMessage(std::string_view message, std::string_view command) noexcept {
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
- **Since:** —

## `dota::vscript::DebugDrawBox`

```cpp
inline void DebugDrawBox(Vec3 origin, Vec3 mins, Vec3 maxs, int32_t r, int32_t g, int32_t b, int32_t a, Duration duration) noexcept {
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
- **Since:** —

## `dota::vscript::DebugDrawBox`

```cpp
inline void DebugDrawBox(Vec3 origin, Vec3 mins, Vec3 maxs, int32_t r, int32_t g, int32_t b, int32_t a, float duration_seconds) noexcept {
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
- **Since:** —

## `dota::vscript::DebugDrawBoxDirection`

```cpp
inline void DebugDrawBoxDirection(Vec3 center, Vec3 mins, Vec3 maxs, Vec3 forward, Vec3 rgb, float alpha, Duration duration) noexcept {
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
- **Since:** —

## `dota::vscript::DebugDrawBoxDirection`

```cpp
inline void DebugDrawBoxDirection(Vec3 center, Vec3 mins, Vec3 maxs, Vec3 forward, Vec3 rgb, float alpha, float duration_seconds) noexcept {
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
- **Since:** —

## `dota::vscript::DebugDrawText`

```cpp
inline void DebugDrawText(Vec3 origin, std::string_view text, bool view_check, Duration duration) noexcept {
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
- **Since:** —

## `dota::vscript::DebugDrawText`

```cpp
inline void DebugDrawText(Vec3 origin, std::string_view text, bool view_check, float duration_seconds) noexcept {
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
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).