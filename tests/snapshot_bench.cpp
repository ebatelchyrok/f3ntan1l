// snapshot_bench.cpp — бенчмарк-харнесс SAM-157 (план v3 R-05 шаг 1).
//
// Каноническая сцена «полный матч» (bench/snapshot_match.json, генератор
// tests/snapshot_match_scene.hpp): 10 героев, 3 иллюзии на героя, пик крипов,
// поздняя игра. Замеряет: байты по колонкам, число колонок, время полной
// перестройки (Tick + Snapshot + грид), долю изменившихся ячеек за тик,
// таблицу кусков 4/8/16 КБ (память и время копирования при записи).
//
// Использование (см. just bench-snapshot):
//   snapshot_bench --host-dll <path> --out bench/snapshot_current.json [--config bench/snapshot_match.json] [--quick]
// Печатает профиль (строка на колонку + итоги) в stdout и пишет JSON с
// версией формата (schema 1) для шлюза производительности В0-8.
// SAM-173: накладные расходы тиков изменений колонок (UpdateColumnTicks
// поверх пары A/B, медиана/p99) — секция change_ticks того же JSON.
// Плагинный ABI не меняется: только чтение CoreApiTable + FentanylMock*.
//
// Детерминизм: сцена полностью выводится из сида (fn::Pcg32 + целочисленные
// формулы); бенч собирает сцену дважды и сверяет байты — identical bytes
// обязательны (FAIL иначе), время — медиана/p99, машинно-зависимо.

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
#error "snapshot_bench is Windows-only: it drives fentanyl_host.dll."
#endif

#include <dota/columns.hpp>
#include <dota/detail/abi_autogen.hpp>
#include <dota/detail/runtime_bind.hpp>
#include <dota/dota.hpp>
#include <dota/profiler.hpp>
#include <dota/snapshot.hpp>

#include "snapshot_match_scene.hpp"

// SAM-162: POD структур статистики COW-кольца общие с хостом (тот же
// заголовок, что включает хост; кольцо опрашивается тестовым экспортом).
#include "../host/src/snapshot_ring.hpp"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <span>
#include <string>
#include <vector>

namespace {

[[noreturn]] void Fail(const char *msg) {
  std::fprintf(stderr, "[snapshot_bench ERROR] %s\n", msg);
  std::exit(1);
}

void *Bind(HMODULE mod, const char *name) {
  FARPROC p = GetProcAddress(mod, name);
  if (!p) {
    std::fprintf(stderr, "[snapshot_bench ERROR] missing export: %s\n", name);
    std::exit(1);
  }
  return reinterpret_cast<void *>(p);
}

// Крошечный сканер JSON-конфига: ищет "key" и читает целое после ':'.
// Неизвестные/отсутствующие ключи оставляют значения cfg по умолчанию.
uint64_t ScanU64(const std::string &text, const char *key, uint64_t fallback) {
  std::string pat = std::string("\"") + key + "\"";
  const size_t at = text.find(pat);
  if (at == std::string::npos)
    return fallback;
  const size_t colon = text.find(':', at + pat.size());
  if (colon == std::string::npos)
    return fallback;
  return std::strtoull(text.c_str() + colon + 1, nullptr, 10);
}

bool ScanBool(const std::string &text, const char *key, bool fallback) {
  std::string pat = std::string("\"") + key + "\"";
  const size_t at = text.find(pat);
  if (at == std::string::npos)
    return fallback;
  const size_t colon = text.find(':', at + pat.size());
  if (colon == std::string::npos)
    return fallback;
  const char *v = text.c_str() + colon + 1;
  while (*v == ' ' || *v == '\t' || *v == '\n' || *v == '\r')
    ++v;
  return std::strncmp(v, "true", 4) == 0;
}

double ScanDouble(const std::string &text, const char *key, double fallback) {
  std::string pat = std::string("\"") + key + "\"";
  const size_t at = text.find(pat);
  if (at == std::string::npos)
    return fallback;
  const size_t colon = text.find(':', at + pat.size());
  if (colon == std::string::npos)
    return fallback;
  return std::strtod(text.c_str() + colon + 1, nullptr);
}

// Читает JSON-массив чисел после ключа: "key": [a, b, ...]. Пишет до cap
// чисел, возвращает сколько прочитано. Хватает для drift_xy (2) и
// chunk_sizes (3); полный JSON-парсер ради двух массивов не нужен.
size_t ScanNumArray(const std::string &text, const char *key, double *out,
                    size_t cap) {
  std::string pat = std::string("\"") + key + "\"";
  const size_t at = text.find(pat);
  if (at == std::string::npos || !out || cap == 0)
    return 0;
  const size_t colon = text.find(':', at + pat.size());
  if (colon == std::string::npos)
    return 0;
  const size_t open = text.find('[', colon + 1);
  if (open == std::string::npos)
    return 0;
  size_t w = 0;
  const char *p = text.c_str() + open + 1;
  while (w < cap) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r' || *p == ',')
      ++p;
    if (*p == ']' || *p == '\0')
      break;
    char *end = nullptr;
    const double v = std::strtod(p, &end);
    if (end == p)
      break;
    out[w++] = v;
    p = end;
  }
  return w;
}

// Ожидаемые цифры из блока "expected" bench/snapshot_match.json (канон).
// Каждое поле опционально: отсутствие ключа = kMissing (не сверяется).
// Правка канона без обновления сцены/кода роняет бенч, а не молча дрейфует.
struct Expected {
  static constexpr uint64_t kMissing = ~0ULL;
  uint64_t rows = kMissing;
  uint64_t bytes_per_row = kMissing;
  uint64_t bytes_columns = kMissing;
  uint64_t grid_cells = kMissing;
  uint64_t bytes_grid = kMissing;
  uint64_t bytes_total = kMissing;
  uint64_t changed_cells_tick_b = kMissing;
  uint64_t total_cells = kMissing;
  // SAM-173: объём работы тиков изменений (ячейки * 4 Б) — детерминирован
  // сидом сцены, ловит регресс накладных расходов; время — только в JSON
  // (машинно-зависимо, см. политику выше).
  uint64_t tick_bytes = kMissing;
  // SAM-162: кольцо В0-2 на тике B (поколоночные куски 4 КБ): грязные ровно
  // positions и healths — 2 куска, 8192 Б COW, общих 5 из 7.
  uint64_t ring_shared_chunks_tick_b = kMissing;
  uint64_t ring_total_chunks = kMissing;
  uint64_t ring_cow_dirty_bytes_tick_b = kMissing;
  uint64_t ring_head_bytes = kMissing;
};

struct BenchConfig {
  snapshot_match::Config scene;
  Expected expected{};
  bool has_expected = false;
};

BenchConfig LoadConfig(const char *path) {
  BenchConfig bc;
  snapshot_match::Config &cfg = bc.scene;
  if (!path || !*path)
    return bc;
  FILE *f = nullptr;
  if (fopen_s(&f, path, "rb") != 0 || !f)
    return bc;  // нет файла — канонические значения из заголовка
  std::string text;
  char buf[1024];
  size_t n = 0;
  while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0)
    text.append(buf, n);
  std::fclose(f);
  cfg.seed = ScanU64(text, "seed", cfg.seed);
  cfg.heroes = static_cast<uint32_t>(ScanU64(text, "heroes", cfg.heroes));
  cfg.illusions_per_hero = static_cast<uint32_t>(
      ScanU64(text, "illusions_per_hero", cfg.illusions_per_hero));
  cfg.lane_creeps =
      static_cast<uint32_t>(ScanU64(text, "lane_creeps", cfg.lane_creeps));
  cfg.neutrals =
      static_cast<uint32_t>(ScanU64(text, "neutrals", cfg.neutrals));
  cfg.towers = static_cast<uint32_t>(ScanU64(text, "towers", cfg.towers));
  cfg.couriers =
      static_cast<uint32_t>(ScanU64(text, "couriers", cfg.couriers));
  cfg.tracking_projectiles = static_cast<uint32_t>(
      ScanU64(text, "tracking_projectiles", cfg.tracking_projectiles));
  // Канон называет ключ damaged_creep_rows (блок mutate_per_tick); старое
  // имя mutate_creeps — только фолбэк для ручных конфигов.
  uint64_t dc = ScanU64(text, "damaged_creep_rows", Expected::kMissing);
  if (dc == Expected::kMissing)
    dc = ScanU64(text, "mutate_creeps", cfg.mutate_creeps);
  cfg.mutate_creeps = static_cast<uint32_t>(dc);
  cfg.drifting_hero_rows = static_cast<uint32_t>(
      ScanU64(text, "drifting_hero_rows", cfg.drifting_hero_rows));
  cfg.hp_damage =
      static_cast<float>(ScanDouble(text, "hp_damage", cfg.hp_damage));
  double drift[2] = {cfg.drift_dx, cfg.drift_dy};
  if (ScanNumArray(text, "drift_xy", drift, 2) == 2) {
    cfg.drift_dx = static_cast<float>(drift[0]);
    cfg.drift_dy = static_cast<float>(drift[1]);
  }
  double chunks[3] = {static_cast<double>(cfg.chunk_sizes[0]),
                       static_cast<double>(cfg.chunk_sizes[1]),
                       static_cast<double>(cfg.chunk_sizes[2])};
  if (ScanNumArray(text, "chunk_sizes", chunks, 3) == 3) {
    cfg.chunk_sizes[0] = static_cast<size_t>(chunks[0]);
    cfg.chunk_sizes[1] = static_cast<size_t>(chunks[1]);
    cfg.chunk_sizes[2] = static_cast<size_t>(chunks[2]);
  }
  cfg.late_game = ScanBool(text, "late_game", cfg.late_game);
  const size_t exp_at = text.find("\"expected\"");
  if (exp_at != std::string::npos) {
    const std::string tail = text.substr(exp_at);
    bc.has_expected = true;
    bc.expected.rows = ScanU64(tail, "rows", Expected::kMissing);
    bc.expected.bytes_per_row =
        ScanU64(tail, "bytes_per_row", Expected::kMissing);
    bc.expected.bytes_columns =
        ScanU64(tail, "bytes_columns", Expected::kMissing);
    bc.expected.grid_cells =
        ScanU64(tail, "grid_cells", Expected::kMissing);
    bc.expected.bytes_grid =
        ScanU64(tail, "bytes_grid", Expected::kMissing);
    bc.expected.bytes_total =
        ScanU64(tail, "bytes_total", Expected::kMissing);
    bc.expected.changed_cells_tick_b =
        ScanU64(tail, "changed_cells_tick_b", Expected::kMissing);
    bc.expected.total_cells =
        ScanU64(tail, "total_cells", Expected::kMissing);
    bc.expected.tick_bytes =
        ScanU64(tail, "tick_bytes", Expected::kMissing);
    bc.expected.ring_shared_chunks_tick_b = ScanU64(
        tail, "ring_shared_chunks_tick_b", Expected::kMissing);
    bc.expected.ring_total_chunks =
        ScanU64(tail, "ring_total_chunks", Expected::kMissing);
    bc.expected.ring_cow_dirty_bytes_tick_b = ScanU64(
        tail, "ring_cow_dirty_bytes_tick_b", Expected::kMissing);
    bc.expected.ring_head_bytes =
        ScanU64(tail, "ring_head_bytes", Expected::kMissing);
  }
  return bc;
}

void CheckExpected(const char *name, uint64_t got, uint64_t want) {
  if (want == Expected::kMissing)
    return;
  if (got != want) {
    std::fprintf(stderr,
                 "[snapshot_bench ERROR] expected.%s mismatch: got %llu, "
                 "want %llu (bench/snapshot_match.json)\n",
                 name, (unsigned long long)got, (unsigned long long)want);
    std::exit(1);
  }
}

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

// Хост-биндинги поверх прямых экспортов (та же поверхность, что HostBindings
// в fentanyl_sdk_tests.cpp, но без тестовой обвязки).
struct Host {
  const dota::detail::CoreApiTable *api = nullptr;
  void (*tick)(uint32_t, float) = nullptr;
  void (*mock_reset)() = nullptr;
  void (*mock_set_time)(float, float, int32_t, bool) = nullptr;
  uint64_t (*mock_spawn)(const dota::HeroInfo *, const char *, const char *,
                         bool) = nullptr;
  void (*mock_update)(uint64_t, const dota::HeroInfo *) = nullptr;
  void (*mock_add_proj)(const dota::TrackingProjectileAbi *) = nullptr;
  void (*snapshot_stats)(host::SnapshotRingStatsData *) = nullptr;
};

struct BuiltScene {
  std::vector<dota::HeroInfo> infos;
  std::vector<uint64_t> handles;
};

// Строит сцену из конфига через MockWorld. Возвращает дескрипторы (для
// мутации тика B) и хэндлы (для снарядов и MockUpdateUnit).
BuiltScene BuildScene(const Host &h, const snapshot_match::Config &cfg,
                      uint32_t tick_no) {
  BuiltScene sc;
  const size_t rows = snapshot_match::Rows(cfg);
  sc.infos.resize(rows);
  const size_t built =
      snapshot_match::BuildFullMatchInfos(sc.infos.data(), rows, cfg);
  if (built != rows)
    Fail("scene builder wrote fewer rows than Rows(cfg)");
  sc.handles.reserve(rows);
  h.mock_reset();
  h.mock_set_time(1800.0f, 1770.0f,
                  static_cast<int32_t>(dota::Enum::GameState::GameInProgress),
                  true);
  for (size_t i = 0; i < rows; ++i) {
    const char *uname = "", *cname = "";
    snapshot_match::UnitNames(sc.infos[i].kind, uname, cname);
    sc.handles.push_back(
        h.mock_spawn(&sc.infos[i], uname, cname, i == 0));
  }
  for (uint32_t p = 0; p < cfg.tracking_projectiles; ++p) {
    const size_t src = (static_cast<size_t>(p) * 7u) % rows;
    const size_t dst = (static_cast<size_t>(p) * 13u + 5u) % rows;
    dota::TrackingProjectileAbi pr{};
    pr.source = dota::Handle{sc.handles[src]};
    pr.target = dota::Handle{sc.handles[dst]};
    pr.pos = sc.infos[src].pos;
    pr.target_pos = sc.infos[dst].pos;
    pr.speed = static_cast<float>(900 + (p * 37u) % 600u);
    pr.dodgeable = true;
    pr.handle_id = 1000u + p;
    h.mock_add_proj(&pr);
  }
  h.tick(tick_no, 1.0f / 30.0f);
  return sc;
}

// Копия колонок вида в собственные буферы: SoA-буферы хоста принадлежат
// текущей версии и переиспользуются следующим Tick.
struct OwnedView {
  std::vector<dota::Handle> handles;
  std::vector<dota::Vec3> positions;
  std::vector<float> healths, max_healths, manas;
  std::vector<uint8_t> teams;
  std::vector<uint32_t> flags;
  dota::SnapshotView view{};
};

OwnedView CopyView(const dota::SnapshotView &snap) {
  OwnedView o;
  const size_t n = snap.Size();
  const dota::SoAEntityView &c = snap.cols;
  if (c.handles) {
    o.handles.assign(c.handles, c.handles + n);
  }
  if (c.positions) {
    o.positions.assign(c.positions, c.positions + n);
  }
  if (c.healths) {
    o.healths.assign(c.healths, c.healths + n);
  }
  if (c.max_healths) {
    o.max_healths.assign(c.max_healths, c.max_healths + n);
  }
  if (c.manas) {
    o.manas.assign(c.manas, c.manas + n);
  }
  if (c.teams) {
    o.teams.assign(c.teams, c.teams + n);
  }
  if (c.flags) {
    o.flags.assign(c.flags, c.flags + n);
  }
  o.view.tick = snap.tick;
  o.view.has_tick = snap.has_tick;
  dota::SoAEntityView &v = o.view.cols;
  v.count = n;
  v.handles = o.handles.empty() ? nullptr : o.handles.data();
  v.positions = o.positions.empty() ? nullptr : o.positions.data();
  v.healths = o.healths.empty() ? nullptr : o.healths.data();
  v.max_healths = o.max_healths.empty() ? nullptr : o.max_healths.data();
  v.manas = o.manas.empty() ? nullptr : o.manas.data();
  v.teams = o.teams.empty() ? nullptr : o.teams.data();
  v.flags = o.flags.empty() ? nullptr : o.flags.data();
  return o;
}

}  // namespace

int main(int argc, char **argv) {
  const char *host_dll = nullptr;
  const char *out_path = "bench/snapshot_current.json";
  const char *config_path = "bench/snapshot_match.json";
  const char *commit = "unknown";
  bool quick = false;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--host-dll") == 0 && i + 1 < argc)
      host_dll = argv[++i];
    else if (std::strcmp(argv[i], "--out") == 0 && i + 1 < argc)
      out_path = argv[++i];
    else if (std::strcmp(argv[i], "--config") == 0 && i + 1 < argc)
      config_path = argv[++i];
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
  Host h;
  h.api = get_api();
  if (!h.api || h.api->version != dota::detail::kCurrentApiVersion ||
      h.api->pin != dota::detail::kApiPin)
    Fail("host CoreApiTable version/pin mismatch");
  dota::detail::InitCompatHost(h.api);
  dota::detail::InitControlledRuntimes(h.api);
  h.tick = reinterpret_cast<void (*)(uint32_t, float)>(Bind(mod, "FentanylTick"));
  h.mock_reset = reinterpret_cast<void (*)()>(Bind(mod, "FentanylMockReset"));
  h.mock_set_time = reinterpret_cast<void (*)(float, float, int32_t, bool)>(
      Bind(mod, "FentanylMockSetTime"));
  h.mock_spawn = reinterpret_cast<uint64_t (*)(const dota::HeroInfo *,
                                               const char *, const char *,
                                               bool)>(
      Bind(mod, "FentanylMockSpawnUnit"));
  h.mock_update = reinterpret_cast<void (*)(uint64_t, const dota::HeroInfo *)>(
      Bind(mod, "FentanylMockUpdateUnit"));
  h.mock_add_proj =
      reinterpret_cast<void (*)(const dota::TrackingProjectileAbi *)>(
          Bind(mod, "FentanylMockAddTrackingProjectile"));
  h.snapshot_stats =
      reinterpret_cast<void (*)(host::SnapshotRingStatsData *)>(
          Bind(mod, "FentanylSnapshotRingStats"));

  const BenchConfig bench_cfg = LoadConfig(config_path);
  const snapshot_match::Config &cfg = bench_cfg.scene;
  const size_t kRows = snapshot_match::Rows(cfg);
  CheckExpected("rows", kRows, bench_cfg.expected.rows);
  CheckExpected("bytes_per_row", snapshot_match::kBytesPerRow,
                bench_cfg.expected.bytes_per_row);

  // --- Тик A: сцена, снимок, грид. Замер полной перестройки. ---
  uint32_t tick_no = 1;
  BuiltScene scene = BuildScene(h, cfg, tick_no);
  dota::SnapshotView snap_a = dota::SnapshotAcquire();
  if (!snap_a.IsValid() || snap_a.Size() != kRows)
    Fail("tick A snapshot row count != Rows(cfg)");
  dota::SpatialGrid grid;
  dota::SpatialGrid::Bounds bounds = dota::SpatialGrid::Measure(snap_a.cols);
  std::vector<uint32_t> heads(bounds.cells), next(snap_a.Size());
  if (!grid.Build(snap_a.cols, std::span<uint32_t>(heads),
                  std::span<uint32_t>(next)))
    Fail("tick A grid Build failed");

  const dota::SnapshotColumnReport cols =
      dota::MeasureSnapshotColumns(snap_a);
  size_t col_sum = 0;
  for (size_t i = 0; i < dota::SnapshotColumnReport::kColumns; ++i)
    col_sum += cols.columns[i].bytes;
  if (col_sum != cols.bytes_columns || cols.rows != kRows ||
      cols.present_columns != dota::SnapshotColumnReport::kColumns)
    Fail("column counters inconsistent with the view");
  const dota::SnapshotCost cost = dota::MeasureSnapshotCost(snap_a, bounds.cells);
  if (cost.bytes_columns != cols.bytes_columns ||
      cost.bytes_total != cost.bytes_columns + cost.bytes_grid)
    Fail("MeasureSnapshotCost disagrees with MeasureSnapshotColumns");

  // Копия колонок тика A — сразу, до следующего Tick: вид живёт тик + 1
  // grace, а цикл перестройки ниже двигает тик хоста на сотни вперёд.
  OwnedView owned_a = CopyView(snap_a);
  dota::SnapshotRelease(snap_a);

  // Перестройка: Tick + Snapshot + грид. Профиль хоста видит зону
  // snapshot.rebuild.full_match; цифры — в таблице и JSON ниже.
  const int kReps = quick ? 20 : 200;
  constexpr int kWarmup = 5;
  uint64_t sink = 0;
  std::vector<double> rebuild_us;
  rebuild_us.reserve(static_cast<size_t>(kReps));
  std::vector<uint32_t> bench_heads, bench_next;
  for (int r = 0; r < kWarmup + kReps; ++r) {
    dota::profiler::ScopedZone zone{"snapshot.rebuild.full_match"};
    const auto t0 = Clock::now();
    h.tick(++tick_no, 1.0f / 30.0f);
    dota::SnapshotView s = dota::SnapshotAcquire();
    dota::SpatialGrid g;
    const dota::SpatialGrid::Bounds b = dota::SpatialGrid::Measure(s.cols);
    bench_heads.assign(b.cells, 0u);
    bench_next.assign(s.Size(), 0u);
    if (!g.Build(s.cols, std::span<uint32_t>(bench_heads),
                 std::span<uint32_t>(bench_next)))
      Fail("rebuild grid Build failed");
    sink += s.Size() + b.cells;
    dota::SnapshotRelease(s);
    const auto t1 = Clock::now();
    if (r >= kWarmup)
      rebuild_us.push_back(
          std::chrono::duration<double, std::micro>(t1 - t0).count());
  }
  const Stats st_rebuild = Summarize(rebuild_us);

  // SAM-162: время публикации кольца — Tick без Snapshot/грида (внутри тика
  // staging rebuild + Publish). Цифры — в секции ring JSON ниже, вход шлюза
  // производительности В0-8 (сравнение до/после на этом же сценарии).
  std::vector<double> publish_us;
  publish_us.reserve(static_cast<size_t>(kReps));
  for (int r = 0; r < kWarmup + kReps; ++r) {
    const auto t0 = Clock::now();
    h.tick(++tick_no, 1.0f / 30.0f);
    sink += tick_no;
    const auto t1 = Clock::now();
    if (r >= kWarmup)
      publish_us.push_back(
          std::chrono::duration<double, std::micro>(t1 - t0).count());
  }
  const Stats st_publish = Summarize(publish_us);

  // --- Тик B: мутация, diff, доля изменившихся ячеек. ---
  // owned_a снята выше, до цикла перестройки; scene.infos цикл не трогал.
  snapshot_match::MutateFullMatchInfos(scene.infos.data(), scene.infos.size(),
                                       cfg);
  const size_t hero_rows = snapshot_match::kHeroRows(cfg);
  for (size_t i = 0; i < hero_rows + cfg.mutate_creeps &&
                     i < scene.infos.size();
       ++i)
    h.mock_update(scene.handles[i], &scene.infos[i]);
  h.tick(++tick_no, 1.0f / 30.0f);
  dota::SnapshotView snap_b = dota::SnapshotAcquire();
  if (!snap_b.IsValid() || snap_b.Size() != kRows)
    Fail("tick B snapshot row count != Rows(cfg)");
  const dota::SnapshotChangeReport ch =
      dota::CountSnapshotChanges(owned_a.view, snap_b);
  OwnedView owned_b = CopyView(snap_b);
  dota::SnapshotRelease(snap_b);

  // Независимая сверка SDK-счётчика: тот же предикат, другая реализация —
  // построчный побайтовый memcmp копий A и B (в SDK — поэлементное !=).
  // Данные сцены не содержат NaN/-0.0, поэтому оба предиката совпадают.
  // Заодно копим линейные смещения грязных ячеек в конкатенации колонок
  // (базы — из отчёта MeasureSnapshotColumns): по ним ниже считаются
  // грязные куски текущей SoA-раскладки.
  size_t x_cells = 0, x_rows = 0;
  std::vector<size_t> dirty_offsets;
  {
    const dota::SoAEntityView &a = owned_a.view.cols;
    const dota::SoAEntityView &b = owned_b.view.cols;
    const size_t n = owned_a.view.Size() < owned_b.view.Size()
                         ? owned_a.view.Size()
                         : owned_b.view.Size();
    auto same = [&](const void *x, const void *y, size_t bytes) {
      return std::memcmp(x, y, bytes) == 0;
    };
    size_t base = 0;
    size_t col_base[dota::SnapshotColumnReport::kColumns] = {};
    for (size_t c = 0; c < dota::SnapshotColumnReport::kColumns; ++c) {
      col_base[c] = base;
      base += cols.columns[c].bytes;
    }
    auto push_dirty = [&](size_t col, size_t row, size_t elem) {
      dirty_offsets.push_back(col_base[col] + row * elem);
    };
    for (size_t i = 0; i < n; ++i) {
      size_t row_changed = 0;
      if (a.handles && b.handles &&
          !same(&a.handles[i], &b.handles[i], sizeof(*a.handles))) {
        ++row_changed;
        push_dirty(0, i, sizeof(*a.handles));
      }
      if (a.positions && b.positions &&
          !same(&a.positions[i], &b.positions[i], sizeof(*a.positions))) {
        ++row_changed;
        push_dirty(1, i, sizeof(*a.positions));
      }
      if (a.healths && b.healths &&
          !same(&a.healths[i], &b.healths[i], sizeof(*a.healths))) {
        ++row_changed;
        push_dirty(2, i, sizeof(*a.healths));
      }
      if (a.max_healths && b.max_healths &&
          !same(&a.max_healths[i], &b.max_healths[i], sizeof(*a.max_healths))) {
        ++row_changed;
        push_dirty(3, i, sizeof(*a.max_healths));
      }
      if (a.manas && b.manas &&
          !same(&a.manas[i], &b.manas[i], sizeof(*a.manas))) {
        ++row_changed;
        push_dirty(4, i, sizeof(*a.manas));
      }
      if (a.teams && b.teams &&
          !same(&a.teams[i], &b.teams[i], sizeof(*a.teams))) {
        ++row_changed;
        push_dirty(5, i, sizeof(*a.teams));
      }
      if (a.flags && b.flags &&
          !same(&a.flags[i], &b.flags[i], sizeof(*a.flags))) {
        ++row_changed;
        push_dirty(6, i, sizeof(*a.flags));
      }
      x_cells += row_changed;
      if (row_changed > 0)
        ++x_rows;
    }
    const size_t tail = owned_a.view.Size() > owned_b.view.Size()
                            ? owned_a.view.Size() - owned_b.view.Size()
                            : owned_b.view.Size() - owned_a.view.Size();
    x_rows += tail;
  }
  if (x_cells != ch.changed_cells || x_rows != ch.changed_rows)
    Fail("SDK change counter disagrees with the independent recount");
  CheckExpected("changed_cells_tick_b", ch.changed_cells,
                bench_cfg.expected.changed_cells_tick_b);
  CheckExpected("total_cells", ch.total_cells, bench_cfg.expected.total_cells);

  // SAM-162: состояние COW-кольца на тике B — та же мутация, что выше, но
  // глазами кольца (поколоночные куски 4 КБ): грязные ровно positions и
  // healths. Спрашиваем до детерминизм-пересборки, пока head — тик B.
  host::SnapshotRingStatsData ring{};
  h.snapshot_stats(&ring);
  const uint64_t ring_cow_dirty =
      (ring.head_total_chunks - ring.head_shared_chunks) *
      host::kSnapChunkBytes;
  CheckExpected("ring_shared_chunks_tick_b", ring.head_shared_chunks,
                bench_cfg.expected.ring_shared_chunks_tick_b);
  CheckExpected("ring_total_chunks", ring.head_total_chunks,
                bench_cfg.expected.ring_total_chunks);
  CheckExpected("ring_cow_dirty_bytes_tick_b", ring_cow_dirty,
                bench_cfg.expected.ring_cow_dirty_bytes_tick_b);
  CheckExpected("ring_head_bytes", ring.head_version_bytes,
                bench_cfg.expected.ring_head_bytes);

  // --- SAM-173: накладные расходы тиков изменений колонок (шлюз B0-8). ---
  // Та же пара A/B: per-cell тики поверх готовых видов, caller-буферы.
  // Повторы независимы без сброса таблицы: сравнение идёт вид-против-вида,
  // состояние таблицы на объём работы не влияет.
  // Double-buffered tick tables (prev-aligned in, cur-aligned out), same
  // contract as the host publish path; reps carry from the zero prev table.
  std::vector<uint32_t> tick_prev(kRows * dota::kColumnCount, 0u);
  std::vector<uint32_t> tick_cells(
      kRows * dota::kColumnCount, 0u);
  uint32_t tick_cols[dota::kColumnCount]{};
  std::vector<double> tick_us;
  tick_us.reserve(static_cast<size_t>(kReps));
  size_t tick_changed = 0;
  for (int r = 0; r < kWarmup + kReps; ++r) {
    const auto t0 = Clock::now();
    tick_changed = dota::UpdateColumnTicks(
        owned_a.view.cols, owned_b.view.cols, dota::kAllSnapshotColumns,
        static_cast<uint32_t>(1000 + r),
        std::span<const uint32_t>(tick_prev),
        std::span<uint32_t>(tick_cells), tick_cols);
    sink += tick_changed + tick_cols[2];
    const auto t1 = Clock::now();
    if (r >= kWarmup)
      tick_us.push_back(
          std::chrono::duration<double, std::micro>(t1 - t0).count());
  }
  const Stats st_tick = Summarize(tick_us);
  if (tick_changed != ch.changed_cells)
    Fail("change-tick count disagrees with the diff");
  // Slow path: the same tick-B content in reverse row order. Same multiset
  // of (handle, cell) diffs, so the stamped count must still match the
  // diff — but every subscribed lane takes the handle-probe path. Reported
  // only (median/p99, no pin): the B0-8 gate watches the fast pair above.
  OwnedView owned_rev = CopyView(owned_b.view);
  {
    const size_t n = owned_rev.view.cols.count;
    for (size_t i = 0; i < n / 2; ++i) {
      const size_t j = n - 1u - i;
      std::swap(owned_rev.handles[i], owned_rev.handles[j]);
      std::swap(owned_rev.positions[i], owned_rev.positions[j]);
      std::swap(owned_rev.healths[i], owned_rev.healths[j]);
      std::swap(owned_rev.max_healths[i], owned_rev.max_healths[j]);
      std::swap(owned_rev.manas[i], owned_rev.manas[j]);
      std::swap(owned_rev.teams[i], owned_rev.teams[j]);
      std::swap(owned_rev.flags[i], owned_rev.flags[j]);
    }
  }
  std::vector<uint32_t> tick_re_prev(kRows * dota::kColumnCount, 0u);
  std::vector<uint32_t> tick_re_cells(kRows * dota::kColumnCount, 0u);
  uint32_t tick_re_cols[dota::kColumnCount]{};
  std::vector<double> tick_re_us;
  tick_re_us.reserve(static_cast<size_t>(kReps));
  size_t tick_re_changed = 0;
  for (int r = 0; r < kWarmup + kReps; ++r) {
    const auto t0 = Clock::now();
    tick_re_changed = dota::UpdateColumnTicks(
        owned_a.view.cols, owned_rev.view.cols, dota::kAllSnapshotColumns,
        static_cast<uint32_t>(2000 + r),
        std::span<const uint32_t>(tick_re_prev),
        std::span<uint32_t>(tick_re_cells), tick_re_cols);
    sink += tick_re_changed + tick_re_cols[2];
    const auto t1 = Clock::now();
    if (r >= kWarmup)
      tick_re_us.push_back(
          std::chrono::duration<double, std::micro>(t1 - t0).count());
  }
  const Stats st_tick_re = Summarize(tick_re_us);
  if (tick_re_changed != ch.changed_cells)
    Fail("reordered change-tick count disagrees with the diff");
  const size_t tick_bytes = tick_cells.size() * sizeof(uint32_t);
  CheckExpected("tick_bytes", tick_bytes, bench_cfg.expected.tick_bytes);

  // --- Детерминизм: та же сцена с тем же сидом — те же байты. ---
  // Чистая пересборка (MockReset сбрасывает хэндлы) обязана дать diff 0/0
  // против копии тика A, а не diff мутированного тика B (64/64).
  BuiltScene scene2 = BuildScene(h, cfg, ++tick_no);
  (void)scene2;
  dota::SnapshotView snap_c = dota::SnapshotAcquire();
  const dota::SnapshotChangeReport ch2 =
      dota::CountSnapshotChanges(owned_a.view, snap_c);
  const dota::SnapshotColumnReport cols2 = dota::MeasureSnapshotColumns(snap_c);
  dota::SnapshotRelease(snap_c);
  const bool deterministic = (ch2.changed_cells == 0) &&
                             (ch2.changed_rows == 0) &&
                             (cols2.bytes_columns == cols.bytes_columns);
  if (!deterministic)
    Fail("same seed gave different snapshot bytes");

  // --- Куски (размеры — из chunk_sizes конфига): память (точно) и ---
  // --- копирование при записи (замер). Грязные куски — по измеренным ---
  // --- смещениям грязных ячеек в текущей SoA-раскладке (см. выше). ---
  if (cols.bytes_columns == 0)
    Fail("no snapshot columns to chunk");
  struct ChunkRow {
    dota::SnapshotChunkPlan plan{};
    double copy_one_us = 0.0;
    size_t cow_dirty_bytes = 0;
    size_t dirty_chunks = 0;
  };
  ChunkRow chunk_rows[3];
  size_t max_cs = cfg.chunk_sizes[0];
  for (size_t ci = 1; ci < 3; ++ci)
    if (cfg.chunk_sizes[ci] > max_cs)
      max_cs = cfg.chunk_sizes[ci];
  // Буферы — под самый большой кусок: копирование куска никогда не выходит
  // за буфер, даже когда кусок больше всех колонок (канон: 16 КБ > 11470 Б).
  const size_t kBufBytes =
      cols.bytes_columns > max_cs ? cols.bytes_columns : max_cs;
  std::vector<uint8_t> src_buf(kBufBytes, 0x5Au);
  std::vector<uint8_t> dst_buf(kBufBytes, 0u);
  for (size_t ci = 0; ci < 3; ++ci) {
    const size_t cs = cfg.chunk_sizes[ci];
    if (cs == 0)
      Fail("chunk_sizes entry is 0");
    chunk_rows[ci].plan = dota::PlanSnapshotChunks(cols.bytes_columns, cs);
    std::vector<char> dirty(chunk_rows[ci].plan.chunks, 0);
    size_t dirty_n = 0;
    for (size_t off : dirty_offsets) {
      const size_t chunk = off / cs;
      if (chunk < dirty.size() && !dirty[chunk]) {
        dirty[chunk] = 1;
        ++dirty_n;
      }
    }
    chunk_rows[ci].dirty_chunks = dirty_n;
    chunk_rows[ci].cow_dirty_bytes = dirty_n * cs;
    std::vector<double> us;
    us.reserve(static_cast<size_t>(kReps));
    for (int r = 0; r < kWarmup + kReps; ++r) {
      const auto t0 = Clock::now();
      std::memcpy(dst_buf.data(), src_buf.data(), cs);
      sink += dst_buf[0] + dst_buf[cs - 1];
      const auto t1 = Clock::now();
      if (r >= kWarmup)
        us.push_back(
            std::chrono::duration<double, std::micro>(t1 - t0).count());
    }
    chunk_rows[ci].copy_one_us = Summarize(us).median_us;
  }
  // Полное копирование колонок (верхняя граница COW без кольца).
  double copy_full_us = 0.0;
  {
    std::vector<double> us;
    us.reserve(static_cast<size_t>(kReps));
    for (int r = 0; r < kWarmup + kReps; ++r) {
      const auto t0 = Clock::now();
      std::memcpy(dst_buf.data(), src_buf.data(), cols.bytes_columns);
      sink += dst_buf[0] + dst_buf[cols.bytes_columns - 1];
      const auto t1 = Clock::now();
      if (r >= kWarmup)
        us.push_back(
            std::chrono::duration<double, std::micro>(t1 - t0).count());
    }
    copy_full_us = Summarize(us).median_us;
  }

  // --- Профиль: строка на колонку + итоги. ---
  std::printf("[snapshot] seed=%llu rows=%zu (heroes=%u ill=%u creeps=%u "
              "neut=%u towers=%u couriers=%u projs=%u)\n",
              (unsigned long long)cfg.seed, kRows, cfg.heroes,
              cfg.heroes * cfg.illusions_per_hero,
              cfg.lane_creeps, cfg.neutrals, cfg.towers, cfg.couriers,
              cfg.tracking_projectiles);
  for (size_t i = 0; i < dota::SnapshotColumnReport::kColumns; ++i) {
    const auto &c = cols.columns[i];
    std::printf("[snapshot] col %-11s rows=%zu elem=%zu bytes=%zu\n", c.name,
                c.rows, c.elem_bytes, c.bytes);
  }
  std::printf("[snapshot] total columns=%zu bytes_columns=%zu grid_cells=%zu "
              "bytes_grid=%zu bytes_total=%zu\n",
              cols.present_columns, cols.bytes_columns, bounds.cells,
              cost.bytes_grid, cost.bytes_total);
  std::printf("[snapshot] rebuild_us median=%.3f p99=%.3f reps=%d\n",
              st_rebuild.median_us, st_rebuild.p99_us, kReps);
  std::printf("[snapshot] publish_us median=%.3f p99=%.3f reps=%d\n",
              st_publish.median_us, st_publish.p99_us, kReps);
  std::printf("[snapshot] changed cells=%zu/%zu rows=%zu frac=%.6f\n",
              ch.changed_cells, ch.total_cells, ch.changed_rows,
              ch.changed_fraction());
  std::printf("[snapshot] change_ticks cells=%zu tick_bytes=%zu "
              "median_us=%.3f p99_us=%.3f reps=%d\n",
              tick_changed, tick_bytes, st_tick.median_us, st_tick.p99_us,
              kReps);
  std::printf("[snapshot] change_ticks_reorder cells=%zu median_us=%.3f "
              "p99_us=%.3f reps=%d\n",
              tick_re_changed, st_tick_re.median_us, st_tick_re.p99_us,
              kReps);
  CheckExpected("grid_cells", bounds.cells, bench_cfg.expected.grid_cells);
  CheckExpected("bytes_grid", cost.bytes_grid, bench_cfg.expected.bytes_grid);
  CheckExpected("bytes_total", cost.bytes_total,
                bench_cfg.expected.bytes_total);
  CheckExpected("bytes_columns", cols.bytes_columns,
                bench_cfg.expected.bytes_columns);
  for (size_t ci = 0; ci < 3; ++ci) {
    const auto &p = chunk_rows[ci].plan;
    std::printf("[snapshot] chunk %5zu: chunks=%zu table=%zu waste=%zu "
                "dirty=%zu cow_dirty=%zu copy_one_us=%.3f\n",
                p.chunk_bytes, p.chunks, p.table_bytes, p.waste_bytes,
                chunk_rows[ci].dirty_chunks, chunk_rows[ci].cow_dirty_bytes,
                chunk_rows[ci].copy_one_us);
  }
  std::printf("[snapshot] copy_full_us=%.3f deterministic=%s sink=%llu\n",
              copy_full_us, deterministic ? "PASS" : "FAIL",
              (unsigned long long)sink);
  // SAM-162: состояние COW-кольца на тике B (опрошено выше, пока head — B).
  std::printf("[snapshot] ring chunk=%zu cap=%zu head_bytes=%llu "
              "shared=%llu/%llu cow_dirty=%llu pinned=%llu\n",
              host::kSnapChunkBytes, host::kSnapRingCap,
              (unsigned long long)ring.head_version_bytes,
              (unsigned long long)ring.head_shared_chunks,
              (unsigned long long)ring.head_total_chunks,
              (unsigned long long)ring_cow_dirty,
              (unsigned long long)ring.pinned_epochs);

  // --- JSON с версией формата (вход шлюза В0-8). ---
  FILE *f = nullptr;
  if (fopen_s(&f, out_path, "w") != 0 || !f)
    Fail("cannot open --out for writing");
  std::fprintf(f, "{\n  \"schema\": 1,\n  \"kind\": \"snapshot-measure\",\n");
  std::fprintf(f, "  \"status\": \"baseline\",\n  \"commit\": \"%s\",\n", commit);
  std::fprintf(f,
               "  \"config\": {\"seed\": %llu, \"rows\": %zu, "
               "\"tracking_projectiles\": %u, \"drifting_hero_rows\": %u, "
               "\"damaged_creep_rows\": %u, \"hp_damage\": %.1f, "
               "\"drift_xy\": [%.1f, %.1f], \"chunk_sizes\": [%zu, %zu, %zu], "
               "\"reps\": %d, \"quick\": %s},\n",
               (unsigned long long)cfg.seed, kRows, cfg.tracking_projectiles,
               cfg.drifting_hero_rows, cfg.mutate_creeps, cfg.hp_damage,
               cfg.drift_dx, cfg.drift_dy, cfg.chunk_sizes[0],
               cfg.chunk_sizes[1], cfg.chunk_sizes[2], kReps,
               quick ? "true" : "false");
  std::fprintf(f, "  \"columns\": [\n");
  for (size_t i = 0; i < dota::SnapshotColumnReport::kColumns; ++i) {
    const auto &c = cols.columns[i];
    std::fprintf(f,
                 "    {\"name\": \"%s\", \"rows\": %zu, \"elem_bytes\": %zu, "
                 "\"bytes\": %zu}%s\n",
                 c.name, c.rows, c.elem_bytes, c.bytes,
                 i + 1 < dota::SnapshotColumnReport::kColumns ? "," : "");
  }
  std::fprintf(f, "  ],\n");
  std::fprintf(f,
               "  \"totals\": {\"rows\": %zu, \"present_columns\": %zu, "
               "\"bytes_columns\": %zu, \"grid_cells\": %zu, "
               "\"bytes_grid\": %zu, \"bytes_total\": %zu},\n",
               cols.rows, cols.present_columns, cols.bytes_columns,
               bounds.cells, cost.bytes_grid, cost.bytes_total);
  std::fprintf(f,
               "  \"rebuild\": {\"median_us\": %.3f, \"p99_us\": %.3f},\n",
               st_rebuild.median_us, st_rebuild.p99_us);
  std::fprintf(f,
               "  \"changed\": {\"changed_cells\": %zu, \"total_cells\": %zu, "
               "\"changed_rows\": %zu, \"fraction\": %.6f},\n",
               ch.changed_cells, ch.total_cells, ch.changed_rows,
               ch.changed_fraction());
  std::fprintf(f,
               "  \"change_ticks\": {\"cells\": %zu, \"tick_bytes\": %zu, "
               "\"median_us\": %.3f, \"p99_us\": %.3f, "
               "\"reorder_cells\": %zu, \"reorder_median_us\": %.3f, "
               "\"reorder_p99_us\": %.3f},\n",
               tick_changed, tick_bytes, st_tick.median_us, st_tick.p99_us,
               tick_re_changed, st_tick_re.median_us, st_tick_re.p99_us);
  std::fprintf(f, "  \"copy_full_us\": %.3f,\n", copy_full_us);
  std::fprintf(f,
               "  \"ring\": {\"chunk_bytes\": %zu, \"ring_cap\": %zu, "
               "\"head_bytes\": %llu, \"shared_chunks_tick_b\": %llu, "
               "\"total_chunks\": %llu, \"cow_dirty_bytes_tick_b\": %llu, "
               "\"pinned_epochs\": %llu, \"publish_median_us\": %.3f, "
               "\"publish_p99_us\": %.3f},\n",
               host::kSnapChunkBytes, host::kSnapRingCap,
               (unsigned long long)ring.head_version_bytes,
               (unsigned long long)ring.head_shared_chunks,
               (unsigned long long)ring.head_total_chunks,
               (unsigned long long)ring_cow_dirty,
               (unsigned long long)ring.pinned_epochs, st_publish.median_us,
               st_publish.p99_us);
  std::fprintf(f, "  \"chunks\": [\n");
  for (size_t ci = 0; ci < 3; ++ci) {
    const auto &p = chunk_rows[ci].plan;
    std::fprintf(
        f,
        "    {\"size\": %zu, \"chunks\": %zu, \"table_bytes\": %zu, "
        "\"waste_bytes\": %zu, \"dirty_chunks\": %zu, "
        "\"cow_dirty_bytes\": %zu, \"copy_one_us\": %.3f}%s\n",
        p.chunk_bytes, p.chunks, p.table_bytes, p.waste_bytes,
        chunk_rows[ci].dirty_chunks, chunk_rows[ci].cow_dirty_bytes,
        chunk_rows[ci].copy_one_us, ci + 1 < 3 ? "," : "");
  }
  std::fprintf(f, "  ],\n");
  std::fprintf(f, "  \"deterministic\": %s,\n",
              deterministic ? "true" : "false");
  std::fprintf(f, "  \"sink\": %llu\n}\n", (unsigned long long)sink);
  std::fclose(f);
  return 0;
}
