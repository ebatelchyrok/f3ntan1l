#include "builtin/registry.hpp"
#include "engine_bridge.hpp"
#include "host_core.hpp"
#include "schema_bridge_internal.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>

extern "C" {

FENTANYL_HOST_API const dota::detail::CoreApiTable *FentanylGetApiTable() {
  return host_impl::GetHostApiTable();
}

FENTANYL_HOST_API bool FentanylLoadPlugin(const wchar_t *path) {
  return path ? host::GetModuleManager().LoadPlugin(path) : false;
}

FENTANYL_HOST_API bool FentanylLoadPluginEx(const wchar_t *path, uint64_t caps,
                                            size_t quota_limit_bytes) {
  return path ? host::GetModuleManager().LoadPluginEx(path, caps,
                                                      quota_limit_bytes)
              : false;
}

FENTANYL_HOST_API bool FentanylLoadPluginManual(const wchar_t *path) {
  return path ? host::GetModuleManager().LoadPluginManual(path) : false;
}

FENTANYL_HOST_API void FentanylUnloadAll() {
  host::GetModuleManager().UnloadAll();
}

FENTANYL_HOST_API void FentanylSetHotReload(bool enable) {
  host::GetModuleManager().EnableHotReload(enable);
}

FENTANYL_HOST_API int FentanylPollHotReload() {
  return host::GetModuleManager().PollHotReload();
}

FENTANYL_HOST_API bool FentanylReloadPlugin(const wchar_t *path) {
  return path ? host::GetModuleManager().ReloadPlugin(path) : false;
}

// SAM-178 (plan_v3 K-15): host mode gate. Single known bit only; anything
// else is a no-op inside ModuleManager::SetHostMode.
FENTANYL_HOST_API uint32_t FentanylGetHostMode() {
  return host::GetModuleManager().GetHostMode();
}

FENTANYL_HOST_API void FentanylSetHostMode(uint32_t mode) {
  host::GetModuleManager().SetHostMode(mode);
}

// SAM-178 (plan_v3 K-01): ordered batch load (manifests, topo order, load).
FENTANYL_HOST_API bool FentanylLoadPluginsOrdered(const wchar_t *const *paths,
                                                 size_t count) {
  if (count != 0 && !paths)
    return false;
  std::vector<std::wstring> tmp;
  tmp.reserve(count);
  for (size_t i = 0; i < count; ++i) {
    if (!paths[i])
      return false;
    tmp.emplace_back(paths[i]);
  }
  return host::GetModuleManager().LoadPluginsOrdered(tmp.data(), tmp.size());
}

// SAM-178 (plan_v3 K-16/K-19): `f3n ps` snapshot over live modules.
FENTANYL_HOST_API size_t FentanylPluginsPsJson(char *out, size_t cap) {
  return host::GetModuleManager().WritePsJson(out, cap);
}

// SAM-217 (plan_v3 U-03): COFF-section map for the debugger (host-only,
// no CoreApiTable change).
FENTANYL_HOST_API size_t FentanylDebugModulesJson(char *out, size_t cap) {
  return host::GetModuleManager().WriteDebugModulesJson(out, cap);
}

// SAM-217 (plan_v3 B4-3): headless inspector + profiler snapshots (no UI).
FENTANYL_HOST_API size_t FentanylInspectorSnapshotJson(char *out, size_t cap) {
  return host_impl::Inspector_ExportSnapshotJson(out, cap);
}

FENTANYL_HOST_API size_t FentanylProfilerSnapshotJson(char *out, size_t cap) {
  return host_impl::Profiler_ExportJson(out, cap);
}

FENTANYL_HOST_API bool FentanylCoffCheckExternal(const char *name,
                                                 uint32_t *out_category) {
  return name ? host::CoffLoader::CheckExternal(name, out_category) : false;
}

FENTANYL_HOST_API int FentanylCoffAuditBuffer(const void *data, size_t size,
                                              char *err_buf, size_t err_cap) {
  std::string err;
  auto code = host::CoffLoader::AuditBuffer(data, size, &err);
  if (err_buf && err_cap > 0) {
    std::strncpy(err_buf, err.c_str(), err_cap - 1);
    err_buf[err_cap - 1] = '\0';
  }
  return static_cast<int>(code);
}

FENTANYL_HOST_API const void *FentanylCoffGetApiProc(const wchar_t *path,
                                                     const char *proc_name) {
  if (!path || !proc_name)
    return nullptr;
  return host::GetModuleManager().ModuleApiProc(path, proc_name);
}

FENTANYL_HOST_API const void *FentanylCoffGetApiTableFieldForTest(
    const wchar_t *path, const char *proc_name) {
  if (!path || !proc_name)
    return nullptr;
  return host::GetModuleManager().ModuleApiTableField(path, proc_name);
}

FENTANYL_HOST_API uint64_t
FentanylCoffReducedCapsForTest(const wchar_t *path) {
  if (!path)
    return 0;
  return host::GetModuleManager().ModuleReducedCaps(path);
}

FENTANYL_HOST_API bool
FentanylCoffModuleStats(const wchar_t *path, uint64_t *out_generation,
                        uint64_t *out_module_id, size_t *out_widgets,
                        size_t *out_hooks, size_t *out_quota_used,
                        size_t *out_quota_limit) {
  return path ? host::GetModuleManager().ModuleStats(
                    path, out_generation, out_module_id, out_widgets, out_hooks,
                    out_quota_used, out_quota_limit)
              : false;
}

FENTANYL_HOST_API bool FentanylCoffSetModuleQuota(const wchar_t *path,
                                                  size_t max_bytes) {
  return path ? host::GetModuleManager().SetModuleQuota(path, max_bytes)
              : false;
}

FENTANYL_HOST_API void FentanylCoffKernelStats(uint64_t *out_live,
                                              uint64_t *out_created,
                                              uint64_t *out_closed) {
  if (out_live)
    *out_live = host::KernelObjects().LiveTotal();
  if (out_created)
    *out_created = host::KernelObjects().CreatedTotal();
  if (out_closed)
    *out_closed = host::KernelObjects().ClosedTotal();
}

// SAM-159 (Suite 159f): crash containment for the loaded module at path,
// without a real crash. Same path as a real fault (unsafe hooks + services
// die with the module); the snapshot is discarded.
FENTANYL_HOST_API bool FentanylFaultModuleForTest(const wchar_t *path) {
  if (!path)
    return false;
  return host::GetModuleManager().FaultModuleByPathForTest(path);
}

namespace {
// SAM-179 QA: колбэк-пустышка для таймера, взведённого тестом от имени
// модуля. Срабатывание не ожидается (задержка огромна, тест выгружает
// модуль раньше); даже при срабатывании FinishFire опознает чужой адрес и
// снимет таймер вместо вызова в мёртвый код.
void Sam179TestTimerThunk(void *) noexcept {}
} // namespace

// SAM-179 QA: Io_Write от имени загруженного модуля (реальная атрибуция
// вызывающего через guard: ResolveCallerCoffEnv видит модуль, а не хост).
// Без этого тест вызывал бы верб как хост (env == null, доверенный путь) и
// проверял бы не песочницу, а её отсутствие. Возврат: код IoResult,
// -1 — модуль не найден.
FENTANYL_HOST_API int32_t
FentanylIoWriteModuleForTest(const wchar_t *module_path, const char *rel,
                             const void *data, size_t size) {
  if (!module_path || !rel)
    return -1;
  host::CoffEnvironment *env =
      host::GetModuleManager().FindEnvByPath(module_path);
  if (!env)
    return -1;
  host::PluginDispatchGuard guard(env);
  return host_impl::Io_Write(rel, data, size);
}

// SAM-179 QA: Timer_Arm от имени загруженного модуля (реальная привязка
// owner/module + трек ядра; выгрузка закроет таймер через CloseOwner).
// Возврат: id таймера, 0 — модуль не найден или отказ ядра.
FENTANYL_HOST_API uint64_t FentanylTimerArmModuleForTest(
    const wchar_t *module_path, uint8_t clock, uint64_t delay_units,
    uint64_t period_units, uint64_t owner, uint8_t level) {
  if (!module_path)
    return 0;
  host::CoffEnvironment *env =
      host::GetModuleManager().FindEnvByPath(module_path);
  if (!env)
    return 0;
  host::PluginDispatchGuard guard(env);
  return host_impl::Timer_Arm(clock, delay_units, period_units,
                             &Sam179TestTimerThunk, nullptr, owner, level);
}

// SAM-164 (plan_v3 K-05/R-08): last worker-thread level-guard trip text for
// headless tests (observe-only diagnostics, no CoreApiTable change).
FENTANYL_HOST_API uint64_t FentanylWorkerMutationLastForTest(char *out,
                                                             size_t cap) {
  std::lock_guard<std::mutex> lock(host::g_WorkerMutationMtx);
  const uint64_t n = host::g_WorkerMutationTrips;
  if (out && cap > 0) {
    const size_t len =
        std::char_traits<char>::length(host::g_WorkerMutationLast);
    const size_t copy = (std::min)(cap - 1, len);
    std::memcpy(out, host::g_WorkerMutationLast, copy);
    out[copy] = '\0';
  }
  return n;
}

// SAM-164 (plan_v3 K-05): last ModuleApiProcByName denial (E1007) for
// headless tests (host-only, no CoreApiTable change).
FENTANYL_HOST_API size_t FentanylCoffGetApiProcDenyForTest(char *out,
                                                          size_t cap) {
  std::lock_guard<std::mutex> lock(host::g_ImportDenyMtx);
  const size_t len =
      std::char_traits<char>::length(host::g_ImportDenyLast);
  if (out && cap > 0) {
    const size_t copy = (std::min)(cap - 1, len);
    std::memcpy(out, host::g_ImportDenyLast, copy);
    out[copy] = '\0';
  }
  return len;
}

FENTANYL_HOST_API void FentanylShutdownHost() {
  host::builtin::ShutdownAll();
  host::ImGui_UninstallHooks();
  // K-09 review: сторож-тред останавливается до teardown — опрос PollWatchdog
  // посреди UnloadAll запрещён (раньше тред жил до деструктора менеджера).
  host::GetModuleManager().StopWatchdogThread();
  host::GetModuleManager().UnloadAll();
  host::GetEventBus().Clear();
  host::GetSchemaBridge().Shutdown();
}

// SAM-191 (plan_v3 R-10): one OnTickPhase event per phase transition, so a
// plugin can mirror the host clock into its own PhaseBeacon. Cheap: one
// locked scan per transition, early-out with no subscribers (same shape as
// OnUpdate/OnFrame below).
void PublishTickPhase(dota::TickPhase p) {
  const uint32_t v = static_cast<uint32_t>(p);
  host::GetEventBus().Publish(dota::Hash64Str("OnTickPhase"), &v, sizeof(v));
}

FENTANYL_HOST_API void FentanylTick(uint32_t tick_count, float dt) {
  host::FrameTickArm();
  // SAM-191 (plan_v3 R-10): the host owns the phase clock. Every phase is a
  // profiler band (TickPhaseName) around its real stage; work that missed
  // tick N returns in Decide of N+1 with a TickLate mark. Hook/Events/
  // Arbitrate/Apply name driver/plugin-beacon slots but have no dedicated
  // host stage in this tick, so the tick does not enter them.
  host::TickDriver().EnterPhase(dota::TickPhase::Ingest);
  PublishTickPhase(dota::TickPhase::Ingest);
  const uint64_t ingest_zone = host_impl::Profiler_BeginZone(
      dota::TickPhaseName(dota::TickPhase::Ingest));
  host::GetSchemaBridge().BeginTick(tick_count, dt);
  host_impl::Profiler_EndZone(ingest_zone);
  host::TickDriver().EnterPhase(dota::TickPhase::Think);
  PublishTickPhase(dota::TickPhase::Think);
  const uint64_t think_zone = host_impl::Profiler_BeginZone(
      dota::TickPhaseName(dota::TickPhase::Think));
  // SAM-159: kernel state hop Ready -> Running on the first tick (K-02).
  host::GetModuleManager().MarkTicked();
  // SAM-191: every tick faults flight entries hung past 3 s (the exit path
  // only sees code that returned).
  // Review (K-09): опрос только с игрового потока не ловит повисший тик —
  // сторож-тред опрашивает реестр и между тиками, и при wedged-потоке.
  host::GetModuleManager().EnsureWatchdogThread();
  host::GetModuleManager().PollWatchdog();
  host_impl::Profiler_EndZone(think_zone);
  host::TickDriver().EnterPhase(dota::TickPhase::Decide);
  PublishTickPhase(dota::TickPhase::Decide);
  {
    const uint64_t decide_zone = host_impl::Profiler_BeginZone(
        dota::TickPhaseName(dota::TickPhase::Decide));
    const host::TickPhaseDriver::DrainStats dst =
        host::TickDriver().DrainDecide(tick_count);
    host_impl::Profiler_EndZone(decide_zone);
    if (dst.late != 0) {
      char msg[192]{};
      std::snprintf(msg, sizeof(msg),
                    "[Fentanyl] Decide drained %u deferred item(s), %u late "
                    "(worst %u tick(s))\n",
                    static_cast<unsigned>(dst.ran),
                    static_cast<unsigned>(dst.late),
                    static_cast<unsigned>(dst.max_late));
      OutputDebugStringA(msg);
      // Review: опоздание видно не только в дебаг-канале, но и в профиле
      // (FlightRecord) и журнале ядра (LongTick, код — худшее опоздание в
      // тиках), как обещает TickPhaseDriver. Продюсер Defer для Decide
      // появится с конвейером ордеров; тип Ticket принадлежит ему же.
      dota::FlightRecordEntry rec{};
      rec.tick = tick_count;
      rec.game_time = host::g_Runtime.game_time;
      rec.category = 3; // Anomaly
      rec.tag_hash = dota::Hash("fentanyl/decide_late");
      {
        std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
        host::RecordInternalLocked(rec);
      }
      host::HostJournal().Record(tick_count, host::CoreEvent::LongTick, 0,
                                dst.max_late);
    }
  }
  host::GetModuleManager().PollHotReload();
  host::TickDriver().EnterPhase(dota::TickPhase::Frame);
  PublishTickPhase(dota::TickPhase::Frame);
  const uint64_t frame_zone = host_impl::Profiler_BeginZone(
      dota::TickPhaseName(dota::TickPhase::Frame));
  host::builtin::TickAll(tick_count, dt);
  host::GetEventBus().Publish(dota::Hash64Str("OnUpdate"), &dt, sizeof(dt));
  host::GetEventBus().Publish(dota::Hash64Str("OnFrame"), nullptr, 0);
  host_impl::Profiler_EndZone(frame_zone);
  host::TickDriver().EnterPhase(dota::TickPhase::Idle);
  PublishTickPhase(dota::TickPhase::Idle);
  const uint64_t idle_zone = host_impl::Profiler_BeginZone(
      dota::TickPhaseName(dota::TickPhase::Idle));
  // SAM-123 [R11]: граница тика для replay-рекордера (дешёвый снимок
  // меты + постановка чанка в очередь; диск пишет фоновый поток).
  host::ReplayOnTickEnd(tick_count);
  host::FrameTickDisarm();
  host_impl::Profiler_EndZone(idle_zone);
}

// SAM-191: single-ladder execution + supervision + watchdog + phases
// (host-only, no CoreApiTable change, no ABI bump). ForceEnable is the
// "enable anyway" surface for UI/CLI; the rest are Suite 191 hooks into the
// same prod paths (explicit clocks, no sleeps).
FENTANYL_HOST_API void FentanylNotifyMatchEndForTest() {
  host::GetModuleManager().NotifyMatchEnd();
}
FENTANYL_HOST_API bool FentanylForceEnableModule(const wchar_t *path) {
  return path ? host::GetModuleManager().ForceEnableModule(path) : false;
}
FENTANYL_HOST_API bool FentanylModuleRestartForTest(const wchar_t *path,
                                                   uint32_t *out_strategy) {
  return path ? host::GetModuleManager().RestartStrategyFor(path,
                                                             out_strategy)
              : false;
}
FENTANYL_HOST_API bool FentanylComponentFaultForTest(
    const wchar_t *path, uint32_t failed, uint32_t total, uint32_t *out_begin,
    uint32_t *out_count) {
  return path ? host::GetModuleManager().OnComponentFault(
                    path, failed, total, out_begin, out_count)
              : false;
}
FENTANYL_HOST_API int
FentanylWatchdogSimulateForTest(const wchar_t *path, uint64_t elapsed_us) {
  return path ? host::GetModuleManager().WatchdogSimulateForTest(path,
                                                                 elapsed_us)
              : -1;
}
FENTANYL_HOST_API bool FentanylDeferDecideForTest(uint32_t from_tick) {
  return host::GetModuleManager().DeferDecideForTest(from_tick);
}
FENTANYL_HOST_API bool FentanylExpireLadderPauseForTest(const wchar_t *path) {
  return path ? host::GetModuleManager().ExpireLadderPauseForTest(path)
              : false;
}
FENTANYL_HOST_API int FentanylWatchdogEnterHangForTest(const wchar_t *path,
                                                      uint64_t age_us) {
  return path ? host::GetModuleManager().WatchdogEnterHangForTest(path,
                                                                  age_us)
              : -1;
}
FENTANYL_HOST_API bool FentanylSupervisionVerbForTest(
    const wchar_t *path, uint32_t failed, uint32_t total, uint32_t *out_begin,
    uint32_t *out_count) {
  return path ? host::GetModuleManager().SupervisionVerbForTest(
                    path, failed, total, out_begin, out_count)
              : false;
}

// SAM-123 [R11]: управление записью replay (UTF-8 пути/имена, ABI плагинов
// не меняется — только хостовые экспорты).
FENTANYL_HOST_API bool FentanylReplayStart(const char *path_utf8,
                                          const char *plugin_name,
                                          uint64_t max_bytes) {
  if (!path_utf8 || !plugin_name)
    return false;
  return host::ReplayStartRecording(path_utf8, plugin_name, max_bytes);
}

FENTANYL_HOST_API void FentanylReplayStop() { host::ReplayStopRecording(); }

FENTANYL_HOST_API bool FentanylReplayIsRecording() {
  return host::ReplayIsRecording();
}

FENTANYL_HOST_API uint32_t FentanylReplayTicksWritten() {
  return host::ReplayTicksWritten();
}

FENTANYL_HOST_API size_t FentanylReplayLastError(char *out, size_t cap) {
  const std::string err = host::ReplayLastError();
  if (out && cap > 0) {
    const size_t n = (std::min)(cap - 1, err.size());
    std::memcpy(out, err.data(), n);
    out[n] = '\0';
  }
  return err.size();
}

// SAM-118: QA/overlay inspection without touching the plugin ABI
// (CoreApiTable frozen): heap traffic committed during the last tick via
// controlled allocators, and the high-water mark of the quota aggregate.
FENTANYL_HOST_API uint64_t FentanylTickAllocCountForTest() {
  return host::g_Ind.tick_alloc_last.load(std::memory_order_relaxed);
}

FENTANYL_HOST_API size_t FentanylQuotaPeakForTest() {
  std::lock_guard<std::mutex> lock(host::g_Ind.mtx);
  return host::g_Ind.quota_peak_bytes;
}

// SAM-162 [R-05 шаг 2]: QA-инспекция COW-кольца без смены ABI плагинов
// (тот же приём, что FentanylTickAllocCountForTest выше).
FENTANYL_HOST_API void
FentanylSnapshotRingStats(host::SnapshotRingStatsData *out) {
  if (!out)
    return;
  *out = host::g_Ind.snap_ring.Stats();
}

FENTANYL_HOST_API void FentanylSnapshotRingStress(
    uint64_t seed, uint32_t writer_ticks, uint32_t reader_count,
    host::SnapshotRingStressStats *out) {
  if (!out)
    return;
  *out = host::SnapshotRing::Stress(seed, writer_ticks, reader_count);
}

FENTANYL_HOST_API void FentanylDraw() {
  host::GetEventBus().Publish(dota::Hash64Str("OnDraw"), nullptr, 0);
  // Compiled-in builtins draw after plugin OnDraw handlers so host-owned
  // overlays composite on top.
  host::builtin::DrawAll();
}

FENTANYL_HOST_API uint64_t FentanylGetRenderCallCount() {
  return host::GetRenderCallCount();
}

FENTANYL_HOST_API void FentanylResetRenderTelemetry() {
  host::ResetRenderTelemetry();
}

FENTANYL_HOST_API uint64_t FentanylGetMainTickJobDrainCount() {
  return host::GetMainTickJobDrainCount();
}

FENTANYL_HOST_API bool FentanylJobsSetWorkerCount(uint32_t n) {
  return host::g_JobSystem.SetWorkerCount(n);
}

FENTANYL_HOST_API bool FentanylJobsSetWorkerCountForTest(uint32_t n) {
  return host::g_JobSystem.SetWorkerCountForTest(n);
}

FENTANYL_HOST_API bool FentanylJobsSetScheduling(uint32_t aging_k,
                                                 uint32_t quantum,
                                                 uint32_t max_queued) {
  return host::g_JobSystem.SetScheduling(aging_k, quantum, max_queued);
}

FENTANYL_HOST_API bool FentanylJobsSetOwnerWeight(uint64_t owner,
                                                 uint32_t weight) {
  return host::g_JobSystem.SetOwnerWeight(owner, weight);
}

FENTANYL_HOST_API uint64_t FentanylJobsOwnerCpuNsForTest(uint64_t owner) {
  return host::g_JobSystem.OwnerCpuNs(owner);
}

FENTANYL_HOST_API uint64_t FentanylJobsOwnerExpiredForTest(uint64_t owner) {
  return host::g_JobSystem.OwnerExpired(owner);
}

// SAM-163 (plan_v3 R-03): опоздавшие задачи — число и суммарное опоздание
// в тиках (выполнены после дедлайна, не сброшены).
FENTANYL_HOST_API uint64_t FentanylJobsOwnerLateForTest(uint64_t owner) {
  return host::g_JobSystem.OwnerLate(owner);
}

FENTANYL_HOST_API uint64_t FentanylJobsOwnerLateTicksForTest(uint64_t owner) {
  return host::g_JobSystem.OwnerLateTicks(owner);
}

FENTANYL_HOST_API uint64_t FentanylJobsAgedPromotedForTest() {
  return host::g_JobSystem.AgedPromoted();
}

// SAM-147: хост-счётчики пула для оверлея Perf и тестов (структура —
// host/src/pool_trace.hpp, плагинный ABI не затрагивается).
FENTANYL_HOST_API void FentanylPoolTraceCountersForTest(
    host::PoolTraceCountersSnapshot *out) {
  if (!out)
    return;
  *out = host::g_JobSystem.PoolCountersSnapshot();
}

// Trace state is per module (inline statics of pool_trace.hpp): the test exe
// must enable and read the host's own rings, not its private copy.
FENTANYL_HOST_API void FentanylPoolTraceSetEnabledForTest(bool on) {
  host::SetPoolTraceEnabled(on);
  if (on)
    host::EnsurePoolTraceCalibrated();
}

// Sum of Start->End durations (ns) of `owner`'s tasks over all host rings,
// paired by job_id within a ring.
FENTANYL_HOST_API uint64_t FentanylPoolTraceOwnerNsForTest(uint64_t owner) {
  uint64_t tsc = 0;
  {
    std::lock_guard<std::mutex> lock(host::PoolTraceRingsMutex());
    for (const host::PoolTraceRing *r : host::PoolTraceRings()) {
      if (!r)
        continue;
      const uint64_t head = r->Head();
      const uint64_t cap = host::PoolTraceRing::kCapacity;
      const uint64_t from = head > cap ? head - cap : 0;
      std::vector<std::pair<uint64_t, uint64_t>> starts;
      for (uint64_t s = from; s < head; ++s) {
        const host::PoolTraceEvent &e = r->At(s);
        if (e.owner_token != owner)
          continue;
        const uint32_t base = host::PoolTraceKindBase(e.kind);
        if (base == static_cast<uint32_t>(host::PoolTraceKind::Start)) {
          bool found = false;
          for (auto &p : starts) {
            if (p.first == e.job_id) {
              p.second = e.tsc;
              found = true;
              break;
            }
          }
          if (!found)
            starts.emplace_back(e.job_id, e.tsc);
        } else if (base == static_cast<uint32_t>(host::PoolTraceKind::End)) {
          for (size_t i = 0; i < starts.size(); ++i) {
            if (starts[i].first == e.job_id) {
              if (e.tsc >= starts[i].second)
                tsc += e.tsc - starts[i].second;
              starts[i] = starts.back();
              starts.pop_back();
              break;
            }
          }
        }
      }
    }
  }
  return static_cast<uint64_t>(static_cast<double>(tsc) *
                               host::PoolTraceNsPerTick());
}

FENTANYL_HOST_API long long
FentanylPoolTraceExportChromeJsonForTest(const char *path, uint64_t tsc_min,
                                         uint64_t tsc_max) {
  return host::ExportPoolTraceChromeJson(path, nullptr, tsc_min, tsc_max);
}

FENTANYL_HOST_API uint64_t FentanylJobsOwnerRejectedForTest(uint64_t owner) {
  return host::g_JobSystem.OwnerRejected(owner);
}

// SAM-117: тест-хуки governor кадра (как остальные *ForTest выше: хостовые
// экспорты для сьютов, НЕ вербы DOTA_SDK_API_TABLE — ABI плагинов не меняется).
FENTANYL_HOST_API bool FentanylJobsSetGovernorForTest(bool enabled,
                                                      bool frame_windows) {
  return host::g_JobSystem.SetGovernor(enabled, frame_windows);
}

FENTANYL_HOST_API bool FentanylJobsSetGovernorWindowNsForTest(uint64_t ns) {
  return host::g_JobSystem.SetGovernorWindowNs(ns);
}

FENTANYL_HOST_API uint32_t FentanylJobsGovernorActiveForTest() {
  return host::g_JobSystem.GovernorActiveWorkers();
}

FENTANYL_HOST_API void FentanylJobsGovernorInjectTickForTest(uint64_t tick_ns,
                                                             uint64_t cont_ns,
                                                             uint64_t busy_ns) {
  host::g_JobSystem.GovernorInjectTickForTest(tick_ns, cont_ns, busy_ns);
}

FENTANYL_HOST_API void FentanylJobsRestartPool() {
  // Только quiescent-вызов (бенчи): стековые RangeBatch живых вызывающих
  // teardown-путь отпускает лишь после join воркеров, а при detach — вообще
  // не трогает (force-CreditDone чужого стека — UAF). Рестарт — строго в покое.
  host::g_JobSystem.Shutdown(false, false);
}

FENTANYL_HOST_API int FentanylEngineInterfaceResolve(uint32_t interface_id,
                                                     void **out_ptr,
                                                     const char **out_version) {
  auto &resolver = host::engine::EngineInterfaces::Get();
  const auto id = static_cast<dota::InterfaceId>(interface_id);
  (void)resolver.Resolve(id);
  host::engine::InterfaceEntry entry{};
  if (!resolver.TryGet(id, entry)) {
    if (out_ptr)
      *out_ptr = nullptr;
    if (out_version)
      *out_version = nullptr;
    return static_cast<int>(host::engine::Status::UnknownInterface);
  }
  if (out_ptr)
    *out_ptr = entry.ptr;
  if (out_version)
    *out_version = entry.version;
  return static_cast<int>(entry.status);
}

FENTANYL_HOST_API int FentanylEngineInterfaceStatus(uint32_t interface_id) {
  return static_cast<int>(host::engine::EngineInterfaces::Get().GetStatus(
      static_cast<dota::InterfaceId>(interface_id)));
}

FENTANYL_HOST_API const char *FentanylEngineInterfaceStatusName(int status) {
  return host::engine::StatusName(static_cast<host::engine::Status>(status));
}

FENTANYL_HOST_API uint32_t FentanylEngineInterfaceSpecCount() {
  return static_cast<uint32_t>(host::engine::EngineInterfaces::SpecCount());
}

FENTANYL_HOST_API uint32_t FentanylEngineInterfaceSpecId(uint32_t index) {
  return static_cast<uint32_t>(host::engine::EngineInterfaces::SpecId(index));
}

FENTANYL_HOST_API const char *
FentanylEngineInterfaceSpecModule(uint32_t index) {
  return host::engine::EngineInterfaces::SpecModule(index);
}

FENTANYL_HOST_API uint32_t
FentanylEngineInterfaceSpecVersionCount(uint32_t index) {
  return static_cast<uint32_t>(
      host::engine::EngineInterfaces::SpecVersionCount(index));
}

FENTANYL_HOST_API const char *
FentanylEngineInterfaceSpecVersion(uint32_t index, uint32_t version_index) {
  return host::engine::EngineInterfaces::SpecVersion(index, version_index);
}

FENTANYL_HOST_API void FentanylEngineInterfaceSetTestHost(
    void *(*get_module)(const char *module_name) noexcept,
    void *(*get_export)(void *module, const char *proc_name) noexcept,
    bool (*module_contains)(void *module, const void *ptr,
                            size_t size) noexcept,
    bool (*is_executable)(const void *ptr, size_t size) noexcept) {
  auto &resolver = host::engine::EngineInterfaces::Get();
  if (!get_module && !get_export && !module_contains && !is_executable) {
    resolver.SetBridgeHostForTests(nullptr);
    return;
  }
  host::engine::BridgeHost bridge{};
  bridge.get_module = get_module;
  bridge.get_export = get_export;
  bridge.module_contains = module_contains;
  bridge.is_executable = is_executable;
  resolver.SetBridgeHostForTests(&bridge);
}

FENTANYL_HOST_API bool FentanylEngineInterfaceSetTestLadder(
    uint32_t interface_id, const char *const *versions, uint32_t count) {
  return host::engine::EngineInterfaces::Get().SetLadderForTests(
      static_cast<dota::InterfaceId>(interface_id), versions, count);
}

FENTANYL_HOST_API void FentanylEngineInterfaceReset() {
  host::engine::EngineInterfaces::Get().ResetForTests();
}

FENTANYL_HOST_API bool FentanylImGui_Init(void *swapchain, void *hwnd) {
  return host::ImGui_Init(swapchain, hwnd);
}

FENTANYL_HOST_API void FentanylImGui_Shutdown() { host::ImGui_Shutdown(); }

FENTANYL_HOST_API bool FentanylImGui_IsReady() { return host::ImGui_IsReady(); }

FENTANYL_HOST_API void FentanylImGui_NewFrame() { host::ImGui_NewFrame(); }

FENTANYL_HOST_API void FentanylImGui_Render() { host::ImGui_Render(); }

FENTANYL_HOST_API int FentanylImGui_WndProc(void *hwnd, unsigned msg, size_t w,
                                            size_t l) {
  return host::ImGui_WndProc(hwnd, msg, w, l);
}

FENTANYL_HOST_API bool FentanylImGui_InstallHooks(void *swapchain, void *hwnd) {
  return host::ImGui_InstallHooks(swapchain, hwnd);
}

FENTANYL_HOST_API void FentanylImGui_UninstallHooks() {
  host::ImGui_UninstallHooks();
}

FENTANYL_HOST_API void
FentanylImGui_GetDrawStats(uint32_t *verts, uint32_t *idx, uint32_t *cmds) {
  host::ImGui_GetDrawStats(verts, idx, cmds);
}

FENTANYL_HOST_API void FentanylImGui_SetVisible(bool visible) {
  host::ImGui_SetMenuVisible(visible);
}

FENTANYL_HOST_API bool FentanylImGui_IsVisible() {
  return host::IsImGuiMenuVisible();
}

FENTANYL_HOST_API void FentanylImGui_Toggle() {
  host::ImGui_ToggleMenuVisible();
}

FENTANYL_HOST_API void FentanylImGui_OnResize(int w, int h) {
  host::ImGui_OnResize(w, h);
}

FENTANYL_HOST_API void FentanylImGui_OnDeviceLost() {
  host::ImGui_OnDeviceLost();
}

FENTANYL_HOST_API void FentanylImGui_OnDeviceRestored() {
  host::ImGui_OnDeviceRestored();
}

FENTANYL_HOST_API void FentanylImGui_Notify(uint8_t level, const char *text) {
  host::ImGui_Notify(level, text ? std::string_view(text) : std::string_view{});
}

FENTANYL_HOST_API void FentanylMockReset() { host::MockReset(); }

FENTANYL_HOST_API void FentanylMockSetTime(float game_time, float dota_time,
                                           int32_t game_state,
                                           bool is_daytime) {
  host::MockSetTime(game_time, dota_time, game_state, is_daytime);
}

FENTANYL_HOST_API uint64_t FentanylMockSpawnUnit(const dota::HeroInfo *info,
                                                 const char *unit_name,
                                                 const char *class_name,
                                                 bool is_local_hero) {
  return host::MockSpawnUnit(info, unit_name, class_name, is_local_hero);
}

FENTANYL_HOST_API void FentanylMockDestroyEntity(uint64_t handle_raw) {
  host::MockDestroyEntity(handle_raw);
}

FENTANYL_HOST_API uint64_t FentanylMockAddAction(uint64_t owner_raw,
                                                 const dota::ActionInfo *info,
                                                 const char *ability_name,
                                                 int32_t charges,
                                                 int32_t cost) {
  return host::MockAddAction(owner_raw, info, ability_name, charges, cost);
}

FENTANYL_HOST_API void FentanylMockSetSpecialValue(uint64_t action_raw,
                                                   uint32_t key_hash,
                                                   float value) {
  host::MockSetSpecialValue(action_raw, key_hash, value);
}

FENTANYL_HOST_API void FentanylMockSetSchemaField(uint64_t target_raw,
                                                  uint32_t field_hash,
                                                  const void *bytes,
                                                  size_t size) {
  host::MockSetSchemaField(target_raw, field_hash, bytes, size);
}

FENTANYL_HOST_API void FentanylMockDefineSchemaFieldMeta(uint64_t target_raw,
                                                         uint32_t field_hash,
                                                         const char *name,
                                                         const char *type) {
  host::MockDefineSchemaFieldMeta(target_raw, field_hash, name, type);
}

FENTANYL_HOST_API uint64_t FentanylMockAddBuff(
    uint64_t parent_raw, const char *buff_name, float duration, float die_time,
    int32_t stacks, bool is_debuff, uint64_t caster_raw, uint64_t ability_raw) {
  return host::MockAddBuff(parent_raw, buff_name, duration, die_time, stacks,
                           is_debuff, caster_raw, ability_raw);
}

FENTANYL_HOST_API void FentanylMockAddTree(const dota::TreeInfoAbi *info) {
  host::MockAddTree(info);
}

FENTANYL_HOST_API void FentanylMockAddRune(const dota::RuneInfoAbi *info) {
  host::MockAddRune(info);
}

FENTANYL_HOST_API void
FentanylMockAddPhysicalItem(const dota::PhysicalItemInfoAbi *info) {
  host::MockAddPhysicalItem(info);
}

FENTANYL_HOST_API void
FentanylMockAddThinker(const dota::ThinkerInfoAbi *info) {
  host::MockAddThinker(info);
}

FENTANYL_HOST_API void FentanylMockAddWard(const dota::WardInfoAbi *info) {
  host::MockAddWard(info);
}

FENTANYL_HOST_API void
FentanylMockAddTrackingProjectile(const dota::TrackingProjectileAbi *info) {
  host::MockAddTrackingProjectile(info);
}

FENTANYL_HOST_API void FentanylMockAddAttack(const dota::AttackEventAbi *info) {
  host::MockAddAttack(info);
}

FENTANYL_HOST_API void
FentanylMockSetPlayerEconomy(const dota::PlayerEconomyAbi *info) {
  host::MockSetPlayerEconomy(info);
}

FENTANYL_HOST_API void
FentanylMockSetPlayerIdentity(const dota::PlayerInfoAbi *info) {
  host::MockSetPlayerIdentity(info);
}

FENTANYL_HOST_API void
FentanylMockSetPlayerResourceStats(const dota::PlayerResourceStatsAbi *info) {
  host::MockSetPlayerResourceStats(info);
}

FENTANYL_HOST_API void
FentanylMockSetTeamStats(const dota::TeamStatsAbi *info) {
  host::MockSetTeamStats(info);
}

FENTANYL_HOST_API void FentanylMockSetInput(dota::Vec2 screen_pos,
                                            dota::Vec3 world_pos,
                                            uint64_t under_cursor_raw,
                                            uint32_t down_vk) {
  host::MockSetInput(screen_pos, world_pos, under_cursor_raw, down_vk);
}

FENTANYL_HOST_API void FentanylMockSetConVarFloat(uint32_t cvar_hash,
                                                  float val) {
  host::MockSetConVarFloat(cvar_hash, val);
}

FENTANYL_HOST_API size_t FentanylMockPopOrders(dota::OrderEvent *out_orders,
                                               size_t max_count) {
  return host::MockPopOrders(out_orders, max_count);
}

FENTANYL_HOST_API void FentanylMockUpdateUnit(uint64_t handle_raw,
                                              const dota::HeroInfo *info) {
  host::MockUpdateUnit(handle_raw, info);
}

FENTANYL_HOST_API void
FentanylMockSetActionCooldown(uint64_t action_raw, float cd_rem, float cd_max) {
  host::MockSetActionCooldown(action_raw, cd_rem, cd_max);
}

} // extern "C"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call,
                      LPVOID lpReserved) {
  if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(hModule);
    dota::detail::InitCompatHost(host_impl::GetHostApiTable());
    dota::detail::InitControlledRuntimes(host_impl::GetHostApiTable());
    // SAM-178 (plan_v3 K-01): host-side boot steps land in BootLog/journal
    // here; ReadManifests/SortDeps/LoadPackages follow in LoadPluginsOrdered,
    // EnterMode in SetHostMode. CheckGame/CheckPatterns stay Skipped in this
    // path BY DESIGN (not silently zero: BootLog marks them Skipped): the
    // K-01 game-build/schema-fingerprint check needs the live game version
    // (no source for it at attach/headless time), and the fast pattern
    // re-check runs on game update, which has no signal here either. Dump
    // freshness is enforced at codegen time instead (the CI codegen pipeline
    // builds from the source2-dump/EXPECTED_REVISION pin), and stale
    // patterns/fields fail loudly per verb at runtime with E-codes. The
    // linked X-table self-consistency check below is a build/link gate, so
    // it is honestly attributed to BuildXTable, not to K-01.
    host::HostBootLog().Record(host::BootStep::CheckGame, 0,
                               host::BootStatus::Skipped);
    host::HostBootLog().Record(host::BootStep::CheckPatterns, 0,
                               host::BootStatus::Skipped);
    // BuildBridges is the bridge Initialize; BuildXTable validates the
    // linked table (version/pin vs compiled headers) in ~zero time.
    LARGE_INTEGER bfreq{}, bt0{}, bt1{};
    QueryPerformanceFrequency(&bfreq);
    QueryPerformanceCounter(&bt0);
    host::GetSchemaBridge().Initialize();
    QueryPerformanceCounter(&bt1);
    const uint64_t bridges_us = host::QpcDeltaUs(bt0, bt1, bfreq);
    host::HostBootLog().Record(host::BootStep::BuildBridges, bridges_us,
                               host::BootStatus::Ran);
    host::HostJournal().Record(0, host::CoreEvent::Boot, 0,
                               static_cast<uint32_t>(host::BootStep::BuildBridges),
                               bridges_us);
    // The linked X-table self-consistency gate (a build/link mismatch
    // fails here, not later at first verb call).
    {
      LARGE_INTEGER xt0{}, xt1{};
      QueryPerformanceCounter(&xt0);
      const auto *table = host_impl::GetHostApiTable();
      const bool xt_ok =
          table && table->version == dota::detail::kCurrentApiVersion &&
          table->pin == dota::detail::kApiPin;
      QueryPerformanceCounter(&xt1);
      const uint64_t xt_us = host::QpcDeltaUs(xt0, xt1, bfreq);
      host::HostBootLog().Record(host::BootStep::BuildXTable, xt_us,
                                 xt_ok ? host::BootStatus::Ran
                                       : host::BootStatus::Failed);
      host::HostJournal().Record(0, host::CoreEvent::Boot, 0,
                                 static_cast<uint32_t>(
                                     host::BootStep::BuildXTable),
                                 xt_us);
    }
    // Builtins are compiled-in and non-fatal: report a declined module to the
    // debugger and keep the host running. Failed builtins stay inactive and
    // receive no later lifecycle calls.
    if (!host::builtin::InitializeAll()) {
      const host::builtin::RegistryStats stats =
          host::builtin::GetRegistryStats();
      char msg[160]{};
      std::snprintf(msg, sizeof(msg),
                    "[Fentanyl] builtin: %u of %u module(s) failed to "
                    "initialize; they stay inactive\n",
                    static_cast<unsigned>(stats.init_failed),
                    static_cast<unsigned>(stats.registered));
      OutputDebugStringA(msg);
    }
  } else if (ul_reason_for_call == DLL_PROCESS_DETACH) {
    host::builtin::ShutdownAll();
    host::ImGui_UninstallHooks();
    host::SetDllDetachState(true, lpReserved != nullptr);
    // K-09 review: как в FentanylShutdownHost — сторож-тред останавливается
    // до teardown, опрос посреди выгрузки запрещён.
    host::GetModuleManager().StopWatchdogThread();
    host::GetModuleManager().UnloadAll();
    host::GetEventBus().Clear();
    host::GetSchemaBridge().Shutdown();
  }
  return TRUE;
}
