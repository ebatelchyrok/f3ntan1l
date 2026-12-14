# API: `sdk/include/dota/low.hpp`

## `dota::low::Offset`

```cpp
inline int32_t Offset(std::string_view module, std::string_view cls, std::string_view field) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::OffsetByHash`

```cpp
inline int32_t OffsetByHash(Hash32 mod, Hash32 cls, Hash32 field) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::GetField`

```cpp
template <typename T> inline fn::Option<T> GetField(Handle h, Hash32 mod, Hash32 field) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::GetField`

```cpp
template <typename T> inline fn::Option<T> GetField(Handle h, Hash32 mod, std::span<const Hash32> chain) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::SetField`

```cpp
template <typename T> inline bool SetField(Handle h, Hash32 mod, Hash32 field, const T &val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::kClientMod`

```cpp
inline constexpr Hash32 kClientMod() noexcept { return Hash(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::IsA`

```cpp
inline bool IsA(Handle h, Hash32 mod, Hash32 class_hash) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::ClassName`

```cpp
inline std::string_view ClassName(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::NameHash`

```cpp
inline Hash32 NameHash(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::EmitOrder`

```cpp
inline void EmitOrder(const OrderEvent &ev, int32_t priority, uint32_t ttl_ms) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::EmitAbilityOrder`

```cpp
inline void EmitAbilityOrder(Handle issuer, Handle ability, OrderType order, Handle target_unit, Vec3 target_pos, bool queue, int32_t priority, uint32_t ttl_ms) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::SnapshotNow`

```cpp
inline SnapshotTick SnapshotNow() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::LocalHero`

```cpp
inline Handle LocalHero() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::HeroesInRadiusInto`

```cpp
inline size_t HeroesInRadiusInto(Vec3 center, float radius, Enum::TeamNum team, Enum::TeamType type, std::span<Handle> out, bool omit_illusions = true, bool omit_dormant = true) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::CreepsInto`

```cpp
inline size_t CreepsInto(std::span<Handle> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::AbilitiesInto`

```cpp
inline size_t AbilitiesInto(Handle npc, std::span<Handle> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::UnitAlive`

```cpp
inline bool UnitAlive(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::UnitDormant`

```cpp
inline bool UnitDormant(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::UnitTeam`

```cpp
inline Enum::TeamNum UnitTeam(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::UnitPos`

```cpp
inline Vec3 UnitPos(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::UnitHealth`

```cpp
inline int32_t UnitHealth(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::NpcMana`

```cpp
inline float NpcMana(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::NpcMaxMana`

```cpp
inline float NpcMaxMana(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::AbilityReady`

```cpp
inline bool AbilityReady(Handle ab) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::AbilityIsCastable`

```cpp
inline bool AbilityIsCastable(Handle ab, float owner_mana) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::AbilityCost`

```cpp
inline float AbilityCost(Handle ab) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::AbilityRange`

```cpp
inline float AbilityRange(Handle ab) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::AbilityCastPoint`

```cpp
inline float AbilityCastPoint(Handle ab) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::HasState`

```cpp
inline bool HasState(Handle h, Enum::ModifierState state) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::HasModifier`

```cpp
inline bool HasModifier(Handle h, Hash32 buff_id) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::ItemById`

```cpp
inline Handle ItemById(Handle npc, Hash32 item_id, bool only_active_slots = true) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::NpcArmor`

```cpp
inline float NpcArmor(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::HullRadius`

```cpp
inline fn::Option<float> HullRadius(Handle h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::PredictPos`

```cpp
inline Vec3 PredictPos(Handle h, float ahead_sec, bool clamp_path = false) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::Traversable`

```cpp
inline bool Traversable(Vec3 pos) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::low::PredictHp`

```cpp
inline float PredictHp(Handle target, float ahead_sec) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
