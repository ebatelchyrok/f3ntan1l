// query_bench.cpp — бенчмарк-харнесс SAM-124 (§2.11 дизайна, приёмка R12).
//
// InRadius по 300 юнитам, один FilterSpec на всех путях: скаляр (SDK),
// SSE2 (SDK dota::simd::FilterRows), верб хоста (AVX2 при /arch:AVX2-сборке
// snapshot_filter.cpp + cpuid, иначе SSE2-ядро хоста) и сетка (SDK-фолбэк
// SnapshotFilterRows поверх SpatialGrid). Цель — ≤ 2 мкс на вызов или
// честная таблица с отставанием. Все пути обязаны вернуть те же строки,
// что скаляр, иначе Fail.
//
// Использование (см. just bench-query):
//   query_bench --host-dll <path> --out bench/query_baseline.json [--quick]
// Печатает таблицу в stdout и пишет JSON. Плагинный ABI не меняется.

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
#error "query_bench is Windows-only: it drives fentanyl_host.dll."
#endif

#include <dota/detail/abi_autogen.hpp>
#include <dota/detail/runtime_bind.hpp>
#include <dota/q.hpp>
#include <dota/simd_soa.hpp>
#include <dota/snapshot.hpp>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

[[noreturn]] void Fail(const char *msg) {
  std::fprintf(stderr, "[query_bench ERROR] %s\n", msg);
  std::exit(1);
}

void *Bind(HMODULE mod, const char *name) {
  FARPROC p = GetProcAddress(mod, name);
  if (!p) {
    std::fprintf(stderr, "[query_bench ERROR] missing export: %s\n", name);
    std::exit(1);
  }
  return reinterpret_cast<void *>(p);
}

// Детерминированный PRNG (xorshift64*): та же сцена на каждом прогоне.
struct Rng {
  uint64_t s = 0x9E3779B97F4A7C15ULL;
  uint64_t Next() noexcept {
    s ^= s << 13;
    s ^= s >> 7;
    s ^= s << 17;
    return s;
  }
  float NextFloat(float lo, float hi) noexcept {
    const double u =
        static_cast<double>(Next() >> 11) * (1.0 / 9007199254740992.0);
    return static_cast<float>(lo + u * (hi - lo));
  }
};

struct Stats {
  double median_us = 0.0;
  double p99_us = 0.0;
};

Stats Summarize(std::vector<double> &us) {
  Stats s{};
  if (us.empty())
    return s;
  std::sort(us.begin(), us.end());
  s.median_us = us[us.size() / 2];
  s.p99_us = us[(us.size() * 99) / 100];
  return s;
}

using Clock = std::chrono::steady_clock;

} // namespace

int main(int argc, char **argv) {
  const char *host_dll = nullptr;
  const char *out_path = "bench/query_baseline.json";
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
  const dota::detail::CoreApiTable *api = get_api();
  if (!api || api->version != dota::detail::kCurrentApiVersion ||
      api->pin != dota::detail::kApiPin)
    Fail("host CoreApiTable version/pin mismatch");
  dota::detail::InitCompatHost(api);
  dota::detail::InitControlledRuntimes(api);

  // --- Сцена: 300 юнитов на несколько ячеек 512, команды/флаги вперемешку.
  constexpr size_t kN = 300;
  Rng rng;
  std::vector<dota::Handle> handles(kN);
  std::vector<dota::Vec3> positions(kN);
  std::vector<uint8_t> teams(kN);
  std::vector<uint32_t> flags(kN);
  const uint8_t kTeams[] = {0, 2, 3, 4, 2, 3};
  for (size_t i = 0; i < kN; ++i) {
    handles[i].raw = (rng.Next() % 10 == 0) ? 0u : (0x1000u + i);
    positions[i] = dota::Vec3{rng.NextFloat(-1000.0f, 1000.0f),
                              rng.NextFloat(-1000.0f, 1000.0f), 0.0f};
    teams[i] = kTeams[rng.Next() % 6];
    uint32_t fl = dota::SoAEntityView::kFlagAlive;
    if (rng.Next() % 8 == 0)
      fl |= dota::SoAEntityView::kFlagDormant;
    if (rng.Next() % 9 == 0)
      fl |= dota::SoAEntityView::kFlagIllusion;
    if (rng.Next() % 2 == 0)
      fl |= dota::SoAEntityView::kFlagHero;
    if (rng.Next() % 12 == 0)
      fl &= ~dota::SoAEntityView::kFlagAlive;
    flags[i] = fl;
  }
  dota::SoAEntityView view{};
  view.handles = handles.data();
  view.positions = positions.data();
  view.teams = teams.data();
  view.flags = flags.data();
  view.count = kN;

  dota::FilterSpec spec{};
  spec.has_radius = true;
  spec.center_x = 100.0f;
  spec.center_y = -50.0f;
  spec.radius = 900.0f;
  spec.required_flags = dota::SoAEntityView::kFlagAlive;
  spec.forbidden_flags = dota::SoAEntityView::kFlagDormant |
                         dota::SoAEntityView::kFlagIllusion;

  // heads/next живут до конца main: грид хранит их как span'ы.
  const auto grid_bounds = dota::SpatialGrid::Measure(view);
  std::vector<uint32_t> grid_heads(grid_bounds.cells), grid_next(kN);
  dota::SpatialGrid grid;
  if (!grid.Build(view, std::span<uint32_t>(grid_heads),
                  std::span<uint32_t>(grid_next)))
    Fail("grid Build failed");

  std::vector<uint32_t> out_scalar(kN), out_sse2(kN), out_verb(kN),
      out_grid(kN);
  std::vector<uint32_t> tmp(kN);

  // Эталон: все пути сравниваются с ним бит-в-бит (включая порядок).
  const size_t n_scalar = dota::simd::FilterRowsScalar(
      view, spec, out_scalar.data(), out_scalar.size());
  auto check_same = [&](const char *name, const uint32_t *rows, size_t n) {
    if (n != n_scalar ||
        std::memcmp(rows, out_scalar.data(), n * sizeof(uint32_t)) != 0)
      Fail(name);
  };

  // SAM-197: the fused q::Query engine over the same synthetic view vs a
  // manual column loop with the same predicate (acceptance V3-1: a fused
  // query is no slower than the manual loop). Live<CHero> wraps the synthetic
  // handles without verbs; the lane predicate (Hp < 400) fuses into the pass,
  // so both sides read the same lanes once.
  std::vector<float> healths(kN), max_healths(kN, 1000.0f), manas(kN, 500.0f);
  for (size_t i = 0; i < kN; ++i)
    healths[i] = rng.NextFloat(50.0f, 1000.0f);
  view.healths = healths.data();
  view.max_healths = max_healths.data();
  view.manas = manas.data();

  auto q_fused_once = [&]() -> size_t {
    auto q = dota::q::Query<dota::Live<dota::CHero>, 512>::FromView(
        view, spec, dota::q::Kind::Any, nullptr, dota::Branch{}, false);
    q.Where(dota::q::Hp() < 400.0f);
    return q.Count();
  };
  auto q_manual_once = [&]() -> size_t {
    const size_t n = dota::simd::FilterRowsScalar(view, spec, tmp.data(),
                                                 tmp.size());
    size_t m = 0;
    for (size_t k = 0; k < n; ++k) {
      const uint32_t row = tmp[k];
      if (!view.handles[row].IsValid())
        continue;
      if (view.healths[row] < 400.0f)
        ++m;
    }
    return m;
  };
  if (q_fused_once() != q_manual_once())
    Fail("q::Query fused != manual column loop");

  const size_t n_sse2 =
      dota::simd::FilterRows(view, spec, out_sse2.data(), out_sse2.size());
  check_same("FilterRows != FilterRowsScalar", out_sse2.data(), n_sse2);

  bool have_verb = (api->Snapshot_FilterUnits != nullptr);
  size_t n_verb = 0;
  if (have_verb) {
    n_verb = api->Snapshot_FilterUnits(&view, &spec, out_verb.data(),
                                       out_verb.size());
    check_same("Snapshot_FilterUnits != FilterRowsScalar", out_verb.data(),
               n_verb);
  }

  // Сетка: настоящий фолбэк SnapshotFilterRows — верб недоступен, пока
  // g_Api обнулён (однопоточно, восстанавливается сразу после замера).
  size_t n_grid = 0;
  {
    const dota::detail::CoreApiTable *saved = dota::detail::g_Api;
    dota::detail::g_Api = nullptr;
    n_grid = dota::simd::SnapshotFilterRows(view, spec, out_grid.data(),
                                            out_grid.size(), &grid);
    dota::detail::g_Api = saved;
  }
  check_same("grid SnapshotFilterRows != FilterRowsScalar", out_grid.data(),
             n_grid);

  const int kReps = quick ? 200 : 2000;
  constexpr int kWarmup = 100;
  uint64_t sink = 0; // анти-оптимизатор: контрольная сумма выводится ниже
  auto bench = [&](auto &&fn) {
    for (int i = 0; i < kWarmup; ++i)
      sink += fn();
    std::vector<double> us;
    us.reserve(static_cast<size_t>(kReps));
    for (int i = 0; i < kReps; ++i) {
      const auto t0 = Clock::now();
      sink += fn();
      const auto t1 = Clock::now();
      us.push_back(
          std::chrono::duration<double, std::micro>(t1 - t0).count());
    }
    if (sink == 0xFFFFFFFFFFFFFFFFULL)
      std::printf("[query_bench] unreachable sink\n");
    return Summarize(us);
  };

  const Stats st_scalar = bench([&] {
    return dota::simd::FilterRowsScalar(view, spec, tmp.data(), tmp.size());
  });
  const Stats st_sse2 = bench([&] {
    return dota::simd::FilterRows(view, spec, tmp.data(), tmp.size());
  });
  Stats st_verb{};
  if (have_verb) {
    st_verb = bench([&] {
      return api->Snapshot_FilterUnits(&view, &spec, tmp.data(), tmp.size());
    });
  }
  Stats st_grid{};
  {
    const dota::detail::CoreApiTable *saved = dota::detail::g_Api;
    dota::detail::g_Api = nullptr;
    st_grid = bench([&] {
      return dota::simd::SnapshotFilterRows(view, spec, tmp.data(),
                                            tmp.size(), &grid);
    });
    dota::detail::g_Api = saved;
  }
  const Stats st_q_fused = bench([&] { return q_fused_once(); });
  const Stats st_q_manual = bench([&] { return q_manual_once(); });
  const size_t n_q = q_fused_once();

  // --- Таблица в консоль ---
  std::printf("%-12s %8s %12s %12s %10s\n", "path", "rows", "median_us",
              "p99_us", "vs_scalar");
  auto row = [&](const char *name, size_t n, const Stats &s, double base) {
    std::printf("%-12s %8zu %12.3f %12.3f %10.2fx\n", name, n, s.median_us,
                s.p99_us,
                (s.median_us > 0 && base > 0) ? base / s.median_us : 0.0);
  };
  row("scalar", n_scalar, st_scalar, st_scalar.median_us);
  row("sse2", n_sse2, st_sse2, st_scalar.median_us);
  if (have_verb)
    row("verb", n_verb, st_verb, st_scalar.median_us);
  else
    std::printf("%-12s %8s %12s %12s %10s\n", "verb", "-", "-", "-", "absent");
  row("grid", n_grid, st_grid, st_scalar.median_us);
  row("q_fused", n_q, st_q_fused, st_q_manual.median_us);
  row("q_manual", n_q, st_q_manual, st_q_manual.median_us);
  std::printf("[query_bench] sink=%llu\n", (unsigned long long)sink);
  std::printf("[query_bench] fused-vs-manual: %s (%.3fus vs %.3fus)\n",
              st_q_fused.median_us <= st_q_manual.median_us ? "PASS" : "MISS",
              st_q_fused.median_us, st_q_manual.median_us);

  // --- Вердикт: лучший fused-путь против цели 2 мкс ---
  constexpr double kTargetUs = 2.0;
  double best = st_sse2.median_us;
  const char *best_name = "sse2";
  if (have_verb && st_verb.median_us < best) {
    best = st_verb.median_us;
    best_name = "verb";
  }
  if (st_grid.median_us < best) {
    best = st_grid.median_us;
    best_name = "grid";
  }
  const bool pass = best <= kTargetUs;
  std::printf("[query_bench] target<=%.1fus: %s (best %s %.3fus)%s\n",
              kTargetUs, pass ? "PASS" : "MISS", best_name, best,
              pass ? ""
                   : " — см. bench/query_baseline.json (машина/радиус/сцена)");

  // --- JSON-базовая линия (поле scenarios обязательно для just-рецепта) ---
  FILE *f = nullptr;
  if (fopen_s(&f, out_path, "w") != 0 || !f)
    Fail("cannot open --out for writing");
  std::fprintf(f, "{\n  \"schema\": 1,\n  \"status\": \"baseline\",\n");
  std::fprintf(f, "  \"config\": {\n    \"units\": %zu,\n", kN);
  std::fprintf(f,
               "    \"radius\": %.1f,\n    \"target_us\": %.1f,\n    \"reps\": "
               "%d,\n",
               spec.radius, kTargetUs, kReps);
  std::fprintf(f,
               "    \"verdict\": \"%s\",\n    \"best_path\": \"%s\",\n    "
               "\"commit\": \"%s\"\n  },\n",
               pass ? "pass" : "miss", best_name, commit);
  std::fprintf(f, "  \"scenarios\": {\n");
  std::fprintf(f,
               "    \"scalar\": {\"rows\": %zu, \"median_us\": %.3f, "
               "\"p99_us\": %.3f},\n",
               n_scalar, st_scalar.median_us, st_scalar.p99_us);
  std::fprintf(f,
               "    \"sse2\": {\"rows\": %zu, \"median_us\": %.3f, "
               "\"p99_us\": %.3f},\n",
               n_sse2, st_sse2.median_us, st_sse2.p99_us);
  if (have_verb)
    std::fprintf(f,
                 "    \"verb\": {\"rows\": %zu, \"median_us\": %.3f, "
                 "\"p99_us\": %.3f},\n",
                 n_verb, st_verb.median_us, st_verb.p99_us);
  else
    std::fprintf(f, "    \"verb\": null,\n");
  std::fprintf(f,
               "    \"grid\": {\"rows\": %zu, \"median_us\": %.3f, "
               "\"p99_us\": %.3f},\n",
               n_grid, st_grid.median_us, st_grid.p99_us);
  std::fprintf(f,
               "    \"q_fused\": {\"rows\": %zu, \"median_us\": %.3f, "
               "\"p99_us\": %.3f},\n",
               n_q, st_q_fused.median_us, st_q_fused.p99_us);
  std::fprintf(f,
               "    \"q_manual\": {\"rows\": %zu, \"median_us\": %.3f, "
               "\"p99_us\": %.3f}\n",
               n_q, st_q_manual.median_us, st_q_manual.p99_us);
  std::fprintf(f, "  },\n");
  std::fprintf(f, "  \"fused_vs_manual\": \"%s\"\n}\n",
               st_q_fused.median_us <= st_q_manual.median_us ? "pass" : "miss");
  std::fclose(f);
  std::printf("[query_bench] wrote %s\n", out_path);

  FreeLibrary(mod);
  return 0;
}
