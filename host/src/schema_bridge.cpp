#include "ability_specials_lookup.hpp"
#include "dota/columns.hpp"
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
#include "schema_bridge_internal.hpp"

namespace host {

MockWorldState g_Mock;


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
std::unordered_map<dota::Hash64, ServiceEntry> g_Services;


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


RenderTelemetryState g_RenderTelemetry;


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



OmniRuntimeState g_Omni;

float PointToSegmentDist2D(dota::Vec3 p, dota::Vec3 a, dota::Vec3 b,
                           dota::Vec3 *out_closest) noexcept {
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




IndustrialState g_Ind;

thread_local uint8_t *tl_WorkerScratchPtr = nullptr;
thread_local size_t tl_WorkerOffset = 0;
thread_local bool tl_InWorkerThread = false;
// SAM-164: last worker-thread level-guard trip (observe-only diagnostics).
std::mutex g_WorkerMutationMtx;
char g_WorkerMutationLast[192]{};
std::uint64_t g_WorkerMutationTrips = 0;
// Owner attribution for work spawned without an explicit owner token.
// Set around Single / main-tick job execution; ParallelFor snapshots it
// into the batch so CancelByOwner can wait for attributable slices.
// 0 = unattributed (direct ParallelFor call from an unowned thread).
thread_local uint64_t tl_CurrentOwner = 0;
// SAM-57: индекс воркера пула (-1 вне пула) и исполняемый узел (YieldNow).
thread_local int tl_WorkerIndex = -1;
thread_local JobNode *tl_CurrentNode = nullptr;
// SAM-115: per-thread slab-кэш узлов (ленивый). Объект кэша и его содержимое
// при выходе потока НЕ трогаются (guard нет — иначе teardown-order UAF при
// выгрузке DLL): home-указатели in-flight узлов остаются валидны всегда,
// узлы мёртвого потока просто не переиспользуются (bounded leak числом узлов
// в кэше на момент выхода; воркеры/игровой поток живут весь процесс).
thread_local NodeCache *tl_NodeCache = nullptr;
thread_local SubmitCacheEntry tl_SubmitCache{};
thread_local uint16_t tl_ActiveSlotStack[16]{};
thread_local uint8_t tl_ActiveSlotDepth = 0;
// SAM-121 (R6): причина последнего отказа Spawn/LaneSubmit на поток вызывающего.
thread_local uint8_t tl_LastReject = 0;
// SAM-163 (R-02): полоса текущей подписки (EventBus::Publish ставит вокруг
// вызова колбэка; 0xFF — вне подписки). Inherit резолвится в неё, когда
// спавн идёт не из задачи пула.
thread_local uint8_t tl_SubLane = 0xFF;

std::atomic<bool> g_InDllDetach{false};
std::atomic<bool> g_HostProcessTerminating{false};

void InvokeJobVoidInner(void (*fn)(void *), void *ctx) noexcept {
  __try {
    fn(ctx);
  } __except (RecordSehFault(GetExceptionCode(), GetExceptionInformation())) {
  }
}

void InvokeJobVoidSEH(void (*fn)(void *), void *ctx) noexcept {
  PluginDispatchGuard guard(
      CoffEnvForAddress(reinterpret_cast<const void *>(fn)));
  // SAM-191: pool tasks run inside the watchdog flight registry (PollWatchdog
  // faults what never returns); a returned overrun only marks the profile.
  const void *addr = reinterpret_cast<const void *>(fn);
  const uint32_t tag =
      static_cast<uint32_t>(reinterpret_cast<uintptr_t>(fn));
  // SAM-191 (K-09): pool workers are preemptible — a 3 s overrun rides the
  // ladder, it never holds the module disabled.
  const int tok = WatchdogFlights().EnterAt(
      addr, tag, HostQpcUs(), host::WatchdogPolicy::EntryLevel::Worker);
  InvokeJobVoidInner(fn, ctx);
  uint64_t elapsed = 0;
  if (tok >= 0)
    WatchdogFlights().ExitAt(tok, HostQpcUs(), &elapsed);
  const WatchdogPolicy::Verdict wv = HostWatchdogExit(addr, tag, elapsed);
  // SAM-125: крэш задачи пула не убивает воркер (SEH выше уже сработал);
  // модуль уходит в Faulted, остальные задачи исполняются дальше.
  uint32_t code = 0;
  const void *fault_addr = nullptr;
  const bool crashed = TakeLastSehFault(&code, &fault_addr);
  const bool hang = (wv == WatchdogPolicy::Verdict::Hang);
  if (hang || crashed) {
    CoffEnvironment *fault_env =
        CoffEnvForAddress(reinterpret_cast<const void *>(fn));
    HostOnPluginFault(fault_env, hang ? WatchdogPolicy::kHangFaultCode : code,
                      hang ? addr : fault_addr);
  }
}

void InvokeJobParItemInner(void (*fn)(void *, uint32_t), void *,
                           uint32_t) noexcept;
void InvokeJobParItemSEH(void (*fn)(void *, uint32_t), void *ctx,
                         uint32_t idx) noexcept {
  PluginDispatchGuard guard(
      CoffEnvForAddress(reinterpret_cast<const void *>(fn)));
  // SAM-191: parallel items share the task watchdog path (PollWatchdog
  // faults what never returns; a returned overrun only marks the profile).
  const void *addr = reinterpret_cast<const void *>(fn);
  const uint32_t tag =
      static_cast<uint32_t>(reinterpret_cast<uintptr_t>(fn) ^ idx);
  // SAM-191 (K-09): pool workers are preemptible — a 3 s overrun rides the
  // ladder, it never holds the module disabled.
  const int tok = WatchdogFlights().EnterAt(
      addr, tag, HostQpcUs(), host::WatchdogPolicy::EntryLevel::Worker);
  InvokeJobParItemInner(fn, ctx, idx);
  uint64_t elapsed = 0;
  if (tok >= 0)
    WatchdogFlights().ExitAt(tok, HostQpcUs(), &elapsed);
  const WatchdogPolicy::Verdict wv = HostWatchdogExit(addr, tag, elapsed);
  uint32_t code = 0;
  const void *fault_addr = nullptr;
  const bool crashed = TakeLastSehFault(&code, &fault_addr);
  const bool hang = (wv == WatchdogPolicy::Verdict::Hang);
  if (hang || crashed) {
    CoffEnvironment *fault_env =
        CoffEnvForAddress(reinterpret_cast<const void *>(fn));
    HostOnPluginFault(fault_env, hang ? WatchdogPolicy::kHangFaultCode : code,
                      hang ? addr : fault_addr);
  }
}

void InvokeJobParItemInner(void (*fn)(void *, uint32_t), void *ctx,
                           uint32_t idx) noexcept {
  __try {
    fn(ctx, idx);
  } __except (RecordSehFault(GetExceptionCode(), GetExceptionInformation())) {
  }
}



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

// SAM-173: порядок колонок кольца обязан совпадать с dota::ColumnId
// (типизированные колонки строятся поверх этого же SoA-вида). Единственный
// TU, тянущий dota/columns.hpp в хосте (гигантский schema-трейт — только
// здесь, не в snapshot_ring.hpp).
static_assert(kSnapColumns == dota::kColumnCount,
              "SAM-173: ring column count drifted from dota::ColumnId");
static_assert(static_cast<uint32_t>(dota::ColumnId::Handles) == 0 &&
                  static_cast<uint32_t>(dota::ColumnId::Positions) == 1 &&
                  static_cast<uint32_t>(dota::ColumnId::Healths) == 2 &&
                  static_cast<uint32_t>(dota::ColumnId::MaxHealths) == 3 &&
                  static_cast<uint32_t>(dota::ColumnId::Manas) == 4 &&
                  static_cast<uint32_t>(dota::ColumnId::Teams) == 5 &&
                  static_cast<uint32_t>(dota::ColumnId::Flags) == 6,
              "SAM-173: ring column order drifted from dota::ColumnId");

// SAM-162 [R-05 шаг 2]: публикация staging-черновика в COW-кольцо —
// строго на границе тика. Мок-мутации сцены (спавн/апдейт/SetTime) лишь
// перестраивают staging через RebuildSoACacheLocked; иначе каждый спавн
// клал бы версию в кольцо и счётчик версий рос бы без тиков.
// Вызывается под g_Ind.mtx из обоих путей тика (mock/live).
void PublishSnapshotLocked() {
  // SAM-173 [B1-6]: per-cell тики изменений — здесь, при сборке снимка.
  // Prev — head кольца (опубликованные чанки прошлого тика), cur — staging.
  // Маска V1 — все колонки; список подписчиков знает кодоген волны 2.
  dota::SoAEntityView cur_view{};
  cur_view.count = g_Ind.soa_handles.size();
  cur_view.handles = g_Ind.soa_handles.data();
  cur_view.positions = g_Ind.soa_positions.data();
  cur_view.healths = g_Ind.soa_healths.data();
  cur_view.max_healths = g_Ind.soa_max_healths.data();
  cur_view.manas = g_Ind.soa_manas.data();
  cur_view.teams = g_Ind.soa_teams.data();
  cur_view.flags = g_Ind.soa_flags.data();
  dota::SoAEntityView prev_view{};
  const bool had_head =
      g_Ind.snap_ring.HeadView(prev_view, nullptr, nullptr);
  // Двойной буфер тиков: cells выравнивается под cur и записывается,
  // prev_cells хранит тики прошлого тика под prev (перенос carry идёт
  // оттуда, иначе reorder с тем же count читал бы устаревшие слоты).
  auto &cells = g_Ind.col_cell_ticks;
  auto &prev_cells = g_Ind.col_prev_cell_ticks;
  const size_t need = cur_view.count * dota::kColumnCount;
  const size_t prev_need = prev_view.count * dota::kColumnCount;
  if (cells.size() != need)
    cells.assign(need, 0u); // смена числа строк — перебазировка, нули
  if (prev_cells.size() != prev_need)
    prev_cells.assign(prev_need, 0u);
  if (!had_head && cur_view.count == 0) {
    // Первая пустая публикация: кольцо ставит col_tick=tick (нет head для
    // наследования) — часы повторяют, иначе разойдутся навсегда.
    for (size_t c = 0; c < kSnapColumns; ++c)
      g_Ind.col_lane_ticks[c] = g_Runtime.tick_count;
  } else {
    dota::UpdateColumnTicks(prev_view, cur_view, dota::kAllSnapshotColumns,
                            g_Runtime.tick_count,
                            std::span<const uint32_t>(prev_cells),
                            std::span<uint32_t>(cells),
                            g_Ind.col_lane_ticks);
    // cells теперь выровнены под cur (= prev следующего тика): меняем
    // местами без копирования; следующий тик перезапишет всё подписанное.
    cells.swap(prev_cells);
  }
  const SnapColumnBytes cols[kSnapColumns] = {
      {g_Ind.soa_handles.data(),
       g_Ind.soa_handles.size() * sizeof(dota::Handle)},
      {g_Ind.soa_positions.data(),
       g_Ind.soa_positions.size() * sizeof(dota::Vec3)},
      {g_Ind.soa_healths.data(),
       g_Ind.soa_healths.size() * sizeof(float)},
      {g_Ind.soa_max_healths.data(),
       g_Ind.soa_max_healths.size() * sizeof(float)},
      {g_Ind.soa_manas.data(), g_Ind.soa_manas.size() * sizeof(float)},
      {g_Ind.soa_teams.data(), g_Ind.soa_teams.size() * sizeof(uint8_t)},
      {g_Ind.soa_flags.data(), g_Ind.soa_flags.size() * sizeof(uint32_t)},
  };
  // COW-дифф против head: чистые колонки делят кусок, грязные копируются.
  g_Ind.snap_ring.Publish(g_Runtime.tick_count, g_Ind.soa_handles.size(), cols);
  // SAM-173: per-column часы обязаны повторять кольцо (достройка SAM-118,
  // не вторые часы): UpdateColumnTicks сравнивает те же байты тем же
  // побитовым равенством, разница числа строк грязнит обе стороны.
  dota::SoAEntityView head_view{};
  uint32_t head_col[kSnapColumns]{};
  if (g_Ind.snap_ring.HeadView(head_view, nullptr, head_col)) {
    for (size_t c = 0; c < kSnapColumns; ++c)
      FN_ASSERT(g_Ind.col_lane_ticks[c] == head_col[c],
                "columns: lane tick diverged from ring col_tick");
  }
}




std::mutex g_FeedMtx;
FeedRing<dota::ChatLineEvent> g_FeedChat;
FeedRing<dota::OverheadEvent> g_FeedOverhead;
FeedRing<dota::TextInputEvent> g_FeedText;
FeedRing<dota::GameEventAbi> g_FeedGame;
FeedRing<dota::GameEventExAbi, dota::kGameEventExRingCap> g_FeedGameEx;
FeedRing<dota::GestureEvent> g_FeedGesture;
FeedRing<dota::Handle> g_FeedSpawned;
FeedRing<dota::Handle> g_FeedDying;
FeedRing<dota::PingEventAbi> g_FeedPing;
FeedRing<dota::SoundEventAbi> g_FeedSound;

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
  g_FeedPing = {};
  g_FeedSound = {};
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

void RecordDamageHistory(dota::Handle attacker, dota::Handle victim,
                         dota::Handle inflictor, float damage,
                         float game_time, uint32_t damage_bits) {
  std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
  const float gt = game_time > 0.0f ? game_time : g_Runtime.game_time;
  g_Runtime.damage_history.push_back(DamageHistoryEntry{
      attacker, victim, inflictor, damage, gt, damage_bits});
  if (g_Runtime.damage_history.size() > 512) {
    g_Runtime.damage_history.erase(g_Runtime.damage_history.begin());
  }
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

  // SAM-31: attribute damage from the schema-verified entity_hurt keys
  // (entindex_killed/attacker/inflictor, damage, damagebits). Missing or
  // stale indices stay empty handles (world damage has no attacker, plain
  // attacks no inflictor); events without a resolvable victim + damage key
  // are dropped instead of fabricating attribution.
  if (ev.name == static_cast<dota::Hash32>(
                     dota::game_events::GameEventId::EntityHurt)) {
    using dota::game_events::GameEventKey;
    int64_t victim_idx = -1;
    int64_t attacker_idx = -1;
    int64_t inflictor_idx = -1;
    int64_t damage_bits = 0;
    float damage = 0.0f;
    bool has_damage = false;
    for (uint8_t k = 0; k < ev.value_count; ++k) {
      const dota::GameEventValueAbi &v = ev.values[k];
      if (v.type == static_cast<uint8_t>(GameEventKeyType::Float)) {
        if (v.key_hash == static_cast<uint32_t>(GameEventKey::Damage)) {
          damage = v.f;
          has_damage = true;
        }
        continue;
      }
      if (v.key_hash == static_cast<uint32_t>(GameEventKey::EntindexKilled))
        victim_idx = v.i;
      else if (v.key_hash ==
               static_cast<uint32_t>(GameEventKey::EntindexAttacker))
        attacker_idx = v.i;
      else if (v.key_hash ==
               static_cast<uint32_t>(GameEventKey::EntindexInflictor))
        inflictor_idx = v.i;
      else if (v.key_hash == static_cast<uint32_t>(GameEventKey::Damagebits))
        damage_bits = v.i;
    }
    const dota::Handle victim =
        victim_idx >= 0
            ? host_impl::Entity_FromIndex(static_cast<int32_t>(victim_idx))
            : dota::Handle{};
    if (victim.IsValid() && has_damage) {
      const dota::Handle attacker =
          attacker_idx >= 0
              ? host_impl::Entity_FromIndex(static_cast<int32_t>(attacker_idx))
              : dota::Handle{};
      const dota::Handle inflictor =
          inflictor_idx >= 0
              ? host_impl::Entity_FromIndex(static_cast<int32_t>(inflictor_idx))
              : dota::Handle{};
      float game_time = 0.0f;
      {
        std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
        game_time = g_Runtime.game_time;
      }
      RecordDamageHistory(attacker, victim, inflictor, damage, game_time,
                          static_cast<uint32_t>(damage_bits));
      dota::EntityHurtEventAbi hurt{};
      hurt.source = attacker;
      hurt.target = victim;
      hurt.ability = inflictor;
      hurt.damage = damage;
      hurt.game_time = game_time;
      g_EventBus.Publish(dota::Hash64Str("OnEntityHurt"), &hurt, sizeof(hurt));
    }
  }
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

void FeedPushPing(const dota::PingEventAbi &in) {
  dota::PingEventAbi ev = in;
  if (ev.game_time <= 0.0f) {
    std::lock_guard<std::recursive_mutex> rlock(g_Runtime.mtx);
    ev.game_time = g_Runtime.game_time;
  }
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedPing.Push(ev);
  }
  g_EventBus.Publish(dota::Hash64Str("OnPing"), &ev, sizeof(ev));
}

void FeedPushSound(const dota::SoundEventAbi &ev) {
  {
    std::lock_guard<std::mutex> lock(g_FeedMtx);
    g_FeedSound.Push(ev);
  }
  g_EventBus.Publish(dota::Hash64Str("OnGameSound"), &ev, sizeof(ev));
}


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

// ==================== EventBus ====================

uint64_t EventBus::Subscribe(dota::TopicId topic, dota::EventCallback cb,
                             void *ctx, int32_t priority,
                             bool intercept_entitled) {
  if (!cb)
    return 0;
  std::lock_guard<std::mutex> lock(mtx_);
  uint64_t id = next_id_++;
  subs_.push_back({id, topic, cb, ctx, priority, intercept_entitled});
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
  // SAM-178: fast-path for the hot tick path — no subscribers means no
  // delivery and no scan at all; otherwise one lock+scan per Publish, not
  // per subscriber, and an atomic "none suspended" hint skips the scan when
  // nothing is suspended (no IsSuspended call runs).
  if (snapshot.empty())
    return dota::Enum::Flow::Continue;
  const bool any_suspended = GetModuleManager().AnySuspended();
  for (const auto &s : snapshot) {
    if (!GetModuleManager().IsLiveCodeAddress(
            reinterpret_cast<const void *>(s.cb))) {
      // Stale subscriber from an unloaded/failed plugin image. Dropping it is
      // safer than invoking code that may already be unmapped.
      continue;
    }
    // SAM-178 (plan_v3 K-02/K-15): a mode-suspended module receives no ticks
    // or data events; the host resumes it with a state hop. The two notices
    // bypass the gate: OnModeChanged tells the freshly suspended module why
    // it stopped (cleanup on leaving Match is impossible without it), and
    // OnServiceLost tells a suspended consumer its provider died.
    const bool suspend_gated = topic != dota::Topic::OnModeChanged &&
                               topic != dota::Topic::OnServiceLost;
    if (suspend_gated && any_suspended &&
        GetModuleManager().IsSuspendedCodeAddress(
            reinterpret_cast<const void *>(s.cb))) {
      continue;
    }
    PluginDispatchGuard guard(
        CoffEnvForAddress(reinterpret_cast<const void *>(s.cb)));
    // SAM-163 (R-02): полоса подписки на время колбэка — задачи Inherit,
    // спавнящиеся из хендлера, наследуют приоритет подписки. Save/restore:
    // Publish реентерабелен (колбэк может публиковать вложенно).
    const uint8_t prev_sub_lane = tl_SubLane;
    tl_SubLane = HostJobSystem::SubLaneForPriority(s.priority);
    dota::Enum::Flow flow = dota::Enum::Flow::Continue;
    DWORD exc_code = 0;
    // SAM-191 (plan_v3 K-09; Q-30: budgets removed): one fixed watchdog.
    // The flight registry sees the entry even when it never returns; the
    // shared exit path marks 250 ms in the profile (log + LongTick journal
    // + recorder, no fault). 3 s is a hang and rides the fault path below
    // with the synthetic hang code (single ladder, docs/recovery.md).
    const void *cb_addr = reinterpret_cast<const void *>(s.cb);
    const uint32_t tag32 = static_cast<uint32_t>(topic);
    const int flight = WatchdogFlights().EnterAt(cb_addr, tag32, HostQpcUs());
    const bool invoked = InvokeSubscriberSEH(s.cb, s.ctx, payload,
                                             payload_size, &flow, &exc_code);
    uint64_t elapsed_us = 0;
    if (flight >= 0)
      WatchdogFlights().ExitAt(flight, HostQpcUs(), &elapsed_us);
    tl_SubLane = prev_sub_lane;
    const WatchdogPolicy::Verdict wv =
        HostWatchdogExit(cb_addr, tag32, elapsed_us);
    const bool hang = (wv == WatchdogPolicy::Verdict::Hang);
    if (!invoked || hang) {
      // SAM-125: полный Faulted вместо точечного unsub. Первый крэш модуля
      // отписывает все его тики/события, отменяет задачи и пишет отчёт.
      // SAM-191: зависший (3 с) идёт тем же путём с синтетическим кодом и
      // fault_addr = зависший колбэк (символизация назовёт «завис в Y»).
      uint32_t code = hang ? WatchdogPolicy::kHangFaultCode : exc_code;
      const void *fault_addr = hang ? cb_addr : nullptr;
      if (!hang)
        TakeLastSehFault(&code, &fault_addr);
      CoffEnvironment *fault_env = CoffEnvForAddress(cb_addr);
      // K-09: подписчик входит в реестр с уровнем Game (pinned) — зависший
      // (3 с) держится выключенным до обновления/включения, как в
      // PollWatchdog; крэш едет обычной лестницей.
      if (fault_env &&
          HostOnPluginFault(fault_env, code, fault_addr, hang)) {
        char msg[192]{};
        if (hang) {
          std::snprintf(msg, sizeof(msg),
                        "[Fentanyl] hang (3 s, %llu us) in EventBus "
                        "subscriber (topic=0x%llX); plugin stopped with "
                        "error, report queued\n",
                        static_cast<unsigned long long>(elapsed_us),
                        static_cast<unsigned long long>(topic));
        } else {
          std::snprintf(msg, sizeof(msg),
                        "[Fentanyl] SEH exception 0x%08lX in EventBus "
                        "subscriber (topic=0x%llX); plugin stopped with "
                        "error, report queued\n",
                        static_cast<unsigned long>(code),
                        static_cast<unsigned long long>(topic));
        }
        OutputDebugStringA(msg);
        continue;
      }
      char msg[192]{};
      if (hang) {
        std::snprintf(msg, sizeof(msg),
                      "[Fentanyl] hang (3 s) in EventBus subscriber "
                      "(topic=0x%llX); unsubscribing the hanging callback\n",
                      static_cast<unsigned long long>(topic));
      } else {
        std::snprintf(msg, sizeof(msg),
                      "[Fentanyl] SEH exception 0x%08lX in EventBus "
                      "subscriber (topic=0x%llX); unsubscribing the crashing "
                      "callback\n",
                      static_cast<unsigned long>(code),
                      static_cast<unsigned long long>(topic));
      }
      OutputDebugStringA(msg);
      Unsubscribe(s.id); // disable the crashing plugin callback
      if (!fault_env)
        GetModuleManager().MarkDllFaulted(reinterpret_cast<const void *>(s.cb),
                                          code);
      std::lock_guard<std::mutex> ilock(g_Ind.mtx);
      dota::FlightRecordEntry rec{};
      rec.tick = g_Runtime.tick_count;
      rec.game_time = g_Runtime.game_time;
      rec.category = 3; // Anomaly
      rec.tag_hash =
          static_cast<uint32_t>(topic ^ static_cast<uint64_t>(code));
      RecordInternalLocked(rec);
      continue;
    }
    // SAM-175: an unentitled subscriber's Consume on a lifecycle topic is not
    // middleware, it is tick starvation — degrade to Continue. Entitled
    // subscribers and non-lifecycle topics keep Consume semantics.
    if (flow == dota::Enum::Flow::Consume) {
      if (!s.intercept_entitled && dota::Topic::IsLifecycleTopic(topic))
        continue;
      return dota::Enum::Flow::Consume;
    }
  }
  return dota::Enum::Flow::Continue;
}

void EventBus::Clear() {
  std::lock_guard<std::mutex> lock(mtx_);
  subs_.clear();
}

#include "detail/mock_world.inl"
} // namespace host
