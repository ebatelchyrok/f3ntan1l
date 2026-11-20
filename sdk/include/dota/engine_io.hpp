#pragma once

#include "dota/entities.hpp"

#include <cstdint>
#include <string_view>

namespace dota {

namespace Input {

namespace detail_io {

constexpr uint32_t MouseButtonToVk(Enum::MouseButton btn) noexcept {
  switch (btn) {
  case Enum::MouseButton::Left:
    return static_cast<uint32_t>(Enum::KeyCode::Mouse1);
  case Enum::MouseButton::Right:
    return static_cast<uint32_t>(Enum::KeyCode::Mouse2);
  case Enum::MouseButton::Middle:
    return static_cast<uint32_t>(Enum::KeyCode::Mouse3);
  case Enum::MouseButton::X1:
    return static_cast<uint32_t>(Enum::KeyCode::Mouse4);
  case Enum::MouseButton::X2:
    return static_cast<uint32_t>(Enum::KeyCode::Mouse5);
  }
  return 0u;
}

} // namespace detail_io

inline Vec2 CursorScreenPos() noexcept {
  return (detail::g_Api && detail::g_Api->Input_GetCursorScreenPos)
             ? detail::g_Api->Input_GetCursorScreenPos()
             : Vec2{};
}

inline WorldPos CursorWorldPos() noexcept {
  if (!detail::g_Api || !detail::g_Api->Input_GetCursorWorldPos)
    return WorldPos{};
  const Vec3 v = detail::g_Api->Input_GetCursorWorldPos();
  return WorldPos{v.x, v.y, v.z};
}

inline CEntity EntityUnderCursor() noexcept {
  return (detail::g_Api && detail::g_Api->Input_GetEntityUnderCursor)
             ? CEntity(detail::g_Api->Input_GetEntityUnderCursor())
             : CEntity{};
}

inline bool IsKeyDown(Enum::KeyCode key) noexcept {
  return (detail::g_Api && detail::g_Api->Input_IsKeyDown)
             ? detail::g_Api->Input_IsKeyDown(static_cast<uint32_t>(key))
             : false;
}

inline bool WasKeyPressed(Enum::KeyCode key) noexcept {
  return (detail::g_Api && detail::g_Api->Input_WasKeyPressed)
             ? detail::g_Api->Input_WasKeyPressed(static_cast<uint32_t>(key))
             : false;
}

inline bool IsKeyDownOnce(Enum::KeyCode key) noexcept {
  return WasKeyPressed(key);
}

inline bool IsCursorInRect(Rect rect) noexcept {
  return rect.Contains(CursorScreenPos());
}

inline bool IsCaptured() noexcept {
  if (detail::g_Api && detail::g_Api->Input_IsCaptured &&
      detail::g_Api->Input_IsCaptured())
    return true;
  return false;
}

inline bool IsMouseDown(Enum::MouseButton button) noexcept {
  const uint32_t vk = detail_io::MouseButtonToVk(button);
  if (vk == 0u)
    return false;
  return (detail::g_Api && detail::g_Api->Input_IsKeyDown)
             ? detail::g_Api->Input_IsKeyDown(vk)
             : false;
}

} // namespace Input

namespace Camera {

inline CameraStateAbi State() noexcept {
  return (detail::g_Api && detail::g_Api->Camera_GetState)
             ? detail::g_Api->Camera_GetState()
             : CameraStateAbi{};
}

inline Vec3 Position() noexcept { return State().pos; }
inline QAngle Angles() noexcept { return State().angles; }
inline float Distance() noexcept { return State().distance; }
inline float Fov() noexcept { return State().fov; }

inline void SetDistance(float dist) noexcept {
  if (detail::g_Api && detail::g_Api->Camera_SetDistance) {
    detail::g_Api->Camera_SetDistance(dist);
  }
}

inline void SetDistance(::dota::Distance dist) noexcept {
  SetDistance(dist.units);
}

} // namespace Camera

namespace ConVar {

inline float GetFloat(Hash32 cvar_hash, float fallback = 0.0f) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_GetFloat)
             ? detail::g_Api->ConVar_GetFloat(cvar_hash, fallback)
             : fallback;
}

inline int32_t GetInt(Hash32 cvar_hash, int32_t fallback = 0) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_GetInt)
             ? detail::g_Api->ConVar_GetInt(cvar_hash, fallback)
             : fallback;
}

inline bool GetBool(Hash32 cvar_hash, bool fallback = false) noexcept {
  return GetInt(cvar_hash, fallback ? 1 : 0) != 0;
}

inline std::string_view GetString(Hash32 cvar_hash) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_GetString)
             ? detail::g_Api->ConVar_GetString(cvar_hash)
             : std::string_view{};
}

[[deprecated("Pass Hash32 or Hash(\"...\") at compile time")]]
inline float GetFloat(std::string_view name, float fallback = 0.0f) noexcept {
  return GetFloat(Hash(name), fallback);
}

[[deprecated("Pass Hash32 or Hash(\"...\") at compile time")]]
inline int32_t GetInt(std::string_view name, int32_t fallback = 0) noexcept {
  return GetInt(Hash(name), fallback);
}

[[deprecated("Pass Hash32 or Hash(\"...\") at compile time")]]
inline bool GetBool(std::string_view name, bool fallback = false) noexcept {
  return GetBool(Hash(name), fallback);
}

[[deprecated("Pass Hash32 or Hash(\"...\") at compile time")]]
inline std::string_view GetString(std::string_view name) noexcept {
  return GetString(Hash(name));
}

// --- Safe write layer (permission-gated, registry-resolved names) ---

inline bool Exists(Hash32 cvar_hash) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_FindVar)
             ? detail::g_Api->ConVar_FindVar(cvar_hash)
             : false;
}

inline bool SetFloat(Hash32 cvar_hash, float value) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_SetVarFloat)
             ? detail::g_Api->ConVar_SetVarFloat(cvar_hash, value)
             : false;
}

inline bool SetInt(Hash32 cvar_hash, int32_t value) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_SetVarInt)
             ? detail::g_Api->ConVar_SetVarInt(cvar_hash, value)
             : false;
}

inline bool SetBool(Hash32 cvar_hash, bool value) noexcept {
  return SetInt(cvar_hash, value ? 1 : 0);
}

inline bool SetString(Hash32 cvar_hash, std::string_view value) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_SetVarString)
             ? detail::g_Api->ConVar_SetVarString(cvar_hash, value)
             : false;
}

// True when `child` is registered as a child command of `parent` and the
// current permission tier may execute it.
inline bool HasChildCommand(Hash32 parent_hash, Hash32 child_hash) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_FindChildCommand)
             ? detail::g_Api->ConVar_FindChildCommand(parent_hash, child_hash)
             : false;
}

inline bool Exists(Enum::ConVarId id) noexcept {
  return Exists(static_cast<Hash32>(id));
}

inline bool SetFloat(Enum::ConVarId id, float value) noexcept {
  return SetFloat(static_cast<Hash32>(id), value);
}

inline bool SetInt(Enum::ConVarId id, int32_t value) noexcept {
  return SetInt(static_cast<Hash32>(id), value);
}

inline bool SetBool(Enum::ConVarId id, bool value) noexcept {
  return SetBool(static_cast<Hash32>(id), value);
}

inline float GetFloat(Enum::ConVarId id, float fallback = 0.0f) noexcept {
  return GetFloat(static_cast<Hash32>(id), fallback);
}

inline int32_t GetInt(Enum::ConVarId id, int32_t fallback = 0) noexcept {
  return GetInt(static_cast<Hash32>(id), fallback);
}

inline bool GetBool(Enum::ConVarId id, bool fallback = false) noexcept {
  return GetBool(static_cast<Hash32>(id), fallback);
}

inline std::string_view GetString(Enum::ConVarId id) noexcept {
  return GetString(static_cast<Hash32>(id));
}

inline bool HasChildCommand(Enum::ConVarId parent,
                            Enum::ConVarId child) noexcept {
  return HasChildCommand(static_cast<Hash32>(parent),
                         static_cast<Hash32>(child));
}

// Read-only enumeration over the compile-time registry (+ session overrides).
// No Permission gate: enumeration never writes. Live engine-backed values
// stay UNVERIFIED (see host ConVar_Get*); names resolve via FindConVarSpec.
inline size_t Count() noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_Count)
             ? detail::g_Api->ConVar_Count()
             : 0;
}

inline size_t EnumerateInto(std::span<ConVarInfoAbi> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->ConVar_Enumerate || out.empty())
    return 0;
  return detail::g_Api->ConVar_Enumerate(out.data(), out.size());
}

} // namespace ConVar

// --- Permission tiers ("sys_maxed" model) ---

namespace Permission {

inline Enum::PermissionTier GetTier() noexcept {
  const uint8_t raw = (detail::g_Api && detail::g_Api->Permission_GetTier)
                          ? detail::g_Api->Permission_GetTier()
                          : static_cast<uint8_t>(Enum::PermissionTier::User);
  return raw <= static_cast<uint8_t>(Enum::PermissionTier::Maxed)
             ? static_cast<Enum::PermissionTier>(raw)
             : Enum::PermissionTier::Maxed;
}

inline bool SetTier(Enum::PermissionTier tier) noexcept {
  return (detail::g_Api && detail::g_Api->Permission_SetTier)
             ? detail::g_Api->Permission_SetTier(static_cast<uint8_t>(tier))
             : false;
}

inline bool IsMaxed() noexcept {
  return GetTier() == Enum::PermissionTier::Maxed;
}

inline bool IsSvCheatsEnabled() noexcept {
  return (detail::g_Api && detail::g_Api->Permission_IsSvCheatsEnabled)
             ? detail::g_Api->Permission_IsSvCheatsEnabled()
             : false;
}

inline bool CanWriteConVars() noexcept {
  return (detail::g_Api && detail::g_Api->Permission_CanWriteConVars)
             ? detail::g_Api->Permission_CanWriteConVars()
             : false;
}

} // namespace Permission

namespace Panorama {

inline bool IsPanelVisible(Hash32 panel_id_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Panorama_IsPanelVisible)
             ? detail::g_Api->Panorama_IsPanelVisible(panel_id_hash)
             : false;
}

inline Rect GetPanelRect(Hash32 panel_id_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Panorama_GetPanelRect)
             ? detail::g_Api->Panorama_GetPanelRect(panel_id_hash)
             : Rect{};
}

inline bool IsShopOpen() noexcept {
  static constexpr Hash32 kShopHash = Hash("shop");
  return IsPanelVisible(kShopHash);
}

inline bool IsScoreboardOpen() noexcept {
  static constexpr Hash32 kScoreboardHash = Hash("scoreboard");
  return IsPanelVisible(kScoreboardHash);
}

inline bool IsChatOpen() noexcept {
  static constexpr Hash32 kHudChatHash = Hash("HudChat");
  static constexpr Hash32 kChatHash = Hash("Chat");
  return IsPanelVisible(kHudChatHash) || IsPanelVisible(kChatHash);
}

enum class HudPanel : uint8_t { Shop, Scoreboard, Chat, Minimap, Hud };

inline Hash32 HudPanelId(HudPanel panel) noexcept {
  switch (panel) {
  case HudPanel::Shop:
    return Hash("shop");
  case HudPanel::Scoreboard:
    return Hash("scoreboard");
  case HudPanel::Chat:
    return Hash("HudChat");
  case HudPanel::Minimap:
    return Hash("Minimap");
  case HudPanel::Hud:
    return Hash("DotaHud");
  }
  return 0u;
}

inline bool Visible(HudPanel panel) noexcept {
  return IsPanelVisible(HudPanelId(panel));
}

inline Rect Bounds(HudPanel panel) noexcept {
  return GetPanelRect(HudPanelId(panel));
}

class Panel {
  uint64_t id_ = 0;

public:
  constexpr Panel() noexcept = default;
  constexpr explicit Panel(uint64_t id) noexcept : id_(id) {}

  constexpr uint64_t Id() const noexcept { return id_; }
  constexpr explicit operator bool() const noexcept { return id_ != 0; }

  Panel Parent() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_Parent || !id_)
      return {};
    return Panel(detail::g_Api->Panorama_Parent(id_));
  }

  Panel Child(Hash32 name) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_Child || !id_)
      return {};
    return Panel(detail::g_Api->Panorama_Child(id_, name));
  }

  size_t ChildCount() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_ChildCount || !id_)
      return 0;
    return detail::g_Api->Panorama_ChildCount(id_);
  }

  Panel ChildAt(size_t index) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_ChildAt || !id_)
      return {};
    return Panel(detail::g_Api->Panorama_ChildAt(id_, index));
  }

  bool Visible() const noexcept {
    return detail::g_Api && detail::g_Api->Panorama_PanelVisible && id_ &&
           detail::g_Api->Panorama_PanelVisible(id_);
  }

  Rect Bounds() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_PanelRect || !id_)
      return {};
    return detail::g_Api->Panorama_PanelRect(id_);
  }

  fn::StrBuf<96> Text() const noexcept {
    fn::StrBuf<96> out;
    if (!detail::g_Api || !detail::g_Api->Panorama_GetText || !id_)
      return out;
    char buf[96]{};
    detail::g_Api->Panorama_GetText(id_, buf, sizeof(buf));
    out.Append(buf);
    return out;
  }

  void SetText(std::string_view text) const noexcept {
    if (detail::g_Api && detail::g_Api->Panorama_SetText && id_)
      detail::g_Api->Panorama_SetText(id_, text);
  }
};

inline Panel Find(Hash32 id) noexcept {
  if (!detail::g_Api || !detail::g_Api->Panorama_Find)
    return {};
  return Panel(detail::g_Api->Panorama_Find(id));
}

inline Panel Find(HudPanel panel) noexcept { return Find(HudPanelId(panel)); }

} // namespace Panorama

namespace feed {

inline void Chat(Hash32 channel, Handle sender,
                 std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostChat)
    detail::g_Api->Events_PostChat(channel, sender, text);
}

inline void Overhead(Handle unit, Hash32 alert, int32_t value) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostOverhead)
    detail::g_Api->Events_PostOverhead(unit, alert, value);
}

inline void Text(uint32_t codepoint, uint16_t vk = 0) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostText)
    detail::g_Api->Events_PostText(codepoint, vk);
}

inline void Game(Hash32 name, Handle entity, int32_t n = 0,
                 float f = 0.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostGame)
    detail::g_Api->Events_PostGame(name, entity, n, f);
}

inline void Gesture(Handle unit, int32_t activity, float rate = 1.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostGesture)
    detail::g_Api->Events_PostGesture(unit, activity, rate);
}

inline size_t RecentChat(ChatLineEvent *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyChat)
    return 0;
  return detail::g_Api->Events_CopyChat(out, max_count);
}

inline size_t RecentOverhead(OverheadEvent *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyOverhead)
    return 0;
  return detail::g_Api->Events_CopyOverhead(out, max_count);
}

inline size_t RecentText(TextInputEvent *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyText)
    return 0;
  return detail::g_Api->Events_CopyText(out, max_count);
}

inline size_t RecentGame(GameEventAbi *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyGame)
    return 0;
  return detail::g_Api->Events_CopyGame(out, max_count);
}

inline size_t RecentGesture(GestureEvent *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyGesture)
    return 0;
  return detail::g_Api->Events_CopyGesture(out, max_count);
}

inline size_t RecentSpawned(Handle *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopySpawned)
    return 0;
  return detail::g_Api->Events_CopySpawned(out, max_count);
}

inline size_t RecentDying(Handle *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyDying)
    return 0;
  return detail::g_Api->Events_CopyDying(out, max_count);
}

} // namespace feed

namespace Trace {

inline float GroundHeight(Vec2 xy) noexcept {
  return (detail::g_Api && detail::g_Api->Trace_GroundHeight)
             ? detail::g_Api->Trace_GroundHeight(xy)
             : 0.0f;
}

inline WorldPos SnapToGround(WorldPos pos) noexcept {
  if (!detail::g_Api || !detail::g_Api->Trace_GroundHeight)
    return pos;
  return WorldPos{pos.x, pos.y,
                  detail::g_Api->Trace_GroundHeight(Vec2{pos.x, pos.y})};
}

inline bool HasLineOfSight(WorldPos a, WorldPos b,
                           bool ignore_trees = false) noexcept {
  if (!detail::g_Api || !detail::g_Api->Trace_HasLineOfSight)
    return false;
  return detail::g_Api->Trace_HasLineOfSight(Vec3{a.x, a.y, a.z},
                                             Vec3{b.x, b.y, b.z}, ignore_trees);
}

inline bool IsHighGround(WorldPos pos, float threshold_z = 256.0f) noexcept {
  const float z = (pos.z != 0.0f) ? pos.z : GroundHeight(Vec2{pos.x, pos.y});
  return z >= threshold_z;
}

inline bool HasHeightAdvantage(WorldPos attacker_pos, WorldPos target_pos,
                               float min_delta_z = 64.0f) noexcept {
  return (attacker_pos.z - target_pos.z) >= min_delta_z;
}

inline RayCastResultAbi RayCastWorld(WorldPos origin, Vec3 dir,
                                     Distance max_dist) noexcept {
  if (!detail::g_Api || !detail::g_Api->Trace_RayCastWorld)
    return RayCastResultAbi{};
  const Vec3 start{origin.x, origin.y, origin.z};
  const float dist = max_dist.units > 0.0f ? max_dist.units : 0.0f;
  const float len = dir.Length();
  const Vec3 ndir = len > 1e-5f ? (dir / len) : Vec3{};
  const Vec3 end = start + ndir * dist;
  return detail::g_Api->Trace_RayCastWorld(start, end, dist);
}

} // namespace Trace

} // namespace dota
