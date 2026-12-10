// cpu_topology.hpp — SAM-120: топология CPU пула (P/E-группы, CCD/L3, EcoQoS).
//
// Только хост: COFF-таргетам сюда нельзя. Плагинный ABI не меняется.
// Все WinAPI — через GetProcAddress из kernel32: на старых ОС/без API честный
// fallback (однородная топология, поведение как до задачи). Никаких жёстких
// привязок к одному ядру: только CPU sets (группами класса) и ideal processor.
//
// Провайдер — параметр, не глобал: чистая логика (порядок полос, порядок кражи,
// EcoQoS, имена, ideal) принимает const CpuTopology& и тестируется на поддельной
// топологии без железа. QuerySystemTopology() — единственный источник реальных
// данных, вызывается один раз на старте пула.
#pragma once

// COFF/host separation: COFF plugin targets must never see this.
#ifdef DOTA_BUILD_COFF
#error "cpu_topology.hpp is host-only (DOTA_HOST_BUILD)."
#endif

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#endif

namespace host {

// Полоса пула: 0=Critical, 1=Default, 2=Background (как dota::Lane).
inline constexpr uint8_t kTopoLaneBackground = 2;

// Переменная окружения флага pool.topology_aware (дефолт — включён).
inline constexpr char kTopologyAwareEnv[] = "FENTANYL_POOL_TOPOLOGY_AWARE";

// Топология CPU пула. valid=false — API недоступны: вести себя как однородный
// CPU (одна группа, текущий порядок опроса). fast класса = максимальный
// EfficiencyClass среди наборов (P против E); l3 — нормализованный индекс
// группы общего L3 (CCD), 0 при одной группе.
struct CpuTopology {
  struct Cpu {
    uint32_t set_id = 0; // Id набора для SetThreadSelectedCpuSets
    uint16_t group = 0;  // процессорная группа (для ideal/stat)
    uint8_t number = 0;  // номер в группе = LogicalProcessorIndex набора
    uint8_t efficiency = 0;
    uint8_t l3 = 0;
    bool fast = true;
  };
  std::vector<Cpu> cpus;
  std::vector<uint32_t> fast_set_ids; // Id наборов класса P (для привязки)
  std::vector<uint32_t> eff_set_ids;  // Id наборов класса E
  bool valid = false;

  bool Heterogeneous() const noexcept {
    if (!valid || cpus.size() < 2)
      return false;
    const uint8_t e0 = cpus[0].efficiency;
    for (const auto &c : cpus)
      if (c.efficiency != e0)
        return true;
    return false;
  }
  bool HasL3Groups() const noexcept {
    if (!valid || cpus.size() < 2)
      return false;
    const uint8_t l0 = cpus[0].l3;
    for (const auto &c : cpus)
      if (c.l3 != l0)
        return true;
    return false;
  }
};

// Флаг pool.topology_aware: дефолт включён, "0" гасит. Читается на холодном
// пути старта пула (после Shutdown/рестарта — заново, без once).
inline bool ReadTopologyAwareEnv() noexcept {
#if defined(_WIN32) || defined(__linux__)
  if (const char *v = std::getenv(kTopologyAwareEnv))
    return !(v[0] == '0' && v[1] == '\0');
#endif
  return true;
}

// Порядок опроса полос воркером: быстрые (P) и все при выключенном флаге или
// однородном CPU — как сейчас (Critical первым); эффективные (E) —
// Default, Background, и только потом Critical (быстрые заняты — очередь
// Critical не разобрали). Чистая функция для тестов на поддельной топологии.
inline std::array<uint8_t, 3> WorkerLaneOrder(bool worker_fast,
                                              bool topology_aware,
                                              bool heterogeneous) noexcept {
  if (worker_fast || !topology_aware || !heterogeneous)
    return {0, 1, 2};
  return {1, 2, 0};
}

// EcoQoS: переключать только при смене Background-флага между соседними
// задачами (0xFF = задач ещё не было: включать, только если первая —
// Background). Чистая функция для тестов.
inline bool EcoQoSSwitchNeeded(uint8_t prev_lane, uint8_t next_lane) noexcept {
  const bool was_bg = (prev_lane == kTopoLaneBackground);
  const bool is_bg = (next_lane == kTopoLaneBackground);
  if (prev_lane == 0xFF)
    return is_bg;
  return was_bg != is_bg;
}

// Имя потока: L"fentanyl-worker-<i> [P|E]". Формат — для теста через
// GetThreadDescription на Windows (читается целиком, сравнивается точно).
inline std::wstring WorkerThreadName(uint32_t index, bool fast) {
  std::wstring name = L"fentanyl-worker-";
  char buf[16];
#if defined(_WIN32)
  _ultoa_s(index, buf, 10);
#else
  std::snprintf(buf, sizeof(buf), "%u", index);
#endif
  for (const char *p = buf; *p; ++p)
    name.push_back(static_cast<wchar_t>(*p));
  name += fast ? L" [P]" : L" [E]";
  return name;
}

// Одна L3-группа: жертва кражи сначала из своей группы, затем из чужих.
// Чистая функция для тестов (self исключается вызывающим TrySteal).
inline bool SameL3Group(const CpuTopology &topo, size_t a, size_t b) noexcept {
  if (!topo.valid || a >= topo.cpus.size() || b >= topo.cpus.size())
    return true; // fallback: все «свои» — поведение как сейчас (случайная)
  return topo.cpus[a].l3 == topo.cpus[b].l3;
}

// Статистика ядра игрового потока за N тиков: ключ — (group<<16)|number.
// Чистая функция для тестов: побеждает самое частое ядро.
inline uint32_t MostFrequentCpu(
    const std::unordered_map<uint32_t, uint32_t> &hist) noexcept {
  uint32_t best = 0;
  uint32_t best_n = 0;
  for (const auto &kv : hist) {
    if (kv.second > best_n) {
      best_n = kv.second;
      best = kv.first;
    }
  }
  return best;
}

// L3-группа процессора по ключу (group<<16)|number; 0 при неизвестном.
// Точное сопоставление: Group/LogicalProcessorIndex — поля cpu set.
inline uint8_t L3OfCpu(const CpuTopology &topo, uint32_t cpu_key) noexcept {
  if (!topo.valid)
    return 0;
  const uint16_t g = static_cast<uint16_t>(cpu_key >> 16);
  const uint8_t n = static_cast<uint8_t>(cpu_key & 0xFFFF);
  for (const auto &c : topo.cpus) {
    if (c.group == g && c.number == n)
      return c.l3;
  }
  return 0;
}

// Ideal-процессор быстрого воркера: первый P-процессор вне ядра игрового
// потока (game_known=false — ideal не ставится). ОС вольна перенести поток:
// это пожелание, не привязка. Возвращает false, если ставить нечего
// (однородный CPU, один P-процессор, неизвестно ядро игры).
struct IdealProc {
  bool found = false;
  uint16_t group = 0;
  uint8_t number = 0;
};
inline IdealProc ChooseIdealProcessor(bool worker_fast, bool game_known,
                                      uint32_t game_cpu_key,
                                      const CpuTopology &topo) noexcept {
  IdealProc r;
  if (!topo.valid || !worker_fast || !game_known || !topo.Heterogeneous())
    return r;
  const uint16_t gg = static_cast<uint16_t>(game_cpu_key >> 16);
  const uint8_t gn = static_cast<uint8_t>(game_cpu_key & 0xFFFF);
  for (const auto &c : topo.cpus) {
    if (!c.fast)
      continue;
    if (c.group != gg || c.number != gn) {
      r = {true, c.group, c.number};
      return r;
    }
  }
  // Все P-процессоры — ядро игры (один P): ideal в него же = привязка —
  // запрещено, ideal не ставится.
  return r;
}

#if defined(_WIN32)

// Локальные зеркала структур WinAPI (компиляция без свежего SDK; layout ABI
// стабилен с Win10). Источник: winnt.h SYSTEM_CPU_SET_INFORMATION (CpuSet =
// 32 байта: Size@0, Type@4, Id@8, Group@12, LPI@14, Core@15, LLC@16, Numa@17,
// EffClass@18, Flags@19, Reserved@20, AllocTag@24).
struct TopoCpuSetRaw {
  uint32_t size = 0;
  uint32_t type = 0;
  uint32_t id = 0;
  uint16_t group = 0;
  uint8_t lpi = 0;
  uint8_t core = 0;
  uint8_t llc = 0;
  uint8_t numa = 0;
  uint8_t eff = 0;
  uint8_t flags = 0;
  uint32_t reserved = 0;
  uint64_t tag = 0;
};
static_assert(sizeof(TopoCpuSetRaw) == 32, "CpuSet mirror must stay 32 bytes");

// Запрос топологии один раз на старте пула. Все вызовы — через GetProcAddress:
// нет API — fallback (valid=false). Класс воркера i — по набору i % N.
inline CpuTopology QuerySystemTopology() {
  CpuTopology topo;
  HMODULE kern = GetModuleHandleW(L"kernel32.dll");
  if (!kern)
    return topo;
  using GetCpuSetsFn = BOOL(WINAPI *)(void *, ULONG, PULONG, HANDLE, ULONG);
  auto get_sets = reinterpret_cast<GetCpuSetsFn>(
      GetProcAddress(kern, "GetSystemCpuSetInformation"));
  if (!get_sets)
    return topo; // API недоступны — честный fallback
  ULONG len = 0;
  get_sets(nullptr, 0, &len, nullptr, 0);
  if (len < sizeof(TopoCpuSetRaw) || len > (1u << 22))
    return topo;
  std::vector<uint8_t> buf(len);
  if (!get_sets(buf.data(), len, &len, nullptr, 0))
    return topo;
  // Разбор по Size каждого элемента (тип 0 = CpuSet, остальные — пропуск).
  size_t off = 0;
  uint8_t max_eff = 0;
  struct Raw {
    uint32_t id;
    uint16_t group;
    uint8_t number;
    uint8_t eff;
    uint8_t llc;
  };
  std::vector<Raw> raws;
  while (off + 8 <= buf.size()) {
    uint32_t sz = 0;
    uint32_t type = 0;
    std::memcpy(&sz, buf.data() + off, 4);
    std::memcpy(&type, buf.data() + off + 4, 4);
    if (sz < 8 || off + sz > buf.size())
      break;
    if (type == 0 && sz >= sizeof(TopoCpuSetRaw)) {
      TopoCpuSetRaw r{};
      std::memcpy(&r, buf.data() + off, sizeof(r));
      raws.push_back({r.id, r.group, r.lpi, r.eff, r.llc});
      if (r.eff > max_eff)
        max_eff = r.eff;
    }
    if (sz == 0)
      break;
    off += sz;
  }
  if (raws.empty())
    return topo;
  // RelationCache (Level 3 = CCD): подтверждение числа L3-групп. Пер-cpu
  // привязка — по точному полю LastLevelCacheIndex из cpu sets выше.
  using GetLpiExFn = BOOL(WINAPI *)(int, void *, PULONG);
  auto get_ex = reinterpret_cast<GetLpiExFn>(
      GetProcAddress(kern, "GetLogicalProcessorInformationEx"));
  uint32_t l3_count = 0;
  if (get_ex) {
    ULONG xlen = 0;
    // LOGICAL_PROCESSOR_RELATIONSHIP: Core=0, NumaNode=1, Cache=2.
    get_ex(2 /*RelationCache*/, nullptr, &xlen);
    if (xlen > 0 && xlen <= (1u << 22)) {
      std::vector<uint8_t> xbuf(xlen);
      if (get_ex(2, xbuf.data(), &xlen)) {
        size_t xo = 0;
        while (xo + 8 <= xbuf.size()) {
          uint32_t rel = 0, xsz = 0;
          std::memcpy(&rel, xbuf.data() + xo, 4);
          std::memcpy(&xsz, xbuf.data() + xo + 4, 4);
          if (xsz < 8 || xo + xsz > xbuf.size() || xsz == 0)
            break;
          // CACHE_RELATIONSHIP: Level@8, затем GroupCount/Mask после 40 байт.
          if (rel == 2 && xsz >= 48) {
            const uint8_t level = *(xbuf.data() + xo + 8);
            if (level == 3)
              ++l3_count;
          }
          xo += xsz;
        }
      }
    }
  }
  (void)l3_count; // подтверждение наличия API; группы — по llc ниже
  // Нормализация llc -> 0..G-1.
  std::unordered_map<uint8_t, uint8_t> llc_map;
  for (const auto &r : raws) {
    if (!llc_map.count(r.llc))
      llc_map[r.llc] = static_cast<uint8_t>(llc_map.size());
  }
  topo.cpus.reserve(raws.size());
  for (const auto &r : raws) {
    CpuTopology::Cpu c;
    c.set_id = r.id;
    c.group = r.group;
    c.number = r.number;
    c.efficiency = r.eff;
    c.l3 = llc_map[r.llc];
    c.fast = (r.eff == max_eff);
    topo.cpus.push_back(c);
    if (c.fast)
      topo.fast_set_ids.push_back(c.set_id);
    else
      topo.eff_set_ids.push_back(c.set_id);
  }
  topo.valid = true;
  return topo;
}

// Применение к потоку-воркеру: имя, CPU sets своего класса (группой, не одним
// ядром), ideal вне ядра игры. Всё best-effort: нет API — возврат без эффекта.
inline void ApplyWorkerTopology(uint32_t index, bool fast,
                                const CpuTopology &topo, bool game_known,
                                uint32_t game_cpu_key) noexcept {
  HMODULE kern = GetModuleHandleW(L"kernel32.dll");
  if (!kern)
    return;
  HANDLE th = GetCurrentThread();
  using SetDescFn = HRESULT(WINAPI *)(HANDLE, PCWSTR);
  if (auto set_desc = reinterpret_cast<SetDescFn>(
          GetProcAddress(kern, "SetThreadDescription"))) {
    const std::wstring name = WorkerThreadName(index, fast);
    set_desc(th, name.c_str());
  }
  if (topo.valid && topo.Heterogeneous()) {
    const std::vector<uint32_t> &ids =
        fast ? topo.fast_set_ids : topo.eff_set_ids;
    // Класс из одного набора: привязка = одно ядро — запрещено, пропускаем.
    if (ids.size() >= 2) {
      using SetSetsFn = BOOL(WINAPI *)(HANDLE, ULONG *, ULONG);
      if (auto set_sets = reinterpret_cast<SetSetsFn>(
              GetProcAddress(kern, "SetThreadSelectedCpuSets"))) {
        set_sets(th, const_cast<ULONG *>(ids.data()),
                 static_cast<ULONG>(ids.size()));
      }
    }
  }
  // Быстрые воркеры не выбирают ядро игрового потока идеальным: пожелание ОС,
  // не привязка (перенести поток ОС всё равно вольна).
  const IdealProc ideal =
      ChooseIdealProcessor(fast, game_known, game_cpu_key, topo);
  if (ideal.found) {
    struct ProcNumber {
      uint16_t group;
      uint8_t number;
      uint8_t reserved = 0;
    };
    static_assert(sizeof(ProcNumber) == 4, "PROCESSOR_NUMBER is 4 bytes");
    using SetIdealFn = DWORD(WINAPI *)(HANDLE, void *, void *);
    if (auto set_ideal = reinterpret_cast<SetIdealFn>(
            GetProcAddress(kern, "SetThreadIdealProcessorEx"))) {
      ProcNumber pn{ideal.group, ideal.number, 0};
      set_ideal(th, &pn, nullptr);
    }
  }
}

// EcoQoS на время Background-задачи (THREAD_POWER_THROTTLING_EXECUTION_SPEED),
// обратно — на Default/Critical. Вызывать только при смене флага (см.
// EcoQoSSwitchNeeded). Best-effort.
inline void ApplyEcoQoS(bool background) noexcept {
  HMODULE kern = GetModuleHandleW(L"kernel32.dll");
  if (!kern)
    return;
  using SetInfoFn = BOOL(WINAPI *)(HANDLE, int, void *, ULONG);
  auto set_info = reinterpret_cast<SetInfoFn>(
      GetProcAddress(kern, "SetThreadInformation"));
  if (!set_info)
    return;
  struct PowerState {
    uint32_t version = 1;
    uint32_t control = 1; // EXECUTION_SPEED
    uint32_t state = 0;
  } st;
  st.state = background ? 1u : 0u;
  set_info(GetCurrentThread(), 3 /*ThreadPowerThrottling*/, &st, sizeof(st));
}

// Только ideal-процессор (отложенное применение, когда статистика игрового
// ядра накопилась позже старта воркеров). Best-effort.
inline void ApplyIdealProcessor(uint16_t group, uint8_t number) noexcept {
  HMODULE kern = GetModuleHandleW(L"kernel32.dll");
  if (!kern)
    return;
  struct ProcNumber {
    uint16_t group;
    uint8_t number;
    uint8_t reserved = 0;
  };
  static_assert(sizeof(ProcNumber) == 4, "PROCESSOR_NUMBER is 4 bytes");
  using SetIdealFn = DWORD(WINAPI *)(HANDLE, void *, void *);
  if (auto set_ideal = reinterpret_cast<SetIdealFn>(
          GetProcAddress(kern, "SetThreadIdealProcessorEx"))) {
    ProcNumber pn{group, number, 0};
    set_ideal(GetCurrentThread(), &pn, nullptr);
  }
}

// Ядро текущего потока как (group<<16)|number для статистики BeginTick.
inline uint32_t CurrentCpuKey() noexcept {
  PROCESSOR_NUMBER pn{};
  GetCurrentProcessorNumberEx(&pn);
  return (static_cast<uint32_t>(pn.Group) << 16) | pn.Number;
}

#else // !defined(_WIN32)

// Вне Windows (тесты логики, Linux-сборки): честный fallback — пустая
// (невалидная) топология, поведение как до задачи; Apply — no-op.
inline CpuTopology QuerySystemTopology() { return CpuTopology{}; }

inline void ApplyIdealProcessor(uint16_t, uint8_t) noexcept {}

inline void ApplyWorkerTopology(uint32_t, bool, const CpuTopology &, bool,
                                uint32_t) noexcept {}

inline void ApplyEcoQoS(bool) noexcept {}

inline uint32_t CurrentCpuKey() noexcept { return 0; }

#endif

} // namespace host
