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
#include "schema_bridge_internal.hpp"

// Split from schema_bridge.cpp (feat/host-split): byte-verbatim move, zero behavior change. // -> schema_bridge_abi_core.cpp
namespace host_impl {
// ==================== Industrial C++20/23 Core ABI Implementations
// ====================

float Clock_GetEngineTime() {
  // Время движка идёт и на паузе: аптайм процесса, а не время матча
  // (иначе на паузе эпоха Engine сливалась бы с Game).
  return static_cast<float>(static_cast<double>(GetTickCount64()) * 0.001);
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

} // namespace host_impl

// SAM-174 round 1: single normalization rule shared by the quota heap, the
// guard-page allocator and the tagged bump arena (at least pointer-sized,
// rounded up to a power of two).
size_t host::NormalizePowerOfTwoAlign(size_t align) noexcept {
  size_t a = align > 0 ? align : 16;
  if ((a & (a - 1)) != 0) {
    size_t p = 1;
    while (p < a && p <= (size_t{1} << 30))
      p <<= 1;
    a = p;
  }
  return a;
}

namespace host_impl {

namespace {

// SAM-174 round 1: kArenaUntagged = legacy Arena_Alloc (no class ledger,
// behavior unchanged); any valid class routes the committed delta to the
// per-half class counters read via Mem_ClassStats.
constexpr uint8_t kArenaUntagged = 0xFF;

void *ArenaAllocImpl(size_t bytes, size_t align, uint8_t mem_class) {
  if (bytes == 0)
    return nullptr;
  if (mem_class != kArenaUntagged &&
      mem_class >= host::IndustrialState::kMemClassCount)
    return nullptr;
  size_t a = host::NormalizePowerOfTwoAlign(align);
  if (host::tl_InWorkerThread && host::tl_WorkerScratchPtr) {
    size_t cur = host::tl_WorkerOffset;
    size_t aligned = (cur + a - 1) & ~(a - 1);
    if (aligned < cur || bytes > host::kWorkerScratchCap ||
        aligned > host::kWorkerScratchCap - bytes) {
      return nullptr;
    }
    void *ptr = host::tl_WorkerScratchPtr + aligned;
    host::tl_WorkerOffset = aligned + bytes;
    // SAM-174 round 1 (review): worker scratch is per-job transient storage,
    // not live half bytes — it never joins arena_half_class_*. Counting it
    // there double-counted every job item (tl_WorkerOffset = 0 resets carry
    // no per-class split to decrement) and left dead bytes reported as live.
    // Worker traffic stays unattributed (no env ledger), consistently in
    // both the global and the per-module reads.
    return ptr;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  const uint32_t ac = host::g_Ind.arena_active;
  uint8_t *base = (ac == 0 ? host::g_Ind.arena_half_a
                           : host::g_Ind.arena_half_b)
                      .data();
  if (!base)
    return nullptr;
  size_t cur = host::g_Ind.arena_half_offset[ac];
  size_t aligned = (cur + a - 1) & ~(a - 1);
  if (aligned < cur || bytes > host::IndustrialState::kArenaCap ||
      aligned > host::IndustrialState::kArenaCap - bytes) {
    return nullptr;
  }
  // SAM-118: arena draws on the quota. Only newly committed bytes are
  // charged (bump reuse within the half is free); the recycled half is
  // credited back on flip/reset. A caller module's own limit bounds its
  // footprint (module size knob rides on LoadPluginEx/CoffSetModuleQuota):
  // reserve the module charge first (CAS, exact like QuotaAllocForEnv),
  // roll it back if the global cap refuses.
  const size_t delta = aligned + bytes - cur;
  host::CoffEnvironment *env = host::ResolveCallerCoffEnv();
  if (env) {
    size_t eused = env->quota_used.load(std::memory_order_relaxed);
    for (;;) {
      const size_t elim = env->quota_limit.load(std::memory_order_relaxed);
      if (eused + delta > elim)
        return nullptr;
      if (env->quota_used.compare_exchange_weak(eused, eused + delta,
                                                std::memory_order_relaxed,
                                                std::memory_order_relaxed))
        break;
    }
  }
  if (host::g_Ind.quota_used_bytes + delta > host::g_Ind.quota_limit_bytes) {
    if (env)
      env->quota_used.fetch_sub(delta, std::memory_order_relaxed);
    return nullptr;
  }
  if (env) {
    // Heap-free footprint record (fixed inline table, linear scan): the
    // tick path must not allocate. Table-full is pathological; roll the
    // module charge back. Untagged legacy traffic keeps the bytes
    // global-only (still capped); a tagged class that cannot be recorded
    // per-module fails instead, so the global and per-module class splits
    // stay exact until the next flip (a sweep could never drain bytes no
    // slot remembers).
    auto &uses = host::g_Ind.arena_half_env[ac];
    size_t &n = host::g_Ind.arena_half_env_n[ac];
    bool recorded = false;
    for (size_t i = 0; i < n; ++i) {
      if (uses[i].env == env) {
        uses[i].bytes += delta;
        // SAM-174 round 3: per-module class split for bump bytes (Frame/Tick
        // in Mem_ModuleClassStats); untagged legacy traffic has no class.
        if (mem_class != kArenaUntagged) {
          uses[i].class_bytes[mem_class] += delta;
          uses[i].class_count[mem_class] += 1;
        }
        recorded = true;
        break;
      }
    }
    if (!recorded && n < host::IndustrialState::kArenaEnvSlots) {
      uses[n].env = env;
      uses[n].bytes = delta;
      for (size_t c = 0; c < host::IndustrialState::kMemClassCount; ++c) {
        uses[n].class_bytes[c] = 0;
        uses[n].class_count[c] = 0;
      }
      if (mem_class != kArenaUntagged) {
        uses[n].class_bytes[mem_class] = delta;
        uses[n].class_count[mem_class] = 1;
      }
      ++n;
      recorded = true;
    }
    if (!recorded) {
      env->quota_used.fetch_sub(delta, std::memory_order_relaxed);
      if (mem_class != kArenaUntagged)
        return nullptr;
    }
  }
  host::g_Ind.quota_used_bytes += delta;
  if (host::g_Ind.quota_used_bytes > host::g_Ind.quota_peak_bytes)
    host::g_Ind.quota_peak_bytes = host::g_Ind.quota_used_bytes;
  if (mem_class != kArenaUntagged) {
    host::g_Ind.arena_half_class_bytes[ac][mem_class] += delta;
    host::g_Ind.arena_half_class_count[ac][mem_class] += 1;
    // SAM-174 review round 1: append to the LIFO tag log, so
    // Arena_RestoreWatermark can roll the freed tail out of the class
    // ledgers (global half + owner slot) exactly. Adjacent entries merge
    // only when contiguous (same owner, class, no gap): an untagged alloc
    // in between breaks the range, keeping every entry one class.
    auto &taglog = host::g_Ind.arena_half_taglog[ac];
    size_t &tag_n = host::g_Ind.arena_half_taglog_n[ac];
    constexpr size_t kTagCap = host::IndustrialState::kArenaTagLogCap;
    const size_t new_end = aligned + bytes;
    bool merged = false;
    if (tag_n > 0) {
      auto &top = taglog[tag_n - 1];
      if (top.env == env && top.mem_class == mem_class &&
          top.end_off == cur) {
        top.bytes += delta;
        top.end_off = new_end;
        top.count += 1;
        merged = true;
      }
    }
    if (!merged) {
      if (tag_n >= kTagCap) {
        // Overflow: drop the oldest entry. A restore reaching past the
        // dropped prefix under-debits (today's safe over-count), never
        // fabricates attribution.
        for (size_t i = 1; i < kTagCap; ++i)
          taglog[i - 1] = taglog[i];
        tag_n = kTagCap - 1;
      }
      taglog[tag_n] = {env, new_end, mem_class, delta, 1};
      ++tag_n;
    }
  }
  void *ptr = base + aligned;
  host::g_Ind.arena_half_offset[ac] = aligned + bytes;
  return ptr;
}

} // namespace

void *Arena_Alloc(size_t bytes, size_t align) {
  return ArenaAllocImpl(bytes, align, kArenaUntagged);
}

void *Arena_AllocTagged(size_t bytes, size_t align, uint8_t mem_class) {
  // SAM-174 round 1 (review): strict classes, symmetric with
  // QuotaAllocTaggedForEnv/Mem_ClassStats — 0xFF included. The untagged
  // legacy path is reachable only via Arena_Alloc, never via the verb.
  if (mem_class >= host::IndustrialState::kMemClassCount)
    return nullptr;
  return ArenaAllocImpl(bytes, align, mem_class);
}

void Arena_Reset() {
  if (host::tl_InWorkerThread) {
    host::tl_WorkerOffset = 0;
    return;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  const uint32_t ac = host::g_Ind.arena_active;
  const size_t committed = host::g_Ind.arena_half_offset[ac];
  host::g_Ind.quota_used_bytes =
      host::g_Ind.quota_used_bytes >= committed
          ? host::g_Ind.quota_used_bytes - committed
          : 0;
  for (size_t i = 0; i < host::g_Ind.arena_half_env_n[ac]; ++i)
    host::CreditArenaEnvLocked(host::g_Ind.arena_half_env[ac][i].env,
                               host::g_Ind.arena_half_env[ac][i].bytes);
  host::g_Ind.arena_half_env_n[ac] = 0;
  host::g_Ind.arena_half_offset[ac] = 0;
  // SAM-174 round 1: the reset half carries no live bump bytes anymore.
  for (size_t c = 0; c < host::IndustrialState::kMemClassCount; ++c) {
    host::g_Ind.arena_half_class_bytes[ac][c] = 0;
    host::g_Ind.arena_half_class_count[ac][c] = 0;
  }
  // SAM-174 review round 1: the tag log names the same dead bytes.
  host::g_Ind.arena_half_taglog_n[ac] = 0;
}

size_t Arena_GetUsedBytes() {
  if (host::tl_InWorkerThread) {
    return host::tl_WorkerOffset;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  return host::g_Ind.arena_half_offset[host::g_Ind.arena_active];
}

size_t Arena_SaveWatermark() {
  if (host::tl_InWorkerThread) {
    return host::tl_WorkerOffset;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  const uint32_t ac = host::g_Ind.arena_active;
  const size_t wm = host::g_Ind.arena_half_offset[ac];
  return ac == 0 ? wm : wm | host::IndustrialState::kArenaHalfTag;
}

void Arena_RestoreWatermark(size_t watermark) {
  // Debug check: an out-of-range watermark is a caller bug (stale save or
  // cross-thread/cross-arena restore: workers use a thread-local scratch
  // offset, the main thread the global arena). Log and ignore instead of
  // corrupting the allocator. The helper requires g_Ind.mtx held by the
  // caller (RecordInternalLocked is the locked form).
  auto note_bad_watermark_locked = [](size_t wm, size_t cur) noexcept {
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
    host::RecordInternalLocked(rec);
  };
  // Worker scratch has no halves; a main-thread tag, if ever passed here,
  // is stripped so the numeric check below keeps its old meaning.
  const size_t raw_wm = watermark & ~host::IndustrialState::kArenaHalfTag;
  if (host::tl_InWorkerThread) {
    if (raw_wm <= host::tl_WorkerOffset &&
        raw_wm <= host::kWorkerScratchCap) {
      host::tl_WorkerOffset = raw_wm;
    } else {
      std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
      note_bad_watermark_locked(raw_wm, host::tl_WorkerOffset);
    }
    return;
  }
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  const uint32_t ac = host::g_Ind.arena_active;
  const size_t cur = host::g_Ind.arena_half_offset[ac];
  const uint32_t want_half =
      (watermark & host::IndustrialState::kArenaHalfTag) != 0 ? 1u : 0u;
  if (want_half == ac && raw_wm <= cur &&
      raw_wm <= host::IndustrialState::kArenaCap) {
    // Watermarks only shrink the half; freed bytes leave the global quota
    // charge. Per-module, credit the restoring caller up to its recorded
    // footprint in this half (the freed tail is its own under LIFO use;
    // anything else stays charged until flip/reset — safe direction).
    const size_t freed = cur - raw_wm;
    host::g_Ind.quota_used_bytes =
        host::g_Ind.quota_used_bytes >= freed
            ? host::g_Ind.quota_used_bytes - freed
            : 0;
    if (host::CoffEnvironment *caller = host::ResolveCallerCoffEnv()) {
      auto &uses = host::g_Ind.arena_half_env[ac];
      size_t &n = host::g_Ind.arena_half_env_n[ac];
      for (size_t i = 0; i < n; ++i) {
        if (uses[i].env != caller)
          continue;
        const size_t credit =
            freed < uses[i].bytes ? freed : uses[i].bytes;
        host::CreditArenaEnvLocked(caller, credit);
        uses[i].bytes -= credit;
        if (uses[i].bytes == 0) {
          uses[i] = uses[n - 1]; // swap-remove; re-add is allocation-free
          --n;
        }
        break;
      }
    }
    // SAM-174 review round 1: roll the freed tail out of the class ledgers
    // (global half counters + the owners' per-module slots), exactly per
    // the LIFO tag log. Untagged traffic never joined either ledger, so a
    // pure-untagged window pops nothing here.
    {
      auto &taglog = host::g_Ind.arena_half_taglog[ac];
      size_t &tag_n = host::g_Ind.arena_half_taglog_n[ac];
      auto &uses = host::g_Ind.arena_half_env[ac];
      const size_t n = host::g_Ind.arena_half_env_n[ac];
      while (tag_n > 0) {
        auto &top = taglog[tag_n - 1];
        if (top.end_off <= raw_wm)
          break;
        const size_t start =
            top.end_off >= top.bytes ? top.end_off - top.bytes : 0;
        const bool full = start >= raw_wm;
        const size_t debit = full ? top.bytes : top.end_off - raw_wm;
        size_t &gb = host::g_Ind.arena_half_class_bytes[ac][top.mem_class];
        gb = gb >= debit ? gb - debit : 0;
        if (top.env != nullptr) {
          for (size_t i = 0; i < n; ++i) {
            if (uses[i].env == top.env) {
              size_t &sb = uses[i].class_bytes[top.mem_class];
              sb = sb >= debit ? sb - debit : 0;
              break;
            }
          }
        }
        if (full) {
          size_t &gc = host::g_Ind.arena_half_class_count[ac][top.mem_class];
          gc = gc >= top.count ? gc - top.count : 0;
          if (top.env != nullptr) {
            for (size_t i = 0; i < n; ++i) {
              if (uses[i].env == top.env) {
                size_t &sc = uses[i].class_count[top.mem_class];
                sc = sc >= top.count ? sc - top.count : 0;
                break;
              }
            }
          }
          --tag_n;
        } else {
          // Restore into the middle of one entry (not a save point): debit
          // only the freed suffix, keep the live prefix for later pops.
          top.bytes -= debit;
          top.end_off = raw_wm;
        }
      }
    }
    host::g_Ind.arena_half_offset[ac] = raw_wm;
  } else {
    // g_Ind.mtx is held above: the _locked helper must not re-lock it.
    note_bad_watermark_locked(raw_wm, cur);
  }
}

dota::SoAEntityView World_GetSoAView() {
  // SAM-162: старый путь (указатели в живой staging, рвущиеся на границе
  // тика) удалён. Вид собирается из чанков head-версии COW-кольца: указатели
  // иммутабельны. Пин именно этой версии берётся атомарно с видом
  // (FillViewAndPin) и ждёт свой Acquire: World::Snapshot забирает его по
  // тику, SnapshotNow/SoA живут под ним до следующего среза потока.
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  dota::SoAEntityView view{};
  (void)host::g_Ind.snap_ring.FillViewAndPin(view, nullptr);
  return view;
}

bool Planner_SubmitIntent(dota::Handle unit, uint8_t channel_mask,
                          int32_t priority, uint64_t scope_id,
                          const dota::OrderEvent &order) {
  if (channel_mask == 0)
    return false;
  // SAM-220 (plan_v3 K-15): в Demo/Spectate/Menu/Lobby глаголы ордеров
  // недоступны — отказ до мутаций claims/preempt, иначе Order_Submit ниже
  // дропнет ордер, а заявки останутся захваченными.
  if (!dota::coff::ModeAllowsOrders(host::GetModuleManager().GetHostMode()))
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
  // SAM-178 (plan_v3 K-11): the versioned entry carries the same caller
  // owner as the unversioned one below, so unload erases both tables and no
  // Query keeps pointing into the freed image. A live id owned by another
  // module is never overwritten: same-owner re-expose (reload) is allowed,
  // cross-owner is a refusal (false), like Service_Register.
  // Owner is resolved ONCE up front by the shared helper (DLL/manual-map
  // override, else calling COFF module, else 0: read-only caller state, no
  // locks), so both halves below carry it by construction — no
  // resolved-vs-owner mismatch can arise, and unload erases both halves.
  // The whole check+write sequence runs under g_ServiceRegMtx (outermost,
  // never nested): concurrent registers serialize, and a racing
  // Service_QueryVersioned (which takes the same mutex) observes pre- or
  // post-register state, never a hybrid of the two. BOTH tables are checked
  // BEFORE either is written: a refusal leaves both untouched.
  host::CoffEnvironment *owner_env = nullptr;
  const uint64_t owner = host::ResolveServiceOwner(&owner_env);
  {
    std::lock_guard<std::mutex> reg(host::g_ServiceRegMtx);
    {
      // Check 1 (versioned, read-only): a live other owner's id is refused
      // here, before either table is touched. Dead-owner staleness uses the
      // same LiveCount rule as the unversioned half (owner 0 never dead).
      std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
      auto it = host::g_Ind.versioned_services.find(service_id);
      if (it != host::g_Ind.versioned_services.end() &&
          it->second.owner_module_id != owner) {
        const uint64_t prev = it->second.owner_module_id;
        if (prev == 0 || host::KernelObjects().LiveCount(prev) != 0) {
          OutputDebugStringA(
              "[Fentanyl] Service_RegisterVersioned: id owned by another "
              "module, refused.\n");
          return false;
        }
      }
    }
    {
      // Check 2 (unversioned, read-only) + both writes: the unversioned
      // refusal is tested first, then the unversioned half is written and
      // the versioned half follows back-to-back, all without releasing
      // g_ServiceRegMtx.
      std::lock_guard<std::mutex> lock(host::g_ServiceMtx);
      if (host::IsServiceIdHeldByLiveOwnerLocked(service_id, owner)) {
        OutputDebugStringA(
            "[Fentanyl] Service_RegisterVersioned: id owned by another "
            "module, refused.\n");
        return false;
      }
      host::WriteServiceEntryLocked(service_id, api_table, owner, owner_env);
    }
    {
      // Write (versioned): evicts a dead owner's stale entry by overwrite.
      std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
      host::g_Ind.versioned_services[service_id] = {ver, api_table, owner};
    }
  }
  // SAM-178 (plan_v3 K-16): каждый зарегистрированный сервис — Service-событие
  // (code 0; 1 — потеря в Service_UnregisterByOwner).
  host::HostJournal().Record(host::CurrentTickCount(), host::CoreEvent::Service,
                             owner, 0);
  return true;
}

const void *Service_QueryVersioned(dota::Hash64 service_id,
                                   dota::SemVer min_ver,
                                   dota::SemVer *out_actual_ver) {
  // Serialized against Service_RegisterVersioned via g_ServiceRegMtx
  // (outermost, same order as the register path): a query racing a register
  // sees the pre- or post-register row, never a hybrid of new unversioned +
  // old versioned tables.
  std::lock_guard<std::mutex> reg(host::g_ServiceRegMtx);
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
  // SAM-191 (Q-30): budgets removed, one fixed policy (250 ms / 3 s).
  // The verb stays for ABI compatibility and is ignored.
  (void)max_microseconds;
}

uint32_t Watchdog_GetLastElapsedUs() {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  return host::g_Ind.last_elapsed_us;
}

// SAM-191 (plan_v3 K-09): OTP component-fault report from the image. The
// caller owns the fault (dispatch-scope env first, return address second),
// so the verb resolves it and delegates to the same ladder core as the
// host-side OnComponentFault: below the top the scope restarts in-image,
// at the top the fault escalates to a module fault. False for bad indices,
// an unknown caller or an already-faulted module.
bool Supervision_ReportComponentFault(uint32_t failed, uint32_t total,
                                      uint32_t *out_begin,
                                      uint32_t *out_count) {
  host::CoffEnvironment *env = host::ResolveCallerCoffEnv();
  if (!env)
    return false;
  return host::GetModuleManager().OnComponentFaultEnv(env, failed, total,
                                                      out_begin, out_count);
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
  // SAM-125: FN_ASSERT в dev-сборке не роняет игру — граница SEH переведёт
  // плагин в Faulted. Здесь: трейс (ниже), оверлей (тост) и данные для отчёта.
  host::SetLastPanic(reason ? reason : "unknown", file ? file : "?", line);
  {
    char toast[192]{};
    std::snprintf(toast, sizeof(toast), "FN_ASSERT: %s (%s:%d)",
                  reason ? reason : "unknown", file ? file : "?",
                  static_cast<int>(line));
    host::ImGui_Notify(3, toast);
  }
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

  size_t eff_align = host::NormalizePowerOfTwoAlign(align);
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
  if (host::g_Ind.tick_alloc_armed.load(std::memory_order_relaxed))
    host::g_Ind.tick_alloc_count.fetch_add(1, std::memory_order_relaxed);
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

// SAM-129: reload stash — host-owned bytes surviving plugin unload. The old
// version copies its serialized instance here (no unloaded memory is ever
// read back: Stash copies in, Take copies out), the new version takes them
// destructively right after load. Capped: an oversized instance is truncated,
// the codec header still parses and matching fields restore.
namespace {
std::mutex g_ReloadStashMtx;
std::vector<uint8_t> g_ReloadStash;
} // namespace

void Reload_StashState(const void *data, size_t size) {
  constexpr size_t kCap = 65536;
  std::lock_guard<std::mutex> lock(g_ReloadStashMtx);
  g_ReloadStash.clear();
  if (!data || size == 0)
    return;
  const size_t n = (std::min)(size, kCap);
  const auto *bytes = static_cast<const uint8_t *>(data);
  g_ReloadStash.assign(bytes, bytes + n);
}

size_t Reload_TakeState(void *out, size_t cap) {
  std::lock_guard<std::mutex> lock(g_ReloadStashMtx);
  const size_t n = g_ReloadStash.size();
  // Size-проба (out == nullptr) непирующая: вызывающий сначала узнаёт need,
  // потом забирает данные одним чтением; чужой stash возвращается через
  // Reload_StashState и ждёт своего плагина.
  if (!out || !cap)
    return n;
  const size_t m = (std::min)(n, cap);
  if (m) {
    std::memcpy(out, g_ReloadStash.data(), m);
    g_ReloadStash.erase(g_ReloadStash.begin(),
                        g_ReloadStash.begin() +
                            static_cast<ptrdiff_t>(m));
  }
  return n;
}

// ==================== Hash-gated engine bridge (fail-closed) ====================
// Declared in host/include/engine_bridge.hpp, bound via DOTA_SDK_API_TABLE.
// No new strings, RVAs, or vtable slots: every gate resolves through a live
// host resolver or returns a safe empty result.
// ====================

int32_t Schema_ResolveOffsetByHash(dota::Hash32 mod_hash,
                                   dota::Hash32 class_hash,
                                   dota::Hash32 field_hash) {
  if (field_hash == 0u || class_hash == 0u)
    return -1;
  // Cache-only: LookupDynamicClassByModAndHashLocked keys entries by
  // (mod_hash, class_hash) without needing the class name string. A class
  // never observed through the string path resolves to -1 (fail-closed).
  std::lock_guard<std::mutex> lock(host::g_DynSchemaMtx);
  const host::DynamicClassMeta *meta =
      host::LookupDynamicClassByModAndHashLocked(mod_hash, class_hash, nullptr);
  if (!meta)
    return -1;
  auto fit = meta->fields.find(field_hash);
  if (fit == meta->fields.end())
    return -1;
  return fit->second.offset;
}

bool Schema_GetStatic(dota::Hash32 mod_hash, dota::Hash32 class_hash,
                      dota::Hash32 field_hash, void *out_bytes, size_t size) {
  (void)mod_hash;
  (void)class_hash;
  (void)field_hash;
  (void)out_bytes;
  (void)size;
  // Static-field record layout is UNVERIFIED (no dumped SchemaStaticFieldData
  // contract, no live probe). Fail closed rather than guess a layout.
  return false;
}

void *Interface_Acquire(dota::Hash32 interface_hash) {
  if (interface_hash == 0u)
    return nullptr;
  host::engine::InterfaceEntry entry{};
  if (host::engine::EngineInterfaces::Get().TryGetByHash(interface_hash,
                                                         entry) &&
      host::engine::IsResolved(entry.status) && entry.ptr)
    return entry.ptr;
  const host::engine::Status st =
      host::engine::EngineInterfaces::Get().ResolveByHash(interface_hash);
  if (!host::engine::IsResolved(st))
    return nullptr;
  if (!host::engine::EngineInterfaces::Get().TryGetByHash(interface_hash,
                                                           entry))
    return nullptr;
  return host::engine::IsResolved(entry.status) ? entry.ptr : nullptr;
}

uint32_t Interface_GetStatus(dota::Hash32 interface_hash) {
  if (interface_hash == 0u)
    return static_cast<uint32_t>(host::engine::Status::UnknownInterface);
  return static_cast<uint32_t>(host::engine::EngineInterfaces::Get()
                                   .GetStatusByHash(interface_hash));
}

bool Interface_CallByHash(dota::Hash32 interface_hash,
                          dota::Hash32 method_hash, const void *args_blob,
                          size_t args_size, void *out_ret, size_t ret_size) {
  (void)interface_hash;
  (void)method_hash;
  (void)args_blob;
  (void)args_size;
  (void)out_ret;
  (void)ret_size;
  // No verified interface slot table is committed (docs/interfaces_full.md is
  // absent; IDA notes pin only CreateInterface + SchemaSystem slots 13/2).
  // Calling an unverified vtable slot would violate zero-hardcode: fail closed
  // with loud accounting instead of a silent false.
  NoteLiveDrop(host::g_Omni.drop_callbyhash, "Interface_CallByHash",
               static_cast<uint32_t>(dota::Hash("Interface_CallByHash")));
  return false;
}

void *Global_Get(dota::Hash32 global_hash) {
  (void)global_hash;
  // No verified global-by-hash registry exists in the host. Fail closed.
  NoteLiveDrop(host::g_Omni.drop_global, "Global_Get",
               static_cast<uint32_t>(dota::Hash("Global_Get")));
  return nullptr;
}

void *Resource_Acquire(dota::Hash32 resource_hash) {
  (void)resource_hash;
  // Live ResourceSystem013 acquisition is an UNVERIFIED overlay (see
  // docs/ida_findings.md: resourcesystem interfaces listed, no committed slot
  // table). Fail closed; offline VPK remains the deterministic source.
  NoteLiveDrop(host::g_Omni.drop_resource, "Resource_Acquire",
               static_cast<uint32_t>(dota::Hash("Resource_Acquire")));
  return nullptr;
}

int32_t Particle_CreateByHash(dota::Hash32 path_hash,
                              dota::Enum::ParticleAttachment attach,
                              dota::Handle ent) {
  if (path_hash == 0u)
    return 0;
  // Prefer the known-name reverse cache so a previously seen path reuses the
  // string path (records known_name_by_hash + publishes the named event).
  std::string name;
  {
    std::string_view sv = FindInternalName(path_hash);
    if (!sv.empty())
      name.assign(sv.data(), sv.size());
  }
  if (!name.empty())
    return Particle_Create(name, attach, ent);
  // Hash-only allocation: mirror Particle_Create bookkeeping without
  // inventing a path string. The event carries an empty name + the hash.
  dota::TrackedParticleAbi tp{};
  int32_t id = 0;
  {
    std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
    id = host::g_Runtime.next_particle_id++;
    if (id <= 0) {
      id = 1;
      host::g_Runtime.next_particle_id = 2;
    }
    tp.index = id;
    tp.name_hash = path_hash;
    tp.entity = ent;
    tp.attach_type = attach;
    tp.create_time = host::g_Runtime.game_time;
    tp.active = true;
    host::g_Runtime.tracked_particles[id] = tp;
    host::g_Runtime.tracked_particle_order.push_back(id);
    host::g_Runtime.particle_should_draw[id] = true;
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
  ev.hash = path_hash;
  host::GetEventBus().Publish(dota::Hash64Str("OnParticleCreate"), &ev,
                              sizeof(ev));
  return id;
}
} // namespace host_impl
