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

// Split from schema_bridge.cpp (feat/host-split): byte-verbatim move, zero behavior change. // -> schema_bridge_abi_entities.cpp
namespace host_impl {
// ==================== host_impl::* ABI Implementation ====================


void *Mem_Alloc(size_t size, size_t align) {
  // SAM-174: the plugin heap is one per module (quota heap, freed on unload).
  // Untagged legacy entry: class Plugin, unknown allocation site.
  return host::QuotaAllocTaggedForEnv(
      host::ResolveCallerCoffEnv(), size, align,
      static_cast<uint8_t>(dota::MemClass::Plugin), 0, 0);
}

void Mem_Free(void *ptr) {
  // SAM-174 round 2: cross-guard included — a guarded pointer handed here
  // is drained from its VirtualAlloc span inside QuotaFreeForEnv, never
  // through _aligned_free, so the layer stays total over both allocators.
  host::QuotaFreeForEnv(host::ResolveCallerCoffEnv(), ptr, 0, 0);
}

// SAM-174: class- and site-tagged plugin-heap alloc (R-19: no limits, only
// accounting; the sweep frees whatever is outstanding on unload).
void *Mem_AllocTagged(size_t size, size_t align, uint8_t mem_class,
                      uint32_t file_hash, uint32_t line) {
  return host::QuotaAllocTaggedForEnv(host::ResolveCallerCoffEnv(), size,
                                      align, mem_class, file_hash, line);
}

size_t Mem_LeakCount() {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  return host::g_Ind.quota_alloc_sizes.size() +
         host::g_Ind.guarded_allocs.size();
}

bool Mem_LeakAt(size_t index, dota::MemLeakInfo *out) {
  if (out == nullptr)
    return false;
  // SAM-174 review round 1: one locked snapshot of the side holding the
  // index, nth_element to the i-th address. The Count/At pair stays a
  // best-effort enumeration under concurrent alloc/free, but a single At
  // call can no longer skip or repeat entries: the order is deterministic
  // for a fixed ledger content. Full enumeration via Count+At is O(N^2),
  // acceptable for this small-N debug/test path (bulk dumps go through
  // the unload sweep report instead).
  size_t heap_n = 0;
  {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    heap_n = host::g_Ind.quota_alloc_sizes.size();
  }
  const auto by_key = [](const auto &a, const auto &b) {
    return a.first < b.first;
  };
  if (index < heap_n) {
    std::vector<std::pair<uintptr_t, host::IndustrialState::QuotaAllocRecord>>
        heap;
    {
      std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
      heap.assign(host::g_Ind.quota_alloc_sizes.begin(),
                  host::g_Ind.quota_alloc_sizes.end());
    }
    if (index >= heap.size())
      return false;
    std::nth_element(heap.begin(), heap.begin() + index, heap.end(), by_key);
    const auto &rec = heap[index].second;
    out->size_bytes = rec.size;
    // SAM-174 round 2: the owning module travels with the record, so
    // leaks of different plugins stay distinguishable through the API.
    // owner_module is snapshotted at alloc time: this read never touches
    // env, which a parallel unload may have destroyed after the snapshot.
    out->owner_module = rec.owner_module;
    out->mem_class = rec.mem_class;
    out->file_hash = rec.file_hash;
    out->line = rec.line;
    return true;
  }
  const size_t gi = index - heap_n;
  std::vector<std::pair<uintptr_t, host::IndustrialState::GuardedAllocRecord>>
      guarded;
  {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    guarded.assign(host::g_Ind.guarded_allocs.begin(),
                   host::g_Ind.guarded_allocs.end());
  }
  if (gi >= guarded.size())
    return false;
  std::nth_element(guarded.begin(), guarded.begin() + gi, guarded.end(),
                   by_key);
  const auto &grec = guarded[gi].second;
  out->size_bytes = grec.user_bytes;
  out->owner_module = grec.owner_module;
  out->mem_class = static_cast<uint8_t>(dota::MemClass::Plugin);
  out->file_hash = grec.file_hash;
  out->line = grec.line;
  return true;
}

bool Mem_ClassStats(uint8_t mem_class, size_t *out_bytes, size_t *out_count) {
  if (mem_class >= host::IndustrialState::kMemClassCount)
    return false;
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  // SAM-174 round 2: heap bytes plus both transient bump halves (live arena
  // bytes at any moment are active + grace, as promised in
  // schema_bridge_internal.hpp), so Frame/Tick split reads are real.
  const size_t arena_bytes =
      host::g_Ind.arena_half_class_bytes[0][mem_class] +
      host::g_Ind.arena_half_class_bytes[1][mem_class];
  const size_t arena_count =
      host::g_Ind.arena_half_class_count[0][mem_class] +
      host::g_Ind.arena_half_class_count[1][mem_class];
  if (out_bytes != nullptr)
    *out_bytes = host::g_Ind.mem_class_bytes[mem_class] + arena_bytes;
  if (out_count != nullptr)
    *out_count = host::g_Ind.mem_class_count[mem_class] + arena_count;
  return true;
}

// SAM-174 (+round 3 bump split): per-module split of the class ledger
// (key = module_id, 0 = host/test caller). Heap bytes come from the ledger;
// live bump-arena bytes per module come from the env slots of both halves
// (active + grace, the same window as the global read). env-null (host/test)
// bump traffic is never recorded and stays global-only by design.
bool Mem_ModuleClassStats(uint64_t module_id, uint8_t mem_class,
                          size_t *out_bytes, size_t *out_count) {
  if (mem_class >= host::IndustrialState::kMemClassCount)
    return false;
  size_t bytes = 0, count = 0;
  {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    auto it = host::g_Ind.mem_class_by_module.find(module_id);
    if (it != host::g_Ind.mem_class_by_module.end()) {
      bytes = it->second.bytes[mem_class];
      count = it->second.count[mem_class];
    }
    for (uint32_t h = 0; h < 2; ++h) {
      const size_t n = host::g_Ind.arena_half_env_n[h];
      for (size_t i = 0; i < n; ++i) {
        const auto &slot = host::g_Ind.arena_half_env[h][i];
        if (slot.env == nullptr || slot.env->module_id != module_id)
          continue;
        bytes += slot.class_bytes[mem_class];
        count += slot.class_count[mem_class];
      }
    }
  }
  if (out_bytes != nullptr)
    *out_bytes = bytes;
  if (out_count != nullptr)
    *out_count = count;
  return true;
}

// SAM-174 round 2: env-parameterized dev guard-page alloc. The user block
// ends exactly at the NOACCESS page (user == guard - user_size): both are
// multiples of the normalized power-of-two align, so any overrun faults
// immediately instead of landing in slack. Over-aligned (> page) or absurd
// sizes fall back to the tagged quota heap, still ledger-tracked, so the
// paired Mem_FreeGuarded drains them instead of leaking to unload.
void *Mem_AllocGuardedForEnv(host::CoffEnvironment *env, size_t size,
                             size_t align, uint32_t file_hash,
                             uint32_t line) {
  constexpr size_t kPage = 4096;
  constexpr uint8_t kClass = static_cast<uint8_t>(dota::MemClass::Plugin);
  const size_t al = host::NormalizePowerOfTwoAlign(align);
  if (al > kPage || size >= (SIZE_MAX >> 1))
    return host::QuotaAllocTaggedForEnv(env, size, al, kClass, file_hash,
                                       line);
  const size_t sz = size ? size : 1;
  // SAM-174 review round 1: guard pages join the quota (the same sz the
  // release heap charges), so a dev over-quota alloc refuses exactly where
  // release would. The page overhead stays uncharged (dev-only cost).
  if (env) {
    size_t eused = env->quota_used.load(std::memory_order_relaxed);
    for (;;) {
      const size_t elim = env->quota_limit.load(std::memory_order_relaxed);
      if (eused + sz > elim)
        return nullptr;
      if (env->quota_used.compare_exchange_weak(eused, eused + sz,
                                                std::memory_order_relaxed,
                                                std::memory_order_relaxed))
        break;
    }
  }
  {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    if (host::g_Ind.quota_used_bytes + sz > host::g_Ind.quota_limit_bytes) {
      if (env)
        env->quota_used.fetch_sub(sz, std::memory_order_relaxed);
      return nullptr;
    }
    host::g_Ind.quota_used_bytes += sz;
    if (host::g_Ind.quota_used_bytes > host::g_Ind.quota_peak_bytes)
      host::g_Ind.quota_peak_bytes = host::g_Ind.quota_used_bytes;
  }
  // Round the user size up to the normalized align; guard is page-aligned
  // and al divides the page, so guard - user_size stays al-aligned: the
  // user range hugs the guard page with no mask and no slack.
  const size_t user_size = (sz + al - 1) / al * al;
  const size_t pages = (user_size + kPage - 1) / kPage;
  const size_t total = pages * kPage + kPage;
  uint8_t *base = static_cast<uint8_t *>(
      VirtualAlloc(nullptr, total, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
  if (base == nullptr) {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    host::g_Ind.quota_used_bytes =
        host::g_Ind.quota_used_bytes >= sz
            ? host::g_Ind.quota_used_bytes - sz
            : 0;
    if (env)
      env->quota_used.fetch_sub(sz, std::memory_order_relaxed);
    return nullptr;
  }
  uint8_t *guard = base + pages * kPage;
  DWORD old = 0;
  if (!VirtualProtect(guard, kPage, PAGE_NOACCESS, &old)) {
    VirtualFree(base, 0, MEM_RELEASE);
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    host::g_Ind.quota_used_bytes =
        host::g_Ind.quota_used_bytes >= sz
            ? host::g_Ind.quota_used_bytes - sz
            : 0;
    if (env)
      env->quota_used.fetch_sub(sz, std::memory_order_relaxed);
    return nullptr;
  }
  void *user = guard - user_size;
  {
    std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
    host::IndustrialState::GuardedAllocRecord grec{};
    grec.base = base;
    grec.total_bytes = total;
    grec.user_bytes = user_size;
    grec.charged_bytes = sz;
    grec.env = env;
    grec.owner_module = env != nullptr ? env->module_id : 0;
    grec.file_hash = file_hash;
    grec.line = line;
    host::g_Ind.guarded_allocs[reinterpret_cast<uintptr_t>(user)] = grec;
    host::g_Ind.AddClassUsage(env, kClass, user_size);
  }
  if (host::g_Ind.tick_alloc_armed.load(std::memory_order_relaxed))
    host::g_Ind.tick_alloc_count.fetch_add(1, std::memory_order_relaxed);
  return user;
}

void *Mem_AllocGuarded(size_t size, size_t align) {
  return Mem_AllocGuardedForEnv(host::ResolveCallerCoffEnv(), size, align, 0,
                                0);
}

// SAM-174 round 1 (review): site-tagged guarded alloc — the dev leak ledger
// prints the allocation site like the tagged heap path does.
void *Mem_AllocGuardedAt(size_t size, size_t align, uint32_t file_hash,
                         uint32_t line) {
  return Mem_AllocGuardedForEnv(host::ResolveCallerCoffEnv(), size, align,
                                file_hash, line);
}

void Mem_FreeGuarded(void *ptr) {
  if (ptr == nullptr)
    return;
  if (host::FreeGuardedIfPresent(ptr))
    return;
  // Quota fallback of an over-aligned Mem_AllocGuarded (or any plain heap
  // block): drain through the ledger when known, silent no-op otherwise.
  if (host::QuotaAllocSize(ptr) > 0)
    host::QuotaFreeForEnv(host::ResolveCallerCoffEnv(), ptr, 0, 0);
}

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

void Engine_ExecuteCommand(std::string_view /*cmd*/) {
  // Gated + fail-closed: console execution needs the Elevated tier (same
  // trust root as ConVar writes via Permission_SetTier), and the live
  // ICvar/exec contract is UNVERIFIED, so even an allowed call cannot
  // execute. Both paths diagnose loudly instead of silently dropping.
  constexpr uint8_t kElevated =
      static_cast<uint8_t>(dota::Enum::PermissionTier::Elevated);
  if (Permission_GetTier() < kElevated) {
    OutputDebugStringA("[Fentanyl] Engine_ExecuteCommand denied: tier < "
                       "Elevated (fail-closed)\n");
  }
  NoteLiveDrop(host::g_Omni.drop_exec, "Engine_ExecuteCommand",
               static_cast<uint32_t>(dota::Hash("Engine_ExecuteCommand")));
}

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
  // Short aliases ("GameRules", ...) are the plugin API contract and stay;
  // engine class names come from the dump-derived census (just gen-routing).
  if (singleton_name_hash == dota::Hash("GameRules") ||
      singleton_name_hash == dota::scan::kPinGamerules) {
    return host::g_Runtime.gamerules_handle;
  }
  if (singleton_name_hash == dota::Hash("PlayerResource") ||
      singleton_name_hash == dota::scan::kScanPlayerRes) {
    return host::g_Runtime.player_resource_handle;
  }
  if (singleton_name_hash == dota::Hash("LocalPlayerController") ||
      singleton_name_hash == dota::scan::kScanPlayerCtrl) {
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
      return class_hash == dota::scan::kPinBuff;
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

// SAM-174: per-tick handle->pointer cache counters for the profiler overlay
// (repeat access within a tick costs one load — the B0-8 gate).
void Entity_CacheStats(uint64_t *out_hits, uint64_t *out_misses) {
  if (out_hits != nullptr)
    *out_hits = host::g_Ind.entity_cache_hits.load(std::memory_order_relaxed);
  if (out_misses != nullptr)
    *out_misses =
        host::g_Ind.entity_cache_misses.load(std::memory_order_relaxed);
}

// SAM-174 round 2: arm (and zero) the cache counters for a profiling window;
// disarm freezes them for the read. The hot path reads the flag once and
// counts only while armed, so the release hot path pays one predictable
// branch instead of atomic RMWs.
void Entity_CacheStatsArm(bool enable) {
  if (enable) {
    host::g_Ind.entity_cache_hits.store(0, std::memory_order_relaxed);
    host::g_Ind.entity_cache_misses.store(0, std::memory_order_relaxed);
  }
  host::g_Ind.entity_cache_stats_armed.store(enable,
                                             std::memory_order_relaxed);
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
} // namespace host_impl
