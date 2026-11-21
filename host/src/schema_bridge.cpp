#include "ability_specials_lookup.hpp"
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

namespace host {

uintptr_t GetClientBase() noexcept;

} // namespace host

// Defined later in this file / in the included detail fragments; the
// AbilityValues evaluator below needs them before their definitions.
namespace host_impl {

std::string_view Ability_GetName(dota::Handle ab);
int32_t Ability_GetLevel(dota::Handle ab);
dota::Handle Ability_GetOwnerNPC(dota::Handle ab);
dota::Handle NPC_GetAbilityById(dota::Handle npc, dota::Hash32 ability_id_hash);
bool NPC_HasScepter(dota::Handle npc);
bool NPC_HasShard(dota::Handle npc);

} // namespace host_impl

namespace host_impl {
namespace {

std::wstring g_StorageRoot;

#pragma comment(lib, "winhttp.lib")

std::wstring ToWide(std::string_view s) {
  std::wstring w(s.size(), L'\0');
  w.resize(MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()),
                               w.data(), static_cast<int>(w.size())));
  return w;
}

std::wstring FindGameRoot() {
  wchar_t path[MAX_PATH];
  if (GetModuleFileNameW(reinterpret_cast<HMODULE>(host::GetClientBase()), path,
                         MAX_PATH) == 0)
    return {};
  std::wstring dir = path;
  const size_t sep = dir.rfind(L'\\');
  if (sep != std::wstring::npos)
    dir.resize(sep);
  for (int depth = 0; depth < 8 && !dir.empty(); ++depth) {
    if (GetFileAttributesW((dir + L"\\dota2.exe").c_str()) !=
        INVALID_FILE_ATTRIBUTES)
      return dir;
    const size_t slash = dir.find_last_of(L"/\\");
    if (slash == std::wstring::npos || slash == 0)
      break;
    dir.resize(slash);
  }
  return {};
}

std::wstring StorageRootDir() {
  if (!g_StorageRoot.empty()) {
    if (g_StorageRoot.find(L':') != std::wstring::npos)
      return g_StorageRoot;
    const std::wstring root = FindGameRoot();
    return root.empty() ? std::wstring{} : root + L"\\" + g_StorageRoot;
  }
  const std::wstring root = FindGameRoot();
  return root.empty() ? std::wstring(L"dota2\\fenv") : root + L"\\dota2\\fenv";
}

std::wstring StorageFilePath(uint32_t key) {
  const std::wstring dir = StorageRootDir();
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  wchar_t name[32];
  swprintf_s(name, L"%08X.bin", key);
  return dir + L"\\" + name;
}

} // namespace

bool Storage_SetRoot(const char *root) {
  g_StorageRoot.clear();
  if (root) {
    std::wstring w = ToWide(root);
    while (w.size() > 1 && w.back() == L'\\')
      w.pop_back();
    g_StorageRoot = std::move(w);
  }
  return true;
}

const char *Storage_GetRoot() {
  static std::string s_path;
  const std::wstring w =
      g_StorageRoot.empty() ? StorageRootDir() : g_StorageRoot;
  s_path.clear();
  s_path.reserve(w.size());
  for (wchar_t c : w)
    s_path.push_back(static_cast<char>(c));
  return s_path.c_str();
}

bool Storage_Set(uint32_t key, const void *data, size_t size) {
  const std::wstring path = StorageFilePath(key);
  HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                         FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE)
    return false;
  bool ok = true;
  if (size > 0 && data) {
    DWORD written = 0;
    ok = WriteFile(h, data, static_cast<DWORD>(size), &written, nullptr) &&
         written == static_cast<DWORD>(size);
  }
  CloseHandle(h);
  return ok;
}

bool Storage_Get(uint32_t key, void *out, size_t size, size_t *out_size) {
  const std::wstring path = StorageFilePath(key);
  HANDLE h = CreateFileW(path.c_str(), GENERIC_READ,
                         FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                         OPEN_EXISTING, 0, nullptr);
  if (h == INVALID_HANDLE_VALUE)
    return false;
  const DWORD fsize = GetFileSize(h, nullptr);
  DWORD read = 0;
  const DWORD n = static_cast<DWORD>(std::min<size_t>(fsize, size));
  const bool ok = n == 0 || ReadFile(h, out, n, &read, nullptr);
  CloseHandle(h);
  if (out_size)
    *out_size = static_cast<size_t>(fsize);
  return ok && read == n;
}

bool Http_Get(const char *url, char *out, size_t out_len, size_t *out_used) {
  if (out_used)
    *out_used = 0;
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
        hConnect, L"GET", w_path.c_str(), nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, is_https ? WINHTTP_FLAG_SECURE : 0);
    if (hReq) {
      if (WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                             WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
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

} // namespace host_impl

namespace host {

MockWorldState g_Mock;

struct CachedUnitBundle {
  uint32_t tick = 0;
  dota::HeroInfo info{};
  std::string unit_name;
  std::string class_name;
  dota::Hash32 class_hash = 0;
  int32_t player_id = -1;
  int32_t facet_id = 0;
  std::vector<dota::ActionInfo> actions;
  std::vector<dota::Handle> abilities;
  std::vector<dota::Handle> items;
  std::vector<dota::Handle> buffs;
};

struct CachedBuffInfo {
  dota::Handle id{};
  dota::Handle parent{};
  dota::Handle caster{};
  dota::Handle ability{};
  std::string name;
  dota::Hash32 name_hash = 0;
  float duration = 0.0f;
  float die_time = 0.0f;
  int32_t stacks = 0;
  bool is_debuff = false;
  int32_t serial = 0;
  const void *live_ptr = nullptr;
};

struct DamageHistoryEntry {
  dota::Handle source{};
  dota::Handle target{};
  dota::Handle ability{};
  float damage = 0.0f;
  float game_time = 0.0f;
};

struct UnitLeaseEntry {
  uint64_t owner_token = 0;
  int32_t priority = 0;
  float expire_game_time = 0.0f;
};

struct RecentOrderTagEntry {
  dota::Handle unit{};
  dota::Enum::UnitOrder order = dota::Enum::UnitOrder::None;
  dota::Handle target{};
  dota::Vec3 pos{};
  dota::Hash32 tag_hash = 0;
  float game_time = 0.0f;
};

struct RuntimeState {
  std::recursive_mutex mtx;
  uintptr_t client_base = 0;
  uintptr_t engine2_base = 0;
  uint32_t tick_count = 0;
  float game_time = 0.0f;
  float dota_time = 0.0f;
  float frame_dt = 1.0f / 30.0f;
  dota::Enum::GameState game_state = dota::Enum::GameState::Init;
  bool is_daytime = true;
  bool is_nightstalker_night = false;
  float time_of_day = 0.5f;
  std::array<float, 15> glyph_cd{};
  std::array<float, 15> scan_cd{};
  std::array<int32_t, 15> scan_charges{};

  dota::Handle local_hero{};
  dota::Handle tempest_double{};
  dota::Handle gamerules_handle{};
  void *gamerules_ptr = nullptr;
  dota::Handle player_resource_handle{};
  void *player_resource_ptr = nullptr;
  dota::Handle local_controller_handle{};
  int32_t local_player_id = -1;

  std::vector<dota::Handle> all_heroes;
  std::vector<dota::Handle> all_creeps;
  std::vector<dota::Handle> all_towers;
  std::vector<dota::Handle> all_buildings;
  std::vector<dota::Handle> all_couriers;
  std::vector<dota::Handle> all_live_entities;
  std::vector<dota::Handle> controlled_units;
  std::unordered_map<uint64_t, const void *> live_class_infos;
  std::unordered_map<uint64_t, CachedUnitBundle> unit_cache;
  std::unordered_map<uint64_t, dota::ActionInfo> action_cache;
  std::unordered_map<uint64_t, std::string> action_names;
  std::unordered_map<uint64_t, int32_t> action_costs;
  std::unordered_map<uint64_t, int32_t> action_charges;
  std::unordered_map<uint64_t, CachedBuffInfo> buff_cache;
  std::unordered_map<uint64_t, dota::Handle> live_buff_handles;
  uint64_t next_live_buff_seq = 1;

  std::vector<dota::TreeInfoAbi> trees;
  std::vector<dota::RuneInfoAbi> runes;
  std::vector<dota::PhysicalItemInfoAbi> physical_items;
  std::vector<dota::ThinkerInfoAbi> thinkers;
  std::vector<dota::WardInfoAbi> wards;
  std::vector<dota::TrackingProjectileAbi> tracking_projectiles;
  std::vector<dota::LinearProjectileEventAbi> linear_projectiles;
  std::vector<dota::AttackEventAbi> attacks;
  std::vector<dota::PlayerEconomyAbi> economies;
  // Per-tick identity cache rebuilt by ScanLiveEntityChunksLocked from
  // CBasePlayerController (name hash / SteamID64 / HLTV) and
  // C_DOTA_PlayerResource::m_vecPlayerData (SteamID64 / team / bot).
  std::unordered_map<int32_t, dota::PlayerInfoAbi> player_identity;

  // C_DOTA_DataNonSpectator singleton reached through the same identity walk
  // (it is an ordinary entity; no baked address). m_vecDataTeam holds the
  // DataTeamPlayer_t gold/farm block.
  dota::Handle data_non_spectator_handle{};
  void *data_non_spectator_ptr = nullptr;

  // C_DOTATeam entities, indexed by static_cast<size_t>(Enum::TeamNum).
  std::array<dota::Handle, 16> team_handles{};
  std::vector<dota::TeamStatsAbi> team_stats;

  // Live entity class census built from the identity walk (bounded; the
  // schema class meta cache is keyed by CSchemaClassInfo*, so class-name
  // hashing happens once per class, not per entity).
  std::vector<dota::ClassCensusEntryAbi> class_census;
  std::unordered_map<dota::Hash32, uint32_t> class_census_index;
  dota::WorldCensusAbi census{};

  // Provenance counters for the live economy/team readers (this tick).
  dota::EconomyDiagnosticsAbi econ_diag{};
  std::unordered_map<int32_t, std::vector<dota::Hash32>> quick_buy;
  std::unordered_map<dota::Hash32, std::array<int32_t, 15>> item_stock;
  dota::CameraStateAbi camera{};
  std::unordered_map<uint32_t, bool> live_keys_down;
  std::unordered_map<uint32_t, bool> live_prev_keys_down;
  std::unordered_map<uint32_t, bool> live_pressed_this_tick;

  std::unordered_map<uint64_t, std::vector<dota::Handle>> grid_npc_maps;
  uint64_t next_grid_map = 1;

  // Cross-tick delta state for event publishing
  std::unordered_set<uint64_t> emitted_entities;
  std::unordered_map<uint64_t, dota::Handle> emitted_buff_parents;
  struct UnitWatch {
    bool alive = false;
    bool dormant = false;
    uint64_t items = 0;
  };
  struct BuffWatch {
    int32_t stacks = 0;
    float duration = 0.0f;
  };
  std::unordered_map<uint64_t, UnitWatch> unit_watch;
  std::unordered_map<uint64_t, BuffWatch> buff_watch;
  dota::Enum::GameState emitted_game_state = dota::Enum::GameState::Init;
  bool emitted_game_state_valid = false;

  // Monitor snapshot deltas (refreshed every tick, published as events).
  std::unordered_set<uint32_t> emitted_linear_ids;
  std::vector<dota::TeleportInfoAbi> emitted_tps;
  dota::RoshanStatusAbi emitted_roshan{};
  bool emitted_roshan_valid = false;
  bool emitted_gameend_fired = false;

  // FoW awareness & cooldown estimation state
  std::unordered_map<uint64_t, dota::LastSeenInfoAbi> last_seen_heroes;
  std::unordered_map<uint64_t, float> last_known_hero_speed;
  std::unordered_map<uint64_t, float> ability_cd_end_time;

  // Phase 3: Stateful trackers, arbitration, camps, UI selection, localizer
  // reverse cache
  std::unordered_map<int32_t, dota::TrackedParticleAbi> tracked_particles;
  std::vector<int32_t> tracked_particle_order;
  int32_t next_particle_id = 1;
  std::unordered_map<int32_t, bool> particle_should_draw;
  std::vector<DamageHistoryEntry> damage_history;
  std::unordered_map<uint64_t, dota::UnitAnimationStateAbi> unit_animations;
  std::unordered_map<uint64_t, float> last_manual_order_time;
  std::unordered_map<uint64_t, UnitLeaseEntry> unit_leases;
  std::vector<RecentOrderTagEntry> recent_tagged_orders;
  std::vector<dota::CampBoxInfoAbi> camp_boxes;

  // Live monitors: focus-fire (victim raw -> last published signature, so
  // OnFocusFire fires on change/threshold only) and FoW camp activity
  // (camp id -> last fire game_time, 5s debounce).
  std::unordered_map<uint64_t, uint64_t> focusfire_sigs;
  std::unordered_map<uint32_t, float> fow_camp_last_fire;
  std::vector<dota::Handle> selected_units;
  bool selection_cleared = false;
  dota::Handle query_unit{};
  std::unordered_map<int32_t, dota::PlayerNeutralInfoAbi> player_neutral_info;
  std::unordered_map<dota::Hash32, std::string> known_name_by_hash;
  int32_t orders_this_tick = 0;
  uint32_t orders_tick_id = 0;
};

RuntimeState g_Runtime;

uintptr_t GetClientBase() noexcept {
  if (g_Runtime.client_base)
    return g_Runtime.client_base;
  g_Runtime.client_base =
      reinterpret_cast<uintptr_t>(GetModuleHandleA("client.dll"));
  return g_Runtime.client_base;
}

uintptr_t GetEngineBase() noexcept {
  if (g_Runtime.engine2_base)
    return g_Runtime.engine2_base;
  g_Runtime.engine2_base =
      reinterpret_cast<uintptr_t>(GetModuleHandleA("engine2.dll"));
  return g_Runtime.engine2_base;
}

namespace {

EventBus g_EventBus;
ModuleManager g_ModuleManager;
SchemaBridge g_SchemaBridge;

std::mutex g_StringMtx;
std::deque<std::string> g_InternedStrings;
std::unordered_map<std::string, std::string_view> g_InternLookup;

std::string_view InternString(std::string_view sv) {
  if (sv.empty())
    return {};
  std::lock_guard<std::mutex> lock(g_StringMtx);
  std::string key(sv);
  if (auto it = g_InternLookup.find(key); it != g_InternLookup.end()) {
    return it->second;
  }
  g_InternedStrings.push_back(std::move(key));
  std::string_view stored{g_InternedStrings.back()};
  g_InternLookup.emplace(g_InternedStrings.back(), stored);
  return stored;
}

std::mutex g_ServiceMtx;
std::unordered_map<dota::Hash64, const void *> g_Services;

struct MenuWidgetState {
  uint64_t id = 0;
  uint8_t kind =
      0; // 0=bool,1=int,2=float,3=color,4=keybind,5=combo,6=multiselect,7=priority,8=button,250=container
  dota::Hash64 path_hash = 0;
  std::string name;
  std::string text;
  uint64_t parent = 0;
  bool bval = false;
  int32_t ival = 0;
  float fval = 0.0f;
  dota::Color cval{};
  int32_t vk = 0;
  uint8_t key_mode = 0;
  bool toggle_state = false;
  bool prev_key_down = false;
  bool disabled = false;
  bool visible = true;
  std::string icon;
  std::string tip;
  void (*cb)(void *) = nullptr;
  void *cb_ctx = nullptr;
  // Host-side cleanup attribution: module that created the widget. First
  // creator wins; shared group-0 widgets (UI::Var/KeyBind paths) are
  // last-writer-wins by design, see ClearMenuWidgetsForModule.
  uint64_t owner_module = 0;
  std::vector<std::string> combo_items;
  std::vector<dota::Hash32> multi_ids;
  uint64_t multi_mask = 0;
  std::vector<dota::Hash32> priority_order;
};

struct MenuWidgetSnapshot {
  uint8_t kind = 0;
  bool bval = false;
  int32_t ival = 0;
  float fval = 0.0f;
  dota::Color cval{};
  int32_t vk = 0;
  uint8_t key_mode = 0;
  bool toggle_state = false;
  uint64_t multi_mask = 0;
  std::vector<dota::Hash32> priority_order;
};

struct ConfigProfileSnapshot {
  std::unordered_map<uint64_t, MenuWidgetSnapshot> by_widget_id;
  std::unordered_map<dota::Hash64, MenuWidgetSnapshot> by_path_hash;
};

std::mutex g_MenuMtx;
uint64_t g_NextMenuId = 1;
std::unordered_map<uint64_t, MenuWidgetState> g_MenuWidgets;
std::unordered_map<dota::Hash64, uint64_t> g_MenuPathIndex;
std::unordered_map<uint64_t, std::string> g_MenuSearch;
std::array<dota::Color, 8> g_Theme{{
    {18, 18, 22, 255},
    {230, 230, 235, 255},
    {90, 160, 255, 255},
    {220, 70, 70, 255},
    {70, 190, 120, 255},
    {140, 140, 150, 255},
    {255, 255, 255, 255},
    {0, 0, 0, 0},
}};
std::unordered_map<std::string, ConfigProfileSnapshot> g_ConfigProfiles;

struct RenderCommandRecord {
  uint8_t kind = 0;
  dota::Vec2 p1{};
  dota::Vec2 p2{};
  dota::Vec3 w1{};
  dota::Vec3 w2{};
  dota::Color col{};
  float f1 = 0.0f;
  float f2 = 0.0f;
  dota::Enum::IconKind icon_kind = dota::Enum::IconKind::Hero;
  dota::Hash32 id_hash = 0;
  uint32_t point_count = 0;
  bool closed = false;
};

struct RenderTelemetryState {
  static constexpr size_t kMaxRecorded = 2048;
  std::mutex mtx;
  std::atomic<uint64_t> total_calls{0};
  std::atomic<uint64_t> line2d_calls{0};
  std::atomic<uint64_t> rect_outline_calls{0};
  std::atomic<uint64_t> gradient_rect_calls{0};
  std::atomic<uint64_t> arc2d_calls{0};
  std::atomic<uint64_t> polyline2d_calls{0};
  std::atomic<uint64_t> polyline3d_calls{0};
  std::atomic<uint64_t> draw_icon_calls{0};
  std::atomic<uint64_t> clip_push_calls{0};
  std::atomic<uint64_t> clip_pop_calls{0};
  std::atomic<uint32_t> clip_depth{0};
  float global_alpha = 1.0f;
  std::deque<RenderCommandRecord> commands;

  void Record(const RenderCommandRecord &rec) {
    total_calls.fetch_add(1, std::memory_order_relaxed);
    std::lock_guard<std::mutex> lock(mtx);
    if (commands.size() >= kMaxRecorded) {
      commands.pop_front();
    }
    commands.push_back(rec);
  }

  void Reset() {
    total_calls.store(0, std::memory_order_relaxed);
    line2d_calls.store(0, std::memory_order_relaxed);
    rect_outline_calls.store(0, std::memory_order_relaxed);
    gradient_rect_calls.store(0, std::memory_order_relaxed);
    arc2d_calls.store(0, std::memory_order_relaxed);
    polyline2d_calls.store(0, std::memory_order_relaxed);
    polyline3d_calls.store(0, std::memory_order_relaxed);
    draw_icon_calls.store(0, std::memory_order_relaxed);
    clip_push_calls.store(0, std::memory_order_relaxed);
    clip_pop_calls.store(0, std::memory_order_relaxed);
    clip_depth.store(0, std::memory_order_relaxed);
    std::lock_guard<std::mutex> lock(mtx);
    global_alpha = 1.0f;
    commands.clear();
  }
};

RenderTelemetryState g_RenderTelemetry;

struct HotStateEntry {
  size_t size = 0;
  size_t align = 0;
  uint32_t type_tag = 0;
  void *ptr = nullptr;
};

std::mutex g_HotStateMtx;
std::unordered_map<dota::Hash64, HotStateEntry> g_HotState;

void ClearAllHotState() {
  std::lock_guard<std::mutex> lock(g_HotStateMtx);
  for (auto &[k, e] : g_HotState) {
    if (e.ptr)
      _aligned_free(e.ptr);
  }
  g_HotState.clear();
}

struct NavObstacleEntry {
  uint64_t id = 0;
  uint8_t kind = 0; // 0=circle, 1=segment, 2=polygon
  dota::Vec3 p1{};
  dota::Vec3 p2{};
  float radius = 0.0f;
  float cost_multiplier = 10.0f;
  std::vector<dota::Vec3> poly;
  uint64_t expire_ms = 0;
};

struct BakedSurfaceEntry {
  uint64_t id = 0;
  std::string key;
  dota::Vec2 size{};
  bool dirty = true;
};

struct PacketInterceptEntry {
  uint64_t id = 0;
  bool is_recv = false;
  uint32_t msg_id = 0;
  uint8_t (*cb)(void *, void *, size_t) = nullptr;
  void *ctx = nullptr;
  int32_t priority = 0;
  uint64_t owner_module = 0; // CoffEnvironment::module_id of the creator
};

struct OmniRuntimeState {
  std::mutex mtx;
  uint64_t next_id = 1;
  std::vector<NavObstacleEntry> obstacles;
  std::unordered_map<uint64_t, BakedSurfaceEntry> baked_surfaces;
  std::unordered_map<dota::Hash64, uint64_t> baked_key_index;
  std::vector<PacketInterceptEntry> net_interceptors;
  std::unordered_map<dota::Hash64, std::string> net_tables;
  dota::RoshanStatusAbi roshan{true,
                               6000.0f,
                               {-2200.0f, 1800.0f, 160.0f},
                               dota::Enum::RoshanLocation::TopPit,
                               0.0f,
                               0.0f};
  std::vector<dota::TeleportInfoAbi> active_tps;
  std::vector<dota::CampInfoAbi> neutral_camps;
  dota::CUserCmd current_cmd{};
  bool inspector_open = false;
  uint64_t zone_depth = 0;
  std::unordered_map<uint64_t, std::pair<std::string, uint64_t>> active_zones;
};

OmniRuntimeState g_Omni;

float PointToSegmentDist2D(dota::Vec3 p, dota::Vec3 a, dota::Vec3 b,
                           dota::Vec3 *out_closest = nullptr) noexcept {
  float vx = b.x - a.x, vy = b.y - a.y;
  float len2 = vx * vx + vy * vy;
  float t = 0.0f;
  if (len2 > 1e-4f) {
    t = ((p.x - a.x) * vx + (p.y - a.y) * vy) / len2;
    if (t < 0.0f)
      t = 0.0f;
    if (t > 1.0f)
      t = 1.0f;
  }
  dota::Vec3 c{a.x + vx * t, a.y + vy * t, a.z + (b.z - a.z) * t};
  if (out_closest)
    *out_closest = c;
  return p.Dist2D(c);
}

bool PointInPoly2D(dota::Vec3 pt,
                   const std::vector<dota::Vec3> &poly) noexcept {
  if (poly.size() < 3)
    return false;
  bool inside = false;
  for (size_t i = 0, j = poly.size() - 1; i < poly.size(); j = i++) {
    float xi = poly[i].x, yi = poly[i].y;
    float xj = poly[j].x, yj = poly[j].y;
    bool intersect = ((yi > pt.y) != (yj > pt.y)) &&
                     (pt.x < (xj - xi) * (pt.y - yi) /
                                     ((yj - yi) != 0.0f ? (yj - yi) : 1e-6f) +
                                 xi);
    if (intersect)
      inside = !inside;
  }
  return inside;
}

float ObstaclePenaltyAt(dota::Vec3 pt) noexcept {
  uint64_t now = GetTickCount64();
  float penalty = 0.0f;
  for (const auto &obs : g_Omni.obstacles) {
    if (obs.expire_ms != 0 && now > obs.expire_ms)
      continue;
    if (obs.kind == 0) {
      float d = pt.Dist2D(obs.p1);
      if (d < obs.radius + 48.0f)
        penalty += (obs.radius + 48.0f - d) * 4.0f;
    } else if (obs.kind == 1) {
      float d = PointToSegmentDist2D(pt, obs.p1, obs.p2);
      if (d < obs.radius + 48.0f)
        penalty += (obs.radius + 48.0f - d) * 4.0f;
    } else if (obs.kind == 2 && PointInPoly2D(pt, obs.poly)) {
      penalty += 250.0f * obs.cost_multiplier;
    }
  }
  return penalty;
}

void PruneExpiredObstaclesLocked() noexcept {
  uint64_t now = GetTickCount64();
  g_Omni.obstacles.erase(
      std::remove_if(g_Omni.obstacles.begin(), g_Omni.obstacles.end(),
                     [now](const NavObstacleEntry &o) {
                       return o.expire_ms != 0 && now > o.expire_ms;
                     }),
      g_Omni.obstacles.end());
}

struct VersionedServiceEntry {
  dota::SemVer ver{};
  const void *table = nullptr;
};

struct ChannelClaim {
  uint64_t scope_id = 0;
  int32_t priority = -999999;
};

struct UnitChannelReservations {
  std::array<ChannelClaim, 4> channels{};
};

struct AlignedArenaBuffer {
  uint8_t *ptr = nullptr;
  explicit AlignedArenaBuffer(size_t cap) noexcept
      : ptr(static_cast<uint8_t *>(_aligned_malloc(cap, 64))) {
    if (ptr)
      std::memset(ptr, 0, cap);
  }
  ~AlignedArenaBuffer() {
    if (ptr)
      _aligned_free(ptr);
  }
  AlignedArenaBuffer(const AlignedArenaBuffer &) = delete;
  AlignedArenaBuffer &operator=(const AlignedArenaBuffer &) = delete;
  uint8_t *data() noexcept { return ptr; }
};

struct IndustrialState {
  std::mutex mtx;
  uint64_t start_qpc = 0;
  uint64_t qpc_freq = 1;

  static constexpr size_t kArenaCap = 4 * 1024 * 1024;
  AlignedArenaBuffer arena_buf{kArenaCap};
  size_t arena_offset = 0;

  size_t quota_limit_bytes = 16 * 1024 * 1024;
  size_t quota_used_bytes = 0;
  struct QuotaAllocRecord {
    size_t size = 0;
    CoffEnvironment *env = nullptr; // owning module, null = host/test caller
  };
  std::unordered_map<uintptr_t, QuotaAllocRecord> quota_alloc_sizes;

  std::vector<dota::Handle> soa_handles;
  std::vector<dota::Vec3> soa_positions;
  std::vector<float> soa_healths;
  std::vector<float> soa_max_healths;
  std::vector<float> soa_manas;
  std::vector<uint8_t> soa_teams;
  std::vector<uint32_t> soa_flags;

  uint32_t planner_tick = 0;
  std::unordered_map<uint64_t, UnitChannelReservations> planner_claims;
  std::vector<uint64_t> preempted_scopes;

  std::unordered_map<dota::Hash64, VersionedServiceEntry> versioned_services;
  uint32_t watchdog_budget_us = 4000;
  uint32_t last_elapsed_us = 0;
  uint64_t last_tick_qpc = 0;

  static constexpr size_t kRecorderCap = 2048;
  std::array<dota::FlightRecordEntry, kRecorderCap> recorder{};
  size_t recorder_write = 0;
  size_t recorder_count = 0;
};

IndustrialState g_Ind;

inline constexpr size_t kWorkerScratchCap = 262144;
thread_local uint8_t *tl_WorkerScratchPtr = nullptr;
thread_local size_t tl_WorkerOffset = 0;
thread_local bool tl_InWorkerThread = false;
// Owner attribution for work spawned without an explicit owner token.
// Set around Single / main-tick job execution; ParallelFor snapshots it
// into the batch so CancelByOwner can wait for attributable slices.
// 0 = unattributed (direct ParallelFor call from an unowned thread).
thread_local uint64_t tl_CurrentOwner = 0;

std::atomic<bool> g_InDllDetach{false};
std::atomic<bool> g_HostProcessTerminating{false};

void InvokeJobVoidInner(void (*fn)(void *), void *ctx) noexcept {
  __try {
    fn(ctx);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void InvokeJobVoidSEH(void (*fn)(void *), void *ctx) noexcept {
  PluginDispatchGuard guard(
      CoffEnvForAddress(reinterpret_cast<const void *>(fn)));
  InvokeJobVoidInner(fn, ctx);
}

void InvokeJobParItemInner(void (*fn)(void *, uint32_t), void *,
                           uint32_t) noexcept;
void InvokeJobParItemSEH(void (*fn)(void *, uint32_t), void *ctx,
                         uint32_t idx) noexcept {
  InvokeJobParItemInner(fn, ctx, idx);
}

void InvokeJobParItemInner(void (*fn)(void *, uint32_t), void *ctx,
                           uint32_t idx) noexcept {
  __try {
    fn(ctx, idx);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

struct ParallelBatch {
  void (*fn)(void *ctx, uint32_t idx) = nullptr;
  void *ctx = nullptr;
  uint32_t count = 0;
  uint32_t grain = 1;
  std::atomic<uint32_t> next_idx{0};
  uint32_t active_or_pending_workers = 0;
  std::condition_variable done_cv;
  // Owner snapshot taken from tl_CurrentOwner at ParallelFor entry.
  // 0 = unattributed: CancelByOwner waits for such slices conservatively.
  uint64_t owner_token = 0;
};

struct AsyncJobItem {
  enum class Kind : uint8_t { Single = 0, ParallelSlice = 1 };
  Kind kind = Kind::Single;
  uint64_t owner_token = 0;
  void (*fn)(void *ctx) = nullptr;
  void *ctx = nullptr;
  ParallelBatch *batch = nullptr;
};

struct MainTickJobItem {
  uint64_t seq = 0;
  uint64_t owner_token = 0;
  void (*fn)(void *ctx) = nullptr;
  void *ctx = nullptr;
};

struct ActiveJobExec {
  std::thread::id tid{};
  uint64_t owner_token = 0;
  // True for ParallelFor slices (owner may be 0 = unattributed).
  bool parallel_slice = false;
};

class HostJobSystem {
  std::mutex mtx_;
  std::condition_variable work_cv_;
  std::condition_variable cancel_cv_;
  std::vector<std::thread> workers_;
  std::deque<AsyncJobItem> async_queue_;
  std::deque<MainTickJobItem> main_tick_queue_;
  std::vector<ActiveJobExec> active_execs_;
  uint64_t next_main_seq_ = 1;
  std::atomic<uint64_t> main_tick_drained_count_{0};
  // Latch of the thread that drives DrainMainTickJobs (the game/main
  // thread). Refreshed on every drain; also latched by the first thread
  // that starts the pool so Jobs_IsMainThread works before the first tick.
  std::thread::id main_tid_;
  bool main_tid_set_ = false;
  bool started_ = false;
  std::atomic<bool> stopping_{false};
  HMODULE self_module_ = nullptr;

  struct alignas(64) WorkerScratchBlock {
    std::array<uint8_t, kWorkerScratchCap> data{};
  };

  void EnsureStartedLocked() {
    if (!main_tid_set_) {
      main_tid_ = std::this_thread::get_id();
      main_tid_set_ = true;
    }
    if (started_ || stopping_.load(std::memory_order_acquire) ||
        g_InDllDetach.load(std::memory_order_acquire)) {
      return;
    }
    HMODULE mod = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                           reinterpret_cast<LPCWSTR>(&GetSchemaBridge), &mod)) {
      self_module_ = mod;
    }
    uint32_t hw = std::thread::hardware_concurrency();
    uint32_t n = (std::clamp)(hw > 0 ? hw - 1u : 1u, 1u, 8u);
    started_ = true;
    workers_.reserve(n);
    for (uint32_t i = 0; i < n; ++i) {
      workers_.emplace_back([this]() { WorkerLoop(); });
    }
  }

  void EraseActiveExecLocked(std::thread::id tid, uint64_t owner_token,
                             bool parallel_slice) {
    for (size_t i = active_execs_.size(); i > 0; --i) {
      if (active_execs_[i - 1].tid == tid &&
          active_execs_[i - 1].owner_token == owner_token &&
          active_execs_[i - 1].parallel_slice == parallel_slice) {
        active_execs_.erase(active_execs_.begin() +
                            static_cast<ptrdiff_t>(i - 1));
        break;
      }
    }
  }

  void WorkerLoop() {
    auto scratch = std::make_unique<WorkerScratchBlock>();
    tl_WorkerScratchPtr = scratch->data.data();
    tl_WorkerOffset = 0;
    tl_InWorkerThread = true;

    for (;;) {
      AsyncJobItem item{};
      {
        std::unique_lock<std::mutex> lock(mtx_);
        work_cv_.wait(lock, [this]() {
          return stopping_.load(std::memory_order_acquire) ||
                 !async_queue_.empty();
        });
        if (stopping_.load(std::memory_order_acquire) && async_queue_.empty()) {
          break;
        }
        item = async_queue_.front();
        async_queue_.pop_front();
        if (item.kind == AsyncJobItem::Kind::Single) {
          active_execs_.push_back(
              {std::this_thread::get_id(), item.owner_token, false});
        } else if (item.kind == AsyncJobItem::Kind::ParallelSlice &&
                   item.batch) {
          // Track parallel slices like Single jobs so CancelByOwner waits
          // for them. The batch outlives this entry: the ParallelFor caller
          // stays blocked until active_or_pending_workers reaches zero.
          active_execs_.push_back(
              {std::this_thread::get_id(), item.batch->owner_token, true});
        }
      }

      tl_WorkerOffset = 0;
      if (item.kind == AsyncJobItem::Kind::Single) {
        if (item.fn) {
          tl_CurrentOwner = item.owner_token;
          InvokeJobVoidSEH(item.fn, item.ctx);
          tl_CurrentOwner = 0;
        }
        tl_WorkerOffset = 0;
        {
          std::lock_guard<std::mutex> lock(mtx_);
          EraseActiveExecLocked(std::this_thread::get_id(), item.owner_token,
                                false);
          cancel_cv_.notify_all();
        }
      } else if (item.kind == AsyncJobItem::Kind::ParallelSlice && item.batch) {
        ParallelBatch *batch = item.batch;
        for (;;) {
          uint32_t beg = batch->next_idx.fetch_add(batch->grain,
                                                   std::memory_order_relaxed);
          if (beg >= batch->count)
            break;
          uint32_t end = (std::min)(batch->count, beg + batch->grain);
          for (uint32_t i = beg; i < end; ++i) {
            InvokeJobParItemSEH(batch->fn, batch->ctx, i);
            tl_WorkerOffset = 0;
          }
        }
        tl_WorkerOffset = 0;
        {
          std::lock_guard<std::mutex> lock(mtx_);
          EraseActiveExecLocked(std::this_thread::get_id(), batch->owner_token,
                                true);
          if (batch->active_or_pending_workers > 0) {
            --batch->active_or_pending_workers;
          }
          if (batch->active_or_pending_workers == 0) {
            batch->done_cv.notify_all();
          }
          cancel_cv_.notify_all();
        }
      }
    }

    tl_WorkerScratchPtr = nullptr;
    tl_WorkerOffset = 0;
    tl_InWorkerThread = false;
  }

public:
  ~HostJobSystem() {
    Shutdown(g_InDllDetach.load(std::memory_order_acquire),
             g_HostProcessTerminating.load(std::memory_order_acquire));
  }

  void ParallelFor(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
                   void *ctx) {
    if (!fn || count == 0)
      return;
    if (tl_InWorkerThread || count == 1 ||
        g_InDllDetach.load(std::memory_order_acquire)) {
      for (uint32_t i = 0; i < count; ++i) {
        InvokeJobParItemSEH(fn, ctx, i);
        if (tl_InWorkerThread)
          tl_WorkerOffset = 0;
      }
      return;
    }

    ParallelBatch batch{};
    batch.fn = fn;
    batch.ctx = ctx;
    batch.count = count;
    // Attribute slices to the owner on whose behalf this call runs:
    // a Single/main-tick job sets tl_CurrentOwner around its body, so
    // plugin ParallelFor calls from inside a job are attributable.
    // Direct calls from unowned threads stay 0 (unattributed).
    batch.owner_token = tl_CurrentOwner;
    uint32_t queued_helpers = 0;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      EnsureStartedLocked();
      uint32_t n_workers = static_cast<uint32_t>(workers_.size());
      if (n_workers > 0 && !stopping_.load(std::memory_order_acquire)) {
        batch.grain = (std::max)(1u, count / ((n_workers + 1u) * 4u));
        uint32_t max_tasks = (count + batch.grain - 1u) / batch.grain;
        queued_helpers =
            (std::min)(n_workers, max_tasks > 1u ? max_tasks - 1u : 0u);
        batch.active_or_pending_workers = queued_helpers;
        for (uint32_t w = 0; w < queued_helpers; ++w) {
          AsyncJobItem item{};
          item.kind = AsyncJobItem::Kind::ParallelSlice;
          item.owner_token = batch.owner_token;
          item.batch = &batch;
          async_queue_.push_front(item);
        }
      }
    }
    if (queued_helpers > 0) {
      work_cv_.notify_all();
    }

    for (;;) {
      uint32_t beg =
          batch.next_idx.fetch_add(batch.grain, std::memory_order_relaxed);
      if (beg >= count)
        break;
      uint32_t end = (std::min)(count, beg + batch.grain);
      for (uint32_t i = beg; i < end; ++i) {
        InvokeJobParItemSEH(fn, ctx, i);
      }
    }

    if (queued_helpers > 0) {
      std::unique_lock<std::mutex> lock(mtx_);
      for (auto it = async_queue_.begin(); it != async_queue_.end();) {
        if (it->kind == AsyncJobItem::Kind::ParallelSlice &&
            it->batch == &batch) {
          it = async_queue_.erase(it);
          if (batch.active_or_pending_workers > 0) {
            --batch.active_or_pending_workers;
          }
        } else {
          ++it;
        }
      }
      batch.done_cv.wait(
          lock, [&batch]() { return batch.active_or_pending_workers == 0; });
    }
  }

  void EnqueueAsync(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
    if (!fn || g_InDllDetach.load(std::memory_order_acquire))
      return;
    // Decide under the lock, invoke outside it: running plugin code while
    // holding mtx_ would serialize the pool and risk lock-order inversion
    // with jobs that re-enter the job system.
    bool run_inline = false;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      if (stopping_.load(std::memory_order_acquire))
        return;
      EnsureStartedLocked();
      if (workers_.empty()) {
        run_inline = true;
      } else {
        AsyncJobItem item{};
        item.kind = AsyncJobItem::Kind::Single;
        item.owner_token = owner_token;
        item.fn = fn;
        item.ctx = ctx;
        async_queue_.push_back(item);
      }
    }
    if (run_inline) {
      tl_CurrentOwner = owner_token;
      InvokeJobVoidSEH(fn, ctx);
      tl_CurrentOwner = 0;
    } else {
      work_cv_.notify_one();
    }
  }

  void EnqueueMainTick(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
    if (!fn || g_InDllDetach.load(std::memory_order_acquire))
      return;
    std::lock_guard<std::mutex> lock(mtx_);
    if (stopping_.load(std::memory_order_acquire))
      return;
    MainTickJobItem item{};
    item.seq = next_main_seq_++;
    item.owner_token = owner_token;
    item.fn = fn;
    item.ctx = ctx;
    main_tick_queue_.push_back(item);
  }

  // Evicts queued work owned by owner_token. Erasing a queued
  // ParallelSlice also retires its pending-worker slot so the owning
  // ParallelFor's done_cv accounting stays exact. Returns evicted count.
  size_t EraseQueuedOwnedLocked(uint64_t owner_token) {
    size_t erased = 0;
    for (auto it = async_queue_.begin(); it != async_queue_.end();) {
      const bool owned_single = it->kind == AsyncJobItem::Kind::Single &&
                                it->owner_token == owner_token;
      const bool owned_slice = it->kind == AsyncJobItem::Kind::ParallelSlice &&
                               it->batch &&
                               it->batch->owner_token == owner_token;
      if (owned_single || owned_slice) {
        if (owned_slice) {
          if (it->batch->active_or_pending_workers > 0) {
            --it->batch->active_or_pending_workers;
          }
          if (it->batch->active_or_pending_workers == 0) {
            it->batch->done_cv.notify_all();
          }
        }
        it = async_queue_.erase(it);
        ++erased;
      } else {
        ++it;
      }
    }
    auto mt_new_end =
        std::remove_if(main_tick_queue_.begin(), main_tick_queue_.end(),
                       [owner_token](const MainTickJobItem &j) {
                         return j.owner_token == owner_token;
                       });
    erased +=
        static_cast<size_t>(std::distance(mt_new_end, main_tick_queue_.end()));
    main_tick_queue_.erase(mt_new_end, main_tick_queue_.end());
    return erased;
  }

  // True while owner_token still has in-flight work visible to a thread
  // other than self_tid: active Singles of the owner, active slices
  // attributed to the owner, or unattributed (owner 0) active slices.
  // Unattributed slices are stack-bound synchronous ParallelFor work that
  // must finish before any module unload, so they are waited on
  // conservatively.
  bool HasOwnedInflightLocked(uint64_t owner_token,
                              const std::thread::id &self_tid) const {
    for (const auto &act : active_execs_) {
      if (act.tid == self_tid)
        continue;
      if (!act.parallel_slice) {
        if (act.owner_token == owner_token)
          return true;
      } else if (act.owner_token == owner_token || act.owner_token == 0) {
        return true;
      }
    }
    return false;
  }

  bool HasOwnedQueuedLocked(uint64_t owner_token) const {
    for (const auto &j : async_queue_) {
      if (j.kind == AsyncJobItem::Kind::Single && j.owner_token == owner_token)
        return true;
      if (j.kind == AsyncJobItem::Kind::ParallelSlice && j.batch &&
          j.batch->owner_token == owner_token)
        return true;
    }
    for (const auto &j : main_tick_queue_) {
      if (j.owner_token == owner_token)
        return true;
    }
    return false;
  }

  void CancelByOwner(uint64_t owner_token) {
    // Run-to-completion by design: evict queued work, then wait for active
    // work. The loop closes the enqueue-after-cancel race: a job that
    // enqueues follow-up work for the same owner while we wait is picked up
    // by the next pass instead of leaking past OnUnload. No timeout return:
    // callers must not unload a module with live jobs.
    const auto self_tid = std::this_thread::get_id();
    uint64_t erased_total = 0;
    uint32_t passes = 0;
    for (;;) {
      ++passes;
      size_t erased = 0;
      {
        std::lock_guard<std::mutex> lock(mtx_);
        erased = EraseQueuedOwnedLocked(owner_token);
        erased_total += erased;
      }
      {
        std::unique_lock<std::mutex> lock(mtx_);
        cancel_cv_.wait(lock, [&]() {
          if (g_HostProcessTerminating.load(std::memory_order_acquire))
            return true;
          return !HasOwnedInflightLocked(owner_token, self_tid);
        });
      }
      if (g_HostProcessTerminating.load(std::memory_order_acquire))
        break;
      {
        std::lock_guard<std::mutex> lock(mtx_);
        if (erased == 0 && !HasOwnedQueuedLocked(owner_token) &&
            !HasOwnedInflightLocked(owner_token, self_tid))
          break;
      }
    }
  }

  bool IsMainThread() {
    std::lock_guard<std::mutex> lock(mtx_);
    return main_tid_set_ && std::this_thread::get_id() == main_tid_;
  }

  void DrainMainTickJobs() {
    uint64_t limit_seq = 0;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      // The drain always runs on the game/main thread: refresh the latch
      // so Jobs_IsMainThread stays correct across host restarts.
      main_tid_ = std::this_thread::get_id();
      main_tid_set_ = true;
      if (main_tick_queue_.empty())
        return;
      limit_seq = next_main_seq_;
    }
    for (;;) {
      MainTickJobItem job{};
      {
        std::lock_guard<std::mutex> lock(mtx_);
        if (main_tick_queue_.empty() ||
            main_tick_queue_.front().seq >= limit_seq) {
          break;
        }
        job = main_tick_queue_.front();
        main_tick_queue_.pop_front();
        active_execs_.push_back(
            {std::this_thread::get_id(), job.owner_token, false});
      }

      if (job.fn) {
        tl_CurrentOwner = job.owner_token;
        InvokeJobVoidSEH(job.fn, job.ctx);
        tl_CurrentOwner = 0;
      }
      main_tick_drained_count_.fetch_add(1, std::memory_order_relaxed);

      {
        std::lock_guard<std::mutex> lock(mtx_);
        EraseActiveExecLocked(std::this_thread::get_id(), job.owner_token,
                              false);
        cancel_cv_.notify_all();
      }
    }
  }

  void Shutdown(bool from_dll_detach, bool process_terminating) {
    if (process_terminating) {
      stopping_.store(true, std::memory_order_release);
      for (auto &t : workers_) {
        if (t.joinable())
          t.detach();
      }
      workers_.clear();
      return;
    }

    HMODULE mod_to_free = nullptr;
    std::vector<std::thread> to_join;
    {
      std::lock_guard<std::mutex> lock(mtx_);
      stopping_.store(true, std::memory_order_release);
      for (auto &item : async_queue_) {
        if (item.kind == AsyncJobItem::Kind::ParallelSlice && item.batch) {
          if (item.batch->active_or_pending_workers > 0) {
            --item.batch->active_or_pending_workers;
          }
          if (item.batch->active_or_pending_workers == 0) {
            item.batch->done_cv.notify_all();
          }
        }
      }
      async_queue_.clear();
      main_tick_queue_.clear();
      to_join = std::move(workers_);
      workers_.clear();
      started_ = false;
      mod_to_free = self_module_;
      self_module_ = nullptr;
    }

    work_cv_.notify_all();
    cancel_cv_.notify_all();

    if (!from_dll_detach) {
      for (auto &t : to_join) {
        if (t.joinable())
          t.join();
      }
      if (mod_to_free) {
        FreeLibrary(mod_to_free);
      }
      stopping_.store(false, std::memory_order_release);
    } else {
      for (auto &t : to_join) {
        if (t.joinable())
          t.detach();
      }
    }
  }

  uint64_t MainTickDrainCount() const noexcept {
    return main_tick_drained_count_.load(std::memory_order_relaxed);
  }
};

HostJobSystem g_JobSystem;

void EnsureClockInitLocked() noexcept {
  if (g_Ind.start_qpc == 0) {
    LARGE_INTEGER freq{}, now{};
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&now);
    g_Ind.qpc_freq =
        freq.QuadPart > 0 ? static_cast<uint64_t>(freq.QuadPart) : 1ULL;
    g_Ind.start_qpc = static_cast<uint64_t>(now.QuadPart);
  }
}

void RecordInternalLocked(const dota::FlightRecordEntry &e) noexcept {
  g_Ind.recorder[g_Ind.recorder_write] = e;
  g_Ind.recorder_write =
      (g_Ind.recorder_write + 1) % IndustrialState::kRecorderCap;
  if (g_Ind.recorder_count < IndustrialState::kRecorderCap) {
    ++g_Ind.recorder_count;
  }
}

void RebuildSoACacheLocked() {
  g_Ind.soa_handles.clear();
  g_Ind.soa_positions.clear();
  g_Ind.soa_healths.clear();
  g_Ind.soa_max_healths.clear();
  g_Ind.soa_manas.clear();
  g_Ind.soa_teams.clear();
  g_Ind.soa_flags.clear();

  auto push_unit = [](dota::Handle h, uint32_t extra_flags) {
    auto it = g_Runtime.unit_cache.find(h.raw);
    if (it == g_Runtime.unit_cache.end())
      return;
    const dota::HeroInfo &inf = it->second.info;
    g_Ind.soa_handles.push_back(h);
    g_Ind.soa_positions.push_back(inf.pos);
    g_Ind.soa_healths.push_back(inf.hp);
    g_Ind.soa_max_healths.push_back(inf.max_hp);
    g_Ind.soa_manas.push_back(inf.mana);
    g_Ind.soa_teams.push_back(static_cast<uint8_t>(inf.team));
    uint32_t fl = extra_flags;
    if (inf.is_alive)
      fl |= dota::SoAEntityView::kFlagAlive;
    if (inf.is_dormant)
      fl |= dota::SoAEntityView::kFlagDormant;
    if (inf.is_illusion)
      fl |= dota::SoAEntityView::kFlagIllusion;
    if (inf.is_clone)
      fl |= dota::SoAEntityView::kFlagClone;
    g_Ind.soa_flags.push_back(fl);
  };

  for (dota::Handle h : g_Runtime.all_heroes)
    push_unit(h, dota::SoAEntityView::kFlagHero);
  for (dota::Handle h : g_Runtime.all_creeps)
    push_unit(h, 0u);
  for (dota::Handle h : g_Runtime.all_towers)
    push_unit(h, 0u);
  for (dota::Handle h : g_Runtime.all_couriers)
    push_unit(h, 0u);
}

struct SimStateHeader {
  dota::Handle center;
  float radius;
  float elapsed;
  float accumulated_dmg;
  uint32_t unit_count;
};

template <typename T> struct CNetworkUtlVectorRaw {
  int32_t size;
  uint32_t pad;
  T *data;
};

// ==================== SEH-Isolated Leaf Helpers (no C++ destructors)
// ====================

bool SafeCopyBytesSEH(uintptr_t src_addr, void *dst, size_t size) noexcept {
  if (!src_addr || !dst || size == 0)
    return false;
  __try {
    std::memcpy(dst, reinterpret_cast<const void *>(src_addr), size);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool SafeWriteBytesSEH(uintptr_t dst_addr, const void *src,
                       size_t size) noexcept {
  if (!dst_addr || !src || size == 0)
    return false;
  __try {
    std::memcpy(reinterpret_cast<void *>(dst_addr), src, size);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

bool SafeCopyCStringSEH(const char *ptr, char *out_buf, size_t cap) noexcept {
  if (!ptr || !out_buf || cap == 0)
    return false;
  out_buf[0] = '\0';
  __try {
    for (size_t i = 0; i + 1 < cap; ++i) {
      char c = ptr[i];
      out_buf[i] = c;
      if (c == '\0')
        return i > 0;
    }
    out_buf[cap - 1] = '\0';
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    out_buf[0] = '\0';
    return false;
  }
}

const void *GetEntityClassInfoSEH(const void *entity_ptr) noexcept {
  if (!entity_ptr)
    return nullptr;
  __try {
    auto *vt = *reinterpret_cast<void *const *const *>(entity_ptr);
    if (!vt || !vt[0])
      return nullptr;
    using GetBindingFn = const void *(__fastcall *)(const void *);
    return reinterpret_cast<GetBindingFn>(vt[0])(entity_ptr);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return nullptr;
  }
}

bool GetSchemaTypeSizesSEH(const void *schema_type_ptr,
                           int32_t *out_size) noexcept {
  if (!schema_type_ptr || !out_size)
    return false;
  *out_size = 0;
  __try {
    auto *vt = *reinterpret_cast<void *const *const *>(schema_type_ptr);
    if (!vt || !vt[3])
      return false;
    using GetSizesFn = bool(__fastcall *)(const void *, int32_t *, uint8_t *);
    uint8_t unaligned = 0;
    return reinterpret_cast<GetSizesFn>(vt[3])(schema_type_ptr, out_size,
                                               &unaligned);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_size = 0;
    return false;
  }
}

bool ReadVecHeaderSEH(uintptr_t vec_addr, int32_t *out_size,
                      uintptr_t *out_data) noexcept {
  if (!vec_addr || !out_size || !out_data)
    return false;
  *out_size = 0;
  *out_data = 0;
  __try {
    const auto *v =
        reinterpret_cast<const CNetworkUtlVectorRaw<uint8_t> *>(vec_addr);
    *out_size = v->size;
    *out_data = reinterpret_cast<uintptr_t>(v->data);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_size = 0;
    *out_data = 0;
    return false;
  }
}

bool IsValidReadablePtrSEH(uintptr_t ptr) noexcept {
  if (ptr < 0x10000ULL)
    return false;
  uint8_t b = 0;
  return sdk::schema::safe_read<uint8_t>(ptr, &b);
}

// ==================== Dynamic SchemaSystem_001 Reflection Cache
// ====================

#pragma pack(push, 1)
struct SchemaClassFieldDataAbi {
  const char *name;
  const void *schema_type;
  int32_t offset;
  int16_t metadata_size;
  int16_t pad;
  const void *metadata;
};

struct SchemaBaseClassInfoDataAbi {
  int32_t offset;
  uint32_t pad;
  const void *base_class_info;
};

struct SchemaClassInfoLegacyAbi {
  const void *self;
  const char *name;
  const char *module;
  int32_t size_of;
  int16_t field_count;
  int16_t static_field_count;
  int16_t static_metadata_count;
  uint8_t align_of;
  int8_t base_class_count;
  uint32_t pad24;
  const SchemaClassFieldDataAbi *fields;
  const void *static_fields;
  const SchemaBaseClassInfoDataAbi *base_classes;
};

struct SchemaClassInfoCurrentAbi {
  const void *self;
  const char *name;
  const char *module;
  const char *alt_name;
  int32_t size_of;
  int16_t field_count;
  int16_t static_metadata_count;
  uint8_t align_of;
  int8_t base_class_count;
  int16_t multi_inherit_depth;
  int16_t single_inherit_depth;
  uint16_t pad2e;
  const SchemaClassFieldDataAbi *fields;
  const SchemaBaseClassInfoDataAbi *base_classes;
};

struct SchemaTypeHeaderAbi {
  const void *vtable;
  const char *name;
};
#pragma pack(pop)

struct DynamicFieldMeta {
  int32_t offset = 0;
  int32_t size = 0;
  std::string type_name;
  bool is_pointer = false;
  std::string pointee_class;
};

struct DynamicClassMeta {
  const void *class_info = nullptr;
  std::string name;
  std::string module_name;
  dota::Hash32 name_hash = 0;
  int32_t size_of = 0;
  std::unordered_set<dota::Hash32> ancestor_hashes;
  std::unordered_map<dota::Hash32, DynamicFieldMeta> fields;
};

std::mutex g_DynSchemaMtx;
std::unordered_map<const void *, DynamicClassMeta> g_DynClassCache;
std::unordered_map<dota::Hash64, const void *> g_DynClassByModNameHash;

const char *ModuleNameFromHash(dota::Hash32 mod_hash) noexcept {
  if (mod_hash == 0 || mod_hash == dota::Hash("client") ||
      mod_hash == dota::Hash("client.dll")) {
    return "client.dll";
  }
  if (mod_hash == dota::Hash("engine2") ||
      mod_hash == dota::Hash("engine2.dll"))
    return "engine2.dll";
  if (mod_hash == dota::Hash("server") || mod_hash == dota::Hash("server.dll"))
    return "server.dll";
  if (mod_hash == dota::Hash("schemasystem") ||
      mod_hash == dota::Hash("schemasystem.dll"))
    return "schemasystem.dll";
  if (mod_hash == dota::Hash("panorama") ||
      mod_hash == dota::Hash("panorama.dll"))
    return "panorama.dll";
  if (mod_hash == dota::Hash("networksystem") ||
      mod_hash == dota::Hash("networksystem.dll"))
    return "networksystem.dll";
  return "client.dll";
}

void ParseSchemaTypeNames(const char *raw_type, DynamicFieldMeta &out) {
  if (!raw_type || !raw_type[0])
    return;
  out.type_name = raw_type;
  std::string s = raw_type;
  while (!s.empty() && s.back() == ' ')
    s.pop_back();
  if (!s.empty() && s.back() == '*') {
    out.is_pointer = true;
    s.pop_back();
    while (!s.empty() && s.back() == ' ')
      s.pop_back();
  }
  out.pointee_class = s;
}

bool ReadClassHeaderSEH(const void *ci, char *out_name, size_t name_cap,
                        char *out_mod, size_t mod_cap, int32_t *out_size_of,
                        int16_t *out_field_cnt,
                        const SchemaClassFieldDataAbi **out_fields,
                        int8_t *out_base_cnt,
                        const SchemaBaseClassInfoDataAbi **out_bases) noexcept {
  if (!ci)
    return false;
  __try {
    const auto *leg = reinterpret_cast<const SchemaClassInfoLegacyAbi *>(ci);
    const auto *cur = reinterpret_cast<const SchemaClassInfoCurrentAbi *>(ci);
    if (!SafeCopyCStringSEH(leg->name, out_name, name_cap) ||
        out_name[0] == '\0')
      return false;
    SafeCopyCStringSEH(leg->module, out_mod, mod_cap);

    char alt_buf[192]{};
    bool is_current =
        cur->alt_name &&
        SafeCopyCStringSEH(cur->alt_name, alt_buf, sizeof(alt_buf)) &&
        std::strncmp(alt_buf, out_name, sizeof(alt_buf)) == 0;
    if (is_current) {
      *out_size_of = cur->size_of;
      *out_field_cnt = cur->field_count;
      *out_fields = cur->fields;
      *out_base_cnt = cur->base_class_count;
      *out_bases = cur->base_classes;
    } else {
      *out_size_of = leg->size_of;
      *out_field_cnt = leg->field_count;
      *out_fields = leg->fields;
      *out_base_cnt = leg->base_class_count;
      *out_bases = leg->base_classes;
    }
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

const DynamicClassMeta *EnsureDynamicClassMetaLocked(const void *ci,
                                                     int depth = 0) {
  if (!ci || depth > 24)
    return nullptr;
  if (auto it = g_DynClassCache.find(ci); it != g_DynClassCache.end()) {
    return &it->second;
  }

  char name_buf[192]{};
  char mod_buf[128]{};
  int32_t size_of = 0;
  int16_t field_cnt = 0;
  const SchemaClassFieldDataAbi *fields_ptr = nullptr;
  int8_t base_cnt = 0;
  const SchemaBaseClassInfoDataAbi *bases_ptr = nullptr;

  if (!ReadClassHeaderSEH(ci, name_buf, sizeof(name_buf), mod_buf,
                          sizeof(mod_buf), &size_of, &field_cnt, &fields_ptr,
                          &base_cnt, &bases_ptr)) {
    return nullptr;
  }

  DynamicClassMeta meta{};
  meta.class_info = ci;
  meta.name = name_buf;
  meta.module_name =
      mod_buf[0] ? std::string(mod_buf) : std::string("client.dll");
  meta.name_hash = dota::Hash(meta.name);
  meta.size_of = size_of;
  meta.ancestor_hashes.insert(meta.name_hash);

  if (fields_ptr && field_cnt > 0 && field_cnt < 4096) {
    for (int16_t i = 0; i < field_cnt; ++i) {
      SchemaClassFieldDataAbi f{};
      if (!SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(fields_ptr + i), &f,
                            sizeof(f)))
        break;
      char fname[192]{};
      if (!SafeCopyCStringSEH(f.name, fname, sizeof(fname)) || fname[0] == '\0')
        continue;
      DynamicFieldMeta fm{};
      fm.offset = f.offset;
      if (f.schema_type) {
        int32_t tsz = 0;
        if (GetSchemaTypeSizesSEH(f.schema_type, &tsz) && tsz > 0)
          fm.size = tsz;
        SchemaTypeHeaderAbi hdr{};
        if (SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(f.schema_type), &hdr,
                             sizeof(hdr)) &&
            hdr.name) {
          char tname[192]{};
          if (SafeCopyCStringSEH(hdr.name, tname, sizeof(tname))) {
            ParseSchemaTypeNames(tname, fm);
          }
        }
      }
      meta.fields[dota::Hash(fname)] = std::move(fm);
    }
  }

  if (bases_ptr && base_cnt > 0 && base_cnt < 32) {
    for (int8_t b = 0; b < base_cnt; ++b) {
      SchemaBaseClassInfoDataAbi bi{};
      if (!SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(bases_ptr + b), &bi,
                            sizeof(bi)))
        break;
      if (!bi.base_class_info)
        continue;
      if (const DynamicClassMeta *pmeta =
              EnsureDynamicClassMetaLocked(bi.base_class_info, depth + 1)) {
        for (dota::Hash32 ah : pmeta->ancestor_hashes) {
          meta.ancestor_hashes.insert(ah);
        }
        for (const auto &[fh, pfm] : pmeta->fields) {
          if (meta.fields.find(fh) == meta.fields.end()) {
            DynamicFieldMeta inherited = pfm;
            inherited.offset += bi.offset;
            meta.fields.emplace(fh, std::move(inherited));
          }
        }
      }
    }
  }

  auto [ins_it, _] = g_DynClassCache.emplace(ci, std::move(meta));
  dota::Hash64 mod_cls_key =
      (static_cast<dota::Hash64>(dota::Hash(ins_it->second.module_name))
       << 32) |
      static_cast<dota::Hash64>(ins_it->second.name_hash);
  g_DynClassByModNameHash[mod_cls_key] = ci;
  return &ins_it->second;
}

const DynamicClassMeta *
LookupDynamicClassByModAndHashLocked(dota::Hash32 mod_hash,
                                     dota::Hash32 class_hash,
                                     const char *opt_class_name = nullptr) {
  const char *mod_name = ModuleNameFromHash(mod_hash);
  dota::Hash64 key = (static_cast<dota::Hash64>(dota::Hash(mod_name)) << 32) |
                     static_cast<dota::Hash64>(class_hash);
  if (auto it = g_DynClassByModNameHash.find(key);
      it != g_DynClassByModNameHash.end()) {
    return EnsureDynamicClassMetaLocked(it->second);
  }
  if (opt_class_name && opt_class_name[0] != '\0') {
    if (void *sys = sdk::schema::get_schema_system()) {
      if (void *scope = sdk::schema::find_type_scope(sys, mod_name)) {
        if (void *ci =
                sdk::schema::find_declared_class(scope, opt_class_name)) {
          return EnsureDynamicClassMetaLocked(ci);
        }
      }
    }
  }
  return nullptr;
}

int32_t GetSchemaClassSize(const char *mod_name, const char *class_name) {
  std::lock_guard<std::mutex> lock(g_DynSchemaMtx);
  const auto *meta = LookupDynamicClassByModAndHashLocked(
      dota::Hash(mod_name), dota::Hash(class_name), class_name);
  return meta ? meta->size_of : 0;
}

// ==================== Mock Class Hierarchy & Helpers ====================

bool MockClassIsA(std::string_view cls, dota::Hash32 target_hash) noexcept {
  using dota::Hash;
  if (target_hash == 0)
    return false;
  if (Hash(cls) == target_hash)
    return true;
  if (target_hash == Hash("CEntityInstance") ||
      target_hash == Hash("C_BaseEntity"))
    return true;

  auto is_hero =
      cls == "C_DOTA_BaseNPC_Hero" || cls.starts_with("CDOTA_Unit_Hero_");
  auto is_tower = cls == "C_DOTA_BaseNPC_Tower";
  auto is_fort = cls == "C_DOTA_BaseNPC_Fort" ||
                 cls == "C_DOTA_BaseNPC_Barracks" ||
                 cls == "C_DOTA_BaseNPC_Building";
  auto is_creep = cls == "C_DOTA_BaseNPC_Creep" ||
                  cls == "C_DOTA_BaseNPC_Creep_Lane" ||
                  cls == "C_DOTA_BaseNPC_Creep_Neutral" ||
                  cls == "C_DOTA_BaseNPC_Creep_Siege";
  auto is_courier = cls == "C_DOTA_Unit_Courier";
  auto is_ward = cls == "CDOTA_NPC_Observer_Ward" ||
                 cls == "CDOTA_NPC_Observer_Ward_TrueSight";
  auto is_npc =
      is_hero || is_tower || is_fort || is_creep || is_courier || is_ward ||
      cls == "C_DOTA_BaseNPC" || cls == "C_DOTA_BaseNPC_Additive" ||
      cls == "C_DOTA_BaseNPC_LotusPool" ||
      cls == "C_DOTA_BaseNPC_XP_Fountain" || cls == "C_DOTA_Unit_Miniboss" ||
      cls == "C_DOTA_BaseNPC_Watch_Tower" || cls == "C_DOTA_Unit_Twin_Gate" ||
      cls == "C_DOTA_Unit_Fountain" || cls == "C_DOTA_BaseNPC_Healer";

  if (is_npc && (target_hash == Hash("C_DOTA_BaseNPC") ||
                 target_hash == Hash("C_NextBotCombatCharacter") ||
                 target_hash == Hash("C_BaseCombatCharacter") ||
                 target_hash == Hash("C_BaseFlex") ||
                 target_hash == Hash("CBaseAnimGraph") ||
                 target_hash == Hash("C_BaseModelEntity"))) {
    return true;
  }
  if ((is_hero || is_courier || is_ward) &&
      target_hash == Hash("C_DOTA_BaseNPC_Additive"))
    return true;
  if (is_hero && target_hash == Hash("C_DOTA_BaseNPC_Hero"))
    return true;
  if ((is_tower || is_fort) && target_hash == Hash("C_DOTA_BaseNPC_Building"))
    return true;
  if (is_tower && target_hash == Hash("C_DOTA_BaseNPC_Tower"))
    return true;
  if (is_creep && target_hash == Hash("C_DOTA_BaseNPC_Creep"))
    return true;
  if (cls == "CDOTA_NPC_Observer_Ward_TrueSight" &&
      target_hash == Hash("CDOTA_NPC_Observer_Ward"))
    return true;
  if (cls == "C_DOTA_Item" && target_hash == Hash("C_DOTABaseAbility"))
    return true;
  return false;
}

dota::Hash32
InferObjectiveHashFromUnitName(std::string_view unit_name,
                               std::string_view class_name) noexcept {
  using dota::Hash;
  if (!class_name.empty()) {
    dota::Hash32 ch = Hash(class_name);
    if (ch == static_cast<dota::Hash32>(dota::UnitClassId::LotusPool) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::XPFountain) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::Miniboss) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::Lantern) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::WatchTower) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::TwinGate) ||
        ch == static_cast<dota::Hash32>(dota::UnitClassId::Fountain)) {
      return ch;
    }
  }
  if (unit_name.find("lotus_pool") != std::string_view::npos)
    return static_cast<dota::Hash32>(dota::UnitClassId::LotusPool);
  if (unit_name.find("xp_fountain") != std::string_view::npos ||
      unit_name.find("wisdom") != std::string_view::npos) {
    return static_cast<dota::Hash32>(dota::UnitClassId::XPFountain);
  }
  if (unit_name.find("miniboss") != std::string_view::npos ||
      unit_name.find("tormentor") != std::string_view::npos) {
    return static_cast<dota::Hash32>(dota::UnitClassId::Miniboss);
  }
  if (unit_name.find("lantern") != std::string_view::npos ||
      unit_name.find("watcher") != std::string_view::npos) {
    return static_cast<dota::Hash32>(dota::UnitClassId::Lantern);
  }
  if (unit_name.find("watch_tower") != std::string_view::npos ||
      unit_name.find("outpost") != std::string_view::npos) {
    return static_cast<dota::Hash32>(dota::UnitClassId::WatchTower);
  }
  if (unit_name.find("twin_gate") != std::string_view::npos)
    return static_cast<dota::Hash32>(dota::UnitClassId::TwinGate);
  if (unit_name.find("fountain") != std::string_view::npos)
    return static_cast<dota::Hash32>(dota::UnitClassId::Fountain);
  return !class_name.empty() ? Hash(class_name) : 0u;
}

const char *DefaultClassNameForKind(dota::EntityKind kind) noexcept {
  switch (kind) {
  case dota::EntityKind::Hero:
    return "C_DOTA_BaseNPC_Hero";
  case dota::EntityKind::Creep:
    return "C_DOTA_BaseNPC_Creep_Lane";
  case dota::EntityKind::Tower:
    return "C_DOTA_BaseNPC_Tower";
  case dota::EntityKind::Building:
    return "C_DOTA_BaseNPC_Building";
  case dota::EntityKind::Courier:
    return "C_DOTA_Unit_Courier";
  case dota::EntityKind::Ward:
    return "CDOTA_NPC_Observer_Ward";
  case dota::EntityKind::Rune:
    return "C_DOTA_Item_Rune";
  case dota::EntityKind::PhysicalItem:
    return "C_DOTA_Item_Physical";
  case dota::EntityKind::Tree:
    return "C_DOTA_TempTree";
  default:
    return "C_DOTA_BaseNPC";
  }
}

int32_t LookupCanonicalItemCost(dota::Hash32 id_hash) noexcept {
  return dota::db::ItemCost(static_cast<dota::ItemId>(id_hash));
}

bool TryReadMockSyntheticField(uint64_t target_raw, dota::Hash32 field_hash,
                               void *out_bytes, size_t expected_size) {
  using dota::Hash;
  auto write_val = [out_bytes, expected_size](const auto &v) -> bool {
    if (expected_size < sizeof(v))
      return false;
    std::memcpy(out_bytes, &v, sizeof(v));
    return true;
  };

  if (auto uit = g_Runtime.unit_cache.find(target_raw);
      uit != g_Runtime.unit_cache.end()) {
    const auto &u = uit->second;
    if (field_hash == Hash("m_iHealth"))
      return write_val(static_cast<int32_t>(u.info.hp));
    if (field_hash == Hash("m_iMaxHealth"))
      return write_val(static_cast<int32_t>(u.info.max_hp));
    if (field_hash == Hash("m_flHealthThinkRegen"))
      return write_val(u.info.hp_regen);
    if (field_hash == Hash("m_flMana"))
      return write_val(u.info.mana);
    if (field_hash == Hash("m_flMaxMana"))
      return write_val(u.info.max_mana);
    if (field_hash == Hash("m_flManaThinkRegen"))
      return write_val(u.info.mana_regen);
    if (field_hash == Hash("m_iTeamNum"))
      return write_val(static_cast<uint8_t>(u.info.team));
    if (field_hash == Hash("m_lifeState"))
      return write_val(u.info.life_state);
    if (field_hash == Hash("m_iCurrentLevel"))
      return write_val(static_cast<int32_t>(u.info.level));
    if (field_hash == Hash("m_bIsIllusion"))
      return write_val(u.info.is_illusion);
    if (field_hash == Hash("m_bIsClone"))
      return write_val(u.info.is_clone);
    if (field_hash == Hash("m_iMoveSpeed"))
      return write_val(static_cast<int32_t>(u.info.move_speed));
    if (field_hash == Hash("m_iAttackRange"))
      return write_val(static_cast<int32_t>(u.info.attack_range));
    if (field_hash == Hash("m_flPhysicalArmorValue"))
      return write_val(u.info.armor);
    if (field_hash == Hash("m_flMagicalResistanceValue"))
      return write_val(u.info.magic_resist);
    if (field_hash == Hash("m_nUnitState64"))
      return write_val(static_cast<uint64_t>(u.info.states));
    if (field_hash == Hash("m_flStrengthTotal"))
      return write_val(u.info.str);
    if (field_hash == Hash("m_flAgilityTotal"))
      return write_val(u.info.agi);
    if (field_hash == Hash("m_flIntellectTotal"))
      return write_val(u.info.intel);
    if (field_hash == Hash("m_vecAbsOrigin"))
      return write_val(u.info.pos);
    if (field_hash == Hash("m_nPlayerOwnerID") ||
        field_hash == Hash("m_iPlayerID"))
      return write_val(u.player_id);
    if (field_hash == Hash("m_iHeroFacetKey"))
      return write_val(static_cast<uint64_t>(u.facet_id));
  }

  if (auto ait = g_Runtime.action_cache.find(target_raw);
      ait != g_Runtime.action_cache.end()) {
    const auto &a = ait->second;
    if (field_hash == Hash("m_iLevel"))
      return write_val(static_cast<int32_t>(a.level));
    if (field_hash == Hash("m_bHidden"))
      return write_val(a.is_hidden);
    if (field_hash == Hash("m_bToggleState"))
      return write_val(a.is_toggled);
    if (field_hash == Hash("m_bInAbilityPhase"))
      return write_val(a.is_in_phase);
    if (field_hash == Hash("m_bAutoCastState"))
      return write_val(a.is_autocast);
    if (field_hash == Hash("m_iManaCost"))
      return write_val(static_cast<int32_t>(a.mana_cost));
    if (field_hash == Hash("m_flCooldownLength"))
      return write_val(a.cd_max);
    if (field_hash == Hash("m_fCooldown"))
      return write_val(a.cd_rem > 0.0f ? g_Runtime.game_time + a.cd_rem : 0.0f);
    if (field_hash == Hash("m_flOverrideCastPoint"))
      return write_val(a.cast_point);
    if (field_hash == Hash("m_iCurrentCharges")) {
      auto cit = g_Runtime.action_charges.find(target_raw);
      return write_val(cit != g_Runtime.action_charges.end() ? cit->second : 0);
    }
    if (field_hash == Hash("m_nPurchasedPrice")) {
      auto kit = g_Runtime.action_costs.find(target_raw);
      return write_val(kit != g_Runtime.action_costs.end() ? kit->second : 0);
    }
  }
  return false;
}

// ==================== Entity Traversal & Probing Helpers (Live Mode)
// ====================

const char *SafeReadCStringPtr(void *p) noexcept {
  if (!p)
    return "";
  uintptr_t addr = reinterpret_cast<uintptr_t>(p);
  char test = 0;
  if (!sdk::schema::safe_read<char>(addr, &test))
    return "";
  return reinterpret_cast<const char *>(p);
}

bool LooksLikeIdentifierString(const char *s, size_t max_len) noexcept {
  if (!s)
    return false;
  char buf[128]{};
  if (!SafeCopyCStringSEH(s, buf, (std::min)(max_len, sizeof(buf))))
    return false;
  size_t len = std::strlen(buf);
  if (len < 3)
    return false;
  bool has_alpha_or_under = false;
  for (size_t i = 0; i < len; ++i) {
    unsigned char c = static_cast<unsigned char>(buf[i]);
    if (c < 0x20 || c >= 0x7F)
      return false;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')
      has_alpha_or_under = true;
  }
  return has_alpha_or_under;
}

// Entity patterns are validated against semantic expectations in _patterns.hpp;
// any mismatch makes the resolver return 0. Surface that once instead of
// silently running the live entity path on zeros or stale fallbacks.
void WarnEntityPatternsUnresolvedOnce() noexcept {
  static std::atomic<bool> s_warned{false};
  if (s_warned.exchange(true, std::memory_order_relaxed))
    return;
  OutputDebugStringA(
      "[Fentanyl] entity patterns unresolved (chunk/stride/handle); live "
      "entity traversal disabled until client.dll patterns are refreshed\n");
}

std::string ReadEntityDesignerNameLive(const void *ent_ptr, uint32_t stride,
                                       uint32_t handle_disp) noexcept {
  if (!ent_ptr)
    return {};
  void *identity = nullptr;
  if (!SafeCopyBytesSEH(reinterpret_cast<uintptr_t>(ent_ptr) +
                            sdk::schema::resolve_offset(
                                "client.dll", "CEntityInstance", "m_pEntity"),
                        &identity, sizeof(identity)) ||
      !identity) {
    return {};
  }

  static int32_t s_designer_off = -2;
  if (s_designer_off == -2) {
    int32_t off = sdk::schema::resolve_offset("client.dll", "CEntityIdentity",
                                              "m_designerName");
    if (off < 0)
      off = sdk::schema::resolve_offset("engine2.dll", "CEntityIdentity",
                                        "m_designerName");
    s_designer_off = off;
  }

  uintptr_t id_addr = reinterpret_cast<uintptr_t>(identity);
  if (s_designer_off > 0) {
    const char *str_ptr = nullptr;
    char buf[128]{};
    if (sdk::schema::safe_read<const char *>(
            id_addr + static_cast<uintptr_t>(s_designer_off), &str_ptr) &&
        str_ptr && SafeCopyCStringSEH(str_ptr, buf, sizeof(buf))) {
      return std::string(buf);
    }
    return {};
  }

  // Dynamic slot probe on CEntityIdentity if not exposed by schema scope
  static int32_t s_probed_off = -1;
  uint32_t scan_lim =
      stride > sizeof(uintptr_t) * 2
          ? stride
          : static_cast<uint32_t>(
                (std::max)(0, GetSchemaClassSize("client.dll",
                                                 "CEntityIdentity")));
  if (scan_lim <= sizeof(uintptr_t) * 2)
    return {};
  if (s_probed_off < 0) {
    for (uint32_t off = sizeof(uintptr_t) * 2;
         off + sizeof(uintptr_t) <= scan_lim; off += sizeof(uintptr_t)) {
      if (off == handle_disp)
        continue;
      const char *cand = nullptr;
      if (!sdk::schema::safe_read<const char *>(id_addr + off, &cand) || !cand)
        continue;
      if (LooksLikeIdentifierString(cand, 128)) {
        char buf[128]{};
        SafeCopyCStringSEH(cand, buf, sizeof(buf));
        if (std::strchr(buf, '_') != nullptr ||
            std::strcmp(buf, "worldspawn") == 0) {
          s_probed_off = static_cast<int32_t>(off);
          return std::string(buf);
        }
      }
    }
    return {};
  }

  const char *str_ptr = nullptr;
  char buf[128]{};
  if (sdk::schema::safe_read<const char *>(
          id_addr + static_cast<uintptr_t>(s_probed_off), &str_ptr) &&
      str_ptr && SafeCopyCStringSEH(str_ptr, buf, sizeof(buf))) {
    return std::string(buf);
  }
  return {};
}

bool ReadRawEHandleFromEntity(const void *ent_ptr,
                              uint32_t *out_ehandle) noexcept {
  if (!ent_ptr || !out_ehandle)
    return false;
  int32_t p_ent_off =
      sdk::schema::resolve_offset("client.dll", "CEntityInstance", "m_pEntity");
  if (p_ent_off < 0)
    return false;
  void *identity = nullptr;
  if (!sdk::schema::safe_read<void *>(reinterpret_cast<uintptr_t>(ent_ptr) +
                                          static_cast<uintptr_t>(p_ent_off),
                                      &identity) ||
      !identity) {
    return false;
  }
  uint32_t h_disp = patterns::client::resolve_entity_handle_disp();
  if (h_disp == 0)
    return false;
  return sdk::schema::safe_read<uint32_t>(
      reinterpret_cast<uintptr_t>(identity) + h_disp, out_ehandle);
}

void *ResolveEntityByIndexRaw(uint32_t index) noexcept {
  if (g_Mock.enabled || !GetClientBase() || index >= 0x8000u)
    return nullptr;

  uintptr_t ges_addr = globals::client::resolve_dwGameEntitySystem();
  if (!ges_addr)
    return nullptr;

  uintptr_t ent_sys = 0;
  if (!sdk::schema::safe_read<uintptr_t>(ges_addr, &ent_sys) || !ent_sys) {
    return nullptr;
  }

  uint32_t chunk_disp = patterns::client::resolve_entity_chunk_disp();
  uint32_t stride = patterns::client::resolve_entity_identity_stride();
  if (chunk_disp == 0 || stride == 0) {
    WarnEntityPatternsUnresolvedOnce();
    return nullptr;
  }

  uintptr_t chunk_ptr = 0;
  if (!sdk::schema::safe_read<uintptr_t>(ent_sys + chunk_disp +
                                             sizeof(uintptr_t) * (index >> 9),
                                         &chunk_ptr) ||
      !chunk_ptr) {
    return nullptr;
  }

  uintptr_t identity =
      chunk_ptr + static_cast<uintptr_t>(stride) * (index & 0x1FFu);
  uintptr_t ent_ptr = 0;
  if (!sdk::schema::safe_read<uintptr_t>(identity, &ent_ptr) || !ent_ptr) {
    return nullptr;
  }
  return reinterpret_cast<void *>(ent_ptr);
}

void *ResolveEntityFromHandleRaw(dota::Handle h) noexcept {
  if (g_Mock.enabled || !h.IsValid())
    return nullptr;
  void *ent = ResolveEntityByIndexRaw(h.Index());
  if (!ent)
    return nullptr;

  uint32_t raw_ehandle = 0;
  if (ReadRawEHandleFromEntity(ent, &raw_ehandle)) {
    uint32_t serial = (raw_ehandle >> 15) & 0x1FFFFu;
    if (h.Serial() != 0 && serial != h.Serial())
      return nullptr;
  }
  return ent;
}

dota::Handle HandleFromRawPtrInternal(const void *raw_ptr) noexcept {
  if (g_Mock.enabled || !raw_ptr)
    return {};
  uint32_t raw_ehandle = 0xFFFFFFFFu;
  if (!ReadRawEHandleFromEntity(raw_ptr, &raw_ehandle)) {
    return {};
  }
  sdk::CHandle ch{raw_ehandle};
  return ch.to_handle();
}

// Reads C_UtlVectorEmbeddedNetworkVar<T> header safely regardless of leading
// vtable vs raw CUtlVector layout
bool ReadEmbeddedNetworkVarVectorSEH(uintptr_t blob_addr, uintptr_t client_base,
                                     int32_t *out_size,
                                     uintptr_t *out_data) noexcept {
  if (!blob_addr || !out_size || !out_data)
    return false;
  *out_size = 0;
  *out_data = 0;
  __try {
    uintptr_t slot0 = *reinterpret_cast<const uintptr_t *>(blob_addr);
    bool has_vtable = (client_base != 0 && slot0 >= client_base &&
                       slot0 < client_base + 0x10000000ULL);
    if (!has_vtable && slot0 > 0x100000ULL &&
        *reinterpret_cast<const int32_t *>(blob_addr) > 1024) {
      has_vtable = true;
    }
    uintptr_t vec_addr = has_vtable ? (blob_addr + sizeof(void *)) : blob_addr;
    const auto *v =
        reinterpret_cast<const CNetworkUtlVectorRaw<uint8_t> *>(vec_addr);
    if (v->size <= 0 || v->size > 256 || !v->data)
      return false;
    *out_size = v->size;
    *out_data = reinterpret_cast<uintptr_t>(v->data);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_size = 0;
    *out_data = 0;
    return false;
  }
}

void FillHeroInfoFromRawSEH(sdk::C_DOTA_BaseNPC *npc, dota::Handle h,
                            dota::EntityKind kind, dota::HeroInfo &out,
                            char *out_unit_name, size_t unit_name_cap,
                            int32_t *out_player_id,
                            int32_t *out_facet_id) noexcept {
  out = {};
  out.id = h;
  out.kind = kind;
  if (out_unit_name && unit_name_cap > 0)
    out_unit_name[0] = '\0';
  if (out_player_id)
    *out_player_id = -1;
  if (out_facet_id)
    *out_facet_id = 0;
  if (!npc)
    return;

  __try {
    out.team = static_cast<dota::Team>(npc->m_iTeamNum());
    out.life_state = npc->m_lifeState();
    out.hp = static_cast<float>(npc->m_iHealth());
    out.max_hp = static_cast<float>(npc->m_iMaxHealth());
    out.is_alive = (out.life_state == 0 && out.hp > 0.0f);
    out.hp_regen = npc->m_flHealthThinkRegen();
    out.mana = npc->m_flMana();
    out.max_mana = npc->m_flMaxMana();
    out.mana_regen = npc->m_flManaThinkRegen();
    out.armor = npc->m_flPhysicalArmorValue();
    out.magic_resist = npc->m_flMagicalResistanceValue();
    out.move_speed = static_cast<float>(npc->m_iMoveSpeed());
    out.attack_range = static_cast<float>(npc->m_iAttackRange());
    out.states = static_cast<dota::UnitState>(npc->m_nUnitState64());
    out.is_illusion = npc->m_bIsIllusion();
    out.is_clone = npc->m_bIsClone();
    out.level = static_cast<uint8_t>(npc->m_iCurrentLevel());

    if (auto *sn =
            static_cast<sdk::CGameSceneNode *>(npc->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
      out.yaw = sn->m_angAbsRotation().yaw;
      out.is_dormant = sn->m_bDormant();
    }

    if (out_player_id) {
      if (const void *pid_ptr = npc->m_nPlayerOwnerID()) {
        std::memcpy(out_player_id, pid_ptr, sizeof(int32_t));
      }
    }

    if (kind == dota::EntityKind::Hero) {
      auto *hero = static_cast<sdk::C_DOTA_BaseNPC_Hero *>(npc);
      out.level = static_cast<uint8_t>(hero->m_iCurrentLevel());
      out.str = hero->m_flStrengthTotal();
      out.agi = hero->m_flAgilityTotal();
      out.intel = hero->m_flIntellectTotal();

      sdk::CHandle repl = hero->m_hReplicatingOtherHeroModel();
      if (repl.is_valid() && !out.is_illusion) {
        out.is_clone = true;
        out.real_hero_id = repl.to_handle();
      }
      if (out_facet_id) {
        if (const void *fk = hero->m_iHeroFacetKey()) {
          std::memcpy(out_facet_id, fk, sizeof(int32_t));
        }
      }
    }

    const char *unit_name = SafeReadCStringPtr(npc->m_iszUnitName());
    if (unit_name && unit_name[0] != '\0') {
      out.name_hash = dota::Hash(unit_name);
      if (out_unit_name && unit_name_cap > 0) {
        std::strncpy(out_unit_name, unit_name, unit_name_cap - 1);
        out_unit_name[unit_name_cap - 1] = '\0';
      }
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void FillActionInfoFromRawSEH(sdk::C_DOTABaseAbility *ab, dota::Handle act_h,
                              dota::Handle owner_h, const dota::HeroInfo &owner,
                              uint8_t slot, float game_time, bool is_item,
                              dota::ActionInfo &out, int32_t *out_charges,
                              int32_t *out_cost) noexcept {
  out = {};
  out.id = act_h;
  out.owner = owner_h;
  out.slot = slot;
  if (out_charges)
    *out_charges = 0;
  if (out_cost)
    *out_cost = 0;
  if (!ab)
    return;

  __try {
    out.level = static_cast<uint8_t>(ab->m_iLevel());
    out.is_learned = out.level > 0;
    out.is_hidden = ab->m_bHidden();
    out.is_toggled = ab->m_bToggleState();
    out.is_in_phase = ab->m_bInAbilityPhase();
    out.is_autocast = ab->m_bAutoCastState();
    out.cd_max = ab->m_flCooldownLength();
    out.cd_rem = (std::max)(0.0f, ab->m_fCooldown() - game_time);
    out.mana_cost = static_cast<float>(ab->m_iManaCost());
    out.cast_point = ab->m_flOverrideCastPoint();

    if (is_item) {
      auto *item = static_cast<sdk::C_DOTA_Item *>(ab);
      if (out_charges)
        *out_charges = item->m_iCurrentCharges();
      if (out_cost)
        *out_cost = item->m_nPurchasedPrice();
      out.is_learned = true;
    } else {
      if (out_charges)
        *out_charges = ab->m_nAbilityCurrentCharges();
    }

    bool silenced = dota::HasFlag(owner.states, dota::UnitState::Silenced);
    bool stunned = dota::HasFlag(owner.states, dota::UnitState::Stunned) ||
                   dota::HasFlag(owner.states, dota::UnitState::Hexed);
    out.is_ready = out.is_learned && !out.is_hidden && (out.cd_rem <= 0.0f) &&
                   (owner.mana >= out.mana_cost) && !silenced && !stunned;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

bool ExtractModifierListSEH(sdk::C_DOTA_BaseNPC *npc, dota::Handle owner_h,
                            void **out_buffs, size_t max_buffs,
                            size_t *out_count) noexcept {
  if (!npc || !out_buffs || !out_count || max_buffs == 0)
    return false;
  *out_count = 0;
  const void *mod_mgr_blob = npc->m_ModifierManager();
  if (!mod_mgr_blob)
    return false;

  int32_t compact_off = sdk::schema::resolve_offset(
      "client.dll", "CDOTA_ModifierManager", "m_bCompactBuffListPending");
  if (compact_off <= static_cast<int32_t>(sizeof(void *))) {
    compact_off = GetSchemaClassSize("client.dll", "CDOTA_ModifierManager");
  }
  if (compact_off <= static_cast<int32_t>(sizeof(void *)))
    return false;

  uintptr_t mgr = reinterpret_cast<uintptr_t>(mod_mgr_blob);
  for (int32_t cand = static_cast<int32_t>(sizeof(void *));
       cand + static_cast<int32_t>(sizeof(CNetworkUtlVectorRaw<void *>)) <=
       compact_off + 8;
       cand += static_cast<int32_t>(sizeof(void *))) {
    int32_t sz = 0;
    uintptr_t data_ptr = 0;
    if (!ReadVecHeaderSEH(mgr + static_cast<uintptr_t>(cand), &sz, &data_ptr))
      continue;
    if (sz <= 0 || sz > 128 || data_ptr < 0x10000ULL)
      continue;

    void *first_buff = nullptr;
    if (!sdk::schema::safe_read<void *>(data_ptr, &first_buff) || !first_buff)
      continue;

    sdk::CHandle parent_ch{};
    __try {
      parent_ch = static_cast<sdk::CDOTA_Buff *>(first_buff)->m_hParent();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
      continue;
    }
    if (!parent_ch.is_valid() || parent_ch.to_handle() != owner_h)
      continue;

    size_t n = (std::min)(max_buffs, static_cast<size_t>(sz));
    size_t written = 0;
    for (size_t i = 0; i < n; ++i) {
      void *bptr = nullptr;
      if (sdk::schema::safe_read<void *>(data_ptr + i * sizeof(void *),
                                         &bptr) &&
          bptr) {
        out_buffs[written++] = bptr;
      }
    }
    *out_count = written;
    return true;
  }
  return false;
}

bool ReadBuffDetailsSEH(void *buff_ptr, char *out_name, size_t name_cap,
                        int32_t *out_serial, float *out_duration,
                        float *out_die_time, int32_t *out_stacks,
                        dota::Handle *out_caster, dota::Handle *out_ability,
                        dota::Handle *out_parent, int32_t *out_team) noexcept {
  if (!buff_ptr || !out_name || name_cap == 0)
    return false;
  out_name[0] = '\0';
  __try {
    auto *b = static_cast<sdk::CDOTA_Buff *>(buff_ptr);
    const char *nm = SafeReadCStringPtr(b->m_name());
    if (nm && nm[0] != '\0') {
      std::strncpy(out_name, nm, name_cap - 1);
      out_name[name_cap - 1] = '\0';
    }
    if (out_serial)
      *out_serial = b->m_iSerialNumber();
    if (out_duration)
      *out_duration = b->m_flDuration();
    if (out_die_time)
      *out_die_time = b->m_flDieTime();
    if (out_stacks)
      *out_stacks = b->m_iStackCount();
    if (out_caster)
      *out_caster = b->m_hCaster().to_handle();
    if (out_ability)
      *out_ability = b->m_hAbility().to_handle();
    if (out_parent)
      *out_parent = b->m_hParent().to_handle();
    if (out_team)
      *out_team = b->m_iTeam();
    return out_name[0] != '\0';
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    out_name[0] = '\0';
    return false;
  }
}

dota::Handle AllocLiveBuffHandleLocked(dota::Handle parent, int32_t serial,
                                       dota::Hash32 name_hash) {
  uint64_t key = (static_cast<uint64_t>(parent.Index()) << 48) ^
                 (static_cast<uint64_t>(static_cast<uint32_t>(serial)) << 16) ^
                 static_cast<uint64_t>(name_hash);
  if (auto it = g_Runtime.live_buff_handles.find(key);
      it != g_Runtime.live_buff_handles.end()) {
    return it->second;
  }
  uint64_t seq = g_Runtime.next_live_buff_seq++;
  dota::Handle h{(seq << 32) | 0x7000ULL | (seq & 0x0FFFull)};
  g_Runtime.live_buff_handles[key] = h;
  return h;
}

CachedUnitBundle *GetOrBuildUnitBundle(dota::Handle h) {
  if (!h.IsValid())
    return nullptr;
  if (g_Mock.enabled) {
    auto it = g_Runtime.unit_cache.find(h.raw);
    return it != g_Runtime.unit_cache.end() ? &it->second : nullptr;
  }

  auto &b = g_Runtime.unit_cache[h.raw];
  if (b.tick == g_Runtime.tick_count && g_Runtime.tick_count != 0) {
    return &b;
  }
  void *raw = ResolveEntityFromHandleRaw(h);
  if (!raw)
    return nullptr;

  dota::EntityKind inferred_kind = dota::EntityKind::Unknown;
  const void *ci = GetEntityClassInfoSEH(raw);
  if (ci) {
    std::lock_guard<std::mutex> slock(g_DynSchemaMtx);
    if (const DynamicClassMeta *cm = EnsureDynamicClassMetaLocked(ci)) {
      b.class_name = cm->name;
      b.class_hash = cm->name_hash;
      if (cm->ancestor_hashes.count(dota::Hash("C_DOTA_BaseNPC_Hero")))
        inferred_kind = dota::EntityKind::Hero;
      else if (cm->ancestor_hashes.count(dota::Hash("C_DOTA_BaseNPC_Tower")))
        inferred_kind = dota::EntityKind::Tower;
      else if (cm->ancestor_hashes.count(dota::Hash("C_DOTA_BaseNPC_Building")))
        inferred_kind = dota::EntityKind::Building;
      else if (cm->ancestor_hashes.count(dota::Hash("C_DOTA_Unit_Courier")))
        inferred_kind = dota::EntityKind::Courier;
      else if (cm->ancestor_hashes.count(dota::Hash("CDOTA_NPC_Observer_Ward")))
        inferred_kind = dota::EntityKind::Ward;
      else if (cm->ancestor_hashes.count(dota::Hash("C_DOTA_BaseNPC_Creep")))
        inferred_kind = dota::EntityKind::Creep;
    }
  }

  auto *npc = static_cast<sdk::C_DOTA_BaseNPC *>(raw);
  char uname_buf[192]{};
  FillHeroInfoFromRawSEH(npc, h, inferred_kind, b.info, uname_buf,
                         sizeof(uname_buf), &b.player_id, &b.facet_id);
  b.unit_name = uname_buf;
  if (b.unit_name.empty()) {
    b.unit_name = ReadEntityDesignerNameLive(
        raw, patterns::client::resolve_entity_identity_stride(),
        patterns::client::resolve_entity_handle_disp());
    if (!b.unit_name.empty() && b.info.name_hash == 0) {
      b.info.name_hash = dota::Hash(b.unit_name);
    }
  }

  b.actions.clear();
  b.abilities.clear();
  b.items.clear();
  b.buffs.clear();

  uint32_t stride = patterns::client::resolve_entity_identity_stride();
  uint32_t hdisp = patterns::client::resolve_entity_handle_disp();

  int32_t ab_size = 0;
  uintptr_t ab_data = 0;
  if (ReadVecHeaderSEH(reinterpret_cast<uintptr_t>(npc->m_vecAbilities()),
                       &ab_size, &ab_data) &&
      ab_data && ab_size > 0 && ab_size < 64) {
    for (int32_t i = 0; i < ab_size; ++i) {
      sdk::CHandle ch{};
      if (!sdk::schema::safe_read<sdk::CHandle>(
              ab_data + static_cast<size_t>(i) * sizeof(sdk::CHandle), &ch))
        continue;
      dota::Handle ab_h = ch.to_handle();
      if (!ab_h.IsValid())
        continue;
      void *ab_raw = ResolveEntityFromHandleRaw(ab_h);
      if (!ab_raw)
        continue;
      dota::ActionInfo ainfo{};
      int32_t charges = 0, cost = 0;
      FillActionInfoFromRawSEH(static_cast<sdk::C_DOTABaseAbility *>(ab_raw),
                               ab_h, h, b.info, static_cast<uint8_t>(i),
                               g_Runtime.game_time, false, ainfo, &charges,
                               &cost);
      std::string ab_name = ReadEntityDesignerNameLive(ab_raw, stride, hdisp);
      if (!ab_name.empty()) {
        ainfo.name_hash = dota::Hash(ab_name);
        g_Runtime.action_names[ab_h.raw] = std::move(ab_name);
      }
      g_Runtime.action_charges[ab_h.raw] = charges;
      b.abilities.push_back(ab_h);
      b.actions.push_back(ainfo);
      g_Runtime.action_cache[ab_h.raw] = ainfo;
    }
  }

  if (auto *inv =
          reinterpret_cast<sdk::C_DOTA_UnitInventory *>(npc->m_Inventory())) {
    int32_t it_size = 0;
    uintptr_t it_data = 0;
    if (ReadVecHeaderSEH(reinterpret_cast<uintptr_t>(inv->m_hItems()), &it_size,
                         &it_data) &&
        it_data && it_size > 0 && it_size <= 27) {
      for (int32_t s = 0; s < it_size && s <= 16; ++s) {
        sdk::CHandle ch{};
        if (!sdk::schema::safe_read<sdk::CHandle>(
                it_data + static_cast<size_t>(s) * sizeof(sdk::CHandle), &ch))
          continue;
        dota::Handle it_h = ch.to_handle();
        if (!it_h.IsValid())
          continue;
        void *it_raw = ResolveEntityFromHandleRaw(it_h);
        if (!it_raw)
          continue;
        dota::ActionInfo ainfo{};
        int32_t charges = 0, cost = 0;
        FillActionInfoFromRawSEH(static_cast<sdk::C_DOTABaseAbility *>(it_raw),
                                 it_h, h, b.info, static_cast<uint8_t>(s),
                                 g_Runtime.game_time, true, ainfo, &charges,
                                 &cost);
        ainfo.behavior = ainfo.behavior | dota::AbilityBehavior::Item;
        ainfo.is_in_backpack = (s >= 6 && s <= 8);
        ainfo.is_in_stash = (s >= 9 && s <= 14);
        if (ainfo.is_in_backpack || ainfo.is_in_stash ||
            dota::HasFlag(b.info.states, dota::UnitState::Muted)) {
          ainfo.is_ready = false;
        }
        std::string it_name = ReadEntityDesignerNameLive(it_raw, stride, hdisp);
        if (!it_name.empty()) {
          ainfo.name_hash = dota::Hash(it_name);
          if (cost <= 0)
            cost = LookupCanonicalItemCost(ainfo.name_hash);
          g_Runtime.action_names[it_h.raw] = std::move(it_name);
        }
        g_Runtime.action_charges[it_h.raw] = charges;
        g_Runtime.action_costs[it_h.raw] = cost;
        b.items.push_back(it_h);
        b.actions.push_back(ainfo);
        g_Runtime.action_cache[it_h.raw] = ainfo;
      }
    }
  }

  // Walk modifiers via CDOTA_ModifierManager
  void *raw_buffs[128]{};
  size_t buff_cnt = 0;
  if (ExtractModifierListSEH(npc, h, raw_buffs, 128, &buff_cnt)) {
    for (size_t i = 0; i < buff_cnt; ++i) {
      char bname[192]{};
      int32_t serial = 0, stacks = 0, bteam = 0;
      float dur = 0.0f, die_t = 0.0f;
      dota::Handle caster{}, ab{}, parent{};
      if (!ReadBuffDetailsSEH(raw_buffs[i], bname, sizeof(bname), &serial, &dur,
                              &die_t, &stacks, &caster, &ab, &parent, &bteam)) {
        continue;
      }
      dota::Hash32 nh = dota::Hash(bname);
      dota::Handle bh = AllocLiveBuffHandleLocked(h, serial, nh);
      CachedBuffInfo bi{};
      bi.id = bh;
      bi.parent = h;
      bi.caster = caster;
      bi.ability = ab;
      bi.name = bname;
      bi.name_hash = nh;
      bi.duration = dur;
      bi.die_time = die_t;
      bi.stacks = stacks;
      bi.serial = serial;
      bi.live_ptr = raw_buffs[i];
      if (bteam != 0 &&
          static_cast<uint8_t>(bteam) != static_cast<uint8_t>(b.info.team)) {
        bi.is_debuff = true;
      } else if (caster.IsValid() && caster != h) {
        if (auto *cb = g_Runtime.unit_cache.find(caster.raw) !=
                               g_Runtime.unit_cache.end()
                           ? &g_Runtime.unit_cache[caster.raw]
                           : nullptr) {
          if (cb->info.team != dota::Team::None &&
              cb->info.team != b.info.team) {
            bi.is_debuff = true;
          }
        }
      }
      g_Runtime.buff_cache[bh.raw] = std::move(bi);
      b.buffs.push_back(bh);
    }
  }

  b.tick = g_Runtime.tick_count;
  return &b;
}

dota::Handle AllocateMockHandle() noexcept {
  uint64_t seq = g_Mock.next_handle_seq++;
  uint64_t idx = seq & 0x7FFFull;
  if (idx == 0) {
    seq = g_Mock.next_handle_seq++;
    idx = seq & 0x7FFFull;
  }
  return {(seq << 32) | idx};
}

// Defined next to the live identity walk; declared here so the mock sync
// exercises the same bounded table.
void RecordCensusClassLocked(dota::Hash32 class_hash, dota::Handle h);

// Rebuilds g_Runtime views cleanly from g_Mock (caller must hold g_Mock.mtx and
// g_Runtime.mtx)
void SyncRuntimeFromMockLocked() {
  g_Runtime.game_time = g_Mock.game_time;
  g_Runtime.dota_time = g_Mock.dota_time;
  g_Runtime.game_state = static_cast<dota::Enum::GameState>(g_Mock.game_state);
  g_Runtime.is_daytime = g_Mock.is_daytime;
  g_Runtime.is_nightstalker_night = g_Mock.is_nightstalker_night;
  g_Runtime.time_of_day = g_Mock.time_of_day;
  g_Runtime.glyph_cd = g_Mock.glyph_cooldown_until;
  g_Runtime.scan_cd = g_Mock.scan_cooldown_until;
  g_Runtime.scan_charges = g_Mock.scan_charges;
  g_Runtime.local_hero = g_Mock.local_hero;
  g_Runtime.local_player_id = g_Mock.local_player_id;
  g_Runtime.tempest_double = {};

  g_Runtime.all_heroes.clear();
  g_Runtime.all_creeps.clear();
  g_Runtime.all_towers.clear();
  g_Runtime.all_buildings.clear();
  g_Runtime.all_couriers.clear();
  g_Runtime.all_live_entities.clear();
  g_Runtime.controlled_units.clear();
  g_Runtime.unit_cache.clear();
  g_Runtime.action_cache.clear();
  g_Runtime.action_names.clear();
  g_Runtime.action_costs.clear();
  g_Runtime.action_charges.clear();
  g_Runtime.buff_cache.clear();

  dota::Team local_team = dota::Team::None;
  if (auto luit = g_Mock.units.find(g_Mock.local_hero.raw);
      luit != g_Mock.units.end()) {
    local_team = luit->second.info.team;
  }

  for (uint64_t hraw : g_Mock.unit_order) {
    auto it = g_Mock.units.find(hraw);
    if (it == g_Mock.units.end())
      continue;
    const MockUnit &mu = it->second;
    dota::Handle h = mu.info.id;
    g_Runtime.all_live_entities.push_back(h);

    CachedUnitBundle b{};
    b.tick = g_Runtime.tick_count;
    b.info = mu.info;
    b.unit_name = mu.unit_name;
    b.class_name = mu.class_name;
    b.class_hash = mu.class_hash;
    b.abilities = mu.abilities;
    b.items = mu.items;
    b.buffs = mu.buffs;
    if (mu.is_local_hero || h == g_Mock.local_hero) {
      b.player_id = g_Mock.local_player_id;
    }
    if (auto sit = g_Mock.schema_fields.find(hraw);
        sit != g_Mock.schema_fields.end()) {
      if (auto fit = sit->second.find(dota::Hash("m_iHeroFacetKey"));
          fit != sit->second.end() && fit->second.size() >= sizeof(int32_t)) {
        std::memcpy(&b.facet_id, fit->second.data(), sizeof(int32_t));
      }
      if (auto pit = sit->second.find(dota::Hash("m_nPlayerOwnerID"));
          pit != sit->second.end() && pit->second.size() >= sizeof(int32_t)) {
        std::memcpy(&b.player_id, pit->second.data(), sizeof(int32_t));
      }
    }

    for (dota::Handle ah : mu.abilities) {
      if (auto ait = g_Mock.actions.find(ah.raw); ait != g_Mock.actions.end()) {
        dota::ActionInfo ainfo = ait->second.info;
        ainfo.id = ah;
        ainfo.owner = h;
        b.actions.push_back(ainfo);
        g_Runtime.action_cache[ah.raw] = ainfo;
        g_Runtime.action_names[ah.raw] = ait->second.name;
        g_Runtime.action_costs[ah.raw] = ait->second.cost;
        g_Runtime.action_charges[ah.raw] = ait->second.charges;
      }
    }
    for (dota::Handle ih : mu.items) {
      if (auto ait = g_Mock.actions.find(ih.raw); ait != g_Mock.actions.end()) {
        dota::ActionInfo ainfo = ait->second.info;
        ainfo.id = ih;
        ainfo.owner = h;
        ainfo.behavior = ainfo.behavior | dota::AbilityBehavior::Item;
        b.actions.push_back(ainfo);
        g_Runtime.action_cache[ih.raw] = ainfo;
        g_Runtime.action_names[ih.raw] = ait->second.name;
        g_Runtime.action_costs[ih.raw] = ait->second.cost;
        g_Runtime.action_charges[ih.raw] = ait->second.charges;
      }
    }

    for (dota::Handle bh : mu.buffs) {
      if (auto bit = g_Mock.buffs.find(bh.raw); bit != g_Mock.buffs.end()) {
        const MockBuff &mb = bit->second;
        CachedBuffInfo bi{};
        bi.id = mb.id;
        bi.parent = h;
        bi.caster = mb.caster;
        bi.ability = mb.ability;
        bi.name = mb.name;
        bi.name_hash = mb.name_hash;
        bi.duration = mb.duration;
        bi.die_time = mb.die_time;
        bi.stacks = mb.stacks;
        bi.is_debuff = mb.is_debuff;
        g_Runtime.buff_cache[bh.raw] = std::move(bi);
      }
    }

    g_Runtime.unit_cache[hraw] = std::move(b);

    switch (mu.info.kind) {
    case dota::EntityKind::Hero:
      g_Runtime.all_heroes.push_back(h);
      if (mu.is_local_hero || h == g_Mock.local_hero ||
          (local_team != dota::Team::None && mu.info.team == local_team &&
           mu.info.is_clone)) {
        g_Runtime.controlled_units.push_back(h);
        if (mu.info.is_clone && h != g_Mock.local_hero) {
          g_Runtime.tempest_double = h;
        }
      }
      break;
    case dota::EntityKind::Creep:
      g_Runtime.all_creeps.push_back(h);
      break;
    case dota::EntityKind::Tower:
      g_Runtime.all_towers.push_back(h);
      g_Runtime.all_buildings.push_back(h);
      break;
    case dota::EntityKind::Building:
      g_Runtime.all_buildings.push_back(h);
      break;
    case dota::EntityKind::Courier:
      g_Runtime.all_couriers.push_back(h);
      if (local_team != dota::Team::None && mu.info.team == local_team) {
        g_Runtime.controlled_units.push_back(h);
      }
      break;
    default:
      break;
    }
  }

  g_Runtime.trees = g_Mock.trees;
  g_Runtime.runes = g_Mock.runes;
  g_Runtime.physical_items = g_Mock.physical_items;
  g_Runtime.thinkers = g_Mock.thinkers;
  g_Runtime.wards = g_Mock.wards;
  g_Runtime.tracking_projectiles = g_Mock.tracking_projectiles;
  g_Runtime.linear_projectiles = g_Mock.linear_projectiles;
  g_Runtime.attacks = g_Mock.attacks;
  g_Runtime.camera = g_Mock.camera;
  g_Runtime.quick_buy = g_Mock.quick_buy;
  g_Runtime.item_stock = g_Mock.item_stock;

  g_Runtime.economies.clear();
  g_Runtime.economies.reserve(g_Mock.economies.size());
  for (const auto &[pid, econ] : g_Mock.economies) {
    g_Runtime.economies.push_back(econ);
  }
  std::sort(
      g_Runtime.economies.begin(), g_Runtime.economies.end(),
      [](const dota::PlayerEconomyAbi &a, const dota::PlayerEconomyAbi &b) {
        return a.player_id < b.player_id;
      });
  // Mock runs have no live identity source; never leak a previous live record.
  g_Runtime.player_identity.clear();

  // Mock census: the mock unit stream is the entity stream. Class hashes come
  // from the MockUnit record, so the same bounded table shape is exercised as
  // in the live identity walk.
  g_Runtime.class_census.clear();
  g_Runtime.class_census_index.clear();
  g_Runtime.census = {};
  g_Runtime.census.live_entities =
      static_cast<uint32_t>(g_Runtime.all_live_entities.size());
  for (const auto &[raw, bundle] : g_Runtime.unit_cache) {
    (void)raw;
    RecordCensusClassLocked(bundle.class_hash, bundle.info.id);
  }

  g_Runtime.team_stats.clear();
  g_Runtime.team_handles.fill({});
  for (const auto &[team_key, stats] : g_Mock.team_stats) {
    g_Runtime.team_stats.push_back(stats);
    if (stats.team_entity.IsValid()) {
      const size_t tidx = static_cast<size_t>(team_key);
      if (tidx < g_Runtime.team_handles.size())
        g_Runtime.team_handles[tidx] = stats.team_entity;
    }
  }
  g_Runtime.econ_diag = {};
  g_Runtime.econ_diag.economy_records =
      static_cast<uint32_t>(g_Runtime.economies.size());
  g_Runtime.econ_diag.team_entities =
      static_cast<uint32_t>(g_Runtime.team_stats.size());

  std::lock_guard<std::mutex> ilock(g_Ind.mtx);
  RebuildSoACacheLocked();
}

// ==================== DEFAULT DOMAIN SERVICE IMPLEMENTATIONS
// ====================

void DefaultOrderCastNoTarget(dota::Handle issuer, dota::Handle action,
                              int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::CastNoTarget;
  ev.issuer = issuer;
  ev.ability = action;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

void DefaultOrderCastTarget(dota::Handle issuer, dota::Handle action,
                            dota::Handle target, int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::CastTarget;
  ev.issuer = issuer;
  ev.ability = action;
  ev.target_unit = target;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

void DefaultOrderCastPosition(dota::Handle issuer, dota::Handle action,
                              dota::Vec3 pos, int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::CastPosition;
  ev.issuer = issuer;
  ev.ability = action;
  ev.target_pos = pos;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

void DefaultOrderAttack(dota::Handle issuer, dota::Handle target,
                        int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::AttackTarget;
  ev.issuer = issuer;
  ev.target_unit = target;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

void DefaultOrderMoveTo(dota::Handle issuer, dota::Vec3 pos, int32_t priority) {
  dota::OrderEvent ev{};
  ev.order = dota::OrderType::MoveToPosition;
  ev.issuer = issuer;
  ev.target_pos = pos;
  host_impl::GetHostApiTable()->Order_Submit(ev, priority, 250);
}

const dota::IOrderService g_DefaultOrderService = {
    .CastNoTarget = &DefaultOrderCastNoTarget,
    .CastTarget = &DefaultOrderCastTarget,
    .CastPosition = &DefaultOrderCastPosition,
    .Attack = &DefaultOrderAttack,
    .MoveTo = &DefaultOrderMoveTo,
};

float TB_EnemyRiskAt(dota::Vec3, float) { return 0.0f; }
float TB_EnemyTowerRisk(dota::Vec3) { return 0.0f; }
bool TB_TowerSafe(dota::Vec3) { return true; }
bool TB_LaneUnsafe(dota::Vec3, bool, float) { return false; }
bool TB_ChannelThreatNear(dota::Vec3, dota::Vec3 *) { return false; }
bool TB_FindBestKeenLanding(dota::Vec3 stand, bool, dota::Vec3 *out_l,
                            float *out_r) {
  if (out_l)
    *out_l = stand;
  if (out_r)
    *out_r = 0.0f;
  return false;
}
bool TB_FindTreeHideSpot(dota::Vec3 hero_pos, float blink_max,
                         dota::Vec3 *out_spot) {
  if (out_spot)
    *out_spot = hero_pos + dota::Vec3{blink_max * 0.5f, 0.0f, 0.0f};
  return false;
}
dota::Vec3 TB_SnapWalkable(dota::Vec3 desired, dota::Vec3) { return desired; }
dota::Vec3 TB_FriendlyFountainPos() {
  // Canonical geometry (dota::map) instead of a second hardcoded copy.
  return dota::map::kRadiantFountain;
}
dota::Vec3 TB_ProtectedWaitSpot(dota::Vec3 stand) { return stand; }
bool TB_EvaluateScheduleAndRoute(float, float, float, bool, bool, bool, bool,
                                 dota::FarmSpot *, dota::FSMState *out_s,
                                 dota::GameTime *) {
  if (out_s)
    *out_s = dota::FSMState::Decide;
  return false;
}
bool TB_UpdateLiveWaveSpot(dota::FarmSpot &, int32_t *out_c, bool *out_nc) {
  if (out_c)
    *out_c = 0;
  if (out_nc)
    *out_nc = false;
  return false;
}
float TB_ReadLiveCampEhp(const dota::FarmSpot &, bool *out_occ, bool *out_vis) {
  if (out_occ)
    *out_occ = false;
  if (out_vis)
    *out_vis = false;
  return 0.0f;
}
dota::Handle TB_FindAncientLaserTarget(const dota::FarmSpot &, float) {
  return {};
}
dota::Handle TB_FindCampAggroTarget(const dota::FarmSpot &) { return {}; }
bool TB_DispatchSaveOnModifier(dota::Handle, dota::Handle, dota::Handle) {
  return false;
}

const dota::ITinkerBrainService g_DefaultTinkerService = {
    .EnemyRiskAt = &TB_EnemyRiskAt,
    .EnemyTowerRisk = &TB_EnemyTowerRisk,
    .TowerSafe = &TB_TowerSafe,
    .LaneUnsafe = &TB_LaneUnsafe,
    .ChannelThreatNear = &TB_ChannelThreatNear,
    .FindBestKeenLanding = &TB_FindBestKeenLanding,
    .FindTreeHideSpot = &TB_FindTreeHideSpot,
    .SnapWalkable = &TB_SnapWalkable,
    .FriendlyFountainPos = &TB_FriendlyFountainPos,
    .ProtectedWaitSpot = &TB_ProtectedWaitSpot,
    .EvaluateScheduleAndRoute = &TB_EvaluateScheduleAndRoute,
    .UpdateLiveWaveSpot = &TB_UpdateLiveWaveSpot,
    .ReadLiveCampEhp = &TB_ReadLiveCampEhp,
    .FindAncientLaserTarget = &TB_FindAncientLaserTarget,
    .FindCampAggroTarget = &TB_FindCampAggroTarget,
    .DispatchSaveOnModifier = &TB_DispatchSaveOnModifier,
};

bool InvokeSubscriberSEH(dota::EventCallback cb, void *ctx, const void *payload,
                         size_t sz, dota::Enum::Flow *out,
                         DWORD *out_exc) noexcept {
  __try {
    *out = cb(ctx, payload, sz);
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out = dota::Enum::Flow::Continue;
    if (out_exc)
      *out_exc = GetExceptionCode();
    return false;
  }
}

} // namespace

constexpr size_t kFeedCap = 32;

template <typename T, size_t Cap = kFeedCap> struct FeedRing {
  std::array<T, Cap> items{};
  size_t count = 0;

  void Push(const T &value) {
    if (count < kFeedCap) {
      items[count++] = value;
      return;
    }
    for (size_t i = 1; i < kFeedCap; ++i)
      items[i - 1] = items[i];
    items[kFeedCap - 1] = value;
  }

  size_t Copy(T *out, size_t max_count) const {
    if (!out || max_count == 0 || count == 0)
      return 0;
    size_t n = count < max_count ? count : max_count;
    size_t begin = count - n;
    for (size_t i = 0; i < n; ++i)
      out[i] = items[begin + i];
    return n;
  }
};

std::mutex g_FeedMtx;
FeedRing<dota::ChatLineEvent> g_FeedChat;
FeedRing<dota::OverheadEvent> g_FeedOverhead;
FeedRing<dota::TextInputEvent> g_FeedText;
FeedRing<dota::GameEventAbi> g_FeedGame;
FeedRing<dota::GameEventExAbi, dota::kGameEventExRingCap> g_FeedGameEx;
FeedRing<dota::GestureEvent> g_FeedGesture;
FeedRing<dota::Handle> g_FeedSpawned;
FeedRing<dota::Handle> g_FeedDying;

void FillFixed(char *dst, size_t cap, std::string_view src) {
  if (!dst || cap == 0)
    return;
  size_t n = src.size();
  if (n >= cap)
    n = cap - 1;
  if (n)
    std::memcpy(dst, src.data(), n);
  dst[n] = 0;
}

void FeedReset() {
  std::lock_guard<std::mutex> lock(g_FeedMtx);
  g_FeedChat = {};
  g_FeedOverhead = {};
  g_FeedText = {};
  g_FeedGame = {};
  g_FeedGameEx = {};
  g_FeedGesture = {};
  g_FeedSpawned = {};
  g_FeedDying = {};
}

void FeedPushChat(dota::Hash32 channel, dota::Handle sender,
                  std::string_view text) {
  dota::ChatLineEvent ev{};
  ev.channel = channel;
  ev.sender = sender;
  FillFixed(ev.text, sizeof(ev.text), text);
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedChat.Push(ev);
  }
  g_EventBus.Publish(dota::Hash64Str("OnChat"), &ev, sizeof(ev));
}

void FeedPushOverhead(dota::Handle unit, dota::Hash32 alert, int32_t value) {
  dota::OverheadEvent ev{unit, alert, value};
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedOverhead.Push(ev);
  }
  g_EventBus.Publish(dota::Hash64Str("OnOverhead"), &ev, sizeof(ev));
}

void FeedPushText(uint32_t codepoint, uint16_t vk) {
  dota::TextInputEvent ev{codepoint, vk};
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedText.Push(ev);
  }
  g_EventBus.Publish(dota::Hash64Str("OnTextInput"), &ev, sizeof(ev));
}

void FeedPushGame(dota::Hash32 name, dota::Handle entity, int32_t n, float f) {
  dota::GameEventAbi ev{name, entity, n, f};
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedGame.Push(ev);
  }
  g_EventBus.Publish(dota::Hash64Str("OnGameEvent"), &ev, sizeof(ev));
}

void FeedPushGameEx(const dota::GameEventExAbi &in) {
  using dota::game_events::GameEventKeyType;
  dota::GameEventExAbi ev = in;
  if (ev.value_count > dota::kMaxGameEventValues)
    ev.value_count = dota::kMaxGameEventValues;
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedGameEx.Push(ev);
  }
  // Legacy compatibility: fold the Ex payload into the old GameEventAbi
  // (name/entity + first int-like `i` as `n`, first Float `f` as `f`) and
  // reuse the established legacy push (ring + OnGameEvent publish).
  static constexpr uint8_t kFloat =
      static_cast<uint8_t>(GameEventKeyType::Float);
  int32_t n = 0;
  float f = 0.0f;
  bool has_n = false;
  bool has_f = false;
  for (uint8_t k = 0; k < ev.value_count; ++k) {
    if (!has_n && ev.values[k].type != kFloat) {
      n = static_cast<int32_t>(ev.values[k].i);
      has_n = true;
    }
    if (!has_f && ev.values[k].type == kFloat) {
      f = ev.values[k].f;
      has_f = true;
    }
    if (has_n && has_f)
      break;
  }
  FeedPushGame(ev.name, ev.entity, n, f);
  g_EventBus.Publish(dota::Hash64Str("OnGameEventEx"), &ev, sizeof(ev));
}

void FeedPushGesture(dota::Handle unit, int32_t activity, float rate) {
  dota::GestureEvent ev{unit, activity, rate};
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedGesture.Push(ev);
  }
  g_EventBus.Publish(dota::Hash64Str("OnUnitAddGesture"), &ev, sizeof(ev));
}

void FeedNoteSpawn(dota::Handle unit) {
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedSpawned.Push(unit);
  }
  g_EventBus.Publish(dota::Hash64Str("OnNpcSpawned"), &unit, sizeof(unit));
}

void FeedNoteDying(dota::Handle unit) {
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedDying.Push(unit);
  }
  g_EventBus.Publish(dota::Hash64Str("OnNpcDying"), &unit, sizeof(unit));
}

struct PanelNode {
  uint64_t id = 0;
  uint64_t parent = 0;
  dota::Hash32 name = 0;
  bool visible = true;
  dota::Rect rect{};
  std::string text;
  std::vector<uint64_t> kids;
};

std::mutex g_PanelMtx;
std::unordered_map<uint64_t, PanelNode> g_Panels;
std::unordered_map<dota::Hash32, uint64_t> g_PanelByName;
uint64_t g_NextPanel = 1;
bool g_HudSeeded = false;

uint64_t PanelEnsure(dota::Hash32 name, uint64_t parent) {
  if (auto it = g_PanelByName.find(name); it != g_PanelByName.end())
    return it->second;
  PanelNode node;
  node.id = g_NextPanel++;
  node.parent = parent;
  node.name = name;
  node.visible = name == dota::Hash("DotaHud");
  g_Panels[node.id] = node;
  g_PanelByName[name] = node.id;
  if (parent) {
    auto pit = g_Panels.find(parent);
    if (pit != g_Panels.end())
      pit->second.kids.push_back(node.id);
  }
  return node.id;
}

void PanelSeedHud() {
  std::lock_guard<std::mutex> lock(g_PanelMtx);
  if (g_HudSeeded)
    return;
  uint64_t root = PanelEnsure(dota::Hash("DotaHud"), 0);
  PanelEnsure(dota::Hash("shop"), root);
  PanelEnsure(dota::Hash("scoreboard"), root);
  PanelEnsure(dota::Hash("HudChat"), root);
  PanelEnsure(dota::Hash("Minimap"), root);
  g_HudSeeded = true;
}

#include "detail/mock_world.inl"

// ==================== EventBus ====================

uint64_t EventBus::Subscribe(dota::TopicId topic, dota::EventCallback cb,
                             void *ctx, int32_t priority) {
  if (!cb)
    return 0;
  std::lock_guard<std::mutex> lock(mtx_);
  uint64_t id = next_id_++;
  subs_.push_back({id, topic, cb, ctx, priority});
  std::stable_sort(subs_.begin(), subs_.end(),
                   [](const EventSubscription &a, const EventSubscription &b) {
                     return a.priority > b.priority;
                   });
  return id;
}

void EventBus::Unsubscribe(uint64_t sub_id) {
  std::lock_guard<std::mutex> lock(mtx_);
  subs_.erase(std::remove_if(subs_.begin(), subs_.end(),
                             [sub_id](const EventSubscription &s) {
                               return s.id == sub_id;
                             }),
              subs_.end());
}

void EventBus::UnsubscribeInRange(uintptr_t begin, uintptr_t end) {
  if (begin >= end)
    return;
  std::lock_guard<std::mutex> lock(mtx_);
  subs_.erase(std::remove_if(subs_.begin(), subs_.end(),
                             [begin, end](const EventSubscription &s) {
                               const auto addr =
                                   reinterpret_cast<uintptr_t>(s.cb);
                               return addr >= begin && addr < end;
                             }),
              subs_.end());
}

dota::Enum::Flow EventBus::Publish(dota::TopicId topic, const void *payload,
                                   size_t payload_size) {
  std::vector<EventSubscription> snapshot;
  {
    std::lock_guard<std::mutex> lock(mtx_);
    for (const auto &s : subs_) {
      if (s.topic == topic)
        snapshot.push_back(s);
    }
  }
  for (const auto &s : snapshot) {
    if (!GetModuleManager().IsLiveCodeAddress(
            reinterpret_cast<const void *>(s.cb))) {
      // Stale subscriber from an unloaded/failed plugin image. Dropping it is
      // safer than invoking code that may already be unmapped.
      continue;
    }
    PluginDispatchGuard guard(
        CoffEnvForAddress(reinterpret_cast<const void *>(s.cb)));
    dota::Enum::Flow flow = dota::Enum::Flow::Continue;
    DWORD exc_code = 0;
    if (!InvokeSubscriberSEH(s.cb, s.ctx, payload, payload_size, &flow,
                             &exc_code)) {
      char msg[160]{};
      std::snprintf(msg, sizeof(msg),
                    "[Fentanyl] SEH exception 0x%08lX in EventBus subscriber "
                    "(topic=0x%llX)\n",
                    static_cast<unsigned long>(exc_code),
                    static_cast<unsigned long long>(topic));
      OutputDebugStringA(msg);
      std::lock_guard<std::mutex> ilock(g_Ind.mtx);
      dota::FlightRecordEntry rec{};
      rec.tick = g_Runtime.tick_count;
      rec.game_time = g_Runtime.game_time;
      rec.category = 3; // Anomaly
      rec.tag_hash =
          static_cast<uint32_t>(topic ^ static_cast<uint64_t>(exc_code));
      RecordInternalLocked(rec);
      continue;
    }
    if (flow == dota::Enum::Flow::Consume) {
      return dota::Enum::Flow::Consume;
    }
  }
  return dota::Enum::Flow::Continue;
}

void EventBus::Clear() {
  std::lock_guard<std::mutex> lock(mtx_);
  subs_.clear();
}

// ==================== Live Source 2 World Traversal Helpers
// ====================

namespace {

bool ReadGameRulesStateLiveSEH(void *gr_ptr, dota::Enum::GameState *out_state,
                               bool *out_day, bool *out_ns_night,
                               float *out_tod, float *out_start_time,
                               float *out_pregame_start, float *out_glyph_cds,
                               float *out_scan_cds, int32_t *out_scan_charges,
                               size_t team_cap) noexcept {
  if (!gr_ptr)
    return false;
  __try {
    auto *gr = static_cast<sdk::C_DOTAGamerules *>(gr_ptr);
    if (out_state)
      *out_state = static_cast<dota::Enum::GameState>(gr->m_nGameState());
    float tod = gr->m_fTimeOfDay();
    if (out_tod)
      *out_tod = tod;
    bool ns_night = gr->m_bIsNightstalkerNight();
    bool temp_night = gr->m_bIsTemporaryNight();
    bool temp_day = gr->m_bIsTemporaryDay();
    if (out_ns_night)
      *out_ns_night = ns_night;
    if (out_day) {
      if (ns_night || temp_night)
        *out_day = false;
      else if (temp_day)
        *out_day = true;
      else
        *out_day = (tod >= 0.25f && tod <= 0.75f);
    }
    if (out_start_time)
      *out_start_time = gr->m_flGameStartTime();
    if (out_pregame_start)
      *out_pregame_start = gr->m_flPreGameStartTime();
    if (const float *gc = gr->m_flGlyphCooldowns(); gc && out_glyph_cds) {
      for (size_t i = 0; i < team_cap && i < 15; ++i)
        out_glyph_cds[i] = gc[i];
    }
    if (const float *rc = gr->m_flRadarCooldowns(); rc && out_scan_cds) {
      for (size_t i = 0; i < team_cap && i < 15; ++i)
        out_scan_cds[i] = rc[i];
    }
    if (const int32_t *charges = gr->m_iRadarCharges();
        charges && out_scan_charges) {
      for (size_t i = 0; i < team_cap && i < 15; ++i)
        out_scan_charges[i] = charges[i];
    }
    return true;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
}

void ReadRuneLiveSEH(void *raw, dota::Handle h,
                     dota::RuneInfoAbi &out) noexcept {
  out = {};
  out.id = h;
  __try {
    auto *r = static_cast<sdk::C_DOTA_Item_Rune *>(raw);
    out.type = static_cast<dota::Enum::RuneType>(r->m_iRuneType());
    out.spawn_time = r->m_flRuneTime();
    if (auto *sn = static_cast<sdk::CGameSceneNode *>(r->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void ReadPhysicalItemLiveSEH(void *raw, dota::Handle h,
                             dota::PhysicalItemInfoAbi &out) noexcept {
  out = {};
  out.id = h;
  __try {
    auto *pi = static_cast<sdk::C_DOTA_Item_Physical *>(raw);
    out.item_handle = pi->m_hItem().to_handle();
    out.spawn_time = pi->m_flCreateTime();
    if (auto *sn = static_cast<sdk::CGameSceneNode *>(pi->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void ReadTempTreeLiveSEH(void *raw, dota::Handle h,
                         dota::TreeInfoAbi &out) noexcept {
  out = {};
  out.id = h;
  out.tree_id = h.Index();
  out.is_alive = true;
  out.is_temp = true;
  __try {
    auto *t = static_cast<sdk::C_DOTA_TempTree *>(raw);
    if (auto *sn = static_cast<sdk::CGameSceneNode *>(t->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
    }
    if (out.pos.length_sqr() < 1e-3f) {
      out.pos = t->m_vecTreeCircleCenter();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void ReadWardLiveSEH(void *raw, dota::Handle h, bool is_sentry, float game_time,
                     dota::WardInfoAbi &out) noexcept {
  out = {};
  out.id = h;
  out.is_sentry = is_sentry;
  __try {
    auto *w = static_cast<sdk::CDOTA_NPC_Observer_Ward *>(raw);
    out.owner = w->m_hOwnerEntity().to_handle();
    out.team = static_cast<dota::Enum::TeamNum>(w->m_iTeamNum());
    out.spawn_time = w->m_flCreateTime();
    int32_t dur = w->m_iDuration();
    out.expire_time = (dur > 0 && out.spawn_time > 0.0f)
                          ? (out.spawn_time + static_cast<float>(dur))
                          : 0.0f;
    out.vision_range =
        is_sentry ? 150.0f : static_cast<float>(w->m_iDayTimeVisionRange());
    if (auto *sn = static_cast<sdk::CGameSceneNode *>(w->m_pGameSceneNode())) {
      out.pos = sn->m_vecAbsOrigin();
    }
    if (out.expire_time == 0.0f && out.spawn_time > 0.0f) {
      out.expire_time = out.spawn_time + (is_sentry ? 420.0f : 360.0f);
    }
    (void)game_time;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

void *ReadGameRulesFromProxySEH(void *raw) noexcept {
  void *gp = nullptr;
  __try {
    gp = static_cast<sdk::C_DOTAGamerulesProxy *>(raw)->m_pGameRules();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    gp = nullptr;
  }
  return gp;
}

void ReadLocalControllerInfoSEH(void *raw, bool *out_is_local, int32_t *out_pid,
                                int32_t *out_tickbase,
                                dota::Handle *out_hero) noexcept {
  *out_is_local = false;
  *out_pid = -1;
  *out_tickbase = 0;
  *out_hero = {};
  __try {
    auto *ctrl = static_cast<sdk::C_DOTAPlayerController *>(raw);
    *out_is_local = ctrl->m_bIsLocalPlayerController();
    if (const void *pid_ptr = ctrl->m_nPlayerID()) {
      std::memcpy(out_pid, pid_ptr, sizeof(*out_pid));
    }
    if (*out_is_local) {
      *out_tickbase = ctrl->m_nTickBase();
      *out_hero = ctrl->m_hAssignedHero().to_handle();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_is_local = false;
  }
}

void ReadThinkerInfoSEH(void *raw, dota::Handle h,
                        dota::ThinkerInfoAbi *out) noexcept {
  *out = {};
  out->id = h;
  out->create_time = 0.0f;
  __try {
    auto *npc = static_cast<sdk::C_DOTA_BaseNPC *>(raw);
    out->caster = npc->m_hOwnerEntity().to_handle();
    out->create_time = npc->m_flCreateTime();
    if (auto *sn =
            static_cast<sdk::CGameSceneNode *>(npc->m_pGameSceneNode())) {
      out->pos = sn->m_vecAbsOrigin();
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

float ReadSimTimeSEH(void *raw) noexcept {
  float st = 0.0f;
  __try {
    st = static_cast<sdk::C_BaseEntity *>(raw)->m_flSimulationTime();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    st = 0.0f;
  }
  return st;
}

void ReadHeroControllableSEH(void *raw, uint64_t *out_mask,
                             bool *out_is_clone) noexcept {
  *out_mask = 0;
  *out_is_clone = false;
  __try {
    auto *npc = static_cast<sdk::C_DOTA_BaseNPC *>(raw);
    *out_mask = npc->m_iIsControllableByPlayer64();
    *out_is_clone = npc->m_bIsClone();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out_mask = 0;
    *out_is_clone = false;
  }
}

uint64_t ReadNpcControllableMaskSEH(void *raw) noexcept {
  uint64_t cmask = 0;
  __try {
    cmask =
        static_cast<sdk::C_DOTA_BaseNPC *>(raw)->m_iIsControllableByPlayer64();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    cmask = 0;
  }
  return cmask;
}

// ---------------------------------------------------------------------------
// Live economy/team schema layout.
//
// Every offset is resolved from SchemaSystem by declaring-class + field name
// (same path as sdk::schema::resolve_offset / GetSchemaClassSize); nothing is
// baked. The base class of each chain used here sits at offset 0 (the vendored
// internal-sdk headers and FillHeroInfoFromRawSEH already rely on that), so a
// field declared on C_BaseEntity/C_Team resolves correctly against a
// C_DOTATeam instance.
//
// `resolved` latches only once the PlayerResource vector resolves, i.e. the
// schema system answered. A negative offset means "field absent in this build"
// and every reader reports it instead of substituting a zero.
// ---------------------------------------------------------------------------

// Buyback cooldown is a fixed game rule with no replicated field; named here
// instead of an inline literal in the reader.
constexpr float kBuybackCooldownSec = 480.0f;

struct EconSchemaLayout {
  bool resolved = false;

  // Containers (embedded network vectors).
  int32_t pr_team_data = -1;   // C_DOTA_PlayerResource::m_vecPlayerTeamData
  int32_t pr_player_data = -1; // C_DOTA_PlayerResource::m_vecPlayerData
  int32_t dns_data_team = -1;  // C_DOTA_DataNonSpectator::m_vecDataTeam

  // Element sizes, from the declared schema class.
  int32_t ptd_size = 0; // PlayerResourcePlayerTeamData_t
  int32_t pd_size = 0;  // PlayerResourcePlayerData_t
  int32_t dtp_size = 0; // DataTeamPlayer_t

  // PlayerResourcePlayerTeamData_t
  int32_t ptd_selected_hero = -1;
  int32_t ptd_kills = -1;
  int32_t ptd_deaths = -1;
  int32_t ptd_assists = -1;
  int32_t ptd_level = -1;
  int32_t ptd_streak = -1;
  int32_t ptd_respawn_seconds = -1;
  int32_t ptd_custom_buyback = -1;
  int32_t ptd_last_buyback = -1;

  // PlayerResourcePlayerData_t
  int32_t pd_valid = -1;
  int32_t pd_steamid = -1;
  int32_t pd_team = -1;
  int32_t pd_is_bot = -1;

  // DataTeamPlayer_t
  int32_t dtp_steamid = -1;
  int32_t dtp_reliable_gold = -1;
  int32_t dtp_unreliable_gold = -1;
  int32_t dtp_net_worth = -1;
  int32_t dtp_last_hits = -1;
  int32_t dtp_denies = -1;
  int32_t dtp_earned_gold = -1;
  int32_t dtp_earned_xp = -1;
  int32_t dtp_hero_damage = -1;
  int32_t dtp_tower_damage = -1;

  // C_Team / C_DOTATeam / C_BaseEntity
  int32_t team_score = -1;          // C_Team::m_iScore
  int32_t team_hero_kills = -1;     // C_DOTATeam::m_iHeroKills
  int32_t team_tower_kills = -1;    // C_DOTATeam::m_iTowerKills
  int32_t team_barracks_kills = -1; // C_DOTATeam::m_iBarracksKills
  int32_t team_num = -1;            // C_BaseEntity::m_iTeamNum
  int32_t team_name = -1;           // C_Team::m_szTeamname (char[129])
};

EconSchemaLayout g_EconLayout;
std::atomic<bool> g_EconLayoutReady{false};
std::mutex g_EconLayoutMtx;

const EconSchemaLayout &EnsureEconSchemaLayout() {
  if (g_EconLayoutReady.load(std::memory_order_acquire))
    return g_EconLayout;
  std::lock_guard<std::mutex> lock(g_EconLayoutMtx);
  if (g_EconLayoutReady.load(std::memory_order_relaxed))
    return g_EconLayout;

  EconSchemaLayout L{};
  auto off = [](const char *cls, const char *field) {
    return sdk::schema::resolve_offset("client.dll", cls, field);
  };

  L.pr_team_data = off("C_DOTA_PlayerResource", "m_vecPlayerTeamData");
  L.pr_player_data = off("C_DOTA_PlayerResource", "m_vecPlayerData");
  L.dns_data_team = off("C_DOTA_DataNonSpectator", "m_vecDataTeam");

  L.ptd_size =
      GetSchemaClassSize("client.dll", "PlayerResourcePlayerTeamData_t");
  L.pd_size = GetSchemaClassSize("client.dll", "PlayerResourcePlayerData_t");
  L.dtp_size = GetSchemaClassSize("client.dll", "DataTeamPlayer_t");

  L.ptd_selected_hero =
      off("PlayerResourcePlayerTeamData_t", "m_hSelectedHero");
  L.ptd_kills = off("PlayerResourcePlayerTeamData_t", "m_iKills");
  L.ptd_deaths = off("PlayerResourcePlayerTeamData_t", "m_iDeaths");
  L.ptd_assists = off("PlayerResourcePlayerTeamData_t", "m_iAssists");
  L.ptd_level = off("PlayerResourcePlayerTeamData_t", "m_iLevel");
  L.ptd_streak = off("PlayerResourcePlayerTeamData_t", "m_iStreak");
  L.ptd_respawn_seconds =
      off("PlayerResourcePlayerTeamData_t", "m_iRespawnSeconds");
  L.ptd_custom_buyback =
      off("PlayerResourcePlayerTeamData_t", "m_iCustomBuybackCost");
  L.ptd_last_buyback =
      off("PlayerResourcePlayerTeamData_t", "m_flLastBuybackTime");

  L.pd_valid = off("PlayerResourcePlayerData_t", "m_bIsValid");
  L.pd_steamid = off("PlayerResourcePlayerData_t", "m_iPlayerSteamID");
  L.pd_team = off("PlayerResourcePlayerData_t", "m_iPlayerTeam");
  L.pd_is_bot = off("PlayerResourcePlayerData_t", "m_bIsBot");

  L.dtp_steamid = off("DataTeamPlayer_t", "m_iPlayerSteamID");
  L.dtp_reliable_gold = off("DataTeamPlayer_t", "m_iReliableGold");
  L.dtp_unreliable_gold = off("DataTeamPlayer_t", "m_iUnreliableGold");
  L.dtp_net_worth = off("DataTeamPlayer_t", "m_iNetWorth");
  L.dtp_last_hits = off("DataTeamPlayer_t", "m_iLastHitCount");
  L.dtp_denies = off("DataTeamPlayer_t", "m_iDenyCount");
  L.dtp_earned_gold = off("DataTeamPlayer_t", "m_iTotalEarnedGold");
  L.dtp_earned_xp = off("DataTeamPlayer_t", "m_iTotalEarnedXP");
  L.dtp_hero_damage = off("DataTeamPlayer_t", "m_flHeroDamage");
  L.dtp_tower_damage = off("DataTeamPlayer_t", "m_flTowerDamage");

  L.team_score = off("C_Team", "m_iScore");
  L.team_hero_kills = off("C_DOTATeam", "m_iHeroKills");
  L.team_tower_kills = off("C_DOTATeam", "m_iTowerKills");
  L.team_barracks_kills = off("C_DOTATeam", "m_iBarracksKills");
  L.team_num = off("C_BaseEntity", "m_iTeamNum");
  L.team_name = off("C_Team", "m_szTeamname");

  L.resolved = L.pr_team_data > 0;
  g_EconLayout = L;
  if (L.resolved)
    g_EconLayoutReady.store(true, std::memory_order_release);
  return g_EconLayout;
}

// Reads a field at a resolved offset. Returns false (and leaves *out alone)
// when the offset never resolved in this build.
bool ReadI32At(uintptr_t base, int32_t off, int32_t *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (off < 0 || !out) {
    if (diag)
      ++diag->unresolved_schema_offsets;
    return false;
  }
  if (!sdk::schema::safe_read<int32_t>(base + static_cast<uintptr_t>(off),
                                       out)) {
    if (diag)
      ++diag->unverified_field_reads;
    return false;
  }
  return true;
}

bool ReadI32At(uintptr_t base, int32_t off, int32_t *out) noexcept {
  return ReadI32At(base, off, out, nullptr);
}

bool ReadF32At(uintptr_t base, int32_t off, float *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (off < 0 || !out) {
    if (diag)
      ++diag->unresolved_schema_offsets;
    return false;
  }
  if (!sdk::schema::safe_read<float>(base + static_cast<uintptr_t>(off), out)) {
    if (diag)
      ++diag->unverified_field_reads;
    return false;
  }
  return true;
}

bool ReadU64At(uintptr_t base, int32_t off, uint64_t *out,
               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (off < 0 || !out) {
    if (diag)
      ++diag->unresolved_schema_offsets;
    return false;
  }
  if (!sdk::schema::safe_read<uint64_t>(base + static_cast<uintptr_t>(off),
                                        out)) {
    if (diag)
      ++diag->unverified_field_reads;
    return false;
  }
  return true;
}

// One m_vecPlayerTeamData record: hero + KDA + level/streak/respawn/buyback.
// Gold, farm and net worth are NOT in this class
// (PlayerResourcePlayerTeamData_t has no such fields); they come from
// DataTeamPlayer_t below, so a record here never claims Gold/Farm/NetWorth
// validity.
bool ReadPlayerTeamDataElemSEH(uintptr_t elem, int32_t pid, float game_time,
                               const EconSchemaLayout &L,
                               dota::PlayerEconomyAbi *out,
                               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (!out)
    return false;
  *out = {};
  out->player_id = pid;

  uint32_t raw_hero = 0;
  bool hero_ok = false;
  if (L.ptd_selected_hero > 0) {
    hero_ok =
        sdk::schema::safe_read<uint32_t>(elem + L.ptd_selected_hero, &raw_hero);
    if (hero_ok) {
      out->hero = sdk::CHandle{raw_hero}.to_handle();
    } else if (diag) {
      ++diag->unverified_field_reads;
    }
  } else if (diag) {
    ++diag->unresolved_schema_offsets;
  }

  const bool kills_ok = ReadI32At(elem, L.ptd_kills, &out->kills, diag);
  const bool deaths_ok = ReadI32At(elem, L.ptd_deaths, &out->deaths, diag);
  const bool assists_ok = ReadI32At(elem, L.ptd_assists, &out->assists, diag);

  // Optional scoreboard extras: absence only clears their own field.
  ReadI32At(elem, L.ptd_level, &out->level, diag);
  ReadI32At(elem, L.ptd_streak, &out->streak, diag);
  ReadI32At(elem, L.ptd_respawn_seconds, &out->respawn_seconds, diag);

  // A non-zero custom buyback cost is the only replicated cost override; the
  // computed cost is not a schema field, so 0 means "unknown", not "free".
  int32_t custom_bb = 0;
  if (ReadI32At(elem, L.ptd_custom_buyback, &custom_bb, diag) &&
      custom_bb > 0) {
    out->buyback_cost = custom_bb;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::BuybackCost);
  }

  float last_bb = 0.0f;
  if (ReadF32At(elem, L.ptd_last_buyback, &last_bb, diag) && last_bb > 0.0f) {
    const float ready = last_bb + kBuybackCooldownSec;
    const float diff = ready - game_time;
    out->buyback_cooldown = diff > 0.0f ? diff : 0.0f;
  }

  const bool ok = kills_ok && deaths_ok && assists_ok;
  if (ok) {
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::TeamData);
  }
  (void)hero_ok;
  return ok;
}

// One m_vecDataTeam record from C_DOTA_DataNonSpectator. Overlays the gold /
// net worth / farm / earned / damage block onto `out` and sets only the valid
// bits whose reads succeeded.
bool ReadDataTeamPlayerElemSEH(uintptr_t elem, const EconSchemaLayout &L,
                               uint64_t *out_steamid,
                               dota::PlayerEconomyAbi *out,
                               dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (!out || !out_steamid)
    return false;

  int32_t reliable = 0, unreliable = 0, net_worth = 0, last_hits = 0,
          denies = 0, earned_gold = 0, earned_xp = 0;
  float hero_dmg = 0.0f, tower_dmg = 0.0f;

  const bool gold_ok =
      ReadI32At(elem, L.dtp_reliable_gold, &reliable, diag) &&
      ReadI32At(elem, L.dtp_unreliable_gold, &unreliable, diag);
  const bool nw_ok = ReadI32At(elem, L.dtp_net_worth, &net_worth, diag);
  const bool farm_ok = ReadI32At(elem, L.dtp_last_hits, &last_hits, diag) &&
                       ReadI32At(elem, L.dtp_denies, &denies, diag);
  const bool earned_ok =
      ReadI32At(elem, L.dtp_earned_gold, &earned_gold, diag) &&
      ReadI32At(elem, L.dtp_earned_xp, &earned_xp, diag);
  const bool dmg_ok = ReadF32At(elem, L.dtp_hero_damage, &hero_dmg, diag) &&
                      ReadF32At(elem, L.dtp_tower_damage, &tower_dmg, diag);

  if (gold_ok) {
    out->reliable_gold = reliable;
    out->unreliable_gold = unreliable;
    out->total_gold = reliable + unreliable;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::Gold);
  }
  if (nw_ok) {
    out->net_worth = net_worth;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::NetWorth);
  }
  if (farm_ok) {
    out->last_hits = last_hits;
    out->denies = denies;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::Farm);
  }
  if (earned_ok) {
    out->total_earned_gold = earned_gold;
    out->total_earned_xp = earned_xp;
    out->valid_mask |= static_cast<uint32_t>(dota::EconomyValid::Earned);
  }
  if (dmg_ok) {
    out->hero_damage = hero_dmg;
    out->tower_damage = tower_dmg;
  }

  return ReadU64At(elem, L.dtp_steamid, out_steamid, diag);
}

// C_DOTATeam / C_Team scoreboard. `valid` requires every numeric field to have
// resolved and been read; otherwise the numbers are cleared so a caller can
// never mistake a partial read for real data.
void ReadTeamStatsFromRawSEH(void *raw, dota::Handle h,
                             const EconSchemaLayout &L, dota::TeamStatsAbi *out,
                             dota::EconomyDiagnosticsAbi *diag) noexcept {
  if (!out)
    return;
  *out = {};
  out->team_entity = h;
  if (!raw)
    return;

  const auto base = reinterpret_cast<uintptr_t>(raw);
  int32_t score = 0, hero_kills = 0, tower_kills = 0, barracks_kills = 0;
  const bool score_ok = ReadI32At(base, L.team_score, &score, diag);
  const bool hero_ok = ReadI32At(base, L.team_hero_kills, &hero_kills, diag);
  const bool tower_ok = ReadI32At(base, L.team_tower_kills, &tower_kills, diag);
  const bool racks_ok =
      ReadI32At(base, L.team_barracks_kills, &barracks_kills, diag);

  uint8_t read_mask = 0;
  if (score_ok)
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::Score);
  if (hero_ok)
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::HeroKills);
  if (tower_ok)
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::TowerKills);
  if (racks_ok)
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::BarracksKills);

  // Team attribution: m_iTeamNum is authoritative when it names Radiant/Dire.
  // m_szTeamname is the fallback; anything else stays unattributed.
  dota::Enum::TeamNum team = dota::Enum::TeamNum::None;
  uint8_t raw_team = 0;
  if (L.team_num > 0 &&
      sdk::schema::safe_read<uint8_t>(base + L.team_num, &raw_team)) {
    switch (raw_team) {
    case static_cast<uint8_t>(dota::Enum::TeamNum::Radiant):
      team = dota::Enum::TeamNum::Radiant;
      break;
    case static_cast<uint8_t>(dota::Enum::TeamNum::Dire):
      team = dota::Enum::TeamNum::Dire;
      break;
    default:
      break;
    }
  }

  char name_buf[129]{};
  bool name_ok = false;
  if (L.team_name > 0) {
    name_ok =
        SafeCopyCStringSEH(reinterpret_cast<const char *>(base + L.team_name),
                           name_buf, sizeof(name_buf));
  }
  if (name_ok && name_buf[0] != '\0') {
    out->name_hash = dota::Hash(std::string_view(name_buf));
    read_mask |= static_cast<uint8_t>(dota::TeamStatField::Name);
    if (team == dota::Enum::TeamNum::None) {
      auto ieq = [](const char *a, const char *b) noexcept {
        for (;; ++a, ++b) {
          const unsigned char ca = static_cast<unsigned char>(*a);
          const unsigned char cb = static_cast<unsigned char>(*b);
          const unsigned char la = (ca >= 'A' && ca <= 'Z')
                                       ? static_cast<unsigned char>(ca + 32)
                                       : ca;
          const unsigned char lb = (cb >= 'A' && cb <= 'Z')
                                       ? static_cast<unsigned char>(cb + 32)
                                       : cb;
          if (la != lb)
            return false;
          if (la == '\0')
            return true;
        }
      };
      if (ieq(name_buf, "radiant"))
        team = dota::Enum::TeamNum::Radiant;
      else if (ieq(name_buf, "dire"))
        team = dota::Enum::TeamNum::Dire;
    }
  }

  out->read_mask = read_mask;
  out->team = team;
  if (team == dota::Enum::TeamNum::None)
    return; // unattributed: leave valid=false with zeroed numbers

  const bool all = score_ok && hero_ok && tower_ok && racks_ok;
  if (!all)
    return; // partial read stays invalid so the numbers are never trusted

  out->score = score;
  out->hero_kills = hero_kills;
  out->tower_kills = tower_kills;
  out->barracks_kills = barracks_kills;
  out->valid = true;
}

// Identity from a player controller. m_iszPlayerName is an inline char[128]
// (CBasePlayerController.hpp), so no symbol-table lookup or pointer chase is
// involved; m_steamID is the SteamID64 and m_bIsHLTV the spectator flag.
void ReadPlayerControllerIdentitySEH(void *raw, int32_t pid,
                                     dota::PlayerInfoAbi *out) noexcept {
  *out = {};
  out->player_id = pid;
  char name[128]{};
  bool got_name = false;
  __try {
    auto *ctrl = static_cast<sdk::CBasePlayerController *>(raw);
    if (const char *pname = ctrl->m_iszPlayerName()) {
      std::memcpy(name, pname, sizeof(name) - 1);
      got_name = name[0] != '\0';
    }
    out->xuid = ctrl->m_steamID();
    out->is_hltv = ctrl->m_bIsHLTV();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    got_name = false;
    out->xuid = 0;
    out->is_hltv = false;
  }
  if (got_name) {
    out->name_hash = dota::Hash(name);
  }
  out->has_identity = out->name_hash != 0u || out->xuid != 0u || out->is_hltv;
}

// Identity from C_DOTA_PlayerResource::m_vecPlayerData
// (PlayerResourcePlayerData_t.hpp: m_bIsValid, m_iPlayerSteamID,
// m_iPlayerTeam, m_bIsBot).
bool ReadPlayerDataIdentitySEH(uintptr_t elem, int32_t pid,
                               dota::PlayerInfoAbi *out) noexcept {
  *out = {};
  out->player_id = pid;
  bool valid = false;
  __try {
    auto *pd = reinterpret_cast<sdk::PlayerResourcePlayerData_t *>(elem);
    valid = pd->m_bIsValid();
    out->xuid = pd->m_iPlayerSteamID();
    out->is_bot = pd->m_bIsBot();
    switch (pd->m_iPlayerTeam()) {
    case static_cast<int32_t>(dota::Enum::TeamNum::Radiant):
      out->team = dota::Enum::TeamNum::Radiant;
      break;
    case static_cast<int32_t>(dota::Enum::TeamNum::Dire):
      out->team = dota::Enum::TeamNum::Dire;
      break;
    case static_cast<int32_t>(dota::Enum::TeamNum::Neutral):
      out->team = dota::Enum::TeamNum::Neutral;
      break;
    default:
      break;
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    valid = false;
  }
  out->has_identity = valid && (out->xuid != 0u || out->is_bot);
  return valid;
}

// Merges two identity sources (controller + PlayerResource) without ever
// overwriting a real value with a zero/absent one.
void MergePlayerIdentityLocked(int32_t pid,
                               const dota::PlayerInfoAbi &incoming) noexcept {
  if (pid < 0)
    return;
  dota::PlayerInfoAbi &slot = g_Runtime.player_identity[pid];
  if (slot.player_id < 0) {
    slot.player_id = pid;
    slot.userid = -1;
  }
  if (incoming.name_hash != 0u)
    slot.name_hash = incoming.name_hash;
  if (incoming.xuid != 0u)
    slot.xuid = incoming.xuid;
  if (incoming.is_bot)
    slot.is_bot = true;
  if (incoming.is_hltv)
    slot.is_hltv = true;
  if (incoming.team != dota::Enum::TeamNum::None)
    slot.team = incoming.team;
  slot.has_identity = slot.has_identity || incoming.has_identity ||
                      slot.name_hash != 0u || slot.xuid != 0u || slot.is_bot ||
                      slot.is_hltv;
}

// Bounded live class census. The identity walk already resolves a schema
// class info per live entity; the census only reuses that result, so there is
// no per-frame string-table sweep and no extra 100 MB scan. Class-name
// hashing happens once per class because EnsureDynamicClassMetaLocked caches
// by CSchemaClassInfo*.
constexpr size_t kCensusMaxClasses = 1024;
constexpr uint8_t kCensusSamplesPerClass = 4;
constexpr uint32_t kCensusDropped = 0xFFFFFFFFu;

void RecordCensusClassLocked(dota::Hash32 class_hash, dota::Handle h) {
  if (class_hash == 0)
    return;
  auto &census = g_Runtime.class_census;
  auto &index = g_Runtime.class_census_index;
  auto it = index.find(class_hash);
  if (it != index.end()) {
    const uint32_t idx = it->second;
    if (idx == kCensusDropped)
      return;
    dota::ClassCensusEntryAbi &row = census[idx];
    ++row.count;
    if (row.sample_count < kCensusSamplesPerClass)
      row.samples[row.sample_count++] = h;
    return;
  }
  ++g_Runtime.census.distinct_classes;
  if (census.size() >= kCensusMaxClasses) {
    index.emplace(class_hash, kCensusDropped);
    ++g_Runtime.census.dropped_classes;
    return;
  }
  dota::ClassCensusEntryAbi row{};
  row.class_hash = class_hash;
  row.count = 1;
  row.sample_count = 1;
  row.samples[0] = h;
  census.push_back(row);
  index.emplace(class_hash, static_cast<uint32_t>(census.size() - 1));
}

void ScanLiveEntityChunksLocked(uintptr_t client_base) {
  uintptr_t ges_addr = globals::client::resolve_dwGameEntitySystem();
  uintptr_t ent_sys = 0;
  uint32_t chunk_disp = patterns::client::resolve_entity_chunk_disp();
  uint32_t stride = patterns::client::resolve_entity_identity_stride();
  uint32_t hdisp = patterns::client::resolve_entity_handle_disp();

  dota::Hash32 hHero = dota::Hash("C_DOTA_BaseNPC_Hero");
  dota::Hash32 hCreep = dota::Hash("C_DOTA_BaseNPC_Creep");
  dota::Hash32 hTower = dota::Hash("C_DOTA_BaseNPC_Tower");
  dota::Hash32 hBuilding = dota::Hash("C_DOTA_BaseNPC_Building");
  dota::Hash32 hCourier = dota::Hash("C_DOTA_Unit_Courier");
  dota::Hash32 hObsWard = dota::Hash("CDOTA_NPC_Observer_Ward");
  dota::Hash32 hSentryWard = dota::Hash("CDOTA_NPC_Observer_Ward_TrueSight");
  dota::Hash32 hRune = dota::Hash("C_DOTA_Item_Rune");
  dota::Hash32 hPhysItem = dota::Hash("C_DOTA_Item_Physical");
  dota::Hash32 hTempTree = dota::Hash("C_DOTA_TempTree");
  dota::Hash32 hGameRulesPrx = dota::Hash("C_DOTAGamerulesProxy");
  dota::Hash32 hPlayerRes = dota::Hash("C_DOTA_PlayerResource");
  dota::Hash32 hPlayerCtrl = dota::Hash("C_DOTAPlayerController");
  dota::Hash32 hNpcAdditive = dota::Hash("C_DOTA_BaseNPC_Additive");
  dota::Hash32 hDotaTeam = dota::Hash("C_DOTATeam");
  dota::Hash32 hDataNonSpectator = dota::Hash("C_DOTA_DataNonSpectator");

  if (chunk_disp == 0 || stride == 0 || hdisp == 0)
    WarnEntityPatternsUnresolvedOnce();

  if (ges_addr && sdk::schema::safe_read<uintptr_t>(ges_addr, &ent_sys) &&
      ent_sys && chunk_disp != 0 && stride != 0 && hdisp != 0) {
    for (uint32_t chunk = 0; chunk < 64u; ++chunk) {
      uintptr_t chunk_ptr = 0;
      if (!sdk::schema::safe_read<uintptr_t>(
              ent_sys + chunk_disp + sizeof(uintptr_t) * chunk, &chunk_ptr) ||
          !chunk_ptr) {
        continue;
      }
      for (uint32_t slot = 0; slot < 512u; ++slot) {
        uintptr_t identity = chunk_ptr + static_cast<uintptr_t>(stride) * slot;
        uintptr_t ent_ptr = 0;
        if (!sdk::schema::safe_read<uintptr_t>(identity, &ent_ptr) || !ent_ptr)
          continue;

        uint32_t raw_ehandle = 0xFFFFFFFFu;
        if (!sdk::schema::safe_read<uint32_t>(identity + hdisp, &raw_ehandle))
          continue;
        sdk::CHandle ch{raw_ehandle};
        if (!ch.is_valid())
          continue;

        dota::Handle h = ch.to_handle();
        void *raw = reinterpret_cast<void *>(ent_ptr);
        g_Runtime.all_live_entities.push_back(h);

        const void *ci = GetEntityClassInfoSEH(raw);
        if (!ci) {
          ++g_Runtime.census.unclassified_entities;
          continue;
        }
        g_Runtime.live_class_infos[h.raw] = ci;

        const DynamicClassMeta *cm = nullptr;
        {
          std::lock_guard<std::mutex> slock(g_DynSchemaMtx);
          if (g_DynClassCache.find(ci) != g_DynClassCache.end())
            ++g_Runtime.census.class_cache_hits;
          else
            ++g_Runtime.census.class_cache_misses;
          cm = EnsureDynamicClassMetaLocked(ci);
        }
        if (!cm) {
          ++g_Runtime.census.unclassified_entities;
          continue;
        }

        RecordCensusClassLocked(cm->name_hash, h);

        if (cm->ancestor_hashes.count(hGameRulesPrx)) {
          g_Runtime.gamerules_handle = h;
          void *gp = ReadGameRulesFromProxySEH(raw);
          if (gp)
            g_Runtime.gamerules_ptr = gp;
        } else if (cm->ancestor_hashes.count(hPlayerRes)) {
          g_Runtime.player_resource_handle = h;
          g_Runtime.player_resource_ptr = raw;
        } else if (cm->ancestor_hashes.count(hDataNonSpectator)) {
          g_Runtime.data_non_spectator_handle = h;
          g_Runtime.data_non_spectator_ptr = raw;
        } else if (cm->ancestor_hashes.count(hDotaTeam)) {
          const EconSchemaLayout &L = EnsureEconSchemaLayout();
          dota::TeamStatsAbi ts{};
          ReadTeamStatsFromRawSEH(raw, h, L, &ts, &g_Runtime.econ_diag);
          ++g_Runtime.econ_diag.team_entities;
          if (ts.team == dota::Enum::TeamNum::None) {
            // Unattributed team entity (no Radiant/Dire m_iTeamNum and no
            // recognisable m_szTeamname): counted, never published.
            ++g_Runtime.econ_diag.team_entities_unverified;
          } else {
            const size_t tidx = static_cast<size_t>(ts.team);
            if (tidx < g_Runtime.team_handles.size())
              g_Runtime.team_handles[tidx] = h;
            ++g_Runtime.econ_diag.team_entities_attributed;
            g_Runtime.team_stats.push_back(ts);
          }
        } else if (cm->ancestor_hashes.count(hPlayerCtrl)) {
          bool is_local = false;
          int32_t pid = -1;
          int32_t tb = 0;
          dota::Handle assigned_hero{};
          ReadLocalControllerInfoSEH(raw, &is_local, &pid, &tb, &assigned_hero);
          if (pid >= 0) {
            dota::PlayerInfoAbi ident{};
            ReadPlayerControllerIdentitySEH(raw, pid, &ident);
            if (ident.has_identity)
              MergePlayerIdentityLocked(pid, ident);
          }
          if (is_local) {
            if (tb > 0)
              g_Runtime.game_time = static_cast<float>(tb) / 30.0f;
            if (!g_Runtime.local_hero.IsValid() && assigned_hero.IsValid()) {
              g_Runtime.local_hero = assigned_hero;
            }
            g_Runtime.local_controller_handle = h;
            if (pid >= 0)
              g_Runtime.local_player_id = pid;
          }
        } else if (cm->ancestor_hashes.count(hHero)) {
          g_Runtime.all_heroes.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hCourier)) {
          g_Runtime.all_couriers.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hObsWard)) {
          dota::WardInfoAbi w{};
          ReadWardLiveSEH(raw, h, cm->ancestor_hashes.count(hSentryWard) != 0,
                          g_Runtime.game_time, w);
          g_Runtime.wards.push_back(w);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hTower)) {
          g_Runtime.all_towers.push_back(h);
          g_Runtime.all_buildings.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hBuilding)) {
          g_Runtime.all_buildings.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hCreep)) {
          g_Runtime.all_creeps.push_back(h);
          GetOrBuildUnitBundle(h);
        } else if (cm->ancestor_hashes.count(hRune)) {
          dota::RuneInfoAbi r{};
          ReadRuneLiveSEH(raw, h, r);
          g_Runtime.runes.push_back(r);
        } else if (cm->ancestor_hashes.count(hPhysItem)) {
          dota::PhysicalItemInfoAbi pi{};
          ReadPhysicalItemLiveSEH(raw, h, pi);
          if (pi.item_handle.IsValid()) {
            if (void *iraw = ResolveEntityFromHandleRaw(pi.item_handle)) {
              std::string iname =
                  ReadEntityDesignerNameLive(iraw, stride, hdisp);
              if (!iname.empty())
                pi.item_id_hash = dota::Hash(iname);
            }
          }
          g_Runtime.physical_items.push_back(pi);
        } else if (cm->ancestor_hashes.count(hTempTree)) {
          dota::TreeInfoAbi t{};
          ReadTempTreeLiveSEH(raw, h, t);
          g_Runtime.trees.push_back(t);
        } else if (cm->ancestor_hashes.count(hNpcAdditive)) {
          std::string dname = ReadEntityDesignerNameLive(raw, stride, hdisp);
          if (dname == "npc_dota_thinker") {
            dota::ThinkerInfoAbi th{};
            ReadThinkerInfoSEH(raw, h, &th);
            g_Runtime.thinkers.push_back(th);
          }
        }
      }
    }
  }

  // Fallback dwLocalPlayerPawn
  uintptr_t local_pawn_ptr = globals::client::resolve_dwLocalPlayerPawn();
  uintptr_t local_pawn = 0;
  if (local_pawn_ptr &&
      sdk::schema::safe_read<uintptr_t>(local_pawn_ptr, &local_pawn) &&
      local_pawn) {
    dota::Handle lh =
        HandleFromRawPtrInternal(reinterpret_cast<const void *>(local_pawn));
    if (lh.IsValid())
      g_Runtime.local_hero = lh;
  }

  // Fallback dwGameRules
  if (!g_Runtime.gamerules_ptr) {
    if (uintptr_t gr_addr = globals::client::resolve_dwGameRules()) {
      uintptr_t gr = 0;
      if (sdk::schema::safe_read<uintptr_t>(gr_addr, &gr) && gr) {
        g_Runtime.gamerules_ptr = reinterpret_cast<void *>(gr);
      }
    }
  }

  if (g_Runtime.local_hero.IsValid()) {
    GetOrBuildUnitBundle(g_Runtime.local_hero);
    if (g_Runtime.game_time <= 0.0f) {
      if (void *lraw = ResolveEntityFromHandleRaw(g_Runtime.local_hero)) {
        float st = ReadSimTimeSEH(lraw);
        if (st > 0.0f)
          g_Runtime.game_time = st;
      }
    }
    g_Runtime.controlled_units.push_back(g_Runtime.local_hero);
    if (g_Runtime.local_player_id < 0) {
      if (auto it = g_Runtime.unit_cache.find(g_Runtime.local_hero.raw);
          it != g_Runtime.unit_cache.end()) {
        g_Runtime.local_player_id = it->second.player_id;
      }
    }
  }

  // Controllable hero clones/couriers
  if (g_Runtime.local_player_id >= 0) {
    uint64_t pmask = 1ULL << static_cast<uint32_t>(g_Runtime.local_player_id);
    for (dota::Handle h : g_Runtime.all_heroes) {
      if (h == g_Runtime.local_hero)
        continue;
      if (void *raw = ResolveEntityFromHandleRaw(h)) {
        uint64_t cmask = 0;
        bool is_clone = false;
        ReadHeroControllableSEH(raw, &cmask, &is_clone);
        if ((cmask & pmask) != 0) {
          g_Runtime.controlled_units.push_back(h);
          if (is_clone && !g_Runtime.tempest_double.IsValid()) {
            g_Runtime.tempest_double = h;
          }
        }
      }
    }
    for (dota::Handle h : g_Runtime.all_couriers) {
      if (void *raw = ResolveEntityFromHandleRaw(h)) {
        uint64_t cmask = ReadNpcControllableMaskSEH(raw);
        if ((cmask & pmask) != 0) {
          g_Runtime.controlled_units.push_back(h);
        }
      }
    }
  }

  // GameRules sync
  if (g_Runtime.gamerules_ptr) {
    float gstart = 0.0f, pstart = 0.0f;
    ReadGameRulesStateLiveSEH(
        g_Runtime.gamerules_ptr, &g_Runtime.game_state, &g_Runtime.is_daytime,
        &g_Runtime.is_nightstalker_night, &g_Runtime.time_of_day, &gstart,
        &pstart, g_Runtime.glyph_cd.data(), g_Runtime.scan_cd.data(),
        g_Runtime.scan_charges.data(), 15);
    if (gstart > 0.0f && g_Runtime.game_time >= gstart) {
      g_Runtime.dota_time = g_Runtime.game_time - gstart;
    }
  }

  // PlayerResource economy sync (schema names only; the layout was resolved
  // once from SchemaSystem). Records come from m_vecPlayerTeamData; gold, net
  // worth, farm and earned totals come from C_DOTA_DataNonSpectator's
  // m_vecDataTeam joined by SteamID64, because PlayerResourcePlayerTeamData_t
  // has no gold fields at all.
  g_Runtime.census.live_entities =
      static_cast<uint32_t>(g_Runtime.all_live_entities.size());

  const EconSchemaLayout &econ_layout = EnsureEconSchemaLayout();
  if (g_Runtime.player_resource_ptr) {
    // Player identity sync first: m_vecPlayerData carries the SteamID64 used
    // to join DataTeamPlayer_t to a player slot.
    if (econ_layout.pr_player_data > 0 && econ_layout.pd_size > 0) {
      int32_t sz = 0;
      uintptr_t data = 0;
      uintptr_t blob =
          reinterpret_cast<uintptr_t>(g_Runtime.player_resource_ptr) +
          static_cast<uintptr_t>(econ_layout.pr_player_data);
      if (ReadEmbeddedNetworkVarVectorSEH(blob, client_base, &sz, &data) &&
          data && sz > 0 && sz <= 64) {
        for (int32_t pid = 0; pid < sz; ++pid) {
          uintptr_t elem = data + static_cast<size_t>(pid) *
                                      static_cast<size_t>(econ_layout.pd_size);
          dota::PlayerInfoAbi ident{};
          if (ReadPlayerDataIdentitySEH(elem, pid, &ident))
            MergePlayerIdentityLocked(pid, ident);
          ++g_Runtime.econ_diag.player_data_records;
        }
      }
    }

    if (econ_layout.pr_team_data > 0 && econ_layout.ptd_size > 0) {
      int32_t sz = 0;
      uintptr_t data = 0;
      uintptr_t blob =
          reinterpret_cast<uintptr_t>(g_Runtime.player_resource_ptr) +
          static_cast<uintptr_t>(econ_layout.pr_team_data);
      if (ReadEmbeddedNetworkVarVectorSEH(blob, client_base, &sz, &data) &&
          data && sz > 0 && sz <= 64) {
        for (int32_t pid = 0; pid < sz; ++pid) {
          uintptr_t elem = data + static_cast<size_t>(pid) *
                                      static_cast<size_t>(econ_layout.ptd_size);
          dota::PlayerEconomyAbi econ{};
          if (!ReadPlayerTeamDataElemSEH(elem, pid, g_Runtime.game_time,
                                         econ_layout, &econ,
                                         &g_Runtime.econ_diag))
            continue;
          ++g_Runtime.econ_diag.player_team_data_records;
          if (auto uit = g_Runtime.unit_cache.find(econ.hero.raw);
              uit != g_Runtime.unit_cache.end()) {
            econ.team = uit->second.info.team;
          }
          if (econ.team == dota::Enum::TeamNum::None) {
            if (auto iit = g_Runtime.player_identity.find(pid);
                iit != g_Runtime.player_identity.end()) {
              econ.team = iit->second.team;
            }
          }
          g_Runtime.economies.push_back(econ);
        }
      }
    }
  }

  // Gold/farm block from C_DOTA_DataNonSpectator::m_vecDataTeam. The element ->
  // player mapping is NOT documented for this build; the only data-driven join
  // available is DataTeamPlayer_t::m_iPlayerSteamID against
  // PlayerResourcePlayerData_t::m_iPlayerSteamID. Elements that cannot be
  // joined are counted and dropped, never assigned to a guessed slot.
  if (g_Runtime.data_non_spectator_ptr && econ_layout.dns_data_team > 0 &&
      econ_layout.dtp_size > 0 && !g_Runtime.economies.empty()) {
    std::unordered_map<uint64_t, int32_t> steamid_to_pid;
    for (const auto &[pid, ident] : g_Runtime.player_identity) {
      if (ident.xuid != 0u)
        steamid_to_pid.emplace(ident.xuid, pid);
    }

    int32_t sz = 0;
    uintptr_t data = 0;
    uintptr_t blob =
        reinterpret_cast<uintptr_t>(g_Runtime.data_non_spectator_ptr) +
        static_cast<uintptr_t>(econ_layout.dns_data_team);
    if (!steamid_to_pid.empty() &&
        ReadEmbeddedNetworkVarVectorSEH(blob, client_base, &sz, &data) &&
        data && sz > 0 && sz <= 64) {
      for (int32_t i = 0; i < sz; ++i) {
        uintptr_t elem = data + static_cast<size_t>(i) *
                                    static_cast<size_t>(econ_layout.dtp_size);
        ++g_Runtime.econ_diag.data_team_records;

        uint64_t steamid = 0;
        dota::PlayerEconomyAbi overlay{};
        const bool steamid_ok = ReadDataTeamPlayerElemSEH(
            elem, econ_layout, &steamid, &overlay, &g_Runtime.econ_diag);
        auto sit =
            steamid_ok ? steamid_to_pid.find(steamid) : steamid_to_pid.end();
        if (sit == steamid_to_pid.end()) {
          if (!steamid_ok || steamid == 0u)
            ++g_Runtime.econ_diag.data_team_steamid_missing;
          else
            ++g_Runtime.econ_diag.data_team_unjoined;
          continue;
        }
        ++g_Runtime.econ_diag.data_team_joined;

        // Overlay onto the matching PlayerResource record. Only bits the
        // reader set are copied, so a partially resolved source can never
        // clear a value that did resolve.
        for (auto &econ : g_Runtime.economies) {
          if (econ.player_id != sit->second)
            continue;
          const uint32_t bits = overlay.valid_mask;
          if (dota::HasEconomyValid(bits, dota::EconomyValid::Gold)) {
            econ.reliable_gold = overlay.reliable_gold;
            econ.unreliable_gold = overlay.unreliable_gold;
            econ.total_gold = overlay.total_gold;
          }
          if (dota::HasEconomyValid(bits, dota::EconomyValid::NetWorth))
            econ.net_worth = overlay.net_worth;
          if (dota::HasEconomyValid(bits, dota::EconomyValid::Farm)) {
            econ.last_hits = overlay.last_hits;
            econ.denies = overlay.denies;
          }
          if (dota::HasEconomyValid(bits, dota::EconomyValid::Earned)) {
            econ.total_earned_gold = overlay.total_earned_gold;
            econ.total_earned_xp = overlay.total_earned_xp;
          }
          econ.hero_damage = overlay.hero_damage;
          econ.tower_damage = overlay.tower_damage;
          econ.valid_mask |= bits;
          break;
        }
      }
    }
  }

  // Derived values run last, once per economy record: GPM/XPM need DOTATime,
  // buyback readiness needs both the cost and the elapsed cooldown.
  for (auto &econ : g_Runtime.economies) {
    if (dota::HasEconomyValid(econ.valid_mask, dota::EconomyValid::Earned) &&
        g_Runtime.dota_time > 0.0f) {
      const float minutes = g_Runtime.dota_time / 60.0f;
      if (minutes > 0.0f) {
        econ.gpm = static_cast<float>(econ.total_earned_gold) / minutes;
        econ.xpm = static_cast<float>(econ.total_earned_xp) / minutes;
        econ.valid_mask |= static_cast<uint32_t>(dota::EconomyValid::GpmXpm);
      }
    }
    if (dota::HasEconomyValid(econ.valid_mask,
                              dota::EconomyValid::BuybackCost) &&
        dota::HasEconomyValid(econ.valid_mask, dota::EconomyValid::Gold) &&
        econ.buyback_cooldown <= 0.0f && econ.total_gold >= econ.buyback_cost) {
      econ.can_buyback = true;
      econ.valid_mask |=
          static_cast<uint32_t>(dota::EconomyValid::BuybackReady);
    }
  }

  std::sort(
      g_Runtime.economies.begin(), g_Runtime.economies.end(),
      [](const dota::PlayerEconomyAbi &a, const dota::PlayerEconomyAbi &b) {
        return a.player_id < b.player_id;
      });
  g_Runtime.econ_diag.economy_records =
      static_cast<uint32_t>(g_Runtime.economies.size());
}

void UpdateFoWAwarenessLocked() {
  const float now_t = g_Runtime.game_time;
  for (dota::Handle h : g_Runtime.all_heroes) {
    auto uit = g_Runtime.unit_cache.find(h.raw);
    if (uit == g_Runtime.unit_cache.end())
      continue;
    const CachedUnitBundle &b = uit->second;
    const dota::HeroInfo &info = b.info;

    if (!info.is_dormant) {
      auto &ls = g_Runtime.last_seen_heroes[h.raw];
      dota::Vec3 vel{};
      if (ls.is_valid && !ls.is_in_fow) {
        float dt = now_t - ls.last_seen_game_time;
        if (dt > 1e-4f) {
          vel = (info.pos - ls.last_pos) * (1.0f / dt);
        } else {
          vel = ls.last_velocity;
        }
      }
      ls.hero = h;
      ls.last_pos = info.pos;
      ls.last_velocity = vel;
      ls.last_seen_game_time = now_t;
      ls.fow_duration = 0.0f;
      ls.max_reach_radius = 0.0f;
      ls.last_hp = info.hp;
      ls.last_mana = info.mana;
      ls.is_in_fow = false;
      ls.is_valid = true;
      if (info.move_speed > 0.0f) {
        g_Runtime.last_known_hero_speed[h.raw] = info.move_speed;
      }

      for (const auto &act : b.actions) {
        if (act.cd_rem > 0.0f) {
          g_Runtime.ability_cd_end_time[act.id.raw] = now_t + act.cd_rem;
        } else {
          g_Runtime.ability_cd_end_time.erase(act.id.raw);
        }
      }
    } else {
      auto ls_it = g_Runtime.last_seen_heroes.find(h.raw);
      if (ls_it != g_Runtime.last_seen_heroes.end() && ls_it->second.is_valid) {
        auto &ls = ls_it->second;
        ls.is_in_fow = true;
        ls.fow_duration = (std::max)(0.0f, now_t - ls.last_seen_game_time);
        float spd = info.move_speed;
        if (spd <= 0.0f) {
          if (auto sit = g_Runtime.last_known_hero_speed.find(h.raw);
              sit != g_Runtime.last_known_hero_speed.end()) {
            spd = sit->second;
          }
        }
        spd = (std::max)(spd, 300.0f);
        ls.max_reach_radius = ls.fow_duration * spd;
      }
    }
  }
}

} // namespace

// Lock-free replica of host_impl::HealthPred_IncomingDamage scoped for
// BeginTick, where g_Runtime.mtx (+ g_Mock.mtx in mock mode) is already held:
// reads only g_Runtime (caller must hold g_Runtime.mtx) and never touches
// Schema/Data/mock maps, so it cannot double-lock the non-recursive
// g_Mock.mtx (that double-lock threw across the ABI boundary). Scope is
// deliberately attack-only (right-click focus fire): attack-projectile damage
// uses the 55.0 fallback (no m_iDamageMin schema read) and ability
// projectiles contribute 0 (no Data_EvalAbilitySpecial, which locks
// g_Mock.mtx). Live-engine parity for ability nukes is UNVERIFIED.
float ComputeMonitorIncomingLocked(dota::Handle target, float now) {
  if (!target.IsValid())
    return 0.0f;
  auto tit = g_Runtime.unit_cache.find(target.raw);
  if (tit == g_Runtime.unit_cache.end() || !tit->second.info.is_alive)
    return 0.0f;
  const float armor = tit->second.info.armor;
  const float phys_mult =
      (std::max)(0.05f,
                 1.0f - (0.06f * armor) / (1.0f + 0.06f * std::fabs(armor)));
  float total = 0.0f;
  for (const auto &atk : g_Runtime.attacks) {
    if (atk.target != target)
      continue;
    const float rem = atk.impact_time - now;
    if (rem >= 0.0f && rem <= 1.0f) {
      const float raw_dmg = atk.damage > 0.0f ? atk.damage : 50.0f;
      total += raw_dmg * phys_mult;
    }
  }
  for (const auto &proj : g_Runtime.tracking_projectiles) {
    if (proj.target != target || !proj.is_attack)
      continue;
    const float dist = proj.pos.Dist2D(tit->second.info.pos);
    const float rem = (proj.speed > 1.0f) ? (dist / proj.speed) : 0.0f;
    if (rem <= 1.0f)
      total += 55.0f * phys_mult;
  }
  return (std::max)(0.0f, total);
}

// ==================== SchemaBridge ====================

void SchemaBridge::Initialize() {
  std::lock_guard<std::mutex> lock(g_ServiceMtx);
  g_Services[dota::IOrderService::ID] = &g_DefaultOrderService;
  g_Services[dota::ITinkerBrainService::ID] = &g_DefaultTinkerService;
}

void SchemaBridge::Shutdown() {
  const bool in_detach = g_InDllDetach.load(std::memory_order_acquire);
  const bool terminating =
      g_HostProcessTerminating.load(std::memory_order_acquire);
  g_JobSystem.Shutdown(in_detach, terminating);
  if (terminating) {
    return;
  }

  {
    std::lock_guard<std::recursive_mutex> lock(g_Runtime.mtx);
    g_Runtime.unit_cache.clear();
    g_Runtime.action_cache.clear();
    g_Runtime.buff_cache.clear();
    g_Runtime.all_heroes.clear();
    g_Runtime.all_creeps.clear();
    g_Runtime.all_towers.clear();
    g_Runtime.all_buildings.clear();
    g_Runtime.all_couriers.clear();
    g_Runtime.all_live_entities.clear();
    g_Runtime.controlled_units.clear();
    g_Runtime.trees.clear();
    g_Runtime.runes.clear();
    g_Runtime.physical_items.clear();
    g_Runtime.thinkers.clear();
    g_Runtime.wards.clear();
    g_Runtime.tracking_projectiles.clear();
    g_Runtime.linear_projectiles.clear();
    g_Runtime.attacks.clear();
    g_Runtime.economies.clear();
    g_Runtime.player_identity.clear();
    g_Runtime.team_stats.clear();
    g_Runtime.team_handles.fill({});
    g_Runtime.data_non_spectator_handle = {};
    g_Runtime.data_non_spectator_ptr = nullptr;
    g_Runtime.class_census.clear();
    g_Runtime.class_census_index.clear();
    g_Runtime.census = {};
    g_Runtime.econ_diag = {};
    g_Runtime.last_seen_heroes.clear();
    g_Runtime.last_known_hero_speed.clear();
    g_Runtime.ability_cd_end_time.clear();
    g_Runtime.focusfire_sigs.clear();
    g_Runtime.fow_camp_last_fire.clear();
  }
  {
    std::lock_guard<std::mutex> mlock(g_MenuMtx);
    g_MenuWidgets.clear();
    g_MenuSearch.clear();
    g_MenuPathIndex.clear();
    g_ConfigProfiles.clear();
  }
  g_RenderTelemetry.Reset();
  ClearAllHotState();
}

void SchemaBridge::BeginTick(uint32_t tick_count, float frame_dt) {
  // Lazy engine interface resolution: the only production trigger. Never in
  // DllMain, so a missing module / faulting CreateInterface cannot break
  // attach; failures are retried with a coarse tick backoff.
  host::engine::EngineInterfaces::Get().ResolveAllPending(tick_count);

  {
    std::lock_guard<std::mutex> mlock(g_MenuMtx);
    for (auto &[id, w] : g_MenuWidgets) {
      if (w.kind == 4 && w.vk > 0) {
        bool down =
            g_Mock.enabled
                ? (g_Mock.input.keys_down.count(static_cast<uint32_t>(w.vk)) &&
                   g_Mock.input.keys_down.at(static_cast<uint32_t>(w.vk)))
                : ((GetAsyncKeyState(w.vk) & 0x8000) != 0);
        if (w.key_mode == 0) {
          w.bval = down;
        } else {
          if (down && !w.prev_key_down)
            w.toggle_state = !w.toggle_state;
          w.bval = w.toggle_state;
        }
        w.prev_key_down = down;
      }
    }
  }

  std::vector<dota::Handle> ev_created_ents;
  std::vector<dota::Handle> ev_destroyed_ents;
  std::vector<dota::ModifierEventPayload> ev_created_mods;
  std::vector<dota::ModifierEventPayload> ev_destroyed_mods;
  std::vector<dota::GameStateChangeAbi> ev_state_changes;
  std::vector<dota::TrackingProjectileAbi> ev_tracking_projs;
  std::vector<dota::AttackEventAbi> ev_attacks;
  std::vector<dota::Handle> ev_spawned;
  std::vector<dota::Handle> ev_dying;
  std::vector<dota::DormantEvent> ev_dormant;
  std::vector<dota::Handle> ev_inventory;
  std::vector<dota::ModifierEventPayload> ev_mod_upd;
  float ev_dt = 0.0f;
  std::vector<dota::RoshanStatusAbi> ev_roshan;
  std::vector<dota::TeleportInfoAbi> ev_tp_started;
  std::vector<dota::TeleportInfoAbi> ev_tp_ended;
  std::vector<dota::LinearProjectileEventAbi> ev_lin_create;
  std::vector<uint32_t> ev_lin_destroy;
  std::vector<dota::EntityKilledEventAbi> ev_killed;
  std::vector<uint32_t> ev_keys;
  std::vector<dota::FocusFireAlertAbi> ev_focusfire;
  std::vector<dota::FoWCampActivityAbi> ev_fowcamp;
  bool ev_gameend = false;

  {
    std::unique_lock<std::mutex> mlock(g_Mock.mtx, std::defer_lock);
    if (g_Mock.enabled)
      mlock.lock();
    std::lock_guard<std::recursive_mutex> lock(g_Runtime.mtx);

    g_Runtime.tick_count = tick_count;
    if (frame_dt > 0.0f)
      g_Runtime.frame_dt = frame_dt;
    {
      std::lock_guard<std::mutex> ilock(g_Ind.mtx);
      EnsureClockInitLocked();
      LARGE_INTEGER now_qpc{};
      QueryPerformanceCounter(&now_qpc);
      if (g_Ind.last_tick_qpc != 0) {
        uint64_t delta =
            static_cast<uint64_t>(now_qpc.QuadPart) - g_Ind.last_tick_qpc;
        g_Ind.last_elapsed_us =
            static_cast<uint32_t>((delta * 1'000'000ULL) / g_Ind.qpc_freq);
      }
      g_Ind.last_tick_qpc = static_cast<uint64_t>(now_qpc.QuadPart);
      g_Ind.arena_offset = 0;
      if (g_Ind.planner_tick != tick_count) {
        g_Ind.planner_tick = tick_count;
        g_Ind.planner_claims.clear();
        g_Ind.preempted_scopes.clear();
      }
    }

    if (g_Mock.enabled) {
      SyncRuntimeFromMockLocked();

      // Key transition accounting for Input_WasKeyPressed in Mock Mode
      g_Mock.input.pressed_this_tick.clear();
      for (const auto &[vk, down] : g_Mock.input.keys_down) {
        bool prev = false;
        if (auto pit = g_Mock.input.prev_keys_down.find(vk);
            pit != g_Mock.input.prev_keys_down.end()) {
          prev = pit->second;
        }
        if (down && !prev)
          g_Mock.input.pressed_this_tick[vk] = true;
      }
      g_Mock.input.prev_keys_down = g_Mock.input.keys_down;

      ev_tracking_projs.swap(g_Mock.pending_tracking_events);
      ev_attacks.swap(g_Mock.pending_attack_events);
    } else {
      g_Runtime.all_heroes.clear();
      g_Runtime.all_creeps.clear();
      g_Runtime.all_towers.clear();
      g_Runtime.all_buildings.clear();
      g_Runtime.all_couriers.clear();
      g_Runtime.all_live_entities.clear();
      g_Runtime.controlled_units.clear();
      g_Runtime.live_class_infos.clear();
      g_Runtime.trees.clear();
      g_Runtime.runes.clear();
      g_Runtime.physical_items.clear();
      g_Runtime.thinkers.clear();
      g_Runtime.wards.clear();
      g_Runtime.economies.clear();
      g_Runtime.player_identity.clear();
      g_Runtime.team_stats.clear();
      g_Runtime.team_handles.fill({});
      g_Runtime.data_non_spectator_handle = {};
      g_Runtime.data_non_spectator_ptr = nullptr;
      g_Runtime.class_census.clear();
      g_Runtime.class_census_index.clear();
      g_Runtime.census = {};
      g_Runtime.econ_diag = {};
      g_Runtime.tempest_double = {};
      g_Runtime.local_hero = {};
      g_Runtime.gamerules_handle = {};
      g_Runtime.gamerules_ptr = nullptr;
      g_Runtime.player_resource_handle = {};
      g_Runtime.player_resource_ptr = nullptr;
      g_Runtime.local_controller_handle = {};

      // Poll Windows keyboard transitions in live mode
      g_Runtime.live_pressed_this_tick.clear();
      for (uint32_t vk = 1; vk < 256; ++vk) {
        bool down = (GetAsyncKeyState(static_cast<int>(vk)) & 0x8000) != 0;
        bool prev = g_Runtime.live_prev_keys_down[vk];
        g_Runtime.live_keys_down[vk] = down;
        if (down && !prev)
          g_Runtime.live_pressed_this_tick[vk] = true;
        g_Runtime.live_prev_keys_down[vk] = down;
      }

      uintptr_t client = GetClientBase();
      if (client) {
        ScanLiveEntityChunksLocked(client);
      }
      {
        std::lock_guard<std::mutex> ilock(g_Ind.mtx);
        RebuildSoACacheLocked();
      }
    }

    UpdateFoWAwarenessLocked();

    // Refresh monitor snapshots (mock + live share unit_cache/buff_cache).
    // Runs before delta computation so events below observe fresh state.
    {
      auto ci_contains = [](std::string_view hay,
                            std::string_view needle) noexcept -> bool {
        if (needle.empty())
          return true;
        if (hay.size() < needle.size())
          return false;
        for (size_t i = 0; i + needle.size() <= hay.size(); ++i) {
          bool eq = true;
          for (size_t j = 0; j < needle.size(); ++j) {
            const auto ca = static_cast<unsigned char>(hay[i + j]);
            const auto cb = static_cast<unsigned char>(needle[j]);
            if (std::tolower(ca) != std::tolower(cb)) {
              eq = false;
              break;
            }
          }
          if (eq)
            return true;
        }
        return false;
      };

      // --- Roshan: EntityKind::Roshan or npc_dota_roshan class/unit name ---
      dota::RoshanStatusAbi new_rosh = g_Runtime.emitted_roshan;
      bool rosh_found = false;
      for (const auto &[raw, b] : g_Runtime.unit_cache) {
        const bool is_rosh = (b.info.kind == dota::EntityKind::Roshan) ||
                             ci_contains(b.unit_name, "roshan") ||
                             ci_contains(b.class_name, "roshan");
        if (!is_rosh)
          continue;
        rosh_found = true;
        new_rosh.is_alive = b.info.is_alive;
        new_rosh.estimated_hp = b.info.is_alive ? b.info.hp : 0.0f;
        new_rosh.current_pit_pos = b.info.pos;
        new_rosh.location = (b.info.pos.y >= 0.0f)
                                ? dota::Enum::RoshanLocation::TopPit
                                : dota::Enum::RoshanLocation::BotPit;
        // Best-effort: no verified GameRules respawn field, keep 0.
        new_rosh.min_respawn_time = 0.0f;
        new_rosh.max_respawn_time = 0.0f;
        break;
      }
      if (rosh_found) {
        const dota::RoshanStatusAbi &old_rosh = g_Runtime.emitted_roshan;
        const bool changed =
            !g_Runtime.emitted_roshan_valid ||
            new_rosh.is_alive != old_rosh.is_alive ||
            new_rosh.estimated_hp != old_rosh.estimated_hp ||
            new_rosh.current_pit_pos.x != old_rosh.current_pit_pos.x ||
            new_rosh.current_pit_pos.y != old_rosh.current_pit_pos.y ||
            new_rosh.current_pit_pos.z != old_rosh.current_pit_pos.z ||
            new_rosh.location != old_rosh.location ||
            new_rosh.min_respawn_time != old_rosh.min_respawn_time ||
            new_rosh.max_respawn_time != old_rosh.max_respawn_time;
        if (changed) {
          ev_roshan.push_back(new_rosh);
          g_Runtime.emitted_roshan = new_rosh;
          g_Runtime.emitted_roshan_valid = true;
        }
        std::lock_guard<std::mutex> olock(g_Omni.mtx);
        g_Omni.roshan = new_rosh;
      }

      // --- Teleports: units carrying modifier_teleporting ---
      const dota::Hash32 kTpHash = dota::Hash("modifier_teleporting");
      std::vector<dota::TeleportInfoAbi> new_tps;
      for (const auto &[braw, bi] : g_Runtime.buff_cache) {
        if (bi.name_hash != kTpHash)
          continue;
        auto uit = g_Runtime.unit_cache.find(bi.parent.raw);
        if (uit == g_Runtime.unit_cache.end())
          continue;
        dota::TeleportInfoAbi tp{};
        tp.hero = bi.parent;
        tp.start_pos = uit->second.info.pos;
        tp.end_pos = uit->second.info.pos; // best-effort: destination unknown
        tp.player_color = {};
        tp.end_game_time = bi.die_time;
        new_tps.push_back(tp);
      }
      for (const auto &tp : new_tps) {
        bool known = false;
        for (const auto &old : g_Runtime.emitted_tps) {
          if (old.hero == tp.hero) {
            known = true;
            break;
          }
        }
        if (!known)
          ev_tp_started.push_back(tp);
      }
      for (const auto &old : g_Runtime.emitted_tps) {
        bool gone = true;
        for (const auto &tp : new_tps) {
          if (tp.hero == old.hero) {
            gone = false;
            break;
          }
        }
        if (gone)
          ev_tp_ended.push_back(old);
      }
      g_Runtime.emitted_tps = new_tps;
      {
        std::lock_guard<std::mutex> olock(g_Omni.mtx);
        g_Omni.active_tps = new_tps;
      }

      // --- Neutral camps: discover boxes (parity with Camp_GetBoxes), then
      // count neutral creeps inside each box. is_stacked = count > 1. ---
      if (g_Runtime.camp_boxes.empty()) {
        std::vector<dota::CampBoxInfoAbi> boxes;
        uint32_t sid = 1;
        for (const auto &[hraw, b] : g_Runtime.unit_cache) {
          if (!ci_contains(b.class_name, "NeutralSpawner"))
            continue;
          dota::CampBoxInfoAbi box{};
          box.id = sid++;
          box.tier = 1;
          box.center = b.info.pos;
          box.box_min = {b.info.pos.x - 350.0f, b.info.pos.y - 350.0f,
                         b.info.pos.z - 128.0f};
          box.box_max = {b.info.pos.x + 350.0f, b.info.pos.y + 350.0f,
                         b.info.pos.z + 256.0f};
          boxes.push_back(box);
        }
        if (boxes.empty()) {
          // Fallback camp coordinates, same as Camp_GetBoxes.
          const dota::Vec3 kFallbacks[4] = {
              {3200.0f, -4500.0f, 128.0f},
              {4300.0f, -3600.0f, 128.0f},
              {-3200.0f, 4500.0f, 128.0f},
              {-4300.0f, 3600.0f, 128.0f},
          };
          const uint8_t kTiers[4] = {0, 2, 0, 2};
          for (size_t i = 0; i < 4; ++i) {
            dota::CampBoxInfoAbi box{};
            box.id = static_cast<uint32_t>(i + 1);
            box.tier = kTiers[i];
            box.center = kFallbacks[i];
            box.box_min = {kFallbacks[i].x - 350.0f, kFallbacks[i].y - 350.0f,
                           kFallbacks[i].z - 128.0f};
            box.box_max = {kFallbacks[i].x + 350.0f, kFallbacks[i].y + 350.0f,
                           kFallbacks[i].z + 256.0f};
            boxes.push_back(box);
          }
        }
        g_Runtime.camp_boxes = boxes;
      }
      {
        std::vector<dota::CampInfoAbi> new_camps;
        new_camps.reserve(g_Runtime.camp_boxes.size());
        for (const auto &box : g_Runtime.camp_boxes) {
          int32_t inside = 0;
          for (dota::Handle ch : g_Runtime.all_creeps) {
            auto cit = g_Runtime.unit_cache.find(ch.raw);
            if (cit == g_Runtime.unit_cache.end())
              continue;
            const CachedUnitBundle &cb = cit->second;
            if (!cb.info.is_alive)
              continue;
            const bool is_neutral = (cb.info.team == dota::Team::Neutral) ||
                                    (cb.info.kind == dota::EntityKind::Creep &&
                                     (ci_contains(cb.unit_name, "neutral") ||
                                      ci_contains(cb.class_name, "neutral")));
            if (!is_neutral)
              continue;
            const dota::Vec3 &p = cb.info.pos;
            if (p.x >= box.box_min.x && p.x <= box.box_max.x &&
                p.y >= box.box_min.y && p.y <= box.box_max.y) {
              ++inside;
            }
          }
          dota::CampInfoAbi camp{};
          camp.id = box.id;
          camp.tier = box.tier;
          camp.pos = box.center;
          camp.is_stacked = inside > 1;
          new_camps.push_back(camp);
        }
        std::lock_guard<std::mutex> olock(g_Omni.mtx);
        g_Omni.neutral_camps = std::move(new_camps);
      }

      // --- Linear projectile create/destroy deltas ---
      std::unordered_set<uint32_t> curr_lin;
      curr_lin.reserve(g_Runtime.linear_projectiles.size());
      for (const auto &lp : g_Runtime.linear_projectiles) {
        curr_lin.insert(lp.handle_id);
        if (g_Runtime.emitted_linear_ids.find(lp.handle_id) ==
            g_Runtime.emitted_linear_ids.end()) {
          ev_lin_create.push_back(lp);
        }
      }
      for (uint32_t prev : g_Runtime.emitted_linear_ids) {
        if (curr_lin.find(prev) == curr_lin.end())
          ev_lin_destroy.push_back(prev);
      }
      g_Runtime.emitted_linear_ids = std::move(curr_lin);

      // --- Key press transitions (mock + live share the shape) ---
      if (g_Mock.enabled) {
        for (const auto &[vk, on] : g_Mock.input.pressed_this_tick) {
          if (on)
            ev_keys.push_back(vk);
        }
      } else {
        for (const auto &[vk, on] : g_Runtime.live_pressed_this_tick) {
          if (on)
            ev_keys.push_back(vk);
        }
      }
    }

    // --- Focus-fire + FoW camp activity monitors (mock + live share caches).
    // Victims: local hero/allies with low HP; attackers: unique hostile
    // sources from active attacks, tracking projectiles and recent damage
    // (cap 16); incoming attack damage via ComputeMonitorIncomingLocked
    // (1s window; HealthPred itself cannot run here — it takes g_Mock.mtx).
    // Events fire on change/threshold only (per-victim signature dedupe).
    {
      dota::Enum::TeamNum local_team = dota::Enum::TeamNum::None;
      if (g_Runtime.local_hero.IsValid()) {
        if (auto lit = g_Runtime.unit_cache.find(g_Runtime.local_hero.raw);
            lit != g_Runtime.unit_cache.end()) {
          local_team = lit->second.info.team;
        }
      }
      if (local_team != dota::Enum::TeamNum::None) {
        const float now = g_Runtime.game_time;
        std::unordered_set<uint64_t> seen_victims;
        for (dota::Handle vh : g_Runtime.all_heroes) {
          auto vit = g_Runtime.unit_cache.find(vh.raw);
          if (vit == g_Runtime.unit_cache.end())
            continue;
          const CachedUnitBundle &vb = vit->second;
          if (vb.info.team != local_team)
            continue;
          if (!vb.info.is_alive || vb.info.is_dormant)
            continue;
          if (vb.info.max_hp <= 0.0f)
            continue;
          if (vb.info.hp / vb.info.max_hp > 0.65f)
            continue; // low-HP victims only
          const float incoming = ComputeMonitorIncomingLocked(vh, now);
          if (incoming <= 0.0f)
            continue;
          dota::Handle seen[16]{};
          uint32_t n = 0;
          auto push_unique = [&](dota::Handle src) {
            if (!src.IsValid() || src == vh || n >= 16)
              return;
            dota::Enum::TeamNum st = dota::Enum::TeamNum::None;
            if (auto sit = g_Runtime.unit_cache.find(src.raw);
                sit != g_Runtime.unit_cache.end()) {
              st = sit->second.info.team;
            }
            if (st != dota::Enum::TeamNum::None && st == local_team)
              return; // own-team sources are not focus fire
            for (uint32_t i = 0; i < n; ++i) {
              if (seen[i] == src)
                return;
            }
            seen[n++] = src;
          };
          for (const auto &atk : g_Runtime.attacks) {
            if (atk.target != vh)
              continue;
            const float rem = atk.impact_time - now;
            if (rem >= 0.0f && rem <= 1.0f)
              push_unique(atk.source);
          }
          for (const auto &proj : g_Runtime.tracking_projectiles) {
            if (proj.target != vh)
              continue;
            push_unique(proj.source);
          }
          for (const auto &dh : g_Runtime.damage_history) {
            if (dh.target != vh)
              continue;
            const float dt = now - dh.game_time;
            if (dt >= 0.0f && dt <= 1.0f)
              push_unique(dh.source);
          }
          if (n == 0)
            continue;
          dota::FocusFireAlertAbi alert{};
          alert.victim = vh;
          for (uint32_t i = 0; i < n; ++i)
            alert.attackers[i] = seen[i];
          alert.attacker_count = n;
          alert.incoming_lethal_damage_in_1s = incoming;
          uint64_t sig = 14695981039346656037ull;
          sig = (sig ^ vh.raw) * 1099511628211ull;
          for (uint32_t i = 0; i < n; ++i)
            sig = (sig ^ seen[i].raw) * 1099511628211ull;
          sig = (sig ^ static_cast<uint64_t>(incoming * 10.0f)) *
                1099511628211ull;
          seen_victims.insert(vh.raw);
          auto fit = g_Runtime.focusfire_sigs.find(vh.raw);
          if (fit == g_Runtime.focusfire_sigs.end() || fit->second != sig) {
            ev_focusfire.push_back(alert);
            g_Runtime.focusfire_sigs[vh.raw] = sig;
          }
        }
        for (auto it = g_Runtime.focusfire_sigs.begin();
             it != g_Runtime.focusfire_sigs.end();) {
          if (seen_victims.find(it->first) == seen_victims.end())
            it = g_Runtime.focusfire_sigs.erase(it);
          else
            ++it;
        }

        // FoW camp activity: an enemy hero inside the fog (dormant or last
        // seen in FoW) lurking near a neutral camp. Per-camp 5s debounce.
        std::vector<dota::CampInfoAbi> camps;
        {
          std::lock_guard<std::mutex> olock(g_Omni.mtx);
          camps = g_Omni.neutral_camps;
        }
        for (const auto &camp : camps) {
          auto cfit = g_Runtime.fow_camp_last_fire.find(camp.id);
          if (cfit != g_Runtime.fow_camp_last_fire.end() &&
              (now - cfit->second) < 5.0f)
            continue;
          dota::Handle suspect{};
          dota::Vec3 suspect_pos{};
          for (dota::Handle eh : g_Runtime.all_heroes) {
            auto eit = g_Runtime.unit_cache.find(eh.raw);
            if (eit == g_Runtime.unit_cache.end())
              continue;
            const CachedUnitBundle &eb = eit->second;
            if (eb.info.team == dota::Enum::TeamNum::None ||
                eb.info.team == local_team)
              continue;
            if (!eb.info.is_alive)
              continue;
            if (eb.info.pos.Dist2D(camp.pos) > 700.0f)
              continue;
            bool in_fow = eb.info.is_dormant;
            if (!in_fow) {
              if (auto lsit = g_Runtime.last_seen_heroes.find(eh.raw);
                  lsit != g_Runtime.last_seen_heroes.end() &&
                  lsit->second.is_valid && lsit->second.is_in_fow) {
                in_fow = true;
              }
            }
            if (!in_fow)
              continue;
            suspect = eh;
            suspect_pos = eb.info.pos;
            break;
          }
          if (!suspect.IsValid())
            continue;
          dota::FoWCampActivityAbi activity{};
          activity.camp = camp;
          activity.suspected_enemy = suspect;
          activity.last_particle_pos = suspect_pos;
          ev_fowcamp.push_back(activity);
          g_Runtime.fow_camp_last_fire[camp.id] = now;
        }
      }
    }

    // Compute Entity Create/Destroy Deltas
    std::unordered_set<uint64_t> curr_entities;
    curr_entities.reserve(g_Runtime.all_live_entities.size());
    for (dota::Handle h : g_Runtime.all_live_entities) {
      curr_entities.insert(h.raw);
      if (g_Runtime.emitted_entities.find(h.raw) ==
          g_Runtime.emitted_entities.end()) {
        ev_created_ents.push_back(h);
      }
    }
    for (uint64_t prev_raw : g_Runtime.emitted_entities) {
      if (curr_entities.find(prev_raw) == curr_entities.end()) {
        ev_destroyed_ents.push_back({prev_raw});
      }
    }
    g_Runtime.emitted_entities = std::move(curr_entities);

    std::unordered_set<uint64_t> seen_units;
    seen_units.reserve(g_Runtime.unit_cache.size());
    for (const auto &[raw, bundle] : g_Runtime.unit_cache) {
      seen_units.insert(raw);
      bool alive = bundle.info.is_alive;
      bool dormant = bundle.info.is_dormant;
      uint64_t sig = 14695981039346656037ull;
      for (dota::Handle item : bundle.items)
        sig = (sig ^ item.raw) * 1099511628211ull;
      auto watched = g_Runtime.unit_watch.find(raw);
      if (watched == g_Runtime.unit_watch.end()) {
        g_Runtime.unit_watch[raw] = {alive, dormant, sig};
        if (alive)
          ev_spawned.push_back(dota::Handle{raw});
      } else {
        if (watched->second.alive && !alive)
          ev_dying.push_back(dota::Handle{raw});
        else if (!watched->second.alive && alive)
          ev_spawned.push_back(dota::Handle{raw});
        if (watched->second.dormant != dormant)
          ev_dormant.push_back(dota::DormantEvent{dota::Handle{raw}, dormant});
        if (watched->second.items != sig)
          ev_inventory.push_back(dota::Handle{raw});
        watched->second.alive = alive;
        watched->second.dormant = dormant;
        watched->second.items = sig;
      }
    }
    for (auto it = g_Runtime.unit_watch.begin();
         it != g_Runtime.unit_watch.end();) {
      if (seen_units.find(it->first) == seen_units.end())
        it = g_Runtime.unit_watch.erase(it);
      else
        ++it;
    }

    std::unordered_set<uint64_t> seen_buffs;
    seen_buffs.reserve(g_Runtime.buff_cache.size());
    for (const auto &[braw, bi] : g_Runtime.buff_cache) {
      seen_buffs.insert(braw);
      auto watched = g_Runtime.buff_watch.find(braw);
      if (watched == g_Runtime.buff_watch.end()) {
        g_Runtime.buff_watch[braw] = {bi.stacks, bi.duration};
      } else if (watched->second.stacks != bi.stacks ||
                 std::fabs(watched->second.duration - bi.duration) > 0.05f) {
        ev_mod_upd.push_back({dota::CNPC(bi.parent), dota::CModifier(bi.id)});
        watched->second.stacks = bi.stacks;
        watched->second.duration = bi.duration;
      }
    }
    for (auto it = g_Runtime.buff_watch.begin();
         it != g_Runtime.buff_watch.end();) {
      if (seen_buffs.find(it->first) == seen_buffs.end())
        it = g_Runtime.buff_watch.erase(it);
      else
        ++it;
    }
    ev_dt = g_Runtime.frame_dt;

    // Compute Modifier Create/Destroy Deltas
    std::unordered_map<uint64_t, dota::Handle> curr_buffs;
    curr_buffs.reserve(g_Runtime.buff_cache.size());
    for (const auto &[braw, bi] : g_Runtime.buff_cache) {
      curr_buffs[braw] = bi.parent;
      if (g_Runtime.emitted_buff_parents.find(braw) ==
          g_Runtime.emitted_buff_parents.end()) {
        ev_created_mods.push_back(
            {dota::CNPC(bi.parent), dota::CModifier(bi.id)});
      }
    }
    for (const auto &[prev_braw, par] : g_Runtime.emitted_buff_parents) {
      if (curr_buffs.find(prev_braw) == curr_buffs.end()) {
        ev_destroyed_mods.push_back(
            {dota::CNPC(par), dota::CModifier(dota::Handle{prev_braw})});
      }
    }
    g_Runtime.emitted_buff_parents = std::move(curr_buffs);

    // Compute GameState Deltas
    if (g_Runtime.emitted_game_state_valid) {
      if (g_Runtime.emitted_game_state != g_Runtime.game_state) {
        ev_state_changes.push_back({g_Runtime.emitted_game_state,
                                    g_Runtime.game_state, g_Runtime.game_time});
        g_Runtime.emitted_game_state = g_Runtime.game_state;
      }
    } else {
      if (g_Runtime.game_state != dota::Enum::GameState::Init) {
        ev_state_changes.push_back({dota::Enum::GameState::Init,
                                    g_Runtime.game_state, g_Runtime.game_time});
      }
      g_Runtime.emitted_game_state = g_Runtime.game_state;
      g_Runtime.emitted_game_state_valid = true;
    }

    // Attribute kills: last damage record per dying target.
    for (dota::Handle h : ev_dying) {
      dota::EntityKilledEventAbi kill{};
      kill.target = h;
      kill.game_time = g_Runtime.game_time;
      for (auto it = g_Runtime.damage_history.rbegin();
           it != g_Runtime.damage_history.rend(); ++it) {
        if (it->target == h) {
          kill.source = it->source;
          kill.ability = it->ability;
          break;
        }
      }
      ev_killed.push_back(kill);
    }

    // GameEnd fires once per entry into PostGame.
    if (g_Runtime.game_state == dota::Enum::GameState::PostGame) {
      if (!g_Runtime.emitted_gameend_fired) {
        ev_gameend = true;
        g_Runtime.emitted_gameend_fired = true;
      }
    } else {
      g_Runtime.emitted_gameend_fired = false;
    }
  }

  // Publish all deltas without holding runtime/mock mutexes
  for (const auto &st : ev_state_changes) {
    g_EventBus.Publish(dota::Hash64Str("OnGameStateChange"), &st, sizeof(st));
  }
  for (dota::Handle h : ev_destroyed_ents) {
    g_EventBus.Publish(dota::Hash64Str("OnEntityDestroy"), &h, sizeof(h));
  }
  for (dota::Handle h : ev_created_ents) {
    g_EventBus.Publish(dota::Hash64Str("OnEntityCreate"), &h, sizeof(h));
  }
  for (const auto &mp : ev_destroyed_mods) {
    g_EventBus.Publish(dota::Hash64Str("OnModifierDestroy"), &mp, sizeof(mp));
  }
  for (const auto &mp : ev_created_mods) {
    g_EventBus.Publish(dota::Hash64Str("OnModifierCreate"), &mp, sizeof(mp));
  }
  for (const auto &tp : ev_tracking_projs) {
    g_EventBus.Publish(dota::Hash64Str("OnTrackingProjectile"), &tp,
                       sizeof(tp));
  }
  for (const auto &atk : ev_attacks) {
    g_EventBus.Publish(dota::Hash64Str("OnAttackStart"), &atk, sizeof(atk));
  }
  for (const auto &alert : ev_focusfire) {
    g_EventBus.Publish(dota::Hash64Str("OnFocusFire"), &alert, sizeof(alert));
  }
  for (const auto &activity : ev_fowcamp) {
    g_EventBus.Publish(dota::Hash64Str("OnFoWCampActivity"), &activity,
                       sizeof(activity));
  }
  g_EventBus.Publish(dota::Hash64Str("OnUpdateEx"), &ev_dt, sizeof(ev_dt));
  for (dota::Handle h : ev_spawned)
    FeedNoteSpawn(h);
  for (dota::Handle h : ev_dying)
    FeedNoteDying(h);
  for (const auto &ev : ev_dormant)
    g_EventBus.Publish(dota::Hash64Str("OnSetDormant"), &ev, sizeof(ev));
  for (dota::Handle h : ev_inventory)
    g_EventBus.Publish(dota::Hash64Str("OnUnitInventoryUpdated"), &h,
                       sizeof(h));
  for (const auto &ev : ev_mod_upd)
    g_EventBus.Publish(dota::Hash64Str("OnModifierUpdate"), &ev, sizeof(ev));
  for (const auto &r : ev_roshan) {
    g_EventBus.Publish(dota::Hash64Str("OnRoshanChanged"), &r, sizeof(r));
  }
  for (const auto &tp : ev_tp_started) {
    dota::TeleportChangedAbi ev{tp, true};
    g_EventBus.Publish(dota::Hash64Str("OnTeleportChanged"), &ev, sizeof(ev));
  }
  for (const auto &tp : ev_tp_ended) {
    dota::TeleportChangedAbi ev{tp, false};
    g_EventBus.Publish(dota::Hash64Str("OnTeleportChanged"), &ev, sizeof(ev));
  }
  for (const auto &lp : ev_lin_create) {
    g_EventBus.Publish(dota::Hash64Str("OnLinearProjectileCreate"), &lp,
                       sizeof(lp));
  }
  for (uint32_t id : ev_lin_destroy) {
    g_EventBus.Publish(dota::Hash64Str("OnLinearProjectileDestroy"), &id,
                       sizeof(id));
  }
  for (const auto &k : ev_killed) {
    g_EventBus.Publish(dota::Hash64Str("OnEntityKilled"), &k, sizeof(k));
  }
  if (ev_gameend) {
    g_EventBus.Publish(dota::Hash64Str("OnGameEnd"), nullptr, 0);
  }
  for (uint32_t vk : ev_keys) {
    dota::KeyEventAbi kev{};
    kev.key = static_cast<dota::Enum::KeyCode>(vk);
    kev.event = dota::Enum::KeyEvent::KeyDown;
    g_EventBus.Publish(dota::Hash64Str("OnKeyEvent"), &kev, sizeof(kev));
  }

  // Drain queued main-tick jobs outside g_Runtime.mtx / g_Mock.mtx
  g_JobSystem.DrainMainTickJobs();
}

EventBus &GetEventBus() { return g_EventBus; }
ModuleManager &GetModuleManager() { return g_ModuleManager; }
SchemaBridge &GetSchemaBridge() { return g_SchemaBridge; }

// --- Controlled-environment quota dispatch (host side) ---
// Per-module quotas ride on top of the historical global aggregate:
// every module-attributed byte is charged to the module AND to the global
// counters, so Crt_GetQuotaUsedBytes() keeps its legacy meaning while
// FentanylCoffModuleStats() exposes the per-module split.

void *QuotaAllocForEnv(CoffEnvironment *env, size_t size,
                       size_t align) noexcept {
  size_t sz = size ? size : 1;
  size_t al = align > sizeof(void *) ? align : sizeof(void *);
  // Reserve module quota first (lock-free CAS; exact under contention).
  if (env) {
    size_t used = env->quota_used.load(std::memory_order_relaxed);
    for (;;) {
      size_t limit = env->quota_limit.load(std::memory_order_relaxed);
      if (used + sz > limit)
        return nullptr;
      if (env->quota_used.compare_exchange_weak(used, used + sz,
                                                std::memory_order_relaxed,
                                                std::memory_order_relaxed))
        break;
    }
  }
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    if (g_Ind.quota_used_bytes + sz > g_Ind.quota_limit_bytes) {
      if (env)
        env->quota_used.fetch_sub(sz, std::memory_order_relaxed);
      return nullptr;
    }
    g_Ind.quota_used_bytes += sz;
  }
  void *ptr = _aligned_malloc(sz, al);
  if (!ptr) {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    g_Ind.quota_used_bytes -= sz;
    if (env)
      env->quota_used.fetch_sub(sz, std::memory_order_relaxed);
    return nullptr;
  }
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    g_Ind.quota_alloc_sizes[reinterpret_cast<uintptr_t>(ptr)] = {sz, env};
  }
  return ptr;
}

void QuotaFreeForEnv(CoffEnvironment *env_hint, void *ptr, size_t size,
                     size_t /*align*/) noexcept {
  if (!ptr)
    return;
  IndustrialState::QuotaAllocRecord rec{};
  bool found = false;
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    auto it = g_Ind.quota_alloc_sizes.find(reinterpret_cast<uintptr_t>(ptr));
    if (it != g_Ind.quota_alloc_sizes.end()) {
      rec = it->second;
      found = true;
      g_Ind.quota_used_bytes = (g_Ind.quota_used_bytes >= rec.size)
                                   ? (g_Ind.quota_used_bytes - rec.size)
                                   : 0;
      g_Ind.quota_alloc_sizes.erase(it);
    } else if (size > 0 && g_Ind.quota_used_bytes >= size) {
      g_Ind.quota_used_bytes -= size;
    }
  }
  CoffEnvironment *owner = found ? rec.env : env_hint;
  size_t charged = found ? rec.size : size;
  if (owner && charged > 0) {
    size_t prev = owner->quota_used.load(std::memory_order_relaxed);
    while (prev < charged && !owner->quota_used.compare_exchange_weak(
                                 prev, size_t{0}, std::memory_order_relaxed,
                                 std::memory_order_relaxed)) {
    }
    if (prev >= charged)
      owner->quota_used.fetch_sub(charged, std::memory_order_relaxed);
  }
  _aligned_free(ptr);
}

size_t QuotaAllocSize(const void *ptr) noexcept {
  if (!ptr)
    return 0;
  std::lock_guard<std::mutex> lock(g_Ind.mtx);
  auto it = g_Ind.quota_alloc_sizes.find(reinterpret_cast<uintptr_t>(ptr));
  return it != g_Ind.quota_alloc_sizes.end() ? it->second.size : 0;
}

// Free every outstanding allocation owned by env (leak sweep on unload so
// one generation can never pollute the next or the global aggregate).
void SweepQuotaForModule(CoffEnvironment *env) noexcept {
  if (!env)
    return;
  std::vector<void *> dead;
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    for (const auto &[key, rec] : g_Ind.quota_alloc_sizes) {
      if (rec.env == env)
        dead.push_back(reinterpret_cast<void *>(key));
    }
    for (void *p : dead) {
      auto it = g_Ind.quota_alloc_sizes.find(reinterpret_cast<uintptr_t>(p));
      if (it != g_Ind.quota_alloc_sizes.end()) {
        g_Ind.quota_used_bytes =
            (g_Ind.quota_used_bytes >= it->second.size)
                ? (g_Ind.quota_used_bytes - it->second.size)
                : 0;
        g_Ind.quota_alloc_sizes.erase(it);
      }
    }
    env->quota_used.store(0, std::memory_order_relaxed);
  }
  for (void *p : dead)
    _aligned_free(p);
}

void CancelJobsByOwner(uint64_t owner_token) noexcept {
  if (owner_token != 0)
    g_JobSystem.CancelByOwner(owner_token);
}

// Erase every widget created by module_id in ids (callbacks cleared first
// so no dangling host->freed-image call can fire afterwards).
void ClearMenuWidgetsForModule(uint64_t module_id,
                               const std::vector<uint64_t> &ids) noexcept {
  if (module_id == 0 || ids.empty())
    return;
  // Menu widgets are shared by path-hash dedup across modules (DLLs, the
  // test harness and successive hot-reload generations resolve the same
  // paths). Erase a widget only when no other LOADED module still tracks
  // it; otherwise just detach callbacks that point into the unloading
  // image so no dangling host->plugin call can fire afterwards.
  std::lock_guard<std::mutex> lock(g_MenuMtx);
  for (uint64_t id : ids) {
    auto it = g_MenuWidgets.find(id);
    if (it == g_MenuWidgets.end())
      continue;
    const bool shared =
        GetModuleManager().IsMenuWidgetTrackedElsewhere(module_id, id);
    if (!shared) {
      // Clear first, then erase: any concurrent Menu_Set* finds nothing.
      it->second.cb = nullptr;
      it->second.cb_ctx = nullptr;
      g_MenuWidgets.erase(it);
      for (auto pit = g_MenuPathIndex.begin(); pit != g_MenuPathIndex.end();) {
        if (pit->second == id)
          pit = g_MenuPathIndex.erase(pit);
        else
          ++pit;
      }
      g_MenuSearch.erase(id);
    } else {
      auto *cb_env =
          CoffEnvForAddress(reinterpret_cast<const void *>(it->second.cb));
      auto *ctx_env = CoffEnvForAddress(it->second.cb_ctx);
      if ((it->second.cb && cb_env && cb_env->module_id == module_id) ||
          (it->second.cb_ctx && ctx_env && ctx_env->module_id == module_id)) {
        it->second.cb = nullptr;
        it->second.cb_ctx = nullptr;
      }
    }
  }
}

void UninterceptNetForModule(const std::vector<uint64_t> &ids) noexcept {
  if (ids.empty())
    return;
  std::lock_guard<std::mutex> lock(g_Omni.mtx);
  auto &v = g_Omni.net_interceptors;
  v.erase(std::remove_if(v.begin(), v.end(),
                         [&ids](const PacketInterceptEntry &e) {
                           return std::find(ids.begin(), ids.end(), e.id) !=
                                  ids.end();
                         }),
          v.end());
}
} // namespace host

// ==================== host_impl::* ABI Implementation ====================

namespace host_impl {

namespace {

// Orders/menus/renders mutate retained host state owned by the main thread.
// A worker-thread call is a plugin bug: log on the debug channel + flight
// recorder and continue. Trapping would hang the pool; dropping the call
// would silently change plugin behavior, so the guard observes only.
inline void NoteWorkerThreadMutation(const char *op) noexcept {
  if (!host::tl_InWorkerThread)
    return;
  char msg[128]{};
  std::snprintf(msg, sizeof(msg),
                "[Fentanyl] %s from worker thread: mutation guard tripped\n",
                op ? op : "?");
  OutputDebugStringA(msg);
  dota::FlightRecordEntry rec{};
  rec.tick = host::g_Runtime.tick_count;
  rec.game_time = host::g_Runtime.game_time;
  rec.category = 3; // Anomaly
  rec.tag_hash = 0xBADC0DE1u;
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::RecordInternalLocked(rec);
}

} // namespace

void *Mem_Alloc(size_t size, size_t align) {
  return _aligned_malloc(size ? size : 1,
                         align > sizeof(void *) ? align : sizeof(void *));
}

void Mem_Free(void *ptr) { _aligned_free(ptr); }

void *Mem_Cpy(void *dst, size_t dst_sz, const void *src, size_t count) {
  if (!dst || !src || count == 0)
    return dst;
  size_t n = count <= dst_sz ? count : dst_sz;
  return std::memcpy(dst, src, n);
}

void *Mem_Set(void *dst, int val, size_t count) {
  if (!dst || count == 0)
    return dst;
  return std::memset(dst, val, count);
}

bool Engine_IsInGame() {
  return (host::g_Mock.enabled ? host::g_Mock.in_game
                               : host::GetClientBase() != 0) &&
         host::g_Runtime.local_hero.IsValid();
}

void Engine_ExecuteCommand(std::string_view /*cmd*/) {}

float GameRules_GetGameTime() { return host::g_Runtime.game_time; }

float GameRules_GetDOTATime(bool pregame, bool negative) {
  float dt = host::g_Runtime.dota_time;
  if (!negative && dt < 0.0f)
    return pregame ? 0.0f : 0.0f;
  return dt;
}

float GameRules_GetPing() { return 0.03f; }
uint32_t GameRules_GetTick() { return host::g_Runtime.tick_count; }

dota::Handle GameRules_GetSingleton(dota::Hash32 singleton_name_hash) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  if (singleton_name_hash == dota::Hash("LocalHero"))
    return host::g_Runtime.local_hero;
  if (singleton_name_hash == dota::Hash("TempestDouble"))
    return host::g_Runtime.tempest_double;
  if (singleton_name_hash == dota::Hash("GameRules") ||
      singleton_name_hash == dota::Hash("C_DOTAGamerules")) {
    return host::g_Runtime.gamerules_handle;
  }
  if (singleton_name_hash == dota::Hash("PlayerResource") ||
      singleton_name_hash == dota::Hash("C_DOTA_PlayerResource")) {
    return host::g_Runtime.player_resource_handle;
  }
  if (singleton_name_hash == dota::Hash("LocalPlayerController") ||
      singleton_name_hash == dota::Hash("C_DOTAPlayerController")) {
    return host::g_Runtime.local_controller_handle;
  }
  return {};
}

dota::Enum::GameState GameRules_GetState() {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return host::g_Runtime.game_state;
}

bool GameRules_IsDaytime() {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return host::g_Runtime.is_daytime;
}

bool GameRules_IsNightstalkerNight() {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return host::g_Runtime.is_nightstalker_night;
}

float GameRules_GetTimeOfDay() {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  return host::g_Runtime.time_of_day;
}

float GameRules_GetGlyphCooldown(dota::Enum::TeamNum team) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  size_t idx = static_cast<size_t>(team);
  if (idx >= host::g_Runtime.glyph_cd.size())
    return 0.0f;
  float ready_at = host::g_Runtime.glyph_cd[idx];
  return ready_at > 0.0f
             ? (std::max)(0.0f, ready_at - host::g_Runtime.game_time)
             : 0.0f;
}

float GameRules_GetScanCooldown(dota::Enum::TeamNum team) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  size_t idx = static_cast<size_t>(team);
  if (idx >= host::g_Runtime.scan_cd.size())
    return 0.0f;
  float ready_at = host::g_Runtime.scan_cd[idx];
  return ready_at > 0.0f
             ? (std::max)(0.0f, ready_at - host::g_Runtime.game_time)
             : 0.0f;
}

int32_t GameRules_GetScanCharges(dota::Enum::TeamNum team) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  size_t idx = static_cast<size_t>(team);
  if (idx >= host::g_Runtime.scan_charges.size())
    return 0;
  return host::g_Runtime.scan_charges[idx];
}

int32_t Schema_ResolveOffset(const char *module_name, const char *class_name,
                             const char *field_name) {
  return sdk::schema::resolve_offset(module_name, class_name, field_name);
}

bool Schema_ReadField(dota::Handle target, dota::Hash32 mod_hash,
                      std::span<const dota::Hash32> field_chain,
                      void *out_bytes, size_t expected_size) {
  if (!target.IsValid() || !out_bytes || expected_size == 0 ||
      field_chain.empty())
    return false;
  std::memset(out_bytes, 0, expected_size);

  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    uint64_t cur = target.raw;
    for (size_t i = 0; i + 1 < field_chain.size(); ++i) {
      auto sit = host::g_Mock.schema_fields.find(cur);
      if (sit == host::g_Mock.schema_fields.end())
        return false;
      auto fit = sit->second.find(field_chain[i]);
      if (fit == sit->second.end() || fit->second.size() < sizeof(dota::Handle))
        return false;
      dota::Handle next{};
      std::memcpy(&next, fit->second.data(), sizeof(next));
      cur = next.raw;
    }
    if (auto sit = host::g_Mock.schema_fields.find(cur);
        sit != host::g_Mock.schema_fields.end()) {
      if (auto fit = sit->second.find(field_chain.back());
          fit != sit->second.end() && !fit->second.empty()) {
        size_t n = (std::min)(expected_size, fit->second.size());
        std::memcpy(out_bytes, fit->second.data(), n);
        return true;
      }
    }
    return host::TryReadMockSyntheticField(cur, field_chain.back(), out_bytes,
                                           expected_size);
  }

  void *obj = host::ResolveEntityFromHandleRaw(target);
  if (!obj)
    return false;

  const void *ci = host::GetEntityClassInfoSEH(obj);
  if (!ci)
    return false;

  uintptr_t cur_ptr = reinterpret_cast<uintptr_t>(obj);
  std::lock_guard<std::mutex> slock(host::g_DynSchemaMtx);
  const host::DynamicClassMeta *meta = host::EnsureDynamicClassMetaLocked(ci);

  for (size_t i = 0; i < field_chain.size(); ++i) {
    if (!meta)
      return false;
    auto fit = meta->fields.find(field_chain[i]);
    if (fit == meta->fields.end())
      return false;
    const auto &fm = fit->second;
    uintptr_t addr = cur_ptr + static_cast<uintptr_t>(fm.offset);

    if (i + 1 == field_chain.size()) {
      size_t copy_sz = expected_size;
      if (fm.size > 0 && static_cast<size_t>(fm.size) < copy_sz) {
        copy_sz = static_cast<size_t>(fm.size);
      }
      return host::SafeCopyBytesSEH(addr, out_bytes, copy_sz);
    }

    if (fm.is_pointer) {
      uintptr_t next_ptr = 0;
      if (!sdk::schema::safe_read<uintptr_t>(addr, &next_ptr) || !next_ptr)
        return false;
      cur_ptr = next_ptr;
    } else {
      cur_ptr = addr;
    }

    if (!fm.pointee_class.empty()) {
      meta = host::LookupDynamicClassByModAndHashLocked(
          mod_hash, dota::Hash(fm.pointee_class), fm.pointee_class.c_str());
    } else {
      meta = nullptr;
    }
  }
  return false;
}

dota::Enum::GameMode GameRules_GetGameMode() {
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    return static_cast<dota::Enum::GameMode>(host::g_Mock.game_mode);
  }
  dota::Handle gr{};
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    gr = host::g_Runtime.gamerules_handle;
  }
  int32_t mode = 0;
  const dota::Hash32 chain[1] = {dota::Hash("m_iGameMode")};
  if (Schema_ReadField(gr, dota::Hash("client"), chain, &mode, sizeof(mode)))
    return static_cast<dota::Enum::GameMode>(mode);
  return dota::Enum::GameMode::None;
}

bool Schema_WriteClientField(dota::Handle target, dota::Hash32 mod_hash,
                             std::span<const dota::Hash32> field_chain,
                             const void *src_bytes, size_t size) {
  if (!target.IsValid() || !src_bytes || size == 0 || field_chain.empty())
    return false;

  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    uint64_t cur = target.raw;
    for (size_t i = 0; i + 1 < field_chain.size(); ++i) {
      auto sit = host::g_Mock.schema_fields.find(cur);
      if (sit == host::g_Mock.schema_fields.end())
        return false;
      auto fit = sit->second.find(field_chain[i]);
      if (fit == sit->second.end() || fit->second.size() < sizeof(dota::Handle))
        return false;
      dota::Handle next{};
      std::memcpy(&next, fit->second.data(), sizeof(next));
      cur = next.raw;
    }
    auto &dst = host::g_Mock.schema_fields[cur][field_chain.back()];
    dst.resize(size);
    std::memcpy(dst.data(), src_bytes, size);
    return true;
  }

  void *obj = host::ResolveEntityFromHandleRaw(target);
  if (!obj)
    return false;
  const void *ci = host::GetEntityClassInfoSEH(obj);
  if (!ci)
    return false;

  uintptr_t cur_ptr = reinterpret_cast<uintptr_t>(obj);
  std::lock_guard<std::mutex> slock(host::g_DynSchemaMtx);
  const host::DynamicClassMeta *meta = host::EnsureDynamicClassMetaLocked(ci);

  for (size_t i = 0; i < field_chain.size(); ++i) {
    if (!meta)
      return false;
    auto fit = meta->fields.find(field_chain[i]);
    if (fit == meta->fields.end())
      return false;
    const auto &fm = fit->second;
    uintptr_t addr = cur_ptr + static_cast<uintptr_t>(fm.offset);

    if (i + 1 == field_chain.size()) {
      size_t write_sz = (fm.size > 0 && static_cast<size_t>(fm.size) < size)
                            ? static_cast<size_t>(fm.size)
                            : size;
      return host::SafeWriteBytesSEH(addr, src_bytes, write_sz);
    }

    if (fm.is_pointer) {
      uintptr_t next_ptr = 0;
      if (!sdk::schema::safe_read<uintptr_t>(addr, &next_ptr) || !next_ptr)
        return false;
      cur_ptr = next_ptr;
    } else {
      cur_ptr = addr;
    }
    meta = !fm.pointee_class.empty()
               ? host::LookupDynamicClassByModAndHashLocked(
                     mod_hash, dota::Hash(fm.pointee_class),
                     fm.pointee_class.c_str())
               : nullptr;
  }
  return false;
}

size_t Schema_GetContainerSize(dota::Handle target, dota::Hash32 /*mod_hash*/,
                               std::span<const dota::Hash32> field_chain) {
  if (!target.IsValid() || field_chain.empty())
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(target);
  if (!b)
    return 0;
  if (field_chain[0] == dota::Hash("m_vecAbilities"))
    return b->abilities.size();
  if (field_chain[0] == dota::Hash("m_Inventory"))
    return 17;
  return 0;
}

bool Schema_ReadContainerElem(dota::Handle target, dota::Hash32 /*mod_hash*/,
                              std::span<const dota::Hash32> field_chain,
                              size_t index, void *out_bytes, size_t elem_size) {
  if (!target.IsValid() || field_chain.empty() || !out_bytes ||
      elem_size < sizeof(dota::Handle))
    return false;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(target);
  if (!b)
    return false;
  if (field_chain[0] == dota::Hash("m_vecAbilities") &&
      index < b->abilities.size()) {
    *static_cast<dota::Handle *>(out_bytes) = b->abilities[index];
    return true;
  }
  if (field_chain[0] == dota::Hash("m_Inventory") && index < b->items.size()) {
    *static_cast<dota::Handle *>(out_bytes) = b->items[index];
    return true;
  }
  return false;
}

bool Schema_IsA(dota::Handle target, dota::Hash32 /*mod_hash*/,
                dota::Hash32 class_hash) {
  if (!target.IsValid() || class_hash == 0)
    return false;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    if (auto it = host::g_Runtime.unit_cache.find(target.raw);
        it != host::g_Runtime.unit_cache.end()) {
      return it->second.class_hash == class_hash ||
             host::MockClassIsA(it->second.class_name, class_hash);
    }
    if (auto it = host::g_Runtime.action_cache.find(target.raw);
        it != host::g_Runtime.action_cache.end()) {
      bool is_it = it->second.IsItem();
      return host::MockClassIsA(is_it ? "C_DOTA_Item" : "C_DOTABaseAbility",
                                class_hash);
    }
    if (host::g_Runtime.buff_cache.find(target.raw) !=
        host::g_Runtime.buff_cache.end()) {
      return class_hash == dota::Hash("CDOTA_Buff");
    }
    return false;
  }

  const void *ci = nullptr;
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    if (auto it = host::g_Runtime.live_class_infos.find(target.raw);
        it != host::g_Runtime.live_class_infos.end()) {
      ci = it->second;
    }
  }
  if (!ci) {
    void *raw = host::ResolveEntityFromHandleRaw(target);
    if (raw)
      ci = host::GetEntityClassInfoSEH(raw);
  }
  if (!ci)
    return false;

  std::lock_guard<std::mutex> slock(host::g_DynSchemaMtx);
  const host::DynamicClassMeta *cm = host::EnsureDynamicClassMetaLocked(ci);
  return cm ? (cm->ancestor_hashes.find(class_hash) !=
               cm->ancestor_hashes.end())
            : false;
}

std::string_view Schema_GetClassName(dota::Handle target) {
  if (!target.IsValid())
    return {};
  if (host::g_Mock.enabled) {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    if (auto it = host::g_Runtime.unit_cache.find(target.raw);
        it != host::g_Runtime.unit_cache.end()) {
      return host::InternString(it->second.class_name);
    }
    if (auto it = host::g_Runtime.action_cache.find(target.raw);
        it != host::g_Runtime.action_cache.end()) {
      return host::InternString(it->second.IsItem() ? "C_DOTA_Item"
                                                    : "C_DOTABaseAbility");
    }
    if (host::g_Runtime.buff_cache.find(target.raw) !=
        host::g_Runtime.buff_cache.end()) {
      return host::InternString("CDOTA_Buff");
    }
    return std::string_view{"C_BaseEntity"};
  }

  void *raw = host::ResolveEntityFromHandleRaw(target);
  if (!raw)
    return {};
  const void *ci = host::GetEntityClassInfoSEH(raw);
  if (!ci)
    return std::string_view{"C_BaseEntity"};
  std::lock_guard<std::mutex> slock(host::g_DynSchemaMtx);
  const host::DynamicClassMeta *cm = host::EnsureDynamicClassMetaLocked(ci);
  return (cm && !cm->name.empty()) ? host::InternString(cm->name)
                                   : std::string_view{"C_BaseEntity"};
}

void *Schema_ResolveRawPtr(dota::Handle target) {
  return host::ResolveEntityFromHandleRaw(target);
}

dota::Handle Schema_HandleFromRawPtr(const void *raw_ptr) {
  return host::HandleFromRawPtrInternal(raw_ptr);
}

size_t Schema_FindEntitiesByClass(dota::Hash32 mod_hash,
                                  dota::Hash32 base_class_hash,
                                  std::span<dota::Handle> out_handles) {
  if (out_handles.empty())
    return 0;
  std::vector<dota::Handle> candidates;
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    candidates = host::g_Runtime.all_live_entities;
  }
  size_t written = 0;
  for (dota::Handle h : candidates) {
    if (written >= out_handles.size())
      break;
    if (base_class_hash == 0 || Schema_IsA(h, mod_hash, base_class_hash)) {
      out_handles[written++] = h;
    }
  }
  return written;
}

const dota::AbilityVData *
Data_FindAbilityVData(std::string_view /*ability_name*/) {
  return nullptr;
}

namespace {

// Talent deltas apply only while the owner has that talent ability learned
// (special_bonus_* abilities sit at level 1 once picked).
bool OwnerLearnedTalent(dota::Handle owner, dota::Hash32 talent_hash) {
  if (!owner.IsValid() || talent_hash == 0)
    return false;
  const dota::Handle talent = NPC_GetAbilityById(owner, talent_hash);
  return talent.IsValid() && Ability_GetLevel(talent) > 0;
}

} // namespace

float Data_EvalAbilitySpecial(dota::Handle ability, dota::Hash32 key_hash,
                              int32_t level_override) {
  if (!ability.IsValid() || key_hash == 0)
    return 0.0f;
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    if (auto it = host::g_Mock.actions.find(ability.raw);
        it != host::g_Mock.actions.end()) {
      if (auto sit = it->second.special_values.find(key_hash);
          sit != it->second.special_values.end()) {
        return sit->second;
      }
    }
  }

  // VPK AbilityValues table: identity is Hash(Ability_GetName(handle)),
  // keyed by the SpecialKey FNV-1a hash. Applies the talent/scepter/shard
  // delta runs when the owning unit exposes that state; otherwise the
  // per-level base run is authoritative.
  host::AbilitySpecialRowView row{};
  if (host::FindAbilitySpecialRow(dota::Hash(Ability_GetName(ability)),
                                  key_hash, &row)) {
    int32_t level =
        level_override >= 0 ? level_override : Ability_GetLevel(ability);
    if (level < 1)
      level = 1;
    float val = host::SampleAbilitySpecialSpan(row.base, level);
    const dota::Handle owner = Ability_GetOwnerNPC(ability);
    if (row.talent.count != 0 && OwnerLearnedTalent(owner, row.talent_hash)) {
      val += host::SampleAbilitySpecialSpan(row.talent, level);
    }
    if (row.scepter.count != 0 && NPC_HasScepter(owner)) {
      val += host::SampleAbilitySpecialSpan(row.scepter, level);
    }
    if (row.shard.count != 0 && NPC_HasShard(owner)) {
      val += host::SampleAbilitySpecialSpan(row.shard, level);
    }
    return val;
  }

  float val = 0.0f;
  const dota::Hash32 chain[1] = {key_hash};
  if (Schema_ReadField(ability, dota::Hash("client"), chain, &val,
                       sizeof(val))) {
    return val;
  }
  return 0.0f;
}

dota::Hash32 Data_GetRuntimeNameHash(dota::Handle obj) {
  if (!obj.IsValid())
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  if (auto it = host::g_Runtime.unit_cache.find(obj.raw);
      it != host::g_Runtime.unit_cache.end()) {
    return it->second.info.name_hash;
  }
  if (auto it = host::g_Runtime.action_cache.find(obj.raw);
      it != host::g_Runtime.action_cache.end()) {
    return it->second.name_hash;
  }
  if (auto it = host::g_Runtime.buff_cache.find(obj.raw);
      it != host::g_Runtime.buff_cache.end()) {
    return it->second.name_hash;
  }
  return 0;
}

dota::Handle Heroes_GetLocal() { return host::g_Runtime.local_hero; }
dota::Handle Heroes_GetTempestDouble() {
  return host::g_Runtime.tempest_double;
}

std::span<const dota::Handle> Heroes_GetAll() {
  return {host::g_Runtime.all_heroes.data(), host::g_Runtime.all_heroes.size()};
}

size_t Heroes_InRadius(dota::Vec3 center, float radius,
                       dota::Enum::TeamNum team, dota::Enum::TeamType type,
                       bool omit_illusions, bool omit_dormant,
                       dota::Handle *out_buf, size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  float r2 = radius * radius;
  size_t written = 0;
  for (dota::Handle h : host::g_Runtime.all_heroes) {
    if (written >= max_count)
      break;
    auto *b = host::GetOrBuildUnitBundle(h);
    if (!b || !b->info.is_alive)
      continue;
    if (omit_illusions && b->info.is_illusion)
      continue;
    if (omit_dormant && b->info.is_dormant)
      continue;
    if (type == dota::Enum::TeamType::Friend && b->info.team != team)
      continue;
    if (type == dota::Enum::TeamType::Enemy && b->info.team == team)
      continue;
    if (b->info.pos.DistanceSqr2D(center) <= r2) {
      out_buf[written++] = h;
    }
  }
  return written;
}

size_t Control_GetUnits(dota::Enum::UnitRole /*role_mask*/,
                        dota::Handle *out_buf, size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  size_t n = (std::min)(max_count, host::g_Runtime.controlled_units.size());
  for (size_t i = 0; i < n; ++i)
    out_buf[i] = host::g_Runtime.controlled_units[i];
  return n;
}

const dota::HeroInfo *Entity_GetSnapshot(dota::Handle ent) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(ent);
  return b ? &b->info : nullptr;
}

int32_t Entity_GetIndex(dota::Handle ent) {
  return ent.IsValid() ? static_cast<int32_t>(ent.Index()) : -1;
}

dota::EntityKind Entity_GetKind(dota::Handle ent) {
  const auto *info = Entity_GetSnapshot(ent);
  return info ? info->kind : dota::EntityKind::Unknown;
}

dota::Handle Entity_FromIndex(int32_t index) {
  if (index < 0 || index >= 0x8000)
    return {};
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    const uint32_t want = static_cast<uint32_t>(index);
    auto scan = [want](const auto &map) -> dota::Handle {
      for (const auto &entry : map) {
        dota::Handle h{entry.first};
        if (h.Index() == want)
          return h;
      }
      return {};
    };
    if (dota::Handle h = scan(host::g_Mock.units); h.IsValid())
      return h;
    if (dota::Handle h = scan(host::g_Mock.actions); h.IsValid())
      return h;
    if (dota::Handle h = scan(host::g_Mock.buffs); h.IsValid())
      return h;
    return {};
  }
  void *raw = host::ResolveEntityByIndexRaw(static_cast<uint32_t>(index));
  return raw ? host::HandleFromRawPtrInternal(raw) : dota::Handle{};
}

std::string_view Entity_GetClassName(dota::Handle ent) {
  return Schema_GetClassName(ent);
}

std::string_view Entity_GetUnitName(dota::Handle ent) {
  if (!ent.IsValid())
    return {};
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  if (auto *b = host::GetOrBuildUnitBundle(ent); b && !b->unit_name.empty()) {
    return host::InternString(b->unit_name);
  }
  if (auto ait = host::g_Runtime.action_names.find(ent.raw);
      ait != host::g_Runtime.action_names.end()) {
    return host::InternString(ait->second);
  }
  if (auto bit = host::g_Runtime.buff_cache.find(ent.raw);
      bit != host::g_Runtime.buff_cache.end()) {
    return host::InternString(bit->second.name);
  }
  return {};
}

dota::Enum::TeamNum Entity_GetTeamNum(dota::Handle ent) {
  const auto *info = Entity_GetSnapshot(ent);
  return info ? info->team : dota::Enum::TeamNum::None;
}

bool Entity_IsAlive(dota::Handle ent) {
  const auto *info = Entity_GetSnapshot(ent);
  return info ? info->is_alive : false;
}

bool Entity_IsDormant(dota::Handle ent) {
  const auto *info = Entity_GetSnapshot(ent);
  return info ? info->is_dormant : true;
}

int32_t Entity_GetHealth(dota::Handle ent) {
  const auto *info = Entity_GetSnapshot(ent);
  return info ? static_cast<int32_t>(info->hp) : 0;
}

int32_t Entity_GetMaxHealth(dota::Handle ent) {
  const auto *info = Entity_GetSnapshot(ent);
  return info ? static_cast<int32_t>(info->max_hp) : 0;
}

dota::Vec3 Entity_GetAbsOrigin(dota::Handle ent) {
  const auto *info = Entity_GetSnapshot(ent);
  if (info)
    return info->pos;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  for (const auto &t : host::g_Runtime.trees)
    if (t.id == ent)
      return t.pos;
  for (const auto &r : host::g_Runtime.runes)
    if (r.id == ent)
      return r.pos;
  for (const auto &p : host::g_Runtime.physical_items)
    if (p.id == ent)
      return p.pos;
  for (const auto &th : host::g_Runtime.thinkers)
    if (th.id == ent)
      return th.pos;
  for (const auto &w : host::g_Runtime.wards)
    if (w.id == ent)
      return w.pos;
  return {};
}

namespace seh {

dota::Handle ReadEntityOwner(void *raw) noexcept {
  dota::Handle h{};
  __try {
    h = static_cast<sdk::C_BaseEntity *>(raw)->m_hOwnerEntity().to_handle();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    h = {};
  }
  return h;
}

int32_t ReadHealthBarOffset(void *raw, bool check_override) noexcept {
  int32_t off = 150;
  __try {
    auto *unit = static_cast<sdk::C_DOTA_BaseNPC *>(raw);
    if (check_override && unit->m_iTeamNum() != 2 && unit->m_iTeamNum() != 3) {
      int32_t ov = unit->m_nHealthBarOffsetOverride();
      if (ov > 0)
        return ov;
    }
    int32_t base_off = unit->m_iHealthBarOffset();
    if (base_off > 0)
      off = base_off;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    off = 150;
  }
  return off;
}

float ReadAbilityChannelStart(void *raw) noexcept {
  float ch_start = 0.0f;
  __try {
    ch_start =
        static_cast<sdk::C_DOTABaseAbility *>(raw)->m_flChannelStartTime();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    ch_start = 0.0f;
  }
  return ch_start;
}

int32_t ReadItemCharges(void *raw) noexcept {
  int32_t ch = 0;
  __try {
    ch = static_cast<sdk::C_DOTA_Item *>(raw)->m_iCurrentCharges();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    ch = 0;
  }
  return ch;
}

int32_t ReadItemPurchasedPrice(void *raw) noexcept {
  int32_t price = 0;
  __try {
    price = static_cast<sdk::C_DOTA_Item *>(raw)->m_nPurchasedPrice();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    price = 0;
  }
  return price;
}

int32_t ReadNpcPlayerOwnerId(void *raw) noexcept {
  int32_t pid = -1;
  __try {
    auto *npc = static_cast<sdk::C_DOTA_BaseNPC *>(raw);
    if (const void *pid_ptr = npc->m_nPlayerOwnerID()) {
      std::memcpy(&pid, pid_ptr, sizeof(pid));
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    pid = -1;
  }
  return pid;
}

bool ReadControllerCursor(void *raw, int32_t *out_cx,
                          int32_t *out_cy) noexcept {
  bool ok = false;
  __try {
    if (const int32_t *c =
            static_cast<sdk::C_DOTAPlayerController *>(raw)->m_iCursor()) {
      *out_cx = c[0];
      *out_cy = c[1];
      ok = true;
    }
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    ok = false;
  }
  return ok;
}

void ReadControllerDrawPos(void *raw, dota::Vec3 *out) noexcept {
  *out = {};
  __try {
    *out = static_cast<sdk::C_DOTAPlayerController *>(raw)
               ->m_vLastFreeDrawPosition();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    *out = {};
  }
}

dota::Handle ReadControllerQueryUnit(void *raw) noexcept {
  dota::Handle h{};
  __try {
    h = static_cast<sdk::C_DOTAPlayerController *>(raw)
            ->m_hSpectatorQueryUnit()
            .to_handle();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    h = {};
  }
  return h;
}

float ReadControllerCameraZoom(void *raw) noexcept {
  float zoom = 0.0f;
  __try {
    zoom =
        static_cast<sdk::C_DOTAPlayerController *>(raw)->m_flCameraZoomAmount();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    zoom = 0.0f;
  }
  return zoom;
}

void WriteControllerCameraZoom(void *raw, float dist) noexcept {
  __try {
    static_cast<sdk::C_DOTAPlayerController *>(raw)->m_flCameraZoomAmount() =
        dist;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

dota::Handle ReadBuffAuraOwner(const void *raw) noexcept {
  dota::Handle owner{};
  __try {
    owner =
        static_cast<const sdk::CDOTA_Buff *>(raw)->m_hAuraOwner().to_handle();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    owner = {};
  }
  return owner;
}

} // namespace seh

dota::Handle Entity_GetOwner(dota::Handle ent) {
  if (!ent.IsValid())
    return {};
  if (host::g_Mock.enabled) {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    if (auto ait = host::g_Runtime.action_cache.find(ent.raw);
        ait != host::g_Runtime.action_cache.end()) {
      return ait->second.owner;
    }
    for (const auto &w : host::g_Runtime.wards) {
      if (w.id == ent)
        return w.owner;
    }
    for (const auto &th : host::g_Runtime.thinkers) {
      if (th.id == ent)
        return th.caster;
    }
    dota::Handle owner{};
    const dota::Hash32 chain[1] = {dota::Hash("m_hOwnerEntity")};
    sdk::CHandle ch{};
    if (Schema_ReadField(ent, dota::Hash("client"), chain, &ch, sizeof(ch)))
      owner = ch.to_handle();
    return owner;
  }
  void *raw = host::ResolveEntityFromHandleRaw(ent);
  return raw ? seh::ReadEntityOwner(raw) : dota::Handle{};
}

float NPC_GetMana(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? info->mana : 0.0f;
}

float NPC_GetMaxMana(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? info->max_mana : 0.0f;
}

float NPC_GetHealthRegen(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? info->hp_regen : 0.0f;
}

float NPC_GetManaRegen(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? info->mana_regen : 0.0f;
}

float NPC_GetMoveSpeed(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? info->move_speed : 0.0f;
}

int32_t NPC_GetAttackRange(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? static_cast<int32_t>(info->attack_range) : 0;
}

float NPC_GetHullRadius(dota::Handle npc) {
  float radius = 0.0f;
  const dota::Hash32 chain[1] = {dota::Hash("m_flHullRadius")};
  if (Schema_ReadField(npc, dota::Hash("client"), chain, &radius,
                       sizeof(radius)) &&
      radius > 0.0f) {
    return radius;
  }
  return 32.0f;
}

int32_t NPC_GetHealthBarOffset(dota::Handle npc, bool check_override) {
  if (host::g_Mock.enabled) {
    if (check_override) {
      int32_t ov = 0;
      const dota::Hash32 chain[1] = {dota::Hash("m_nHealthBarOffsetOverride")};
      if (Schema_ReadField(npc, dota::Hash("client"), chain, &ov, sizeof(ov)) &&
          ov > 0)
        return ov;
    }
    int32_t base_off = 0;
    const dota::Hash32 chain[1] = {dota::Hash("m_iHealthBarOffset")};
    if (Schema_ReadField(npc, dota::Hash("client"), chain, &base_off,
                         sizeof(base_off)) &&
        base_off > 0) {
      return base_off;
    }
    return 150;
  }
  void *raw = host::ResolveEntityFromHandleRaw(npc);
  return raw ? seh::ReadHealthBarOffset(raw, check_override) : 150;
}

bool NPC_HasState(dota::Handle npc, dota::Enum::ModifierState state) {
  const auto *info = Entity_GetSnapshot(npc);
  if (!info)
    return false;
  uint64_t mask = 1ULL << static_cast<uint32_t>(state);
  return (static_cast<uint64_t>(info->states) & mask) != 0;
}

bool NPC_IsRunning(dota::Handle npc) {
  if (host::g_Mock.enabled) {
    bool moving = false;
    const dota::Hash32 chain[1] = {dota::Hash("m_bIsMoving")};
    Schema_ReadField(npc, dota::Hash("client"), chain, &moving, sizeof(moving));
    return moving;
  }
  void *raw = host::ResolveEntityFromHandleRaw(npc);
  if (!raw)
    return false;
  bool moving = false;
  __try {
    moving = static_cast<sdk::C_DOTA_BaseNPC *>(raw)->m_bIsMoving();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return moving;
}

bool NPC_IsChannelling(dota::Handle npc) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b)
    return false;
  if (host::g_Mock.enabled) {
    for (const auto &act : b->actions) {
      if (act.is_in_phase &&
          dota::HasFlag(act.behavior, dota::AbilityBehavior::Channelled))
        return true;
    }
    return false;
  }
  for (dota::Handle ab_h : b->abilities) {
    void *raw = host::ResolveEntityFromHandleRaw(ab_h);
    if (raw && seh::ReadAbilityChannelStart(raw) > 0.0f)
      return true;
  }
  return false;
}

bool NPC_IsVisibleToEnemies(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? (info->visible_by_teams != 0) : false;
}

bool NPC_IsIllusion(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? info->is_illusion : false;
}

bool NPC_IsClone(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? info->is_clone : false;
}

dota::Handle NPC_GetOriginalHero(dota::Handle npc) {
  const auto *info = Entity_GetSnapshot(npc);
  return info ? info->real_hero_id : dota::Handle{};
}

dota::Vec3 NPC_PredictPos(dota::Handle npc, float time_ahead,
                          bool /*clamp_path*/) {
  dota::Vec3 pos = Entity_GetAbsOrigin(npc);
  if (host::g_Mock.enabled) {
    dota::Vec3 vel{};
    const dota::Hash32 chain[1] = {dota::Hash("m_vecAbsVelocity")};
    if (Schema_ReadField(npc, dota::Hash("client"), chain, &vel, sizeof(vel))) {
      return pos + vel * time_ahead;
    }
    if (const auto *info = Entity_GetSnapshot(npc);
        info && NPC_IsRunning(npc)) {
      float rad = info->yaw * (3.14159265358979323846f / 180.0f);
      return pos + dota::Vec3{std::cos(rad), std::sin(rad), 0.0f} *
                       (info->move_speed * time_ahead);
    }
    return pos;
  }
  void *raw = host::ResolveEntityFromHandleRaw(npc);
  if (!raw)
    return pos;
  dota::Vec3 vel{};
  __try {
    vel = static_cast<sdk::C_BaseEntity *>(raw)->m_vecAbsVelocity();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return pos + vel * time_ahead;
}

dota::Vec3 NPC_GetBonePos(dota::Handle npc, std::string_view /*bone_name*/) {
  return Entity_GetAbsOrigin(npc);
}

dota::Handle NPC_GetItemById(dota::Handle npc, dota::Hash32 item_id_hash,
                             bool only_active_slots) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b)
    return {};
  for (const auto &act : b->actions) {
    if (!dota::HasFlag(act.behavior, dota::AbilityBehavior::Item))
      continue;
    if (only_active_slots && (act.is_in_backpack || act.is_in_stash))
      continue;
    if (act.name_hash == item_id_hash)
      return act.id;
  }
  return {};
}

dota::Handle NPC_GetItem(dota::Handle npc, std::string_view name,
                         bool only_active_slots) {
  return NPC_GetItemById(npc, dota::Hash(name), only_active_slots);
}

dota::Handle NPC_GetItemByIndex(dota::Handle npc, int32_t slot) {
  if (slot < 0)
    return {};
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b || static_cast<size_t>(slot) >= b->items.size())
    return {};
  return b->items[static_cast<size_t>(slot)];
}

dota::Handle NPC_GetAbilityById(dota::Handle npc,
                                dota::Hash32 ability_id_hash) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b)
    return {};
  for (const auto &act : b->actions) {
    if (dota::HasFlag(act.behavior, dota::AbilityBehavior::Item))
      continue;
    if (act.name_hash == ability_id_hash)
      return act.id;
  }
  return {};
}

dota::Handle NPC_GetAbility(dota::Handle npc, std::string_view name) {
  return NPC_GetAbilityById(npc, dota::Hash(name));
}

dota::Handle NPC_GetAbilityByIndex(dota::Handle npc, int32_t index) {
  if (index < 0)
    return {};
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b || static_cast<size_t>(index) >= b->abilities.size())
    return {};
  return b->abilities[static_cast<size_t>(index)];
}

dota::Handle NPC_GetModifierById(dota::Handle npc, dota::Hash32 buff_id_hash) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b)
    return {};
  for (dota::Handle bh : b->buffs) {
    if (auto it = host::g_Runtime.buff_cache.find(bh.raw);
        it != host::g_Runtime.buff_cache.end()) {
      if (it->second.name_hash == buff_id_hash)
        return bh;
    }
  }
  return {};
}

bool NPC_HasModifierById(dota::Handle npc, dota::Hash32 buff_id_hash) {
  return NPC_GetModifierById(npc, buff_id_hash).IsValid();
}

dota::Handle NPC_GetModifier(dota::Handle npc, std::string_view name) {
  return NPC_GetModifierById(npc, dota::Hash(name));
}

std::span<const dota::ActionInfo> NPC_GetAllActions(dota::Handle npc) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b)
    return {};
  return {b->actions.data(), b->actions.size()};
}

size_t NPC_GetAbilities(dota::Handle npc, dota::Handle *out_buf,
                        size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b)
    return 0;
  size_t n = (std::min)(max_count, b->abilities.size());
  for (size_t i = 0; i < n; ++i)
    out_buf[i] = b->abilities[i];
  return n;
}

size_t NPC_GetItems(dota::Handle npc, dota::Handle *out_buf, size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b)
    return 0;
  size_t n = (std::min)(max_count, b->items.size());
  for (size_t i = 0; i < n; ++i)
    out_buf[i] = b->items[i];
  return n;
}

size_t NPC_GetModifiers(dota::Handle npc, dota::Handle *out_buf,
                        size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto *b = host::GetOrBuildUnitBundle(npc);
  if (!b)
    return 0;
  size_t n = (std::min)(max_count, b->buffs.size());
  for (size_t i = 0; i < n; ++i)
    out_buf[i] = b->buffs[i];
  return n;
}

int32_t Hero_GetCurrentLevel(dota::Handle hero) {
  const auto *info = Entity_GetSnapshot(hero);
  return info ? static_cast<int32_t>(info->level) : 0;
}

int32_t Hero_GetAbilityPoints(dota::Handle hero) {
  if (host::g_Mock.enabled) {
    int32_t ap = 0;
    const dota::Hash32 chain[1] = {dota::Hash("m_iAbilityPoints")};
    Schema_ReadField(hero, dota::Hash("client"), chain, &ap, sizeof(ap));
    return ap;
  }
  void *raw = host::ResolveEntityFromHandleRaw(hero);
  if (!raw)
    return 0;
  int32_t ap = 0;
  __try {
    ap = static_cast<sdk::C_DOTA_BaseNPC_Hero *>(raw)->m_iAbilityPoints();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return ap;
}

float Hero_GetStrengthTotal(dota::Handle hero) {
  const auto *info = Entity_GetSnapshot(hero);
  return info ? info->str : 0.0f;
}

float Hero_GetAgilityTotal(dota::Handle hero) {
  const auto *info = Entity_GetSnapshot(hero);
  return info ? info->agi : 0.0f;
}

float Hero_GetIntellectTotal(dota::Handle hero) {
  const auto *info = Entity_GetSnapshot(hero);
  return info ? info->intel : 0.0f;
}

int32_t Hero_GetRecentDamage(dota::Handle hero) {
  if (host::g_Mock.enabled) {
    int32_t rd = 0;
    const dota::Hash32 chain[1] = {dota::Hash("m_iRecentDamage")};
    Schema_ReadField(hero, dota::Hash("client"), chain, &rd, sizeof(rd));
    return rd;
  }
  void *raw = host::ResolveEntityFromHandleRaw(hero);
  if (!raw)
    return 0;
  int32_t rd = 0;
  __try {
    rd = static_cast<sdk::C_DOTA_BaseNPC_Hero *>(raw)->m_iRecentDamage();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return rd;
}

int32_t Hero_GetFacetID(dota::Handle hero) {
  if (!hero.IsValid())
    return 0;
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    if (auto it = host::g_Runtime.unit_cache.find(hero.raw);
        it != host::g_Runtime.unit_cache.end()) {
      if (it->second.facet_id != 0)
        return it->second.facet_id;
    }
  }
  int32_t fk = 0;
  const dota::Hash32 chain[1] = {dota::Hash("m_iHeroFacetKey")};
  Schema_ReadField(hero, dota::Hash("client"), chain, &fk, sizeof(fk));
  return fk;
}

const dota::ActionInfo *Ability_GetSnapshot(dota::Handle ab) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.action_cache.find(ab.raw);
  return (it != host::g_Runtime.action_cache.end()) ? &it->second : nullptr;
}

std::string_view Ability_GetName(dota::Handle ab) {
  if (!ab.IsValid())
    return {};
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  if (auto it = host::g_Runtime.action_names.find(ab.raw);
      it != host::g_Runtime.action_names.end()) {
    return host::InternString(it->second);
  }
  return {};
}

int32_t Ability_GetLevel(dota::Handle ab) {
  if (const auto *snap = Ability_GetSnapshot(ab);
      snap && host::g_Mock.enabled) {
    return static_cast<int32_t>(snap->level);
  }
  void *raw = host::ResolveEntityFromHandleRaw(ab);
  if (!raw) {
    const auto *snap = Ability_GetSnapshot(ab);
    return snap ? static_cast<int32_t>(snap->level) : 0;
  }
  int32_t lvl = 0;
  __try {
    lvl = static_cast<sdk::C_DOTABaseAbility *>(raw)->m_iLevel();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return lvl;
}

bool Ability_IsReady(dota::Handle ab) {
  const auto *snap = Ability_GetSnapshot(ab);
  return snap ? snap->is_ready : false;
}

bool Ability_IsCastable(dota::Handle ab, float owner_mana) {
  if (host::g_Mock.enabled) {
    const auto *snap = Ability_GetSnapshot(ab);
    if (!snap || snap->level == 0 || snap->is_hidden || snap->cd_rem > 0.0f)
      return false;
    if (owner_mana >= 0.0f && owner_mana < snap->mana_cost)
      return false;
    return true;
  }
  void *raw = host::ResolveEntityFromHandleRaw(ab);
  if (!raw)
    return false;
  bool ok = false;
  __try {
    auto *a = static_cast<sdk::C_DOTABaseAbility *>(raw);
    ok = (a->m_iLevel() > 0 && !a->m_bHidden() &&
          a->m_fCooldown() <= host::g_Runtime.game_time &&
          (owner_mana < 0.0f ||
           owner_mana >= static_cast<float>(a->m_iManaCost())));
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    ok = false;
  }
  return ok;
}

bool Ability_IsChannelling(dota::Handle ab) {
  if (host::g_Mock.enabled) {
    const auto *snap = Ability_GetSnapshot(ab);
    return snap && snap->is_in_phase &&
           dota::HasFlag(snap->behavior, dota::AbilityBehavior::Channelled);
  }
  void *raw = host::ResolveEntityFromHandleRaw(ab);
  if (!raw)
    return false;
  float cs = 0.0f;
  __try {
    cs = static_cast<sdk::C_DOTABaseAbility *>(raw)->m_flChannelStartTime();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return cs > 0.0f;
}

bool Ability_IsInAbilityPhase(dota::Handle ab) {
  if (const auto *snap = Ability_GetSnapshot(ab);
      snap && host::g_Mock.enabled) {
    return snap->is_in_phase;
  }
  void *raw = host::ResolveEntityFromHandleRaw(ab);
  if (!raw)
    return false;
  bool res = false;
  __try {
    res = static_cast<sdk::C_DOTABaseAbility *>(raw)->m_bInAbilityPhase();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return res;
}

bool Ability_IsHidden(dota::Handle ab) {
  if (const auto *snap = Ability_GetSnapshot(ab);
      snap && host::g_Mock.enabled) {
    return snap->is_hidden;
  }
  void *raw = host::ResolveEntityFromHandleRaw(ab);
  if (!raw)
    return false;
  bool res = false;
  __try {
    res = static_cast<sdk::C_DOTABaseAbility *>(raw)->m_bHidden();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return res;
}

float Ability_GetCooldown(dota::Handle ab) {
  if (const auto *snap = Ability_GetSnapshot(ab);
      snap && host::g_Mock.enabled) {
    return (std::max)(0.0f, snap->cd_rem);
  }
  void *raw = host::ResolveEntityFromHandleRaw(ab);
  if (!raw) {
    const auto *snap = Ability_GetSnapshot(ab);
    return snap ? (std::max)(0.0f, snap->cd_rem) : 0.0f;
  }
  float cd = 0.0f;
  __try {
    cd = (std::max)(0.0f,
                    static_cast<sdk::C_DOTABaseAbility *>(raw)->m_fCooldown() -
                        host::g_Runtime.game_time);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return cd;
}

float Ability_GetCooldownTotal(dota::Handle ab) {
  float cd_len = 0.0f;
  const dota::Hash32 chain[1] = {dota::Hash("m_flCooldownLength")};
  if (Schema_ReadField(ab, dota::Hash("client"), chain, &cd_len,
                       sizeof(cd_len))) {
    return (std::max)(0.0f, cd_len);
  }
  if (const auto *snap = Ability_GetSnapshot(ab))
    return (std::max)(0.0f, snap->cd_max);
  return 0.0f;
}

int32_t Ability_GetCurrentCharges(dota::Handle ab) {
  int32_t charges = 0;
  const dota::Hash32 chain[1] = {dota::Hash("m_nAbilityCurrentCharges")};
  if (Schema_ReadField(ab, dota::Hash("client"), chain, &charges,
                       sizeof(charges))) {
    return charges;
  }
  // Item-backed handles (items also expose charges through this ABI).
  const dota::Hash32 item_chain[1] = {dota::Hash("m_iCurrentCharges")};
  if (Schema_ReadField(ab, dota::Hash("client"), item_chain, &charges,
                       sizeof(charges))) {
    return charges;
  }
  return 0;
}

int32_t Ability_GetMaxCharges(dota::Handle ab) {
  const float raw =
      Data_EvalAbilitySpecial(ab, dota::Hash("AbilityCharges"), -1);
  return raw > 0.0f ? static_cast<int32_t>(raw + 0.5f) : 0;
}

float Ability_GetManaCost(dota::Handle ab) {
  if (const auto *snap = Ability_GetSnapshot(ab);
      snap && host::g_Mock.enabled) {
    return snap->mana_cost;
  }
  void *raw = host::ResolveEntityFromHandleRaw(ab);
  if (!raw) {
    const auto *snap = Ability_GetSnapshot(ab);
    return snap ? snap->mana_cost : 0.0f;
  }
  float mc = 0.0f;
  __try {
    mc = static_cast<float>(
        static_cast<sdk::C_DOTABaseAbility *>(raw)->m_iManaCost());
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return mc;
}

float Ability_GetCastRange(dota::Handle ab) {
  const auto *snap = Ability_GetSnapshot(ab);
  if (snap && snap->cast_range > 0.0f)
    return snap->cast_range;
  return Data_EvalAbilitySpecial(ab, dota::Hash("AbilityCastRange"), -1);
}

float Ability_GetCastPoint(dota::Handle ab) {
  if (const auto *snap = Ability_GetSnapshot(ab);
      snap && host::g_Mock.enabled) {
    return snap->cast_point;
  }
  void *raw = host::ResolveEntityFromHandleRaw(ab);
  if (!raw) {
    const auto *snap = Ability_GetSnapshot(ab);
    return snap ? snap->cast_point : 0.0f;
  }
  float cp = 0.0f;
  __try {
    cp = static_cast<sdk::C_DOTABaseAbility *>(raw)->m_flOverrideCastPoint();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return cp;
}

uint64_t Ability_GetBehavior(dota::Handle ab) {
  const auto *snap = Ability_GetSnapshot(ab);
  return snap ? static_cast<uint64_t>(snap->behavior) : 0ULL;
}

dota::Handle Ability_GetOwnerNPC(dota::Handle ab) {
  const auto *snap = Ability_GetSnapshot(ab);
  return snap ? snap->owner : Entity_GetOwner(ab);
}

int32_t Item_GetCurrentCharges(dota::Handle it) {
  if (host::g_Mock.enabled) {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    if (auto cit = host::g_Runtime.action_charges.find(it.raw);
        cit != host::g_Runtime.action_charges.end()) {
      return cit->second;
    }
    return 0;
  }
  void *raw = host::ResolveEntityFromHandleRaw(it);
  return raw ? seh::ReadItemCharges(raw) : 0;
}

int32_t Item_GetSecondaryCharges(dota::Handle it) {
  if (host::g_Mock.enabled) {
    int32_t sec = 0;
    const dota::Hash32 chain[1] = {dota::Hash("m_iSecondaryCharges")};
    Schema_ReadField(it, dota::Hash("client"), chain, &sec, sizeof(sec));
    return sec;
  }
  void *raw = host::ResolveEntityFromHandleRaw(it);
  if (!raw)
    return 0;
  int32_t ch = 0;
  __try {
    ch = static_cast<sdk::C_DOTA_Item *>(raw)->m_iSecondaryCharges();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return ch;
}

int32_t Item_GetCost(dota::Handle it) {
  if (!it.IsValid())
    return 0;
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    if (auto cit = host::g_Runtime.action_costs.find(it.raw);
        cit != host::g_Runtime.action_costs.end()) {
      if (cit->second > 0)
        return cit->second;
    }
    if (auto ait = host::g_Runtime.action_cache.find(it.raw);
        ait != host::g_Runtime.action_cache.end()) {
      int32_t c = host::LookupCanonicalItemCost(ait->second.name_hash);
      if (c > 0)
        return c;
    }
  }
  if (!host::g_Mock.enabled) {
    if (void *raw = host::ResolveEntityFromHandleRaw(it)) {
      int32_t price = seh::ReadItemPurchasedPrice(raw);
      if (price > 0)
        return price;
    }
  }
  return 0;
}

int32_t Item_GetSlot(dota::Handle it) {
  const auto *snap = Ability_GetSnapshot(it);
  return snap ? static_cast<int32_t>(snap->slot) : -1;
}

bool Item_IsCombineLocked(dota::Handle it) {
  if (host::g_Mock.enabled) {
    bool v = false;
    const dota::Hash32 chain[1] = {dota::Hash("m_bCombineLocked")};
    Schema_ReadField(it, dota::Hash("client"), chain, &v, sizeof(v));
    return v;
  }
  void *raw = host::ResolveEntityFromHandleRaw(it);
  if (!raw)
    return false;
  bool v = false;
  __try {
    v = static_cast<sdk::C_DOTA_Item *>(raw)->m_bCombineLocked();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return v;
}

bool Item_IsDisassemblable(dota::Handle it) {
  if (host::g_Mock.enabled) {
    bool v = false;
    const dota::Hash32 chain[1] = {dota::Hash("m_bDisassemblable")};
    Schema_ReadField(it, dota::Hash("client"), chain, &v, sizeof(v));
    return v;
  }
  void *raw = host::ResolveEntityFromHandleRaw(it);
  if (!raw)
    return false;
  bool v = false;
  __try {
    v = static_cast<sdk::C_DOTA_Item *>(raw)->m_bDisassemblable();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return v;
}

bool Item_IsItemEnabled(dota::Handle it) {
  if (host::g_Mock.enabled) {
    bool v = true;
    const dota::Hash32 chain[1] = {dota::Hash("m_bItemEnabled")};
    Schema_ReadField(it, dota::Hash("client"), chain, &v, sizeof(v));
    return v;
  }
  void *raw = host::ResolveEntityFromHandleRaw(it);
  if (!raw)
    return false;
  bool v = false;
  __try {
    v = static_cast<sdk::C_DOTA_Item *>(raw)->m_bItemEnabled();
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
  return v;
}

// ==================== Modifier_* Implementations ====================

std::string_view Modifier_GetName(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  return (it != host::g_Runtime.buff_cache.end())
             ? host::InternString(it->second.name)
             : std::string_view{};
}

float Modifier_GetDuration(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  return (it != host::g_Runtime.buff_cache.end()) ? it->second.duration : 0.0f;
}

float Modifier_GetDieTime(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  return (it != host::g_Runtime.buff_cache.end()) ? it->second.die_time : 0.0f;
}

float Modifier_GetRemainingTime(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  if (it == host::g_Runtime.buff_cache.end())
    return 0.0f;
  if (it->second.die_time > 0.0f) {
    return (std::max)(0.0f, it->second.die_time - host::g_Runtime.game_time);
  }
  return it->second.duration > 0.0f ? it->second.duration : 0.0f;
}

int32_t Modifier_GetStackCount(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  return (it != host::g_Runtime.buff_cache.end()) ? it->second.stacks : 0;
}

bool Modifier_IsDebuff(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  return (it != host::g_Runtime.buff_cache.end()) ? it->second.is_debuff
                                                  : false;
}

dota::Handle Modifier_GetAbility(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  return (it != host::g_Runtime.buff_cache.end()) ? it->second.ability
                                                  : dota::Handle{};
}

dota::Handle Modifier_GetCaster(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  return (it != host::g_Runtime.buff_cache.end()) ? it->second.caster
                                                  : dota::Handle{};
}

dota::Handle Modifier_GetParent(dota::Handle mod) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.buff_cache.find(mod.raw);
  return (it != host::g_Runtime.buff_cache.end()) ? it->second.parent
                                                  : dota::Handle{};
}

dota::Handle Modifier_GetAuraOwner(dota::Handle mod) {
  const void *live = nullptr;
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    auto it = host::g_Runtime.buff_cache.find(mod.raw);
    if (it == host::g_Runtime.buff_cache.end())
      return {};
    live = it->second.live_ptr;
  }
  return live ? seh::ReadBuffAuraOwner(live) : dota::Handle{};
}

void Order_Submit(const dota::OrderEvent &order, int32_t /*priority*/,
                  uint32_t /*ttl_ms*/) {
  NoteWorkerThreadMutation("Order_Submit");
  {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    if (!order.is_from_script && order.issuer.IsValid()) {
      host::g_Runtime.last_manual_order_time[order.issuer.raw] =
          host::g_Runtime.game_time;
    }
    if (host::g_Runtime.orders_tick_id != host::g_Runtime.tick_count) {
      host::g_Runtime.orders_tick_id = host::g_Runtime.tick_count;
      host::g_Runtime.orders_this_tick = 0;
    }
    ++host::g_Runtime.orders_this_tick;
  }
  // Legacy script hook: OnPrepareUnitOrders shares the order pipeline.
  // Payload is compatible (OrderType == UnitOrder); mutations propagate into
  // the effective order and Consume swallows it, same as returning false.
  dota::OrderEvent eff = order;
  dota::PrepareOrderEvent pev{};
  pev.order = eff.order;
  pev.target = dota::CEntity(eff.target_unit);
  pev.position = eff.target_pos;
  pev.ability = dota::CAbility(eff.ability);
  pev.npc = dota::CNPC(eff.issuer);
  pev.queue = eff.queue;
  pev.showEffects = eff.show_effects;
  if (host::GetEventBus().Publish(dota::Hash64Str("OnPrepareUnitOrders"), &pev,
                                  sizeof(pev)) == dota::Enum::Flow::Consume) {
    return;
  }
  eff.order = pev.order;
  eff.target_unit = pev.target.Id();
  eff.target_pos = pev.position;
  eff.ability = pev.ability.Id();
  eff.queue = pev.queue;
  eff.show_effects = pev.showEffects;
  dota::OrderPayload payload{};
  payload.type = eff.order;
  payload.issuer = dota::CNPC(eff.issuer);
  payload.target = dota::CNPC(eff.target_unit);
  payload.target_pos = eff.target_pos;
  payload.ability = dota::CAbility(eff.ability);
  payload.queue = eff.queue;
  if (host::GetEventBus().Publish(dota::Hash64Str("OnOrderIntercept"), &payload,
                                  sizeof(payload)) ==
      dota::Enum::Flow::Consume) {
    return;
  }
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    host::g_Mock.recorded_orders.push_back(eff);
  }
}

void Order_SetHumanizerMode(dota::HumanizerMode /*mode*/) {}

dota::SpatialAoEResult
Spatial_BestCircleAoE(dota::Vec3 origin, float cast_range, float radius,
                      std::span<const dota::Handle> candidates) {
  dota::SpatialAoEResult best{};
  if (candidates.empty())
    return best;
  for (dota::Handle ch : candidates) {
    dota::Vec3 pos = Entity_GetAbsOrigin(ch);
    if (pos.Dist2D(origin) > cast_range)
      continue;
    int32_t hits = 0;
    for (dota::Handle other : candidates) {
      if (Entity_GetAbsOrigin(other).Dist2D(pos) <= radius)
        ++hits;
    }
    if (hits > best.hit_count) {
      best.hit_count = hits;
      best.cast_pos = pos;
    }
  }
  return best;
}

dota::SpatialAoEResult
Spatial_BestRectAoE(dota::Vec3 origin, float cast_range, float length,
                    float width, std::span<const dota::Handle> candidates) {
  (void)length;
  return Spatial_BestCircleAoE(origin, cast_range, width * 0.5f, candidates);
}

dota::SpatialAoEResult
Spatial_BestVectorAoE(dota::Vec3 origin, float cast_range, float length,
                      float width, std::span<const dota::Handle> candidates) {
  auto res = Spatial_BestRectAoE(origin, cast_range, length, width, candidates);
  if (candidates.size() >= 2) {
    res.end_pos = Entity_GetAbsOrigin(candidates[1]);
  } else {
    res.end_pos = res.cast_pos + dota::Vec3{length, 0.0f, 0.0f};
  }
  return res;
}

uint64_t GridNav_CreateNpcMap(std::span<const dota::Handle> excluded,
                              bool /*include_temp_trees*/) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  uint64_t id = host::g_Runtime.next_grid_map++;
  host::g_Runtime.grid_npc_maps[id].assign(excluded.begin(), excluded.end());
  return id;
}

void GridNav_ReleaseNpcMap(uint64_t map_handle) {
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  host::g_Runtime.grid_npc_maps.erase(map_handle);
}

bool GridNav_IsTraversable(dota::Vec3 pos) {
  std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
  for (const auto &obs : host::g_Omni.obstacles) {
    if (obs.kind == 0 && pos.Dist2D(obs.p1) < obs.radius)
      return false;
    if (obs.kind == 2 && host::PointInPoly2D(pos, obs.poly))
      return false;
  }
  return true;
}

std::span<const dota::Vec3> GridNav_BuildPath(dota::Vec3 start, dota::Vec3 end,
                                              bool /*ignore_trees*/,
                                              uint64_t /*map_handle*/) {
  static thread_local std::array<dota::Vec3, 2> s_path{};
  s_path[0] = start;
  s_path[1] = end;
  return {s_path.data(), 2};
}

bool Sim_Capture(dota::Handle center, float radius, void *buf_8kb) {
  if (!buf_8kb)
    return false;
  std::memset(buf_8kb, 0, 8192);
  auto *hdr = static_cast<host::SimStateHeader *>(buf_8kb);
  hdr->center = center;
  hdr->radius = radius;
  return true;
}

void Sim_InjectAction(void *buf_8kb, dota::Handle act, dota::Handle /*target*/,
                      dota::Vec3 /*pos*/) {
  if (!buf_8kb)
    return;
  auto *hdr = static_cast<host::SimStateHeader *>(buf_8kb);
  if (act.IsValid())
    hdr->accumulated_dmg += 120.0f;
}

void Sim_Step(void *buf_8kb, float duration, uint8_t /*adversary_lvl*/) {
  if (!buf_8kb)
    return;
  auto *hdr = static_cast<host::SimStateHeader *>(buf_8kb);
  hdr->elapsed += duration;
}

dota::EvalMetrics Sim_Evaluate(const void *buf_8kb, dota::Handle /*target*/,
                               const dota::RiskProfile &prof) {
  if (!buf_8kb)
    return {};
  const auto *hdr = static_cast<const host::SimStateHeader *>(buf_8kb);
  dota::EvalMetrics m{};
  m.expected_value = (hdr->accumulated_dmg * 0.25f) - prof.risk_aversion * 5.0f;
  m.kill_prob = hdr->accumulated_dmg > 200.0f ? 0.65f : 0.25f;
  m.survival_prob = 0.90f;
  return m;
}

void Jobs_ParallelFor(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
                      void *ctx) {
  host::g_JobSystem.ParallelFor(count, fn, ctx);
}

void Jobs_EnqueueAsync(void (*fn)(void *ctx), void *ctx, uint64_t owner_token) {
  if (owner_token != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      env->owner_token.store(owner_token, std::memory_order_relaxed);
  }
  host::g_JobSystem.EnqueueAsync(fn, ctx, owner_token);
}

void Jobs_EnqueueMainTick(void (*fn)(void *ctx), void *ctx,
                          uint64_t owner_token) {
  if (owner_token != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      env->owner_token.store(owner_token, std::memory_order_relaxed);
  }
  host::g_JobSystem.EnqueueMainTick(fn, ctx, owner_token);
}

void Jobs_CancelByOwner(uint64_t owner_token) {
  LARGE_INTEGER qpf{}, t0{};
  QueryPerformanceFrequency(&qpf);
  QueryPerformanceCounter(&t0);
  host::g_JobSystem.CancelByOwner(owner_token);
  LARGE_INTEGER t1{};
  QueryPerformanceCounter(&t1);
  const uint64_t elapsed_us =
      (qpf.QuadPart > 0) ? (static_cast<uint64_t>(t1.QuadPart - t0.QuadPart) *
                            1'000'000ULL / static_cast<uint64_t>(qpf.QuadPart))
                         : 0ULL;
  char msg[192]{};
  std::snprintf(msg, sizeof(msg),
                "[Fentanyl] CancelByOwner owner=0x%llX elapsed_us=%llu\n",
                static_cast<unsigned long long>(owner_token),
                static_cast<unsigned long long>(elapsed_us));
  OutputDebugStringA(msg);
  dota::FlightRecordEntry rec{};
  rec.tick = host::g_Runtime.tick_count;
  rec.game_time = host::g_Runtime.game_time;
  rec.category = 2; // Preempt: owner-scoped drain on the unload path
  rec.tag_hash = static_cast<uint32_t>(owner_token ^ (owner_token >> 32));
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::RecordInternalLocked(rec);
}

bool Jobs_IsMainThread() { return host::g_JobSystem.IsMainThread(); }

int32_t Render_LoadFont(std::string_view /*name*/, uint32_t /*flags*/,
                        int32_t /*weight*/) {
  return 1;
}

dota::Vec2 Render_ScreenSize() {
  uintptr_t eng = host::GetEngineBase();
  int32_t w = 1920, h = 1080;
  if (eng) {
    if (uintptr_t w_addr = globals::engine2::resolve_dwWindowWidth()) {
      sdk::schema::safe_read<int32_t>(w_addr, &w);
    }
    if (uintptr_t h_addr = globals::engine2::resolve_dwWindowHeight()) {
      sdk::schema::safe_read<int32_t>(h_addr, &h);
    }
  }
  return {static_cast<float>(w > 0 ? w : 1920),
          static_cast<float>(h > 0 ? h : 1080)};
}

dota::ScreenPoint Render_WorldToScreen(dota::Vec3 world_pos) {
  if (!host::GetClientBase())
    return {};

  uintptr_t vm_addr = globals::client::resolve_dwViewMatrix();
  if (!vm_addr)
    return {};

  dota::ViewMatrix vm{};
  if (!sdk::schema::safe_read<dota::ViewMatrix>(vm_addr, &vm)) {
    return {};
  }

  float w = vm.m[3][0] * world_pos.x + vm.m[3][1] * world_pos.y +
            vm.m[3][2] * world_pos.z + vm.m[3][3];
  if (w < 0.001f)
    return {};

  float x = vm.m[0][0] * world_pos.x + vm.m[0][1] * world_pos.y +
            vm.m[0][2] * world_pos.z + vm.m[0][3];
  float y = vm.m[1][0] * world_pos.x + vm.m[1][1] * world_pos.y +
            vm.m[1][2] * world_pos.z + vm.m[1][3];
  dota::Vec2 scr = Render_ScreenSize();
  float nx = (scr.x * 0.5f) * (1.0f + x / w);
  float ny = (scr.y * 0.5f) * (1.0f - y / w);
  return {{nx, ny}, true};
}

dota::Vec2 Render_TextSize(int32_t /*font*/, float size,
                           std::string_view text) {
  return {static_cast<float>(text.size()) * size * 0.5f, size};
}

void Render_Text(int32_t /*font*/, float size, std::string_view /*text*/,
                 dota::Vec2 pos, dota::Color col) {
  NoteWorkerThreadMutation("Render_Text");
  host::RenderCommandRecord rec{};
  rec.kind = 1;
  rec.p1 = pos;
  rec.col = col;
  rec.f1 = size;
  host::g_RenderTelemetry.Record(rec);
}

void Render_FilledRect(dota::Vec2 start, dota::Vec2 end, dota::Color col,
                       float rounding) {
  NoteWorkerThreadMutation("Render_FilledRect");
  host::RenderCommandRecord rec{};
  rec.kind = 2;
  rec.p1 = start;
  rec.p2 = end;
  rec.col = col;
  rec.f1 = rounding;
  host::g_RenderTelemetry.Record(rec);
}

void Render_Circle2D(dota::Vec2 center, float radius, dota::Color col,
                     float thickness) {
  host::RenderCommandRecord rec{};
  rec.kind = 3;
  rec.p1 = center;
  rec.col = col;
  rec.f1 = radius;
  rec.f2 = thickness;
  host::g_RenderTelemetry.Record(rec);
}

void Render_Circle3D(dota::Vec3 center, float radius, dota::Color col,
                     float thickness) {
  host::RenderCommandRecord rec{};
  rec.kind = 4;
  rec.w1 = center;
  rec.col = col;
  rec.f1 = radius;
  rec.f2 = thickness;
  host::g_RenderTelemetry.Record(rec);
}

void Render_Line3D(dota::Vec3 p1, dota::Vec3 p2, dota::Color col,
                   float thickness) {
  host::RenderCommandRecord rec{};
  rec.kind = 5;
  rec.w1 = p1;
  rec.w2 = p2;
  rec.col = col;
  rec.f1 = thickness;
  host::g_RenderTelemetry.Record(rec);
}

void Render_Line2D(dota::Vec2 p1, dota::Vec2 p2, dota::Color col,
                   float thickness) {
  NoteWorkerThreadMutation("Render_Line2D");
  host::g_RenderTelemetry.line2d_calls.fetch_add(1, std::memory_order_relaxed);
  host::RenderCommandRecord rec{};
  rec.kind = 6;
  rec.p1 = p1;
  rec.p2 = p2;
  rec.col = col;
  rec.f1 = thickness;
  host::g_RenderTelemetry.Record(rec);
}

void Render_RectOutline(dota::Vec2 min_pt, dota::Vec2 max_pt, dota::Color col,
                        float rounding, float thickness) {
  host::g_RenderTelemetry.rect_outline_calls.fetch_add(
      1, std::memory_order_relaxed);
  host::RenderCommandRecord rec{};
  rec.kind = 7;
  rec.p1 = min_pt;
  rec.p2 = max_pt;
  rec.col = col;
  rec.f1 = rounding;
  rec.f2 = thickness;
  host::g_RenderTelemetry.Record(rec);
}

void Render_GradientRect(dota::Vec2 min_pt, dota::Vec2 max_pt, dota::Color c_tl,
                         dota::Color /*c_tr*/, dota::Color /*c_br*/,
                         dota::Color /*c_bl*/) {
  host::g_RenderTelemetry.gradient_rect_calls.fetch_add(
      1, std::memory_order_relaxed);
  host::RenderCommandRecord rec{};
  rec.kind = 8;
  rec.p1 = min_pt;
  rec.p2 = max_pt;
  rec.col = c_tl;
  host::g_RenderTelemetry.Record(rec);
}

void Render_Arc2D(dota::Vec2 center, float radius, float start_deg,
                  float sweep_deg, dota::Color col, float thickness) {
  host::g_RenderTelemetry.arc2d_calls.fetch_add(1, std::memory_order_relaxed);
  host::RenderCommandRecord rec{};
  rec.kind = 9;
  rec.p1 = center;
  rec.col = col;
  rec.f1 = radius;
  rec.f2 = sweep_deg;
  (void)start_deg;
  (void)thickness;
  host::g_RenderTelemetry.Record(rec);
}

void Render_Polyline2D(std::span<const dota::Vec2> pts, dota::Color col,
                       float thickness, bool closed) {
  host::g_RenderTelemetry.polyline2d_calls.fetch_add(1,
                                                     std::memory_order_relaxed);
  host::RenderCommandRecord rec{};
  rec.kind = 10;
  if (!pts.empty()) {
    rec.p1 = pts.front();
    rec.p2 = pts.back();
  }
  rec.col = col;
  rec.f1 = thickness;
  rec.point_count = static_cast<uint32_t>(pts.size());
  rec.closed = closed;
  host::g_RenderTelemetry.Record(rec);
}

void Render_Polyline3D(std::span<const dota::Vec3> pts, dota::Color col,
                       float thickness, bool closed) {
  host::g_RenderTelemetry.polyline3d_calls.fetch_add(1,
                                                     std::memory_order_relaxed);
  host::RenderCommandRecord rec{};
  rec.kind = 11;
  if (!pts.empty()) {
    rec.w1 = pts.front();
    rec.w2 = pts.back();
  }
  rec.col = col;
  rec.f1 = thickness;
  rec.point_count = static_cast<uint32_t>(pts.size());
  rec.closed = closed;
  host::g_RenderTelemetry.Record(rec);
}

void Render_DrawIcon(dota::Enum::IconKind kind, dota::Hash32 id_hash,
                     dota::Rect bounds, float rounding, float opacity) {
  host::g_RenderTelemetry.draw_icon_calls.fetch_add(1,
                                                    std::memory_order_relaxed);
  host::RenderCommandRecord rec{};
  rec.kind = 12;
  rec.p1 = bounds.min;
  rec.p2 = bounds.max;
  rec.f1 = rounding;
  rec.f2 = opacity;
  rec.icon_kind = kind;
  rec.id_hash = id_hash;
  host::g_RenderTelemetry.Record(rec);
}

int32_t Particle_Create(std::string_view path,
                        dota::Enum::ParticleAttachment attach,
                        dota::Handle ent) {
  dota::TrackedParticleAbi tp{};
  dota::Hash32 h32 = dota::Hash(path);
  int32_t id = 0;
  {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    id = host::g_Runtime.next_particle_id++;
    if (id <= 0) {
      id = 1;
      host::g_Runtime.next_particle_id = 2;
    }
    tp.index = id;
    tp.name_hash = h32;
    tp.entity = ent;
    tp.attach_type = attach;
    tp.create_time = host::g_Runtime.game_time;
    tp.active = true;
    host::g_Runtime.tracked_particles[id] = tp;
    host::g_Runtime.tracked_particle_order.push_back(id);
    host::g_Runtime.particle_should_draw[id] = true;
    if (!path.empty()) {
      host::g_Runtime.known_name_by_hash[h32] = std::string(path);
    }
    while (host::g_Runtime.tracked_particle_order.size() > 256) {
      int32_t old_id = host::g_Runtime.tracked_particle_order.front();
      host::g_Runtime.tracked_particle_order.erase(
          host::g_Runtime.tracked_particle_order.begin());
      host::g_Runtime.tracked_particles.erase(old_id);
      host::g_Runtime.particle_should_draw.erase(old_id);
    }
  }
  dota::ParticleCreateEvent ev{};
  ev.index = id;
  ev.entity = dota::CEntity(ent);
  ev.entityForModifiers = dota::CNPC(ent);
  ev.attachType = attach;
  ev.fullName = path;
  ev.name = path;
  ev.hash = h32;
  host::GetEventBus().Publish(dota::Hash64Str("OnParticleCreate"), &ev,
                              sizeof(ev));
  return id;
}

void Particle_SetControlPoint(int32_t index, int32_t cp, dota::Vec3 val) {
  dota::TrackedParticleAbi tp{};
  bool found = false;
  {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    if (auto it = host::g_Runtime.tracked_particles.find(index);
        it != host::g_Runtime.tracked_particles.end()) {
      if (cp >= 0 && cp < 16) {
        it->second.cp[static_cast<size_t>(cp)] = val;
        it->second.cp_mask =
            static_cast<uint16_t>(it->second.cp_mask | (1u << cp));
      }
      tp = it->second;
      found = true;
    }
  }
  if (found) {
    host::GetEventBus().Publish(dota::Hash64Str("OnParticleUpdate"), &tp,
                                sizeof(tp));
  }
}

void Particle_Destroy(int32_t index) {
  dota::TrackedParticleAbi tp{};
  bool found = false;
  {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    if (auto it = host::g_Runtime.tracked_particles.find(index);
        it != host::g_Runtime.tracked_particles.end()) {
      tp = it->second;
      tp.active = false;
      found = true;
      host::g_Runtime.tracked_particles.erase(it);
    }
    host::g_Runtime.particle_should_draw.erase(index);
    std::erase(host::g_Runtime.tracked_particle_order, index);
  }
  if (found) {
    host::GetEventBus().Publish(dota::Hash64Str("OnParticleDestroy"), &tp,
                                sizeof(tp));
  }
}

uint64_t Menu_CreateTab(std::string_view first, std::string_view section,
                        std::string_view second) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::CoffEnvironment *coff_env = host::ResolveCallerCoffEnv();
  std::string full_name = std::string(first) + "/" + std::string(section) +
                          "/" + std::string(second);
  dota::Hash64 key = dota::Hash64Str(full_name) ^ 0x5441425F50415448ULL;
  if (auto it = host::g_MenuPathIndex.find(key);
      it != host::g_MenuPathIndex.end()) {
    if (coff_env)
      host::TrackMenuWidget(coff_env, it->second);
    return it->second;
  }
  uint64_t id = host::g_NextMenuId++;
  host::MenuWidgetState st{};
  st.id = id;
  st.kind = 250;
  st.path_hash = key;
  st.name = std::move(full_name);
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

uint64_t Menu_CreateSubTab(uint64_t parent_tab, std::string_view sub_tab) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::CoffEnvironment *coff_env = host::ResolveCallerCoffEnv();
  dota::Hash64 key =
      (dota::Hash64Str(sub_tab) ^ (parent_tab * 1099511628211ULL)) ^
      0x5355425F544142ULL;
  if (auto it = host::g_MenuPathIndex.find(key);
      it != host::g_MenuPathIndex.end()) {
    if (coff_env)
      host::TrackMenuWidget(coff_env, it->second);
    return it->second;
  }
  uint64_t id = host::g_NextMenuId++;
  host::MenuWidgetState st{};
  st.id = id;
  st.kind = 250;
  st.parent = parent_tab;
  st.path_hash = key;
  st.name = std::to_string(parent_tab) + "/" + std::string(sub_tab);
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

uint64_t Menu_CreateGroup(uint64_t tab_id, std::string_view group_name) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::CoffEnvironment *coff_env = host::ResolveCallerCoffEnv();
  dota::Hash64 key =
      (dota::Hash64Str(group_name) ^ (tab_id * 1099511628211ULL)) ^
      0x47524F55505FULL;
  if (auto it = host::g_MenuPathIndex.find(key);
      it != host::g_MenuPathIndex.end()) {
    if (coff_env)
      host::TrackMenuWidget(coff_env, it->second);
    return it->second;
  }
  uint64_t id = host::g_NextMenuId++;
  host::MenuWidgetState st{};
  st.id = id;
  st.kind = 250;
  st.parent = tab_id;
  st.path_hash = key;
  st.name = std::to_string(tab_id) + "/" + std::string(group_name);
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

uint64_t Menu_CreateWidget(uint64_t group_id, uint8_t kind,
                           std::string_view name, const void *init_data) {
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
  st.kind = kind;
  st.parent = group_id;
  st.path_hash = key;
  st.name = std::string(name);
  if (init_data) {
    if (kind == 0)
      st.bval = *static_cast<const bool *>(init_data);
    else if (kind == 1)
      st.ival = static_cast<const int32_t *>(init_data)[2];
    else if (kind == 2)
      st.fval = static_cast<const float *>(init_data)[2];
    else if (kind == 3)
      st.cval = *static_cast<const dota::Color *>(init_data);
    else if (kind == 4) {
      struct KbInit {
        int32_t vk;
        uint8_t mode;
      };
      const auto *kb = static_cast<const KbInit *>(init_data);
      st.vk = kb->vk;
      st.key_mode = kb->mode;
    }
  }
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

uint64_t Menu_CreateCombo(uint64_t group_id, std::string_view name,
                          std::span<const std::string_view> items,
                          int32_t default_idx) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::CoffEnvironment *coff_env = host::ResolveCallerCoffEnv();
  dota::Hash64 key = dota::Hash64Str(name) ^ (group_id * 1099511628211ULL);
  if (auto it = host::g_MenuPathIndex.find(key);
      it != host::g_MenuPathIndex.end()) {
    if (auto wit = host::g_MenuWidgets.find(it->second);
        wit != host::g_MenuWidgets.end()) {
      if (wit->second.combo_items.empty() && !items.empty()) {
        for (std::string_view item : items)
          wit->second.combo_items.emplace_back(item);
      }
    }
    if (coff_env)
      host::TrackMenuWidget(coff_env, it->second);
    return it->second;
  }

  uint64_t id = host::g_NextMenuId++;
  host::MenuWidgetState st{};
  st.id = id;
  st.kind = 5;
  st.parent = group_id;
  st.path_hash = key;
  st.name = std::string(name);
  st.combo_items.reserve(items.size());
  for (std::string_view item : items)
    st.combo_items.emplace_back(item);
  if (!st.combo_items.empty()) {
    st.ival = (std::clamp)(default_idx, 0,
                           static_cast<int32_t>(st.combo_items.size()) - 1);
  } else {
    st.ival = default_idx;
  }
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

uint64_t Menu_CreateMultiSelect(uint64_t group_id, std::string_view name,
                                std::span<const dota::Hash32> item_ids,
                                uint64_t default_mask) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::CoffEnvironment *coff_env = host::ResolveCallerCoffEnv();
  dota::Hash64 key = dota::Hash64Str(name) ^ (group_id * 1099511628211ULL);
  if (auto it = host::g_MenuPathIndex.find(key);
      it != host::g_MenuPathIndex.end()) {
    if (auto wit = host::g_MenuWidgets.find(it->second);
        wit != host::g_MenuWidgets.end()) {
      if (wit->second.multi_ids.empty() && !item_ids.empty()) {
        wit->second.multi_ids.assign(item_ids.begin(), item_ids.end());
      }
    }
    if (coff_env)
      host::TrackMenuWidget(coff_env, it->second);
    return it->second;
  }

  uint64_t id = host::g_NextMenuId++;
  host::MenuWidgetState st{};
  st.id = id;
  st.kind = 6;
  st.parent = group_id;
  st.path_hash = key;
  st.name = std::string(name);
  st.multi_ids.assign(item_ids.begin(), item_ids.end());
  st.multi_mask = default_mask;
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

uint64_t Menu_GetMultiSelectMask(uint64_t widget_id) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  return it != host::g_MenuWidgets.end() ? it->second.multi_mask : 0ULL;
}

void Menu_SetMultiSelectMask(uint64_t widget_id, uint64_t mask) {
  void (*cb)(void *) = nullptr;
  void *ctx = nullptr;
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto it = host::g_MenuWidgets.find(widget_id);
    if (it == host::g_MenuWidgets.end())
      return;
    it->second.multi_mask = mask;
    cb = it->second.cb;
    ctx = it->second.cb_ctx;
  }
  if (cb) {
    host::PluginDispatchGuard guard(
        host::CoffEnvForAddress(reinterpret_cast<const void *>(cb)));
    cb(ctx);
  }
}

uint64_t Menu_CreatePriorityList(uint64_t group_id, std::string_view name,
                                 std::span<const dota::Hash32> default_order) {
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
  st.kind = 7;
  st.parent = group_id;
  st.path_hash = key;
  st.name = std::string(name);
  st.priority_order.assign(default_order.begin(), default_order.end());
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

size_t Menu_GetPriorityOrder(uint64_t widget_id, dota::Hash32 *out_ids,
                             size_t max_count) {
  if (!out_ids || max_count == 0)
    return 0;
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  if (it == host::g_MenuWidgets.end())
    return 0;
  size_t n = (std::min)(max_count, it->second.priority_order.size());
  for (size_t i = 0; i < n; ++i) {
    out_ids[i] = it->second.priority_order[i];
  }
  return n;
}

void Menu_SetPriorityOrder(uint64_t widget_id,
                           std::span<const dota::Hash32> order) {
  void (*cb)(void *) = nullptr;
  void *ctx = nullptr;
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto it = host::g_MenuWidgets.find(widget_id);
    if (it == host::g_MenuWidgets.end())
      return;
    it->second.priority_order.assign(order.begin(), order.end());
    cb = it->second.cb;
    ctx = it->second.cb_ctx;
  }
  if (cb) {
    host::PluginDispatchGuard guard(
        host::CoffEnvForAddress(reinterpret_cast<const void *>(cb)));
    cb(ctx);
  }
}

uint64_t Menu_CreateButton(uint64_t group_id, std::string_view name) {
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
  st.kind = 8;
  st.parent = group_id;
  st.path_hash = key;
  st.name = std::string(name);
  host::g_MenuWidgets[id] = std::move(st);
  host::g_MenuPathIndex[key] = id;
  if (coff_env) {
    host::g_MenuWidgets[id].owner_module = coff_env->module_id;
    host::TrackMenuWidget(coff_env, id);
  }
  return id;
}

// ---------------------------------------------------------------------------
// Config profile persistence. Profiles are stored in the shared Storage layer
// under dota::Config::StorageKey(profile) so they survive restarts. Records are
// keyed by menu path hash (stable identity) rather than widget id
// (per-session).
// ---------------------------------------------------------------------------
namespace {

template <typename T> void AppendPod(std::vector<uint8_t> &out, const T &v) {
  const auto *raw = reinterpret_cast<const uint8_t *>(&v);
  out.insert(out.end(), raw, raw + sizeof(T));
}

template <typename T>
bool ReadPod(const std::vector<uint8_t> &in, size_t &off, T &v) {
  if (off > in.size() || in.size() - off < sizeof(T))
    return false;
  std::memcpy(&v, in.data() + off, sizeof(T));
  off += sizeof(T);
  return true;
}

constexpr uint32_t kConfigProfileFormatTag =
    static_cast<uint32_t>(dota::Hash("fenv.config.profile.v1"));

std::vector<uint8_t>
SerializeConfigProfile(const host::ConfigProfileSnapshot &snap) {
  std::vector<uint8_t> out;
  out.reserve(16 + snap.by_path_hash.size() * 64);
  AppendPod(out, kConfigProfileFormatTag);
  AppendPod(out, static_cast<uint32_t>(snap.by_path_hash.size()));
  for (const auto &[path_hash, ws] : snap.by_path_hash) {
    AppendPod(out, static_cast<uint64_t>(path_hash));
    AppendPod(out, ws.kind);
    AppendPod(out, static_cast<uint8_t>(ws.bval ? 1 : 0));
    AppendPod(out, ws.ival);
    AppendPod(out, ws.fval);
    AppendPod(out, ws.cval);
    AppendPod(out, ws.vk);
    AppendPod(out, ws.key_mode);
    AppendPod(out, static_cast<uint8_t>(ws.toggle_state ? 1 : 0));
    AppendPod(out, ws.multi_mask);
    AppendPod(out, static_cast<uint32_t>(ws.priority_order.size()));
    for (const auto h : ws.priority_order) {
      AppendPod(out, static_cast<uint32_t>(h));
    }
  }
  return out;
}

bool DeserializeConfigProfile(const std::vector<uint8_t> &in,
                              host::ConfigProfileSnapshot &snap) {
  size_t off = 0;
  uint32_t tag = 0;
  uint32_t count = 0;
  if (!ReadPod(in, off, tag) || tag != kConfigProfileFormatTag)
    return false;
  if (!ReadPod(in, off, count))
    return false;
  for (uint32_t i = 0; i < count; ++i) {
    uint64_t path_hash = 0;
    uint8_t kind = 0, bval = 0, toggle = 0;
    host::MenuWidgetSnapshot ws{};
    uint32_t prio_count = 0;
    if (!ReadPod(in, off, path_hash) || !ReadPod(in, off, kind) ||
        !ReadPod(in, off, bval) || !ReadPod(in, off, ws.ival) ||
        !ReadPod(in, off, ws.fval) || !ReadPod(in, off, ws.cval) ||
        !ReadPod(in, off, ws.vk) || !ReadPod(in, off, ws.key_mode) ||
        !ReadPod(in, off, toggle) || !ReadPod(in, off, ws.multi_mask) ||
        !ReadPod(in, off, prio_count)) {
      return false;
    }
    ws.kind = kind;
    ws.bval = bval != 0;
    ws.toggle_state = toggle != 0;
    ws.priority_order.clear();
    ws.priority_order.reserve(prio_count);
    for (uint32_t p = 0; p < prio_count; ++p) {
      uint32_t h = 0;
      if (!ReadPod(in, off, h))
        return false;
      ws.priority_order.push_back(static_cast<dota::Hash32>(h));
    }
    snap.by_path_hash[static_cast<dota::Hash64>(path_hash)] = std::move(ws);
  }
  return true;
}

bool ConfigStorageAvailable() { return !FindGameRoot().empty(); }

} // namespace

bool Config_SaveProfile(std::string_view profile_name) {
  if (profile_name.empty())
    return false;
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::ConfigProfileSnapshot snap{};
  for (const auto &[wid, w] : host::g_MenuWidgets) {
    if (w.kind == 250)
      continue;
    host::MenuWidgetSnapshot ws{};
    ws.kind = w.kind;
    ws.bval = w.bval;
    ws.ival = w.ival;
    ws.fval = w.fval;
    ws.cval = w.cval;
    ws.vk = w.vk;
    ws.key_mode = w.key_mode;
    ws.toggle_state = w.toggle_state;
    ws.multi_mask = w.multi_mask;
    ws.priority_order = w.priority_order;
    snap.by_widget_id[wid] = ws;
    if (w.path_hash != 0) {
      snap.by_path_hash[w.path_hash] = std::move(ws);
    }
  }
  const std::vector<uint8_t> blob = SerializeConfigProfile(snap);
  host::g_ConfigProfiles[std::string(profile_name)] = std::move(snap);
  if (ConfigStorageAvailable()) {
    Storage_Set(static_cast<uint32_t>(dota::Config::StorageKey(profile_name)),
                blob.data(), blob.size());
  }
  return true;
}

bool Config_LoadProfile(std::string_view profile_name) {
  if (profile_name.empty())
    return false;
  std::vector<std::pair<void (*)(void *), void *>> pending_cbs;
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto pit = host::g_ConfigProfiles.find(std::string(profile_name));
    if (pit == host::g_ConfigProfiles.end() && ConfigStorageAvailable()) {
      const auto key =
          static_cast<uint32_t>(dota::Config::StorageKey(profile_name));
      size_t need = 0;
      if (Storage_Get(key, nullptr, 0, &need) && need > 0) {
        std::vector<uint8_t> blob(need);
        size_t used = 0;
        host::ConfigProfileSnapshot loaded{};
        if (Storage_Get(key, blob.data(), blob.size(), &used) && used > 0 &&
            DeserializeConfigProfile(blob, loaded)) {
          pit = host::g_ConfigProfiles
                    .emplace(std::string(profile_name), std::move(loaded))
                    .first;
        }
      }
    }
    if (pit == host::g_ConfigProfiles.end())
      return false;
    const auto &snap = pit->second;
    for (auto &[wid, w] : host::g_MenuWidgets) {
      if (w.kind == 250)
        continue;
      const host::MenuWidgetSnapshot *ws = nullptr;
      if (auto it = snap.by_widget_id.find(wid);
          it != snap.by_widget_id.end()) {
        ws = &it->second;
      } else if (w.path_hash != 0) {
        if (auto hit = snap.by_path_hash.find(w.path_hash);
            hit != snap.by_path_hash.end()) {
          ws = &hit->second;
        }
      }
      if (!ws || ws->kind != w.kind)
        continue;
      bool changed = (w.bval != ws->bval) || (w.ival != ws->ival) ||
                     (w.fval != ws->fval) || !(w.cval == ws->cval) ||
                     (w.multi_mask != ws->multi_mask) ||
                     (w.priority_order != ws->priority_order);
      w.bval = ws->bval;
      w.ival = ws->ival;
      w.fval = ws->fval;
      w.cval = ws->cval;
      w.vk = ws->vk;
      w.key_mode = ws->key_mode;
      w.toggle_state = ws->toggle_state;
      w.multi_mask = ws->multi_mask;
      w.priority_order = ws->priority_order;
      if (changed && w.cb) {
        pending_cbs.emplace_back(w.cb, w.cb_ctx);
      }
    }
  }
  for (auto &[cb, ctx] : pending_cbs) {
    host::PluginDispatchGuard guard(
        host::CoffEnvForAddress(reinterpret_cast<const void *>(cb)));
    cb(ctx);
  }
  return true;
}

bool Menu_GetBool(uint64_t widget_id) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  return it != host::g_MenuWidgets.end() ? it->second.bval : false;
}

void Menu_SetBool(uint64_t widget_id, bool v) {
  NoteWorkerThreadMutation("Menu_SetBool");
  void (*cb)(void *) = nullptr;
  void *ctx = nullptr;
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto it = host::g_MenuWidgets.find(widget_id);
    if (it == host::g_MenuWidgets.end())
      return;
    it->second.bval = v;
    cb = it->second.cb;
    ctx = it->second.cb_ctx;
  }
  if (cb) {
    host::PluginDispatchGuard guard(
        host::CoffEnvForAddress(reinterpret_cast<const void *>(cb)));
    cb(ctx);
  }
}

int32_t Menu_GetInt(uint64_t widget_id) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  return it != host::g_MenuWidgets.end() ? it->second.ival : 0;
}

void Menu_SetInt(uint64_t widget_id, int32_t v) {
  NoteWorkerThreadMutation("Menu_SetInt");
  void (*cb)(void *) = nullptr;
  void *ctx = nullptr;
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto it = host::g_MenuWidgets.find(widget_id);
    if (it == host::g_MenuWidgets.end())
      return;
    if (it->second.kind == 5 && !it->second.combo_items.empty()) {
      v = (std::clamp)(v, 0,
                       static_cast<int32_t>(it->second.combo_items.size()) - 1);
    }
    it->second.ival = v;
    cb = it->second.cb;
    ctx = it->second.cb_ctx;
  }
  if (cb) {
    host::PluginDispatchGuard guard(
        host::CoffEnvForAddress(reinterpret_cast<const void *>(cb)));
    cb(ctx);
  }
}

float Menu_GetFloat(uint64_t widget_id) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  return it != host::g_MenuWidgets.end() ? it->second.fval : 0.0f;
}

void Menu_SetFloat(uint64_t widget_id, float v) {
  NoteWorkerThreadMutation("Menu_SetFloat");
  void (*cb)(void *) = nullptr;
  void *ctx = nullptr;
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto it = host::g_MenuWidgets.find(widget_id);
    if (it == host::g_MenuWidgets.end())
      return;
    it->second.fval = v;
    cb = it->second.cb;
    ctx = it->second.cb_ctx;
  }
  if (cb) {
    host::PluginDispatchGuard guard(
        host::CoffEnvForAddress(reinterpret_cast<const void *>(cb)));
    cb(ctx);
  }
}

dota::Color Menu_GetColor(uint64_t widget_id) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  return it != host::g_MenuWidgets.end() ? it->second.cval : dota::Color{};
}

void Menu_SetColor(uint64_t widget_id, dota::Color v) {
  void (*cb)(void *) = nullptr;
  void *ctx = nullptr;
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto it = host::g_MenuWidgets.find(widget_id);
    if (it == host::g_MenuWidgets.end())
      return;
    it->second.cval = v;
    cb = it->second.cb;
    ctx = it->second.cb_ctx;
  }
  if (cb) {
    host::PluginDispatchGuard guard(
        host::CoffEnvForAddress(reinterpret_cast<const void *>(cb)));
    cb(ctx);
  }
}

void Menu_SetWidgetMeta(uint64_t widget_or_tab_id, uint8_t meta_kind,
                        std::string_view str, bool flag) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_or_tab_id);
  if (it == host::g_MenuWidgets.end())
    return;
  if (meta_kind == 0)
    it->second.icon.assign(str.data(), str.size());
  else if (meta_kind == 1)
    it->second.tip.assign(str.data(), str.size());
  else if (meta_kind == 2)
    it->second.disabled = flag;
  else if (meta_kind == 3)
    it->second.visible = flag;
}

void Menu_SetWidgetCallback(uint64_t widget_id, void (*cb)(void *), void *ctx,
                            bool force_call) {
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto it = host::g_MenuWidgets.find(widget_id);
    if (it == host::g_MenuWidgets.end())
      return;
    it->second.cb = cb;
    it->second.cb_ctx = ctx;
  }
  if (force_call && cb) {
    host::PluginDispatchGuard guard(
        host::CoffEnvForAddress(reinterpret_cast<const void *>(cb)));
    cb(ctx);
  }
}

uint64_t Hook_Subscribe(dota::TopicId topic,
                        dota::Enum::Flow (*cb)(void *ctx, const void *payload,
                                               size_t size),
                        void *ctx, int32_t priority) {
  uint64_t id = host::GetEventBus().Subscribe(topic, cb, ctx, priority);
  if (id != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      host::TrackHookSub(env, id);
  }
  return id;
}

void Hook_Unsubscribe(uint64_t sub_id) {
  host::GetEventBus().Unsubscribe(sub_id);
}

dota::Enum::Flow Hook_Publish(dota::TopicId topic, const void *payload,
                              size_t size) {
  if (topic == dota::Hash64Str("OnEntityHurt") && payload &&
      size >= sizeof(dota::EntityHurtEventAbi)) {
    const auto *ev = static_cast<const dota::EntityHurtEventAbi *>(payload);
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    host::g_Runtime.damage_history.push_back(host::DamageHistoryEntry{
        ev->source,
        ev->target,
        ev->ability,
        ev->damage,
        ev->game_time > 0.0f ? ev->game_time : host::g_Runtime.game_time,
    });
    if (host::g_Runtime.damage_history.size() > 512) {
      host::g_Runtime.damage_history.erase(
          host::g_Runtime.damage_history.begin());
    }
  } else if (topic == dota::Hash64Str("OnUnitAnimation") && payload &&
             size >= sizeof(dota::UnitAnimationStateAbi)) {
    const auto *st = static_cast<const dota::UnitAnimationStateAbi *>(payload);
    if (st->unit.IsValid()) {
      std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
      host::g_Runtime.unit_animations[st->unit.raw] = *st;
    }
  } else if (topic == dota::Hash64Str("OnUnitAnimationEnd") && payload &&
             size >= sizeof(dota::UnitAnimationStateAbi)) {
    const auto *st = static_cast<const dota::UnitAnimationStateAbi *>(payload);
    if (st->unit.IsValid()) {
      std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
      auto &entry = host::g_Runtime.unit_animations[st->unit.raw];
      entry = *st;
      entry.is_active = false;
    }
  }
  return host::GetEventBus().Publish(topic, payload, size);
}

bool Service_Register(dota::Hash64 service_id, const void *api_table) {
  std::lock_guard<std::mutex> lock(host::g_ServiceMtx);
  host::g_Services[service_id] = api_table;
  return true;
}

const void *Service_Query(dota::Hash64 service_id) {
  std::lock_guard<std::mutex> lock(host::g_ServiceMtx);
  auto it = host::g_Services.find(service_id);
  return it != host::g_Services.end() ? it->second : nullptr;
}

void Log_Write(uint8_t /*level*/, std::string_view msg) {
  if (msg.empty())
    return;
  std::string s(msg);
  s.push_back('\n');
  OutputDebugStringA(s.c_str());
}

#include "detail/omni_pillars.inl"

#include "detail/world_economy_trace.inl"

// ==================== Industrial C++20/23 Core ABI Implementations
// ====================

float Clock_GetEngineTime() {
  return host::g_Runtime.game_time > 0.0f
             ? host::g_Runtime.game_time
             : static_cast<float>(GetTickCount64()) * 0.001f;
}

float Clock_GetRealTime() {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::EnsureClockInitLocked();
  LARGE_INTEGER now{};
  QueryPerformanceCounter(&now);
  uint64_t diff = static_cast<uint64_t>(now.QuadPart) - host::g_Ind.start_qpc;
  return static_cast<float>(static_cast<double>(diff) /
                            static_cast<double>(host::g_Ind.qpc_freq));
}

namespace {

size_t NormalizePowerOfTwoAlign(size_t align) noexcept {
  size_t a = align > 0 ? align : 16;
  if ((a & (a - 1)) != 0) {
    size_t p = 1;
    while (p < a && p <= (size_t{1} << 30))
      p <<= 1;
    a = p;
  }
  return a;
}

} // namespace

void *Arena_Alloc(size_t bytes, size_t align) {
  if (bytes == 0)
    return nullptr;
  size_t a = NormalizePowerOfTwoAlign(align);
  if (host::tl_InWorkerThread && host::tl_WorkerScratchPtr) {
    size_t cur = host::tl_WorkerOffset;
    size_t aligned = (cur + a - 1) & ~(a - 1);
    if (aligned < cur || bytes > host::kWorkerScratchCap ||
        aligned > host::kWorkerScratchCap - bytes) {
      return nullptr;
    }
    void *ptr = host::tl_WorkerScratchPtr + aligned;
    host::tl_WorkerOffset = aligned + bytes;
    return ptr;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  uint8_t *base = host::g_Ind.arena_buf.data();
  if (!base)
    return nullptr;
  size_t cur = host::g_Ind.arena_offset;
  size_t aligned = (cur + a - 1) & ~(a - 1);
  if (aligned < cur || bytes > host::IndustrialState::kArenaCap ||
      aligned > host::IndustrialState::kArenaCap - bytes) {
    return nullptr;
  }
  void *ptr = base + aligned;
  host::g_Ind.arena_offset = aligned + bytes;
  return ptr;
}

void Arena_Reset() {
  if (host::tl_InWorkerThread) {
    host::tl_WorkerOffset = 0;
    return;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::g_Ind.arena_offset = 0;
}

size_t Arena_GetUsedBytes() {
  if (host::tl_InWorkerThread) {
    return host::tl_WorkerOffset;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  return host::g_Ind.arena_offset;
}

size_t Arena_SaveWatermark() {
  if (host::tl_InWorkerThread) {
    return host::tl_WorkerOffset;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  return host::g_Ind.arena_offset;
}

void Arena_RestoreWatermark(size_t watermark) {
  // Debug check: an out-of-range watermark is a caller bug (stale save or
  // cross-thread/cross-arena restore: workers use a thread-local scratch
  // offset, the main thread the global arena). Log and ignore instead of
  // corrupting the allocator.
  auto note_bad_watermark = [](size_t wm, size_t cur) noexcept {
    char msg[160]{};
    std::snprintf(msg, sizeof(msg),
                  "[Fentanyl] Arena_RestoreWatermark bad wm=%llu cur=%llu "
                  "tid=%lu worker=%d\n",
                  static_cast<unsigned long long>(wm),
                  static_cast<unsigned long long>(cur), GetCurrentThreadId(),
                  host::tl_InWorkerThread ? 1 : 0);
    OutputDebugStringA(msg);
    dota::FlightRecordEntry rec{};
    rec.tick = host::g_Runtime.tick_count;
    rec.game_time = host::g_Runtime.game_time;
    rec.category = 3; // Anomaly
    rec.tag_hash = 0xBAD4A7E4u;
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    host::RecordInternalLocked(rec);
  };
  if (host::tl_InWorkerThread) {
    if (watermark <= host::tl_WorkerOffset &&
        watermark <= host::kWorkerScratchCap) {
      host::tl_WorkerOffset = watermark;
    } else {
      note_bad_watermark(watermark, host::tl_WorkerOffset);
    }
    return;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  if (watermark <= host::g_Ind.arena_offset &&
      watermark <= host::IndustrialState::kArenaCap) {
    host::g_Ind.arena_offset = watermark;
  } else {
    note_bad_watermark(watermark, host::g_Ind.arena_offset);
  }
}

dota::SoAEntityView World_GetSoAView() {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  dota::SoAEntityView view{};
  view.count = host::g_Ind.soa_handles.size();
  if (view.count > 0) {
    view.handles = host::g_Ind.soa_handles.data();
    view.positions = host::g_Ind.soa_positions.data();
    view.healths = host::g_Ind.soa_healths.data();
    view.max_healths = host::g_Ind.soa_max_healths.data();
    view.manas = host::g_Ind.soa_manas.data();
    view.teams = host::g_Ind.soa_teams.data();
    view.flags = host::g_Ind.soa_flags.data();
  }
  return view;
}

bool Planner_SubmitIntent(dota::Handle unit, uint8_t channel_mask,
                          int32_t priority, uint64_t scope_id,
                          const dota::OrderEvent &order) {
  if (channel_mask == 0)
    return false;
  std::vector<uint64_t> preempted_now;
  {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    auto &res = host::g_Ind.planner_claims[unit.raw];
    for (size_t ch = 0; ch < 4; ++ch) {
      if ((channel_mask & (1u << ch)) == 0)
        continue;
      const auto &cur = res.channels[ch];
      if (cur.scope_id != 0 && cur.scope_id != scope_id &&
          cur.priority > priority) {
        return false;
      }
    }
    for (size_t ch = 0; ch < 4; ++ch) {
      if ((channel_mask & (1u << ch)) == 0)
        continue;
      auto &cur = res.channels[ch];
      if (cur.scope_id != 0 && cur.scope_id != scope_id &&
          cur.priority < priority) {
        preempted_now.push_back(cur.scope_id);
        host::g_Ind.preempted_scopes.push_back(cur.scope_id);
      }
      cur.scope_id = scope_id;
      cur.priority = priority;
    }
    for (uint64_t old_s : preempted_now) {
      dota::FlightRecordEntry rec{};
      rec.tick = host::g_Runtime.tick_count;
      rec.game_time = host::g_Runtime.game_time;
      rec.category = 2; // Preempt
      rec.channel_mask = channel_mask;
      rec.priority = static_cast<uint16_t>(priority > 0 ? priority : 0);
      rec.tag_hash = static_cast<uint32_t>(old_s & 0xFFFFFFFFu);
      rec.actor = unit;
      rec.pos = order.target_pos;
      host::RecordInternalLocked(rec);
    }
  }
  Order_Submit(order, priority, 250);
  return true;
}

bool Planner_IsScopePreempted(uint64_t scope_id) {
  if (scope_id == 0)
    return false;
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  for (uint64_t id : host::g_Ind.preempted_scopes) {
    if (id == scope_id)
      return true;
  }
  return false;
}

void Planner_ReleaseScope(uint64_t scope_id) {
  if (scope_id == 0)
    return;
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  for (auto &[uh, res] : host::g_Ind.planner_claims) {
    for (auto &ch : res.channels) {
      if (ch.scope_id == scope_id) {
        ch = {};
      }
    }
  }
}

bool Service_RegisterVersioned(dota::Hash64 service_id, dota::SemVer ver,
                               const void *api_table) {
  {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    host::g_Ind.versioned_services[service_id] = {ver, api_table};
  }
  return Service_Register(service_id, api_table);
}

const void *Service_QueryVersioned(dota::Hash64 service_id,
                                   dota::SemVer min_ver,
                                   dota::SemVer *out_actual_ver) {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  auto it = host::g_Ind.versioned_services.find(service_id);
  if (it == host::g_Ind.versioned_services.end()) {
    OutputDebugStringA(
        "[Fentanyl] Service_QueryVersioned: service not registered.\n");
    return nullptr;
  }
  if (out_actual_ver)
    *out_actual_ver = it->second.ver;
  if (!it->second.ver.Satisfies(min_ver)) {
    char msg[160]{};
    std::snprintf(msg, sizeof(msg),
                  "[Fentanyl] Service version mismatch: got %u.%u.%u, required "
                  ">= %u.%u.%u (same major)\n",
                  it->second.ver.major, it->second.ver.minor,
                  it->second.ver.patch, min_ver.major, min_ver.minor,
                  min_ver.patch);
    OutputDebugStringA(msg);
    return nullptr;
  }
  return it->second.table;
}

void Watchdog_SetBudgetUs(uint32_t max_microseconds) {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::g_Ind.watchdog_budget_us = max_microseconds;
}

uint32_t Watchdog_GetLastElapsedUs() {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  return host::g_Ind.last_elapsed_us;
}

void Recorder_Log(const dota::FlightRecordEntry &entry) {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::RecordInternalLocked(entry);
}

size_t Recorder_GetRecent(dota::FlightRecordEntry *out_buf, size_t max_count) {
  if (!out_buf || max_count == 0)
    return 0;
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  size_t n = (std::min)(max_count, host::g_Ind.recorder_count);
  size_t start =
      (host::g_Ind.recorder_write + host::IndustrialState::kRecorderCap - n) %
      host::IndustrialState::kRecorderCap;
  for (size_t i = 0; i < n; ++i) {
    out_buf[i] =
        host::g_Ind.recorder[(start + i) % host::IndustrialState::kRecorderCap];
  }
  return n;
}

bool Recorder_DumpToFile(std::string_view file_path) {
  if (file_path.empty())
    return false;
  std::string path_str(file_path);
  std::FILE *fp = std::fopen(path_str.c_str(), "wb");
  if (!fp)
    return false;
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  size_t n = host::g_Ind.recorder_count;
  size_t start =
      (host::g_Ind.recorder_write + host::IndustrialState::kRecorderCap - n) %
      host::IndustrialState::kRecorderCap;
  for (size_t i = 0; i < n; ++i) {
    const auto &e =
        host::g_Ind.recorder[(start + i) % host::IndustrialState::kRecorderCap];
    std::fwrite(&e, sizeof(e), 1, fp);
  }
  std::fclose(fp);
  return true;
}

// ==================== Controlled Micro-CRT & QuotaHeap Implementations
// ====================

void *Crt_QuotaAlloc(size_t size, size_t align) {
  return host::QuotaAllocForEnv(host::ResolveCallerCoffEnv(), size, align);
}

void Crt_QuotaFree(void *ptr, size_t size, size_t align) {
  host::QuotaFreeForEnv(host::ResolveCallerCoffEnv(), ptr, size, align);
}

size_t Crt_GetQuotaUsedBytes() {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  return host::g_Ind.quota_used_bytes;
}

void Crt_SetQuotaLimitBytes(size_t max_bytes) {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  host::g_Ind.quota_limit_bytes = max_bytes;
}

int32_t Crt_VFormat(char *dst, size_t cap, const char *fmt, void *va_list_ptr) {
  if (!dst || cap == 0 || !fmt)
    return -1;
  va_list args = static_cast<va_list>(va_list_ptr);
  int r = std::vsnprintf(dst, cap, fmt, args);
  dst[cap - 1] = '\0';
  return r < 0 ? 0
               : (static_cast<size_t>(r) >= cap ? static_cast<int32_t>(cap - 1)
                                                : static_cast<int32_t>(r));
}

int32_t Crt_FormatStr(char *out_buf, size_t buf_cap, const char *fmt, ...) {
  if (!out_buf || buf_cap == 0 || !fmt)
    return -1;
  va_list args;
  va_start(args, fmt);
  int r = std::vsnprintf(out_buf, buf_cap, fmt, args);
  va_end(args);
  out_buf[buf_cap - 1] = '\0';
  return r < 0 ? 0
               : (static_cast<size_t>(r) >= buf_cap
                      ? static_cast<int32_t>(buf_cap - 1)
                      : static_cast<int32_t>(r));
}

float Crt_Sin(float x) { return std::sin(x); }
float Crt_Cos(float x) { return std::cos(x); }
float Crt_Sqrt(float x) { return x > 0.0f ? std::sqrt(x) : 0.0f; }
float Crt_Atan2(float y, float x) { return std::atan2(y, x); }

void Crt_Panic(const char *reason, const char *file, int32_t line) {
  char msg[512]{};
  std::snprintf(msg, sizeof(msg), "[Fentanyl PANIC] %s (%s:%d)\n",
                reason ? reason : "unknown", file ? file : "?", line);
  OutputDebugStringA(msg);
  {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    dota::FlightRecordEntry rec{};
    rec.tick = host::g_Runtime.tick_count;
    rec.game_time = host::g_Runtime.game_time;
    rec.category = 3; // Anomaly
    rec.tag_hash = reason ? dota::Hash(reason) : 0u;
    host::RecordInternalLocked(rec);
  }
  RaiseException(0xE0464E54u, 0, 0, nullptr);
}

// ==================== FoW Awareness & HotState Persistence
// ====================

bool Awareness_GetLastSeen(dota::Handle hero, dota::LastSeenInfoAbi *out_info) {
  if (!hero.IsValid() || !out_info)
    return false;
  *out_info = {};
  std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
  auto it = host::g_Runtime.last_seen_heroes.find(hero.raw);
  if (it == host::g_Runtime.last_seen_heroes.end() || !it->second.is_valid) {
    return false;
  }
  *out_info = it->second;
  return true;
}

float Awareness_GetEstimatedCooldown(dota::Handle ability) {
  if (!ability.IsValid())
    return 0.0f;
  bool owner_in_fow = false;
  bool has_est = false;
  float cd_est = 0.0f;
  {
    std::lock_guard<std::recursive_mutex> lock(host::g_Runtime.mtx);
    dota::Handle owner = Ability_GetOwnerNPC(ability);
    if (owner.IsValid()) {
      if (const auto *owner_info = Entity_GetSnapshot(owner)) {
        owner_in_fow = owner_info->is_dormant;
      } else if (auto ls_it = host::g_Runtime.last_seen_heroes.find(owner.raw);
                 ls_it != host::g_Runtime.last_seen_heroes.end()) {
        owner_in_fow = ls_it->second.is_in_fow;
      }
    }
    if (auto cd_it = host::g_Runtime.ability_cd_end_time.find(ability.raw);
        cd_it != host::g_Runtime.ability_cd_end_time.end()) {
      has_est = true;
      cd_est = (std::max)(0.0f, cd_it->second - host::g_Runtime.game_time);
    }
  }
  if (owner_in_fow) {
    return has_est ? cd_est : 0.0f;
  }
  return Ability_GetCooldown(ability);
}

bool Awareness_IsConfirmedRealHero(dota::Handle hero) {
  if (!hero.IsValid())
    return false;
  const dota::HeroInfo *info = Entity_GetSnapshot(hero);
  if (!info)
    return false;
  if (info->kind != dota::EntityKind::Hero)
    return false;
  if (info->is_illusion || info->is_clone)
    return false;
  if (info->real_hero_id.IsValid() && info->real_hero_id != hero)
    return false;
  return true;
}

void *HotState_GetOrCreate(dota::Hash64 key_hash, size_t size, size_t align,
                           uint32_t type_tag, bool *out_existed) {
  if (out_existed)
    *out_existed = false;
  if (size == 0)
    return nullptr;

  size_t eff_align = NormalizePowerOfTwoAlign(align);
  size_t alloc_align = (std::max)(eff_align, sizeof(void *));

  std::lock_guard<std::mutex> lock(host::g_HotStateMtx);
  auto it = host::g_HotState.find(key_hash);
  if (it != host::g_HotState.end()) {
    if (it->second.ptr && it->second.size == size &&
        it->second.align == eff_align && it->second.type_tag == type_tag) {
      if (out_existed)
        *out_existed = true;
      return it->second.ptr;
    }
    if (it->second.ptr) {
      _aligned_free(it->second.ptr);
    }
    host::g_HotState.erase(it);
  }

  void *ptr = _aligned_malloc(size, alloc_align);
  if (!ptr)
    return nullptr;
  std::memset(ptr, 0, size);
  host::g_HotState[key_hash] = {size, eff_align, type_tag, ptr};
  if (out_existed)
    *out_existed = false;
  return ptr;
}

void HotState_Remove(dota::Hash64 key_hash) {
  std::lock_guard<std::mutex> lock(host::g_HotStateMtx);
  auto it = host::g_HotState.find(key_hash);
  if (it != host::g_HotState.end()) {
    if (it->second.ptr) {
      _aligned_free(it->second.ptr);
    }
    host::g_HotState.erase(it);
  }
}

#include "detail/umbrella_phase3.inl"

float World_GroundZ(dota::Vec3 pos) {
  return Trace_GroundHeight({pos.x, pos.y});
}

bool World_HasLineOfSight(dota::Vec3 from, dota::Vec3 to) {
  return Trace_HasLineOfSight(from, to, false);
}

bool GameRules_IsPaused() {
  if (host::g_Mock.enabled)
    return host::g_Mock.game_paused;
  dota::Handle rules = GameRules_GetSingleton(dota::Hash("C_DOTAGamerules"));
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
  std::lock_guard<std::mutex> lock(host::g_PanelMtx);
  auto it = host::g_Panels.find(panel);
  if (it == host::g_Panels.end())
    return;
  it->second.text.assign(text.data(), text.size());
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

inline constexpr dota::detail::CoreApiTable kHostTable = {
    .version = dota::detail::kCurrentApiVersion,
#define DOTA_GEN_API_BIND(ret, name, args) .name = &host_impl::name,
    DOTA_SDK_API_TABLE(DOTA_GEN_API_BIND)
#undef DOTA_GEN_API_BIND
};

const dota::detail::CoreApiTable *GetHostApiTable() noexcept {
  return &kHostTable;
}

} // namespace host_impl

// Dear ImGui menu renderer (host-only). Included last: it calls the
// host_impl::Menu_*/Render_* setters declared above and reads the retained
// host:: menu/runtime state directly.
#include "detail/menu_imgui_render.inl"