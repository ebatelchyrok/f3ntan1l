#include "ability_specials_lookup.hpp"
#include "dota/generated/entity_scan_families.gen.hpp"
#include "dota/generated/game_database.gen.hpp"
#include "dota/generated/game_events.gen.hpp"
#if __has_include("generated/localization.gen.hpp")
#include "generated/localization.gen.hpp"
#define FENTANYL_HAS_LOCALIZATION_GEN 1
#else
#define FENTANYL_HAS_LOCALIZATION_GEN 0
#endif
#include "engine_bridge.hpp"
#include "host_core.hpp"
#include "internal-sdk/_globals.hpp"
#include "internal-sdk/_patterns.hpp"
#include "internal-sdk/client/structs/CBasePlayerController.hpp"
#include "internal-sdk/client/structs/CDOTA_Buff.hpp"
#include "internal-sdk/client/structs/CDOTA_ItemStockInfo.hpp"
#include "internal-sdk/client/structs/CDOTA_ModifierManager.hpp"
#include "internal-sdk/client/structs/CDOTA_NPC_Observer_Ward.hpp"
#include "internal-sdk/client/structs/CGameSceneNode.hpp"
#include "internal-sdk/client/structs/CPlayer_CameraServices.hpp"
#include "internal-sdk/client/structs/C_BaseEntity.hpp"
#include "internal-sdk/client/structs/C_BasePlayerPawn.hpp"
#include "internal-sdk/client/structs/C_DOTABaseAbility.hpp"
#include "internal-sdk/client/structs/C_DOTAGamerules.hpp"
#include "internal-sdk/client/structs/C_DOTAGamerulesProxy.hpp"
#include "internal-sdk/client/structs/C_DOTAPlayerController.hpp"
#include "internal-sdk/client/structs/C_DOTA_BaseNPC.hpp"
#include "internal-sdk/client/structs/C_DOTA_BaseNPC_Hero.hpp"
#include "internal-sdk/client/structs/C_DOTA_DataNonSpectator.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item_Physical.hpp"
#include "internal-sdk/client/structs/C_DOTA_Item_Rune.hpp"
#include "internal-sdk/client/structs/C_DOTA_PlayerResource.hpp"
#include "internal-sdk/client/structs/C_DOTA_TempTree.hpp"
#include "internal-sdk/client/structs/C_DOTA_UnitInventory.hpp"
#include "internal-sdk/client/structs/C_DOTA_Unit_Courier.hpp"
#include "internal-sdk/client/structs/ClientQuickBuyItemState.hpp"
#include "internal-sdk/client/structs/DataTeamPlayer_t.hpp"
#include "internal-sdk/client/structs/PlayerResourcePlayerData_t.hpp"
#include "internal-sdk/client/structs/PlayerResourcePlayerTeamData_t.hpp"
#include "internal-sdk/schema_runtime.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cmath>
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <winhttp.h>
#include "schema_bridge_internal.hpp"

// Split from schema_bridge.cpp (feat/host-split): byte-verbatim move, zero behavior change. // -> schema_bridge_events.cpp
namespace host_impl {

float World_GroundZ(dota::Vec3 pos) {
  // M3 sentinel hardening (actuation plan section 4 item 5): the stub
  // Trace_GroundHeight returns kTraceGroundHeightFailureZ when no sample
  // exists near xy. That value means "no terrain data", never valid ground:
  // fall back to the caller's own z instead of silently adopting the stub
  // default. The failure return stays caller-visible through
  // Trace_IsGroundHeightFailure; World_GroundZ is the legacy Vec3 path that
  // must not invent terrain. (U1/U7: replaced by the DotaMapUtils001 slot-15
  // call once its global slot and prototype resolve.)
  const float z = Trace_GroundHeight({pos.x, pos.y});
  if (Trace_IsGroundHeightFailure(z))
    return pos.z;
  return z;
}

bool World_HasLineOfSight(dota::Vec3 from, dota::Vec3 to) {
  return Trace_HasLineOfSight(from, to, false);
}

bool GameRules_IsPaused() {
  if (host::g_Mock.enabled)
    return host::g_Mock.game_paused;
  dota::Handle rules = GameRules_GetSingleton(dota::scan::kPinGamerules);
  if (!rules.IsValid())
    return false;
  bool paused = false;
  const dota::Hash32 chain[] = {
      dota::schema::FieldTrait<dota::fields::GamePaused>::kHash};
  Schema_ReadField(rules, dota::Hash("client"), chain, &paused, sizeof(paused));
  return paused;
}

float GameRules_GetFrameTime() {
  return host::g_Runtime.frame_dt > 0.0f ? host::g_Runtime.frame_dt
                                         : (1.0f / 30.0f);
}

bool Input_IsCaptured() {
  if (host::g_Mock.enabled && host::g_Mock.input_captured)
    return true;
  if (Panorama_IsPanelVisible(dota::Hash("shop")))
    return true;
  if (Panorama_IsPanelVisible(dota::Hash("HudChat")))
    return true;
  if (Panorama_IsPanelVisible(dota::Hash("scoreboard")))
    return true;
  return false;
}

bool Http_Request(uint32_t method, const char *url, const char *body, char *out,
                  size_t out_len, size_t *out_used) {
  if (out_used)
    *out_used = 0;
  if (host::g_Mock.enabled) {
    if (!url || !out)
      return false;
    if (std::string_view(url).rfind("mock://", 0) != 0)
      return false;
    constexpr char kPayload[] = "pong";
    const size_t n = std::min<size_t>(sizeof(kPayload) - 1, out_len);
    std::memcpy(out, kPayload, n);
    if (out_used)
      *out_used = n;
    (void)method;
    (void)body;
    return true;
  }
  if (method != static_cast<uint32_t>(dota::HttpMethod::Post) || !body ||
      body[0] == '\0')
    return Http_Get(url, out, out_len, out_used);

  if (!url || !out)
    return false;
  std::string_view u(url);
  bool is_https = false;
  if (u.rfind("https://", 0) == 0) {
    is_https = true;
    u.remove_prefix(8);
  } else if (u.rfind("http://", 0) == 0) {
    u.remove_prefix(7);
  } else
    return false;
  const size_t slash = u.find('/');
  const std::wstring w_host = ToWide(u.substr(0, slash));
  const std::wstring w_path =
      ToWide(slash == std::string_view::npos ? std::string_view("/")
                                             : u.substr(slash));
  const size_t colon = w_host.find(L':');
  const std::wstring w_name =
      colon == std::wstring::npos ? w_host : w_host.substr(0, colon);
  unsigned short port =
      is_https ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT;
  if (colon != std::wstring::npos)
    port = static_cast<unsigned short>(
        wcstoul(w_host.c_str() + colon + 1, nullptr, 10));
  const DWORD body_len = static_cast<DWORD>(std::strlen(body));
  bool ok = false;
  size_t got = 0;
  HINTERNET hSession =
      WinHttpOpen(L"F Kira", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                  WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
  if (!hSession)
    return false;
  HINTERNET hConnect = WinHttpConnect(hSession, w_name.c_str(), port, 0);
  if (hConnect) {
    HINTERNET hReq = WinHttpOpenRequest(
        hConnect, L"POST", w_path.c_str(), nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, is_https ? WINHTTP_FLAG_SECURE : 0);
    if (hReq) {
      if (WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                             const_cast<char *>(body), body_len, body_len, 0) &&
          WinHttpReceiveResponse(hReq, nullptr)) {
        ok = true;
        for (;;) {
          DWORD avail = 0;
          if (!WinHttpQueryDataAvailable(hReq, &avail) || avail == 0)
            break;
          if (got >= out_len)
            break;
          const DWORD chunk =
              static_cast<DWORD>(std::min<size_t>(avail, out_len - got));
          DWORD read = 0;
          if (!WinHttpReadData(hReq, out + got, chunk, &read) || read == 0)
            break;
          got += read;
        }
      }
      WinHttpCloseHandle(hReq);
    }
    WinHttpCloseHandle(hConnect);
  }
  WinHttpCloseHandle(hSession);
  if (out_used)
    *out_used = got;
  return ok;
}

size_t WriteOut(std::string_view src, char *out, size_t cap) {
  if (!out || cap == 0)
    return src.size();
  size_t n = src.size() < cap - 1 ? src.size() : cap - 1;
  if (n)
    std::memcpy(out, src.data(), n);
  out[n] = 0;
  return src.size();
}

bool FoldHas(std::string_view hay, std::string_view needle) {
  if (needle.empty())
    return true;
  auto low = [](unsigned char c) noexcept {
    return (c >= 'A' && c <= 'Z') ? static_cast<unsigned char>(c - 'A' + 'a')
                                  : c;
  };
  if (needle.size() > hay.size())
    return false;
  for (size_t i = 0; i + needle.size() <= hay.size(); ++i) {
    bool ok = true;
    for (size_t j = 0; j < needle.size(); ++j) {
      if (low(static_cast<unsigned char>(hay[i + j])) !=
          low(static_cast<unsigned char>(needle[j]))) {
        ok = false;
        break;
      }
    }
    if (ok)
      return true;
  }
  return false;
}

uint64_t Panorama_Find(dota::Hash32 id_hash) {
  host::PanelSeedHud();
  std::lock_guard<std::mutex> lock(host::g_PanelMtx);
  auto it = host::g_PanelByName.find(id_hash);
  return it == host::g_PanelByName.end() ? 0 : it->second;
}

uint64_t Panorama_Child(uint64_t parent, dota::Hash32 id_hash) {
  host::PanelSeedHud();
  std::lock_guard<std::mutex> lock(host::g_PanelMtx);
  auto it = host::g_Panels.find(parent);
  if (it == host::g_Panels.end())
    return 0;
  for (uint64_t kid : it->second.kids) {
    auto cit = host::g_Panels.find(kid);
    if (cit != host::g_Panels.end() && cit->second.name == id_hash)
      return kid;
  }
  return 0;
}

uint64_t Panorama_Parent(uint64_t panel) {
  std::lock_guard<std::mutex> lock(host::g_PanelMtx);
  auto it = host::g_Panels.find(panel);
  return it == host::g_Panels.end() ? 0 : it->second.parent;
}

size_t Panorama_ChildCount(uint64_t panel) {
  host::PanelSeedHud();
  std::lock_guard<std::mutex> lock(host::g_PanelMtx);
  auto it = host::g_Panels.find(panel);
  return it == host::g_Panels.end() ? 0 : it->second.kids.size();
}

uint64_t Panorama_ChildAt(uint64_t panel, size_t index) {
  host::PanelSeedHud();
  std::lock_guard<std::mutex> lock(host::g_PanelMtx);
  auto it = host::g_Panels.find(panel);
  if (it == host::g_Panels.end() || index >= it->second.kids.size())
    return 0;
  return it->second.kids[index];
}

bool Panorama_PanelVisible(uint64_t panel) {
  host::PanelSeedHud();
  dota::Hash32 name = 0;
  bool visible = false;
  {
    std::lock_guard<std::mutex> lock(host::g_PanelMtx);
    auto it = host::g_Panels.find(panel);
    if (it == host::g_Panels.end())
      return false;
    name = it->second.name;
    visible = it->second.visible;
  }
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  if (auto it = host::g_Mock.panorama_visible.find(name);
      it != host::g_Mock.panorama_visible.end())
    return it->second;
  return visible;
}

dota::Rect Panorama_PanelRect(uint64_t panel) {
  host::PanelSeedHud();
  dota::Hash32 name = 0;
  dota::Rect rect{};
  {
    std::lock_guard<std::mutex> lock(host::g_PanelMtx);
    auto it = host::g_Panels.find(panel);
    if (it == host::g_Panels.end())
      return {};
    name = it->second.name;
    rect = it->second.rect;
  }
  std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
  if (auto it = host::g_Mock.panorama_panels.find(name);
      it != host::g_Mock.panorama_panels.end())
    return it->second;
  return rect;
}

size_t Panorama_GetText(uint64_t panel, char *out, size_t out_len) {
  std::lock_guard<std::mutex> lock(host::g_PanelMtx);
  auto it = host::g_Panels.find(panel);
  if (it == host::g_Panels.end())
    return 0;
  return WriteOut(it->second.text, out, out_len);
}

void Panorama_SetText(uint64_t panel, std::string_view text) {
  bool found = false;
  {
    std::lock_guard<std::mutex> lock(host::g_PanelMtx);
    auto it = host::g_Panels.find(panel);
    if (it != host::g_Panels.end()) {
      it->second.text.assign(text.data(), text.size());
      found = true;
    }
  }
  // Unknown-panel write was a silent no-op; count it as a live-drop so a
  // mis-targeted Panorama write is observable (lock released before
  // NoteLiveDrop: it takes g_Omni/g_Ind locks internally).
  if (!found) {
    NoteLiveDrop(host::g_Omni.drop_panorama_live, "Panorama_SetText",
                 static_cast<uint32_t>(dota::Hash("Panorama_SetText")));
  }
}

uint64_t Menu_CreateText(uint64_t group_id, std::string_view name,
                         std::string_view initial) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::CoffEnvironment *coff_env = host::ResolveCallerCoffEnv();
  dota::Hash64 key = dota::Hash64Str(name) ^ (group_id * 1099511628211ULL);
  if (auto it = host::g_MenuPathIndex.find(key);
      it != host::g_MenuPathIndex.end()) {
    if (coff_env)
      host::TrackMenuWidget(coff_env, it->second);
    return it->second;
  }
  uint64_t id = host::g_NextMenuId++;
  host::MenuWidgetState st{};
  st.id = id;
  st.kind = 9;
  st.parent = group_id;
  st.path_hash = key;
  st.name = std::string(name);
  st.text.assign(initial.data(), initial.size());
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

size_t Menu_GetText(uint64_t widget_id, char *out, size_t out_len) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  if (it == host::g_MenuWidgets.end())
    return 0;
  return WriteOut(it->second.text, out, out_len);
}

void Menu_SetText(uint64_t widget_id, std::string_view text) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  if (it == host::g_MenuWidgets.end())
    return;
  it->second.text.assign(text.data(), text.size());
}

void Menu_SetSearch(uint64_t scope_id, std::string_view query) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::g_MenuSearch[scope_id].assign(query.data(), query.size());
}

bool Menu_WidgetMatches(uint64_t widget_id) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  if (it == host::g_MenuWidgets.end())
    return false;
  auto sit = host::g_MenuSearch.find(it->second.parent);
  if (sit == host::g_MenuSearch.end())
    return true;
  return FoldHas(it->second.name, sit->second);
}

void Menu_SetThemeColor(uint8_t slot, dota::Color color) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  if (slot < host::g_Theme.size())
    host::g_Theme[slot] = color;
}

dota::Color Menu_GetThemeColor(uint8_t slot) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  if (slot >= host::g_Theme.size())
    return {};
  return host::g_Theme[slot];
}

void Events_PostChat(dota::Hash32 channel, dota::Handle sender,
                     std::string_view text) {
  host::FeedPushChat(channel, sender, text);
}

void Events_PostOverhead(dota::Handle unit, dota::Hash32 alert, int32_t value) {
  host::FeedPushOverhead(unit, alert, value);
}

void Events_PostText(uint32_t codepoint, uint16_t vk) {
  host::FeedPushText(codepoint, vk);
}

void Events_PostGame(dota::Hash32 name, dota::Handle entity, int32_t n,
                     float f) {
  // Legacy entry point: wrap n/f as two synthetic typed values so the Ex
  // ring, the legacy ring and both topics observe the same event.
  using dota::game_events::GameEventKeyType;
  dota::GameEventExAbi ev{};
  ev.name = name;
  ev.entity = entity;
  ev.value_count = 2;
  ev.values[0].key_hash = dota::Hash("n");
  ev.values[0].type = static_cast<uint8_t>(GameEventKeyType::Long);
  ev.values[0].i = static_cast<int64_t>(n);
  ev.values[1].key_hash = dota::Hash("f");
  ev.values[1].type = static_cast<uint8_t>(GameEventKeyType::Float);
  ev.values[1].f = f;
  host::FeedPushGameEx(ev);
}

void Events_PostGameEx(const dota::GameEventExAbi *ev) {
  if (!ev)
    return;
  host::FeedPushGameEx(*ev);
}

void Events_PostGesture(dota::Handle unit, int32_t activity, float rate) {
  host::FeedPushGesture(unit, activity, rate);
}

size_t Events_CopyChat(dota::ChatLineEvent *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedChat.Copy(out, max_count);
}

size_t Events_CopyOverhead(dota::OverheadEvent *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedOverhead.Copy(out, max_count);
}

size_t Events_CopyText(dota::TextInputEvent *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedText.Copy(out, max_count);
}

size_t Events_CopyGame(dota::GameEventAbi *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedGame.Copy(out, max_count);
}

size_t Events_CopyGameEx(dota::GameEventExAbi *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedGameEx.Copy(out, max_count);
}

size_t Events_CopyGameExSince(dota::GameEventExAbi *out, size_t max_count,
                              uint64_t *cursor) {
  if (!out || !cursor)
    return 0;
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedGameEx.CopySince(out, max_count, cursor);
}

size_t Events_CopyGesture(dota::GestureEvent *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedGesture.Copy(out, max_count);
}

size_t Events_CopySpawned(dota::Handle *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedSpawned.Copy(out, max_count);
}

size_t Events_CopyDying(dota::Handle *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedDying.Copy(out, max_count);
}

void Events_PostPing(dota::Handle source, dota::Vec3 pos,
                     dota::Enum::PingType type, float game_time) {
  dota::PingEventAbi ev{};
  ev.source = source;
  ev.pos = pos;
  ev.type = type;
  ev.game_time = game_time;
  host::FeedPushPing(ev);
}

size_t Events_CopyPings(dota::PingEventAbi *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedPing.Copy(out, max_count);
}

size_t Events_CopySounds(dota::SoundEventAbi *out, size_t max_count) {
  std::lock_guard<std::mutex> lock(host::g_FeedMtx);
  return host::g_FeedSound.Copy(out, max_count);
}

inline constexpr dota::detail::CoreApiTable kHostTable = {
    .version = dota::detail::kCurrentApiVersion,
    .pin = dota::detail::kApiPin,
#define DOTA_GEN_API_BIND(ret, name, args) .name = &host_impl::name,
    DOTA_SDK_API_TABLE(DOTA_GEN_API_BIND)
#undef DOTA_GEN_API_BIND
};

const dota::detail::CoreApiTable *GetHostApiTable() noexcept {
  return &kHostTable;
}
} // namespace host_impl
