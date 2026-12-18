// sdk_bench.cpp — микробенчмарки нулевой стоимости абстракций (SAM-100).
//
// UnitStream-запросы, fn:: контейнеры, корутины (co_await over Option/Result),
// strict-типы против «сырого» кода. Каждый сценарий: fn-вариант vs raw-вариант
// (ratio = fn_ns / raw_ns; 1.00 = нулевая стоимость). Плюс учёт аллокаций на
// горячем пути fn-варианта: счётчик глобального new/delete и пик квоты хоста
// за одну партию (quota_bytes_per_op/newdelete_per_op — на одну задачу;
// raw-вариант в метрику не входит). Пик меряется при живых объектах, поэтому
// транзиентные alloc+free не маскируются под 0.0, в отличие от net-дельты.
// Плюс размер эталонного COFF .obj (--obj). Без игры: сущности —
// фабрикованные Handle, предикаты не трогают вербы; куча fn:: — через квоту
// хоста (InitControlledRuntimes).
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
#include <dota/map_index.hpp>
#include <dota/query.hpp>
#include <dota/units.hpp>
#include <fn/algo.hpp>
#include <fn/flat_map.hpp>
#include <fn/option.hpp>
#include <fn/result.hpp>
#include <fn/strbuf.hpp>
#include <fn/units.hpp>
#include <fn/vec.hpp>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <malloc.h>
#include <new>
#include <span>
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

// Полная замена: aligned-формы (иначе over-aligned типы молча уйдут в
// дефолтный аллокатор) и nothrow-формы (иначе вызовутся глобальные из CRT).
void *operator new(std::size_t n, std::align_val_t al) {
  g_alloc_count.fetch_add(1, std::memory_order_relaxed);
  if (void *p = _aligned_malloc(n, static_cast<size_t>(al)))
    return p;
  throw std::bad_alloc();
}
void operator delete(void *p, std::align_val_t) noexcept {
  _aligned_free(p);
}
void operator delete(void *p, std::size_t,
                     std::align_val_t) noexcept {
  _aligned_free(p);
}
void *operator new[](std::size_t n, std::align_val_t al) {
  g_alloc_count.fetch_add(1, std::memory_order_relaxed);
  if (void *p = _aligned_malloc(n, static_cast<size_t>(al)))
    return p;
  throw std::bad_alloc();
}
void operator delete[](void *p, std::align_val_t) noexcept {
  _aligned_free(p);
}
void operator delete[](void *p, std::size_t,
                       std::align_val_t) noexcept {
  _aligned_free(p);
}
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

// Аллокации одной fn-партии горячего пути (raw-вариант не входит).
struct AllocSample {
  uint64_t newdelete_count = 0; // вызовы глобального new/new[] за партию
  size_t quota_peak_bytes = 0;  // макс. живых байт квоты за партию
};

// Пик квоты при живых объектах: net-дельта q1-q0 после освобождения всего
// даёт 0.0 и маскирует транзиентные alloc+free каждой итерации. Хост не
// экспортирует пик/счётчик, поэтому семплируем сами, пока объекты партии
// живы, плюс точка после дестроя (остаток = утечка тоже попадает в пик).
// Остаточное ограничение: quota-транзиенты внутри одного выражения (кадр
// корутины при недоступном scratch — освобождается в FromCoro до возврата)
// до точки семплирования не доживают; кадры предпочитают scratch-арену,
// утечки ловит пост-дестрой семпл (пик > 0).
struct QuotaPeak {
  size_t base;
  size_t peak = 0;
  QuotaPeak() : base(QuotaUsed()) {}
  void Sample() noexcept {
    const size_t q = QuotaUsed();
    if (q >= base && q - base > peak)
      peak = q - base;
  }
};

inline AllocSample FinishProbe(QuotaPeak &qp, uint64_t a0) noexcept {
  qp.Sample(); // пост-дестрой: остаток-утечка тоже попадает в пик
  const uint64_t a1 = g_alloc_count.load(std::memory_order_relaxed);
  AllocSample s;
  s.newdelete_count = a1 >= a0 ? a1 - a0 : 0;
  s.quota_peak_bytes = qp.peak;
  return s;
}

inline uint64_t NewDeleteNow() noexcept {
  return g_alloc_count.load(std::memory_order_relaxed);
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
      // Тот же аллокатор, что у fn::Vec (квота хоста): ratio меряет
      // стоимость абстракции, а не разницу аллокаторов CRT/квота.
      int *buf = static_cast<int *>(
          g_api->Crt_QuotaAlloc(256 * sizeof(int), alignof(int)));
      if (!buf)
        Fail("vec_heap raw: Crt_QuotaAlloc failed");
      for (int i = 0; i < 256; ++i)
        buf[i] = i;
      for (int i = 0; i < 256; ++i)
        acc += buf[i];
      g_api->Crt_QuotaFree(buf, 256 * sizeof(int), alignof(int));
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
  // Тот же алгоритм, что у fn::FlatMap (тот же хеш + линейные пробы по
  // маске степени двойки, та же ёмкость 128 после 64 вставок): ratio меряет
  // стоимость абстракции, а не O(1) против O(n^2) линейного поиска.
  auto hash_key = [](uint32_t k) noexcept -> uint64_t {
    uint64_t x = k;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    return x ^ (x >> 27);
  };
  constexpr uint32_t kRawCap = 128;
  uint32_t rkeys[kRawCap]{};
  int rvals[kRawCap]{};
  uint8_t rstate[kRawCap]{}; // 0 = empty, 1 = filled
  for (uint32_t i = 0; i < 64; ++i) {
    const uint32_t k = i * 2u;
    uint32_t idx = static_cast<uint32_t>(hash_key(k)) & (kRawCap - 1u);
    while (rstate[idx] != 0u)
      idx = (idx + 1u) & (kRawCap - 1u);
    rkeys[idx] = k;
    rvals[idx] = static_cast<int>(i);
    rstate[idx] = 1u;
  }
  auto raw = [&]() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k)
      for (uint32_t i = 0; i < 64; ++i) {
        uint32_t idx =
            static_cast<uint32_t>(hash_key(keys[i])) & (kRawCap - 1u);
        while (rstate[idx] != 0u) {
          if (rkeys[idx] == keys[i]) {
            acc += rvals[idx];
            break;
          }
          idx = (idx + 1u) & (kRawCap - 1u);
        }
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
      // Та же работа, что fn-вариант, без разбора формата: ratio меряет
      // стоимость абстракции, а не цену snprintf.
      char buf[128]{};
      size_t off = 0;
      for (uint64_t i = 0; i < 8; ++i) {
        buf[off++] = 'i';
        buf[off++] = 'd';
        buf[off++] = '=';
        char rev[20]{};
        size_t nd = 0;
        uint64_t v = i;
        do {
          rev[nd++] = static_cast<char>('0' + (v % 10u));
          v /= 10u;
        } while (v != 0u);
        while (nd != 0u)
          buf[off++] = rev[--nd];
        buf[off++] = ';';
      }
      n += off + static_cast<uint64_t>(static_cast<unsigned char>(buf[0]));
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

// --- Пробы аллокаций: одна fn-партия, объекты живы в точке семпла ---
// Делитель per-op точный (tasks одной партии), а не tasks всего bench();
// raw-вариант в пробу не входит, поэтому метрика приписана fn-варианту.

AllocSample ProbeUnitStreamFilter() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    dota::UnitStream<dota::CNPC, 64> s;
    for (uint32_t i = 0; i < 64; ++i)
      s.Push(FakeUnit(i));
    s.Where([](const dota::CNPC &u) noexcept {
      return (u.Id().raw & 1u) == 0u;
    });
    qp.Sample();
    g_sink += s.Size();
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeUnitStreamMin() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    dota::UnitStream<dota::CNPC, 64> s;
    for (uint32_t i = 0; i < 64; ++i)
      s.Push(FakeUnit(i));
    const uint64_t id = s.MinBy([](const dota::CNPC &u) noexcept {
                            return static_cast<float>(u.Id().Index());
                          })
                            .Id()
                            .raw;
    qp.Sample();
    g_sink += id;
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeVecInline() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    fn::Vec<int, 16> v;
    for (int i = 0; i < 16; ++i)
      v.Push(i);
    qp.Sample();
    int64_t acc = 0;
    for (uint32_t i = 0; i < 16; ++i)
      acc += v[i];
    g_sink += static_cast<uint64_t>(acc);
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeVecHeap() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    fn::Vec<int> v;
    for (int i = 0; i < 256; ++i)
      v.Push(i);
    qp.Sample(); // буфер квоты жив: транзиент виден, а не 0.0
    int64_t acc = 0;
    for (uint32_t i = 0; i < 256; ++i)
      acc += v[i];
    g_sink += static_cast<uint64_t>(acc);
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeFlatMapLookup() {
  fn::FlatMap<uint32_t, int> m; // сетап вне пробы: горячий путь — только Find
  for (uint32_t i = 0; i < 64; ++i)
    m.InsertOrAssign(i * 2u, static_cast<int>(i));
  uint32_t keys[64]{};
  for (uint32_t i = 0; i < 64; ++i)
    keys[i] = i;
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    int64_t acc = 0;
    for (uint32_t i = 0; i < 64; ++i)
      if (const int *p = m.Find(keys[i]))
        acc += *p;
    qp.Sample();
    g_sink += static_cast<uint64_t>(acc);
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeStrBuf() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    fn::StrBuf<128> sb;
    for (uint64_t i = 0; i < 8; ++i) {
      sb.Append("id=");
      sb.AppendInt(static_cast<int64_t>(i));
      sb.Append(";");
    }
    qp.Sample();
    g_sink += sb.Size() + static_cast<uint64_t>(sb.CStr()[0]);
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeCoroOption() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    auto o = ZipCoro(fn::Option<int32_t>(1), fn::Option<int32_t>(2),
                     fn::Option<int32_t>(3));
    qp.Sample();
    g_sink += static_cast<uint64_t>(o.ValueOr(0));
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeCoroResult() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    auto r =
        ResCoro(fn::Result<int32_t, int32_t>::MakeOk(static_cast<int32_t>(0)));
    qp.Sample();
    g_sink += static_cast<uint64_t>(r.IsOk() ? r.Value() : 0);
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeStrictDistance() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    dota::Distance sum{0.0f};
    for (int i = 0; i < 1024; ++i)
      sum += dota::Distance{static_cast<float>(i) * 0.5f};
    qp.Sample();
    g_sink += static_cast<uint64_t>(
        sum.Clamp(dota::Distance{0.0f}, dota::Distance{1.0e9f}).units);
  }
  return FinishProbe(qp, a0);
}

// fn::Quantity нулевой цены (SAM-166): Speed * Duration + Distance
// против тех же операций над голыми float (ratio ~1.00).
Times BenchQuantitySpeedDist() {
  constexpr uint64_t kIters = 5000;
  constexpr int kN = 1024;
  auto fn = []() {
    auto t0 = Clock::now();
    float acc = 0.0f;
    for (uint64_t k = 0; k < kIters; ++k) {
      fn::Distance sum{0.0f};
      for (int i = 0; i < kN; ++i)
        sum += fn::Speed{static_cast<float>(i) * 0.5f} * fn::Duration{0.01f};
      acc += sum.Raw();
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
        sum += static_cast<float>(i) * 0.5f * 0.01f;
      acc += sum;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

AllocSample ProbeQuantitySpeedDist() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    fn::Distance sum{0.0f};
    for (int i = 0; i < 1024; ++i)
      sum += fn::Speed{static_cast<float>(i) * 0.5f} * fn::Duration{0.01f};
    qp.Sample();
    g_sink += static_cast<uint64_t>(sum.Raw());
  }
  return FinishProbe(qp, a0);
}

AllocSample ProbeStrictDamage() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    dota::Damage best{0.0f};
    for (int i = 0; i < 1024; ++i) {
      const dota::Damage d{static_cast<float>(i) * 1.5f};
      if (d > best)
        best = d;
    }
    qp.Sample();
    g_sink += static_cast<uint64_t>(best.value);
  }
  return FinishProbe(qp, a0);
}

// Eager fn::SumBy vs ручной цикл (SAM-184, приёмка «не хуже ручного цикла»:
// ratio виден в таблице, гейт — perf_gate по overhead_fn_over_raw сценария).
Times BenchAlgoSumBy() {
  constexpr uint64_t kIters = 20000;
  int data[64];
  for (int i = 0; i < 64; ++i) data[i] = i;
  auto fn = [&]() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k)
      acc += fn::SumBy(std::span<const int>(data),
                       [](const int &v) { return v; });
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = [&]() {
    auto t0 = Clock::now();
    int64_t acc = 0;
    for (uint64_t k = 0; k < kIters; ++k) {
      int s = 0;
      for (int v : data) s += v;
      acc += s;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

AllocSample ProbeAlgoSumBy() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    int data[64];
    for (int i = 0; i < 64; ++i) data[i] = i;
    const int s = fn::SumBy(std::span<const int>(data),
                            [](const int &v) { return v; });
    qp.Sample();
    g_sink += static_cast<uint64_t>(s);
  }
  return FinishProbe(qp, a0);
}

// O-19: запрос зоны (Contains + DistanceToBorder по 4 дискам и 4 полигонам
// + одно пересечение регионов) против той же попиксельной арифметики на
// голых float. Одна операция обязана укладываться в 1 мкс (приёмка
// SAM-227); ratio выше 1.00 честно включает лишнее пересечение на fn-стороне.
Times BenchZoneQuery() {
  constexpr uint64_t kIters = 20000;
  constexpr int kN = 8;
  dota::map::Region regs[kN]{};
  for (int i = 0; i < 4; ++i)
    regs[i] = dota::map::Region::FromDisc(dota::map::CircleZone{
        dota::Vec3{static_cast<float>(i) * 800.0f, 0.0f, 0.0f},
        dota::Distance{500.0f}});
  for (int i = 4; i < 8; ++i) {
    const float cx = static_cast<float>(i) * 800.0f;
    dota::map::PolyZone<8> p{};
    p.Push(dota::Vec3{cx - 300.0f, -300.0f, 0.0f});
    p.Push(dota::Vec3{cx + 300.0f, -300.0f, 0.0f});
    p.Push(dota::Vec3{cx + 300.0f, 300.0f, 0.0f});
    p.Push(dota::Vec3{cx - 300.0f, 300.0f, 0.0f});
    regs[i] = dota::map::Region::FromPoly(p);
  }
  auto fn = [&]() {
    auto t0 = Clock::now();
    float acc = 0.0f;
    for (uint64_t k = 0; k < kIters; ++k) {
      const dota::Vec3 q{static_cast<float>(k % 6400), 100.0f, 0.0f};
      for (int i = 0; i < kN; ++i) {
        if (regs[i].Contains(q))
          acc += 1.0f;
        acc += regs[i].DistanceToBorder(q).units;
      }
      // Disc 0 and square 4 stay apart here: the overlap query itself.
      if (regs[0].Intersects(regs[4]))
        acc += 1.0f;
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  auto raw = [&]() {
    auto t0 = Clock::now();
    float acc = 0.0f;
    for (uint64_t k = 0; k < kIters; ++k) {
      const float qx = static_cast<float>(k % 6400);
      const float qy = 100.0f;
      for (int i = 0; i < 4; ++i) {
        const float dx = qx - static_cast<float>(i) * 800.0f;
        const float d = sqrtf(dx * dx + qy * qy);
        if (d <= 500.0f)
          acc += 1.0f;
        acc += d >= 500.0f ? d - 500.0f : 500.0f - d;
      }
      for (int i = 4; i < 8; ++i) {
        const float cx = static_cast<float>(i) * 800.0f;
        if (qx >= cx - 300.0f && qx <= cx + 300.0f && qy >= -300.0f &&
            qy <= 300.0f)
          acc += 1.0f;
        // Same math as PolyZone::DistanceToBorder on the square above:
        // inside measures the nearest edge gap, outside the edge/corner gap.
        const float dl = qx - (cx - 300.0f);
        const float dr = (cx + 300.0f) - qx;
        const float db = qy - (-300.0f);
        const float dt = 300.0f - qy;
        float dd = 0.0f;
        if (dl >= 0.0f && dr >= 0.0f && db >= 0.0f && dt >= 0.0f) {
          dd = dl;
          if (dr < dd)
            dd = dr;
          if (db < dd)
            dd = db;
          if (dt < dd)
            dd = dt;
        } else {
          const float ex = dl < 0.0f ? -dl : (dr < 0.0f ? -dr : 0.0f);
          const float ey = db < 0.0f ? -db : (dt < 0.0f ? -dt : 0.0f);
          dd = sqrtf(ex * ex + ey * ey);
        }
        acc += dd;
      }
    }
    g_sink += static_cast<uint64_t>(acc);
    return Clock::now() - t0;
  };
  return {MedianNs(fn, kIters), MedianNs(raw, kIters)};
}

AllocSample ProbeZoneQuery() {
  QuotaPeak qp;
  const uint64_t a0 = NewDeleteNow();
  {
    const dota::map::Region r = dota::map::Region::FromDisc(
        dota::map::CircleZone{dota::Vec3{800.0f, 0.0f, 0.0f},
                              dota::Distance{500.0f}});
    const dota::Vec3 q{100.0f, 100.0f, 0.0f};
    qp.Sample();
    g_sink += static_cast<uint64_t>(r.Contains(q) ? 1u : 0u);
    g_sink += static_cast<uint64_t>(r.DistanceToBorder(q).units);
  }
  return FinishProbe(qp, a0);
}

struct Scenario {
  const char *name = nullptr;
  uint64_t tasks = 0;
  bool zero_alloc = true; // горячий путь fn: пик квоты и new/delete — 0
  Times (*bench)() = nullptr;
  AllocSample (*probe)() = nullptr;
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
    if (n <= 0) {
      char msg[160]{};
      std::snprintf(msg, sizeof(msg),
                    "MultiByteToWideChar sizing failed (GetLastError=%lu)",
                    static_cast<unsigned long>(GetLastError()));
      Fail(msg);
    }
    wpath.resize(static_cast<size_t>(n));
    if (MultiByteToWideChar(CP_UTF8, 0, host_dll, -1, wpath.data(), n) <= 0) {
      char msg[160]{};
      std::snprintf(msg, sizeof(msg),
                    "MultiByteToWideChar convert failed (GetLastError=%lu)",
                    static_cast<unsigned long>(GetLastError()));
      Fail(msg);
    }
  }
  HMODULE mod = LoadLibraryW(wpath.c_str());
  if (!mod) {
    char msg[160]{};
    std::snprintf(msg, sizeof(msg),
                  "LoadLibraryW(host-dll) failed (GetLastError=%lu)",
                  static_cast<unsigned long>(GetLastError()));
    Fail(msg);
  }

  using GetApiFn = const dota::detail::CoreApiTable *(*)();
  auto get_api = reinterpret_cast<GetApiFn>(Bind(mod, "FentanylGetApiTable"));
  g_api = get_api();
  if (!g_api || g_api->version != dota::detail::kCurrentApiVersion ||
      g_api->pin != dota::detail::kApiPin)
    Fail("host CoreApiTable version/pin mismatch");
  dota::detail::InitCompatHost(g_api);
  dota::detail::InitControlledRuntimes(g_api);

  const Scenario scenarios[] = {
      {"unitstream_filter", 64, true, &BenchUnitStreamFilter,
       &ProbeUnitStreamFilter},
      {"unitstream_min", 64, true, &BenchUnitStreamMin, &ProbeUnitStreamMin},
      {"vec_inline16", 16, true, &BenchVecInline, &ProbeVecInline},
      {"vec_heap256", 256, false, &BenchVecHeap, &ProbeVecHeap},
      {"flatmap_lookup64", 64, false, &BenchFlatMapLookup,
       &ProbeFlatMapLookup},
      {"strbuf_format8", 8, true, &BenchStrBuf, &ProbeStrBuf},
      {"coro_option_zip3", 1, true, &BenchCoroOption, &ProbeCoroOption},
      {"coro_result_map", 1, true, &BenchCoroResult, &ProbeCoroResult},
      {"strict_distance_sum", 1024, true, &BenchStrictDistance,
       &ProbeStrictDistance},
      {"strict_damage_max", 1024, true, &BenchStrictDamage,
       &ProbeStrictDamage},
      {"quantity_speed_dist", 1024, true, &BenchQuantitySpeedDist,
       &ProbeQuantitySpeedDist},
      {"algo_sumby", 64, true, &BenchAlgoSumBy, &ProbeAlgoSumBy},
      {"zone_query", 8, true, &BenchZoneQuery, &ProbeZoneQuery},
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
    const Times t = scenarios[s].bench();
    // Проба — одна fn-партия: делитель точный (tasks партии), транзиенты
    // видны через пик при живых объектах, raw-вариант не входит.
    const AllocSample al = scenarios[s].probe();
    rows[s].t = t;
    rows[s].quota_per_op =
        static_cast<double>(al.quota_peak_bytes) /
        static_cast<double>(scenarios[s].tasks ? scenarios[s].tasks : 1);
    rows[s].newdelete_per_op =
        static_cast<double>(al.newdelete_count) /
        static_cast<double>(scenarios[s].tasks ? scenarios[s].tasks : 1);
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
  const errno_t open_err = fopen_s(&f, out_path, "w");
  if (open_err != 0 || !f) {
    char msg[300]{};
    std::snprintf(msg, sizeof(msg),
                  "cannot open --out '%s' for writing (errno=%d)", out_path,
                  static_cast<int>(open_err));
    Fail(msg);
  }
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
  FreeLibrary(mod);
  return 0;
}
