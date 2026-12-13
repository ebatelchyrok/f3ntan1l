// sdk_bench.cpp — микробенчмарки нулевой стоимости абстракций (SAM-100).
//
// UnitStream-запросы, fn:: контейнеры, корутины (co_await over Option/Result),
// strict-типы против «сырого» кода. Каждый сценарий: fn-вариант vs raw-вариант
// (ratio = fn_ns / raw_ns; 1.00 = нулевая стоимость). Плюс учёт аллокаций на
// горячем пути (глобальный new/delete + дельта квоты хоста) и размер эталонного
// COFF .obj (--obj). Без игры: сущности — фабрикованные Handle, предикаты не
// трогают вербы; куча fn:: — через квоту хоста (InitControlledRuntimes).
//
// Использование (см. just bench-sdk):
//   sdk_bench --host-dll <path> --obj <test_omni_plugin.obj> --out <json> [--quick]
// Печатает таблицу в stdout и пишет JSON. Плагинный ABI не меняется: только
// чтение CoreApiTable + Crt_GetQuotaUsedBytes.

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
#error "sdk_bench is Windows-only: it drives fentanyl_host.dll."
#endif

#include <dota/detail/abi_autogen.hpp>
#include <dota/detail/runtime_bind.hpp>
#include <dota/query.hpp>
#include <dota/units.hpp>
#include <fn/flat_map.hpp>
#include <fn/option.hpp>
#include <fn/result.hpp>
#include <fn/strbuf.hpp>
#include <fn/vec.hpp>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

// ---- Счётчик аллокаций CRT в бинаре бенчмарка (std-пути raw-вариантов) ----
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

namespace {

const dota::detail::CoreApiTable *g_api = nullptr;
bool g_quick = false;

// Приёмник против выкидывания тел оптимизатором.
static uint64_t g_sink = 0;

[[noreturn]] void Fail(const char *msg) {
  std::fprintf(stderr, "[sdk_bench ERROR] %s\n", msg);
  std::exit(1);
}

void *Bind(HMODULE mod, const char *name) {
  FARPROC p = GetProcAddress(mod, name);
  if (!p) {
    std::fprintf(stderr, "[sdk_bench ERROR] missing export: %s\n", name);
    std::exit(1);
  }
  return reinterpret_cast<void *>(p);
}

size_t QuotaUsed() noexcept {
  return (g_api && g_api->Crt_GetQuotaUsedBytes)
             ? g_api->Crt_GetQuotaUsedBytes()
             : 0;
}

using Clock = std::chrono::steady_clock;
inline double NsPerIter(Clock::duration d, uint64_t iters) noexcept {
  return static_cast<double>(
             std::chrono::duration_cast<std::chrono::nanoseconds>(d).count()) /
         static_cast<double>(iters ? iters : 1);
}

// Медиана из повторов замера; прогрев вне замера.
template <typename Fn> double MedianNs(Fn &&fn, uint64_t iters) {
  constexpr int kRuns = 11;
  const int runs = g_quick ? 3 : kRuns;
  fn(); // прогрев
  double samples[kRuns]{};
  for (int r = 0; r < runs; ++r)
    samples[r] = NsPerIter(fn(), iters);
  std::sort(samples, samples + runs);
  return samples[runs / 2];
}

// Фабрикованный юнит без игры: валидный Handle, вербы не вызываются.
inline dota::CNPC FakeUnit(uint32_t i) noexcept {
  const uint64_t raw =
      (static_cast<uint64_t>(0x1000 + i) << 32) | (0x100 + i);
  return dota::CNPC(dota::Handle{raw});
}

// --- Сценарии: каждый возвращает {fn_ns, raw_ns} за одну операцию ---

struct Times {
  double fn_ns = 0.0;
  double raw_ns = 0.0;
};

// UnitStream: Where по чётности id + подсчёт (64 юнита).
Times BenchUnitStreamFilter() {
  constexpr uint64_t kIters = 20000;
  auto fn = []() {
    auto t0 = Clock::now();
    uint64_t n = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      dota::UnitStream<dota::CNPC, 64> s;
      for (uint32_t i = 0; i < 64; ++i)
        s.Push(FakeUnit(i));
      s.Where([](const dota::CNPC &u) noexcept {
        return (u.Id().raw & 1u) == 0u;
      });
      n += s.Size();
    }
    g_sink += n;
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    uint64_t n = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      uint64_t ids[64]{};
      for (uint32_t i = 0; i < 64; ++i)
        ids[i] = FakeUnit(i).Id().raw;
      uint64_t kept[64]{};
      size_t m = 0;
      for (uint32_t i = 0; i < 64; ++i)
        if ((ids[i] & 1u) == 0u)
          kept[m++] = ids[i];
      n += m + kept[0];
    }
    g_sink += n;
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

// UnitStream: MinBy по индексу хэндла (64 юнита).
Times BenchUnitStreamMin() {
  constexpr uint64_t kIters = 20000;
  auto fn = []() {
    auto t0 = Clock::now();
    uint64_t n = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      dota::UnitStream<dota::CNPC, 64> s;
      for (uint32_t i = 0; i < 64; ++i)
        s.Push(FakeUnit(i));
      n += s.MinBy([](const dota::CNPC &u) noexcept {
              return static_cast<float>(u.Id().Index());
            })
               .Id()
               .raw;
    }
    g_sink += n;
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    uint64_t n = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      uint64_t ids[64]{};
      for (uint32_t i = 0; i < 64; ++i)
        ids[i] = FakeUnit(i).Id().raw;
      size_t best = 0;
      for (size_t i = 1; i < 64; ++i)
        if ((ids[i] & 0x7FFFu) < (ids[best] & 0x7FFFu))
          best = i;
      n += ids[best];
    }
    g_sink += n;
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

// fn::Vec<int,16>: 16 пушей внутри инлайна + сумма.
Times BenchVecInline() {
  constexpr uint64_t kIters = 50000;
  auto fn = []() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      fn::Vec<int, 16> v;
      for (int i = 0; i < 16; ++i)
        v.Push(i);
      for (uint32_t i = 0; i < 16; ++i)
        acc += v[i];
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      int buf[16]{};
      for (int i = 0; i < 16; ++i)
        buf[i] = i;
      for (int i = 0; i < 16; ++i)
        acc += buf[i];
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

// fn::Vec<int>: 256 пушей (куча через квоту) + сумма.
Times BenchVecHeap() {
  constexpr uint64_t kIters = 5000;
  auto fn = []() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      fn::Vec<int> v;
      for (int i = 0; i < 256; ++i)
        v.Push(i);
      for (uint32_t i = 0; i < 256; ++i)
        acc += v[i];
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      std::vector<int> v;
      v.reserve(256);
      for (int i = 0; i < 256; ++i)
        v.push_back(i);
      for (int x : v)
        acc += x;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

// fn::FlatMap<uint32_t,int>: 64 записи, поиск попаданий.
Times BenchFlatMapLookup() {
  constexpr uint64_t kIters = 20000;
  fn::FlatMap<uint32_t, int> m;
  for (uint32_t i = 0; i < 64; ++i)
    m.InsertOrAssign(i * 2u, static_cast<int>(i));
  uint32_t keys[64]{};
  for (uint32_t i = 0; i < 64; ++i)
    keys[i] = i;
  auto fn = [&]() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k)
      for (uint32_t i = 0; i < 64; ++i)
        if (const int *p = m.Find(keys[i]))
          acc += *p;
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = [&]() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k)
      for (uint32_t i = 0; i < 64; ++i)
        for (uint32_t j = 0; j < 64; ++j)
          if (keys[i] == j * 2u) {
            acc += static_cast<int>(j);
            break;
          }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters * 64), MedianNs(raw, kIters * 64)};
}

// fn::StrBuf: склейка "id=<int>;" x8.
Times BenchStrBuf() {
  constexpr uint64_t kIters = 20000;
  auto fn = []() {
    auto t0 = Clock::now();
    uint64_t n = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      fn::StrBuf<128> sb;
      for (uint64_t i = 0; i < 8; ++i) {
        sb.Append("id=");
        sb.AppendInt(static_cast<int64_t>(i));
        sb.Append(";");
      }
      n += sb.Size() + static_cast<uint64_t>(sb.CStr()[0]);
    }
    g_sink += n;
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    uint64_t n = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      char buf[128]{};
      size_t off = 0;
      for (uint64_t i = 0; i < 8; ++i) {
        int w = std::snprintf(buf + off, sizeof(buf) - off, "id=%llu;",
                              (unsigned long long)i);
        if (w > 0)
          off += static_cast<size_t>(w);
      }
      n += off + static_cast<uint64_t>(buf[0]);
    }
    g_sink += n;
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

// Корутина поверх fn::Option (та же форма, что Suite5 тестов).
fn::Option<int32_t> ZipCoro(fn::Option<int32_t> a, fn::Option<int32_t> b,
                             fn::Option<int32_t> c) noexcept {
  auto [x, y, z] = co_await fn::Zip(a, b, c);
  const int32_t t = co_await fn::Option<int32_t>(4);
  co_return x + y + z + t;
}

Times BenchCoroOption() {
  constexpr uint64_t kIters = 50000;
  auto fn = []() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k)
      acc += ZipCoro(fn::Option<int32_t>(1), fn::Option<int32_t>(2),
                     fn::Option<int32_t>(3))
                 .ValueOr(0);
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      // Ручная цепочка без корутины: те же проверки наличия.
      int32_t a = 1, b = 2, c = 3, t = 4;
      const bool ok = true;
      acc += ok ? (a + b + c + t) : 0;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

// Корутина поверх fn::Result (форма Suite5ResultCoro).
fn::Result<int32_t, int32_t> ResCoro(fn::Result<int32_t, int32_t> r) noexcept {
  const int32_t v = co_await r;
  co_return fn::Ok(v + 1);
}

Times BenchCoroResult() {
  constexpr uint64_t kIters = 50000;
  auto fn = []() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      auto r =
          ResCoro(fn::Result<int32_t, int32_t>::MakeOk(static_cast<int32_t>(k & 0xFF)));
      acc += r.IsOk() ? r.Value() : 0;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      const int32_t v = static_cast<int32_t>(k & 0xFF);
      acc += v + 1; // та же арифметика без оболочки
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

// Strict-типы: сумма Distance + Clamp против float.
Times BenchStrictDistance() {
  constexpr uint64_t kIters = 5000;
  constexpr int kN = 1024;
  auto fn = []() {
    auto t0 = Clock::now();
    float acc = 0.0f;
    for (uint64_t k = 0; k < kIters; ++k) {
      dota::Distance sum{0.0f};
      for (int i = 0; i < kN; ++i)
        sum += dota::Distance{static_cast<float>(i) * 0.5f};
      acc += sum.Clamp(dota::Distance{0.0f}, dota::Distance{1.0e9f}).units;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    float acc = 0.0f;
    for (uint64_t k = 0; k < kIters; ++k) {
      float sum = 0.0f;
      for (int i = 0; i < kN; ++i)
        sum += static_cast<float>(i) * 0.5f;
      if (sum < 0.0f)
        sum = 0.0f;
      else if (sum > 1.0e9f)
        sum = 1.0e9f;
      acc += sum;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

// Strict-типы: максимум Damage против float.
Times BenchStrictDamage() {
  constexpr uint64_t kIters = 5000;
  constexpr int kN = 1024;
  auto fn = []() {
    auto t0 = Clock::now();
    float acc = 0.0f;
    for (uint64_t k = 0; k < kIters; ++k) {
      dota::Damage best{0.0f};
      for (int i = 0; i < kN; ++i) {
        const dota::Damage d{static_cast<float>(i) * 1.5f};
        if (d > best)
          best = d;
      }
      acc += best.value;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = []() {
    auto t0 = Clock::now();
    float acc = 0.0f;
    for (uint64_t k = 0; k < kIters; ++k) {
      float best = 0.0f;
      for (int i = 0; i < kN; ++i) {
        const float d = static_cast<float>(i) * 1.5f;
        if (d > best)
          best = d;
      }
      acc += best;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

struct Scenario {
  const char *name = nullptr;
  uint64_t tasks = 0;
  bool zero_alloc = true; // горячий путь: квота хоста обязана не расти
  Times (*bench)() = nullptr;
};

} // namespace

int main(int argc, char **argv) {
  const char *host_dll = nullptr;
  const char *obj_path = nullptr;
  const char *out_path = "bench/sdk_current.json";
  const char *commit = "unknown";
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--host-dll") == 0 && i + 1 < argc)
      host_dll = argv[++i];
    else if (std::strcmp(argv[i], "--obj") == 0 && i + 1 < argc)
      obj_path = argv[++i];
    else if (std::strcmp(argv[i], "--out") == 0 && i + 1 < argc)
      out_path = argv[++i];
    else if (std::strcmp(argv[i], "--commit") == 0 && i + 1 < argc)
      commit = argv[++i];
    else if (std::strcmp(argv[i], "--quick") == 0)
      g_quick = true;
  }
  if (!host_dll)
    Fail("missing --host-dll <path>");

  std::wstring wpath;
  {
    const int n = MultiByteToWideChar(CP_UTF8, 0, host_dll, -1, nullptr, 0);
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

  const Scenario scenarios[] = {
      {"unitstream_filter", 64, true, &BenchUnitStreamFilter},
      {"unitstream_min", 64, true, &BenchUnitStreamMin},
      {"vec_inline16", 16, true, &BenchVecInline},
      {"vec_heap256", 256, false, &BenchVecHeap},
      {"flatmap_lookup64", 64, false, &BenchFlatMapLookup},
      {"strbuf_format8", 8, true, &BenchStrBuf},
      {"coro_option_zip3", 1, true, &BenchCoroOption},
      {"coro_result_map", 1, true, &BenchCoroResult},
      {"strict_distance_sum", 1024, true, &BenchStrictDistance},
      {"strict_damage_max", 1024, true, &BenchStrictDamage},
  };

  std::printf("%-20s %10s %12s %12s %8s %14s\n", "scenario", "tasks",
              "fn_ns", "raw_ns", "ratio", "quota_B/op");
  struct Row {
    Times t;
    double quota_per_op;
    double newdelete_per_op;
  };
  Row rows[sizeof(scenarios) / sizeof(scenarios[0])]{};
  for (size_t s = 0; s < sizeof(scenarios) / sizeof(scenarios[0]); ++s) {
    const size_t q0 = QuotaUsed();
    const uint64_t a0 = g_alloc_count.load(std::memory_order_relaxed);
    const Times t = scenarios[s].bench();
    const size_t q1 = QuotaUsed();
    const uint64_t a1 = g_alloc_count.load(std::memory_order_relaxed);
    rows[s].t = t;
    rows[s].quota_per_op =
        static_cast<double>(q1 >= q0 ? q1 - q0 : 0) /
        static_cast<double>(scenarios[s].tasks);
    rows[s].newdelete_per_op =
        static_cast<double>(a1 >= a0 ? a1 - a0 : 0) /
        static_cast<double>(scenarios[s].tasks);
    std::printf("%-20s %10llu %12.1f %12.1f %8.2f %14.2f\n",
                scenarios[s].name, (unsigned long long)scenarios[s].tasks,
                t.fn_ns, t.raw_ns,
                (t.raw_ns > 0.0 ? t.fn_ns / t.raw_ns : 0.0),
                rows[s].quota_per_op);
  }
  std::printf("sink=%llu\n", (unsigned long long)g_sink);

  // Размер эталонного COFF .obj (аудит символов — в just verify, здесь байты).
  uint64_t obj_bytes = 0;
  if (obj_path) {
    WIN32_FILE_ATTRIBUTE_DATA attr{};
    if (!GetFileAttributesExA(obj_path, GetFileExInfoStandard, &attr))
      Fail("cannot stat --obj");
    obj_bytes = (static_cast<uint64_t>(attr.nFileSizeHigh) << 32) |
                attr.nFileSizeLow;
    std::printf("obj=%s bytes=%llu\n", obj_path, (unsigned long long)obj_bytes);
  }

  SYSTEM_INFO si{};
  GetSystemInfo(&si);
  char when[32]{};
  {
    SYSTEMTIME st{};
    GetSystemTime(&st);
    std::snprintf(when, sizeof(when), "%04u-%02u-%02uT%02u:%02u:%02uZ",
                  st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute,
                  st.wSecond);
  }

  FILE *f = nullptr;
  if (fopen_s(&f, out_path, "w") != 0 || !f)
    Fail("cannot open --out for writing");
  std::fprintf(f, "{\n  \"schema\": 1,\n  \"status\": \"current\",\n");
  std::fprintf(f, "  \"provenance\": {\n");
  std::fprintf(f, "    \"cores\": %lu,\n", (unsigned long)si.dwNumberOfProcessors);
  std::fprintf(f, "    \"commit\": \"%s\",\n", commit);
  std::fprintf(f, "    \"when_utc\": \"%s\",\n", when);
  std::fprintf(f, "    \"quick\": %s\n  },\n", g_quick ? "true" : "false");
  std::fprintf(f, "  \"config\": {\n");
  std::fprintf(f, "    \"regression_threshold_pct\": 20\n  },\n");
  std::fprintf(f, "  \"scenarios\": {\n");
  for (size_t s = 0; s < sizeof(scenarios) / sizeof(scenarios[0]); ++s) {
    std::fprintf(f,
                 "    \"%s\": {\"tasks\": %llu, \"fn_ns\": %.2f, "
                 "\"raw_ns\": %.2f, \"zero_alloc\": %s, "
                 "\"quota_bytes_per_op\": %.3f, \"newdelete_per_op\": %.3f}%s\n",
                 scenarios[s].name, (unsigned long long)scenarios[s].tasks,
                 rows[s].t.fn_ns, rows[s].t.raw_ns,
                 scenarios[s].zero_alloc ? "true" : "false",
                 rows[s].quota_per_op, rows[s].newdelete_per_op,
                 s + 1 < sizeof(scenarios) / sizeof(scenarios[0]) ? "," : "");
  }
  std::fprintf(f, "  },\n");
  // Пути Windows с '\' невалидны в JSON — пишем с '/'.
  std::string obj_json;
  if (obj_path)
    for (const char *p = obj_path; *p; ++p)
      obj_json += (*p == '\\' ? '/' : *p);
  std::fprintf(f, "  \"obj\": {\"path\": \"%s\", \"bytes\": %llu},\n",
               obj_json.c_str(), (unsigned long long)obj_bytes);
  std::fprintf(f, "  \"sink\": %llu\n}\n", (unsigned long long)g_sink);
  std::fclose(f);
  std::printf("wrote %s\n", out_path);
  return 0;
}
