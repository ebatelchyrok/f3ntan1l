#pragma once

// Header-only facades for the P4 ability/item/buff/modifier/hero/entity getter
// slice. Every read uses an existing CoreApiTable row or a generated schema
// FieldId; no engine address, vtable slot, mutable static, CRT allocation,
// exception, RTTI object, or user macro is introduced.

#include "dota/damage.hpp"
#include "dota/entities.hpp"
#include "dota/generated/game_database_spec.gen.hpp"
#include "dota/vscript_global.hpp"

#include <cmath>
#include <limits>

namespace dota::vscript {

// ---- Ability / item -------------------------------------------------------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bCanBeUsedOutOfInventory (server)
// Since: —
inline bool CanBeUsedOutOfInventory(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bCanBeUsedOutOfInventory);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iAbilityTargetFlags (server)
// Since: —
inline int32_t GetAbilityTargetFlags(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iAbilityTargetFlags);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iAbilityTargetType (server)
// Since: —
inline int32_t GetAbilityTargetType(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iAbilityTargetType);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iAbilityType (server)
// Since: —
inline int32_t GetAbilityType(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iAbilityType);
}

// Unit: Duration
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flBackswingTime (server)
// Since: —
inline Duration GetBackswingTime(const CAbility &ability) noexcept {
  return Duration{ability.ReadField<float>(schema::FieldId::m_flBackswingTime)};
}

// Unit: Duration
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flChannelStartTime (server)
// Since: —
inline Duration GetChannelStartTime(const CAbility &ability) noexcept {
  return Duration{
      ability.ReadField<float>(schema::FieldId::m_flChannelStartTime)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_hCursorTarget (server)
// Since: —
inline CEntity GetCursorTarget(const CAbility &ability) noexcept {
  return CEntity{ability.ReadField<Handle>(schema::FieldId::m_hCursorTarget)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bCursorTargetingNothing (server)
// Since: —
inline bool GetCursorTargetingNothing(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bCursorTargetingNothing);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iRequiredLevel (server)
// Since: —
inline int32_t GetHeroLevelRequiredToUpgrade(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iRequiredLevel);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iInitialCharges (server)
// Since: —
inline int32_t GetInitialCharges(const CItem &item) noexcept {
  return item.ReadField<int32_t>(schema::FieldId::m_iInitialCharges);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iMaxLevel (server)
// Since: —
inline int32_t GetMaxLevel(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iMaxLevel);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flModifierValue (server)
// Since: —
inline float GetModifierValue(const CAbility &ability) noexcept {
  return ability.ReadField<float>(schema::FieldId::m_flModifierValue);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flModifierValueBonus (server)
// Since: —
inline float GetModifierValueBonus(const CAbility &ability) noexcept {
  return ability.ReadField<float>(schema::FieldId::m_flModifierValueBonus);
}

// Unit: Duration
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flPurchaseTime (server)
// Since: —
inline Duration GetPurchaseTime(const CItem &item) noexcept {
  return Duration{item.ReadField<float>(schema::FieldId::m_flPurchaseTime)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iSharability (server)
// Since: —
inline int32_t GetShareability(const CItem &item) noexcept {
  return item.ReadField<int32_t>(schema::FieldId::m_iSharability);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nStolenActivity (server)
// Since: —
inline int32_t GetStolenActivityModifier(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_nStolenActivity);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bUpgradeRecommended (server)
// Since: —
inline bool GetUpgradeRecommended(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bUpgradeRecommended);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bActivated (server)
// Since: —
inline bool IsActivated(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bActivated);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bAlertable (server)
// Since: —
inline bool IsAlertableItem(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bAlertable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bCastOnPickup (server)
// Since: —
inline bool IsCastOnPickup(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bCastOnPickup);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bCombinable (server)
// Since: —
inline bool IsCombinable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bCombinable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bDroppable (server)
// Since: —
inline bool IsDroppable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bDroppable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bKillable (server)
// Since: —
inline bool IsKillable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bKillable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bPermanent (server)
// Since: —
inline bool IsPermanent(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bPermanent);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bPurchasable (server)
// Since: —
inline bool IsPurchasable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bPurchasable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bIsSharedWithTeammates (server); offline FieldId::m_bSharedWithTeammates (server)
// Since: —
inline bool IsSharedWithTeammates(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bIsSharedWithTeammates) ||
         ability.ReadField<bool>(schema::FieldId::m_bSharedWithTeammates);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bStackable (server)
// Since: —
inline bool IsStackable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bStackable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bStealable (server)
// Since: —
inline bool IsStealable(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bStealable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bStolen (server)
// Since: —
inline bool IsStolen(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bStolen);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bProcsMagicStick (server)
// Since: —
inline bool ProcsMagicStick(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bProcsMagicStick);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bRefCountsModifiers (server)
// Since: —
inline bool RefCountsModifiers(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bRefCountsModifiers);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bRequiresCharges (server)
// Since: —
inline bool RequiresCharges(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bRequiresCharges);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bShouldUseResources (server)
// Since: —
inline bool ShouldUseResources(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bShouldUseResources);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bStackWithOtherOwners (server)
// Since: —
inline bool StacksWithOtherOwners(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bStackWithOtherOwners);
}

// ---- Buff / modifier ------------------------------------------------------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view GetClass(const CModifier &modifier) noexcept {
  return ::dota::detail::g_Api && ::dota::detail::g_Api->Schema_GetClassName
             ? ::dota::detail::g_Api->Schema_GetClassName(modifier.Id())
             : std::string_view{};
}

// Unit: Duration
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flCreationTime (server)
// Since: —
inline Duration GetElapsedTime(const CModifier &modifier) noexcept {
  if (!modifier)
    return {};
  const float now =
      ::dota::detail::g_Api && ::dota::detail::g_Api->GameRules_GetGameTime
          ? ::dota::detail::g_Api->GameRules_GetGameTime()
          : 0.0f;
  const float created = modifier.ReadField<float>(
      schema::FieldId::m_flCreationTime,
      std::numeric_limits<float>::quiet_NaN());
  if (!(created == created))
    return {};
  const float elapsed = now - created;
  return Duration{elapsed > 0.0f ? elapsed : 0.0f};
}

// Unit: Duration
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flLastAppliedTime (server)
// Since: —
inline Duration GetLastAppliedTime(const CModifier &modifier) noexcept {
  return Duration{
      modifier.ReadField<float>(schema::FieldId::m_flLastAppliedTime)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iSerialNumber (server)
// Since: —
inline int32_t GetSerialNumber(const CModifier &modifier) noexcept {
  return modifier.ReadField<int32_t>(schema::FieldId::m_iSerialNumber);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iAttributes (server)
// Since: —
inline int32_t GetAttributes(const CModifier &modifier) noexcept {
  return modifier.ReadField<int32_t>(schema::FieldId::m_iAttributes);
}

// Unit: Distance
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flAuraRadius (server)
// Since: —
inline Distance GetAuraRadius(const CModifier &modifier) noexcept {
  return Distance{modifier.ReadField<float>(schema::FieldId::m_flAuraRadius)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iAuraSearchFlags (server)
// Since: —
inline int32_t GetAuraSearchFlags(const CModifier &modifier) noexcept {
  return modifier.ReadField<int32_t>(schema::FieldId::m_iAuraSearchFlags);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iAuraSearchTeam (server)
// Since: —
inline int32_t GetAuraSearchTeam(const CModifier &modifier) noexcept {
  return static_cast<int32_t>(
      modifier.ReadField<int16_t>(schema::FieldId::m_iAuraSearchTeam));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_iAuraSearchType (server)
// Since: —
inline int32_t GetAuraSearchType(const CModifier &modifier) noexcept {
  return static_cast<int32_t>(
      modifier.ReadField<int16_t>(schema::FieldId::m_iAuraSearchType));
}

// ---- Hero -----------------------------------------------------------------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float GetPrimaryStatValue(const CHero &hero) noexcept {
  switch (hero.PrimaryAttribute()) {
  case db::HeroAttr::Strength:
    return hero.GetStrengthTotal();
  case db::HeroAttr::Agility:
    return hero.GetAgilityTotal();
  case db::HeroAttr::Intelligence:
    return hero.GetIntellectTotal();
  default:
    return 0.0f;
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flManaRegen (server)
// Since: —
inline float GetBaseManaRegen(const CHero &hero) noexcept {
  return hero.ReadField<float>(schema::FieldId::m_flManaRegen);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t GetNumItemsInStash(const CHero &hero) noexcept {
  int32_t count = 0;
  for (const CItem &item : hero.ItemsStream()) {
    if (item.InStash())
      ++count;
  }
  return count;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bScriptDisableRespawns (server)
// Since: —
inline bool GetRespawnsDisabled(const CHero &hero) noexcept {
  return hero.ReadField<bool>(schema::FieldId::m_bScriptDisableRespawns);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bReincarnating (server)
// Since: —
inline bool IsReincarnating(const CHero &hero) noexcept {
  return hero.ReadField<bool>(schema::FieldId::m_bReincarnating);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasAnyAvailableInventorySpace(const CHero &hero) noexcept {
  if (!hero)
    return false;
  const auto items = hero.ItemsStream();
  for (const Enum::InventorySlot slot : Enum::kActiveInventorySlots) {
    bool occupied = false;
    for (const CItem &item : items) {
      if (item.Slot() == static_cast<int32_t>(slot)) {
        occupied = true;
        break;
      }
    }
    if (!occupied)
      return true;
  }
  return false;
}

// ---- CBaseEntity ----------------------------------------------------------

struct EntityBounds {
  Vec3 mins{};
  Vec3 maxs{};
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flAbsScale (server)
// Since: —
inline float GetAbsScale(const CEntity &entity) noexcept {
  return entity.ReadField<float>(schema::FieldId::m_flAbsScale);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_angAbsRotation (server)
// Since: —
inline QAngle GetAngles(const CEntity &entity) noexcept {
  return entity.ReadField<QAngle>(schema::FieldId::m_angAbsRotation);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_angRotation (server)
// Since: —
inline QAngle EyeAngles(const CEntity &entity) noexcept {
  return entity.ReadField<QAngle>(schema::FieldId::m_angRotation);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 GetAnglesAsVector(const CEntity &entity) noexcept {
  const QAngle angles = GetAngles(entity);
  return {angles.pitch, angles.yaw, angles.roll};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_vecAngVelocity (server)
// Since: —
inline Vec3 GetAngularVelocity(const CEntity &entity) noexcept {
  const QAngle velocity =
      entity.ReadField<QAngle>(schema::FieldId::m_vecAngVelocity);
  return {velocity.pitch, velocity.yaw, velocity.roll};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 GetLocalAngularVelocity(const CEntity &entity) noexcept {
  return GetAngularVelocity(entity);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_vecMaxs (server)
// Since: —
inline Vec3 GetBoundingMaxs(const CEntity &entity) noexcept {
  return Vec3{entity.ReadField<WorldPos>(schema::FieldId::m_vecMaxs)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_vecMins (server)
// Since: —
inline Vec3 GetBoundingMins(const CEntity &entity) noexcept {
  return Vec3{entity.ReadField<WorldPos>(schema::FieldId::m_vecMins)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline EntityBounds GetBounds(const CEntity &entity) noexcept {
  return {GetBoundingMins(entity), GetBoundingMaxs(entity)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 GetCenter(const CEntity &entity) noexcept {
  const EntityBounds bounds = GetBounds(entity);
  return entity.Pos().ValueOr(Vector{}) + (bounds.mins + bounds.maxs) * 0.5f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 GetForwardVector(const CEntity &entity) noexcept {
  return detail::RotateVector(detail::QuaternionFromAngles(GetAngles(entity)),
                              Vec3{1.0f, 0.0f, 0.0f});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 GetRightVector(const CEntity &entity) noexcept {
  return detail::RotateVector(detail::QuaternionFromAngles(GetAngles(entity)),
                              Vec3{0.0f, 1.0f, 0.0f});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 GetUpVector(const CEntity &entity) noexcept {
  return detail::RotateVector(detail::QuaternionFromAngles(GetAngles(entity)),
                              Vec3{0.0f, 0.0f, 1.0f});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline QAngle GetLocalAngles(const CEntity &entity) noexcept {
  return EyeAngles(entity);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_vecWrappedLocalOrigin (server)
// Since: —
inline Vec3 GetLocalOrigin(const CEntity &entity) noexcept {
  return Vec3{
      entity.ReadField<WorldPos>(schema::FieldId::m_vecWrappedLocalOrigin)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flScale (server)
// Since: —
inline float GetLocalScale(const CEntity &entity) noexcept {
  return entity.ReadField<float>(schema::FieldId::m_flScale);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flModelScale (server)
// Since: —
inline float GetModelScale(const CEntity &entity) noexcept {
  return entity.ReadField<float>(schema::FieldId::m_flModelScale);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsNPC(const CEntity &entity) noexcept {
  return entity.IsA<schema_class::kBaseNPC>();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsPlayer(const CEntity &entity) noexcept {
  return entity.IsA<schema_class::kPlayerController>();
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 TransformPointEntityToWorld(const CEntity &entity,
                                        Vec3 point) noexcept {
  const float scale = GetAbsScale(entity);
  return entity.Pos().ValueOr(Vector{}) +
         detail::RotateVector(detail::QuaternionFromAngles(GetAngles(entity)),
                              point * scale);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 TransformPointWorldToEntity(const CEntity &entity,
                                        Vec3 point) noexcept {
  const float scale = GetAbsScale(entity);
  if (std::fabs(scale) <= 1.0e-6f)
    return {};
  const Quaternion inverse =
      detail::QuaternionFromAngles(GetAngles(entity)).Conjugated().Normalized();
  return detail::RotateVector(inverse, point - entity.Pos().ValueOr(Vector{})) / scale;
}

// ---- CBaseAnimating -------------------------------------------------------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flCycle (server)
// Since: —
inline float GetCycle(const CEntity &entity) noexcept {
  return entity.ReadField<float>(schema::FieldId::m_flCycle);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bSequenceFinished (server)
// Since: —
inline bool IsSequenceFinished(const CEntity &entity) noexcept {
  return entity.ReadField<bool>(schema::FieldId::m_bSequenceFinished);
}

} // namespace dota::vscript
