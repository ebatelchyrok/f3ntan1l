// SAM-159 [B0-5]: kernel object manager, load error texts, audit mapping.
//
// Host-only translation unit. All plugin-owned resources (subscriptions,
// menu widgets, net intercepts, unsafe hooks, services, heap) are tracked in
// one table keyed by owner module_id; the single unload path closes the whole
// table so a leaked handle is impossible by construction. Closers run WITHOUT
// the manager lock held (subsystems take their own locks).

#include "dota/menu_and_callbacks.hpp"
#include "host_core.hpp"
#include "kernel_process.hpp"
#include "schema_bridge_internal.hpp"
#include "unsafe_ops.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace host {

namespace {

struct KernelObjectEntry {
  KernelObjectType type = KernelObjectType::Timer;
  uint64_t owner = 0;
  uint64_t payload = 0;
  uint32_t gen = 0;
  std::string name;
};

std::mutex g_KernelObjectsMtx;
std::unordered_map<uint32_t, KernelObjectEntry> g_KernelLive;
// No generation map: indexes are monotonic and never reused, so gen stays 0
// and a stale handle can never alias a recycled object by construction.
uint32_t g_KernelNextIndex = 1;
uint64_t g_KernelCreated = 0;
uint64_t g_KernelClosed = 0;

bool Matches(const KernelObjectEntry &e, KernelObjectType type,
             uint64_t owner, uint64_t payload) noexcept {
  return e.type == type && e.owner == owner && e.payload == payload;
}

} // namespace

// LoadErrorText / LoadErrorFromAudit are inline in kernel_process.hpp
// (header-only: the single-TU headless tests use them without linking
// the host library).

KernelObjectManager &KernelObjects() noexcept {
  static KernelObjectManager mgr;
  return mgr;
}

// SAM-178 [B2-12]: process-wide core journal (K-16) and boot log (K-01).
// Declared in kernel_process.hpp; tests use local CoreJournal/BootLog.
CoreJournal &HostJournal() noexcept {
  static CoreJournal journal;
  return journal;
}

BootLog &HostBootLog() noexcept {
  static BootLog log;
  return log;
}

// SAM-178 fix: атрибуция сервисов LoadLibrary-модулей (см. host_core.hpp).
thread_local uint64_t tl_DllServiceOwner = 0;
void SetDllServiceOwner(uint64_t owner) noexcept { tl_DllServiceOwner = owner; }
uint64_t GetDllServiceOwner() noexcept { return tl_DllServiceOwner; }

// SAM-159: plugin services die with their PluginProcess (K-06). Runs on the
// unload path from CloseOwner (manager lock already released) and on the
// legacy fault sweep; host defaults (owner 0) are never removed.
// SAM-178 (plan_v3 K-11): every erased provider is one Service journal event
// plus one OnServiceLost broadcast, so consumers observe the loss and their
// next Query returns nullptr. Host-owned (0) entries are silent by design.
// Erases g_Services AND IndustrialState::versioned_services in lockstep
// (every versioned register writes both tables); ids present in both publish
// OnServiceLost once. The two locks are taken sequentially, never nested -
// like Service_RegisterVersioned - so no inversion is possible.
std::mutex g_ServiceRegMtx;

uint64_t ResolveServiceOwner(CoffEnvironment **out_env) {
  // Same caller attribution as the old Service_Register body: a LoadLibrary /
  // manual-map load on this thread overrides the owner (those paths run
  // entry/OnLoad with no dispatch env); otherwise the calling COFF module
  // owns the entry, host/test callers land in owner 0.
  uint64_t owner = GetDllServiceOwner();
  CoffEnvironment *owner_env = nullptr;
  if (owner == 0) {
    if (CoffEnvironment *env = ResolveCallerCoffEnv()) {
      owner = env->module_id;
      owner_env = env;
    }
  }
  if (out_env != nullptr)
    *out_env = owner_env;
  return owner;
}

bool IsServiceIdHeldByLiveOwnerLocked(dota::Hash64 service_id, uint64_t owner) {
  // Read-only refusal test for the unversioned table (requires g_ServiceMtx):
  // true when a live other owner's id blocks the register, so the caller
  // must refuse with BOTH tables untouched. A dead owner's entry is stale
  // (unload/fault already dropped its bookkeeping); owner 0 (host) is never
  // dead. Sound because WriteServiceEntryLocked creates the kernel object
  // BEFORE the map insert: a racing register always observes a live owner's
  // object here and never mistakes it for dead.
  auto it = g_Services.find(service_id);
  if (it == g_Services.end() || it->second.owner_module_id == owner)
    return false;
  const uint64_t prev = it->second.owner_module_id;
  return prev == 0 || KernelObjects().LiveCount(prev) != 0;
}

void WriteServiceEntryLocked(dota::Hash64 service_id, const void *api_table,
                             uint64_t owner, CoffEnvironment *owner_env) {
  // Write half (requires g_ServiceMtx, refusal checks passed): evicts a dead
  // owner's stale entry, then creates the kernel object BEFORE the map insert
  // so the LiveCount liveness check above stays sound.
  auto it = g_Services.find(service_id);
  if (it != g_Services.end() && it->second.owner_module_id != owner)
    g_Services.erase(it);
  if (owner != 0) {
    KernelObjects().Create(
        KernelObjectType::Service, owner, static_cast<uint64_t>(service_id),
        KernelObjectName(owner_env, KernelObjectType::Service,
                         static_cast<uint64_t>(service_id))
            .c_str());
  }
  g_Services[service_id] = {api_table, owner};
}

bool RegisterServiceEntryLocked(dota::Hash64 service_id, const void *api_table,
                                uint64_t *out_owner) {
  CoffEnvironment *owner_env = nullptr;
  const uint64_t owner = ResolveServiceOwner(&owner_env);
  if (out_owner != nullptr)
    *out_owner = owner;
  if (IsServiceIdHeldByLiveOwnerLocked(service_id, owner)) {
    OutputDebugStringA("[Fentanyl] Service_Register: id owned by another "
                       "module, refused.\n");
    return false;
  }
  WriteServiceEntryLocked(service_id, api_table, owner, owner_env);
  return true;
}

void Service_UnregisterByOwner(uint64_t owner_module_id) {
  if (owner_module_id == 0)
    return;
  std::vector<dota::Hash64> lost;
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    for (auto it = g_Ind.versioned_services.begin();
         it != g_Ind.versioned_services.end();) {
      if (it->second.owner_module_id == owner_module_id) {
        lost.push_back(it->first);
        it = g_Ind.versioned_services.erase(it);
      } else {
        ++it;
      }
    }
  }
  {
    std::lock_guard<std::mutex> lock(g_ServiceMtx);
    for (auto it = g_Services.begin(); it != g_Services.end();) {
      if (it->second.owner_module_id == owner_module_id) {
        if (std::find(lost.begin(), lost.end(), it->first) == lost.end())
          lost.push_back(it->first);
        it = g_Services.erase(it);
      } else {
        ++it;
      }
    }
  }
  // Published without g_ServiceMtx: Publish takes the EventBus lock and may
  // re-enter the service table on the subscriber side.
  const uint32_t tick = CurrentTickCount();
  for (dota::Hash64 id : lost) {
    HostJournal().Record(tick, CoreEvent::Service, owner_module_id, 1);
    dota::ServiceLostPayload payload{};
    payload.service_id = id;
    payload.owner_module_id = owner_module_id;
    GetEventBus().Publish(dota::Topic::OnServiceLost, &payload,
                          sizeof(payload));
  }
}

KernelHandle KernelObjectManager::Create(KernelObjectType type,
                                         uint64_t owner_module_id,
                                         uint64_t payload_id,
                                         const char *name) {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  // Set semantics (mirrors the old per-env dedup): re-tracking the same
  // (type, owner, payload) returns the existing handle, never a duplicate.
  for (const auto &[index, e] : g_KernelLive) {
    if (Matches(e, type, owner_module_id, payload_id))
      return KernelHandle{index, e.gen};
  }
  uint32_t index = g_KernelNextIndex++;
  if (index == 0xFFFFFFFFu) { // practically unreachable; fail closed
    --g_KernelNextIndex;
    return kInvalidKernelHandle;
  }
  constexpr uint32_t gen = 0; // indexes are never reused: no aliasing, no map
  KernelObjectEntry e;
  e.type = type;
  e.owner = owner_module_id;
  e.payload = payload_id;
  e.gen = gen;
  if (name)
    e.name.assign(name, strnlen(name, 127));
  g_KernelLive.emplace(index, std::move(e));
  ++g_KernelCreated;
  // SAM-178 (plan_v3 K-16): every kernel handle open is one Handle event.
  HostJournal().Record(CurrentTickCount(), CoreEvent::Handle, owner_module_id,
                       static_cast<uint32_t>(type));
  return KernelHandle{index, gen};
}

size_t KernelObjectManager::ReleaseByPayload(KernelObjectType type,
                                             uint64_t payload_id) noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  size_t n = 0;
  for (auto it = g_KernelLive.begin(); it != g_KernelLive.end();) {
    if (it->second.type == type && it->second.payload == payload_id) {
      it = g_KernelLive.erase(it);
      ++g_KernelClosed;
      ++n;
    } else {
      ++it;
    }
  }
  return n;
}

size_t KernelObjectManager::CloseOwner(uint64_t owner_module_id) {
  // Extract under the lock, release without it: subsystem closers take
  // their own locks (EventBus, menu, omni, unsafe, services).
  std::vector<uint64_t> subs, widgets, intercepts, unsafe_hooks;
  std::vector<std::string> leaked_names;
  size_t closed = 0;
  {
    std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
    for (auto it = g_KernelLive.begin(); it != g_KernelLive.end();) {
      if (it->second.owner != owner_module_id) {
        ++it;
        continue;
      }
      KernelObjectEntry e = it->second;
      it = g_KernelLive.erase(it);
      ++g_KernelClosed;
      ++closed;
      // MenuWidget has no Menu_Remove verb: the kernel always closes it, so
      // it is never a leak and stays out of the report (noise otherwise).
      if (e.type != KernelObjectType::MenuWidget)
        leaked_names.push_back(e.name.empty() ? KernelObjectTypeName(e.type)
                                              : e.name);
      switch (e.type) {
      case KernelObjectType::Subscription:
        subs.push_back(e.payload);
        break;
      case KernelObjectType::MenuWidget:
        widgets.push_back(e.payload);
        break;
      case KernelObjectType::NetIntercept:
        intercepts.push_back(e.payload);
        break;
      case KernelObjectType::UnsafeHook:
        unsafe_hooks.push_back(e.payload);
        break;
      case KernelObjectType::Service:
        break;
      case KernelObjectType::Timer:
        break; // карту чистит TimerCancelForModule ниже (по модулю, не по id)
      case KernelObjectType::Task:
      case KernelObjectType::Heap:
        break; // wave 0: no live per-handle state (see header); drop only
      }
    }
  }
  // Each type knows how to die (K-06). All closers tolerate unknown ids.
  // Unsafe hooks go first: no trampoline may point into freed image code.
  if (!unsafe_hooks.empty())
    UnsafeRemoveHooks(unsafe_hooks);
  for (uint64_t id : subs)
    GetEventBus().Unsubscribe(id);
  if (!widgets.empty())
    ClearMenuWidgetsForModule(owner_module_id, widgets);
  if (!intercepts.empty())
    UninterceptNetForModule(intercepts);
  // Ревью-1 (M6): звать всегда, а не только при непустом timers: запись могла
  // попасть в карту таймеров, но ещё не в реестр объектов ядра (окно между
  // вставкой и TrackTimer сужено, но не убрано для чужих путей) — пропуск
  // оставлял бы живой таймер мёртвого модуля. Сканирует карту по модулю,
  // неизвестные id терпит.
  TimerCancelForModule(owner_module_id);
  // Always revoke: the table entry must die with the owner even when the
  // bookkeeping already dropped it (no-op when nothing is registered).
  Service_UnregisterByOwner(owner_module_id);
  // A leftover here is a plugin leak: the plugin never closed the handle
  // itself, so the kernel closed it on unload (K-06). Names go to the debug
  // channel (visible in dev; release keeps the channel too, debugger-only).
  if (!leaked_names.empty()) {
    char note[1024]{};
    int w = std::snprintf(note, sizeof(note),
                          "[Fentanyl] kernel objects closed on unload, "
                          "owner=0x%llX count=%zu:",
                          static_cast<unsigned long long>(owner_module_id),
                          leaked_names.size());
    for (const auto &nm : leaked_names) {
      if (w < 0 || static_cast<size_t>(w) >= sizeof(note) - 4)
        break;
      w += std::snprintf(note + w, sizeof(note) - static_cast<size_t>(w),
                         " [%s]", nm.c_str());
    }
    OutputDebugStringA(note);
  }
  // SAM-178 (plan_v3 K-16): the owner drain is one Handle summary event
  // (code = closed count); per-handle opens were recorded in Create.
  if (closed != 0)
    HostJournal().Record(CurrentTickCount(), CoreEvent::Handle,
                         owner_module_id, static_cast<uint32_t>(closed));
  return closed;
}

size_t KernelObjectManager::RevokeOwner(uint64_t owner_module_id) noexcept {
  // Fault path: resources are already revoked explicitly; drop bookkeeping.
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  size_t n = 0;
  for (auto it = g_KernelLive.begin(); it != g_KernelLive.end();) {
    if (it->second.owner == owner_module_id) {
      it = g_KernelLive.erase(it);
      ++g_KernelClosed;
      ++n;
    } else {
      ++it;
    }
  }
  return n;
}

size_t KernelObjectManager::LiveCount(uint64_t owner_module_id) noexcept {
  return LiveCountFor(owner_module_id, KernelObjectType::Timer) +
         LiveCountFor(owner_module_id, KernelObjectType::Subscription) +
         LiveCountFor(owner_module_id, KernelObjectType::Task) +
         LiveCountFor(owner_module_id, KernelObjectType::Service) +
         LiveCountFor(owner_module_id, KernelObjectType::Heap) +
         LiveCountFor(owner_module_id, KernelObjectType::MenuWidget) +
         LiveCountFor(owner_module_id, KernelObjectType::NetIntercept) +
         LiveCountFor(owner_module_id, KernelObjectType::UnsafeHook);
}

size_t KernelObjectManager::LiveCountFor(uint64_t owner_module_id,
                                         KernelObjectType type) noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  size_t n = 0;
  for (const auto &[index, e] : g_KernelLive) {
    (void)index;
    if (e.owner == owner_module_id && e.type == type)
      ++n;
  }
  return n;
}

size_t KernelObjectManager::CollectPayloads(uint64_t owner_module_id,
                                                 KernelObjectType type,
                                                 uint64_t *out,
                                                 size_t cap) noexcept {
  if (!out || cap == 0)
    return 0;
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  size_t total = 0;
  size_t copied = 0;
  for (const auto &[index, e] : g_KernelLive) {
    (void)index;
    if (e.owner == owner_module_id && e.type == type) {
      if (copied < cap)
        out[copied++] = e.payload;
      ++total;
    }
  }
  return total;
}

bool KernelObjectManager::IsPayloadOwnedElsewhere(
    KernelObjectType type, uint64_t self_owner, uint64_t payload_id) noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  for (const auto &[index, e] : g_KernelLive) {
    (void)index;
    if (e.type == type && e.payload == payload_id && e.owner != self_owner)
      return true;
  }
  return false;
}

size_t KernelObjectManager::LiveTotal() noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  return g_KernelLive.size();
}

uint64_t KernelObjectManager::CreatedTotal() noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  return g_KernelCreated;
}

uint64_t KernelObjectManager::ClosedTotal() noexcept {
  std::lock_guard<std::mutex> lock(g_KernelObjectsMtx);
  return g_KernelClosed;
}

// SAM-191 (plan_v3 K-09): single watchdog registry + tick phase driver.
// The game thread owns the driver; workers only enter/exit the registry.
WatchdogFlight &WatchdogFlights() {
  static WatchdogFlight flights;
  return flights;
}

TickPhaseDriver &TickDriver() {
  static TickPhaseDriver driver;
  return driver;
}

uint64_t HostQpcUs() noexcept {
  // SAM-191 fix: the watchdog entry guards (CallEntrySEH/CallOnLoadSEH)
  // run on the very first host call (round-trip LoadPluginsOrdered before
  // any tick), when g_Ind.qpc_freq still holds its default 1. Dividing by
  // 1 inflates every entry into a multi-second "hang" and rejects the load.
  // Ensure the real frequency here (caller holds g_Ind.mtx, as documented
  // for EnsureClockInitLocked) so the first measurement is already exact.
  LARGE_INTEGER now{};
  QueryPerformanceCounter(&now);
  uint64_t freq = 0;
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    EnsureClockInitLocked();
    freq = g_Ind.qpc_freq;
  }
  if (freq == 0)
    return 0;
  // Review: QuadPart*1e6 переполнял uint64 на ~21 сутки аптайма при 10 МГц
  // QPC (после wrap — elapsed=0 и пропуск зависания). Делим до умножения:
  // (q/freq)*1e6 + (q%freq)*1e6/freq — каждое слагаемое влезает в uint64.
  const uint64_t q = static_cast<uint64_t>(now.QuadPart);
  return (q / freq) * 1000000ULL + ((q % freq) * 1000000ULL) / freq;
}

// SAM-191: shared watchdog exit path (every entry guard ends here).
// ProfileMark is diagnosed (log + flight recorder), never a fault; the Hang
// verdict just returns so the caller faults through the normal fault path
// with fault_addr = the entry address.
WatchdogPolicy::Verdict HostWatchdogExit(const void *addr, uint32_t tag,
                                         uint64_t elapsed_us) {
  const WatchdogPolicy::Verdict v = WatchdogPolicy::Classify(elapsed_us);
  if (v != WatchdogPolicy::Verdict::ProfileMark)
    return v;
  // Callback overrun: preemption is impossible in-process, so it is
  // diagnosed (log + flight recorder), not aborted.
  char msg[192]{};
  std::snprintf(msg, sizeof(msg),
                "[Fentanyl] plugin entry overran 250 ms "
                "(%llu us, tag=0x%08X); profile mark, no fault\n",
                static_cast<unsigned long long>(elapsed_us),
                static_cast<unsigned>(tag));
  OutputDebugStringA(msg);
  // SAM-178 (plan_v3 K-16): an overrun is one LongTick journal event
  // (module 0 when the callback is not module-owned).
  const CoffEnvironment *env = GetModuleManager().FindEnvByAddress(addr);
  HostJournal().Record(CurrentTickCount(), CoreEvent::LongTick,
                       env != nullptr ? env->module_id : 0, 0, elapsed_us);
  dota::FlightRecordEntry rec{};
  rec.tick = CurrentTickCount();
  rec.game_time = g_Runtime.game_time;
  rec.category = 3; // Anomaly
  rec.tag_hash = tag ^ static_cast<uint32_t>(elapsed_us & 0xFFFFFFFFULL);
  // Review: RecordInternalLocked — locked-форма, зовём строго под g_Ind.mtx
  // (гонка кольца рекордера с пул/меню/net-потоков на профильных метках).
  {
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    RecordInternalLocked(rec);
  }
  return v;
}

} // namespace host
