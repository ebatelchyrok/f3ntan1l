#pragma once

// Header-only facades for the P5 heterogeneous VScript read slice. These reads
// reuse generated schema FieldIds/FieldArrayIds and existing CoreApiTable rows;
// no engine address, vtable slot, mutable static, CRT allocation, exception,
// RTTI object, or user macro is introduced.

#include "dota/core_objects.hpp"
#include "dota/entities.hpp"

#include <string_view>

namespace dota::vscript {

// ---- CDOTABaseGameMode -----------------------------------------------------
// The mock has no GameMode singleton. Callers pass the explicit game-mode
// entity handle, which also makes zero-state behavior deterministic.

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bAreWeatherEffectsDisabled (server)
inline bool AreWeatherEffectsDisabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(
      schema::FieldId::m_bAreWeatherEffectsDisabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bAlwaysShowPlayerInventory (server)
inline bool GetAlwaysShowPlayerInventory(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(
      schema::FieldId::m_bAlwaysShowPlayerInventory);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bAlwaysShowPlayerNames (server)
inline bool GetAlwaysShowPlayerNames(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bAlwaysShowPlayerNames);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bAnnouncerDisabled (server)
inline bool GetAnnouncerDisabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bAnnouncerDisabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flCameraDistanceOverride (server)
inline float GetCameraDistanceOverride(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<float>(
      schema::FieldId::m_flCameraDistanceOverride);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flCustomBackpackCooldownPercent (server)
inline float
GetCustomBackpackCooldownPercent(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<float>(
      schema::FieldId::m_flCustomBackpackCooldownPercent);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flCustomBackpackSwapCooldown (server)
inline float GetCustomBackpackSwapCooldown(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<float>(
      schema::FieldId::m_flCustomBackpackSwapCooldown);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flCustomGlyphCooldown (server)
inline float GetCustomGlyphCooldown(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<float>(schema::FieldId::m_flCustomGlyphCooldown);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flCustomScanCooldown (server)
inline float GetCustomScanCooldown(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<float>(schema::FieldId::m_flCustomScanCooldown);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flFixedRespawnTime (server)
inline float GetFixedRespawnTime(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<float>(schema::FieldId::m_flFixedRespawnTime);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bFogOfWarDisabled (server)
inline bool GetFogOfWarDisabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bFogOfWarDisabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bGoldSoundDisabled (server)
inline bool GetGoldSoundDisabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bGoldSoundDisabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flMaximumAttackSpeed (server)
inline int32_t GetMaximumAttackSpeed(const CEntity &game_mode) noexcept {
  return static_cast<int32_t>(
      game_mode.ReadField<float>(schema::FieldId::m_flMaximumAttackSpeed));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flMinimumAttackSpeed (server)
inline int32_t GetMinimumAttackSpeed(const CEntity &game_mode) noexcept {
  return static_cast<int32_t>(
      game_mode.ReadField<float>(schema::FieldId::m_flMinimumAttackSpeed));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bRecommendedItemsDisabled (server)
inline bool GetRecommendedItemsDisabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(
      schema::FieldId::m_bRecommendedItemsDisabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_flRespawnTimeScale (server)
inline float GetRespawnTimeScale(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<float>(schema::FieldId::m_flRespawnTimeScale);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bStashPurchasingDisabled (server)
inline bool GetStashPurchasingDisabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bStashPurchasingDisabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bStickyItemDisabled (server)
inline bool GetStickyItemDisabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bStickyItemDisabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bTopBarTeamValuesOverride (server)
inline bool GetTopBarTeamValuesOverride(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(
      schema::FieldId::m_bTopBarTeamValuesOverride);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bTopBarTeamValuesVisible (server)
inline bool GetTopBarTeamValuesVisible(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bTopBarTeamValuesVisible);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bTowerBackdoorProtectionEnabled (server)
inline bool
GetTowerBackdoorProtectionEnabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(
      schema::FieldId::m_bTowerBackdoorProtectionEnabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bUseCustomHeroLevels (server)
inline bool GetUseCustomHeroLevels(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bUseCustomHeroLevels);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bBuybackEnabled (server)
inline bool IsBuybackEnabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bBuybackEnabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bIsDaynightCycleDisabled (server)
inline bool IsDaynightCycleDisabled(const CEntity &game_mode) noexcept {
  return game_mode.ReadField<bool>(schema::FieldId::m_bIsDaynightCycleDisabled);
}

// ---- CDOTAGamerules --------------------------------------------------------
// As with GameMode, schema-backed P5 reads take an explicit rules handle. The
// existing ABI-backed GameRules::* functions remain the preferred global path.

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_nCustomGameDifficulty (server)
inline int32_t GetCustomGameDifficulty(const CGameRules &rules) noexcept {
  return rules.ReadField<int32_t>(schema::FieldId::m_nCustomGameDifficulty);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline int32_t GetCustomGameTeamMaxPlayers(const CGameRules &rules,
                                           int32_t team) noexcept {
  using Array =
      schema::FieldArrayTrait<schema::FieldArrayId::m_CustomGameTeamMaxPlayers>;
  if (team < 0 || static_cast<uint32_t>(team) >= Array::kCount)
    return 0;
  const auto value =
      rules.ArrayAt<schema::FieldArrayId::m_CustomGameTeamMaxPlayers>(
          static_cast<uint32_t>(team));
  return value.HasValue() ? *value : 0;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_hGameModeEntity (server)
inline CEntity GetGameModeEntity(const CGameRules &rules) noexcept {
  return CEntity{rules.ReadField<Handle>(schema::FieldId::m_hGameModeEntity)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bMatchSignoutComplete (server)
inline bool GetMatchSignoutComplete(const CGameRules &rules) noexcept {
  return rules.ReadField<bool>(schema::FieldId::m_bMatchSignoutComplete);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_vWeatherWindDirection (server)
inline Vec3 GetWeatherWindDirection(const CGameRules &rules) noexcept {
  return Vec3{
      rules.ReadField<WorldPos>(schema::FieldId::m_vWeatherWindDirection)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bHeroRespawnEnabled (server)
inline bool IsHeroRespawnEnabled(const CGameRules &rules) noexcept {
  return rules.ReadField<bool>(schema::FieldId::m_bHeroRespawnEnabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bIsTemporaryNight (server)
inline bool IsTemporaryNight(const CGameRules &rules) noexcept {
  return rules.ReadField<bool>(schema::FieldId::m_bIsTemporaryNight);
}

// ---- Entity / scene / quest reads ------------------------------------------

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_clrRender (server)
inline Vec3 GetRenderColor(const CEntity &entity) noexcept {
  const Color color =
      entity.ReadField<Color>(schema::FieldId::m_clrRender, Color{0, 0, 0, 0});
  return {static_cast<float>(color.r), static_cast<float>(color.g),
          static_cast<float>(color.b)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_clrRender (server)
inline int32_t GetRenderAlpha(const CEntity &entity) noexcept {
  return entity
      .ReadField<Color>(schema::FieldId::m_clrRender, Color{0, 0, 0, 0})
      .a;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bIsPlayingBack (server)
inline bool IsPlayingBack(const CEntity &scene) noexcept {
  return scene.ReadField<bool>(schema::FieldId::m_bIsPlayingBack);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bGrabbable (server)
inline bool IsGrabbable(const CEntity &panel) noexcept {
  return panel.ReadField<bool>(schema::FieldId::m_bGrabbable);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: offline FieldId::m_bEnabled (server)
inline bool IsEnabled(const CEntity &obstruction) noexcept {
  return obstruction.ReadField<bool>(schema::FieldId::m_bEnabled);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline CEntity GetSubquest(const CEntity &quest, int32_t index) noexcept {
  using Array = schema::FieldArrayTrait<schema::FieldArrayId::m_hSubquests>;
  if (index < 0 || static_cast<uint32_t>(index) >= Array::kCount)
    return {};
  const auto value = quest.ArrayAt<schema::FieldArrayId::m_hSubquests>(
      static_cast<uint32_t>(index));
  return value.HasValue() ? CEntity{*value} : CEntity{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline CEntity GetSubquestByName(const CEntity &quest,
                                 std::string_view name) noexcept {
  using Array = schema::FieldArrayTrait<schema::FieldArrayId::m_hSubquests>;
  for (uint32_t index = 0; index < Array::kCount; ++index) {
    const CEntity subquest = GetSubquest(quest, static_cast<int32_t>(index));
    if (!subquest)
      continue;
    char candidate[256]{};
    const size_t length =
        subquest.ReadStringInto<schema::FieldArrayId::m_pszSubquestName>(
            candidate, sizeof(candidate));
    if (length != name.size())
      continue;
    bool equal = true;
    for (size_t i = 0; i < length; ++i) {
      if (candidate[i] != name[i]) {
        equal = false;
        break;
      }
    }
    if (equal)
      return subquest;
  }
  return {};
}

} // namespace dota::vscript
