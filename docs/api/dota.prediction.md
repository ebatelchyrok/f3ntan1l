# API: `sdk/include/dota/prediction.hpp`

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Source:** offline FieldId::m_vecAbsVelocity
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::Projectiles::deprecated`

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::Projectiles::deprecated`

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::Projectiles::deprecated`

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::Projectiles::CProjectile`

```cpp
public: constexpr explicit CProjectile(Handle h) noexcept : h_(h) {} constexpr explicit CProjectile(const TrackingProjectile &p) noexcept : h_{static_cast<uint64_t>(p.Id())} {} constexpr explicit CProjectile(const LinearProjectile &p) noexc
```

- **What:** What: оборачивает host handle_id снаряда в ручку для Live<T>/Now<T>.
- **Low-level:** Low-level: хранит Handle как есть; живость проверяется IsLive.
- **Cost:** Cost: нет вербов при конструировании; тривиальное копирование.
- **Thread:** Thread: любой; IsLive вызывать в игровом потоке в фазе чтения тика. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** любой; IsLive вызывать в игровом потоке в фазе чтения тика.
- **Price:** нет вербов при конструировании; тривиальное копирование.
- **Source:** —
- **Since:** build 11300839

## `dota::Projectiles::HandleId`

```cpp
constexpr uint32_t HandleId() const noexcept {
```

- **What:** What: сырой host handle_id, лежащий в основе ручки.
- **Low-level:** Low-level: реинтерпретация бит stored Handle; совпадает с TrackingProjectile::Id.
- **Cost:** Cost: нет; чистое чтение поля.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; чистое чтение поля.
- **Source:** —
- **Since:** build 11300839

## `dota::Projectiles::IsValid`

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
- **Since:** build 11300839

## `dota::Projectiles::IsLive`

```cpp
bool IsLive() const noexcept {
```

- **What:** What: жив ли снаряд прямо сейчас (есть в живом сторе трекинга/линеек).
- **Low-level:** Low-level: presence-скан Projectiles::TrackingInto/LinearInto по
- **Cost:** Cost: до 256 чтений Abi без аллокаций; холодный путь (проверка при Now).
- **Thread:** Thread: игровой поток в фазе чтения тика. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** до 256 чтений Abi без аллокаций; холодный путь (проверка при Now).
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::IsValid`

```cpp
constexpr bool IsValid() const noexcept {
```

- **What:** What: есть ли у записи реальный атакующий или цель.
- **Low-level:** Low-level: Handle::IsValid по raw_.source/raw_.target.
- **Cost:** Cost: нет; чистое чтение полей.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; чистое чтение полей.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::Source`

```cpp
CNPC Source() const noexcept { return CNPC(raw_.source); }
```

- **What:** What: атакующий юнит как ручка CNPC.
- **Low-level:** Low-level: обёртка над stored Handle; вербов нет.
- **Cost:** Cost: нет; чистое чтение поля.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; чистое чтение поля.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::Target`

```cpp
CNPC Target() const noexcept { return CNPC(raw_.target); }
```

- **What:** What: цель атаки как ручка CNPC.
- **Low-level:** Low-level: обёртка над stored Handle; вербов нет.
- **Cost:** Cost: нет; чистое чтение поля.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; чистое чтение поля.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::StartTime`

```cpp
constexpr float StartTime() const noexcept { return raw_.start_time; }
```

- **What:** What: игровое время начала замаха.
- **Low-level:** Low-level: поле raw_.start_time из AttackEventAbi.
- **Cost:** Cost: нет; чистое чтение поля.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; чистое чтение поля.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::AttackPoint`

```cpp
constexpr Duration AttackPoint() const noexcept {
```

- **What:** What: длительность точки атаки до урона/вылета снаряда.
- **Low-level:** Low-level: поле raw_.attack_point из AttackEventAbi.
- **Cost:** Cost: нет; чистое чтение поля.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; чистое чтение поля.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::IsRanged`

```cpp
constexpr bool IsRanged() const noexcept { return raw_.is_ranged; }
```

- **What:** What: дальняя ли это атака (есть летящий снаряд).
- **Low-level:** Low-level: флаг raw_.is_ranged из AttackEventAbi.
- **Cost:** Cost: нет; чистое чтение поля.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; чистое чтение поля.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::IsCrit`

```cpp
constexpr bool IsCrit() const noexcept { return raw_.is_crit; }
```

- **What:** What: крит ли этот удар (для оценки урона).
- **Low-level:** Low-level: флаг raw_.is_crit из AttackEventAbi.
- **Cost:** Cost: нет; чистое чтение поля.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; чистое чтение поля.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::ProjectileSpeed`

```cpp
float ProjectileSpeed() const noexcept {
```

- **What:** What: скорость снаряда атаки; 0 для ближнего боя.
- **Low-level:** Low-level: dist/flight по позициям Abi либо ProjectileSpeed источника, иначе kDefaultRangedSpeed.
- **Cost:** Cost: до одного чтения CNPC-полей; без вербов.
- **Thread:** Thread: игровой поток в фазе чтения тика. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** до одного чтения CNPC-полей; без вербов.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::EstimatedDamage`

```cpp
Damage EstimatedDamage() const noexcept {
```

- **What:** What: оценка урона этого удара с учётом крита.
- **Low-level:** Low-level: поле raw_.damage либо EstimatedAttackDamageTo источника по цели.
- **Cost:** Cost: чтение CNPC-полей/трейтов; без вербов.
- **Thread:** Thread: игровой поток в фазе чтения тика. Thread level: Game
- **Unit:** Damage (тип возврата)
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** чтение CNPC-полей/трейтов; без вербов.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::LandingTime`

```cpp
float LandingTime() const noexcept {
```

- **What:** What: игровое время попадания удара/прилёта снаряда.
- **Low-level:** Low-level: raw_.impact_time либо start + point + dist/speed.
- **Cost:** Cost: чтение CNPC-полей при фолбэке дистанции; без вербов.
- **Thread:** Thread: игровой поток в фазе чтения тика. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** чтение CNPC-полей при фолбэке дистанции; без вербов.
- **Source:** —
- **Since:** build 11300839

## `dota::AttackRecord::RemainingTime`

```cpp
Duration RemainingTime() const noexcept {
```

- **What:** What: остаток времени до попадания; 0 если уже прилетело.
- **Low-level:** Low-level: LandingTime минус NowGameTime, кламп снизу нулём.
- **Cost:** Cost: один верб GameRules_GetGameTime; без аллокаций.
- **Thread:** Thread: игровой поток в фазе чтения тика. Thread level: Game
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** один верб GameRules_GetGameTime; без аллокаций.
- **Source:** —
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::AttackTracker::deprecated`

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
- **Since:** build 11300839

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
- **Since:** build 11300839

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
- **Since:** build 11300839

## `dota::AttackTracker::deprecated`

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
- **Since:** build 11300839

## `dota::AttackTracker::IncomingDamage`

```cpp
} namespace HealthPrediction { inline Damage IncomingDamage(const CNPC &target, Duration ahead) noexcept {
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
- **Since:** build 11300839

## `dota::AttackTracker::PredictHP`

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
- **Since:** build 11300839

## `dota::AttackTracker::CanLastHitAfterTowerHit`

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
- **Source:** offline FieldId::m_hTowerAttackTarget
- **Since:** build 11300839

## `dota::AttackTracker::UnitsTargetingInto`

```cpp
} namespace Aggro { inline size_t UnitsTargetingInto(const CNPC &unit, std::span<CNPC> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hTowerAttackTarget
- **Since:** build 11300839

## `dota::AttackTracker::UnitsTargetingStream`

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
- **Since:** build 11300839

## `dota::AttackTracker::deprecated`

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
- **Since:** build 11300839

## `dota::AttackTracker::IsTargetedByTower`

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
- **Since:** build 11300839

## `dota::AttackTracker::TriggerCreepAggro`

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
- **Since:** build 11300839

## `dota::AttackTracker::DropTowerAggro`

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
- **Since:** build 11300839

## `dota::AttackTracker::DropCreepAggro`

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
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).