#pragma once

// fn::bench — микробенчмарки плагина без макросов (SAM-188, план v3 F-19).
// Прогрев, повторы до стабильной оценки, медиана и разброс; вывод — JSON
// схемы bench/sdk_current.json (schema 1), который сверяет шлюз R-20.
// Часы инжектируются (SetClockForTests) — тесты детерминированы без игры.
//
// Тело обязано выполнять работу с наблюдаемым эффектом, иначе оптимизатор
// выкинет замер и медиана будет 0: это честный 0, а не пропуск.

#include "fn/crt.hpp"
#include "fn/detail/json_writer.hpp"
#include "fn/strbuf.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace fn::bench {

// Тело обязано вызываться от uint64_t и ничего не возвращать. Форма
// requires-выражения (а не invoke_result_t напрямую): для невызываемого F
// ограничение просто ложно и RunOne отвечает одной подсказкой [SAM188-E04],
// а не каскадом подстановки.
template <typename F>
concept BenchBody = requires(const F& f, uint64_t i) {
  { f(i) } -> std::same_as<void>;
};

using BodyFn = void (*)(uint64_t iters);

struct Case {
  std::string_view name{};
  uint32_t tasks = 0;
  bool zero_alloc = false;
  BodyFn run = nullptr;
};

struct Options {
  uint64_t warmup_iters = 1000;
  uint64_t measure_iters = 10000;
  uint32_t max_repeats = 32;
  double stability_pct = 1.0;
};

struct Result {
  double median_ns = 0.0;
  double spread_pct = 0.0;
  uint64_t iters = 0;
  bool clock_valid = false;
};

// What: часы замера в наносекундах (тесты или CrtApi::NanoTime).
// Low-level: указатель на функцию без состояния, ни во что не lowers.
// Cost: один вызов на границу замера.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — один вызов на границу замера.
// Source: —
// Since: —
using ClockFn = double (*)() noexcept; // наносекунды, монотонные

namespace detail {
inline ClockFn g_clock = nullptr;
} // namespace detail

// What: подмена часов детерминированным источником для тестов.
// Low-level: чтение/запись указателя, ни во что не lowers.
// Cost: один указатель; ноль в замере.
// Thread: вызывать до замеров, не во время.
// Unit: —
// Thread level: Any
// Phase: —
// Price: один указатель; ноль в замере.
// Source: —
// Since: —
inline void SetClockForTests(ClockFn c) noexcept { detail::g_clock = c; }

// What: текущее время в наносекундах (часы теста, CrtApi::NanoTime, иначе 0).
// Low-level: CrtApi::NanoTime * 1e9 без аллокаций.
// Cost: один вызов верба.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — один вызов верба.
// Source: —
// Since: —
inline double NowNs() noexcept {
  if (detail::g_clock != nullptr)
    return detail::g_clock();
  const ::fn::CrtApi* crt = ::fn::detail::LoadCrt();
  if (crt != nullptr && crt->NanoTime != nullptr)
    return crt->NanoTime() * 1e9;
  return 0.0;
}

// What: известен ли источник времени (часы теста или верб хоста).
// Low-level: чтение указателя/таблицы, ни во что не lowers.
// Cost: ноль в замере.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль в замере.
// Source: —
// Since: —
inline bool HasClock() noexcept {
  if (detail::g_clock != nullptr)
    return true;
  const ::fn::CrtApi* crt = ::fn::detail::LoadCrt();
  return crt != nullptr && crt->NanoTime != nullptr;
}

namespace detail {
// What: медиана выборки (копия сортируется вставками, без <algorithm>).
// Low-level: чистое чтение/запись стека, ни во что не lowers.
// Cost: O(n^2), n <= 32.
// Thread: any.
inline double MedianOf(double* vals, uint32_t n) noexcept {
  for (uint32_t i = 1; i < n; ++i) {
    const double k = vals[i];
    uint32_t j = i;
    while (j > 0 && vals[j - 1] > k) {
      vals[j] = vals[j - 1];
      --j;
    }
    vals[j] = k;
  }
  if (n % 2u == 1u)
    return vals[n / 2u];
  return (vals[n / 2u - 1u] + vals[n / 2u]) * 0.5;
}
} // namespace detail

// What: прогрев + повторы тела до стабильной медианы нс/итерация.
// Low-level: часы NowNs, тело вызывается напрямую, без аллокаций.
// Cost: warmup + до max_repeats замеров.
// Thread: вызывающий поток замера.
template <typename F>
Result RunOne(std::string_view name, const F& body,
              const Options& o = Options{}) {
  static_assert(BenchBody<F>,
                "[SAM188-E04] fn::bench::RunOne требует тело вида "
                "void(uint64_t iters) без возвращаемого значения (лямбда "
                "или функция): тело с другим итогом замера не имеет.");
  (void)name;
  Result r{};
  r.clock_valid = HasClock();
  body(o.warmup_iters);
  double samples[32]{};
  uint32_t n = 0;
  const uint32_t cap = o.max_repeats < 32u ? o.max_repeats : 32u;
  while (n < cap) {
    const double t0 = NowNs();
    body(o.measure_iters);
    const double t1 = NowNs();
    samples[n++] =
        o.measure_iters == 0u ? 0.0 : (t1 - t0) / static_cast<double>(o.measure_iters);
    if (n >= 5u) {
      double lo = samples[n - 1u], hi = samples[n - 1u];
      for (uint32_t i = n - 5u; i < n; ++i) {
        if (samples[i] < lo)
          lo = samples[i];
        if (samples[i] > hi)
          hi = samples[i];
      }
      if (hi <= 0.0 || (hi - lo) <= hi * (o.stability_pct / 100.0))
        break;
    }
  }
  r.iters = o.measure_iters;
  if (n == 0u)
    return r;
  double sorted[32]{};
  for (uint32_t i = 0; i < n; ++i)
    sorted[i] = samples[i];
  r.median_ns = detail::MedianOf(sorted, n);
  if (r.median_ns > 0.0) {
    const double p10 = sorted[n / 10u];
    const double p90 = sorted[(n * 9u) / 10u];
    r.spread_pct = (p90 - p10) / r.median_ns * 100.0;
  }
  return r;
}

struct Entry {
  std::string_view name{};
  uint32_t tasks = 0;
  double fn_ns = 0.0;
  double raw_ns = 0.0;
  bool zero_alloc = false;
};

// What: отчёт в JSON схемы шлюза (schema 1, как bench/sdk_current.json).
// Low-level: только Append-вызовы JsonWriter, без аллокаций и файлов.
// Cost: O(число сценариев).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(число сценариев).
// Source: —
// Since: —
template <size_t N>
void WriteGatewayJson(StrBuf<N>& sb, std::span<const Entry> entries,
                      double regression_threshold_pct = 20.0) {
  JsonWriter<StrBuf<N>> w{sb};
  w.beginObject();
  w.key("schema");
  w.value(int32_t{1});
  w.key("status");
  w.value(std::string_view{"current"});
  w.key("provenance");
  w.beginObject();
  w.key("note");
  w.value(std::string_view{"fn::bench"});
  w.endObject();
  w.key("config");
  w.beginObject();
  w.key("regression_threshold_pct");
  w.value(regression_threshold_pct, 0);
  w.endObject();
  w.key("scenarios");
  w.beginObject();
  for (const Entry& e : entries) {
    w.key(e.name);
    w.beginObject();
    w.key("tasks");
    w.value(e.tasks);
    w.key("fn_ns");
    w.value(e.fn_ns, 3);
    w.key("raw_ns");
    w.value(e.raw_ns, 3);
    w.key("zero_alloc");
    w.value(e.zero_alloc);
    w.key("quota_bytes_per_op");
    w.value(0.0, 3);
    w.key("newdelete_per_op");
    w.value(0.0, 3);
    w.endObject();
  }
  w.endObject();
  w.key("obj");
  w.beginObject();
  w.key("path");
  w.value(std::string_view{""});
  w.key("bytes");
  w.value(int32_t{0});
  w.endObject();
  w.key("sink");
  w.value(int32_t{0});
  w.endObject();
}

// What: регрессия ли текущий замер против базового (сигнал CI, R-20).
// Low-level: чистая арифметика, ни во что не lowers.
// Cost: ноль.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr bool IsRegression(double base_ns, double cur_ns,
                            double threshold_pct) noexcept {
  if (!(base_ns > 0.0))
    return false;
  if (!(cur_ns >= 0.0))
    return false;
  return (cur_ns - base_ns) / base_ns * 100.0 > threshold_pct;
}

} // namespace fn::bench
