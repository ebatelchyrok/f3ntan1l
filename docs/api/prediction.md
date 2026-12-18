# API: `sdk/include/dota/prediction.hpp`

## `dota::LinearProjectile::Raw`

```cpp
constexpr const LinearProjectileEventAbi &Raw() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::HandleId`

```cpp
constexpr uint32_t HandleId() const noexcept { return raw_.handle_id; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::Source`

```cpp
CNPC Source() const noexcept { return CNPC(raw_.source); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::Ability`

```cpp
CAbility Ability() const noexcept { return CAbility(raw_.ability); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::Origin`

```cpp
constexpr Vector Origin() const noexcept { return raw_.origin; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::Velocity`

```cpp
constexpr Vector Velocity() const noexcept { return raw_.velocity; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::Speed`

```cpp
float Speed() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::MaxDist`

```cpp
constexpr Distance MaxDist() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::FoWRadius`

```cpp
constexpr Distance FoWRadius() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::LinearProjectile::EndPos`

```cpp
Vector EndPos() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::TrackingInto`

```cpp
inline size_t TrackingInto(std::span<TrackingProjectile> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::TrackingStream`

```cpp
inline fn::Vec<TrackingProjectile, 128> TrackingStream() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::deprecated`

```cpp
[[deprecated( )]] inline std::span<const TrackingProjectile> Tracking() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::LinearInto`

```cpp
inline size_t LinearInto(std::span<LinearProjectile> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::LinearStream`

```cpp
inline fn::Vec<LinearProjectile, 128> LinearStream() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::deprecated`

```cpp
[[deprecated( )]] inline std::span<const LinearProjectile> Linear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::IncomingToInto`

```cpp
inline size_t IncomingToInto(CEntity target, std::span<TrackingProjectile> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::IncomingToStream`

```cpp
inline fn::Vec<TrackingProjectile, 64> IncomingToStream(CEntity target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::deprecated`

```cpp
[[deprecated( )]] inline std::span<const TrackingProjectile> IncomingTo(CEntity target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::HasIncomingDisableOrNuke`

```cpp
inline bool HasIncomingDisableOrNuke(CEntity target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::AttackRecord`

```cpp
constexpr AttackRecord(const AttackEventAbi &abi) noexcept : raw_(abi) {} constexpr const AttackEventAbi &Raw() const noexcept { return raw_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::Source`

```cpp
CNPC Source() const noexcept { return CNPC(raw_.source); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::Target`

```cpp
CNPC Target() const noexcept { return CNPC(raw_.target); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::StartTime`

```cpp
constexpr float StartTime() const noexcept { return raw_.start_time; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::AttackPoint`

```cpp
constexpr Duration AttackPoint() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::IsRanged`

```cpp
constexpr bool IsRanged() const noexcept { return raw_.is_ranged; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::IsCrit`

```cpp
constexpr bool IsCrit() const noexcept { return raw_.is_crit; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::ProjectileSpeed`

```cpp
float ProjectileSpeed() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::EstimatedDamage`

```cpp
Damage EstimatedDamage() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::LandingTime`

```cpp
float LandingTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Projectiles::RemainingTime`

```cpp
Duration RemainingTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::ActiveAttacksInto`

```cpp
inline size_t ActiveAttacksInto(std::span<AttackRecord> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::ActiveAttacksStream`

```cpp
inline fn::Vec<AttackRecord, 128> ActiveAttacksStream() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::deprecated`

```cpp
[[deprecated( )]] inline std::span<const AttackRecord> ActiveAttacks() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::IncomingAttacksOnInto`

```cpp
inline size_t IncomingAttacksOnInto(CEntity target, std::span<AttackRecord> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::IncomingAttacksOnStream`

```cpp
inline fn::Vec<AttackRecord, 64> IncomingAttacksOnStream(CEntity target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::deprecated`

```cpp
[[deprecated( )]] inline std::span<const AttackRecord> IncomingAttacksOn(CEntity target) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::IncomingDamage`

```cpp
} namespace HealthPrediction { inline Damage IncomingDamage(const CNPC &target, Duration ahead) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::PredictHP`

```cpp
inline float PredictHP(const CNPC &target, Duration ahead) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::CanLastHitAfterTowerHit`

```cpp
inline bool CanLastHitAfterTowerHit(const CNPC &attacker, const CNPC &creep) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::UnitsTargetingInto`

```cpp
} namespace Aggro { inline size_t UnitsTargetingInto(const CNPC &unit, std::span<CNPC> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::UnitsTargetingStream`

```cpp
inline UnitStream<CNPC, 64> UnitsTargetingStream(const CNPC &unit) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::deprecated`

```cpp
[[deprecated( )]] inline std::span<const CNPC> UnitsTargeting(const CNPC &unit) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::IsTargetedByTower`

```cpp
inline bool IsTargetedByTower(const CNPC &unit) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::TriggerCreepAggro`

```cpp
inline bool TriggerCreepAggro(const CNPC &me, const CNPC &enemy_hero) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::DropTowerAggro`

```cpp
inline bool DropTowerAggro(const CNPC &me, const CNPC &allied_unit) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AttackTracker::DropCreepAggro`

```cpp
inline bool DropCreepAggro(const CNPC &me, const CNPC &allied_creep) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
