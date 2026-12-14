#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — script-visible schema fields.
//
// The alias set is data-driven: names are derived from the dump field
// names with the ergonomic overrides in tools/script_surface_aliases.json,
// and only aliases referenced by hand-written sources are emitted. A
// dump that drops a referenced field fails regen instead of silently
// reading 0 at runtime.

#include "dota/generated/schema_field_ids.gen.hpp"
#include "dota/generated/schema_fields_client.gen.hpp"
#include "dota/generated/schema_fields_shared.gen.hpp"
#include "dota/field_traits.hpp"
#include "dota/low.hpp"
#include <optional>

namespace dota::fields {

inline constexpr schema::FieldId Agility = schema::FieldId::m_flAgility;
static_assert(schema::FieldTrait<Agility>::kKnown);
inline constexpr schema::FieldId AssembledTime = schema::FieldId::m_flAssembledTime;
static_assert(schema::FieldTrait<AssembledTime>::kKnown);
inline constexpr schema::FieldId AttackPoint = schema::FieldId::m_flAttackPoint;
static_assert(schema::FieldTrait<AttackPoint>::kKnown);
inline constexpr schema::FieldId AuraApplyToCaster = schema::FieldId::m_bAuraApplyToCaster;
static_assert(schema::FieldTrait<AuraApplyToCaster>::kKnown);
inline constexpr schema::FieldId AuraApplyToParent = schema::FieldId::m_bAuraApplyToParent;
static_assert(schema::FieldTrait<AuraApplyToParent>::kKnown);
inline constexpr schema::FieldId AutoCastState = schema::FieldId::m_bAutoCastState;
static_assert(schema::FieldTrait<AutoCastState>::kKnown);
inline constexpr schema::FieldId ChargeRestoreRemaining = schema::FieldId::m_fAbilityChargeRestoreTimeRemaining;
static_assert(schema::FieldTrait<ChargeRestoreRemaining>::kKnown);
inline constexpr schema::FieldId CreationTime = schema::FieldId::m_flCreationTime;
static_assert(schema::FieldTrait<CreationTime>::kKnown);
inline constexpr schema::FieldId CurrentXP = schema::FieldId::m_iCurrentXP;
static_assert(schema::FieldTrait<CurrentXP>::kKnown);
inline constexpr schema::FieldId DamageType = schema::FieldId::m_nDamageType;
static_assert(schema::FieldTrait<DamageType>::kKnown);
inline constexpr schema::FieldId DayVision = schema::FieldId::m_iDayTimeVisionRange;
static_assert(schema::FieldTrait<DayVision>::kKnown);
inline constexpr schema::FieldId GamePaused = schema::FieldId::m_bGamePaused;
static_assert(schema::FieldTrait<GamePaused>::kKnown);
inline constexpr schema::FieldId Intellect = schema::FieldId::m_flIntellect;
static_assert(schema::FieldTrait<Intellect>::kKnown);
inline constexpr schema::FieldId LastCastClickTime = schema::FieldId::m_flLastCastClickTime;
static_assert(schema::FieldTrait<LastCastClickTime>::kKnown);
inline constexpr schema::FieldId NightVision = schema::FieldId::m_iNightTimeVisionRange;
static_assert(schema::FieldTrait<NightVision>::kKnown);
inline constexpr schema::FieldId PrimaryAttribute = schema::FieldId::m_iPrimaryAttribute;
static_assert(schema::FieldTrait<PrimaryAttribute>::kKnown);
inline constexpr schema::FieldId ProjectileSpeed = schema::FieldId::m_flProjectileSpeed;
static_assert(schema::FieldTrait<ProjectileSpeed>::kKnown);
inline constexpr schema::FieldId ProjectileSpeedInt = schema::FieldId::m_iProjectileSpeed;
static_assert(schema::FieldTrait<ProjectileSpeedInt>::kKnown);
inline constexpr schema::FieldId Recipe = schema::FieldId::m_bRecipe;
static_assert(schema::FieldTrait<Recipe>::kKnown);
inline constexpr schema::FieldId RespawnTime = schema::FieldId::m_flRespawnTime;
static_assert(schema::FieldTrait<RespawnTime>::kKnown);
inline constexpr schema::FieldId Sellable = schema::FieldId::m_bSellable;
static_assert(schema::FieldTrait<Sellable>::kKnown);
inline constexpr schema::FieldId Strength = schema::FieldId::m_flStrength;
static_assert(schema::FieldTrait<Strength>::kKnown);
inline constexpr schema::FieldId ToggleState = schema::FieldId::m_bToggleState;
static_assert(schema::FieldTrait<ToggleState>::kKnown);
inline constexpr schema::FieldId Velocity = schema::FieldId::m_vVelocity;
static_assert(schema::FieldTrait<Velocity>::kKnown);
inline constexpr schema::FieldId WaitingToSpawn = schema::FieldId::m_bIsWaitingToSpawn;
static_assert(schema::FieldTrait<WaitingToSpawn>::kKnown);

// ---- compile-time registry -------------------------------------------
// Every script-visible alias with its field hash, id, enum flag and
// dump spelling. Intended for menus, debug HUDs and tooling that must
// enumerate the typed surface without re-hardcoding names.
struct SurfaceFieldInfo {
  Hash32 hash;
  schema::FieldId id;
  bool is_enum;
  const char *raw_name;
};

inline constexpr SurfaceFieldInfo kSurfaceFields[] = {
    {schema::FieldTrait<Agility>::kHash, Agility, schema::FieldTrait<Agility>::kIsEnum, "m_flAgility"},
    {schema::FieldTrait<AssembledTime>::kHash, AssembledTime, schema::FieldTrait<AssembledTime>::kIsEnum, "m_flAssembledTime"},
    {schema::FieldTrait<AttackPoint>::kHash, AttackPoint, schema::FieldTrait<AttackPoint>::kIsEnum, "m_flAttackPoint"},
    {schema::FieldTrait<AuraApplyToCaster>::kHash, AuraApplyToCaster, schema::FieldTrait<AuraApplyToCaster>::kIsEnum, "m_bAuraApplyToCaster"},
    {schema::FieldTrait<AuraApplyToParent>::kHash, AuraApplyToParent, schema::FieldTrait<AuraApplyToParent>::kIsEnum, "m_bAuraApplyToParent"},
    {schema::FieldTrait<AutoCastState>::kHash, AutoCastState, schema::FieldTrait<AutoCastState>::kIsEnum, "m_bAutoCastState"},
    {schema::FieldTrait<ChargeRestoreRemaining>::kHash, ChargeRestoreRemaining, schema::FieldTrait<ChargeRestoreRemaining>::kIsEnum, "m_fAbilityChargeRestoreTimeRemaining"},
    {schema::FieldTrait<CreationTime>::kHash, CreationTime, schema::FieldTrait<CreationTime>::kIsEnum, "m_flCreationTime"},
    {schema::FieldTrait<CurrentXP>::kHash, CurrentXP, schema::FieldTrait<CurrentXP>::kIsEnum, "m_iCurrentXP"},
    {schema::FieldTrait<DamageType>::kHash, DamageType, schema::FieldTrait<DamageType>::kIsEnum, "m_nDamageType"},
    {schema::FieldTrait<DayVision>::kHash, DayVision, schema::FieldTrait<DayVision>::kIsEnum, "m_iDayTimeVisionRange"},
    {schema::FieldTrait<GamePaused>::kHash, GamePaused, schema::FieldTrait<GamePaused>::kIsEnum, "m_bGamePaused"},
    {schema::FieldTrait<Intellect>::kHash, Intellect, schema::FieldTrait<Intellect>::kIsEnum, "m_flIntellect"},
    {schema::FieldTrait<LastCastClickTime>::kHash, LastCastClickTime, schema::FieldTrait<LastCastClickTime>::kIsEnum, "m_flLastCastClickTime"},
    {schema::FieldTrait<NightVision>::kHash, NightVision, schema::FieldTrait<NightVision>::kIsEnum, "m_iNightTimeVisionRange"},
    {schema::FieldTrait<PrimaryAttribute>::kHash, PrimaryAttribute, schema::FieldTrait<PrimaryAttribute>::kIsEnum, "m_iPrimaryAttribute"},
    {schema::FieldTrait<ProjectileSpeed>::kHash, ProjectileSpeed, schema::FieldTrait<ProjectileSpeed>::kIsEnum, "m_flProjectileSpeed"},
    {schema::FieldTrait<ProjectileSpeedInt>::kHash, ProjectileSpeedInt, schema::FieldTrait<ProjectileSpeedInt>::kIsEnum, "m_iProjectileSpeed"},
    {schema::FieldTrait<Recipe>::kHash, Recipe, schema::FieldTrait<Recipe>::kIsEnum, "m_bRecipe"},
    {schema::FieldTrait<RespawnTime>::kHash, RespawnTime, schema::FieldTrait<RespawnTime>::kIsEnum, "m_flRespawnTime"},
    {schema::FieldTrait<Sellable>::kHash, Sellable, schema::FieldTrait<Sellable>::kIsEnum, "m_bSellable"},
    {schema::FieldTrait<Strength>::kHash, Strength, schema::FieldTrait<Strength>::kIsEnum, "m_flStrength"},
    {schema::FieldTrait<ToggleState>::kHash, ToggleState, schema::FieldTrait<ToggleState>::kIsEnum, "m_bToggleState"},
    {schema::FieldTrait<Velocity>::kHash, Velocity, schema::FieldTrait<Velocity>::kIsEnum, "m_vVelocity"},
    {schema::FieldTrait<WaitingToSpawn>::kHash, WaitingToSpawn, schema::FieldTrait<WaitingToSpawn>::kIsEnum, "m_bIsWaitingToSpawn"},
};
inline constexpr uint32_t kSurfaceFieldCount =
    static_cast<uint32_t>(sizeof(kSurfaceFields) / sizeof(kSurfaceFields[0]));

[[nodiscard]] inline constexpr const SurfaceFieldInfo *
FindSurfaceField(Hash32 name_hash) noexcept {
  for (uint32_t i = 0; i < kSurfaceFieldCount; ++i) {
    if (kSurfaceFields[i].hash == name_hash)
      return kSurfaceFields + i;
  }
  return nullptr;
}

// True when Id is part of the generated script surface. Compile-time
// friendly: usable in static_assert and if constexpr.
template <schema::FieldId Id>
[[nodiscard]] inline constexpr bool IsScriptVisible() noexcept {
  for (uint32_t i = 0; i < kSurfaceFieldCount; ++i) {
    if (kSurfaceFields[i].id == Id)
      return true;
  }
  return false;
}

// ---- ergonomic typed accessors ---------------------------------------
// Compile-time safe: FieldTrait<Id> fixes the return type and rejects
// stale ids. ObjectT is normally CEntity/CNPC/CHero or any CObject.

template <schema::FieldId Id, typename ObjectT>
[[nodiscard]] inline typename schema::FieldTrait<Id>::ValueType
Read(const ObjectT &object) noexcept {
  static_assert(schema::FieldTrait<Id>::kKnown, "unknown schema FieldId");
  return object.template Read<Id>();
}

template <schema::FieldId Id, typename ObjectT>
[[nodiscard]] inline std::optional<typename schema::FieldTrait<Id>::ValueType>
TryRead(const ObjectT &object) noexcept {
  static_assert(schema::FieldTrait<Id>::kKnown, "unknown schema FieldId");
  return object.template TryRead<Id>();
}

template <schema::FieldId Id, typename ObjectT>
[[nodiscard]] inline bool
Write(const ObjectT &object,
      const typename schema::FieldTrait<Id>::ValueType &value) noexcept {
  static_assert(schema::FieldTrait<Id>::kKnown, "unknown schema FieldId");
  // SAM-63 §4.1: the write verb moved out of CObject; the typed surface
  // delegates to low::SetField with the object's own module scope.
  return ::dota::low::SetField(object.Id(), object.ModuleScope(),
                               schema::FieldTrait<Id>::kHash, value);
}

} // namespace dota::fields
