# API: `sdk/include/dota/entities.hpp`

## `dota::CObject::Hash`

```cpp
Hash32 mod_ = Hash();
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

## `dota::CObject::Hash`

```cpp
public: constexpr CObject(Handle h = {}, Hash32 module_scope = Hash()) noexcept : h_(h), mod_(module_scope) {} constexpr Handle Id() const noexcept { return h_; }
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

## `dota::CObject::ModuleScope`

```cpp
constexpr Hash32 ModuleScope() const noexcept { return mod_; }
```

- **What:** What: returns the module scope of this object (client/server split for schema field access).
- **Low-level:** Low-level: returns mod_ set at construction; scope for low::GetField/SetField.
- **Cost:** O(1), no allocation.
- **Thread:** any; reads immutable handle state.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::CObject::HandleRaw`

```cpp
constexpr uint64_t HandleRaw() const noexcept { return h_.raw; }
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

## `dota::CObject::IsValid`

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

## `dota::CObject::IsA`

```cpp
bool IsA(Hash32 class_hash) const noexcept {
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

## `dota::CObject::IsA`

```cpp
template <Hash32 H> bool IsA() const noexcept { return IsA(H); }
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

## `dota::CObject::ClassName`

```cpp
std::string_view ClassName() const noexcept {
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

## `dota::CObject::TryRead`

```cpp
template <schema::FieldId Id, typename T = typename schema::FieldTrait<Id>::ValueType> std::optional<T> TryRead() const noexcept {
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

## `dota::CObject::ReadEnum`

```cpp
template <schema::FieldId Id> fn::Option<typename schema::FieldTrait<Id>::Raw> ReadEnum() const noexcept {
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

## `dota::CObject::ReadArrayInto`

```cpp
template <schema::FieldArrayId Id> size_t ReadArrayInto(std::span<typename schema::FieldArrayTrait<Id>::Element> out) const noexcept {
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

## `dota::CObject::ArrayAt`

```cpp
template <schema::FieldArrayId Id> fn::Option<typename schema::FieldArrayTrait<Id>::Element> ArrayAt(uint32_t index) const noexcept {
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

## `dota::CObject::ReadArray`

```cpp
template <schema::FieldArrayId Id> fn::SmallVec<typename schema::FieldArrayTrait<Id>::Element, schema::FieldArrayTrait<Id>::kCount> ReadArray() const noexcept {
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

## `dota::CObject::ReadStringInto`

```cpp
template <auto Id> size_t ReadStringInto(char *out, size_t cap) const noexcept {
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

## `dota::CObject::StringPointer`

```cpp
template <auto Id> uintptr_t StringPointer() const noexcept {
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

## `dota::CObject::AsTrait`

```cpp
template <typename TraitT> std::optional<TraitT> AsTrait() const noexcept {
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

## `dota::CEntity::Index`

```cpp
int32_t Index() const noexcept {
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

## `dota::CEntity::Kind`

```cpp
EntityKind Kind() const noexcept {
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

## `dota::CEntity::IsHero`

```cpp
bool IsHero() const noexcept { return Kind() == EntityKind::Hero; }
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

## `dota::CEntity::IsCreep`

```cpp
bool IsCreep() const noexcept { return Kind() == EntityKind::Creep; }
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

## `dota::CEntity::IsTower`

```cpp
bool IsTower() const noexcept { return Kind() == EntityKind::Tower; }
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

## `dota::CEntity::IsBuilding`

```cpp
bool IsBuilding() const noexcept { return Kind() == EntityKind::Building; }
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

## `dota::CEntity::IsWard`

```cpp
bool IsWard() const noexcept { return Kind() == EntityKind::Ward; }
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

## `dota::CEntity::IsCourier`

```cpp
bool IsCourier() const noexcept { return Kind() == EntityKind::Courier; }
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

## `dota::CEntity::IsRune`

```cpp
bool IsRune() const noexcept { return Kind() == EntityKind::Rune; }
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

## `dota::CEntity::IsTree`

```cpp
bool IsTree() const noexcept { return Kind() == EntityKind::Tree; }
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

## `dota::CEntity::IsOther`

```cpp
bool IsOther() const noexcept { return Kind() == EntityKind::Unknown; }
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

## `dota::CEntity::Name`

```cpp
std::string_view Name() const noexcept {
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

## `dota::CEntity::NameHash`

```cpp
Hash32 NameHash() const noexcept {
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

## `dota::CEntity::Snapshot`

```cpp
const HeroInfo *Snapshot() const noexcept {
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

## `dota::CEntity::IsLive`

```cpp
bool IsLive() const noexcept {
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

## `dota::CEntity::Team`

```cpp
Enum::TeamNum Team() const noexcept {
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

## `dota::CEntity::IsSameTeam`

```cpp
bool IsSameTeam(CEntity other) const noexcept {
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

## `dota::CEntity::IsEnemy`

```cpp
bool IsEnemy(CEntity other) const noexcept {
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

## `dota::CEntity::IsAlly`

```cpp
bool IsAlly(CEntity other) const noexcept {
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

## `dota::CEntity::IsAlive`

```cpp
bool IsAlive() const noexcept {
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

## `dota::CEntity::IsDormant`

```cpp
bool IsDormant() const noexcept {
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

## `dota::CEntity::Health`

```cpp
fn::Option<int32_t> Health() const noexcept {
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

## `dota::CEntity::MaxHealth`

```cpp
fn::Option<int32_t> MaxHealth() const noexcept {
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

## `dota::CEntity::HealthPct`

```cpp
float HealthPct() const noexcept {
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

## `dota::CEntity::MissingHealth`

```cpp
int32_t MissingHealth() const noexcept {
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

## `dota::CEntity::CurrentHealth`

```cpp
::dota::Health CurrentHealth() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Health (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CEntity::MissingHealthTyped`

```cpp
::dota::Health MissingHealthTyped() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Health (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CEntity::Hp`

```cpp
fn::Option<int32_t> Hp() const noexcept { return Health(); }
```

- **What:** What: canonical short spellings of Health()/MaxHealth() (D-14: one name
- **Low-level:** Low-level: same verbs as Health()/MaxHealth(); no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::CEntity::MaxHp`

```cpp
fn::Option<int32_t> MaxHp() const noexcept { return MaxHealth(); }
```

- **What:** What: canonical short spelling of MaxHealth() (see Hp()).
- **Low-level:** Low-level: same verb as MaxHealth(); no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::CEntity::Pos`

```cpp
fn::Option<Vector> Pos() const noexcept {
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

## `dota::CEntity::Dist2D`

```cpp
float Dist2D(CEntity other) const noexcept {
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

## `dota::CEntity::DistanceTo`

```cpp
Distance DistanceTo(CEntity other) const noexcept {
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

## `dota::CEntity::DistanceTo`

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

## `dota::CEntity::IsInRange`

```cpp
bool IsInRange(Vector pos, float r) const noexcept {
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

## `dota::CEntity::IsInRange`

```cpp
bool IsInRange(Vector pos, Distance r) const noexcept {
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

## `dota::CEntity::IsInRange`

```cpp
bool IsInRange(CEntity other, float r) const noexcept {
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

## `dota::CEntity::IsInRange`

```cpp
bool IsInRange(CEntity other, Distance r) const noexcept {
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

## `dota::CEntity::GetOwner`

```cpp
CEntity GetOwner() const noexcept {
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

## `dota::CEntity::Owner`

```cpp
CEntity Owner() const noexcept { return GetOwner(); }
```

- **What:** What: canonical short spelling of GetOwner() (A-25: getters without Get).
- **Low-level:** Low-level: same Entity_GetOwner verb; no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::CEntity::SetModel`

```cpp
void SetModel(std::string_view vmdl_path) const noexcept {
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

## `dota::CEntity::SetMeshGroupMask`

```cpp
void SetMeshGroupMask(uint64_t mask) const noexcept {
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

## `dota::CEntity::SetArcanaColorGem`

```cpp
void SetArcanaColorGem(Color gem_color) const noexcept {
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

## `dota::CEntity::SetGlow`

```cpp
void SetGlow(bool enable, Color glow_color = Color(255, 60, 80)) const noexcept {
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

## `dota::CEntity::GetHeroesInRadiusInto`

```cpp
size_t GetHeroesInRadiusInto(std::span<CHero> out, float radius, Enum::TeamType type = Enum::TeamType::Enemy, bool omit_illusions = true, bool omit_dormant = true) const noexcept;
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

## `dota::CEntity::GetHeroesInRadiusInto`

```cpp
size_t GetHeroesInRadiusInto(std::span<CHero> out, Distance radius, Enum::TeamType type = Enum::TeamType::Enemy, bool omit_illusions = true, bool omit_dormant = true) const noexcept;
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

## `dota::CEntity::GetHeroesInRadiusStream`

```cpp
UnitStream<CHero, 64> GetHeroesInRadiusStream( float radius, Enum::TeamType type = Enum::TeamType::Enemy, bool omit_illusions = true, bool omit_dormant = true) const noexcept;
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

## `dota::CEntity::GetHeroesInRadiusStream`

```cpp
UnitStream<CHero, 64> GetHeroesInRadiusStream( Distance radius, Enum::TeamType type = Enum::TeamType::Enemy, bool omit_illusions = true, bool omit_dormant = true) const noexcept;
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

## `dota::CEntity::GetHeroesInRadius`

```cpp
[[deprecated( )]] inline std::span<const CHero> GetHeroesInRadius(float radius, Enum::TeamType type = Enum::TeamType::Enemy, bool omit_illusions = true, bool omit_dormant = true) const noexcept;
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

## `dota::CEntity::GetHeroesInRadius`

```cpp
[[deprecated( )]] inline std::span<const CHero> GetHeroesInRadius( Distance radius, Enum::TeamType type = Enum::TeamType::Enemy, bool omit_illusions = true, bool omit_dormant = true) const noexcept;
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

## `dota::CEntity::Field`

```cpp
template <schema::FieldId Id> typename schema::FieldTrait<Id>::ValueType Field() const noexcept {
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

## `dota::FnFormat`

```cpp
template <typename S> requires ::fn::FmtSink<S> void FnFormat(S &sb, int, const CEntity &e) {
```

- **What:** What: human-readable entity print for Format (A-25): Lion#3 (Radiant).
- **Low-level:** Low-level: Entity_GetUnitName + Entity_GetIndex + Team() verbs.
- **Cost:** no allocation, no locks; bounded stack sink writes.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Cheap — no allocation, no locks; bounded stack sink writes.
- **Source:** —
- **Since:** —

## `dota::CModifier::h_`

```cpp
public: constexpr CModifier(Handle h = {}) noexcept : h_(h) {} constexpr Handle Id() const noexcept { return h_; }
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

## `dota::CModifier::Field`

```cpp
template <schema::FieldId Id> typename schema::FieldTrait<Id>::ValueType Field() const noexcept {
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

## `dota::CModifier::GetName`

```cpp
std::string_view GetName() const noexcept {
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

## `dota::CModifier::Name`

```cpp
std::string_view Name() const noexcept { return GetName(); }
```

- **What:** What: canonical short spelling of GetName() (A-25: getters without Get).
- **Low-level:** Low-level: same Modifier_GetName verb; no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::CModifier::NameHash`

```cpp
Hash32 NameHash() const noexcept {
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

## `dota::CModifier::IsLive`

```cpp
bool IsLive() const noexcept { return NameHash() != 0u; }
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

## `dota::CModifier::Is`

```cpp
bool Is(BuffId id) const noexcept {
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

## `dota::CModifier::As`

```cpp
template <typename BuffT> fn::Option<BuffT> As() const noexcept {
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

## `dota::CModifier::GetDuration`

```cpp
float GetDuration() const noexcept {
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

## `dota::CModifier::GetDieTime`

```cpp
float GetDieTime() const noexcept {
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

## `dota::CModifier::GetRemainingTime`

```cpp
float GetRemainingTime() const noexcept {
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

## `dota::CModifier::Remaining`

```cpp
Duration Remaining() const noexcept { return Duration{GetRemainingTime()}; }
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

## `dota::CModifier::FullDuration`

```cpp
Duration FullDuration() const noexcept { return Duration{GetDuration()}; }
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

## `dota::CModifier::GetStackCount`

```cpp
int32_t GetStackCount() const noexcept {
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

## `dota::CModifier::GetStacks`

```cpp
Stacks GetStacks() const noexcept { return Stacks{GetStackCount()}; }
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

## `dota::CModifier::IsDebuff`

```cpp
bool IsDebuff() const noexcept {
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

## `dota::CModifier::AuraOwner`

```cpp
inline CNPC AuraOwner() const noexcept;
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

## `dota::CModifier::CreationTime`

```cpp
float CreationTime() const noexcept { return Field<fields::CreationTime>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::CreationTime
- **Since:** —

## `dota::CModifier::IsAura`

```cpp
bool IsAura() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::AuraApplyToCaster (server); offline fields::AuraApplyToParent (server)
- **Since:** —

## `dota::CModifier::Threat`

```cpp
const db::ThreatSpec *Threat() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** db::ThreatSpec
- **Since:** —

## `dota::CModifier::IsThreat`

```cpp
bool IsThreat() const noexcept { return Threat() != nullptr; }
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

## `dota::CModifier::GetAbility`

```cpp
inline CAbility GetAbility() const noexcept;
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

## `dota::CModifier::GetCaster`

```cpp
inline CNPC GetCaster() const noexcept;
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

## `dota::CModifier::GetParent`

```cpp
inline CNPC GetParent() const noexcept;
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

## `dota::CModifier::Ability`

```cpp
inline CAbility Ability() const noexcept;
```

- **What:** What: canonical short spelling of GetAbility() (A-25: getters without Get).
- **Low-level:** Low-level: same Entity_GetAbility verb; no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::CModifier::Caster`

```cpp
inline CNPC Caster() const noexcept;
```

- **What:** What: canonical short spelling of GetCaster() (A-25: getters without Get).
- **Low-level:** Low-level: same Entity_GetCaster verb; no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::CModifier::Parent`

```cpp
inline CNPC Parent() const noexcept;
```

- **What:** What: canonical short spelling of GetParent() (A-25: getters without Get).
- **Low-level:** Low-level: same Entity_GetParent verb; no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::BuffOf::States`

```cpp
StateSet States() const noexcept {
```

- **What:** What: category mask from the generated kStates fact for this buff.
- **Low-level:** Low-level: reads Derived::kStates; no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::BuffOf::DispelLevel`

```cpp
::dota::Dispel DispelLevel() const noexcept {
```

- **What:** What: dispel level from the generated kDispel fact for this buff.
- **Low-level:** Low-level: reads Derived::kDispel; no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::loc::Name`

```cpp
inline fn::Option<std::string_view> Name(Kind kind, Hash32 internal_hash) noexcept {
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

## `dota::CAbility::SubmitAbilityOrder`

```cpp
void SubmitAbilityOrder(OrderType ord, Handle target_unit, Vector target_pos, bool queue, bool show_effects, bool execute_fast, int32_t prio) const noexcept {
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

## `dota::CAbility::Snapshot`

```cpp
const ActionInfo *Snapshot() const noexcept {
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

## `dota::CAbility::IsLive`

```cpp
bool IsLive() const noexcept { return Snapshot() != nullptr; }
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

## `dota::CAbility::NameHash`

```cpp
Hash32 NameHash() const noexcept {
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

## `dota::CAbility::Is`

```cpp
bool Is(AbilityId id) const noexcept {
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

## `dota::CAbility::IsItem`

```cpp
bool IsItem(ItemId id) const noexcept {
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

## `dota::CAbility::As`

```cpp
template <typename T> fn::Option<T> As() const noexcept {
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

## `dota::CAbility::GetName`

```cpp
std::string_view GetName() const noexcept {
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

## `dota::CAbility::Name`

```cpp
fn::Option<std::string_view> Name() const noexcept {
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

## `dota::CAbility::Description`

```cpp
fn::Option<std::string_view> Description() const noexcept {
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

## `dota::CAbility::Behavior`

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
- **Since:** —

## `dota::CAbility::HasBehavior`

```cpp
bool HasBehavior(Enum::AbilityBehavior flag) const noexcept {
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

## `dota::CAbility::IsUnitTarget`

```cpp
bool IsUnitTarget() const noexcept {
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

## `dota::CAbility::IsPointTarget`

```cpp
bool IsPointTarget() const noexcept {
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

## `dota::CAbility::IsNoTarget`

```cpp
bool IsNoTarget() const noexcept {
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

## `dota::CAbility::IsToggle`

```cpp
bool IsToggle() const noexcept {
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

## `dota::CAbility::IsPassive`

```cpp
bool IsPassive() const noexcept {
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

## `dota::CAbility::IsItemAbility`

```cpp
bool IsItemAbility() const noexcept {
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

## `dota::CAbility::Level`

```cpp
int32_t Level() const noexcept {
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

## `dota::CAbility::IsLearned`

```cpp
bool IsLearned() const noexcept { return Level() > 0; }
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

## `dota::CAbility::IsReady`

```cpp
bool IsReady() const noexcept {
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

## `dota::CAbility::Ready`

```cpp
bool Ready() const noexcept { return State() == AbilityState::Ready; }
```

- **What:** What: canonical A-25 spelling of IsReady() (adjective, not Is-prefix).
- **Low-level:** Low-level: State() == Ready by construction, never diverges from State()
- **Cost:** same verbs as State(), no allocation, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — same verbs as State(), no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::CAbility::State`

```cpp
AbilityState State() const noexcept;
```

- **What:** What: one-call cast verdict for this ability (plan_v3 A-06).
- **Low-level:** Low-level: owner + self reads only (no host order verbs); same fields
- **Cost:** a few verbs, no allocation, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — a few verbs, no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::CAbility::IsCastable`

```cpp
bool IsCastable(float owner_mana = -1.0f) const noexcept {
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

## `dota::CAbility::IsChannelling`

```cpp
bool IsChannelling() const noexcept {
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

## `dota::CAbility::IsInAbilityPhase`

```cpp
bool IsInAbilityPhase() const noexcept {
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

## `dota::CAbility::IsHidden`

```cpp
bool IsHidden() const noexcept {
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

## `dota::CAbility::Cooldown`

```cpp
float Cooldown() const noexcept {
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

## `dota::CAbility::CooldownTotal`

```cpp
float CooldownTotal() const noexcept {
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

## `dota::CAbility::Charges`

```cpp
int32_t Charges() const noexcept {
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

## `dota::CAbility::MaxCharges`

```cpp
int32_t MaxCharges() const noexcept {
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

## `dota::CAbility::HasCharge`

```cpp
bool HasCharge() const noexcept {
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

## `dota::CAbility::ManaCost`

```cpp
float ManaCost() const noexcept {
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

## `dota::CAbility::CastRange`

```cpp
float CastRange() const noexcept {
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

## `dota::CAbility::CastPoint`

```cpp
float CastPoint() const noexcept {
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

## `dota::CAbility::DeliveryDelay`

```cpp
Duration DeliveryDelay(const CNPC &caster, WorldPos target) const noexcept;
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

## `dota::CAbility::ToggleState`

```cpp
bool ToggleState() const noexcept { return Field<fields::ToggleState>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::ToggleState
- **Since:** —

## `dota::CAbility::AutoCastState`

```cpp
bool AutoCastState() const noexcept { return Field<fields::AutoCastState>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::AutoCastState
- **Since:** —

## `dota::CAbility::ChargeRestoreRemaining`

```cpp
Duration ChargeRestoreRemaining() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::ChargeRestoreRemaining (server)
- **Since:** —

## `dota::CAbility::SecondsSinceLastUse`

```cpp
Duration SecondsSinceLastUse() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::LastCastClickTime (server)
- **Since:** —

## `dota::CAbility::HealthCost`

```cpp
float HealthCost() const noexcept { return Special(SpecialKey::HealthCost); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Health
- **Thread level:** Game
- **Phase:** —
- **Price:** —
- **Source:** kv SpecialKey::HealthCost
- **Since:** —

## `dota::CAbility::AoeRadius`

```cpp
float AoeRadius() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance
- **Thread level:** Game
- **Phase:** —
- **Price:** —
- **Source:** kv SpecialKey::AoeRadius (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::Radius; kv SpecialKey::Radius (scripts/npc/npc_abilities.txt + npc_items.txt)
- **Since:** —

## `dota::CAbility::DamageTypeOf`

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
- **Source:** offline fields::DamageType; offline fields::DamageType (server)
- **Since:** —

## `dota::CAbility::TargetTeamOf`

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
- **Since:** —

## `dota::CAbility::RawSpellDamage`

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
- **Source:** kv SpecialKey::Damage; kv SpecialKey::Damage (scripts/npc/npc_abilities.txt + npc_items.txt)
- **Since:** —

## `dota::CAbility::Judge`

```cpp
CastReport Judge(const CNPC &caster) const noexcept;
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

## `dota::CAbility::DealtTo`

```cpp
DamagePacket DealtTo(const CNPC &caster, const CNPC &target) const noexcept;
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

## `dota::CAbility::WillKill`

```cpp
bool WillKill(const CNPC &caster, const CNPC &target) const noexcept;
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

## `dota::CAbility::Cost`

```cpp
Mana Cost() const noexcept { return Mana{ManaCost()}; }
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
- **Since:** —

## `dota::CAbility::CooldownRemaining`

```cpp
Duration CooldownRemaining() const noexcept {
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

## `dota::CAbility::Range`

```cpp
Distance Range() const noexcept { return Distance{CastRange()}; }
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

## `dota::CAbility::CheckCast`

```cpp
CastError CheckCast(const CNPC &caster, const CNPC &target) const noexcept;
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

## `dota::CAbility::CheckCast`

```cpp
CastError CheckCast(const CNPC &target) const noexcept;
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

## `dota::CAbility::CanCast`

```cpp
fn::Result<bool, CastError> CanCast(const CNPC &caster, const CNPC &target) const noexcept;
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

## `dota::CAbility::CanCast`

```cpp
fn::Result<bool, CastError> CanCast(const CNPC &target) const noexcept;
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

## `dota::CAbility::Special`

```cpp
float Special(SpecialKey key, int32_t lvl = -1) const noexcept {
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

## `dota::CAbility::Special`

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
- **Since:** —

## `dota::CAbility::VData`

```cpp
const AbilityVData *VData() const noexcept {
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

## `dota::CAbility::GetOwnerNPC`

```cpp
inline CNPC GetOwnerNPC() const noexcept;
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

## `dota::CAbility::Cast`

```cpp
void Cast(bool queue = false) const noexcept {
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

## `dota::CAbility::Cast`

```cpp
void Cast(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbility::Cast`

```cpp
void Cast(Vector pos, bool queue = false) const noexcept {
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

## `dota::CAbility::Cast`

```cpp
void Cast(Vector pos, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbility::Cast`

```cpp
inline void Cast(const CNPC &target, bool queue = false) const noexcept;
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

## `dota::CAbility::Cast`

```cpp
inline void Cast(const CNPC &target, Enum::OrderPriority prio, bool queue = false) const noexcept;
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

## `dota::CAbility::CastVector`

```cpp
void CastVector(Vector start, Vector direction, bool queue = false) const noexcept {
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

## `dota::CAbility::CastVector`

```cpp
void CastVector(Vector start, Vector direction, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbility::CastVector`

```cpp
void CastVector(Vector start, Vector direction, bool queue, Enum::OrderPriority prio) const noexcept {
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

## `dota::CAbility::CastNoTarget`

```cpp
void CastNoTarget(bool queue = false, bool push = false, bool execute_fast = false, int32_t prio = static_cast<int32_t>( Enum::OrderPriority::StandardCast)) const noexcept {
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

## `dota::CAbility::CastNoTarget`

```cpp
void CastNoTarget(Enum::OrderPriority prio, bool queue = false, bool push = false, bool execute_fast = false) const noexcept {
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

## `dota::CAbility::CastNoTarget`

```cpp
void CastNoTarget(bool queue, bool push, bool execute_fast, Enum::OrderPriority prio) const noexcept {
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

## `dota::CAbility::CastPosition`

```cpp
void CastPosition(Vector pos, bool queue = false, bool push = false, bool execute_fast = false, int32_t prio = static_cast<int32_t>( Enum::OrderPriority::StandardCast)) const noexcept {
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

## `dota::CAbility::CastPosition`

```cpp
void CastPosition(Vector pos, Enum::OrderPriority prio, bool queue = false, bool push = false, bool execute_fast = false) const noexcept {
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

## `dota::CAbility::CastPosition`

```cpp
void CastPosition(Vector pos, bool queue, bool push, bool execute_fast, Enum::OrderPriority prio) const noexcept {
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

## `dota::CAbility::CastTarget`

```cpp
inline void CastTarget(const CNPC &target, bool queue = false, bool push = false, bool execute_fast = false, int32_t prio = static_cast<int32_t>( Enum::OrderPriority::StandardCast)) const noexcept;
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

## `dota::CAbility::CastTarget`

```cpp
inline void CastTarget(const CNPC &target, Enum::OrderPriority prio, bool queue = false, bool push = false, bool execute_fast = false) const noexcept;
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

## `dota::CAbility::CastTarget`

```cpp
inline void CastTarget(const CNPC &target, bool queue, bool push, bool execute_fast, Enum::OrderPriority prio) const noexcept;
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

## `dota::CAbility::CastSmart`

```cpp
inline bool CastSmart(const CNPC &target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast) const noexcept;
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

## `dota::CAbility::Toggle`

```cpp
void Toggle(bool queue = false) const noexcept {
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

## `dota::CAbility::Toggle`

```cpp
void Toggle(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbility::ToggleAutoCast`

```cpp
void ToggleAutoCast(bool queue = false) const noexcept { Toggle(queue); }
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

## `dota::CAbility::ToggleAlt`

```cpp
void ToggleAlt(bool queue = false) const noexcept {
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

## `dota::CAbility::ToggleAlt`

```cpp
void ToggleAlt(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbility::CastRune`

```cpp
void CastRune(bool queue = false) const noexcept {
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

## `dota::CAbility::CastRune`

```cpp
void CastRune(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CAbility::CastVerified`

```cpp
inline CastSender CastVerified(const CNPC &target) const noexcept;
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

## `dota::CAbility::AsDrunkenBrawler`

```cpp
inline CDrunkenBrawler AsDrunkenBrawler() const noexcept;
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

## `dota::CItem::SubmitItemOrder`

```cpp
void SubmitItemOrder(OrderType ord, Handle target_unit, Vector target_pos, bool queue, int32_t int_param, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast) const noexcept {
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

## `dota::CItem::Charges`

```cpp
int32_t Charges() const noexcept {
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

## `dota::CItem::GetSecondaryCharges`

```cpp
int32_t GetSecondaryCharges() const noexcept {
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

## `dota::CItem::GetCost`

```cpp
int32_t GetCost() const noexcept {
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

## `dota::CItem::ItemCost`

```cpp
Gold ItemCost() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Gold (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CItem::Slot`

```cpp
int32_t Slot() const noexcept {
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

## `dota::CItem::InActiveSlot`

```cpp
bool InActiveSlot() const noexcept {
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

## `dota::CItem::InBackpack`

```cpp
bool InBackpack() const noexcept {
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

## `dota::CItem::InStash`

```cpp
bool InStash() const noexcept {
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

## `dota::CItem::IsTPScrollSlot`

```cpp
bool IsTPScrollSlot() const noexcept {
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

## `dota::CItem::IsNeutralSlot`

```cpp
bool IsNeutralSlot() const noexcept {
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

## `dota::CItem::IsCombineLocked`

```cpp
bool IsCombineLocked() const noexcept {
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

## `dota::CItem::IsDisassemblable`

```cpp
bool IsDisassemblable() const noexcept {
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

## `dota::CItem::IsRecipe`

```cpp
bool IsRecipe() const noexcept { return Field<fields::Recipe>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::Recipe
- **Since:** —

## `dota::CItem::Recipes`

```cpp
std::span<const db::RecipeSpec> Recipes() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** db::RecipeSpec
- **Since:** —

## `dota::CItem::HasRecipe`

```cpp
bool HasRecipe() const noexcept { return !Recipes().empty(); }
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

## `dota::CItem::IsComponentOf`

```cpp
bool IsComponentOf(ItemId result) const noexcept {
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

## `dota::CItem::IsSellable`

```cpp
bool IsSellable() const noexcept { return Field<fields::Sellable>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::Sellable
- **Since:** —

## `dota::CItem::AssembledTime`

```cpp
float AssembledTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::AssembledTime (server)
- **Since:** —

## `dota::CItem::IsItemEnabled`

```cpp
bool IsItemEnabled() const noexcept {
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

## `dota::CItem::Cost`

```cpp
Gold Cost() const noexcept { return ItemCost(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Gold (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CItem::Name`

```cpp
fn::Option<std::string_view> Name() const noexcept {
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

## `dota::CItem::Description`

```cpp
fn::Option<std::string_view> Description() const noexcept {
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

## `dota::CItem::IconId`

```cpp
fn::Option<Hash32> IconId() const noexcept {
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

## `dota::CItem::Sell`

```cpp
void Sell() const noexcept {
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

## `dota::CItem::Disassemble`

```cpp
void Disassemble() const noexcept {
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

## `dota::CItem::SetCombineLock`

```cpp
void SetCombineLock(bool locked) const noexcept {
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

## `dota::CItem::MoveToSlot`

```cpp
void MoveToSlot(Enum::InventorySlot slot) const noexcept {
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

## `dota::CItem::DropAt`

```cpp
void DropAt(WorldPos pos, bool queue = false) const noexcept {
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

## `dota::CItem::DropAtFountain`

```cpp
void DropAtFountain(bool queue = false) const noexcept {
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

## `dota::CItem::GiveTo`

```cpp
inline void GiveTo(const CNPC &ally, bool queue = false) const noexcept;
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

## `dota::CItem::EjectFromStash`

```cpp
void EjectFromStash() const noexcept {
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

## `dota::CItem::Consume`

```cpp
void Consume(bool queue = false) const noexcept {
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

## `dota::CItem::Consume`

```cpp
void Consume(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CItem::TakeFromStash`

```cpp
void TakeFromStash(bool queue = false) const noexcept {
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

## `dota::CItem::TakeFromStash`

```cpp
void TakeFromStash(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CItem::AsBottle`

```cpp
inline CBottle AsBottle() const noexcept;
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

## `dota::CItem::AsPowerTreads`

```cpp
inline CPowerTreads AsPowerTreads() const noexcept;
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

## `dota::CItem::AsVambrace`

```cpp
inline CVambrace AsVambrace() const noexcept;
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

## `dota::CItem::AsTierToken`

```cpp
inline CTierToken AsTierToken() const noexcept;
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

## `dota::CNPC::Mana`

```cpp
fn::Option<float> Mana() const noexcept {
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

## `dota::CNPC::MaxMana`

```cpp
fn::Option<float> MaxMana() const noexcept {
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

## `dota::CNPC::ManaPct`

```cpp
float ManaPct() const noexcept {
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

## `dota::CNPC::MissingMana`

```cpp
float MissingMana() const noexcept {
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

## `dota::CNPC::CurrentMana`

```cpp
::dota::Mana CurrentMana() const noexcept {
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
- **Since:** —

## `dota::CNPC::MissingManaTyped`

```cpp
::dota::Mana MissingManaTyped() const noexcept {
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
- **Since:** —

## `dota::CNPC::GetManaRegen`

```cpp
float GetManaRegen() const noexcept {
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

## `dota::CNPC::GetHealthRegen`

```cpp
float GetHealthRegen() const noexcept {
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

## `dota::CNPC::GetPhysicalArmor`

```cpp
float GetPhysicalArmor() const noexcept {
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

## `dota::CNPC::GetMagicalResistance`

```cpp
float GetMagicalResistance() const noexcept {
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

## `dota::CNPC::GetStatusResistance`

```cpp
float GetStatusResistance() const noexcept {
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

## `dota::CNPC::GetBarrier`

```cpp
float GetBarrier(Enum::DamageType dmg_type) const noexcept {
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

## `dota::CNPC::GetModifierProperty`

```cpp
float GetModifierProperty(Enum::ModifierFunction fn) const noexcept {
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

## `dota::CNPC::GetModifierPropertyHighest`

```cpp
float GetModifierPropertyHighest(Enum::ModifierFunction fn) const noexcept {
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

## `dota::CNPC::EffectiveHP`

```cpp
float EffectiveHP( Enum::DamageType dmg_type = Enum::DamageType::Physical) const noexcept {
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

## `dota::CNPC::QueryCapabilitiesInto`

```cpp
template <typename TraitT> size_t QueryCapabilitiesInto(std::span<TraitT> out, bool only_castable = true) const noexcept;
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

## `dota::CNPC::QueryCapabilitiesVec`

```cpp
template <typename TraitT> fn::Vec<TraitT, 32> QueryCapabilitiesVec(bool only_castable = true) const noexcept;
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

## `dota::CNPC::QueryCapabilities`

```cpp
template <typename TraitT> [[deprecated()]] std::span<const TraitT> QueryCapabilities(bool only_castable = true) const noexcept;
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

## `dota::CNPC::MoveSpeed`

```cpp
float MoveSpeed() const noexcept {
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

## `dota::CNPC::AttackRange`

```cpp
Distance AttackRange() const noexcept {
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

## `dota::CNPC::Yaw`

```cpp
AngleDeg Yaw() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** AngleDeg (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::CNPC::Facing`

```cpp
AngleDeg Facing() const noexcept { return Yaw(); }
```

- **What:** What: canonical short spelling of Yaw() (D-14: Facing, not Yaw/Rotation).
- **Low-level:** Low-level: same read as Yaw(); no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** AngleDeg (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::CNPC::Forward2D`

```cpp
Vector Forward2D() const noexcept {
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

## `dota::CNPC::PosInFront`

```cpp
Vector PosInFront(Distance dist) const noexcept {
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

## `dota::CNPC::GetHealthBarOffset`

```cpp
int32_t GetHealthBarOffset(bool check_override = true) const noexcept {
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

## `dota::CNPC::HasState`

```cpp
bool HasState(Enum::ModifierState state) const noexcept {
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

## `dota::CNPC::IsRooted`

```cpp
bool IsRooted() const noexcept {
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

## `dota::CNPC::IsDisarmed`

```cpp
bool IsDisarmed() const noexcept {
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

## `dota::CNPC::IsMuted`

```cpp
bool IsMuted() const noexcept { return HasState(Enum::ModifierState::Muted); }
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

## `dota::CNPC::IsInvisible`

```cpp
bool IsInvisible() const noexcept {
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

## `dota::CNPC::IsMagicImmune`

```cpp
bool IsMagicImmune() const noexcept {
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

## `dota::CNPC::IsStunned`

```cpp
bool IsStunned() const noexcept {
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

## `dota::CNPC::IsSilenced`

```cpp
bool IsSilenced() const noexcept {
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

## `dota::CNPC::IsHexed`

```cpp
bool IsHexed() const noexcept { return HasState(Enum::ModifierState::Hexed); }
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

## `dota::CNPC::IsInvulnerable`

```cpp
bool IsInvulnerable() const noexcept {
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

## `dota::CNPC::IsAttackImmune`

```cpp
bool IsAttackImmune() const noexcept {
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

## `dota::CNPC::IsDebuffImmune`

```cpp
bool IsDebuffImmune() const noexcept {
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

## `dota::CNPC::CanAct`

```cpp
bool CanAct() const noexcept {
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

## `dota::CNPC::CanCastSpells`

```cpp
bool CanCastSpells() const noexcept { return CanAct() && !IsSilenced(); }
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

## `dota::CNPC::CanUseItems`

```cpp
bool CanUseItems() const noexcept { return CanAct() && !IsMuted(); }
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

## `dota::CNPC::CanAttack`

```cpp
bool CanAttack() const noexcept { return CanAct() && !IsDisarmed(); }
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

## `dota::CNPC::IsRunning`

```cpp
bool IsRunning() const noexcept {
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

## `dota::CNPC::IsChannellingAbility`

```cpp
bool IsChannellingAbility() const noexcept {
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

## `dota::CNPC::IsChanneling`

```cpp
bool IsChanneling() const noexcept { return IsChannellingAbility(); }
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

## `dota::CNPC::IsDisabled`

```cpp
bool IsDisabled() const noexcept {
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

## `dota::CNPC::IsVisibleToEnemies`

```cpp
bool IsVisibleToEnemies() const noexcept {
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

## `dota::CNPC::IsIllusion`

```cpp
bool IsIllusion() const noexcept {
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

## `dota::CNPC::IsClone`

```cpp
bool IsClone() const noexcept {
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

## `dota::CNPC::BonePos`

```cpp
fn::Option<Vector> BonePos(std::string_view bone_or_attachment) const noexcept {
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

## `dota::CNPC::Item`

```cpp
[[deprecated( )]] CItem Item(std::string_view name, bool include_backpack = false) const noexcept {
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

## `dota::CNPC::GetItem`

```cpp
[[deprecated( )]] CItem GetItem(std::string_view name, bool only_active_slots = true) const noexcept {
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

## `dota::CNPC::GetItemById`

```cpp
CItem GetItemById(Hash32 item_id_hash, bool only_active_slots = true) const noexcept {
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

## `dota::CNPC::GetAbilityById`

```cpp
CAbility GetAbilityById(Hash32 ability_id_hash) const noexcept {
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

## `dota::CNPC::HasModifierById`

```cpp
bool HasModifierById(Hash32 buff_id_hash) const noexcept {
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

## `dota::CNPC::GetModifierById`

```cpp
CModifier GetModifierById(Hash32 buff_id_hash) const noexcept {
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

## `dota::CNPC::Ability`

```cpp
CAbility Ability(AbilityId id) const noexcept {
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

## `dota::CNPC::Item`

```cpp
CItem Item(ItemId id, bool include_backpack = false) const noexcept {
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

## `dota::CNPC::HasBuff`

```cpp
bool HasBuff(BuffId id) const noexcept {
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

## `dota::CNPC::GetBuff`

```cpp
CModifier GetBuff(BuffId id) const noexcept {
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

## `dota::CNPC::BuffRemaining`

```cpp
Duration BuffRemaining(BuffId id) const noexcept {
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

## `dota::CNPC::BuffStacks`

```cpp
::dota::Stacks BuffStacks(BuffId id) const noexcept {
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

## `dota::CNPC::HasBuff`

```cpp
template <Buff B> bool HasBuff() const noexcept {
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

## `dota::CNPC::Has`

```cpp
template <Buff B> bool Has() const noexcept { return HasBuff<B>(); }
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

## `dota::CNPC::Has`

```cpp
template <AbilityWithApplies A> bool Has() const noexcept {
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

## `dota::CNPC::GetBuff`

```cpp
template <Buff B> fn::Option<B> GetBuff() const noexcept {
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

## `dota::CNPC::Get`

```cpp
template <Buff B> fn::Option<B> Get() const noexcept { return GetBuff<B>(); }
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

## `dota::CNPC::Remaining`

```cpp
template <Buff B> Duration Remaining() const noexcept {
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

## `dota::CNPC::Stacks`

```cpp
template <Buff B> ::dota::Stacks Stacks() const noexcept {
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

## `dota::CNPC::Has`

```cpp
bool Has(State s) const noexcept {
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

## `dota::CNPC::Disables`

```cpp
DisableSet Disables() const noexcept {
```

- **What:** What: disable mask aggregated from the live state verbs.
- **Low-level:** Low-level: Has(State) over NPC_HasState verbs.
- **Cost:** up to six verbs, no allocation.
- **Thread:** any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any tick phase that may read entities.
- **Price:** Costly — up to six verbs, no allocation.
- **Source:** —
- **Since:** —

## `dota::CNPC::States`

```cpp
StateSet States() const noexcept {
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

## `dota::CNPC::Has`

```cpp
bool Has(Tag t) const noexcept {
```

- **What:** What: true when any state in the tag holds on this unit (plan_v3 A-07:
- **Low-level:** Low-level: live NPC_HasState verbs first; on a miss, when the tag
- **Cost:** up to nine verbs on the fast path; the table path adds one NPC_GetModifiers verb plus one NameHash per active modifier; no allocation.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Costly — up to nine verbs on the fast path; the table path adds one NPC_GetModifiers verb plus one NameHash per active modifier; no allocation.
- **Source:** —
- **Since:** —

## `dota::CNPC::Sources`

```cpp
template <Buff B> fn::Option<CNPC> Sources() const noexcept {
```

- **What:** What: who applied buff B on this unit (plan_v3 A-07: t.Sources<X>).
- **Low-level:** Low-level: one NPC_GetModifierById verb plus one Modifier_GetCaster verb.
- **Cost:** up to two verbs; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Costly — up to two verbs; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::CNPC::Why`

```cpp
fn::Option<StateWhy> Why(State s) const noexcept;
```

- **What:** What: why a unit state holds (plan_v3 B5-1): whether the live state
- **Low-level:** Low-level: Has(State) plus one NPC_GetModifiers verb and one
- **Cost:** up to one modifier-list verb plus per-modifier verbs on the small candidate set; no allocation, no locks (32-modifier cap, same documented bound as Has(Tag)).
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Costly — up to one modifier-list verb plus per-modifier verbs on the small candidate set; no allocation, no locks (32-modifier cap, same documented bound as Has(Tag)).
- **Source:** —
- **Since:** —

## `dota::CNPC::Item`

```cpp
template <typename ItemT> fn::Option<ItemT> Item(bool include_backpack = false) const noexcept {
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

## `dota::CNPC::HasItemById`

```cpp
bool HasItemById(Hash32 item_id_hash, bool only_active_slots = true) const noexcept {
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

## `dota::CNPC::HasItem`

```cpp
template <typename ItemT> bool HasItem(bool include_backpack = false) const noexcept {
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

## `dota::CNPC::GetAbility`

```cpp
template <typename AbilityT> AbilityT GetAbility() const noexcept {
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

## `dota::CNPC::As`

```cpp
template <typename TargetT> fn::Option<TargetT> As() const noexcept {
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

## `dota::CNPC::GetItemByIndex`

```cpp
CItem GetItemByIndex(int32_t slot) const noexcept {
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

## `dota::CNPC::SwapItems`

```cpp
void SwapItems(Enum::InventorySlot from, Enum::InventorySlot to) const noexcept {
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

## `dota::CNPC::GetItemInSlot`

```cpp
CItem GetItemInSlot(Enum::InventorySlot slot) const noexcept {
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

## `dota::CNPC::AbilitiesInto`

```cpp
size_t AbilitiesInto(std::span<CAbility> out) const noexcept {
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

## `dota::CNPC::ItemsInto`

```cpp
size_t ItemsInto(std::span<CItem> out) const noexcept {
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

## `dota::CNPC::Inventory`

```cpp
CInventory Inventory() const noexcept;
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

## `dota::CNPC::ModifiersInto`

```cpp
size_t ModifiersInto(std::span<CModifier> out) const noexcept {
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

## `dota::CNPC::AbilitiesStream`

```cpp
UnitStream<CAbility, 64> AbilitiesStream() const noexcept;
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

## `dota::CNPC::ItemsStream`

```cpp
UnitStream<CItem, 64> ItemsStream() const noexcept;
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

## `dota::CNPC::ModifiersStream`

```cpp
UnitStream<CModifier, 64> ModifiersStream() const noexcept;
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

## `dota::CNPC::Abilities`

```cpp
[[deprecated( )]] std::span<const CAbility> Abilities() const noexcept {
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

## `dota::CNPC::Items`

```cpp
[[deprecated( )]] std::span<const CItem> Items() const noexcept {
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

## `dota::CNPC::Modifiers`

```cpp
[[deprecated( )]] std::span<const CModifier> Modifiers() const noexcept {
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

## `dota::CNPC::FindAbility`

```cpp
template <typename Pred> fn::Option<CAbility> FindAbility(Pred pred) const noexcept {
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

## `dota::CNPC::FindItem`

```cpp
template <typename Pred> fn::Option<CItem> FindItem(Pred pred) const noexcept {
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

## `dota::CNPC::Ability`

```cpp
[[deprecated( )]] CAbility Ability(std::string_view name) const noexcept {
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

## `dota::CNPC::GetAbility`

```cpp
[[deprecated( )]] CAbility GetAbility(std::string_view name) const noexcept {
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

## `dota::CNPC::GetAbilityByIndex`

```cpp
CAbility GetAbilityByIndex(int32_t index) const noexcept {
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

## `dota::CNPC::GetAbilityInSlot`

```cpp
CAbility GetAbilityInSlot(Enum::AbilitySlot slot) const noexcept {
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

## `dota::CNPC::SpellAmplification`

```cpp
fn::Option<float> SpellAmplification() const noexcept {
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

## `dota::CNPC::HullRadius`

```cpp
fn::Option<Distance> HullRadius() const noexcept {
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

## `dota::CNPC::PredictPos`

```cpp
Vec3 PredictPos(Duration ahead, bool clamp_path = false) const noexcept {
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

## `dota::CNPC::PredictPos`

```cpp
Vec3 PredictPos(float time_ahead, bool clamp_path = false) const noexcept {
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

## `dota::CNPC::PosIn`

```cpp
fn::Estimate<WorldPos> PosIn(Duration ahead) const noexcept {
```

- **What:** What: линейный прогноз позиции как значение с доверием (план v3 A-11).
- **Low-level:** Low-level: NPC_PredictPos + Velocity/IsDormant/Pos, без новых вербов.
- **Cost:** до четырёх вербов; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до четырёх вербов; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::CNPC::AllActions`

```cpp
std::span<const ActionInfo> AllActions() const noexcept {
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

## `dota::CNPC::Buff`

```cpp
[[deprecated( )]] CModifier Buff(std::string_view name) const noexcept {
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

## `dota::CNPC::GetModifier`

```cpp
[[deprecated( )]] CModifier GetModifier(std::string_view name) const noexcept {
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

## `dota::CNPC::HasModifier`

```cpp
[[deprecated( )]] bool HasModifier(std::string_view name) const noexcept {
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

## `dota::CNPC::BoundingRadius2D`

```cpp
Distance BoundingRadius2D() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flBoundingRadius (server)
- **Since:** —

## `dota::CNPC::CanSellItems`

```cpp
bool CanSellItems() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bCanSellItems (server)
- **Since:** —

## `dota::CNPC::GetAdditionalBattleMusicWeight`

```cpp
float GetAdditionalBattleMusicWeight() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flAdditionalBattleMusicWeight (server)
- **Since:** —

## `dota::CNPC::GetAggroTarget`

```cpp
Handle GetAggroTarget() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hAggroTarget (server)
- **Since:** —

## `dota::CNPC::GetCursorCastTarget`

```cpp
Handle GetCursorCastTarget() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hCursorTarget (server)
- **Since:** —

## `dota::CNPC::GetForceAttackTarget`

```cpp
Handle GetForceAttackTarget() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hForceAttackTarget (server)
- **Since:** —

## `dota::CNPC::GetCurrentActiveAbility`

```cpp
CAbility GetCurrentActiveAbility() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hActiveAbility (server)
- **Since:** —

## `dota::CNPC::GetAttackRangeBuffer`

```cpp
Distance GetAttackRangeBuffer() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iAttackRangeBuffer (server)
- **Since:** —

## `dota::CNPC::GetBaseAttackRange`

```cpp
Distance GetBaseAttackRange() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flBaseAttackRange (server)
- **Since:** —

## `dota::CNPC::GetAttacksPerSecond`

```cpp
float GetAttacksPerSecond() const noexcept {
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

## `dota::CNPC::GetDisplayAttackSpeed`

```cpp
float GetDisplayAttackSpeed() const noexcept {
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

## `dota::CNPC::GetIncreasedAttackSpeed`

```cpp
float GetIncreasedAttackSpeed() const noexcept {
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

## `dota::CNPC::GetBaseDayTimeVisionRange`

```cpp
Distance GetBaseDayTimeVisionRange() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iDayTimeVisionRange (server)
- **Since:** —

## `dota::CNPC::GetBaseNightTimeVisionRange`

```cpp
Distance GetBaseNightTimeVisionRange() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iNightTimeVisionRange (server)
- **Since:** —

## `dota::CNPC::GetBaseHealthRegen`

```cpp
float GetBaseHealthRegen() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flHealthRegen (server)
- **Since:** —

## `dota::CNPC::GetBaseMagicalResistanceValue`

```cpp
float GetBaseMagicalResistanceValue() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flMagicalResistanceValue (server)
- **Since:** —

## `dota::CNPC::GetBaseMaxHealth`

```cpp
dota::Health GetBaseMaxHealth() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Health
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flBaseMaxHealth (server)
- **Since:** —

## `dota::CNPC::GetBonusManaRegen`

```cpp
float GetBonusManaRegen() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flManaRegenGain (server)
- **Since:** —

## `dota::CNPC::GetCollisionPadding`

```cpp
Distance GetCollisionPadding() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Distance
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flCollisionPadding (server)
- **Since:** —

## `dota::CNPC::GetPaddedCollisionRadius`

```cpp
fn::Option<Distance> GetPaddedCollisionRadius() const noexcept {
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

## `dota::CNPC::GetCreationTime`

```cpp
Duration GetCreationTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flCreationTime (server)
- **Since:** —

## `dota::CNPC::GetLastAttackTime`

```cpp
Duration GetLastAttackTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flLastAttackTime (server)
- **Since:** —

## `dota::CNPC::GetLastDamageTime`

```cpp
Duration GetLastDamageTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flLastDamageTime (server)
- **Since:** —

## `dota::CNPC::GetLastIdleChangeTime`

```cpp
Duration GetLastIdleChangeTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flLastIdleChangeTime (server)
- **Since:** —

## `dota::CNPC::TimeUntilNextAttack`

```cpp
Duration TimeUntilNextAttack() const noexcept {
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

## `dota::CNPC::AttackReady`

```cpp
bool AttackReady() const noexcept {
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

## `dota::CNPC::GetOpposingTeamNumber`

```cpp
int32_t GetOpposingTeamNumber() const noexcept {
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

## `dota::CNPC::IsOpposingTeam`

```cpp
bool IsOpposingTeam(int32_t team_number) const noexcept {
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

## `dota::CNPC::IsOpposingTeam`

```cpp
bool IsOpposingTeam(Enum::TeamNum team) const noexcept {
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

## `dota::CNPC::GetInitialGoalEntity`

```cpp
Handle GetInitialGoalEntity() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hGoalEntity (server)
- **Since:** —

## `dota::CNPC::GetInitialGoalPosition`

```cpp
Vec3 GetInitialGoalPosition() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_vInitialGoalPosition (server)
- **Since:** —

## `dota::CNPC::GetMainControllingPlayer`

```cpp
int32_t GetMainControllingPlayer() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nSoleControllingPlayer (server)
- **Since:** —

## `dota::CNPC::GetPlayerOwnerID`

```cpp
int32_t GetPlayerOwnerID() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nPlayerOwnerID (server)
- **Since:** —

## `dota::CNPC::GetMustReachEachGoalEntity`

```cpp
bool GetMustReachEachGoalEntity() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bMustReachEachGoalEntity (server)
- **Since:** —

## `dota::CNPC::GetNeverMoveToClearSpace`

```cpp
bool GetNeverMoveToClearSpace() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bNeverMoveToClearSpace (server)
- **Since:** —

## `dota::CNPC::HasInventory`

```cpp
bool HasInventory() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bHasInventory (server)
- **Since:** —

## `dota::CNPC::HasAttackCapability`

```cpp
bool HasAttackCapability() const noexcept {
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

## `dota::CNPC::HasFlyMovementCapability`

```cpp
bool HasFlyMovementCapability() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_eMovementCapability (server)
- **Since:** —

## `dota::CNPC::HasGroundMovementCapability`

```cpp
bool HasGroundMovementCapability() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_eMovementCapability (server)
- **Since:** —

## `dota::CNPC::HasMovementCapability`

```cpp
bool HasMovementCapability() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_eMovementCapability (server)
- **Since:** —

## `dota::CNPC::IsBlind`

```cpp
bool IsBlind() const noexcept { return HasState(detail::kNpcStateBlind); }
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

## `dota::CNPC::IsBlockDisabled`

```cpp
bool IsBlockDisabled() const noexcept {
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

## `dota::CNPC::IsCommandRestricted`

```cpp
bool IsCommandRestricted() const noexcept {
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

## `dota::CNPC::IsDominated`

```cpp
bool IsDominated() const noexcept {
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

## `dota::CNPC::IsEvadeDisabled`

```cpp
bool IsEvadeDisabled() const noexcept {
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

## `dota::CNPC::IsFrozen`

```cpp
bool IsFrozen() const noexcept { return HasState(detail::kNpcStateFrozen); }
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

## `dota::CNPC::IsLowAttackPriority`

```cpp
bool IsLowAttackPriority() const noexcept {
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

## `dota::CNPC::IsNightmared`

```cpp
bool IsNightmared() const noexcept {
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

## `dota::CNPC::IsOutOfGame`

```cpp
bool IsOutOfGame() const noexcept {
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

## `dota::CNPC::IsSpeciallyDeniable`

```cpp
bool IsSpeciallyDeniable() const noexcept {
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

## `dota::CNPC::IsUnableToMiss`

```cpp
bool IsUnableToMiss() const noexcept {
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

## `dota::CNPC::IsUnselectable`

```cpp
bool IsUnselectable() const noexcept {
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

## `dota::CNPC::IsUntargetable`

```cpp
bool IsUntargetable() const noexcept {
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

## `dota::CNPC::PassivesDisabled`

```cpp
bool PassivesDisabled() const noexcept {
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

## `dota::CNPC::IsPhantom`

```cpp
bool IsPhantom() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsPhantom (server)
- **Since:** —

## `dota::CNPC::IsRealHero`

```cpp
bool IsRealHero() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsRealHero (server)
- **Since:** —

## `dota::CNPC::UnitCanRespawn`

```cpp
bool UnitCanRespawn() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bCanRespawn (server)
- **Since:** —

## `dota::CNPC::ProvidesVision`

```cpp
bool ProvidesVision() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bPrevProvidesVision (server)
- **Since:** —

## `dota::CNPC::IsCreature`

```cpp
bool IsCreature() const noexcept {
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

## `dota::CNPC::ResolveTreeCutter`

```cpp
private: CAbility ResolveTreeCutter() const noexcept {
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

## `dota::CNPC::MoveTo`

```cpp
public: void MoveTo(Vector pos, bool queue = false, bool execute_fast = false) const noexcept {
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

## `dota::CNPC::MoveTo`

```cpp
void MoveTo(Vector pos, Enum::OrderPriority prio, bool queue = false, bool execute_fast = false) const noexcept {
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

## `dota::CNPC::AttackMoveTo`

```cpp
void AttackMoveTo(WorldPos pos, bool queue = false) const noexcept {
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

## `dota::CNPC::PatrolTo`

```cpp
void PatrolTo(WorldPos pos, bool queue = false) const noexcept {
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

## `dota::CNPC::MoveToDirection`

```cpp
void MoveToDirection(WorldPos pos, bool queue = false) const noexcept {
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

## `dota::CNPC::PickUpItem`

```cpp
void PickUpItem(CEntity physical_item, bool queue = false) const noexcept {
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

## `dota::CNPC::PickUpRune`

```cpp
void PickUpRune(CEntity rune, bool queue = false) const noexcept {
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

## `dota::CNPC::TrainAbility`

```cpp
void TrainAbility(CAbility ab, bool queue = false) const noexcept {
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

## `dota::CNPC::MoveToTarget`

```cpp
void MoveToTarget(const CNPC &target, bool queue = false) const noexcept {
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

## `dota::CNPC::MoveToTarget`

```cpp
void MoveToTarget(const CNPC &target, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CNPC::Taunt`

```cpp
void Taunt(bool queue = false) const noexcept {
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

## `dota::CNPC::Taunt`

```cpp
void Taunt(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CNPC::PingAbility`

```cpp
void PingAbility(CAbility ab, bool queue = false) const noexcept {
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

## `dota::CNPC::Continue`

```cpp
void Continue(bool queue = false) const noexcept {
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

## `dota::CNPC::CancelVectorTarget`

```cpp
void CancelVectorTarget(bool queue = false) const noexcept {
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

## `dota::CNPC::CastRiverPaint`

```cpp
void CastRiverPaint(WorldPos pos, bool queue = false) const noexcept {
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

## `dota::CNPC::PregameAdjustItemAssignment`

```cpp
void PregameAdjustItemAssignment(int32_t assignment, bool queue = false) const noexcept {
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

## `dota::CNPC::MoveRelative`

```cpp
void MoveRelative(Vector offset, bool queue = false) const noexcept {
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

## `dota::CNPC::MoveRelative`

```cpp
void MoveRelative(Vector offset, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CNPC::Attack`

```cpp
void Attack(const CNPC &target, bool queue = false) const noexcept {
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

## `dota::CNPC::Attack`

```cpp
void Attack(const CNPC &target, Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CNPC::AttackTarget`

```cpp
void AttackTarget(const CNPC &target, bool queue = false, bool execute_fast = false) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hAttackTarget (server)
- **Since:** —

## `dota::CNPC::AttackTarget`

```cpp
void AttackTarget(const CNPC &target, Enum::OrderPriority prio, bool queue = false, bool execute_fast = false) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hAttackTarget (server)
- **Since:** —

## `dota::CNPC::AttackTarget`

```cpp
Handle AttackTarget() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hAttackTarget (server)
- **Since:** —

## `dota::CNPC::CurrentOrder`

```cpp
QueuedOrder CurrentOrder() const noexcept {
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

## `dota::CNPC::HoldPosition`

```cpp
void HoldPosition(bool queue = false) const noexcept {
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

## `dota::CNPC::HoldPosition`

```cpp
void HoldPosition(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CNPC::Is`

```cpp
template <typename TargetT> bool Is() const noexcept {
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

## `dota::CNPC::AttackCapability`

```cpp
Enum::AttackCapability AttackCapability() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iAttackCapabilities (server)
- **Since:** —

## `dota::CNPC::IsRanged`

```cpp
bool IsRanged() const noexcept {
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

## `dota::CNPC::IsMelee`

```cpp
bool IsMelee() const noexcept { return !IsRanged(); }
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

## `dota::CNPC::IsAncient`

```cpp
bool IsAncient() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsAncient (server)
- **Since:** —

## `dota::CNPC::IsNeutralCreep`

```cpp
bool IsNeutralCreep() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsNeutralUnitType (server)
- **Since:** —

## `dota::CNPC::IsSummoned`

```cpp
bool IsSummoned() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsSummoned (server)
- **Since:** —

## `dota::CNPC::IsBoss`

```cpp
bool IsBoss() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsBossCreature (server)
- **Since:** —

## `dota::CNPC::IsLaneCreep`

```cpp
bool IsLaneCreep() const noexcept {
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

## `dota::CNPC::IsCreep`

```cpp
bool IsCreep() const noexcept { return IsLaneCreep() || IsNeutralCreep(); }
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

## `dota::CNPC::IsTower`

```cpp
bool IsTower() const noexcept {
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

## `dota::CNPC::BaseAttackDamageMin`

```cpp
Damage BaseAttackDamageMin() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Damage
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iDamageMin (server)
- **Since:** —

## `dota::CNPC::BaseAttackDamageMax`

```cpp
Damage BaseAttackDamageMax() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Damage
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iDamageMax (server)
- **Since:** —

## `dota::CNPC::BonusAttackDamage`

```cpp
Damage BonusAttackDamage() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Damage
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iDamageBonus (server)
- **Since:** —

## `dota::CNPC::AttackDamageMin`

```cpp
Damage AttackDamageMin() const noexcept {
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

## `dota::CNPC::AttackDamageMax`

```cpp
Damage AttackDamageMax() const noexcept {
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

## `dota::CNPC::AttackDamageAvg`

```cpp
Damage AttackDamageAvg() const noexcept {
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

## `dota::CNPC::BaseAttackTime`

```cpp
Duration BaseAttackTime() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flBaseAttackTime (server)
- **Since:** —

## `dota::CNPC::BaseAttackSpeed`

```cpp
int32_t BaseAttackSpeed() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iBaseAttackSpeed (server)
- **Since:** —

## `dota::CNPC::AttackSpeed`

```cpp
float AttackSpeed() const noexcept {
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

## `dota::CNPC::TurnRate`

```cpp
float TurnRate() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flTurnRate (server)
- **Since:** —

## `dota::CNPC::TurnTime`

```cpp
Duration TurnTime(WorldPos target) const noexcept {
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

## `dota::CNPC::HasLinkensProtected`

```cpp
bool HasLinkensProtected() const noexcept {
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

## `dota::CNPC::HasSpellReflect`

```cpp
bool HasSpellReflect() const noexcept {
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

## `dota::CNPC::HasBladeMail`

```cpp
bool HasBladeMail() const noexcept {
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

## `dota::CNPC::IsUnkillable`

```cpp
bool IsUnkillable() const noexcept {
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

## `dota::CNPC::AttackPoint`

```cpp
Duration AttackPoint() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::AttackPoint (server)
- **Since:** —

## `dota::CNPC::ProjectileSpeed`

```cpp
float ProjectileSpeed() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::ProjectileSpeed (server); offline fields::ProjectileSpeedInt (server)
- **Since:** —

## `dota::CNPC::SecondsPerAttack`

```cpp
Duration SecondsPerAttack() const noexcept {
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

## `dota::CNPC::TimeToFace`

```cpp
Duration TimeToFace(WorldPos target) const noexcept {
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

## `dota::CNPC::IsWaitingToSpawn`

```cpp
bool IsWaitingToSpawn() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::WaitingToSpawn (server)
- **Since:** —

## `dota::CNPC::IsLinkensProtected`

```cpp
bool IsLinkensProtected() const noexcept { return HasLinkensProtected(); }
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

## `dota::CNPC::ArmorDamageMultiplier`

```cpp
float ArmorDamageMultiplier() const noexcept {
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

## `dota::CNPC::MagicalDamageMultiplier`

```cpp
float MagicalDamageMultiplier() const noexcept {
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

## `dota::CNPC::AttackRangeBonus`

```cpp
float AttackRangeBonus() const noexcept {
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

## `dota::CNPC::CastRangeBonus`

```cpp
float CastRangeBonus() const noexcept {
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

## `dota::CNPC::SpellAmp`

```cpp
float SpellAmp() const noexcept {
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

## `dota::CNPC::Velocity`

```cpp
Vec3 Velocity() const noexcept {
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

## `dota::CNPC::Shields`

```cpp
SpellShield Shields() const noexcept {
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

## `dota::CNPC::TrueDamage`

```cpp
Damage TrueDamage(const CNPC &target, bool maximum = false) const noexcept;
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

## `dota::CNPC::MeasureAttack`

```cpp
AttackClock MeasureAttack(const CEntity &target) const noexcept;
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

## `dota::CNPC::ApplyDamage`

```cpp
DamagePacket ApplyDamage(const CNPC &target, Damage raw, Enum::DamageType type) const noexcept;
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

## `dota::CNPC::AttackLandingTime`

```cpp
Duration AttackLandingTime(CEntity target) const noexcept {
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

## `dota::CNPC::EstimatedAttackDamageTo`

```cpp
Damage EstimatedAttackDamageTo(const CNPC &target, bool use_min_damage = true) const noexcept {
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

## `dota::CNPC::IsDenyable`

```cpp
bool IsDenyable() const noexcept { return IsAlive() && HealthPct() < 0.5f; }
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

## `dota::CNPC::GoldBountyMin`

```cpp
int32_t GoldBountyMin() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iGoldBountyMin (server)
- **Since:** —

## `dota::CNPC::GoldBountyMax`

```cpp
int32_t GoldBountyMax() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iGoldBountyMax (server)
- **Since:** —

## `dota::CNPC::GoldBountyAvg`

```cpp
int32_t GoldBountyAvg() const noexcept {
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

## `dota::CNPC::XPBounty`

```cpp
int32_t XPBounty() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iXPBounty (server)
- **Since:** —

## `dota::CNPC::Stop`

```cpp
void Stop(bool queue = false) const noexcept {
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

## `dota::CNPC::Stop`

```cpp
void Stop(Enum::OrderPriority prio, bool queue = false) const noexcept {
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

## `dota::CNPC::MoveTo`

```cpp
void MoveTo(Vector pos, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::MoveToTarget`

```cpp
void MoveToTarget(const CNPC &target, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::AttackMoveTo`

```cpp
void AttackMoveTo(Vector pos, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::AttackTarget`

```cpp
void AttackTarget(const CNPC &target, orders::OrderOpts opts) const noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_hAttackTarget (server)
- **Since:** —

## `dota::CNPC::MoveToDirection`

```cpp
void MoveToDirection(Vector pos, Vector dir, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::Patrol`

```cpp
void Patrol(Vector pos, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::VectorTargetPosition`

```cpp
void VectorTargetPosition(Vector pos, Vector dir, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::PickUpItem`

```cpp
void PickUpItem(CEntity item, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::PickUpRune`

```cpp
void PickUpRune(CEntity rune, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::InteractWithTarget`

```cpp
void InteractWithTarget(const CNPC &target, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::PurchaseItem`

```cpp
void PurchaseItem(int32_t item_id, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::TakeItemFromNeutralItemStash`

```cpp
void TakeItemFromNeutralItemStash(int32_t slot, orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::Hold`

```cpp
void Hold() const noexcept;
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

## `dota::CNPC::Hold`

```cpp
void Hold(orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::Stop`

```cpp
void Stop(orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::Taunt`

```cpp
void Taunt(orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::Buyback`

```cpp
void Buyback() const noexcept;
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

## `dota::CNPC::Buyback`

```cpp
void Buyback(orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::Glyph`

```cpp
void Glyph() const noexcept;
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

## `dota::CNPC::Glyph`

```cpp
void Glyph(orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::Radar`

```cpp
void Radar() const noexcept;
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

## `dota::CNPC::Radar`

```cpp
void Radar(orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::Continue`

```cpp
void Continue(orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::CancelVectorTarget`

```cpp
void CancelVectorTarget(orders::OrderOpts opts) const noexcept;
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

## `dota::CNPC::UnitTypeFlags`

```cpp
Enum::UnitTypeFlags UnitTypeFlags() const noexcept {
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

## `dota::CNPC::IsStructure`

```cpp
bool IsStructure() const noexcept {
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

## `dota::CNPC::IsFort`

```cpp
bool IsFort() const noexcept {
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

## `dota::CNPC::IsBarracks`

```cpp
bool IsBarracks() const noexcept {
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

## `dota::CNPC::StateDuration`

```cpp
Duration StateDuration(Enum::ModifierState state) const noexcept {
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

## `dota::CNPC::AttachmentPos`

```cpp
Vector AttachmentPos(Enum::AttachmentId attach) const noexcept {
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

## `dota::CNPC::HasScepter`

```cpp
bool HasScepter() const noexcept {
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

## `dota::CNPC::HasShard`

```cpp
bool HasShard() const noexcept {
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

## `dota::CNPC::IsInRangeOfShop`

```cpp
bool IsInRangeOfShop(Enum::ShopType shop = Enum::ShopType::None, bool specific = false) const noexcept {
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

## `dota::CNPC::AsTower`

```cpp
inline CTower AsTower() const noexcept;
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

## `dota::Why`

```cpp
inline fn::Option<StateWhy> CNPC::Why(State s) const noexcept {
```

- **What:** What: Why() body, see the CNPC::Why declaration above for the contract.
- **Low-level:** Low-level: same verbs as the declaration documents.
- **Cost:** no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::CHero::GetCurrentLevel`

```cpp
int32_t GetCurrentLevel() const noexcept {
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

## `dota::CHero::GetAbilityPoints`

```cpp
int32_t GetAbilityPoints() const noexcept {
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

## `dota::CHero::GetStrengthTotal`

```cpp
float GetStrengthTotal() const noexcept {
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

## `dota::CHero::GetAgilityTotal`

```cpp
float GetAgilityTotal() const noexcept {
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

## `dota::CHero::GetIntellectTotal`

```cpp
float GetIntellectTotal() const noexcept {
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

## `dota::CHero::GetRecentDamage`

```cpp
int32_t GetRecentDamage() const noexcept {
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

## `dota::CHero::IsClone`

```cpp
bool IsClone() const noexcept {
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

## `dota::CHero::OriginalHero`

```cpp
CHero OriginalHero() const noexcept { return GetReplicatingOtherHeroModel(); }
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

## `dota::CHero::GetReplicatingOtherHeroModel`

```cpp
CHero GetReplicatingOtherHeroModel() const noexcept {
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

## `dota::CHero::GetFacetID`

```cpp
int32_t GetFacetID() const noexcept {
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

## `dota::CHero::Talents`

```cpp
std::span<const AbilityId> Talents() const noexcept {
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

## `dota::CHero::HasTalent`

```cpp
bool HasTalent(AbilityId talent) const noexcept {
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

## `dota::CHero::Facets`

```cpp
std::span<const db::HeroFacetSpec> Facets() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** db::HeroFacetSpec
- **Since:** —

## `dota::CHero::Name`

```cpp
fn::Option<std::string_view> Name() const noexcept {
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

## `dota::CHero::Description`

```cpp
fn::Option<std::string_view> Description() const noexcept {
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

## `dota::CHero::PlayerID`

```cpp
int32_t PlayerID() const noexcept {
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

## `dota::CHero::CurrentXP`

```cpp
int32_t CurrentXP() const noexcept { return Field<fields::CurrentXP>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::CurrentXP
- **Since:** —

## `dota::CHero::BaseStrength`

```cpp
float BaseStrength() const noexcept { return Field<fields::Strength>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::Strength
- **Since:** —

## `dota::CHero::BaseAgility`

```cpp
float BaseAgility() const noexcept { return Field<fields::Agility>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::Agility
- **Since:** —

## `dota::CHero::BaseIntellect`

```cpp
float BaseIntellect() const noexcept { return Field<fields::Intellect>(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** fields::Intellect
- **Since:** —

## `dota::CHero::PrimaryAttribute`

```cpp
db::HeroAttr PrimaryAttribute() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::PrimaryAttribute (server); db::HeroAttr
- **Since:** —

## `dota::CHero::RespawnRemaining`

```cpp
Duration RespawnRemaining() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::RespawnTime (server)
- **Since:** —

## `dota::CHero::Sheet`

```cpp
HeroSheet Sheet() const noexcept {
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

## `dota::CHero::BestLinkensPopper`

```cpp
fn::Option<CItem> BestLinkensPopper(const CNPC &target) const noexcept {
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

## `dota::CHero::TalentIsLearned`

```cpp
bool TalentIsLearned(int32_t talent_idx) const noexcept {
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

## `dota::CHero::TalentIsLearned`

```cpp
bool TalentIsLearned(AbilityId talent) const noexcept {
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

## `dota::CHero::LearnTalent`

```cpp
void LearnTalent(AbilityId talent, bool queue = false) const noexcept {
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

## `dota::CHero::TalentAt`

```cpp
fn::Option<TalentBranch> TalentAt(int32_t level) const noexcept {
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

## `dota::CHero::Ultimate`

```cpp
CAbility Ultimate() const noexcept {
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

## `dota::GetAbility`

```cpp
inline CAbility CModifier::GetAbility() const noexcept {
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

## `dota::GetCaster`

```cpp
inline CNPC CModifier::GetCaster() const noexcept {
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

## `dota::GetParent`

```cpp
inline CNPC CModifier::GetParent() const noexcept {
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

## `dota::Ability`

```cpp
inline CAbility CModifier::Ability() const noexcept { return GetAbility(); }
```

- **What:** What: short-spelling body, see CModifier::Ability() declaration.
- **Low-level:** Low-level: same verb as GetAbility(); no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::Caster`

```cpp
inline CNPC CModifier::Caster() const noexcept { return GetCaster(); }
```

- **What:** What: short-spelling body, see CModifier::Caster() declaration.
- **Low-level:** Low-level: same verb as GetCaster(); no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::Parent`

```cpp
inline CNPC CModifier::Parent() const noexcept { return GetParent(); }
```

- **What:** What: short-spelling body, see CModifier::Parent() declaration.
- **Low-level:** Low-level: same verb as GetParent(); no extra cost.
- **Cost:** no allocation, no extra verbs, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — no allocation, no extra verbs, no locks.
- **Source:** —
- **Since:** —

## `dota::AuraOwner`

```cpp
inline CNPC CModifier::AuraOwner() const noexcept {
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

## `dota::GetOwnerNPC`

```cpp
inline CNPC CAbility::GetOwnerNPC() const noexcept {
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

## `dota::State`

```cpp
inline AbilityState CAbility::State() const noexcept {
```

- **What:** What: one-call cast verdict for this ability (plan_v3 A-06). Mirrors Judge
- **Low-level:** Low-level: owner + self reads only (no host order verbs).
- **Cost:** a few verbs, no allocation, no locks.
- **Thread:** game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** Costly — a few verbs, no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::GiveTo`

```cpp
inline void CItem::GiveTo(const CNPC &ally, bool queue) const noexcept {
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

## `dota::Cast`

```cpp
inline void CAbility::Cast(const CNPC &target, bool queue) const noexcept {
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

## `dota::Cast`

```cpp
inline void CAbility::Cast(const CNPC &target, Enum::OrderPriority prio, bool queue) const noexcept {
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

## `dota::CastTarget`

```cpp
inline void CAbility::CastTarget(const CNPC &target, bool queue, bool push, bool execute_fast, int32_t prio) const noexcept {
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

## `dota::CastTarget`

```cpp
inline void CAbility::CastTarget(const CNPC &target, Enum::OrderPriority prio, bool queue, bool push, bool execute_fast) const noexcept {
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

## `dota::CastTarget`

```cpp
inline void CAbility::CastTarget(const CNPC &target, bool queue, bool push, bool execute_fast, Enum::OrderPriority prio) const noexcept {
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

## `dota::CastSmart`

```cpp
inline bool CAbility::CastSmart(const CNPC &target, Enum::OrderPriority prio) const noexcept {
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

## `dota::GetHeroesInRadiusInto`

```cpp
inline size_t CEntity::GetHeroesInRadiusInto(std::span<CHero> out, float radius, Enum::TeamType type, bool omit_illusions, bool omit_dormant) const noexcept {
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

## `dota::GetHeroesInRadiusInto`

```cpp
inline size_t CEntity::GetHeroesInRadiusInto(std::span<CHero> out, Distance radius, Enum::TeamType type, bool omit_illusions, bool omit_dormant) const noexcept {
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

## `dota::GetHeroesInRadius`

```cpp
inline std::span<const CHero> CEntity::GetHeroesInRadius(float radius, Enum::TeamType type, bool omit_illusions, bool omit_dormant) const noexcept {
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

## `dota::GetHeroesInRadius`

```cpp
inline std::span<const CHero> CEntity::GetHeroesInRadius(Distance radius, Enum::TeamType type, bool omit_illusions, bool omit_dormant) const noexcept {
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

## `dota::Log::Debug`

```cpp
inline void Debug(std::string_view msg) noexcept {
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

## `dota::Log::Info`

```cpp
inline void Info(std::string_view msg) noexcept {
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

## `dota::Log::Warn`

```cpp
inline void Warn(std::string_view msg) noexcept {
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

## `dota::Log::Error`

```cpp
inline void Error(std::string_view msg) noexcept {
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

## `dota::Log::Fatal`

```cpp
inline void Fatal(std::string_view msg) noexcept {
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

## `dota::TrueDamage`

```cpp
inline Damage CNPC::TrueDamage(const CNPC &target, bool maximum) const noexcept {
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

## `dota::MeasureAttack`

```cpp
inline AttackClock CNPC::MeasureAttack(const CEntity &target) const noexcept {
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

## `dota::ApplyDamage`

```cpp
inline DamagePacket CNPC::ApplyDamage(const CNPC &target, Damage raw, Enum::DamageType type) const noexcept {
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

## `dota::DeliveryDelay`

```cpp
inline Duration CAbility::DeliveryDelay(const CNPC &caster, WorldPos target) const noexcept {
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

## `dota::Judge`

```cpp
inline CastReport CAbility::Judge(const CNPC &caster) const noexcept {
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

## `dota::JudgeOn`

```cpp
inline CastReport CAbility::JudgeOn(const CNPC &caster, const CNPC &target, Distance buffer) const noexcept {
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

## `dota::DealtTo`

```cpp
inline DamagePacket CAbility::DealtTo(const CNPC &caster, const CNPC &target) const noexcept {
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

## `dota::WillKill`

```cpp
inline bool CAbility::WillKill(const CNPC &caster, const CNPC &target) const noexcept {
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

## `dota::CheckCast`

```cpp
inline CastError CAbility::CheckCast(const CNPC &caster, const CNPC &target) const noexcept {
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

## `dota::CheckCast`

```cpp
inline CastError CAbility::CheckCast(const CNPC &target) const noexcept {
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

## `dota::CanCast`

```cpp
inline fn::Result<bool, CastError> CAbility::CanCast(const CNPC &caster, const CNPC &target) const noexcept {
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

## `dota::CanCast`

```cpp
inline fn::Result<bool, CastError> CAbility::CanCast(const CNPC &target) const noexcept {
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

## `dota::Storage::SetRoot`

```cpp
public: static void SetRoot(const char *root) noexcept {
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

## `dota::Storage::GetRoot`

```cpp
static const char *GetRoot() noexcept {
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

## `dota::Storage::Get`

```cpp
static bool Get(uint32_t key, void *out, size_t size, size_t *out_size = nullptr) noexcept {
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

## `dota::Storage::Set`

```cpp
static bool Set(uint32_t key, const void *data, size_t size) noexcept {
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

## `dota::Storage::GetT`

```cpp
template <typename T> static bool GetT(uint32_t key, T &out) noexcept {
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

## `dota::Storage::SetT`

```cpp
template <typename T> static bool SetT(uint32_t key, const T &value) noexcept {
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

## `dota::Http::Get`

```cpp
public: static bool Get(const char *url, char *out, size_t out_len, size_t *out_used = nullptr) noexcept {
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

## `dota::Http::Request`

```cpp
static bool Request(HttpMethod method, const char *url, const char *body, char *out, size_t out_len, size_t *out_used = nullptr) noexcept {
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