#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dota::Enum {

enum class ConVarId : uint32_t {
  CameraDistance = 0x7619A37Fu,
  ForceRightClick = 0xBEBF7386u,
  MinimapSize = 0x0211B0A0u,
  HudFlip = 0x04F4F8EDu,
  AbilityQuickCast = 0x59A1FD47u,
  RenderQuality = 0x85490D52u,
  FpsMax = 0x1B1DB0E9u,
  SvCheats = 0xC5764F31u,
  CameraDistanceMin = 0xAEB02E3Cu,
  CameraFovMax = 0x6F3E8756u,
  CameraFovMin = 0x812B1BF4u,
  CameraFogStart = 0x1E6BC7A3u,
  CameraFogEnd = 0x3B9B7796u,
  CameraEdgeMove = 0xFBCF1DF8u,
  CameraDisableZoom = 0x6801674Au,
  MouseWindowLock = 0x50FC927Eu,
  MinimapMisclickTime = 0xC9D0F16Bu,
  MinimapDisableRightClick = 0xAFAD3807u,
  MinimapPosition = 0x2423CFF1u,
  MinimapPrimary = 0x9B446CF2u,
  MinimapSecondary = 0x7C00E51Eu,
  MinimapBackground = 0x1706FF5Cu,
  HudColorblind = 0x48B02CE0u,
  HudContextualTipsDisable = 0xFC4C671Bu,
  BotMode = 0x5D38B3A9u,
  BotDisable = 0xA8DA86FAu,
  BotDifficultyMask = 0x9AF34D10u,
  BotPracticeDifficulty = 0x07A0E261u,
  BotPracticeGameMode = 0x33614509u,
  BotPracticeScript = 0xB2EFD583u,
  BotPracticeSelectHero = 0x9EE94E09u,
  BotPracticeStart = 0x4918933Cu,
  BotPracticeTeam = 0xDD604479u,
  HeroDemoDefaultEnemy = 0xC027BB73u,
  HeroDemoDefaultEnemyVariant = 0x9E9AAF95u,
  AllVision = 0xC29827E8u,
  AllowInvalidOrders = 0xC06BEBB7u,
  RoshanInitialMoveTimer = 0x6724A456u,
  BountyRuneSpawnTime = 0x98B856C4u,
  LotusRespawnTime = 0x0E3EC824u,
  NeutralSpawnInterval = 0xEA953B9Du,
  NeutralInitialSpawnDelay = 0x8A23D328u,
  PowerupRuneSpawnTime = 0xC2A3CF77u,
  SavedCameraPos1 = 0x9207B03Au,
  SavedCameraPos2 = 0x9107AEA7u,
  SavedCameraPos3 = 0x9007AD14u,
  SavedCameraPos4 = 0x8F07AB81u,
  SavedCameraPos5 = 0x8E07A9EEu,
  SavedCameraPos6 = 0x8D07A85Bu,
  SavedCameraPos7 = 0x8C07A6C8u,
  SavedCameraPos8 = 0x8B07A535u,
  SavedCameraPos9 = 0x8A07A3A2u,
  SavedCameraPos10 = 0xEC1A1FBEu,
};

} // namespace dota::Enum

namespace dota {

// Engine value type of a registered ConVar (client.dll type table:
// 0=int8 1=uint8 2=int16 3=uint16 4=int32 5=uint32 6=int64 7=uint64
// 8=float32 9=float64 10=string 11=color 12=vector2 13=vector3
// 14=vector4 15=qangle 16=vectorws 17=undefined).
enum class ConVarKind : uint8_t {
  Int8,
  UInt8,
  Int16,
  UInt16,
  Int32,
  UInt32,
  Int64,
  UInt64,
  Float32,
  Float64,
  String,
  Color,
  Vector2,
  Vector3,
  Vector4,
  QAngle,
  VectorWs,
  Undefined,
  Unknown,
};

struct ConVarSpec {
  Enum::ConVarId id;
  std::string_view name;
  ConVarKind kind;
  std::uint64_t flags;
  bool cheat_protected = false;
  std::string_view help;
  std::uint32_t parent = 0; // 0 == root ConVar (uint32_t keeps this header dependency-free)
};

inline constexpr ConVarSpec kConVarSpecs[53] = {
  {Enum::ConVarId::CameraDistance, "dota_camera_distance", ConVarKind::Float64, 0x4000, true, "", 0},
  {Enum::ConVarId::ForceRightClick, "dota_force_right_click_attack", ConVarKind::UInt32, 0x8080, false, "", 0},
  {Enum::ConVarId::MinimapSize, "dota_minimap_hero_size", ConVarKind::Float64, 0x8080, false, "", 0},
  {Enum::ConVarId::HudFlip, "dota_hud_flip", ConVarKind::Int8, 0x8080, false, "No longer used.  Use dota_minimap_position_option instead.", 0},
  {Enum::ConVarId::AbilityQuickCast, "dota_quickcast_onkeydown", ConVarKind::Int8, 0x8080, false, "Enables mode where quickcast triggers the ability on key down instead of key up.", 0},
  {Enum::ConVarId::RenderQuality, "mat_viewportscale", ConVarKind::Float64, 0x0, false, "", 0},
  {Enum::ConVarId::FpsMax, "fps_max", ConVarKind::Unknown, 0x0, false, "Frame rate limit. Engine convar, absent from client.dll.", 0}, // engine-side: absent from client.dll
  {Enum::ConVarId::SvCheats, "sv_cheats", ConVarKind::Int8, 0x400, false, "", 0},
  {Enum::ConVarId::CameraDistanceMin, "dota_camera_distance_min", ConVarKind::Float64, 0x4000, true, "", 0},
  {Enum::ConVarId::CameraFovMax, "dota_camera_fov_max", ConVarKind::Float64, 0x4002, true, "", 0},
  {Enum::ConVarId::CameraFovMin, "dota_camera_fov_min", ConVarKind::Float64, 0x4002, true, "", 0},
  {Enum::ConVarId::CameraFogStart, "dota_camera_fog_start", ConVarKind::Float64, 0x4002, true, "", 0},
  {Enum::ConVarId::CameraFogEnd, "dota_camera_fog_end", ConVarKind::Float64, 0x4002, true, "", 0},
  {Enum::ConVarId::CameraEdgeMove, "dota_camera_edgemove", ConVarKind::Int8, 0x288, false, "", 0},
  {Enum::ConVarId::CameraDisableZoom, "dota_camera_disable_zoom", ConVarKind::Int8, 0x8080, false, "", 0},
  {Enum::ConVarId::MouseWindowLock, "dota_mouse_window_lock", ConVarKind::Int8, 0x80, false, "If enabled, mouse will be locked to the window when ingame", 0},
  {Enum::ConVarId::MinimapMisclickTime, "dota_minimap_misclick_time", ConVarKind::Float64, 0x8080, false, "", 0},
  {Enum::ConVarId::MinimapDisableRightClick, "dota_minimap_disable_rightclick", ConVarKind::Int8, 0x80, false, "Disables right clicking on the minimap.", 0},
  {Enum::ConVarId::MinimapPosition, "dota_minimap_position_option", ConVarKind::UInt32, 0x8080, false, "Minimap on Left = 0, Minimap on Right = 1.", 0},
  {Enum::ConVarId::MinimapPrimary, "dota_minimap_primary_option", ConVarKind::UInt32, 0x8080, false, "Display options for primary minimap mode. 0 = Hero icon with arrow, 1 = Arrow with player colors, 2 = Arrow with team colors, 3 = Hero icon only", 0},
  {Enum::ConVarId::MinimapSecondary, "dota_minimap_secondary_option", ConVarKind::UInt32, 0x8080, false, "Display options for secondary (alt) minimap mode. 0 = Hero icon with arrow, 1 = Arrow with player colors, 2 = Arrow with team colors, 3 = Hero icon only", 0},
  {Enum::ConVarId::MinimapBackground, "dota_minimap_background_option", ConVarKind::UInt32, 0x8080, false, "Background options for minimap. 0 = None, 1 = Simple, 2 = Realistic", 0},
  {Enum::ConVarId::HudColorblind, "dota_hud_colorblind", ConVarKind::UInt32, 0x8080, false, "Which color mode to use for HUD elements (name is legacy)", 0},
  {Enum::ConVarId::HudContextualTipsDisable, "dota_hud_contextual_tips_disable", ConVarKind::Int8, 0x8080, false, "Disable in-game contextual tips", 0},
  {Enum::ConVarId::BotMode, "dota_bot_mode", ConVarKind::Int8, 0x2000, false, "", 0},
  {Enum::ConVarId::BotDisable, "dota_bot_disable", ConVarKind::Int8, 0x400, false, "", 0},
  {Enum::ConVarId::BotDifficultyMask, "dota_bot_difficulty_mask", ConVarKind::UInt32, 0x8080, false, "Difficulties of bots to matchmake for.", 0},
  {Enum::ConVarId::BotPracticeDifficulty, "dota_bot_practice_difficulty", ConVarKind::UInt32, 0x2000, false, "Default difficulty for quick bot practice games", 0},
  {Enum::ConVarId::BotPracticeGameMode, "dota_bot_practice_gamemode", ConVarKind::UInt32, 0x2000, false, "Default game mode for bot practice games, AP = 1", 0},
  {Enum::ConVarId::BotPracticeScript, "dota_bot_practice_script", ConVarKind::Float32, 0x2000, false, "Bot script ID to use for local games.", 0},
  {Enum::ConVarId::BotPracticeSelectHero, "dota_bot_practice_select_hero", ConVarKind::String, 0x2000, false, "Force selection of a hero for the human player in practice games.", 0},
  {Enum::ConVarId::BotPracticeStart, "dota_bot_practice_start", ConVarKind::Int8, 0x2000, false, "Whether to start a local game when the map loads", 0},
  {Enum::ConVarId::BotPracticeTeam, "dota_bot_practice_team", ConVarKind::UInt32, 0x2080, false, "Default team for quick bot practice games", 0},
  {Enum::ConVarId::HeroDemoDefaultEnemy, "dota_hero_demo_default_enemy", ConVarKind::String, 0x40000080, false, "", 0},
  {Enum::ConVarId::HeroDemoDefaultEnemyVariant, "dota_hero_demo_default_enemy_variant", ConVarKind::UInt32, 0x40000080, false, "", 0},
  {Enum::ConVarId::AllVision, "dota_all_vision", ConVarKind::Int8, 0x6000, true, "", 0},
  {Enum::ConVarId::AllowInvalidOrders, "dota_allow_invalid_orders", ConVarKind::Int8, 0x4008, true, "", 0},
  {Enum::ConVarId::RoshanInitialMoveTimer, "dota_roshan_initial_move_timer", ConVarKind::Float64, 0x6000, true, "", 0},
  {Enum::ConVarId::BountyRuneSpawnTime, "dota_bounty_rune_spawn_time", ConVarKind::Float64, 0x6002, true, "", 0},
  {Enum::ConVarId::LotusRespawnTime, "dota_lotus_respawn_time", ConVarKind::UInt32, 0x6002, true, "", 0},
  {Enum::ConVarId::NeutralSpawnInterval, "dota_neutral_spawn_interval", ConVarKind::Float64, 0x400, false, "", 0},
  {Enum::ConVarId::NeutralInitialSpawnDelay, "dota_neutral_initial_spawn_delay", ConVarKind::Float64, 0x400, false, "", 0},
  {Enum::ConVarId::PowerupRuneSpawnTime, "dota_powerup_rune_spawn_time", ConVarKind::Float64, 0x6002, true, "", 0},
  {Enum::ConVarId::SavedCameraPos1, "dota_saved_camera_pos_1", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos2, "dota_saved_camera_pos_2", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos3, "dota_saved_camera_pos_3", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos4, "dota_saved_camera_pos_4", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos5, "dota_saved_camera_pos_5", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos6, "dota_saved_camera_pos_6", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos7, "dota_saved_camera_pos_7", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos8, "dota_saved_camera_pos_8", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos9, "dota_saved_camera_pos_9", ConVarKind::Undefined, 0x8080, false, "", 0},
  {Enum::ConVarId::SavedCameraPos10, "dota_saved_camera_pos_10", ConVarKind::Undefined, 0x8080, false, "", 0},
};

namespace detail {

// FNV-1a 32 over the name, same function as dota::Hash32 (kept local so this
// header stays dependency-free).
consteval std::uint32_t ConVarFnv1a32(std::string_view s) noexcept {
  std::uint32_t h = 2166136261u;
  for (const char c : s) {
    h ^= static_cast<std::uint8_t>(c);
    h *= 16777619u;
  }
  return h;
}

// Compile-time registry self-check: every id is the FNV-1a of its name, ids
// are unique, and every non-zero parent names another entry.
template <std::size_t N>
consteval bool ConVarRegistryValid(const ConVarSpec (&specs)[N]) noexcept {
  for (std::size_t i = 0; i < N; ++i) {
    const auto id = static_cast<std::uint32_t>(specs[i].id);
    if (id != ConVarFnv1a32(specs[i].name)) return false;
    for (std::size_t j = i + 1; j < N; ++j) {
      if (id == static_cast<std::uint32_t>(specs[j].id)) return false;
    }
    if (specs[i].parent != 0) {
      bool found = false;
      for (std::size_t j = 0; j < N; ++j) {
        found = found || specs[i].parent == static_cast<std::uint32_t>(specs[j].id);
      }
      if (!found) return false;
    }
  }
  return true;
}

} // namespace detail

static_assert(detail::ConVarRegistryValid(kConVarSpecs),
              "ConVar registry: id != FNV-1a(name), duplicate id, or dangling parent");

[[nodiscard]] constexpr const ConVarSpec *FindConVarSpec(std::uint32_t name_hash) noexcept {
  for (const auto &spec : kConVarSpecs) {
    if (static_cast<std::uint32_t>(spec.id) == name_hash) {
      return &spec;
    }
  }
  return nullptr;
}

[[nodiscard]] constexpr std::string_view ConVarName(Enum::ConVarId id) noexcept {
  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(id));
  return spec ? spec->name : std::string_view{};
}

[[nodiscard]] constexpr bool IsConVarChildOf(Enum::ConVarId parent,
                               Enum::ConVarId child) noexcept {
  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(child));
  return spec != nullptr && spec->parent != 0 &&
         spec->parent == static_cast<std::uint32_t>(parent);
}

[[nodiscard]] constexpr ConVarKind ConVarKindOf(Enum::ConVarId id) noexcept {
  const ConVarSpec *spec = FindConVarSpec(static_cast<std::uint32_t>(id));
  return spec ? spec->kind : ConVarKind::Unknown;
}

} // namespace dota
