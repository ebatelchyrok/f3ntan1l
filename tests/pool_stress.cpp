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

  if (!g_set_workers_for_test(8))
    Fail("SetWorkerCountForTest(8) rejected (pool already started?)");

  ScenarioSpawnJoin8();
  ScenarioCancelUnderLoad();
  ScenarioScopeExitFullQueue();
  ScenarioStaleHandle();
  ScenarioInjectorOverflow();

  std::printf("[pool_stress] ALL STRESS PASSED rounds=%d\n", g_rounds);
  FreeLibrary(mod);
  return 0;
}
