# API: `sdk/include/dota/core_entities.hpp`

## `dota::CAbilityBase::CanCastAtPos`

```cpp
bool CanCastAtPos(WorldPos pos, Distance buffer) const noexcept {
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

## `dota::CAbilityBase::CanCastOnUnit`

```cpp
bool CanCastOnUnit(const CNPC &target, Distance buffer) const noexcept {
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

## `dota::CAbilityBase::CastAtPredictedImpl`

```cpp
bool CastAtPredictedImpl(const CNPC &target, Enum::OrderPriority prio, bool queue) const noexcept {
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

## `dota::CAbilityBase::h_`

```cpp
constexpr explicit CAbilityBase(Handle h = {}) noexcept : h_(h) {} constexpr Handle Id() const noexcept { return h_; }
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

## `dota::CAbilityBase::RawAbility`

```cpp
CAbility RawAbility() const noexcept { return CAbility(h_); }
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

## `dota::CAbilityBase::Behavior`

```cpp
Enum::AbilityBehavior Behavior() const noexcept {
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

## `dota::CAbilityBase::HasBehavior`

```cpp
bool HasBehavior(Enum::AbilityBehavior flag) const noexcept {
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

## `dota::CAbilityBase::Is`

```cpp
bool Is(AbilityId id) const noexcept { return RawAbility().Is(id); }
```

- **What:** What: identity check for generated ability wrappers
- **Low-level:** Low-level: same NameHash verb as CAbility::Is; no extra cost.
- **Cost:** Low-level: same NameHash verb as CAbility::Is; no extra cost. Cost: no allocation, no locks.
- **Thread:** Thread: any tick phase that may read entities.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** any tick phase that may read entities.
- **Price:** same NameHash verb as CAbility::Is; no extra cost.
- **Source:** —
- **Since:** build 11300839

## `dota::CAbilityBase::IsItem`

```cpp
bool IsItem(ItemId id) const noexcept { return RawAbility().IsItem(id); }
```

- **What:** What: identity check for generated item wrappers (items::Blink etc.
- **Low-level:** Low-level: same NameHash verb as CAbility::IsItem; no extra cost.
- **Cost:** Low-level: same NameHash verb as CAbility::IsItem; no extra cost. Cost: no allocation, no locks.
- **Thread:** Thread: any tick phase that may read entities.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** any tick phase that may read entities.
- **Price:** same NameHash verb as CAbility::IsItem; no extra cost.
- **Source:** —
- **Since:** build 11300839

## `dota::CAbilityBase::EffectiveDamage`

```cpp
Damage EffectiveDamage(const CNPC &target) const noexcept {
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

## `dota::CAbilityBase::EffectiveDisable`

```cpp
Duration EffectiveDisable(const CNPC &target) const noexcept {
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
- **Since:** build 11300839

## `dota::CAbilityBase::Level`

```cpp
int32_t Level() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::CAbilityBase::IsLearned`

```cpp
bool IsLearned() const noexcept { return Level() > 0; }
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

## `dota::CAbilityBase::IsReady`

```cpp
bool IsReady() const noexcept {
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

## `dota::CAbilityBase::IsCastable`

```cpp
bool IsCastable(float owner_mana = -1.0f) const noexcept {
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

## `dota::CAbilityBase::IsChannelling`

```cpp
bool IsChannelling() const noexcept {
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

## `dota::CAbilityBase::IsInAbilityPhase`

```cpp
bool IsInAbilityPhase() const noexcept {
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

## `dota::CAbilityBase::IsHidden`

```cpp
bool IsHidden() const noexcept {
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

## `dota::CAbilityBase::IsToggled`

```cpp
bool IsToggled() const noexcept {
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

## `dota::CAbilityBase::IsAutoCastEnabled`

```cpp
bool IsAutoCastEnabled() const noexcept {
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

## `dota::CAbilityBase::CanUpgrade`

```cpp
bool CanUpgrade() const noexcept {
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

## `dota::CAbilityBase::Upgrade`

```cpp
void Upgrade(bool queue = false) const noexcept {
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

## `dota::CAbilityBase::Cooldown`

```cpp
Duration Cooldown() const noexcept {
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
- **Since:** build 11300839

## `dota::CAbilityBase::WithScepter`

```cpp
UpgradedAbility WithScepter() const noexcept {
```

- **What:** What: upgrade view with the scepter gain applied to this ability handle.
- **Low-level:** Low-level: constructs UpgradedAbility from NameHash; no verbs.
- **Cost:** Cost: no allocation; constant data.
- **Thread:** Thread: any thread.
- **Unit:** float
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; constant data.
- **Source:** kv SpecialKey (npc_abilities.txt / npc_items.txt AbilitySpecial)
- **Since:** build 11300839

## `dota::CAbilityBase::WithShard`

```cpp
UpgradedAbility WithShard() const noexcept {
```

- **What:** What: upgrade view with the shard gain applied to this ability handle.
- **Low-level:** Low-level: constructs UpgradedAbility from NameHash; no verbs.
- **Cost:** Cost: no allocation; constant data.
- **Thread:** Thread: any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; constant data.
- **Source:** —
- **Since:** build 11300839

## `dota::CAbilityBase::Upgraded`

```cpp
bool Upgraded() const noexcept {
```

- **What:** What: whether the owner currently carries this ability's scepter/shard upgrade.
- **Low-level:** Low-level: UpgradedAbility::Upgraded over Ability_GetOwnerNPC and NPC_HasScepter/Shard verbs.
- **Cost:** Cost: up to three verbs, no allocation.
- **Thread:** Thread: any tick phase that may read entities.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** any tick phase that may read entities.
- **Price:** up to three verbs, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::CAbilityBase::CooldownTotal`

```cpp
Duration CooldownTotal() const noexcept {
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
- **Since:** build 11300839

## `dota::CAbilityBase::Charges`

```cpp
int32_t Charges() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::CAbilityBase::MaxCharges`

```cpp
int32_t MaxCharges() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::CAbilityBase::HasCharge`

```cpp
bool HasCharge() const noexcept {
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

## `dota::CAbilityBase::ManaCost`

```cpp
Mana ManaCost() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Mana (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::CAbilityBase::CastRange`

```cpp
Distance CastRange() const noexcept {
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

## `dota::CAbilityBase::CastPoint`

```cpp
Duration CastPoint() const noexcept {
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
- **Since:** build 11300839

## `dota::CAbilityBase::ChannelTime`

```cpp
Duration ChannelTime() const noexcept {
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
- **Since:** build 11300839

## `dota::CAbilityBase::Owner`

```cpp
CNPC Owner() const noexcept {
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

## `dota::CAbilityBase::Cast`

```cpp
void Cast(bool queue = false) const noexcept {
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

## `dota::CAbilityBase::Cast`

```cpp
void Cast(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbilityBase::Cast`

```cpp
void Cast(WorldPos pos, bool queue = false) const noexcept {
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

## `dota::CAbilityBase::Cast`

```cpp
void Cast(WorldPos pos, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbilityBase::Cast`

```cpp
void Cast(const CNPC &target, bool queue = false) const noexcept {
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

## `dota::CAbilityBase::Cast`

```cpp
void Cast(const CNPC &target, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbilityBase::CastSmart`

```cpp
bool CastSmart(const CNPC &target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast) const noexcept {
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

## `dota::CAbilityBase::Judge`

```cpp
CastReport Judge(const CNPC &caster) const noexcept {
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

## `dota::CAbilityBase::JudgeOn`

```cpp
CastReport JudgeOn(const CNPC &caster, const CNPC &target, Distance buffer = kDefaultCastBuffer) const noexcept {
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

## `dota::CAbilityBase::DealtTo`

```cpp
DamagePacket DealtTo(const CNPC &caster, const CNPC &target) const noexcept {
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

## `dota::CAbilityBase::WillKill`

```cpp
bool WillKill(const CNPC &caster, const CNPC &target) const noexcept {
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

## `dota::CAbilityBase::AoeRadius`

```cpp
float AoeRadius() const noexcept { return RawAbility().AoeRadius(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance
- **Thread level:** Game
- **Phase:** —
- **Price:** —
- **Source:** kv SpecialKey::Radius
- **Since:** build 11300839

## `dota::CAbilityBase::DamageTypeOf`

```cpp
Enum::DamageType DamageTypeOf() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** —
- **Source:** offline fields::DamageType
- **Since:** build 11300839

## `dota::CAbilityBase::TargetTeamOf`

```cpp
Enum::TargetTeam TargetTeamOf() const noexcept {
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

## `dota::CAbilityBase::RawSpellDamage`

```cpp
Damage RawSpellDamage() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Damage
- **Thread level:** Game
- **Phase:** —
- **Price:** —
- **Source:** kv SpecialKey::Damage
- **Since:** build 11300839

## `dota::CAbilityBase::Special`

```cpp
template <SpecialKey Key> SpecialType<Key> Special(int32_t lvl = -1) const noexcept {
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

## `dota::CAbilityBase::ReadSpecial`

```cpp
template <typename T> T ReadSpecial(SpecialKey key, int32_t lvl = -1) const noexcept {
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

## `dota::special::get`

```cpp
template <SpecialKey Key, typename ObjT> inline SpecialType<Key> get(const ObjT &obj, int32_t lvl = -1) noexcept {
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

## `dota::special::CanTrigger`

```cpp
bool CanTrigger() const noexcept { return IsCastable(); }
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

## `dota::special::Trigger`

```cpp
void Trigger(bool queue = false) const noexcept {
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

## `dota::special::Trigger`

```cpp
void Trigger(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CTargetedUnitAbility::CanCastOn`

```cpp
bool CanCastOn(const CNPC &target, Distance buffer = kDefaultCastBuffer) const noexcept {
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

## `dota::CTargetedUnitAbility::CastOn`

```cpp
void CastOn(const CNPC &target, bool queue = false) const noexcept {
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

## `dota::CTargetedUnitAbility::CastOn`

```cpp
void CastOn(const CNPC &target, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CTargetedPointAbility::CanCast`

```cpp
bool CanCast() const noexcept { return IsCastable(); }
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

## `dota::CTargetedPointAbility::CanCastAt`

```cpp
bool CanCastAt(WorldPos pos, Distance buffer = kDefaultCastBuffer) const noexcept {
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

## `dota::CTargetedPointAbility::CastAt`

```cpp
void CastAt(WorldPos pos, bool queue = false) const noexcept {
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

## `dota::CTargetedPointAbility::CastAt`

```cpp
void CastAt(WorldPos pos, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CTargetedPointAbility::CastAtPredicted`

```cpp
bool CastAtPredicted(const CNPC &target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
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

## `dota::CTargetedPointOrUnitAbility::CanCast`

```cpp
bool CanCast() const noexcept { return IsCastable(); }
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

## `dota::CTargetedPointOrUnitAbility::CanCastAt`

```cpp
bool CanCastAt(WorldPos pos, Distance buffer = kDefaultCastBuffer) const noexcept {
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

## `dota::CTargetedPointOrUnitAbility::CanCastOn`

```cpp
bool CanCastOn(const CNPC &target, Distance buffer = kDefaultCastBuffer) const noexcept {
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

## `dota::CTargetedPointOrUnitAbility::CastAt`

```cpp
void CastAt(WorldPos pos, bool queue = false) const noexcept {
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

## `dota::CTargetedPointOrUnitAbility::CastAt`

```cpp
void CastAt(WorldPos pos, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CTargetedPointOrUnitAbility::CastAtPredicted`

```cpp
bool CastAtPredicted(const CNPC &target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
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

## `dota::CTargetedPointOrUnitAbility::CastOn`

```cpp
void CastOn(const CNPC &target, bool queue = false) const noexcept {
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

## `dota::CTargetedPointOrUnitAbility::CastOn`

```cpp
void CastOn(const CNPC &target, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CToggleAbility::CanToggle`

```cpp
bool CanToggle() const noexcept { return IsCastable(); }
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

## `dota::CToggleAbility::Toggle`

```cpp
void Toggle(bool queue = false) const noexcept {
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

## `dota::CToggleAbility::Toggle`

```cpp
void Toggle(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CVectorTargetAbility::CanCastVector`

```cpp
bool CanCastVector(WorldPos start, Distance buffer = kDefaultCastBuffer) const noexcept {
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

## `dota::CVectorTargetAbility::CastVector`

```cpp
void CastVector(WorldPos start, Vec3 direction, bool queue = false) const noexcept {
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

## `dota::CVectorTargetAbility::CastVector`

```cpp
void CastVector(WorldPos start, Vec3 direction, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAutoCastAbility::ToggleAutoCast`

```cpp
void ToggleAutoCast(bool queue = false) const noexcept {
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

## `dota::CAutoCastAbility::ToggleAutoCast`

```cpp
void ToggleAutoCast(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::Charges`

```cpp
int32_t Charges() const noexcept { \
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::SecondaryCharges`

```cpp
int32_t SecondaryCharges() const noexcept { \
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::Slot`

```cpp
int32_t Slot() const noexcept { \
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::InActiveSlot`

```cpp
bool InActiveSlot() const noexcept { return CItem(h_).InActiveSlot(); } \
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

## `dota::InBackpack`

```cpp
bool InBackpack() const noexcept { return CItem(h_).InBackpack(); } \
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

## `dota::InStash`

```cpp
bool InStash() const noexcept { return CItem(h_).InStash(); } \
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

## `dota::IsTPScrollSlot`

```cpp
bool IsTPScrollSlot() const noexcept { return CItem(h_).IsTPScrollSlot(); } \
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

## `dota::IsNeutralSlot`

```cpp
bool IsNeutralSlot() const noexcept { return CItem(h_).IsNeutralSlot(); } \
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

## `dota::IsItemEnabled`

```cpp
bool IsItemEnabled() const noexcept { \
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

## `dota::CBottle::RuneType`

```cpp
Enum::RuneType RuneType() const noexcept {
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

## `dota::CBottle::HasRune`

```cpp
bool HasRune() const noexcept {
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

## `dota::CBottle::IsEmpty`

```cpp
bool IsEmpty() const noexcept {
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

## `dota::CPowerTreads::Stat`

```cpp
Enum::Attribute Stat() const noexcept {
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

## `dota::CVambrace::Stat`

```cpp
Enum::Attribute Stat() const noexcept {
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

## `dota::CTierToken::ChoicesInto`

```cpp
size_t ChoicesInto(std::span<ItemId> out) const noexcept {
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

## `dota::CTierToken::ChoicesValue`

```cpp
fn::Vec<ItemId, 8> ChoicesValue() const noexcept {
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

## `dota::CTierToken::deprecated`

```cpp
[[deprecated( )]] std::span<const ItemId> Choices() const noexcept {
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

## `dota::CDrunkenBrawler::State`

```cpp
Enum::DrunkenBrawlerState State() const noexcept {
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

## `dota::CTower::AttackTarget`

```cpp
CNPC AttackTarget() const noexcept {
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

## `dota::CTower::HasBackdoorProtection`

```cpp
bool HasBackdoorProtection() const noexcept {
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

## `dota::AsDrunkenBrawler`

```cpp
inline CDrunkenBrawler CAbility::AsDrunkenBrawler() const noexcept {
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

## `dota::AsBottle`

```cpp
inline CBottle CItem::AsBottle() const noexcept {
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

## `dota::AsPowerTreads`

```cpp
inline CPowerTreads CItem::AsPowerTreads() const noexcept {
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

## `dota::AsVambrace`

```cpp
inline CVambrace CItem::AsVambrace() const noexcept {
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

## `dota::AsTierToken`

```cpp
inline CTierToken CItem::AsTierToken() const noexcept {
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

## `dota::AsTower`

```cpp
inline CTower CNPC::AsTower() const noexcept {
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