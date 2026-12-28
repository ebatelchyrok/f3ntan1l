# API: `sdk/include/dota/monitors.hpp`

## `dota::monitors::CCamp::Tier`

```cpp
constexpr Enum::CampTier Tier() const noexcept { return static_cast<Enum::CampTier>(tier); }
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

## `dota::monitors::CCamp::IsSmall`

```cpp
constexpr bool IsSmall() const noexcept { return Tier() == Enum::CampTier::Small; }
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

## `dota::monitors::CCamp::IsMedium`

```cpp
constexpr bool IsMedium() const noexcept { return Tier() == Enum::CampTier::Medium; }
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

## `dota::monitors::CCamp::IsLarge`

```cpp
constexpr bool IsLarge() const noexcept { return Tier() == Enum::CampTier::Large; }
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

## `dota::monitors::CCamp::IsAncient`

```cpp
constexpr bool IsAncient() const noexcept { return Tier() == Enum::CampTier::Ancient; }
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

## `dota::monitors::CCamp::DistanceTo`

```cpp
Distance DistanceTo(Vector pt) const noexcept { return Distance{pos.Dist2D(pt)}; }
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

## `dota::monitors::CCamp::DistanceTo`

```cpp
Distance DistanceTo(CEntity ent) const noexcept {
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

## `dota::monitors::TeleportInfo::Remaining`

```cpp
float Remaining() const noexcept {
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

## `dota::monitors::GetRoshanStatus`

```cpp
inline RoshanStatus GetRoshanStatus() noexcept {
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

## `dota::monitors::GetActiveTeleportsInto`

```cpp
inline size_t GetActiveTeleportsInto(std::span<TeleportInfo> out) noexcept {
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

## `dota::monitors::GetActiveTeleportsStream`

```cpp
inline fn::Vec<TeleportInfo, 16> GetActiveTeleportsStream() noexcept {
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

## `dota::monitors::GetActiveTeleports`

```cpp
[[deprecated( )]] inline std::span<const TeleportInfo> GetActiveTeleports() noexcept {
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

## `dota::monitors::GetNeutralCampsInto`

```cpp
inline size_t GetNeutralCampsInto(std::span<CCamp> out) noexcept {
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

## `dota::monitors::GetNeutralCampsStream`

```cpp
inline fn::Vec<CCamp, 32> GetNeutralCampsStream() noexcept {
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

## `dota::monitors::GetNeutralCamps`

```cpp
[[deprecated( )]] inline std::span<const CCamp> GetNeutralCamps() noexcept {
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

## `dota::particles::Hash`

```cpp
inline constexpr Hash32 kDragSelectedRing = Hash();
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

## `dota::trackers::ActiveParticlesInto`

```cpp
inline size_t ActiveParticlesInto(std::span<TrackedParticleAbi> out) noexcept {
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

## `dota::trackers::ActiveParticlesStream`

```cpp
inline fn::Vec<TrackedParticleAbi, 128> ActiveParticlesStream() noexcept {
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

## `dota::trackers::ActiveParticles`

```cpp
[[deprecated( )]] inline std::span<const TrackedParticleAbi> ActiveParticles() noexcept {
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

## `dota::trackers::FindParticle`

```cpp
inline fn::Option<TrackedParticleAbi> FindParticle(int32_t index) noexcept {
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

## `dota::trackers::FindParticlesForInto`

```cpp
inline size_t FindParticlesForInto(CEntity ent, std::span<TrackedParticleAbi> out) noexcept {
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

## `dota::trackers::FindParticlesForStream`

```cpp
inline fn::Vec<TrackedParticleAbi, 64> FindParticlesForStream(CEntity ent) noexcept {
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

## `dota::trackers::FindParticlesFor`

```cpp
[[deprecated( )]] inline std::span<const TrackedParticleAbi> FindParticlesFor(CEntity ent) noexcept {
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

## `dota::trackers::FindByNameHashInto`

```cpp
inline size_t FindByNameHashInto(Hash32 name_hash, std::span<TrackedParticleAbi> out) noexcept {
```

- **What:** все активные частицы с данным хешем имени в caller-буфер.
- **Low-level:** ActiveParticlesInto + сравнение name_hash, без вербов сверх чтения.
- **Cost:** O(активных частиц), без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(активных частиц), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::trackers::FindByNameHashStream`

```cpp
inline fn::Vec<TrackedParticleAbi, 128> FindByNameHashStream(Hash32 name_hash) noexcept {
```

- **What:** все активные частицы с данным хешем имени (value-вариант).
- **Low-level:** FindByNameHashInto в caller-owned Vec, без вербов сверх чтения.
- **Cost:** одна копия на частицу, без блокировок.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — одна копия на частицу, без блокировок.
- **Source:** —
- **Since:** —

## `dota::trackers::LastDamage`

```cpp
inline fn::Option<DamageEventAbi> LastDamage(CEntity target) noexcept {
```

- **What:** последнее атрибутированное событие урона по цели (attacker, inflictor, damage, damagebits из entity_hurt).
- **Low-level:** Trackers_GetLastDamage, один верб на вызов.
- **Cost:** один верб; хост линейно просматривает историю урона (<= 512 записей) под мьютексом.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб; хост линейно просматривает историю урона (<= 512 записей) под мьютексом.
- **Source:** —
- **Since:** —

## `dota::trackers::UnitAnimation`

```cpp
inline fn::Option<UnitAnimationStateAbi> UnitAnimation(CEntity unit) noexcept {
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

## `dota::trackers::IsAnimating`

```cpp
inline bool IsAnimating(CEntity unit) noexcept {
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