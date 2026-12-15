#pragma once

// Сгенерировано: just gen (IR 74f1c4d2e502c9f8, Dota build 11300839). Не править.

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dota::Enum {

enum class ConCommandId : uint32_t {
  CameraCenter = 0x9086219Du,
  CameraCenterOnEntity = 0x4FB2D6FBu,
  CameraFocusPlayer = 0x2BF89644u,
  CameraGetLookatPos = 0x9916C97Bu,
  CameraGetPos = 0x2FC87521u,
  CameraLerpPosition = 0xE1982C71u,
  CameraSavedPosition = 0x03BBA533u,
  CameraSetLookatPos = 0xCC3EB317u,
  CameraSetPosition = 0x65DCA54Eu,
  CourierBurst = 0x65995D7Eu,
  CourierDeliver = 0xC0023719u,
  CourierShield = 0xE96CE9F1u,
  AbilityAutocast = 0xB205291Bu,
  AbilityExecute = 0xB569FC5Au,
  AbilityLearnMode = 0x90A52687u,
  AbilityQuickcast = 0x9FD2F589u,
  SelectAll = 0xB89BB3C0u,
  SelectAllOthers = 0x775F22BAu,
  SelectAlly = 0x561BEC3Bu,
  SelectCourier = 0x6F6CFFE8u,
  SelectNeutralItem = 0x1C78B542u,
  SelectScout = 0x9AA56059u,
  SpectatorFowToggle = 0xF4211F02u,
  SpectatorDecreaseReplaySpeed = 0x205D65D0u,
  SpectatorIncreaseReplaySpeed = 0xF15AB5B8u,
  ChatWheelReload = 0xEE7F872Au,
  DemoHero = 0x1618877Cu,
  PrintFps = 0x62B8AD19u,
  ResetFps = 0xEF5EB971u,
  Apm = 0x94E9AFB0u,
  MinimapCreate = 0x7C8D8AB0u,
  TestBuyback = 0xAE6F077Cu,
  TestGlyph = 0x7D5EBB2Du,
  TutorialStart = 0x16E109C1u,
};

} // namespace dota::Enum

namespace dota {

// Compile-time console-command registry. Commands take free-form string
// args at call time (see ConCommand::Run in dota/query.hpp); typed arg
// descriptors are a follow-up needing callback-signature analysis.
struct ConCommandSpec {
  Enum::ConCommandId id;
  std::string_view name;
  std::uint64_t flags;
  bool cheat_protected = false;
  std::string_view help;
  std::uint32_t parent = 0; // 0 == root command
};

inline constexpr ConCommandSpec kConCommandSpecs[34] = {
  {Enum::ConCommandId::CameraCenter, "dota_camera_center", 0x0, false, "", 0}, 
  {Enum::ConCommandId::CameraCenterOnEntity, "dota_camera_center_on_entity", 0x0, false, "", 0}, 
  {Enum::ConCommandId::CameraFocusPlayer, "dota_camera_focus_player", 0x0, false, "", 0}, 
  {Enum::ConCommandId::CameraGetLookatPos, "dota_camera_get_lookatpos", 0x0, false, "Prints the main camera's look-at position.", 0}, 
  {Enum::ConCommandId::CameraGetPos, "dota_camera_get_pos", 0x0, false, "Prints the camera position. If you are trying to set DOTA's main camera position, you probably want to use dota_camera_get_lookatpos and dota_camera_set_lookatpos.", 0}, 
  {Enum::ConCommandId::CameraLerpPosition, "dota_camera_lerp_position", 0x0, false, "Blend the camera lookat position.", 0}, 
  {Enum::ConCommandId::CameraSavedPosition, "dota_camera_saved_position", 0x0, false, "", 0}, 
  {Enum::ConCommandId::CameraSetLookatPos, "dota_camera_set_lookatpos", 0x0, false, "Sets the main camera's look-at position from (x,y) coordinates.", 0}, 
  {Enum::ConCommandId::CameraSetPosition, "dota_camera_set_position", 0x0, false, "Set the camera lookat position.", 0}, 
  {Enum::ConCommandId::CourierBurst, "dota_courier_burst", 0x0, false, "Activate speed burst on courier", 0}, 
  {Enum::ConCommandId::CourierDeliver, "dota_courier_deliver", 0x0, false, "Order courier to deliver my items", 0}, 
  {Enum::ConCommandId::CourierShield, "dota_courier_shield", 0x0, false, "Activate speed shield on courier", 0}, 
  {Enum::ConCommandId::AbilityAutocast, "dota_ability_autocast", 0x0, false, "", 0}, 
  {Enum::ConCommandId::AbilityExecute, "dota_ability_execute", 0x0, false, "", 0}, 
  {Enum::ConCommandId::AbilityLearnMode, "dota_ability_learn_mode", 0x0, false, "Enter the mode where ability points can be spent", 0}, 
  {Enum::ConCommandId::AbilityQuickcast, "dota_ability_quickcast", 0x0, false, "", 0}, 
  {Enum::ConCommandId::SelectAll, "dota_select_all", 0x0, false, "", 0}, 
  {Enum::ConCommandId::SelectAllOthers, "dota_select_all_others", 0x0, false, "", 0}, 
  {Enum::ConCommandId::SelectAlly, "dota_select_ally", 0x0, false, "selects an ally", 0}, 
  {Enum::ConCommandId::SelectCourier, "dota_select_courier", 0x0, false, "Select a courier, or snap camera to courier if already selected", 0}, 
  {Enum::ConCommandId::SelectNeutralItem, "dota_select_neutral_item", 0x0, false, "", 0}, 
  {Enum::ConCommandId::SelectScout, "dota_select_scout", 0x0, false, "Select a scout, or snap camera to courier if already selected", 0}, 
  {Enum::ConCommandId::SpectatorFowToggle, "dota_spectator_fowtoggle", 0x0, false, "", 0}, 
  {Enum::ConCommandId::SpectatorDecreaseReplaySpeed, "dota_spectator_decreasereplayspeed", 0x0, false, "Decrease replay speed", 0}, 
  {Enum::ConCommandId::SpectatorIncreaseReplaySpeed, "dota_spectator_increasereplayspeed", 0x0, false, "Increase replay speed", 0}, 
  {Enum::ConCommandId::ChatWheelReload, "dota_chat_wheel_reload", 0x3, false, "Reload the chat wheel definition files", 0}, 
  {Enum::ConCommandId::DemoHero, "dota_demo_hero", 0x880000, false, "Enter demo mode with given hero. Usage: dota_demo_hero <hero_name> <optional: demo|fullmap>", 0}, 
  {Enum::ConCommandId::PrintFps, "cl_printfps", 0x0, false, "Print information from cl_showfps.", 0}, 
  {Enum::ConCommandId::ResetFps, "cl_resetfps", 0x0, false, "Reset information from cl_showfps.", 0}, 
  {Enum::ConCommandId::Apm, "dota_apm", 0x0, false, "", 0}, 
  {Enum::ConCommandId::MinimapCreate, "dota_minimap_create", 0x4000, true, "Does a bunch of work to create a minimap", 0}, 
  {Enum::ConCommandId::TestBuyback, "dota_test_buyback", 0x0, false, "", 0}, 
  {Enum::ConCommandId::TestGlyph, "dota_test_glyph", 0x0, false, "", 0}, 
  {Enum::ConCommandId::TutorialStart, "dota_tutorial_start", 0x0, false, "", 0}, 
};

namespace detail {

// FNV-1a 32 over the name, same function as dota::Hash32 (kept local so this
// header stays dependency-free).
consteval std::uint32_t ConCommandFnv1a32(std::string_view s) noexcept {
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
consteval bool ConCommandRegistryValid(const ConCommandSpec (&specs)[N]) noexcept {
  for (std::size_t i = 0; i < N; ++i) {
    const auto id = static_cast<std::uint32_t>(specs[i].id);
    if (id != ConCommandFnv1a32(specs[i].name)) return false;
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

static_assert(detail::ConCommandRegistryValid(kConCommandSpecs),
              "ConCommand registry: id != FNV-1a(name), duplicate id, or dangling parent");

[[nodiscard]] constexpr const ConCommandSpec *FindConCommandSpec(std::uint32_t name_hash) noexcept {
  for (const auto &spec : kConCommandSpecs) {
    if (static_cast<std::uint32_t>(spec.id) == name_hash) {
      return &spec;
    }
  }
  return nullptr;
}

[[nodiscard]] constexpr std::string_view ConCommandName(Enum::ConCommandId id) noexcept {
  const ConCommandSpec *spec = FindConCommandSpec(static_cast<std::uint32_t>(id));
  return spec ? spec->name : std::string_view{};
}

[[nodiscard]] constexpr bool IsConCommandChildOf(Enum::ConCommandId parent,
                                   Enum::ConCommandId child) noexcept {
  const ConCommandSpec *spec = FindConCommandSpec(static_cast<std::uint32_t>(child));
  return spec != nullptr && spec->parent != 0 &&
         spec->parent == static_cast<std::uint32_t>(parent);
}

} // namespace dota
