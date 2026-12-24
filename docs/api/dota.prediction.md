# API: `sdk/include/dota/prediction.hpp`

## `dota::TrackingProjectile::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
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

## `dota::TrackingProjectile::Id`

```cpp
constexpr uint32_t Id() const noexcept { return raw_.handle_id; }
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

## `dota::TrackingProjectile::Source`

```cpp
CNPC Source() const noexcept { return CNPC(raw_.source); }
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

## `dota::TrackingProjectile::Target`

```cpp
CNPC Target() const noexcept { return CNPC(raw_.target); }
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

## `dota::TrackingProjectile::Ability`

```cpp
CAbility Ability() const noexcept { return CAbility(raw_.ability); }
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

## `dota::TrackingProjectile::Pos`

```cpp
constexpr Vector Pos() const noexcept { return raw_.pos; }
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

## `dota::TrackingProjectile::TargetPos`

```cpp
constexpr Vector TargetPos() const noexcept { return raw_.target_pos; }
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

## `dota::TrackingProjectile::Speed`

```cpp
constexpr float Speed() const noexcept { return raw_.speed; }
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

## `dota::TrackingProjectile::IsAttack`

```cpp
constexpr bool IsAttack() const noexcept { return raw_.is_attack; }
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

## `dota::TrackingProjectile::IsDodgeable`

```cpp
constexpr bool IsDodgeable() const noexcept { return raw_.dodgeable; }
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

## `dota::TrackingProjectile::IsEvaded`

```cpp
bool IsEvaded() const noexcept {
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

## `dota::TrackingProjectile::DistanceTo`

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

## `dota::TrackingProjectile::DistanceTo`

```cpp
Distance DistanceTo(Vector pos) const noexcept {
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

## `dota::TrackingProjectile::RemainingTime`

```cpp
Duration RemainingTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::TrackingProjectile::LaunchTime`

```cpp
float LaunchTime() const noexcept {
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

## `dota::TrackingProjectile::ImpactTime`

```cpp
float ImpactTime() const noexcept {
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

## `dota::TrackingProjectile::EstimatedDamage`

```cpp
Damage EstimatedDamage() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Damage
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** kv SpecialKey::Damage (scripts/npc/npc_abilities.txt + npc_items.txt)
- **Since:** —

## `dota::LinearProjectile::Raw`

```cpp
constexpr const LinearProjectileEventAbi &Raw() const noexcept {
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

## `dota::LinearProjectile::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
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

## `dota::LinearProjectile::HandleId`

```cpp
constexpr uint32_t HandleId() const noexcept { return raw_.handle_id; }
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

## `dota::LinearProjectile::Source`

```cpp
CNPC Source() const noexcept { return CNPC(raw_.source); }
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

## `dota::LinearProjectile::Ability`

```cpp
CAbility Ability() const noexcept { return CAbility(raw_.ability); }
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

## `dota::LinearProjectile::Origin`

```cpp
constexpr Vector Origin() const noexcept { return raw_.origin; }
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

## `dota::LinearProjectile::Velocity`

```cpp
constexpr Vector Velocity() const noexcept { return raw_.velocity; }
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

## `dota::LinearProjectile::Speed`

```cpp
float Speed() const noexcept {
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

## `dota::LinearProjectile::MaxDist`

```cpp
constexpr Distance MaxDist() const noexcept {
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

## `dota::LinearProjectile::FoWRadius`

```cpp
constexpr Distance FoWRadius() const noexcept {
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

## `dota::LinearProjectile::EndPos`

```cpp
Vector EndPos() const noexcept {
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

## `dota::Projectiles::TrackingInto`

```cpp
inline size_t TrackingInto(std::span<TrackingProjectile> out) noexcept {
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

## `dota::Projectiles::TrackingStream`

```cpp
inline fn::Vec<TrackingProjectile, 128> TrackingStream() noexcept {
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

## `dota::Projectiles::Tracking`

```cpp
[[deprecated( )]] inline std::span<const TrackingProjectile> Tracking() noexcept {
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

## `dota::Projectiles::LinearInto`

```cpp
inline size_t LinearInto(std::span<LinearProjectile> out) noexcept {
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

## `dota::Projectiles::LinearStream`

```cpp
inline fn::Vec<LinearProjectile, 128> LinearStream() noexcept {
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

## `dota::Projectiles::Linear`

```cpp
[[deprecated( )]] inline std::span<const LinearProjectile> Linear() noexcept {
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

## `dota::Projectiles::IncomingToInto`

```cpp
inline size_t IncomingToInto(CEntity target, std::span<TrackingProjectile> out) noexcept {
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

## `dota::Projectiles::IncomingToStream`

```cpp
inline fn::Vec<TrackingProjectile, 64> IncomingToStream(CEntity target) noexcept {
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

## `dota::Projectiles::IncomingTo`

```cpp
[[deprecated( )]] inline std::span<const TrackingProjectile> IncomingTo(CEntity target) noexcept {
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

## `dota::Projectiles::HasIncomingDisableOrNuke`

```cpp
inline bool HasIncomingDisableOrNuke(CEntity target) noexcept {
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

## `dota::CProjectile::HandleId`

```cpp
constexpr uint32_t HandleId() const noexcept {
```

- **What:** What: сырой host handle_id, лежащий в основе ручки.
- **Low-level:** Low-level: реинтерпретация бит stored Handle; совпадает с TrackingProjectile::Id.
- **Cost:** нет; чистое чтение поля.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; чистое чтение поля.
- **Source:** —
- **Since:** —

## `dota::CProjectile::IsValid`

```cpp
constexpr bool IsValid() const noexcept { return h_.IsValid(); }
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

## `dota::CProjectile::IsLive`

```cpp
bool IsLive() const noexcept {
```

- **What:** What: жив ли снаряд прямо сейчас (есть в живом сторе трекинга/линеек).
- **Low-level:** Low-level: presence-скан Projectiles::TrackingInto/LinearInto по
- **Cost:** до 256 чтений Abi без аллокаций; холодный путь (проверка при Now).
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — до 256 чтений Abi без аллокаций; холодный путь (проверка при Now).
- **Source:** —
- **Since:** —

## `dota::AttackRecord::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
```

- **What:** What: есть ли у записи реальный атакующий или цель.
- **Low-level:** Low-level: Handle::IsValid по raw_.source/raw_.target.
- **Cost:** нет; чистое чтение полей.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; чистое чтение полей.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::Source`

```cpp
CNPC Source() const noexcept { return CNPC(raw_.source); }
```

- **What:** What: атакующий юнит как ручка CNPC.
- **Low-level:** Low-level: обёртка над stored Handle; вербов нет.
- **Cost:** нет; чистое чтение поля.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; чистое чтение поля.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::Target`

```cpp
CNPC Target() const noexcept { return CNPC(raw_.target); }
```

- **What:** What: цель атаки как ручка CNPC.
- **Low-level:** Low-level: обёртка над stored Handle; вербов нет.
- **Cost:** нет; чистое чтение поля.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; чистое чтение поля.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::StartTime`

```cpp
constexpr float StartTime() const noexcept { return raw_.start_time; }
```

- **What:** What: игровое время начала замаха.
- **Low-level:** Low-level: поле raw_.start_time из AttackEventAbi.
- **Cost:** нет; чистое чтение поля.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; чистое чтение поля.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::AttackPoint`

```cpp
constexpr Duration AttackPoint() const noexcept {
```

- **What:** What: длительность точки атаки до урона/вылета снаряда.
- **Low-level:** Low-level: поле raw_.attack_point из AttackEventAbi.
- **Cost:** нет; чистое чтение поля.
- **Thread:** любой.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; чистое чтение поля.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::IsRanged`

```cpp
constexpr bool IsRanged() const noexcept { return raw_.is_ranged; }
```

- **What:** What: дальняя ли это атака (есть летящий снаряд).
- **Low-level:** Low-level: флаг raw_.is_ranged из AttackEventAbi.
- **Cost:** нет; чистое чтение поля.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; чистое чтение поля.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::IsCrit`

```cpp
constexpr bool IsCrit() const noexcept { return raw_.is_crit; }
```

- **What:** What: крит ли этот удар (для оценки урона).
- **Low-level:** Low-level: флаг raw_.is_crit из AttackEventAbi.
- **Cost:** нет; чистое чтение поля.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; чистое чтение поля.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::ProjectileSpeed`

```cpp
float ProjectileSpeed() const noexcept {
```

- **What:** What: скорость снаряда атаки; 0 для ближнего боя.
- **Low-level:** Low-level: dist/flight по позициям Abi либо ProjectileSpeed источника, иначе kDefaultRangedSpeed.
- **Cost:** до одного чтения CNPC-полей; без вербов.
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — до одного чтения CNPC-полей; без вербов.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::EstimatedDamage`

```cpp
Damage EstimatedDamage() const noexcept {
```

- **What:** What: оценка урона этого удара с учётом крита.
- **Low-level:** Low-level: поле raw_.damage либо EstimatedAttackDamageTo источника по цели.
- **Cost:** чтение CNPC-полей/трейтов; без вербов.
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** Damage (тип возврата)
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — чтение CNPC-полей/трейтов; без вербов.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::LandingTime`

```cpp
float LandingTime() const noexcept {
```

- **What:** What: игровое время попадания удара/прилёта снаряда.
- **Low-level:** Low-level: raw_.impact_time либо start + point + dist/speed.
- **Cost:** чтение CNPC-полей при фолбэке дистанции; без вербов.
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — чтение CNPC-полей при фолбэке дистанции; без вербов.
- **Source:** —
- **Since:** —

## `dota::AttackRecord::RemainingTime`

```cpp
Duration RemainingTime() const noexcept {
```

- **What:** What: остаток времени до попадания; 0 если уже прилетело.
- **Low-level:** Low-level: LandingTime минус NowGameTime, кламп снизу нулём.
- **Cost:** один верб GameRules_GetGameTime; без аллокаций.
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — один верб GameRules_GetGameTime; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::AttackTracker::ActiveAttacksInto`

```cpp
inline size_t ActiveAttacksInto(std::span<AttackRecord> out) noexcept {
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

## `dota::AttackTracker::ActiveAttacksStream`

```cpp
inline fn::Vec<AttackRecord, 128> ActiveAttacksStream() noexcept {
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

## `dota::AttackTracker::ActiveAttacks`

```cpp
[[deprecated( )]] inline std::span<const AttackRecord> ActiveAttacks() noexcept {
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

## `dota::AttackTracker::IncomingAttacksOnInto`

```cpp
inline size_t IncomingAttacksOnInto(CEntity target, std::span<AttackRecord> out) noexcept {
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

## `dota::AttackTracker::IncomingAttacksOnStream`

```cpp
inline fn::Vec<AttackRecord, 64> IncomingAttacksOnStream(CEntity target) noexcept {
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

## `dota::AttackTracker::IncomingAttacksOn`

```cpp
[[deprecated( )]] inline std::span<const AttackRecord> IncomingAttacksOn(CEntity target) noexcept {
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

## `dota::HealthPrediction::IncomingDamage`

```cpp
inline Damage IncomingDamage(const CNPC &target, Duration ahead) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Damage (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::HealthPrediction::PredictHP`

```cpp
inline float PredictHP(const CNPC &target, Duration ahead) noexcept {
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

## `dota::HealthPrediction::CanLastHitAfterTowerHit`

```cpp
inline bool CanLastHitAfterTowerHit(const CNPC &attacker, const CNPC &creep) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hTowerAttackTarget (server)
- **Since:** —

## `dota::Aggro::UnitsTargetingInto`

```cpp
inline size_t UnitsTargetingInto(const CNPC &unit, std::span<CNPC> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hTowerAttackTarget (server)
- **Since:** —

## `dota::Aggro::UnitsTargetingStream`

```cpp
inline UnitStream<CNPC, 64> UnitsTargetingStream(const CNPC &unit) noexcept {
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

## `dota::Aggro::UnitsTargeting`

```cpp
[[deprecated( )]] inline std::span<const CNPC> UnitsTargeting(const CNPC &unit) noexcept {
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

## `dota::Aggro::IsTargetedByTower`

```cpp
inline bool IsTargetedByTower(const CNPC &unit) noexcept {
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

## `dota::Aggro::TriggerCreepAggro`

```cpp
inline bool TriggerCreepAggro(const CNPC &me, const CNPC &enemy_hero) noexcept {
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

## `dota::Aggro::DropTowerAggro`

```cpp
inline bool DropTowerAggro(const CNPC &me, const CNPC &allied_unit) noexcept {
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

## `dota::Aggro::DropCreepAggro`

```cpp
inline bool DropCreepAggro(const CNPC &me, const CNPC &allied_creep) noexcept {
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
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).