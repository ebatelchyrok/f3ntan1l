// pool_bench.cpp — бенчмарк-харнесс HostJobSystem (SAM-111, §5 дизайна).
//
// Поднимает HostJobSystem напрямую через экспорты host DLL, без игры:
// сценарии Spawn (с воркера и с «игрового» потока), Join2, Jobs_ParallelForEx
// 300 элементов (лёгкое/тяжёлое тело × 1/4/8 воркеров), латентность пробуждения
// запаркованного пула (rdtsc submit → start) и счётчик new/delete на операцию.
//
// Использование (см. just bench-pool):
//   pool_bench --host-dll <path> --out bench/pool_baseline.json [--quick]
// Печатает таблицу в stdout и пишет JSON. Плагинный ABI не меняется:
// только CoreApiTable-вербы + FentanylJobsSetWorkerCountForTest/RestartPool.

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <winternl.h> // RTL_OSVERSIONINFOW для версии Windows в базовой линии
#endif
#ifndef _WIN32
#error "pool_bench is Windows-only: it drives fentanyl_host.dll."
#endif

#include "../host/src/pool_trace.hpp" // ReadTsc/калибровка (header-only)

#include <dota/detail/abi_autogen.hpp>
#include <dota/detail/runtime_bind.hpp>
#include <dota/jobs_abi.hpp>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include <new> // std::bad_alloc, std::nothrow_t
#include <string>
#include <vector>

// ---- Счётчик аллокаций: подмена operator new/delete в бенчмарк-бинаре ----
// Видит аллокации хоста, если host DLL делит CRT с бинарём (/MD, дефолт Buck);
// SAM-115: Spawn/Join2 обязаны показать 0 аллокаций на операцию (slab узлов,
// ожидание в узле, без waits_); ненулевое значение — регресс горячего пути.
static std::atomic<uint64_t> g_alloc_count{0};

void *operator new(std::size_t n) {
  g_alloc_count.fetch_add(1, std::memory_order_relaxed);
  if (void *p = std::malloc(n))
    return p;
  throw std::bad_alloc();
}
void operator delete(void *p) noexcept { std::free(p); }
void operator delete(void *p, std::size_t) noexcept { std::free(p); }
void *operator new[](std::size_t n) {
  g_alloc_count.fetch_add(1, std::memory_order_relaxed);
  if (void *p = std::malloc(n))
    return p;
  throw std::bad_alloc();
}
void operator delete[](void *p) noexcept { std::free(p); }
void operator delete[](void *p, std::size_t) noexcept { std::free(p); }
void *operator new(std::size_t n, const std::nothrow_t &) noexcept {
  g_alloc_count.fetch_add(1, std::memory_order_relaxed);
  return std::malloc(n);
}
void operator delete(void *p, const std::nothrow_t &) noexcept {
  std::free(p);
}
void *operator new[](std::size_t n, const std::nothrow_t &) noexcept {
  g_alloc_count.fetch_add(1, std::memory_order_relaxed);
  return std::malloc(n);
}
void operator delete[](void *p, const std::nothrow_t &) noexcept {
  std::free(p);
}

namespace {

const dota::detail::CoreApiTable *g_api = nullptr;
bool (*g_set_workers_for_test)(uint32_t) = nullptr;
void (*g_restart_pool)() = nullptr;
double g_ns_per_tick = 0.0;

[[noreturn]] void Fail(const char *msg) {
  std::fprintf(stderr, "[pool_bench ERROR] %s\n", msg);
  std::exit(1);
}

void *Bind(HMODULE mod, const char *name) {
  FARPROC p = GetProcAddress(mod, name);
  if (!p) {
    std::fprintf(stderr, "[pool_bench ERROR] missing export: %s\n", name);
    std::exit(1);
  }
  return reinterpret_cast<void *>(p);
}

inline uint64_t Tick() noexcept { return host::PoolTraceRing::ReadTsc(); }
inline double TicksToNs(uint64_t d) noexcept {
  return static_cast<double>(d) * g_ns_per_tick;
}

struct Stats {
  double median_ns = 0.0;
  double p99_ns = 0.0;
};

Stats Summarize(std::vector<uint64_t> &ticks) {
  Stats s{};
  if (ticks.empty())
    return s;
  std::sort(ticks.begin(), ticks.end());
  s.median_ns = TicksToNs(ticks[ticks.size() / 2]);
  s.p99_ns = TicksToNs(ticks[(ticks.size() * 99) / 100]);
  return s;
}

void EmptyThunk(void *) {}

struct WorkerLoopCtx {
  const dota::detail::CoreApiTable *api = nullptr;
  uint64_t *samples = nullptr; // тики на задачу (заполняет воркер)
  uint64_t n = 0;
  std::atomic<uint64_t> started{0}; // tsc старта первой задачи (wake-проба)
};

// Цикл spawn+join изнутри воркера (nested Join2 идёт путём helping).
void WorkerSpawnLoop(void *ctx) {
  auto *c = static_cast<WorkerLoopCtx *>(ctx);
  for (uint64_t i = 0; i < c->n; ++i) {
    dota::JobsTaskDesc d{};
    d.fn = &EmptyThunk;
    d.owner_token = 0xBE11C;
    const uint64_t t0 = Tick();
    const uint64_t h = c->api->Jobs_Spawn(&d);
    if (h == 0) {
      c->samples[i] = 0;
      continue;
    }
    c->api->Jobs_Join2(h, 0);
    c->samples[i] = Tick() - t0;
  }
}

void WakeProbeThunk(void *ctx) {
  auto *c = static_cast<WorkerLoopCtx *>(ctx);
  c->started.store(Tick(), std::memory_order_relaxed);
}

void LightBody(void *ctx, uint32_t idx) {
  static_cast<uint32_t *>(ctx)[idx] = idx * 3u + 1u;
}

void HeavyBody(void *ctx, uint32_t idx) {
  uint32_t x = idx + 0x9E3779B9u;
  for (int i = 0; i < 2000; ++i)
    x = x * 1664525u + 1013904223u; // ~2–5 мкс, не выкидывается (итог в out)
  static_cast<uint32_t *>(ctx)[idx] = x;
}

std::string CpuBrand() {
  int regs[4]{};
  char brand[49]{};
  __cpuid(regs, 0x80000000);
  if (static_cast<unsigned>(regs[0]) < 0x80000004u)
    return "unknown";
  for (int i = 0; i < 3; ++i) {
    __cpuid(regs, 0x80000002 + i);
    std::memcpy(brand + i * 16, regs, 16);
  }
  brand[48] = '\0';
  // Trim пробелов по краям.
  std::string s = brand;
  const size_t b = s.find_first_not_of(' ');
  const size_t e = s.find_last_not_of(" \0");
  return (b == std::string::npos) ? "unknown" : s.substr(b, e - b + 1);
}

std::string WindowsVersion() {
  using RtlGetVersionFn = LONG(WINAPI *)(PRTL_OSVERSIONINFOW);
  HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
  if (!ntdll)
    return "unknown";
  auto fn = reinterpret_cast<RtlGetVersionFn>(
      GetProcAddress(ntdll, "RtlGetVersion"));
  if (!fn)
    return "unknown";
  RTL_OSVERSIONINFOW v{};
  v.dwOSVersionInfoSize = sizeof(v);
  if (fn(&v) != 0)
    return "unknown";
  char buf[64]{};
  std::snprintf(buf, sizeof(buf), "%lu.%lu.%lu", v.dwMajorVersion,
                v.dwMinorVersion, v.dwBuildNumber);
  return buf;
}

} // namespace

int main(int argc, char **argv) {
  const char *host_dll = nullptr;
  const char *out_path = "bench/pool_baseline.json";
  const char *commit = "unknown";
  bool quick = false;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--host-dll") == 0 && i + 1 < argc)
      host_dll = argv[++i];
    else if (std::strcmp(argv[i], "--out") == 0 && i + 1 < argc)
      out_path = argv[++i];
    else if (std::strcmp(argv[i], "--commit") == 0 && i + 1 < argc)
      commit = argv[++i];
    else if (std::strcmp(argv[i], "--quick") == 0)
      quick = true;
  }
  if (!host_dll)
    Fail("missing --host-dll <path>");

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

  // Своя калибровка tsc→нс для перевода дельт в отчёте.
  host::CalibratePoolTsc();
  g_ns_per_tick = host::PoolTraceNsPerTick();
  if (g_ns_per_tick == 0.0)
    Fail("tsc calibration failed");

  const uint64_t kSpawnN = quick ? 20000u : 1000000u;
  const uint64_t kJoinN = quick ? 5000u : 200000u;
  const uint64_t kWakeN = quick ? 30u : 200u;

  if (!g_set_workers_for_test(8))
    Fail("SetWorkerCountForTest(8) rejected (pool already started?)");

  // --- Spawn с «игрового» потока: spawn+join пустой задачи, замер в круг ---
  std::vector<uint64_t> game_samples(static_cast<size_t>(kSpawnN));
  for (uint64_t i = 0; i < kSpawnN; ++i) {
    dota::JobsTaskDesc d{};
    d.fn = &EmptyThunk;
    d.owner_token = 0xBE11C;
    const uint64_t t0 = Tick();
    const uint64_t h = g_api->Jobs_Spawn(&d);
    if (h == 0)
      Fail("Jobs_Spawn returned 0 (game thread)");
    g_api->Jobs_Join2(h, 0);
    game_samples[static_cast<size_t>(i)] = Tick() - t0;
  }
  const Stats spawn_game = Summarize(game_samples);

  // --- Spawn с воркера: тот же цикл внутри задачи пула ---
  std::vector<uint64_t> worker_samples(static_cast<size_t>(kSpawnN));
  WorkerLoopCtx wctx{g_api, worker_samples.data(), kSpawnN};
  {
    dota::JobsTaskDesc d{};
    d.fn = &WorkerSpawnLoop;
    d.ctx = &wctx;
    d.owner_token = 0xBE11C;
    const uint64_t h = g_api->Jobs_Spawn(&d);
    if (h == 0)
      Fail("Jobs_Spawn(parent) returned 0");
    g_api->Jobs_Join2(h, 0);
  }
  const Stats spawn_worker = Summarize(worker_samples);

  // --- Join2 пары ---
  std::vector<uint64_t> join_samples(static_cast<size_t>(kJoinN));
  for (uint64_t i = 0; i < kJoinN; ++i) {
    dota::JobsTaskDesc d{};
    d.fn = &EmptyThunk;
    d.owner_token = 0xBE11C;
    const uint64_t a = g_api->Jobs_Spawn(&d);
    const uint64_t b = g_api->Jobs_Spawn(&d);
    if (a == 0 || b == 0 || a == b)
      Fail("Jobs_Spawn(pair) failed");
    const uint64_t t0 = Tick();
    g_api->Jobs_Join2(a, b);
    join_samples[static_cast<size_t>(i)] = Tick() - t0;
  }
  const Stats join2 = Summarize(join_samples);

  // --- Аллокации: счётчик new/delete на Spawn/Join2 (после прогрева выше) ---
  constexpr uint64_t kAllocN = 10000;
  g_alloc_count.store(0, std::memory_order_relaxed);
  for (uint64_t i = 0; i < kAllocN; ++i) {
    dota::JobsTaskDesc d{};
    d.fn = &EmptyThunk;
    d.owner_token = 0xBE11C;
    const uint64_t h = g_api->Jobs_Spawn(&d);
    if (h == 0)
      Fail("Jobs_Spawn(alloc probe) returned 0");
    g_api->Jobs_Join2(h, 0);
  }
  const double allocs_per_op =
      static_cast<double>(g_alloc_count.load(std::memory_order_relaxed)) /
      static_cast<double>(kAllocN);

  // --- Латентность пробуждения: submit в запаркованный пул → start ---
  Sleep(300); // дать воркерам запарковаться
  std::vector<uint64_t> wake_samples(static_cast<size_t>(kWakeN));
  WorkerLoopCtx wake_ctx{g_api, nullptr, 0};
  for (uint64_t i = 0; i < kWakeN; ++i) {
    wake_ctx.started.store(0, std::memory_order_relaxed);
    dota::JobsTaskDesc d{};
    d.fn = &WakeProbeThunk;
    d.ctx = &wake_ctx;
    d.owner_token = 0xBE11C;
    const uint64_t t_submit = Tick();
    const uint64_t h = g_api->Jobs_Spawn(&d);
    if (h == 0)
      Fail("Jobs_Spawn(wake probe) returned 0");
    g_api->Jobs_Join2(h, 0);
    const uint64_t t_start = wake_ctx.started.load(std::memory_order_relaxed);
    wake_samples[static_cast<size_t>(i)] =
        (t_start >= t_submit) ? (t_start - t_submit) : 0;
    Sleep(20); // перепарковка к следующей пробе
  }
  const Stats wake = Summarize(wake_samples);

  // --- ParallelForEx: 300 элементов, light/heavy × 1/4/8 воркеров ---
  struct ParCase {
    uint32_t workers = 0;
    double light_ns = 0.0, heavy_ns = 0.0, seq_light_ns = 0.0, seq_heavy_ns = 0.0;
  };
  std::vector<ParCase> par_cases;
  std::vector<uint32_t> slots(300);
  constexpr int kParRuns = 11;
  for (uint32_t w : {1u, 4u, 8u}) {
    g_restart_pool(); // покой: все задачи соединены выше
    if (!g_set_workers_for_test(w))
      Fail("SetWorkerCountForTest rejected");
    ParCase pc{};
    pc.workers = w;
    auto bench_body = [&](void (*fn)(void *, uint32_t), double &out,
                          double &seq_out) {
      std::vector<uint64_t> runs;
      runs.reserve(kParRuns);
      for (int r = 0; r < (quick ? 3 : kParRuns); ++r) {
        std::fill(slots.begin(), slots.end(), 0u);
        const uint64_t t0 = Tick();
        g_api->Jobs_ParallelForEx(300, fn, slots.data(), 0);
        runs.push_back(Tick() - t0);
      }
      std::nth_element(runs.begin(), runs.begin() + runs.size() / 2,
                       runs.end());
      out = TicksToNs(runs[runs.size() / 2]); // медиана
      // Последовательный бейзлайн тем же телом.
      std::fill(slots.begin(), slots.end(), 0u);
      const uint64_t s0 = Tick();
      for (uint32_t i = 0; i < 300; ++i)
        fn(slots.data(), i);
      seq_out = TicksToNs(Tick() - s0);
      // Проверка, что тело не выкинуто оптимизатором.
      uint64_t sum = 0;
      for (uint32_t v : slots)
        sum += v;
      if (sum == 0)
        Fail("ParallelFor body optimized out");
    };
    bench_body(&LightBody, pc.light_ns, pc.seq_light_ns);
    bench_body(&HeavyBody, pc.heavy_ns, pc.seq_heavy_ns);
    par_cases.push_back(pc);
  }

  // --- SAM-158: кривая ForEach по 1e6 элементов, 1→16 воркеров ---
  // Адаптивное деление (RunRange split-in-half при краже, пол — grain 64).
  // Пул держит кап 10 (SetWorkerCountForTest 1–10): точки 11–16 фиксируются в
  // JSON как skipped с причиной (расширение капа — задача волны B0-4).
  struct ScaleCase {
    uint32_t workers = 0;
    double median_ns = 0.0;
    double seq_ns = 0.0;
    bool skipped = false;
  };
  std::vector<ScaleCase> scale_cases;
  constexpr uint32_t kScaleN = 1000000;
  constexpr uint64_t kScaleSum =
      static_cast<uint64_t>(3) *
          (static_cast<uint64_t>(kScaleN) * static_cast<uint64_t>(kScaleN - 1) /
           2) +
      kScaleN; // LightBody: out[i] = i*3+1
  std::vector<uint32_t> big(static_cast<size_t>(kScaleN));
  const int kScaleRuns = quick ? 2 : 5;
  for (uint32_t w = 1; w <= 16; ++w) {
    ScaleCase sc{};
    sc.workers = w;
    g_restart_pool(); // покой: все задачи соединены выше
    if (!g_set_workers_for_test(w)) {
      sc.skipped = true; // кап пула 10: 11–16 недоступны в этой волне
      scale_cases.push_back(sc);
      continue;
    }
    std::vector<uint64_t> runs;
    runs.reserve(static_cast<size_t>(kScaleRuns));
    for (int r = 0; r < kScaleRuns; ++r) {
      std::fill(big.begin(), big.end(), 0u);
      const uint64_t t0 = Tick();
      g_api->Jobs_ParallelForEx(kScaleN, &LightBody, big.data(), 64);
      runs.push_back(Tick() - t0);
      uint64_t sum = 0;
      for (uint32_t v : big)
        sum += v;
      if (sum != kScaleSum)
        Fail("foreach_1e6: lost/duplicated indices");
    }
    std::nth_element(runs.begin(), runs.begin() + runs.size() / 2, runs.end());
    sc.median_ns = TicksToNs(runs[runs.size() / 2]);
    std::fill(big.begin(), big.end(), 0u);
    const uint64_t s0 = Tick();
    for (uint32_t i = 0; i < kScaleN; ++i)
      LightBody(big.data(), i);
    sc.seq_ns = TicksToNs(Tick() - s0);
    scale_cases.push_back(sc);
  }

  // --- Цена события Start (цель ≤ 20 нс вкл / ~0 выкл) полным путём ---
  // Полный путь события Start: проверка флага + номер процессора + запись.
  // Тот же header-only код, что вшит в хост, но скомпилирован в бенч-бинарь:
  // у host DLL своя inline-копия состояния (переключается через
  // FENTANYL_POOL_TRACE / host-side SetPoolTraceEnabled), поэтому здесь
  // меряется цена кода события, а не флага конкретной DLL. Усреднение за 1M.
  double trace_on_ns = 0.0, trace_off_ns = 0.0;
  {
    constexpr uint64_t kTraceN = 1000000;
    host::PoolTraceRing &ring = host::ThisThreadPoolTraceRing();
    host::SetPoolTraceEnabled(true);
    uint64_t t0 = Tick();
    for (uint64_t i = 0; i < kTraceN; ++i)
      host::RecordPoolTraceStart(0xBE11C, i);
    trace_on_ns = TicksToNs(Tick() - t0) / static_cast<double>(kTraceN);
    if (ring.Head() < kTraceN)
      Fail("trace ring lost events");
    host::SetPoolTraceEnabled(false);
    t0 = Tick();
    for (uint64_t i = 0; i < kTraceN; ++i)
      host::RecordPoolTrace(0, 0xBE11C, i, 1); // один флаг, без записи
    trace_off_ns = TicksToNs(Tick() - t0) / static_cast<double>(kTraceN);
    host::SetPoolTraceEnabled(true);
  }

  // --- Машина ---
  SYSTEM_INFO si{};
  GetSystemInfo(&si);
  const std::string cpu = CpuBrand();
  const std::string win = WindowsVersion();
  char when[32]{};
  {
    SYSTEMTIME st{};
    GetSystemTime(&st);
    std::snprintf(when, sizeof(when), "%04u-%02u-%02uT%02u:%02u:%02uZ",
                  st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute,
                  st.wSecond);
  }

  // --- Таблица в консоль ---
  std::printf("%-28s %10s %12s %12s\n", "scenario", "tasks", "median_ns",
              "p99_ns");
  std::printf("%-28s %10llu %12.1f %12.1f\n", "spawn_from_game_thread",
              (unsigned long long)kSpawnN, spawn_game.median_ns,
              spawn_game.p99_ns);
  std::printf("%-28s %10llu %12.1f %12.1f\n", "spawn_from_worker",
              (unsigned long long)kSpawnN, spawn_worker.median_ns,
              spawn_worker.p99_ns);
  std::printf("%-28s %10llu %12.1f %12.1f\n", "join2_pair",
              (unsigned long long)kJoinN, join2.median_ns, join2.p99_ns);
  std::printf("%-28s %10llu %12.1f %12.1f\n", "wake_parked_pool",
              (unsigned long long)kWakeN, wake.median_ns, wake.p99_ns);
  std::printf("%-28s %10llu %12.2f %12s\n", "allocs_per_spawn_join",
              (unsigned long long)kAllocN, allocs_per_op, "allocs/op");
  std::printf("%-28s %10u %12.2f %12s\n", "trace_record_enabled", 1000000u,
              trace_on_ns, "ns/ev");
  std::printf("%-28s %10u %12.2f %12s\n", "trace_record_disabled", 1000000u,
              trace_off_ns, "ns/ev");
  for (const ScaleCase &sc : scale_cases) {
    char name[48]{};
    std::snprintf(name, sizeof(name), "foreach_1e6_w%u", sc.workers);
    if (sc.skipped) {
      std::printf("%-28s %10s %12s %12s (skipped: pool-cap-10)\n", name, "-",
                  "-", "median");
      continue;
    }
    std::printf("%-28s %10u %12.1f %12s (seq %.1f, x%.2f)\n", name, kScaleN,
                sc.median_ns, "median", sc.seq_ns,
                sc.seq_ns / (sc.median_ns > 0 ? sc.median_ns : 1));
  }
  for (const ParCase &pc : par_cases) {
    char name[48]{};
    std::snprintf(name, sizeof(name), "parallel_for_ex_light_w%u",
                  pc.workers);
    std::printf("%-28s %10u %12.1f %12s (seq %.1f, x%.2f)\n", name, 300u,
                pc.light_ns, "median", pc.seq_light_ns,
                pc.seq_light_ns / (pc.light_ns > 0 ? pc.light_ns : 1));
    std::snprintf(name, sizeof(name), "parallel_for_ex_heavy_w%u",
                  pc.workers);
    std::printf("%-28s %10u %12.1f %12s (seq %.1f, x%.2f)\n", name, 300u,
                pc.heavy_ns, "median", pc.seq_heavy_ns,
                pc.seq_heavy_ns / (pc.heavy_ns > 0 ? pc.heavy_ns : 1));
  }

  // --- JSON-базовая линия ---
  FILE *f = nullptr;
  if (fopen_s(&f, out_path, "w") != 0 || !f)
    Fail("cannot open --out for writing");
  std::fprintf(f, "{\n  \"schema\": 1,\n  \"status\": \"baseline\",\n");
  std::fprintf(f, "  \"provenance\": {\n");
  std::fprintf(f, "    \"cpu\": \"%s\",\n    \"cores\": %lu,\n", cpu.c_str(),
               (unsigned long)si.dwNumberOfProcessors);
  std::fprintf(f, "    \"windows\": \"%s\",\n    \"commit\": \"%s\",\n",
               win.c_str(), commit);
  std::fprintf(f, "    \"when_utc\": \"%s\",\n", when);
  std::fprintf(f, "    \"tsc_hz\": %llu\n  },\n",
               (unsigned long long)host::PoolTraceGlobal()
                   .tsc_hz.load(std::memory_order_relaxed));
  std::fprintf(f, "  \"config\": {\n    \"trace_default_enabled\": %s,\n",
               host::kPoolTraceDefaultEnabled ? "true" : "false");
  std::fprintf(f, "    \"trace_event_bytes\": 32,\n");
  std::fprintf(
      f, "    \"trace_ring_capacity\": %llu\n  },\n",
      (unsigned long long)host::PoolTraceRing::kCapacity);
  std::fprintf(f, "  \"scenarios\": {\n");
  std::fprintf(f,
               "    \"spawn_from_game_thread\": {\"tasks\": %llu, "
               "\"median_ns\": %.1f, \"p99_ns\": %.1f},\n",
               (unsigned long long)kSpawnN, spawn_game.median_ns,
               spawn_game.p99_ns);
  std::fprintf(f,
               "    \"spawn_from_worker\": {\"tasks\": %llu, \"median_ns\": "
               "%.1f, \"p99_ns\": %.1f},\n",
               (unsigned long long)kSpawnN, spawn_worker.median_ns,
               spawn_worker.p99_ns);
  std::fprintf(f,
               "    \"join2_pair\": {\"tasks\": %llu, \"median_ns\": %.1f, "
               "\"p99_ns\": %.1f},\n",
               (unsigned long long)kJoinN, join2.median_ns, join2.p99_ns);
  std::fprintf(f,
               "    \"wake_parked_pool\": {\"tasks\": %llu, \"median_ns\": "
               "%.1f, \"p99_ns\": %.1f},\n",
               (unsigned long long)kWakeN, wake.median_ns, wake.p99_ns);
  std::fprintf(f, "    \"allocs_per_spawn_join\": %.3f,\n", allocs_per_op);
  std::fprintf(f,
               "    \"trace_record_cost_ns\": {\"enabled\": %.2f, "
               "\"disabled\": %.2f},\n",
               trace_on_ns, trace_off_ns);
  std::fprintf(f, "    \"foreach_1e6\": {\n");
  for (size_t i = 0; i < scale_cases.size(); ++i) {
    const ScaleCase &sc = scale_cases[i];
    if (sc.skipped) {
      std::fprintf(f, "      \"w%u\": {\"skipped\": \"pool-cap-10\"}%s\n",
                   sc.workers, (i + 1 < scale_cases.size()) ? "," : "");
    } else {
      std::fprintf(f,
                   "      \"w%u\": {\"median_ns\": %.1f, \"seq_ns\": %.1f}%s\n",
                   sc.workers, sc.median_ns, sc.seq_ns,
                   (i + 1 < scale_cases.size()) ? "," : "");
    }
  }
  std::fprintf(f, "    },\n");
  std::fprintf(f, "    \"parallel_for_ex_300\": {\n");
  for (size_t i = 0; i < par_cases.size(); ++i) {
    const ParCase &pc = par_cases[i];
    std::fprintf(f,
                 "      \"w%u\": {\"light_median_ns\": %.1f, "
                 "\"light_seq_ns\": %.1f, \"heavy_median_ns\": %.1f, "
                 "\"heavy_seq_ns\": %.1f}%s\n",
                 pc.workers, pc.light_ns, pc.seq_light_ns, pc.heavy_ns,
                 pc.seq_heavy_ns, (i + 1 < par_cases.size()) ? "," : "");
  }
  std::fprintf(f, "    }\n  }\n}\n");
  std::fclose(f);
  std::printf("[pool_bench] wrote %s\n", out_path);

  FreeLibrary(mod);
  return 0;
}
