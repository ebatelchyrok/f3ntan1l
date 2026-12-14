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

inline bool CanBeUsedOutOfInventory(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bCanBeUsedOutOfInventory);
}

inline int32_t GetAbilityTargetFlags(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iAbilityTargetFlags);
}

inline int32_t GetAbilityTargetType(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iAbilityTargetType);
}

inline int32_t GetAbilityType(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iAbilityType);
}

inline Duration GetBackswingTime(const CAbility &ability) noexcept {
  return Duration{ability.ReadField<float>(schema::FieldId::m_flBackswingTime)};
}

inline Duration GetChannelStartTime(const CAbility &ability) noexcept {
  return Duration{
      ability.ReadField<float>(schema::FieldId::m_flChannelStartTime)};
}

inline CEntity GetCursorTarget(const CAbility &ability) noexcept {
  return CEntity{ability.ReadField<Handle>(schema::FieldId::m_hCursorTarget)};
}

inline bool GetCursorTargetingNothing(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bCursorTargetingNothing);
}

inline int32_t GetHeroLevelRequiredToUpgrade(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iRequiredLevel);
}

inline int32_t GetInitialCharges(const CItem &item) noexcept {
  return item.ReadField<int32_t>(schema::FieldId::m_iInitialCharges);
}

inline int32_t GetMaxLevel(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_iMaxLevel);
}

inline float GetModifierValue(const CAbility &ability) noexcept {
  return ability.ReadField<float>(schema::FieldId::m_flModifierValue);
}

inline float GetModifierValueBonus(const CAbility &ability) noexcept {
  return ability.ReadField<float>(schema::FieldId::m_flModifierValueBonus);
}

inline Duration GetPurchaseTime(const CItem &item) noexcept {
  return Duration{item.ReadField<float>(schema::FieldId::m_flPurchaseTime)};
}

inline int32_t GetShareability(const CItem &item) noexcept {
  return item.ReadField<int32_t>(schema::FieldId::m_iSharability);
}

inline int32_t GetStolenActivityModifier(const CAbility &ability) noexcept {
  return ability.ReadField<int32_t>(schema::FieldId::m_nStolenActivity);
}

inline bool GetUpgradeRecommended(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bUpgradeRecommended);
}

inline bool IsActivated(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bActivated);
}

inline bool IsAlertableItem(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bAlertable);
}

inline bool IsCastOnPickup(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bCastOnPickup);
}

inline bool IsCombinable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bCombinable);
}

inline bool IsDroppable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bDroppable);
}

inline bool IsKillable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bKillable);
}

inline bool IsPermanent(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bPermanent);
}

inline bool IsPurchasable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bPurchasable);
}

inline bool IsSharedWithTeammates(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bIsSharedWithTeammates) ||
         ability.ReadField<bool>(schema::FieldId::m_bSharedWithTeammates);
}

inline bool IsStackable(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bStackable);
}

inline bool IsStealable(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bStealable);
}

inline bool IsStolen(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bStolen);
}

inline bool ProcsMagicStick(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bProcsMagicStick);
}

inline bool RefCountsModifiers(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bRefCountsModifiers);
}

inline bool RequiresCharges(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bRequiresCharges);
}

inline bool ShouldUseResources(const CAbility &ability) noexcept {
  return ability.ReadField<bool>(schema::FieldId::m_bShouldUseResources);
}

inline bool StacksWithOtherOwners(const CItem &item) noexcept {
  return item.ReadField<bool>(schema::FieldId::m_bStackWithOtherOwners);
}

// ---- Buff / modifier ------------------------------------------------------

inline std::string_view GetClass(const CModifier &modifier) noexcept {
  return ::dota::detail::g_Api && ::dota::detail::g_Api->Schema_GetClassName
             ? ::dota::detail::g_Api->Schema_GetClassName(modifier.Id())
             : std::string_view{};
}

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

inline Duration GetLastAppliedTime(const CModifier &modifier) noexcept {
  return Duration{
      modifier.ReadField<float>(schema::FieldId::m_flLastAppliedTime)};
}

inline int32_t GetSerialNumber(const CModifier &modifier) noexcept {
  return modifier.ReadField<int32_t>(schema::FieldId::m_iSerialNumber);
}

inline int32_t GetAttributes(const CModifier &modifier) noexcept {
  return modifier.ReadField<int32_t>(schema::FieldId::m_iAttributes);
}

inline Distance GetAuraRadius(const CModifier &modifier) noexcept {
  return Distance{modifier.ReadField<float>(schema::FieldId::m_flAuraRadius)};
}

inline int32_t GetAuraSearchFlags(const CModifier &modifier) noexcept {
  return modifier.ReadField<int32_t>(schema::FieldId::m_iAuraSearchFlags);
}

inline int32_t GetAuraSearchTeam(const CModifier &modifier) noexcept {
  return static_cast<int32_t>(
      modifier.ReadField<int16_t>(schema::FieldId::m_iAuraSearchTeam));
}

inline int32_t GetAuraSearchType(const CModifier &modifier) noexcept {
  return static_cast<int32_t>(
      modifier.ReadField<int16_t>(schema::FieldId::m_iAuraSearchType));
}

// ---- Hero -----------------------------------------------------------------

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

inline float GetBaseManaRegen(const CHero &hero) noexcept {
  return hero.ReadField<float>(schema::FieldId::m_flManaRegen);
}

inline int32_t GetNumItemsInStash(const CHero &hero) noexcept {
  int32_t count = 0;
  for (const CItem &item : hero.ItemsStream()) {
    if (item.InStash())
      ++count;
  }
  return count;
}

inline bool GetRespawnsDisabled(const CHero &hero) noexcept {
  return hero.ReadField<bool>(schema::FieldId::m_bScriptDisableRespawns);
}

inline bool IsReincarnating(const CHero &hero) noexcept {
  return hero.ReadField<bool>(schema::FieldId::m_bReincarnating);
}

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

inline float GetAbsScale(const CEntity &entity) noexcept {
  return entity.ReadField<float>(schema::FieldId::m_flAbsScale);
}

inline QAngle GetAngles(const CEntity &entity) noexcept {
  return entity.ReadField<QAngle>(schema::FieldId::m_angAbsRotation);
}

inline QAngle EyeAngles(const CEntity &entity) noexcept {
  return entity.ReadField<QAngle>(schema::FieldId::m_angRotation);
}

inline Vec3 GetAnglesAsVector(const CEntity &entity) noexcept {
  const QAngle angles = GetAngles(entity);
  return {angles.pitch, angles.yaw, angles.roll};
}

inline Vec3 GetAngularVelocity(const CEntity &entity) noexcept {
  const QAngle velocity =
      entity.ReadField<QAngle>(schema::FieldId::m_vecAngVelocity);
  return {velocity.pitch, velocity.yaw, velocity.roll};
}

inline Vec3 GetLocalAngularVelocity(const CEntity &entity) noexcept {
  return GetAngularVelocity(entity);
}

inline Vec3 GetBoundingMaxs(const CEntity &entity) noexcept {
  return Vec3{entity.ReadField<WorldPos>(schema::FieldId::m_vecMaxs)};
}

inline Vec3 GetBoundingMins(const CEntity &entity) noexcept {
  return Vec3{entity.ReadField<WorldPos>(schema::FieldId::m_vecMins)};
}

inline EntityBounds GetBounds(const CEntity &entity) noexcept {
  return {GetBoundingMins(entity), GetBoundingMaxs(entity)};
}

inline Vec3 GetCenter(const CEntity &entity) noexcept {
  const EntityBounds bounds = GetBounds(entity);
  return entity.Pos().ValueOr(Vector{}) + (bounds.mins + bounds.maxs) * 0.5f;
}

inline Vec3 GetForwardVector(const CEntity &entity) noexcept {
  return detail::RotateVector(detail::QuaternionFromAngles(GetAngles(entity)),
                              Vec3{1.0f, 0.0f, 0.0f});
}

inline Vec3 GetRightVector(const CEntity &entity) noexcept {
  return detail::RotateVector(detail::QuaternionFromAngles(GetAngles(entity)),
                              Vec3{0.0f, 1.0f, 0.0f});
}

inline Vec3 GetUpVector(const CEntity &entity) noexcept {
  return detail::RotateVector(detail::QuaternionFromAngles(GetAngles(entity)),
                              Vec3{0.0f, 0.0f, 1.0f});
}

inline QAngle GetLocalAngles(const CEntity &entity) noexcept {
  return EyeAngles(entity);
}

inline Vec3 GetLocalOrigin(const CEntity &entity) noexcept {
  return Vec3{
      entity.ReadField<WorldPos>(schema::FieldId::m_vecWrappedLocalOrigin)};
}

inline float GetLocalScale(const CEntity &entity) noexcept {
  return entity.ReadField<float>(schema::FieldId::m_flScale);
}

inline float GetModelScale(const CEntity &entity) noexcept {
  return entity.ReadField<float>(schema::FieldId::m_flModelScale);
}

inline bool IsNPC(const CEntity &entity) noexcept {
  return entity.IsA<schema_class::kBaseNPC>();
}

inline bool IsPlayer(const CEntity &entity) noexcept {
  return entity.IsA<schema_class::kPlayerController>();
}

inline Vec3 TransformPointEntityToWorld(const CEntity &entity,
                                        Vec3 point) noexcept {
  const float scale = GetAbsScale(entity);
  return entity.Pos().ValueOr(Vector{}) +
         detail::RotateVector(detail::QuaternionFromAngles(GetAngles(entity)),
                              point * scale);
}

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

inline float GetCycle(const CEntity &entity) noexcept {
  return entity.ReadField<float>(schema::FieldId::m_flCycle);
}

inline bool IsSequenceFinished(const CEntity &entity) noexcept {
  return entity.ReadField<bool>(schema::FieldId::m_bSequenceFinished);
}

} // namespace dota::vscript
