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
#include "fn/coro.hpp"
#include "schema_bridge_internal.hpp"

// Split from schema_bridge.cpp (feat/host-split): byte-verbatim move, zero behavior change. // -> schema_bridge_abi_services.cpp
namespace host_impl {
namespace {

// SEH-only inner helper (no destructible locals: no guard, no lock, no
// std:: types — MSVC C2712 forbids __try next to objects that need
// unwinding under /EHsc). The guard and the disable-on-crash lock stay in
// FireMenuCallback below, mirroring CallEntryInner/InvokeSubscriberSEH.
bool InvokeMenuCallbackInner(void (*cb)(void *), void *ctx) noexcept {
  __try {
    cb(ctx);
    return true;
  } __except (host::RecordSehFault(GetExceptionCode(),
                                   GetExceptionInformation())) {
    return false;
  }
}

// Fire one menu callback with both host-hardening guards: unload liveness
// (mirrors the EventBus::Publish liveness guard) plus SEH crash containment.
// The unload sweep can miss untracked callbacks (DLL / test-harness paths),
// and calling one would jump into a freed image, so unmapped code is
// skipped; stale callbacks are dropped because their widget was already
// erased or detached by the owning module's cleanup. Like EventBus
// subscribers, a crashing plugin must not take the host down: on a crash the
// offending widget's callback is cleared (disabled) so the fault does not
// repeat on every update. SAM-178 (K-15): a mode-suspended module's callback
// does not fire either (same gate as Publish; notices bypass it there, menu
// callbacks are not notices).
void FireMenuCallback(uint64_t widget_id, void (*cb)(void *), void *ctx) {
  if (!cb)
    return;
  if (!host::GetModuleManager().IsLiveCodeAddress(
          reinterpret_cast<const void *>(cb)))
    return;
  if (host::GetModuleManager().IsSuspendedCodeAddress(
          reinterpret_cast<const void *>(cb)))
    return;
  host::CoffEnvironment *fault_env =
      host::CoffEnvForAddress(reinterpret_cast<const void *>(cb));
  host::PluginDispatchGuard guard(fault_env);
  // SAM-191: menu callbacks run inside the watchdog flight registry
  // (PollWatchdog faults what never returns); a returned overrun only
  // marks the profile.
  const void *addr = reinterpret_cast<const void *>(cb);
  const uint32_t tag = static_cast<uint32_t>(
      widget_id ^ (widget_id >> 32));
  const int tok =
      host::WatchdogFlights().EnterAt(addr, tag, host::HostQpcUs());
  const bool ok = InvokeMenuCallbackInner(cb, ctx);
  uint64_t elapsed = 0;
  if (tok >= 0)
    host::WatchdogFlights().ExitAt(tok, host::HostQpcUs(), &elapsed);
  const host::WatchdogPolicy::Verdict wv =
      host::HostWatchdogExit(addr, tag, elapsed);
  if (ok && wv != host::WatchdogPolicy::Verdict::Hang)
    return;
  // SAM-125: полный Faulted вместо точечного detach.
  // SAM-191: зависший (3 с) идёт тем же путём с синтетическим кодом.
  const bool hang = (wv == host::WatchdogPolicy::Verdict::Hang);
  uint32_t code = hang ? host::WatchdogPolicy::kHangFaultCode : 0;
  const void *fault_addr = hang ? addr : nullptr;
  if (!hang)
    host::TakeLastSehFault(&code, &fault_addr);
  // K-09: меню-колбэк входит в реестр с уровнем Game (pinned) — зависший
  // (3 с) держится выключенным до обновления/включения, как в
  // PollWatchdog; крэш едет обычной лестницей.
  if (fault_env &&
      host::HostOnPluginFault(fault_env, code, fault_addr, hang)) {
    char msg[192]{};
    if (hang) {
      std::snprintf(msg, sizeof(msg),
                    "[Fentanyl] hang (3 s) in menu callback "
                    "(widget=%llu); plugin stopped with error\n",
                    static_cast<unsigned long long>(widget_id));
    } else {
      std::snprintf(msg, sizeof(msg),
                    "[Fentanyl] SEH exception 0x%08lX in menu callback "
                    "(widget=%llu); plugin stopped with error\n",
                    static_cast<unsigned long>(code),
                    static_cast<unsigned long long>(widget_id));
    }
    OutputDebugStringA(msg);
    return;
  }
  char msg[160]{};
  std::snprintf(msg, sizeof(msg),
                "[Fentanyl] SEH exception in menu callback (widget=%llu); "
                "disabling the crashing callback\n",
                static_cast<unsigned long long>(widget_id));
  OutputDebugStringA(msg);
  if (!fault_env)
    host::GetModuleManager().MarkDllFaulted(
        reinterpret_cast<const void *>(cb), code);
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  if (it != host::g_MenuWidgets.end() && it->second.cb == cb) {
    it->second.cb = nullptr;
    it->second.cb_ctx = nullptr;
  }
}

} // namespace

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
  // SAM-220 (plan_v3 K-15): в Demo/Spectate мир есть, а глаголов ордеров
  // нет — void-вербы дропаются молча (код отдаёт только SubmitTagged).
  if (!dota::coff::ModeAllowsOrders(
          host::GetModuleManager().GetHostMode())) {
    return;
  }
  NoteWorkerThreadMutation("Order_Submit", dota::abi::ApiVerbLevel::Game);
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
    // SAM-178 (plan_v3 K-16): чужое действие перебито middleware — Override.
    host::HostJournal().Record(host::CurrentTickCount(), host::CoreEvent::Override,
                               0, static_cast<uint32_t>(eff.order));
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
    // SAM-178 (plan_v3 K-16): чужое действие перебито перехватчиком — Override.
    host::HostJournal().Record(host::CurrentTickCount(), host::CoreEvent::Override,
                               0, static_cast<uint32_t>(eff.order));
    return;
  }
  if (host::g_Mock.enabled) {
    std::lock_guard<std::mutex> mlock(host::g_Mock.mtx);
    host::g_Mock.recorded_orders.push_back(eff);
  } else {
    // Live injection contract UNVERIFIED (PrepareUnitOrders pattern has no
    // committed slot; docs/ida_contracts/orders_projectiles_plan.md is
    // [BLOCKED: UNVERIFIED_CONTRACT]). Fail closed with loud accounting
    // instead of a silent no-op; the mock record path above is unchanged.
    NoteLiveDrop(host::g_Omni.drop_order_live, "Order_Submit",
                 static_cast<uint32_t>(dota::Hash("Order_Submit")), eff.issuer,
                 eff.target_pos);
  }
  // SAM-123 [R11]: ордер, прошедший оба скрипт-хука, уходит в запись
  // replay (no-op, когда запись не идёт; проверка — атомарный флаг).
  host::ReplayNoteOrder(eff);
  // Трейс order (lock-free, поведение не меняет: только запись события).
  host::RecordPoolTrace(
      static_cast<uint32_t>(host::PoolTraceKind::Order), eff.issuer.raw, 0,
      static_cast<uint32_t>(host::tl_WorkerIndex));
}

void Order_SetHumanizerMode(dota::HumanizerMode mode) {
  // Retained (not yet enforced): the live PrepareUnitOrders injection slot
  // is UNVERIFIED, so no gating reads this yet; keeping the last request
  // beats a silent discard and is observable via debugger/tests.
  std::lock_guard<std::recursive_mutex> rlock(host::g_Runtime.mtx);
  host::g_Runtime.humanizer_mode = mode;
}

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

void Jobs_ParallelForEx(uint32_t count, void (*fn)(void *ctx, uint32_t idx),
                         void *ctx, uint32_t min_batch) {
  host::g_JobSystem.ParallelFor(count, fn, ctx, min_batch);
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

// SAM-195: Exec_EnqueueGame/Exec_EnqueuePool live in exec_dispatch.cpp
// (host-owned executor dispatch); declared in schema_bridge_internal.hpp.
void Jobs_CancelByOwner(uint64_t owner_token) {
  LARGE_INTEGER qpf{}, t0{};
  QueryPerformanceFrequency(&qpf);
  QueryPerformanceCounter(&t0);
  // Верб намеренно void (ABI стабилен): карантин виден в диагностике ниже,
  // unload-путь хоста опрашивает bool напрямую через CancelJobsByOwner.
  const bool drained = host::g_JobSystem.CancelByOwner(owner_token);
  LARGE_INTEGER t1{};
  QueryPerformanceCounter(&t1);
  const uint64_t elapsed_us =
      (qpf.QuadPart > 0) ? (static_cast<uint64_t>(t1.QuadPart - t0.QuadPart) *
                            1'000'000ULL / static_cast<uint64_t>(qpf.QuadPart))
                         : 0ULL;
  char msg[192]{};
  std::snprintf(msg, sizeof(msg),
                "[Fentanyl] CancelByOwner owner=0x%llX elapsed_us=%llu "
                "quarantined=%d\n",
                static_cast<unsigned long long>(owner_token),
                static_cast<unsigned long long>(elapsed_us),
                drained ? 0 : 1);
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

// ---- SAM-57: Jobs ABI v2 (§6.1, §6.7-М4). Тонкие обёртки: COFF-контракт
// (без исключений/RTTI/TLS) держится здесь, учёт и исполнение — в пуле хоста.
void Jobs_PoolInfo(dota::JobsPoolInfo *out) {
  host::g_JobSystem.PoolInfo(out);
}

// SAM-158 (R-01): счётчики исполнителя в профиль — кражи, простой воркеров,
// глубина дек. Тонкая обёртка над HostJobSystem::PoolStats.
void Jobs_PoolStats(dota::JobsPoolStats *out) {
  host::g_JobSystem.PoolStats(out);
}

uint64_t Jobs_Spawn(const dota::JobsTaskDesc *desc) {
  if (desc && desc->owner_token != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      env->owner_token.store(desc->owner_token, std::memory_order_relaxed);
  }
  return host::g_JobSystem.Spawn(desc);
}

void Jobs_Join2(uint64_t a, uint64_t b) {
  host::g_JobSystem.Join2(a, b);
}

uint64_t Jobs_ScopeEnter(uint64_t owner_token) {
  return host::g_JobSystem.ScopeEnter(owner_token);
}

bool Jobs_ScopeExit(uint64_t scope_id) {
  return host::g_JobSystem.ScopeExit(scope_id);
}

bool Jobs_YieldNow() { return host::g_JobSystem.YieldNow(); }

uint64_t Jobs_NowNs() { return host::g_JobSystem.NowNs(); }

uint64_t Jobs_TickRemainingNs() {
  return host::g_JobSystem.TickRemainingNs();
}

uint64_t Jobs_SnapshotAcquire(uint32_t tick) {
  return host::g_JobSystem.SnapshotAcquire(tick);
}

void Jobs_SnapshotRelease(uint64_t snap_handle) {
  host::g_JobSystem.SnapshotRelease(snap_handle);
}

uint64_t Jobs_LaneSubmit(uint8_t lane, const dota::JobsTaskDesc *desc) {
  if (desc && desc->owner_token != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      env->owner_token.store(desc->owner_token, std::memory_order_relaxed);
  }
  return host::g_JobSystem.LaneSubmit(lane, desc);
}

// SAM-121: причина последнего отказа Spawn/LaneSubmit на этом потоке
// (None/Busy/Expired/NoPool/BadDesc). Хост хранит значение в своём TLS;
// COFF-контракт (без TLS) держится: чтение своего thread_local здесь.
uint8_t Jobs_LastRejectReason() { return host::tl_LastReject; }

// SAM-163 (R-03): явные вербы наследования приоритета. Тонкие обёртки над
// HostJobSystem; COFF-контракт (без исключений/RTTI/TLS) держится здесь.
uint64_t Jobs_CurrentTask() { return host::g_JobSystem.CurrentTask(); }

void Jobs_BoostTask(uint64_t target) { host::g_JobSystem.BoostTask(target); }

void Jobs_UnboostTask(uint64_t target) { host::g_JobSystem.UnboostTask(target); }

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

namespace {
// SAM-129: применение init_data под kind виджета (создание и смена kind).
void ApplyWidgetInit(host::MenuWidgetState &st, uint8_t kind,
                     const void *init_data) {
  if (!init_data)
    return;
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
} // namespace

uint64_t Menu_CreateWidget(uint64_t group_id, uint8_t kind,
                           std::string_view name, const void *init_data) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  host::CoffEnvironment *coff_env = host::ResolveCallerCoffEnv();
  dota::Hash64 key = dota::Hash64Str(name) ^ (group_id * 1099511628211ULL);
  if (auto it = host::g_MenuPathIndex.find(key);
      it != host::g_MenuPathIndex.end()) {
    // Повторная регистрация того же пути (reload): тот же kind — значение
    // живёт, только перепривязка владельца; смена типа поля между версиями
    // (Slider->Toggle) обязана сменить kind+init, иначе UI врёт.
    if (auto wit = host::g_MenuWidgets.find(it->second);
        wit != host::g_MenuWidgets.end() && wit->second.kind != kind) {
      wit->second.kind = kind;
      ApplyWidgetInit(wit->second, kind, init_data);
    }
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
  ApplyWidgetInit(st, kind, init_data);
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
  FireMenuCallback(widget_id, cb, ctx);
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
  FireMenuCallback(widget_id, cb, ctx);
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
  struct PendingMenuCb {
    uint64_t wid;
    void (*cb)(void *);
    void *ctx;
  };
  std::vector<PendingMenuCb> pending_cbs;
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
        pending_cbs.push_back({wid, w.cb, w.cb_ctx});
      }
    }
  }
  for (const auto &p : pending_cbs)
    FireMenuCallback(p.wid, p.cb, p.ctx);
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
  FireMenuCallback(widget_id, cb, ctx);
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
  FireMenuCallback(widget_id, cb, ctx);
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
  FireMenuCallback(widget_id, cb, ctx);
}

// SAM-179 review раунд 2: хоткей-виджет kind=4 хранит клавишу в vk/key_mode,
// а не в ival (см. ApplyWidgetInit выше): Menu_GetInt отдаёт ival (0 для
// kind=4), поэтому чтение/запись хоткея идёт своими вербами ниже, а не
// парой GetInt/SetInt. Чужие kind и неизвестный id дают 0 / no-op.
int32_t Menu_GetHotkeyVk(uint64_t widget_id) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  if (it == host::g_MenuWidgets.end() || it->second.kind != 4)
    return 0;
  return it->second.vk;
}

int32_t Menu_GetHotkeyMode(uint64_t widget_id) {
  std::lock_guard<std::mutex> lock(host::g_MenuMtx);
  auto it = host::g_MenuWidgets.find(widget_id);
  if (it == host::g_MenuWidgets.end() || it->second.kind != 4)
    return 0;
  return it->second.key_mode;
}

void Menu_SetHotkey(uint64_t widget_id, int32_t vk, int32_t mode) {
  NoteWorkerThreadMutation("Menu_SetHotkey");
  void (*cb)(void *) = nullptr;
  void *ctx = nullptr;
  {
    std::lock_guard<std::mutex> lock(host::g_MenuMtx);
    auto it = host::g_MenuWidgets.find(widget_id);
    if (it == host::g_MenuWidgets.end() || it->second.kind != 4)
      return;
    it->second.vk = vk;
    it->second.key_mode = mode != 0 ? 1 : 0;
    it->second.ival = vk; // kind=4 не пользуется ival, зеркало для читателей GetInt
    cb = it->second.cb;
    ctx = it->second.cb_ctx;
  }
  FireMenuCallback(widget_id, cb, ctx);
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
  FireMenuCallback(widget_id, cb, ctx);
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
  if (force_call)
    FireMenuCallback(widget_id, cb, ctx);
}

uint64_t Hook_Subscribe(dota::TopicId topic,
                        dota::Enum::Flow (*cb)(void *ctx, const void *payload,
                                               size_t size),
                        void *ctx, int32_t priority) {
  // SAM-175: the verb itself is ungated (lifecycle rides it), the right is
  // enforced per topic. A module without kCapIntercept may only take its own
  // lifecycle broadcasts; anything else is middleware and refused with 0
  // (same refusal shape as a null callback). Host/test callers (no module
  // env) stay entitled, as before.
  bool entitled = true;
  if (auto *env = host::ResolveCallerCoffEnv())
    entitled = (env->capabilities & dota::coff::kCapIntercept) != 0;
  if (!entitled && !dota::Topic::IsLifecycleTopic(topic))
    return 0;
  uint64_t id =
      host::GetEventBus().Subscribe(topic, cb, ctx, priority, entitled);
  if (id != 0) {
    if (auto *env = host::ResolveCallerCoffEnv())
      host::TrackHookSub(env, id);
  }
  return id;
}

void Hook_Unsubscribe(uint64_t sub_id) {
  host::GetEventBus().Unsubscribe(sub_id);
  // SAM-159: single-unsubscribe drops the kernel handle too (K-06); CloseOwner
  // on unload closes whatever is left.
  host::KernelObjects().ReleaseByPayload(host::KernelObjectType::Subscription,
                                         sub_id);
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
  // SAM-159: plugin services are owned by the calling module (K-06) and die
  // with it; host-internal calls keep owner 0 and survive unload.
  // SAM-178 (plan_v3 K-11): a live service_id owned by another module is
  // never overwritten - same-owner re-expose (reload, idempotent) succeeds,
  // cross-owner returns false so a plugin cannot hijack another module's
  // (or the host's) service.
  // SAM-178 fix: LoadLibrary-модуль грузится без dispatch env — его
  // entry/OnLoad атрибутируются перекрытием (см. DllServiceOwnerScope),
  // иначе всё падало в owner 0 и переживало UnloadAll, блокируя затем
  // законную регистрацию того же id COFF-модулем (Suite 159f).
  // The check+write sequence runs under g_ServiceRegMtx (outermost, never
  // nested): concurrent registers serialize, so the versioned and unversioned
  // tables cannot diverge between the two writes.
  uint64_t owner = 0;
  bool ok = false;
  {
    std::lock_guard<std::mutex> reg(host::g_ServiceRegMtx);
    std::lock_guard<std::mutex> lock(host::g_ServiceMtx);
    ok = host::RegisterServiceEntryLocked(service_id, api_table, &owner);
  }
  if (!ok)
    return false;
  // SAM-178 (plan_v3 K-16): каждый зарегистрированный сервис — Service-событие
  // (code 0; 1 — потеря в Service_UnregisterByOwner).
  host::HostJournal().Record(host::CurrentTickCount(), host::CoreEvent::Service,
                             owner, 0);
  return true;
}

const void *Service_Query(dota::Hash64 service_id) {
  std::lock_guard<std::mutex> lock(host::g_ServiceMtx);
  auto it = host::g_Services.find(service_id);
  return it != host::g_Services.end() ? it->second.api_table : nullptr;
}

void Log_Write(uint8_t /*level*/, std::string_view msg) {
  if (msg.empty())
    return;
  std::string s(msg);
  s.push_back('\n');
  OutputDebugStringA(s.c_str());
}
// SAM-119 (R10): зоны fn::Zone. Owner — исполняемый узел, иначе вызывающий
// модуль (dispatch/caller env), иначе module_id; 0 — вне плагина.
uint64_t ResolveZoneOwner() noexcept {
  if (uint64_t o = host::tl_CurrentOwner)
    return o;
  const host::CoffEnvironment *env = host::CurrentDispatchEnv();
  if (!env)
    env = host::ResolveCallerCoffEnv();
  if (env) {
    if (uint64_t o = env->owner_token.load(std::memory_order_relaxed))
      return o;
    return env->module_id;
  }
  return 0;
}
void Trace_ZoneBegin(const char *name, const char *file, uint32_t line) {
  host::RecordZoneBegin(ResolveZoneOwner(), name ? name : "",
                        file ? file : "", line);
}
void Trace_ZoneEnd() { host::RecordZoneEnd(ResolveZoneOwner()); }

// SAM-217 (U-03/R-16): plugin Task publishes its suspended async stack; the
// walk is fn::AsyncStackTrace (innermost first). Captured only while the
// inspector is open; nullptr/empty erases the entry.
void Inspector_PublishTaskStack(uint64_t task_key,
                                const fn::AsyncFrame *frame) {
  // Fast path: closed inspector (every Task::Step call hits this).
  if (!host::g_Omni.inspector_open.load(std::memory_order_relaxed))
    return;
  const uint64_t owner = ResolveZoneOwner();
  std::lock_guard<std::mutex> lock(host::g_Omni.mtx);
  std::vector<std::pair<std::string, uint32_t>> frames;
  if (frame != nullptr) {
    constexpr size_t kCap = host::OmniRuntimeState::kAsyncTaskFrameCap;
    const char *files[kCap]{};
    uint32_t lines[kCap]{};
    const size_t n = fn::AsyncStackTrace(frame, files, lines, kCap);
    frames.reserve(n);
    for (size_t i = 0; i < n; ++i) {
      // The root task frame has no await site yet (null file): skip it.
      if (files[i] == nullptr || lines[i] == 0)
        continue;
      std::string f(files[i]);
      if (f.size() > 120)
        f.resize(120);
      frames.emplace_back(std::move(f), lines[i]);
    }
  }
  auto &list = host::g_Omni.async_task_stacks;
  auto it = list.begin();
  while (it != list.end() &&
         !(it->owner == owner && it->task_key == task_key))
    ++it;
  if (frames.empty()) {
    if (it != list.end())
      list.erase(it);
    return;
  }
  if (it != list.end()) {
    it->frames = std::move(frames);
    return;
  }
  if (list.size() >= host::OmniRuntimeState::kAsyncTaskStackCap)
    list.erase(list.begin());
  host::OmniRuntimeState::AsyncTaskStackEntry e{};
  e.owner = owner;
  e.task_key = task_key;
  e.frames = std::move(frames);
  list.push_back(std::move(e));
}
} // namespace host_impl

