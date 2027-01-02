#pragma once

#include "dota/entities.hpp"
#include "fn/strbuf.hpp"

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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec2 CursorScreenPos() noexcept {
  return (detail::g_Api && detail::g_Api->Input_GetCursorScreenPos)
             ? detail::g_Api->Input_GetCursorScreenPos()
             : Vec2{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline WorldPos CursorWorldPos() noexcept {
  if (!detail::g_Api || !detail::g_Api->Input_GetCursorWorldPos)
    return WorldPos{};
  const Vec3 v = detail::g_Api->Input_GetCursorWorldPos();
  return WorldPos{v.x, v.y, v.z};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CEntity EntityUnderCursor() noexcept {
  return (detail::g_Api && detail::g_Api->Input_GetEntityUnderCursor)
             ? CEntity(detail::g_Api->Input_GetEntityUnderCursor())
             : CEntity{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsKeyDown(Enum::KeyCode key) noexcept {
  return (detail::g_Api && detail::g_Api->Input_IsKeyDown)
             ? detail::g_Api->Input_IsKeyDown(static_cast<uint32_t>(key))
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool WasKeyPressed(Enum::KeyCode key) noexcept {
  return (detail::g_Api && detail::g_Api->Input_WasKeyPressed)
             ? detail::g_Api->Input_WasKeyPressed(static_cast<uint32_t>(key))
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsKeyDownOnce(Enum::KeyCode key) noexcept {
  return WasKeyPressed(key);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsCursorInRect(Rect rect) noexcept {
  return rect.Contains(CursorScreenPos());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsCaptured() noexcept {
  if (detail::g_Api && detail::g_Api->Input_IsCaptured &&
      detail::g_Api->Input_IsCaptured())
    return true;
  return false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline CameraStateAbi State() noexcept {
  return (detail::g_Api && detail::g_Api->Camera_GetState)
             ? detail::g_Api->Camera_GetState()
             : CameraStateAbi{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec3 Position() noexcept { return State().pos; }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline QAngle Angles() noexcept { return State().angles; }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Distance() noexcept { return State().distance; }
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float Fov() noexcept { return State().fov; }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetDistance(float dist) noexcept {
  if (detail::g_Api && detail::g_Api->Camera_SetDistance) {
    detail::g_Api->Camera_SetDistance(dist);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetDistance(::dota::Distance dist) noexcept {
  SetDistance(dist.units);
}

} // namespace Camera

namespace ConVar {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float GetFloat(Hash32 cvar_hash, float fallback = 0.0f) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_GetFloat)
             ? detail::g_Api->ConVar_GetFloat(cvar_hash, fallback)
             : fallback;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t GetInt(Hash32 cvar_hash, int32_t fallback = 0) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_GetInt)
             ? detail::g_Api->ConVar_GetInt(cvar_hash, fallback)
             : fallback;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool GetBool(Hash32 cvar_hash, bool fallback = false) noexcept {
  return GetInt(cvar_hash, fallback ? 1 : 0) != 0;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view GetString(Hash32 cvar_hash) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_GetString)
             ? detail::g_Api->ConVar_GetString(cvar_hash)
             : std::string_view{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Pass Hash32 or Hash(\"...\") at compile time")]]
inline float GetFloat(std::string_view name, float fallback = 0.0f) noexcept {
  return GetFloat(Hash(name), fallback);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Pass Hash32 or Hash(\"...\") at compile time")]]
inline int32_t GetInt(std::string_view name, int32_t fallback = 0) noexcept {
  return GetInt(Hash(name), fallback);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Pass Hash32 or Hash(\"...\") at compile time")]]
inline bool GetBool(std::string_view name, bool fallback = false) noexcept {
  return GetBool(Hash(name), fallback);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Pass Hash32 or Hash(\"...\") at compile time")]]
inline std::string_view GetString(std::string_view name) noexcept {
  return GetString(Hash(name));
}

// --- Safe write layer (permission-gated, registry-resolved names) ---

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Exists(Hash32 cvar_hash) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_FindVar)
             ? detail::g_Api->ConVar_FindVar(cvar_hash)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetFloat(Hash32 cvar_hash, float value) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_SetVarFloat)
             ? detail::g_Api->ConVar_SetVarFloat(cvar_hash, value)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetInt(Hash32 cvar_hash, int32_t value) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_SetVarInt)
             ? detail::g_Api->ConVar_SetVarInt(cvar_hash, value)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetBool(Hash32 cvar_hash, bool value) noexcept {
  return SetInt(cvar_hash, value ? 1 : 0);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetString(Hash32 cvar_hash, std::string_view value) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_SetVarString)
             ? detail::g_Api->ConVar_SetVarString(cvar_hash, value)
             : false;
}

// True when `child` is registered as a child command of `parent` and the
// current permission tier may execute it.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasChildCommand(Hash32 parent_hash, Hash32 child_hash) noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_FindChildCommand)
             ? detail::g_Api->ConVar_FindChildCommand(parent_hash, child_hash)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Exists(Enum::ConVarId id) noexcept {
  return Exists(static_cast<Hash32>(id));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetFloat(Enum::ConVarId id, float value) noexcept {
  return SetFloat(static_cast<Hash32>(id), value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetInt(Enum::ConVarId id, int32_t value) noexcept {
  return SetInt(static_cast<Hash32>(id), value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetBool(Enum::ConVarId id, bool value) noexcept {
  return SetBool(static_cast<Hash32>(id), value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float GetFloat(Enum::ConVarId id, float fallback = 0.0f) noexcept {
  return GetFloat(static_cast<Hash32>(id), fallback);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t GetInt(Enum::ConVarId id, int32_t fallback = 0) noexcept {
  return GetInt(static_cast<Hash32>(id), fallback);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool GetBool(Enum::ConVarId id, bool fallback = false) noexcept {
  return GetBool(static_cast<Hash32>(id), fallback);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view GetString(Enum::ConVarId id) noexcept {
  return GetString(static_cast<Hash32>(id));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasChildCommand(Enum::ConVarId parent,
                            Enum::ConVarId child) noexcept {
  return HasChildCommand(static_cast<Hash32>(parent),
                         static_cast<Hash32>(child));
}

// Read-only enumeration over the compile-time registry (+ session overrides).
// No Permission gate: enumeration never writes. Live engine-backed values
// stay UNVERIFIED (see host ConVar_Get*); names resolve via FindConVarSpec.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t Count() noexcept {
  return (detail::g_Api && detail::g_Api->ConVar_Count)
             ? detail::g_Api->ConVar_Count()
             : 0;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t EnumerateInto(std::span<ConVarInfoAbi> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->ConVar_Enumerate || out.empty())
    return 0;
  return detail::g_Api->ConVar_Enumerate(out.data(), out.size());
}

} // namespace ConVar

// --- Permission tiers ("sys_maxed" model) ---

namespace Permission {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Enum::PermissionTier GetTier() noexcept {
  const uint8_t raw = (detail::g_Api && detail::g_Api->Permission_GetTier)
                          ? detail::g_Api->Permission_GetTier()
                          : static_cast<uint8_t>(Enum::PermissionTier::User);
  return raw <= static_cast<uint8_t>(Enum::PermissionTier::Maxed)
             ? static_cast<Enum::PermissionTier>(raw)
             : Enum::PermissionTier::Maxed;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetTier(Enum::PermissionTier tier) noexcept {
  return (detail::g_Api && detail::g_Api->Permission_SetTier)
             ? detail::g_Api->Permission_SetTier(static_cast<uint8_t>(tier))
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsMaxed() noexcept {
  return GetTier() == Enum::PermissionTier::Maxed;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsSvCheatsEnabled() noexcept {
  return (detail::g_Api && detail::g_Api->Permission_IsSvCheatsEnabled)
             ? detail::g_Api->Permission_IsSvCheatsEnabled()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CanWriteConVars() noexcept {
  return (detail::g_Api && detail::g_Api->Permission_CanWriteConVars)
             ? detail::g_Api->Permission_CanWriteConVars()
             : false;
}

} // namespace Permission

namespace Panorama {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsPanelVisible(Hash32 panel_id_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Panorama_IsPanelVisible)
             ? detail::g_Api->Panorama_IsPanelVisible(panel_id_hash)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Rect GetPanelRect(Hash32 panel_id_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Panorama_GetPanelRect)
             ? detail::g_Api->Panorama_GetPanelRect(panel_id_hash)
             : Rect{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsShopOpen() noexcept {
  static constexpr Hash32 kShopHash = Hash("shop");
  return IsPanelVisible(kShopHash);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsScoreboardOpen() noexcept {
  static constexpr Hash32 kScoreboardHash = Hash("scoreboard");
  return IsPanelVisible(kScoreboardHash);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsChatOpen() noexcept {
  static constexpr Hash32 kHudChatHash = Hash("HudChat");
  static constexpr Hash32 kChatHash = Hash("Chat");
  return IsPanelVisible(kHudChatHash) || IsPanelVisible(kChatHash);
}

enum class HudPanel : uint8_t { Shop, Scoreboard, Chat, Minimap, Hud };

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool Visible(HudPanel panel) noexcept {
  return IsPanelVisible(HudPanelId(panel));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Panel Parent() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_Parent || !id_)
      return {};
    return Panel(detail::g_Api->Panorama_Parent(id_));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Panel Child(Hash32 name) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_Child || !id_)
      return {};
    return Panel(detail::g_Api->Panorama_Child(id_, name));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  size_t ChildCount() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_ChildCount || !id_)
      return 0;
    return detail::g_Api->Panorama_ChildCount(id_);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Panel ChildAt(size_t index) const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_ChildAt || !id_)
      return {};
    return Panel(detail::g_Api->Panorama_ChildAt(id_, index));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  bool Visible() const noexcept {
    return detail::g_Api && detail::g_Api->Panorama_PanelVisible && id_ &&
           detail::g_Api->Panorama_PanelVisible(id_);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  Rect Bounds() const noexcept {
    if (!detail::g_Api || !detail::g_Api->Panorama_PanelRect || !id_)
      return {};
    return detail::g_Api->Panorama_PanelRect(id_);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  fn::StrBuf<96> Text() const noexcept {
    fn::StrBuf<96> out;
    if (!detail::g_Api || !detail::g_Api->Panorama_GetText || !id_)
      return out;
    char buf[96]{};
    detail::g_Api->Panorama_GetText(id_, buf, sizeof(buf));
    out.Append(buf);
    return out;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void SetText(std::string_view text) const noexcept {
    if (detail::g_Api && detail::g_Api->Panorama_SetText && id_)
      detail::g_Api->Panorama_SetText(id_, text);
  }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Panel Find(Hash32 id) noexcept {
  if (!detail::g_Api || !detail::g_Api->Panorama_Find)
    return {};
  return Panel(detail::g_Api->Panorama_Find(id));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Panel Find(HudPanel panel) noexcept { return Find(HudPanelId(panel)); }

} // namespace Panorama

namespace feed {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Chat(Hash32 channel, Handle sender,
                 std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostChat)
    detail::g_Api->Events_PostChat(channel, sender, text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Overhead(Handle unit, Hash32 alert, int32_t value) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostOverhead)
    detail::g_Api->Events_PostOverhead(unit, alert, value);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Text(uint32_t codepoint, uint16_t vk = 0) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostText)
    detail::g_Api->Events_PostText(codepoint, vk);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Game(Hash32 name, Handle entity, int32_t n = 0,
                 float f = 0.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostGame)
    detail::g_Api->Events_PostGame(name, entity, n, f);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Gesture(Handle unit, int32_t activity, float rate = 1.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostGesture)
    detail::g_Api->Events_PostGesture(unit, activity, rate);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t RecentChat(ChatLineEvent *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyChat)
    return 0;
  return detail::g_Api->Events_CopyChat(out, max_count);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t RecentOverhead(OverheadEvent *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyOverhead)
    return 0;
  return detail::g_Api->Events_CopyOverhead(out, max_count);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t RecentText(TextInputEvent *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyText)
    return 0;
  return detail::g_Api->Events_CopyText(out, max_count);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t RecentGame(GameEventAbi *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyGame)
    return 0;
  return detail::g_Api->Events_CopyGame(out, max_count);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t RecentGesture(GestureEvent *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyGesture)
    return 0;
  return detail::g_Api->Events_CopyGesture(out, max_count);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t RecentSpawned(Handle *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopySpawned)
    return 0;
  return detail::g_Api->Events_CopySpawned(out, max_count);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t RecentDying(Handle *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyDying)
    return 0;
  return detail::g_Api->Events_CopyDying(out, max_count);
}

// What: публикует пинг в кольцо RecentPings и топик OnPing (инъекция
// хоста/мока; живой перехват входящих пингов союзников не подтверждён).
// Low-level: Events_PostPing, один верб на вызов.
// Cost: один верб; мьютекс кольца и публикация в EventBus.
// Thread: игровой поток, любая фаза тика.
// Unit: —
// Thread level: Game
// Phase: игровой поток, любая фаза тика.
// Price: один верб; мьютекс кольца и публикация в EventBus.
// Source: —
// Since: —
inline void Ping(Handle source, Vec3 pos,
                 Enum::PingType type = Enum::PingType::Normal,
                 float game_time = 0.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Events_PostPing)
    detail::g_Api->Events_PostPing(source, pos, type, game_time);
}

// What: последние пинги из кольца (старые первыми; локальные MiniMap_Ping
// и инъекции Events_PostPing).
// Low-level: Events_CopyPings, один верб на вызов.
// Cost: один верб; копия под мьютексом кольца.
// Thread: игровой поток, любая фаза тика.
// Unit: —
// Thread level: Game
// Phase: игровой поток, любая фаза тика.
// Price: один верб; копия под мьютексом кольца.
// Source: —
// Since: —
inline size_t RecentPings(PingEventAbi *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopyPings)
    return 0;
  return detail::g_Api->Events_CopyPings(out, max_count);
}

// What: последние звуки локального кольца (старые первыми; в mock —
// Sound_Play; живого наблюдаемого источника OnGameSound нет).
// Low-level: Events_CopySounds, один верб на вызов.
// Cost: один верб; копия под мьютексом кольца.
// Thread: игровой поток, любая фаза тика.
// Unit: —
// Thread level: Game
// Phase: игровой поток, любая фаза тика.
// Price: один верб; копия под мьютексом кольца.
// Source: —
// Since: —
inline size_t RecentSounds(SoundEventAbi *out, size_t max_count) noexcept {
  if (!detail::g_Api || !detail::g_Api->Events_CopySounds)
    return 0;
  return detail::g_Api->Events_CopySounds(out, max_count);
}

} // namespace feed

namespace Trace {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float GroundHeight(Vec2 xy) noexcept {
  return (detail::g_Api && detail::g_Api->Trace_GroundHeight)
             ? detail::g_Api->Trace_GroundHeight(xy)
             : 0.0f;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline WorldPos SnapToGround(WorldPos pos) noexcept {
  if (!detail::g_Api || !detail::g_Api->Trace_GroundHeight)
    return pos;
  return WorldPos{pos.x, pos.y,
                  detail::g_Api->Trace_GroundHeight(Vec2{pos.x, pos.y})};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasLineOfSight(WorldPos a, WorldPos b,
                           bool ignore_trees = false) noexcept {
  if (!detail::g_Api || !detail::g_Api->Trace_HasLineOfSight)
    return false;
  return detail::g_Api->Trace_HasLineOfSight(Vec3{a.x, a.y, a.z},
                                             Vec3{b.x, b.y, b.z}, ignore_trees);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsHighGround(WorldPos pos, float threshold_z = 256.0f) noexcept {
  const float z = (pos.z != 0.0f) ? pos.z : GroundHeight(Vec2{pos.x, pos.y});
  return z >= threshold_z;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool HasHeightAdvantage(WorldPos attacker_pos, WorldPos target_pos,
                               float min_delta_z = 64.0f) noexcept {
  return (attacker_pos.z - target_pos.z) >= min_delta_z;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// ---------------------------------------------------------------------------
// Hash-gated engine bridge (zero hardcode).
//
// These wrappers only name FNV-1a hashes. Module names, RVAs and vtable slots
// are resolved inside the host; an unknown hash resolves to a safe empty
// result, never to a guessed engine call.
// ---------------------------------------------------------------------------

namespace detail {
namespace engine_io_abi {

// Argument/return blocks for Interface_CallByHash. Layouts are host-visible
// through this header so both sides share one definition.
struct CvarLookupArgs {
  const char *name;
  int32_t allow_hidden;
};
struct CvarLookupRet {
  uint16_t handle;
  uint16_t reserved;
};
struct CvarCommandArgs {
  const char *name;
  int32_t allow_hidden;
};
struct CvarCommandRet {
  uint32_t handle;
};
struct CvarHandleArgs {
  uint16_t handle;
  uint16_t reserved;
};
struct CvarHandleRet {
  void *base;
};
struct LocalizeLookupArgs {
  const char *token;
};
struct LocalizeLookupRet {
  const char *text;
};
struct LocalizeLanguageRet {
  const char *code;
};
struct InputButtonArgs {
  int32_t set_index;
  int32_t button;
};
struct InputBoolRet {
  bool value;
  uint8_t reserved[3];
};
struct InputCursorArgs {
  void *hwnd;
};
struct InputCursorRet {
  float x;
  float y;
};
struct InputBiasArgs {
  void *hwnd;
  float x;
  float y;
  float scale_x;
  float scale_y;
};
struct InputBiasRet {
  void *hwnd;
  int32_t x;
  int32_t y;
  int32_t scale_x;
  int32_t scale_y;
};
struct ParticleFindArgs {
  const char *name;
  int32_t allow_missing;
};
struct ParticleFindRet {
  void *collection;
};
struct ParticleCreateArgs {
  const char *name;
  int32_t a;
  int32_t b;
  uint8_t c;
  int32_t d;
  int32_t e;
};
struct ParticleCreateRet {
  void *effect;
};

// FNV-1a method selectors. Values are compile-time; hosts dispatch on them.
inline constexpr Hash32 kFindConVar = Hash("FindConVar");
inline constexpr Hash32 kFindCommandBase = Hash("FindCommandBase");
inline constexpr Hash32 kGetCommandBase = Hash("GetCommandBase");
inline constexpr Hash32 kLocalizeFindSafe = Hash("FindSafe");
inline constexpr Hash32 kLocalizeFind = Hash("Find");
inline constexpr Hash32 kLocalizeLanguage = Hash("GetLanguage");
inline constexpr Hash32 kRawButtonState = Hash("RawButtonState");
inline constexpr Hash32 kGetCursorPosition = Hash("GetCursorPosition");
inline constexpr Hash32 kGetCursorBias = Hash("GetCursorBias");
inline constexpr Hash32 kSetCursorBias = Hash("SetCursorBias");
inline constexpr Hash32 kFindParticleSystem = Hash("FindParticleSystem");
inline constexpr Hash32 kCreateParticleCollection =
    Hash("CreateParticleCollection");
inline constexpr Hash32 kQueryInterface = Hash("QueryInterface");

// Interface selectors (FNV-1a of the version string).
inline constexpr Hash32 kCvar = Hash("VEngineCvar007");
inline constexpr Hash32 kLocalize = Hash("Localize_001");
inline constexpr Hash32 kInputSystem = Hash("InputSystemVersion001");
inline constexpr Hash32 kParticleSystem = Hash("ParticleSystemMgr003");
inline constexpr Hash32 kResourceSystem = Hash("ResourceSystem013");
inline constexpr Hash32 kResourceManifestRegistry =
    Hash("ResourceManifestRegistry001");
inline constexpr Hash32 kResourceHandleUtils = Hash("ResourceHandleUtils001");

} // namespace engine_io_abi
} // namespace detail

namespace Engine {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint32_t InterfaceStatus(Hash32 interface_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Interface_GetStatus)
             ? detail::g_Api->Interface_GetStatus(interface_hash)
             : 0u;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void *AcquireInterface(Hash32 interface_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Interface_Acquire)
             ? detail::g_Api->Interface_Acquire(interface_hash)
             : nullptr;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CallByHash(Hash32 interface_hash, Hash32 method_hash,
                       const void *args_blob, size_t args_size, void *out_ret,
                       size_t ret_size) noexcept {
  return (detail::g_Api && detail::g_Api->Interface_CallByHash)
             ? detail::g_Api->Interface_CallByHash(interface_hash, method_hash,
                                                  args_blob, args_size,
                                                  out_ret, ret_size)
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void *Global(Hash32 global_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Global_Get)
             ? detail::g_Api->Global_Get(global_hash)
             : nullptr;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void *Resource(Hash32 resource_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Resource_Acquire)
             ? detail::g_Api->Resource_Acquire(resource_hash)
             : nullptr;
}

} // namespace Engine

namespace Schema {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int32_t ResolveOffsetByHash(Hash32 mod_hash, Hash32 class_hash,
                                   Hash32 field_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Schema_ResolveOffsetByHash)
             ? detail::g_Api->Schema_ResolveOffsetByHash(mod_hash, class_hash,
                                                        field_hash)
             : -1;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool GetStatic(Hash32 mod_hash, Hash32 class_hash, Hash32 field_hash,
                      void *out_bytes, size_t size) noexcept {
  return (detail::g_Api && detail::g_Api->Schema_GetStatic)
             ? detail::g_Api->Schema_GetStatic(mod_hash, class_hash, field_hash,
                                              out_bytes, size)
             : false;
}

} // namespace Schema

namespace CvarProbe {

// Interface lookup only: VEngineCvar007 exposes FindCommandBase (slot 11),
// FindConVar (slot 17) and handle -> record (slot 44). Value get/set is not on
// the interface and is intentionally absent here.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool FindConVar(const char *name, bool allow_hidden,
                       uint16_t &out_handle) noexcept {
  detail::engine_io_abi::CvarLookupArgs args{name, allow_hidden ? 1 : 0};
  detail::engine_io_abi::CvarLookupRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kCvar,
                          detail::engine_io_abi::kFindConVar, &args,
                          sizeof(args), &ret, sizeof(ret)))
    return false;
  out_handle = ret.handle;
  return ret.handle != static_cast<uint16_t>(~uint16_t{0});
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool FindCommand(const char *name, bool allow_hidden,
                        uint32_t &out_handle) noexcept {
  detail::engine_io_abi::CvarCommandArgs args{name, allow_hidden ? 1 : 0};
  detail::engine_io_abi::CvarCommandRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kCvar,
                          detail::engine_io_abi::kFindCommandBase, &args,
                          sizeof(args), &ret, sizeof(ret)))
    return false;
  out_handle = ret.handle;
  return ret.handle != ~uint32_t{0};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void *CommandBase(uint16_t handle) noexcept {
  detail::engine_io_abi::CvarHandleArgs args{handle, 0};
  detail::engine_io_abi::CvarHandleRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kCvar,
                          detail::engine_io_abi::kGetCommandBase, &args,
                          sizeof(args), &ret, sizeof(ret)))
    return nullptr;
  return ret.base;
}

} // namespace CvarProbe

// Named Localize, not Localizer: dota::Localizer is an alias of GameLocalizer
// (same header below), and a namespace alias cannot be reopened.
namespace Localize {

// Returns a token translation. On a miss the engine echoes the input token
// (FindSafe contract), so this is not an existence test. The pointer is owned
// by the engine and must not outlive the calling frame.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view Find(Hash32 token_hash, bool safe = true) noexcept {
  (void)safe;
  return (detail::g_Api && detail::g_Api->Localizer_FindToken)
             ? detail::g_Api->Localizer_FindToken(token_hash)
             : std::string_view{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view FindSafe(const char *token) noexcept {
  detail::engine_io_abi::LocalizeLookupArgs args{token};
  detail::engine_io_abi::LocalizeLookupRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kLocalize,
                          detail::engine_io_abi::kLocalizeFindSafe, &args,
                          sizeof(args), &ret, sizeof(ret)) || !ret.text)
    return std::string_view{};
  return std::string_view(ret.text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view FindToken(const char *token) noexcept {
  detail::engine_io_abi::LocalizeLookupArgs args{token};
  detail::engine_io_abi::LocalizeLookupRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kLocalize,
                          detail::engine_io_abi::kLocalizeFind, &args,
                          sizeof(args), &ret, sizeof(ret)) || !ret.text)
    return std::string_view{};
  return std::string_view(ret.text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view Language() noexcept {
  detail::engine_io_abi::LocalizeLanguageRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kLocalize,
                          detail::engine_io_abi::kLocalizeLanguage, nullptr, 0,
                          &ret, sizeof(ret)) ||
      !ret.code)
    return std::string_view{};
  return std::string_view(ret.code);
}

} // namespace Localize

namespace Input {

// Raw 512-bit button-set bit test (InputSystemVersion001 slots 19-22, exposed
// as an index; set_index 0..3, unknown indices return false).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool RawButtonState(int32_t set_index, int32_t button) noexcept {
  detail::engine_io_abi::InputButtonArgs args{set_index, button};
  detail::engine_io_abi::InputBoolRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kInputSystem,
                          detail::engine_io_abi::kRawButtonState, &args,
                          sizeof(args), &ret, sizeof(ret)))
    return false;
  return ret.value;
}

// GetCursorPosition (slot 47): engine window-bias/scale aware cursor position.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CursorPosition(float &out_x, float &out_y,
                           void *hwnd = nullptr) noexcept {
  detail::engine_io_abi::InputCursorArgs args{hwnd};
  detail::engine_io_abi::InputCursorRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kInputSystem,
                          detail::engine_io_abi::kGetCursorPosition, &args,
                          sizeof(args), &ret, sizeof(ret)))
    return false;
  out_x = ret.x;
  out_y = ret.y;
  return true;
}

// Reads the current window bias/scale (slot 63).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CursorBias(void *&out_hwnd, int32_t &out_x, int32_t &out_y,
                       int32_t &out_scale_x, int32_t &out_scale_y) noexcept {
  detail::engine_io_abi::InputBiasRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kInputSystem,
                          detail::engine_io_abi::kGetCursorBias, nullptr, 0,
                          &ret, sizeof(ret)))
    return false;
  out_hwnd = ret.hwnd;
  out_x = ret.x;
  out_y = ret.y;
  out_scale_x = ret.scale_x;
  out_scale_y = ret.scale_y;
  return true;
}

// Writes the window bias/scale (slot 64).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool SetCursorBias(void *hwnd, float x, float y, float scale_x,
                          float scale_y) noexcept {
  detail::engine_io_abi::InputBiasArgs args{hwnd, x, y, scale_x, scale_y};
  return Engine::CallByHash(detail::engine_io_abi::kInputSystem,
                            detail::engine_io_abi::kSetCursorBias, &args,
                            sizeof(args), nullptr, 0);
}

} // namespace Input

// Named ParticleFx, not Particle: dota::Particle lives in dota/services.hpp
// (canonical home since SAM-63 §4.3). The facade returns the engine's
// particle-effect id (0 on failure); wrap it with dota::CParticle at the call
// site when a typed handle is wanted.
namespace ParticleFx {

inline int32_t CreateByHash(Hash32 path_hash, Enum::ParticleAttachment attach,
                            CEntity owner = {}) noexcept {
  if (!detail::g_Api || !detail::g_Api->Particle_CreateByHash)
    return 0;
  return detail::g_Api->Particle_CreateByHash(path_hash, attach, owner.Id());
}

[[deprecated("Pass a compile-time Hash32 via CreateByHash")]]
inline int32_t CreateHashed(std::string_view vpcf,
                            Enum::ParticleAttachment attach,
                            CEntity owner = {}) noexcept {
  return CreateByHash(Hash(vpcf), attach, owner);
}

// ParticleSystemMgr003 slot 14: name -> collection asset.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool FindSystem(const char *name, bool allow_missing,
                       void *&out_collection) noexcept {
  detail::engine_io_abi::ParticleFindArgs args{name, allow_missing ? 1 : 0};
  detail::engine_io_abi::ParticleFindRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kParticleSystem,
                          detail::engine_io_abi::kFindParticleSystem, &args,
                          sizeof(args), &ret, sizeof(ret)))
    return false;
  out_collection = ret.collection;
  return true;
}

// ParticleSystemMgr003 slot 17: one-call create; an unknown name does not
// fail, the engine substitutes error.vpcf.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool CreateCollection(const char *name, void *&out_effect) noexcept {
  detail::engine_io_abi::ParticleCreateArgs args{name, 0, 0, 0, 0, 0};
  detail::engine_io_abi::ParticleCreateRet ret{};
  if (!Engine::CallByHash(detail::engine_io_abi::kParticleSystem,
                          detail::engine_io_abi::kCreateParticleCollection,
                          &args, sizeof(args), &ret, sizeof(ret)))
    return false;
  out_effect = ret.effect;
  return true;
}

} // namespace ParticleFx

// Канонический дом Engine::SetQuickBuy + Panorama-enum + MiniMap/Chat/
// GameLocalizer (SAM-63 §4.3): перенесено из umbrella_parity.hpp.
// Тонкие вербы поверх существующих Engine_*/Panorama_*/MiniMap_*/Chat_*
// вызовов; нового ABI нет.

namespace Engine {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetQuickBuy(ItemId id, bool reset = true) noexcept {
  if (detail::g_Api && detail::g_Api->Engine_SetQuickBuy) {
    detail::g_Api->Engine_SetQuickBuy(static_cast<Hash32>(id), reset);
  }
}

} // namespace Engine

namespace Panorama {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsPanelVisible(Enum::PanelId id) noexcept {
  return IsPanelVisible(static_cast<Hash32>(id));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Rect GetPanelRect(Enum::PanelId id) noexcept {
  return GetPanelRect(static_cast<Hash32>(id));
}

} // namespace Panorama

namespace Sound {

// What: проиграть звук по кодоген-ID; в mock публикует событие в ленту/топик
// OnGameSound, вне mock живой вызов движка не подтверждён (NoteLiveDrop).
// Low-level: Sound_Play, один верб на вызов.
// Cost: один верб; мьютекс GUID, чтение game_time, публикация в mock.
// Thread: поток отрисовки, фаза отрисовки/действия пользователя.
// Unit: —
// Thread level: Draw
// Phase: поток отрисовки, фаза отрисовки/действия пользователя.
// Price: один верб; мьютекс GUID, чтение game_time, публикация в mock.
// Source: —
// Since: —
inline uint32_t Play(Hash32 sound_hash, Vector pos, float volume = 1.0f,
                     CEntity source = CEntity()) noexcept {
  if (!detail::g_Api || !detail::g_Api->Sound_Play)
    return 0;
  return detail::g_Api->Sound_Play(sound_hash, pos, volume, source.Id());
}

} // namespace Sound

namespace MiniMap {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Ping(Vector world_pos,
                 Enum::PingType type = Enum::PingType::Normal) noexcept {
  if (detail::g_Api && detail::g_Api->MiniMap_Ping) {
    detail::g_Api->MiniMap_Ping(world_pos, type);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DrawCircle(Vector world_pos, Color col,
                       float size = 6.0f) noexcept {
  if (detail::g_Api && detail::g_Api->MiniMap_DrawCircle) {
    detail::g_Api->MiniMap_DrawCircle(world_pos, col, size);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Line(Vector from, Vector to, Color col,
                 float thickness = 2.0f) noexcept {
  if (detail::g_Api && detail::g_Api->MiniMap_DrawLine) {
    detail::g_Api->MiniMap_DrawLine(from, to, col, thickness);
    return;
  }
  DrawCircle(from, col, thickness);
  DrawCircle(to, col, thickness);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void DrawHeroIcon(HeroId hero_id, Vector world_pos,
                         Color col = Color::White(),
                         float size = 24.0f) noexcept {
  if (detail::g_Api && detail::g_Api->MiniMap_DrawHeroIcon) {
    detail::g_Api->MiniMap_DrawHeroIcon(static_cast<Hash32>(hero_id), world_pos,
                                        col, size);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsCursorOnMinimap() noexcept {
  return (detail::g_Api && detail::g_Api->MiniMap_IsCursorOnMinimap)
             ? detail::g_Api->MiniMap_IsCursorOnMinimap()
             : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec2 WorldToMinimap(Vector world_pos) noexcept {
  return (detail::g_Api && detail::g_Api->Gui_WorldToMinimap)
             ? detail::g_Api->Gui_WorldToMinimap(world_pos)
             : Vec2{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector MinimapToWorld(Vec2 screen_pt) noexcept {
  return (detail::g_Api && detail::g_Api->Gui_MinimapToWorld)
             ? detail::g_Api->Gui_MinimapToWorld(screen_pt)
             : Vector{};
}

} // namespace MiniMap

namespace GameLocalizer {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view FindToken(Hash32 token_hash) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindToken)
             ? detail::g_Api->Localizer_FindToken(token_hash)
             : std::string_view{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view FindAbilityName(AbilityId id) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindAbilityName)
             ? detail::g_Api->Localizer_FindAbilityName(static_cast<Hash32>(id))
             : std::string_view{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view FindItemName(ItemId id) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindItemName)
             ? detail::g_Api->Localizer_FindItemName(static_cast<Hash32>(id))
             : std::string_view{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view FindNpcName(HeroId id) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindNpcName)
             ? detail::g_Api->Localizer_FindNpcName(static_cast<Hash32>(id))
             : std::string_view{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view FindNpcName(UnitClassId id) noexcept {
  return (detail::g_Api && detail::g_Api->Localizer_FindNpcName)
             ? detail::g_Api->Localizer_FindNpcName(static_cast<Hash32>(id))
             : std::string_view{};
}

} // namespace GameLocalizer

namespace Localizer = GameLocalizer;

namespace Chat {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PrintClient(std::string_view channel,
                        std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Chat_PrintClient) {
    detail::g_Api->Chat_PrintClient(channel, text);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Say(std::string_view channel, std::string_view text) noexcept {
  if (detail::g_Api && detail::g_Api->Chat_Say) {
    detail::g_Api->Chat_Say(channel, text);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PrintClient(Enum::ChatChannel channel,
                        std::string_view text) noexcept {
  PrintClient(Enum::ChatChannelName(channel), text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Say(Enum::ChatChannel channel, std::string_view text) noexcept {
  Say(Enum::ChatChannelName(channel), text);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Roll(int32_t min_val, int32_t max_val) noexcept {
  if (detail::g_Api && detail::g_Api->Chat_Roll) {
    detail::g_Api->Chat_Roll(min_val, max_val);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Flip() noexcept {
  if (detail::g_Api && detail::g_Api->Chat_Flip) {
    detail::g_Api->Chat_Flip();
  }
}

} // namespace Chat

} // namespace dota
