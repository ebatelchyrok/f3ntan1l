// pool_stress.cpp — стресс-тесты lock-free горячего пути HostJobSystem (SAM-115).
//
// Поднимает HostJobSystem напрямую через экспорты host DLL, без игры.
// Каждый сценарий — 100 прогонов подряд; суммарно ~10^6 Spawn/Join2.
// Запуск: pool_stress --host-dll <path> [--rounds N] (под ASan в CI).
// Любое блокирующее ожидание — с таймаутом: вместо зависания — FAIL.
// Плагинный ABI не меняется: только CoreApiTable-вербы +
// FentanylJobsSetWorkerCountForTest/RestartPool.

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <tlhelp32.h> // перепись потоков для idle-замера по GetThreadTimes
#endif
#ifndef _WIN32
#error "pool_stress is Windows-only: it drives fentanyl_host.dll."
#endif

#include <dota/detail/abi_autogen.hpp>
#include <dota/detail/runtime_bind.hpp>
#include <dota/jobs_abi.hpp>

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <future>
#include <string>
#include <thread>
#include <vector>

namespace {

const dota::detail::CoreApiTable *g_api = nullptr;
bool (*g_set_workers_for_test)(uint32_t) = nullptr;
void (*g_restart_pool)() = nullptr;
int g_rounds = 100;

[[noreturn]] void Fail(const char *msg) {
  std::fprintf(stderr, "[pool_stress ERROR] %s\n", msg);
  std::fflush(stderr);
  std::exit(1);
}

void Check(bool ok, const char *msg) {
  if (!ok)
    Fail(msg);
}

void *Bind(HMODULE mod, const char *name) {
  FARPROC p = GetProcAddress(mod, name);
  if (!p) {
    std::fprintf(stderr, "[pool_stress ERROR] missing export: %s\n", name);
    std::exit(1);
  }
  return reinterpret_cast<void *>(p);
}

void EmptyThunk(void *) {}

struct CountCtx {
  std::atomic<uint64_t> *out = nullptr;
};

void CountThunk(void *ctx) {
  static_cast<CountCtx *>(ctx)->out->fetch_add(1, std::memory_order_relaxed);
}

// Задача-гейт: сигналит started, крутится до gate (с таймаутом против
// зависания CI), затем сигналит done.
struct GateCtx {
  std::atomic<int> *gate = nullptr;
  std::atomic<int> *started = nullptr;
  std::atomic<int> *done = nullptr;
  uint64_t deadline_ms = 0;
};

uint64_t NowMs() {
  return static_cast<uint64_t>(GetTickCount64());
}

void GateThunk(void *ctx) {
  auto *c = static_cast<GateCtx *>(ctx);
  c->started->fetch_add(1, std::memory_order_release);
  while (c->gate->load(std::memory_order_acquire) == 0) {
    YieldProcessor();
    if (NowMs() > c->deadline_ms)
      return; // таймаут: не вешаем воркер навсегда, done не трогаем
  }
  c->done->fetch_add(1, std::memory_order_release);
}

bool WaitEq(const std::atomic<int> &f, int want, uint64_t timeout_ms) {
  const uint64_t t0 = NowMs();
  while (f.load(std::memory_order_acquire) != want) {
    if (NowMs() - t0 > timeout_ms)
      return false;
    std::this_thread::yield();
  }
  return true;
}

dota::JobsTaskDesc Task(void (*fn)(void *), void *ctx, uint64_t owner,
                        uint8_t lane = 1) {
  dota::JobsTaskDesc d{};
  d.fn = fn;
  d.ctx = ctx;
  d.owner_token = owner;
  d.lane = lane;
  return d;
}

// 1. 10^6 Spawn/Join2 на 8 воркерах: 8 потоков x rounds x per_round.
// Каждый поток — свой счётчик (без конкуренции), сумма сверяется с ожиданием.
void ScenarioSpawnJoin8() {
  constexpr uint64_t kTotal = 1000000ULL;
  constexpr int kThreads = 8;
  const int rounds = g_rounds;
  const uint64_t per = kTotal / (static_cast<uint64_t>(kThreads) *
                                 static_cast<uint64_t>(rounds));
  std::printf("[pool_stress] spawn_join_8workers: rounds=%d per_thread=%llu\n",
              rounds, (unsigned long long)per);
  std::vector<std::atomic<uint64_t>> counters(
      static_cast<size_t>(kThreads));
  for (auto &c : counters)
    c.store(0, std::memory_order_relaxed);
  std::vector<std::thread> th;
  th.reserve(kThreads);
  for (int t = 0; t < kThreads; ++t) {
    th.emplace_back([t, rounds, per, &counters]() {
      CountCtx ctx{&counters[static_cast<size_t>(t)]};
      for (int r = 0; r < rounds; ++r) {
        for (uint64_t i = 0; i < per; ++i) {
          dota::JobsTaskDesc d = Task(&CountThunk, &ctx, 0x515701ULL);
          const uint64_t h = g_api->Jobs_Spawn(&d);
          if (h == 0)
            Fail("Jobs_Spawn returned 0 under load");
          g_api->Jobs_Join2(h, 0);
        }
      }
    });
  }
  for (auto &t : th)
    t.join();
  uint64_t sum = 0;
  for (auto &c : counters)
    sum += c.load(std::memory_order_relaxed);
  Check(sum == kTotal, "spawn_join_8workers: lost tasks");
  std::printf("[pool_stress]   ok tasks=%llu\n", (unsigned long long)sum);
}

// 2. CancelByOwner посреди нагрузки: кооперативные sleep-задачи дотягивают до
// конца, Cancel возвращается быстро (без карантина), учёт — нули.
void Sleep5ms(void *) { Sleep(5); }

void ScenarioCancelUnderLoad() {
  std::printf("[pool_stress] cancel_under_load: rounds=%d\n", g_rounds);
  for (int r = 0; r < g_rounds; ++r) {
    constexpr uint64_t kOwner = 0x515702ULL;
    constexpr int kTasks = 64;
    std::vector<uint64_t> hs;
    hs.reserve(kTasks);
    for (int i = 0; i < kTasks; ++i) {
      dota::JobsTaskDesc d = Task(&Sleep5ms, nullptr, kOwner);
      const uint64_t h = g_api->Jobs_Spawn(&d);
      Check(h != 0, "cancel_under_load: spawn failed");
      hs.push_back(h);
    }
    std::atomic<int> cancel_done{0};
    std::thread canceller([&]() noexcept {
      g_api->Jobs_CancelByOwner(kOwner);
      cancel_done.store(1, std::memory_order_release);
    });
    Check(WaitEq(cancel_done, 1, 30000), "cancel_under_load: cancel stuck");
    canceller.join();
    for (uint64_t h : hs)
      g_api->Jobs_Join2(h, 0);
    g_api->Jobs_CancelByOwner(kOwner); // добить учёт
    if ((r % 25) == 0) {
      dota::JobsPoolInfo pi{};
      g_api->Jobs_PoolInfo(&pi);
      Check(pi.queued_total == 0 && pi.active_total == 0,
            "cancel_under_load: pool not idle");
    }
  }
  std::printf("[pool_stress]   ok\n");
}

// 3. ScopeExit при полной очереди: первые 2 раунда — карантин (живой гейт,
// полный таймаут ~10с), остальные — быстрый зелёный путь.
void ScenarioScopeExitFullQueue() {
  std::printf("[pool_stress] scope_exit_full_queue: rounds=%d\n", g_rounds);
  for (int r = 0; r < g_rounds; ++r) {
    constexpr uint64_t kOwner = 0x515703ULL;
    const uint64_t scope = g_api->Jobs_ScopeEnter(kOwner);
    Check(scope != 0, "scope_exit_full_queue: enter failed");
    const bool quarantine_round = (r < 2);
    std::atomic<int> gate{0}, started{0}, done{0};
    GateCtx gctx{&gate, &started, &done, NowMs() + 30000};
    std::vector<uint64_t> hs;
    if (quarantine_round) {
      // Живой гейт того же scope + забитое кольцо: Exit обязан вернуть false.
      dota::JobsTaskDesc dg = Task(&GateThunk, &gctx, kOwner);
      const uint64_t hg = g_api->Jobs_Spawn(&dg);
      Check(hg != 0, "scope_exit_full_queue: gate spawn failed");
      Check(WaitEq(started, 1, 10000),
            "scope_exit_full_queue: gate never started");
      for (int i = 0; i < 4200; ++i) {
        dota::JobsTaskDesc d = Task(&EmptyThunk, nullptr, kOwner);
        const uint64_t h = g_api->Jobs_Spawn(&d);
        if (h != 0)
          hs.push_back(h); // переполнение — kInvalidJob, не соединяем
      }
      Check(!hs.empty(), "scope_exit_full_queue: nothing queued");
      Check(!g_api->Jobs_ScopeExit(scope),
            "scope_exit_full_queue: expected quarantine");
      if (r == 0) {
        // Двойной карантин (раунд 1, находка round-1/minor): повторный Exit при
        // живом гейте тоже обязан вернуть false, а не повиснуть/упасть/true.
        Check(!g_api->Jobs_ScopeExit(scope),
              "scope_exit_full_queue: second quarantine exit must fail");
      }
      gate.store(1, std::memory_order_release);
      g_api->Jobs_Join2(hg, 0);
      for (uint64_t h : hs)
        g_api->Jobs_Join2(h, 0);
    } else {
      for (int i = 0; i < 200; ++i) {
        dota::JobsTaskDesc d = Task(&EmptyThunk, nullptr, kOwner);
        const uint64_t h = g_api->Jobs_Spawn(&d);
        Check(h != 0, "scope_exit_full_queue: spawn failed");
        hs.push_back(h);
      }
      for (uint64_t h : hs)
        g_api->Jobs_Join2(h, 0);
    }
    Check(g_api->Jobs_ScopeExit(scope), "scope_exit_full_queue: exit failed");
    Check(g_api->Jobs_ScopeExit(scope),
          "scope_exit_full_queue: not idempotent");
    g_api->Jobs_CancelByOwner(kOwner);
  }
  std::printf("[pool_stress]   ok\n");
}

// 4. Join2 на устаревший handle после переиспользования узла: обязан вернуться
// promptly (поток + таймаут вместо потенциального зависания), пул после — жив.
void ScenarioStaleHandle() {
  std::printf("[pool_stress] stale_handle: rounds=%d\n", g_rounds);
  for (int r = 0; r < g_rounds; ++r) {
    dota::JobsTaskDesc d = Task(&EmptyThunk, nullptr, 0x515704ULL);
    const uint64_t stale = g_api->Jobs_Spawn(&d);
    Check(stale != 0, "stale_handle: spawn failed");
    g_api->Jobs_Join2(stale, 0);
    // Тысяча циклов — узел наверняка переиспользован (тот же или другой слот —
    // в обоих случаях stale обязан считаться завершённым).
    for (int i = 0; i < 1000; ++i) {
      const uint64_t h = g_api->Jobs_Spawn(&d);
      Check(h != 0, "stale_handle: respawn failed");
      g_api->Jobs_Join2(h, 0);
    }
    auto fut = std::async(std::launch::async,
                          [stale]() { g_api->Jobs_Join2(stale, 0); });
    Check(fut.wait_for(std::chrono::seconds(10)) == std::future_status::ready,
          "stale_handle: Join2 on stale handle stuck");
    // Пул жив после всего.
    const uint64_t h = g_api->Jobs_Spawn(&d);
    Check(h != 0, "stale_handle: pool dead");
    g_api->Jobs_Join2(h, 0);
  }
  std::printf("[pool_stress]   ok\n");
}

// 6. Потерянные пробуждения (SAM-116): 10^4 всплесков submit 1–8 задач со
// случайными паузами; каждый Join2 — с общего потока (блокирующий путь, без
// helping), поэтому потерянный wake = вечный сон задачи. Весь сценарий — под
// watchdog: вместо зависания CI — FAIL с таймаутом.
void ScenarioLostWakeupBurstsBody() {
  std::printf("[pool_stress] lost_wakeup_bursts: 10000 bursts\n");
  uint32_t rng = 0x116E55AAu;
  auto next = [&]() noexcept {
    rng = rng * 1664525u + 1013904223u;
    return rng;
  };
  std::atomic<uint64_t> done{0};
  CountCtx ctx{&done};
  uint64_t total = 0;
  for (int i = 0; i < 10000; ++i) {
    const int burst = 1 + static_cast<int>(next() % 8u);
    uint64_t hs[8] = {};
    for (int k = 0; k < burst; ++k) {
      // owner чередуем: учёт scope/owner-пути тоже под гонкой submit/парковка.
      dota::JobsTaskDesc d = Task(&CountThunk, &ctx, 0x511601ULL + (i & 1u));
      hs[static_cast<size_t>(k)] = g_api->Jobs_Spawn(&d);
      Check(hs[static_cast<size_t>(k)] != 0,
            "lost_wakeup_bursts: spawn refused");
    }
    total += static_cast<uint64_t>(burst);
    if ((next() % 97u) == 0)
      Sleep(1); // случайная пауза между всплесками
    for (int k = 0; k < burst; ++k)
      g_api->Jobs_Join2(hs[static_cast<size_t>(k)], 0);
  }
  Check(done.load(std::memory_order_relaxed) == total,
        "lost_wakeup_bursts: lost tasks");
  std::printf("[pool_stress]   ok tasks=%llu\n", (unsigned long long)total);
}

void ScenarioLostWakeupBursts() {
  auto fut = std::async(std::launch::async, &ScenarioLostWakeupBurstsBody);
  Check(fut.wait_for(std::chrono::seconds(120)) == std::future_status::ready,
        "lost_wakeup_bursts: timeout — lost wakeup?");
  fut.get(); // проброс Fail из тела (exit обычно уже случился внутри Check)
}

// 7. Простой (SAM-116): 5 секунд без работы — суммарное CPU-время воркеров по
// GetThreadTimes ≤ 1% от wall time. Спин дольше нескольких микросекунд или сон
// без WaitOnAddress здесь сыплется (главный поток тоже в сумме, но он спит).
void ScenarioIdleCpu() {
  std::printf("[pool_stress] idle_cpu: 5s parked\n");
  Sleep(500); // дать воркерам запарковаться на WaitOnAddress
  auto all_threads_cpu_100ns = []() -> uint64_t {
    uint64_t sum = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE)
      return 0;
    const DWORD pid = GetCurrentProcessId();
    THREADENTRY32 te{};
    te.dwSize = sizeof(te);
    for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
      if (te.th32OwnerProcessID != pid)
        continue;
      HANDLE th = OpenThread(THREAD_QUERY_INFORMATION, FALSE, te.th32ThreadID);
      if (!th)
        continue; // поток умер между snapshot и open — пропускаем
      FILETIME c, e, k, u;
      if (GetThreadTimes(th, &c, &e, &k, &u)) {
        sum += ((static_cast<uint64_t>(k.dwHighDateTime) << 32) |
                k.dwLowDateTime) +
               ((static_cast<uint64_t>(u.dwHighDateTime) << 32) |
                u.dwLowDateTime);
      }
      CloseHandle(th);
    }
    CloseHandle(snap);
    return sum;
  };
  const uint64_t c0 = all_threads_cpu_100ns();
  const uint64_t t0 = NowMs();
  Sleep(5000);
  const uint64_t cpu100ns = all_threads_cpu_100ns() - c0;
  const uint64_t wall_ms = NowMs() - t0;
  std::printf("[pool_stress]   cpu=%.1fms wall=%llums\n",
              static_cast<double>(cpu100ns) / 10000.0,
              (unsigned long long)wall_ms);
  // 100нс-единицы: 1% от wall = wall_ms * 100.
  Check(cpu100ns <= wall_ms * 100u, "idle_cpu: parked pool burns CPU");
  std::printf("[pool_stress]   ok\n");
}

// 8. Shutdown-сторм (SAM-116): 100 прогонов RestartPool — чётные на полностью
// запаркованном пуле, нечётные посреди нагрузки (running — до конца, queued —
// abandon с терминальным state; Join2 после рестарта возвращается сразу).
void ScenarioShutdownStorm() {
  std::printf("[pool_stress] shutdown_storm: 100 rounds\n");
  for (int r = 0; r < 100; ++r) {
    if ((r & 1) == 0) {
      Sleep(50); // все воркеры — на WaitOnAddress
      const uint64_t t0 = NowMs();
      g_restart_pool();
      Check(NowMs() - t0 < 10000, "shutdown_storm: parked shutdown stuck");
    } else {
      std::vector<uint64_t> hs;
      hs.reserve(64);
      for (int i = 0; i < 64; ++i) {
        dota::JobsTaskDesc d = Task(&Sleep5ms, nullptr, 0x511603ULL);
        const uint64_t h = g_api->Jobs_Spawn(&d);
        Check(h != 0, "shutdown_storm: spawn failed");
        hs.push_back(h);
      }
      const uint64_t t0 = NowMs();
      g_restart_pool();
      Check(NowMs() - t0 < 30000, "shutdown_storm: loaded shutdown stuck");
      for (uint64_t h : hs)
        g_api->Jobs_Join2(h, 0); // abandon — терминален, возврата ждём нет
    }
    if (!g_set_workers_for_test(8))
      Fail("shutdown_storm: SetWorkerCountForTest(8) rejected after restart");
  }
  std::printf("[pool_stress]   ok\n");
}

// 5. Переполнение injector: воркеры на гейте, кольцо Default забито под cap —
// дальше Spawn обязан вернуть kInvalidJob без блокировки.
void ScenarioInjectorOverflow() {
  std::printf("[pool_stress] injector_overflow: rounds=%d\n", g_rounds);
  for (int r = 0; r < g_rounds; ++r) {
    constexpr uint64_t kOwner = 0x515705ULL;
    std::atomic<int> gate{0}, started{0}, done{0};
    GateCtx gctx{&gate, &started, &done, NowMs() + 30000};
    std::vector<uint64_t> gates;
    for (int w = 0; w < 8; ++w) {
      dota::JobsTaskDesc d = Task(&GateThunk, &gctx, kOwner);
      const uint64_t h = g_api->Jobs_Spawn(&d);
      Check(h != 0, "injector_overflow: gate spawn failed");
      gates.push_back(h);
    }
    Check(WaitEq(started, 8, 10000), "injector_overflow: gates not started");
    int rejected = 0;
    std::vector<uint64_t> hs;
    hs.reserve(4200);
    for (int i = 0; i < 4200; ++i) {
      dota::JobsTaskDesc d = Task(&EmptyThunk, nullptr, kOwner);
      const uint64_t h = g_api->Jobs_Spawn(&d);
      if (h == 0)
        ++rejected;
      else
        hs.push_back(h);
    }
    Check(rejected > 0, "injector_overflow: no admission refusal");
    gate.store(1, std::memory_order_release);
    for (uint64_t h : gates)
      g_api->Jobs_Join2(h, 0);
    for (uint64_t h : hs)
      g_api->Jobs_Join2(h, 0);
    Check(WaitEq(done, 8, 10000), "injector_overflow: gates not done");
    g_api->Jobs_CancelByOwner(kOwner);
  }
  std::printf("[pool_stress]   ok\n");
}

// 9. SAM-158: гонка push/pop/steal под точным учётом — 8 потоков одновременно
// гоняют Spawn/Join и ParallelForEx; итог — точные суммы (ни потерянных, ни
// двойных задач и индексов). Покрывает рост дека и кражи при переполнении.
// TSAN на MSVC нет — по построению только атомики + Join (owner-check в CI).
void ParRaceAddThunk(void *ctx, uint32_t idx) {
  static_cast<std::atomic<uint64_t> *>(ctx)->fetch_add(
      static_cast<uint64_t>(idx), std::memory_order_relaxed);
}

void ScenarioStealRace() {
  std::printf("[pool_stress] steal_race: threads=8 iters=20 par_n=20000\n");
  constexpr int kThreads = 8;
  constexpr int kIters = 20;
  constexpr uint32_t kParN = 20000;
  constexpr uint64_t kParSum =
      static_cast<uint64_t>(kParN) * static_cast<uint64_t>(kParN - 1) / 2;
  std::atomic<uint64_t> spawn_sum{0};
  std::atomic<uint64_t> par_sum{0};
  std::vector<std::thread> th;
  th.reserve(kThreads);
  for (int t = 0; t < kThreads; ++t) {
    th.emplace_back([t, &spawn_sum, &par_sum]() {
      CountCtx sctx{&spawn_sum};
      for (int i = 0; i < kIters; ++i) {
        dota::JobsTaskDesc d = Task(&CountThunk, &sctx, 0x515709ULL);
        const uint64_t h = g_api->Jobs_Spawn(&d);
        Check(h != 0, "steal_race: spawn failed");
        g_api->Jobs_Join2(h, 0);
        g_api->Jobs_ParallelForEx(kParN, &ParRaceAddThunk, &par_sum, 0);
      }
      (void)t;
    });
  }
  for (auto &t : th)
    t.join();
  Check(spawn_sum.load(std::memory_order_relaxed) ==
            static_cast<uint64_t>(kThreads * kIters),
        "steal_race: lost/duplicated spawn tasks");
  Check(par_sum.load(std::memory_order_relaxed) ==
            static_cast<uint64_t>(kThreads * kIters) * kParSum,
        "steal_race: lost/duplicated par indices");
  std::printf("[pool_stress]   ok spawn=%llu par_sum=%llu\n",
              static_cast<unsigned long long>(
                  spawn_sum.load(std::memory_order_relaxed)),
              static_cast<unsigned long long>(
                  par_sum.load(std::memory_order_relaxed)));
}

} // namespace

int main(int argc, char **argv) {
  const char *host_dll = nullptr;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--host-dll") == 0 && i + 1 < argc)
      host_dll = argv[++i];
    else if (std::strcmp(argv[i], "--rounds") == 0 && i + 1 < argc)
      g_rounds = std::atoi(argv[++i]);
  }
  if (!host_dll)
    Fail("missing --host-dll <path>");
  if (g_rounds < 1 || g_rounds > 100)
    Fail("--rounds must be 1..100");

  std::wstring wpath;
  {
    int n = MultiByteToWideChar(CP_UTF8, 0, host_dll, -1, nullptr, 0);
    wpath.resize(static_cast<size_t>(n));
    MultiByteToWideChar(CP_UTF8, 0, host_dll, -1, wpath.data(), n);
  }
  HMODULE mod = LoadLibraryW(wpath.c_str());
  if (!mod)
    Fail("LoadLibraryW(host-dll) failed");

  using GetApiFn = const dota::detail::CoreApiTable *(*)();
  auto get_api = reinterpret_cast<GetApiFn>(Bind(mod, "FentanylGetApiTable"));
  g_api = get_api();
  if (!g_api || g_api->version != dota::detail::kCurrentApiVersion ||
      g_api->pin != dota::detail::kApiPin)
    Fail("host CoreApiTable version/pin mismatch");
  dota::detail::InitCompatHost(g_api);
  dota::detail::InitControlledRuntimes(g_api);
  g_set_workers_for_test = reinterpret_cast<bool (*)(uint32_t)>(
      Bind(mod, "FentanylJobsSetWorkerCountForTest"));
  g_restart_pool =
      reinterpret_cast<void (*)()>(Bind(mod, "FentanylJobsRestartPool"));

  if (!g_set_workers_for_test(8))
    Fail("SetWorkerCountForTest(8) rejected (pool already started?)");

  ScenarioSpawnJoin8();
  ScenarioStealRace();
  ScenarioCancelUnderLoad();
  ScenarioScopeExitFullQueue();
  ScenarioStaleHandle();
  ScenarioInjectorOverflow();
  ScenarioLostWakeupBursts();
  ScenarioIdleCpu();
  ScenarioShutdownStorm();

  std::printf("[pool_stress] ALL STRESS PASSED rounds=%d\n", g_rounds);
  FreeLibrary(mod);
  return 0;
}
