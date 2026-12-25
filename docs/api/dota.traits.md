# API: `sdk/include/dota/traits.hpp`

## `dota::traits::INuke::Hash`

```cpp
static constexpr Hash32 kAbilityDamageKey = Hash();
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::INuke::EffectiveDamage`

```cpp
float EffectiveDamage(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::INuke::EffectiveDamageTyped`

```cpp
Damage EffectiveDamageTyped(CNPC target) const noexcept {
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

## `dota::traits::INuke::TimeToImpact`

```cpp
float TimeToImpact(Vector target_pos) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::IDisable::EffectiveDuration`

```cpp
float EffectiveDuration(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::IDisable::EffectiveDurationTyped`

```cpp
Duration EffectiveDurationTyped(CNPC target) const noexcept {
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

## `dota::traits::IShieldOrSave::AbsorbCapacity`

```cpp
float AbsorbCapacity() const noexcept { return absorb_capacity; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::IShieldOrSave::AbsorbCapacityTyped`

```cpp
Health AbsorbCapacityTyped() const noexcept { return Health{static_cast<int32_t>(absorb_capacity)}; }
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

## `dota::traits::IDisplacement::MaxReach`

```cpp
float MaxReach() const noexcept { return max_reach; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::IDisplacement::MaxReachTyped`

```cpp
Distance MaxReachTyped() const noexcept { return Distance{max_reach}; }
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

## `dota::traits::IDisplacement::DodgesProjectiles`

```cpp
bool DodgesProjectiles() const noexcept { return dodges_projectiles; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::IHeal::EffectiveHeal`

```cpp
float EffectiveHeal(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::IHeal::EffectiveHealTyped`

```cpp
Health EffectiveHealTyped(CNPC target) const noexcept {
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

## `dota::traits::IManaRestore::Amount`

```cpp
float Amount() const noexcept { return base_mana; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::traits::IManaRestore::AmountTyped`

```cpp
Mana AmountTyped() const noexcept { return Mana{base_mana}; }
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

## `dota::QueryCapabilitiesInto`

```cpp
template <typename TraitT> inline size_t CNPC::QueryCapabilitiesInto(std::span<TraitT> out, bool only_castable) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::QueryCapabilitiesVec`

```cpp
template <typename TraitT> inline fn::Vec<TraitT, 32> CNPC::QueryCapabilitiesVec(bool only_castable) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::QueryCapabilities`

```cpp
template <typename TraitT> [[deprecated( )]] inline std::span<const TraitT> CNPC::QueryCapabilities(bool only_castable) const noexcept {
```

- **What:** TODO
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