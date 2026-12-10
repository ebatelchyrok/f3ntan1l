// SAM-90: compile-time probes for the strict type system (ST-01..12).
//
// Positive half: static_assert on same-type ops, literals and explicit
// projections. Negative half: static_assert(!requires {...}) — adding any
// implicit cross-unit operator or ID conversion breaks the matching line.
// Same !requires idiom as fentanyl_sdk_tests.cpp. Wired into CI through the
// `static_typing` target in tests/BUCK (no main, never linked alone).
//
// ST-01..07 unit scalars, ST-08 no cross-unit mixing, ST-09 strong IDs,
// ST-10 SpecialKey, ST-11 8-byte wrappers, ST-12 trivially copyable + vtable.

#include <dota/core_entities.hpp>
#include <dota/core_objects.hpp>
#include <dota/units.hpp>

#include <compare>
#include <cstdint>
#include <type_traits>

namespace {

using namespace dota;
using namespace dota::literals;

// ST-01 Distance: same-type arithmetic/comparison only, explicit from float.
static_assert(requires(Distance a, Distance b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 900.0f;
  a <=> b;
  a < 900_u;
});
static_assert(std::is_constructible_v<Distance, float>);
static_assert(!std::is_convertible_v<float, Distance>);

// ST-02 Duration: same, plus the only clock projections stay explicit.
static_assert(requires(Duration a, Duration b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 1.9f;
  a <=> b;
  a < 1.9_s;
});
static_assert(std::is_constructible_v<Duration, Seconds>);
static_assert(!std::is_convertible_v<Seconds, Duration>);
static_assert(requires(Duration a) { a.ToSeconds(); });

// ST-03 Damage.
static_assert(requires(Damage a, Damage b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 180.0f;
  a <=> b;
  a < 180_dmg;
});

// ST-04 Mana: comparisons against float are fine, arithmetic is not.
static_assert(requires(Mana a, Mana b) {
  a + b;
  a - b;
  a * 2.0f;
  a == b;
  a == 75.0f;
  a < 75_mp;
});
static_assert(!requires(Mana a) { a + 1.0f; });
static_assert(!requires(Mana a) { 1.0f + a; });

// ST-05 Health is integral: no float arithmetic at all.
static_assert(requires(Health a, Health b) {
  a + b;
  a - b;
  a == b;
  a == 150;
  a < 150_hp;
});
static_assert(!requires(Health a) { a + 1.0f; });

// ST-06 AngleDeg, explicit Radians projection only.
static_assert(requires(AngleDeg a, AngleDeg b) {
  a + b;
  a - b;
  -a;
  a * 2.0f;
  a == b;
  a == 90.0f;
  a < 90_deg;
});
static_assert(std::is_constructible_v<AngleDeg, Radians>);
static_assert(!std::is_convertible_v<Radians, AngleDeg>);
static_assert(requires(AngleDeg a) { a.AsRadians(); });

// ST-07 Gold is integral, like Health.
static_assert(requires(Gold a, Gold b) {
  a + b;
  a - b;
  a == b;
  a == 750;
  a < 750_gold;
});
static_assert(!requires(Gold a) { a + 1.0f; });

// ST-08 no cross-unit mixing in either direction.
static_assert(!requires(Distance a, Duration b) { a + b; });
static_assert(!requires(Duration a, Distance b) { a + b; });
static_assert(!requires(Damage a, Mana b) { a + b; });
static_assert(!requires(Health a, Gold b) { a + b; });
static_assert(!requires(AngleDeg a, Distance b) { a + b; });
static_assert(!requires(Distance a, float b) { a + b; });
static_assert(!requires(float a, Distance b) { a + b; });
static_assert(!requires(Distance a, Duration b) { a == b; });
static_assert(!requires(Health a, Gold b) { a == b; });
static_assert(!requires(EngineTime a, GameTime b) { a == b; });

// SAM-91: typed native API surface — SpecialKey result type comes from the
// IR kind table, BuffId/AbilityId/ItemId resolve without static_cast,
// modifier stacks are a strict type.
static_assert(std::is_same_v<SpecialType<SpecialKey::Damage>, Damage>);
static_assert(std::is_same_v<SpecialType<SpecialKey::Radius>, Distance>);
static_assert(std::is_same_v<SpecialType<SpecialKey::Duration>, Duration>);
static_assert(requires(CAbility a) {
  requires std::is_same_v<decltype(a.Special<SpecialKey::Damage>()),
                                      Damage>;
  requires std::is_same_v<decltype(a.Special<SpecialKey::Radius>()),
                                      Distance>;
  requires std::is_same_v<decltype(a.Special<SpecialKey::Duration>()),
                                      Duration>;
});
static_assert(requires(CNPC u, AbilityId ab, ItemId it, BuffId b) {
  requires std::is_same_v<decltype(u.Ability(ab)), CAbility>;
  requires std::is_same_v<decltype(u.Item(it)), CItem>;
  requires std::is_same_v<decltype(u.HasBuff(b)), bool>;
  requires std::is_same_v<decltype(u.GetBuff(b)), CModifier>;
  requires std::is_same_v<decltype(u.BuffRemaining(b)), Duration>;
  requires std::is_same_v<decltype(u.BuffStacks(b)), Stacks>;
});
static_assert(sizeof(Stacks) == sizeof(int32_t));
static_assert(std::is_trivially_copyable_v<Stacks>);
static_assert(!std::is_convertible_v<int32_t, Stacks>);
static_assert(!std::is_convertible_v<Stacks, int32_t>);
static_assert(requires(Stacks a, Stacks b) {
  a + b;
  a == b;
  a == 3;
  a <=> b;
});
static_assert(!requires(Stacks a, Health b) { a == b; });
static_assert(requires(CModifier m) {
  requires std::is_same_v<decltype(m.GetStacks()), Stacks>;
  requires std::is_same_v<decltype(m.Remaining()), Duration>;
});

// ST-09 strong IDs: no implicit conversion either way, none across IDs.
static_assert(!std::is_convertible_v<uint32_t, ItemId>);
static_assert(!std::is_convertible_v<ItemId, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, AbilityId>);
static_assert(!std::is_convertible_v<AbilityId, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, BuffId>);
static_assert(!std::is_convertible_v<BuffId, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, HeroId>);
static_assert(!std::is_convertible_v<HeroId, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, UnitClassId>);
static_assert(!std::is_convertible_v<UnitClassId, uint32_t>);
static_assert(!std::is_convertible_v<ItemId, AbilityId>);
static_assert(!requires(ItemId a, AbilityId b) { a == b; });
static_assert(requires { static_cast<ItemId>(1u); });

// ST-10 SpecialKey: same strictness, explicit cast from the hash only.
static_assert(std::is_same_v<std::underlying_type_t<SpecialKey>, uint32_t>);
static_assert(!std::is_convertible_v<uint32_t, SpecialKey>);
static_assert(!std::is_convertible_v<SpecialKey, uint32_t>);
static_assert(requires { static_cast<SpecialKey>(1u); });

// ST-11/12 entity wrappers: 8-byte Handle-only value types, trivially
// copyable, no vtable (full per-class enforcement lives in
// core_entities.hpp next to the classes; this restates the contract).
static_assert(sizeof(CAbilityBase) == sizeof(Handle));
static_assert(sizeof(CNoTargetAbility) == sizeof(Handle));
static_assert(sizeof(CTargetedUnitAbility) == sizeof(Handle));
static_assert(sizeof(CTargetedPointAbility) == sizeof(Handle));
static_assert(sizeof(CTargetedPointOrUnitAbility) == sizeof(Handle));
static_assert(sizeof(CToggleAbility) == sizeof(Handle));
static_assert(sizeof(CVectorTargetAbility) == sizeof(Handle));
static_assert(sizeof(CAutoCastAbility) == sizeof(Handle));
static_assert(sizeof(CNoTargetItem) == sizeof(Handle));
static_assert(sizeof(CTargetedUnitItem) == sizeof(Handle));
static_assert(sizeof(CTargetedPointItem) == sizeof(Handle));
static_assert(sizeof(CTargetedPointOrUnitItem) == sizeof(Handle));
static_assert(sizeof(CToggleItem) == sizeof(Handle));
static_assert(sizeof(CVectorTargetItem) == sizeof(Handle));
static_assert(sizeof(CPassiveItem) == sizeof(Handle));
static_assert(sizeof(CInventory) == sizeof(Handle));
static_assert(std::is_trivially_copyable_v<CAbilityBase>);
static_assert(std::is_trivially_copyable_v<CNoTargetAbility>);
static_assert(std::is_trivially_copyable_v<CTargetedUnitAbility>);
static_assert(std::is_trivially_copyable_v<CTargetedPointAbility>);
static_assert(std::is_trivially_copyable_v<CTargetedPointOrUnitAbility>);
static_assert(std::is_trivially_copyable_v<CToggleAbility>);
static_assert(std::is_trivially_copyable_v<CVectorTargetAbility>);
static_assert(std::is_trivially_copyable_v<CAutoCastAbility>);
static_assert(std::is_trivially_copyable_v<CNoTargetItem>);
static_assert(std::is_trivially_copyable_v<CTargetedUnitItem>);
static_assert(std::is_trivially_copyable_v<CTargetedPointItem>);
static_assert(std::is_trivially_copyable_v<CTargetedPointOrUnitItem>);
static_assert(std::is_trivially_copyable_v<CToggleItem>);
static_assert(std::is_trivially_copyable_v<CVectorTargetItem>);
static_assert(std::is_trivially_copyable_v<CPassiveItem>);
static_assert(!std::is_polymorphic_v<CAbilityBase>);
static_assert(!std::is_polymorphic_v<CNoTargetAbility>);
static_assert(!std::is_polymorphic_v<CTargetedUnitAbility>);
static_assert(!std::is_polymorphic_v<CTargetedPointAbility>);
static_assert(!std::is_polymorphic_v<CTargetedPointOrUnitAbility>);
static_assert(!std::is_polymorphic_v<CToggleAbility>);
static_assert(!std::is_polymorphic_v<CVectorTargetAbility>);
static_assert(!std::is_polymorphic_v<CAutoCastAbility>);
static_assert(!std::is_polymorphic_v<CNoTargetItem>);
static_assert(!std::is_polymorphic_v<CTargetedUnitItem>);
static_assert(!std::is_polymorphic_v<CTargetedPointItem>);
static_assert(!std::is_polymorphic_v<CTargetedPointOrUnitItem>);
static_assert(!std::is_polymorphic_v<CToggleItem>);
static_assert(!std::is_polymorphic_v<CVectorTargetItem>);
static_assert(!std::is_polymorphic_v<CPassiveItem>);

} // namespace
