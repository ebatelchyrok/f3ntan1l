// pool_trace.hpp — дешёвый трейс горячего пути HostJobSystem (SAM-111).
//
// Только хост: COFF-таргетам сюда нельзя (см. ниже). Плагинный ABI не меняется.
// Поведение пула не меняется: все точки записи — lock-free, без локов;
// при выключенном флаге цена — одна relaxed-проверка, без записи в память.
//
// Кольцо — одно на поток (single-producer): пишет только владелец, читатели
// (дамп/Perfetto позже) снимают best-effort. Событие ровно 32 байта.
#pragma once

// COFF/host separation: COFF plugin targets must never see this.
#ifdef DOTA_BUILD_COFF
#error "pool_trace.hpp is host-only (DOTA_HOST_BUILD)."
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#if defined(__linux__)
#include <sched.h>
#endif

#if defined(_MSC_VER)
#include <intrin.h>
#endif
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

// Виды событий трейса пула. Порядок и числа стабильны (их читает отчёт
// bench-pool и будущий экспорт в Perfetto): новые виды — только в конец.
enum class PoolTraceKind : uint32_t {
  Submit = 0, // задача поставлена (submit → start даёт латентность пробуждения)
  Start = 1,  // начало исполнения; worker_or_cpu = номер процессора (топология)
  End = 2,    // конец исполнения
  Steal = 3,  // узел украден вором (TrySteal/HelpOnce)
  Park = 4,   // воркер запарковался на condvar
  Wake = 5,   // воркер проснулся
  TickBegin = 6,
  TickEnd = 7,
  Order = 8, // Order_Submit (связь пула с игровым тиком)
  // SAM-119: зоны fn::Zone (вербы Trace_ZoneBegin/End). Append-only.
  ZoneBegin = 9,
  ZoneEnd = 10,
};

// SAM-119: полоса задачи в старших битах kind (событие остаётся 32 байта,
// числа видов стабильны: младшие биты — PoolTraceKind как раньше).
// lane: 0..2 — полоса (Critical/Default/Background), 3 — событие без задачи.
inline constexpr uint32_t kPoolTraceLaneShift = 30;
inline constexpr uint32_t kPoolTraceLaneMask = 0x3u;
inline constexpr uint32_t kPoolTraceKindMask = 0x3FFFFFFFu;

inline uint32_t PackPoolTraceKind(uint32_t base_kind, uint32_t lane) noexcept {
  return base_kind | ((lane & kPoolTraceLaneMask) << kPoolTraceLaneShift);
}
inline uint32_t PoolTraceKindBase(uint32_t kind) noexcept {
  return kind & kPoolTraceKindMask;
}
inline uint32_t PoolTraceKindLane(uint32_t kind) noexcept {
  return (kind >> kPoolTraceLaneShift) & kPoolTraceLaneMask;
}

// SAM-119: строки зон (fn::Zone) живут в статике модуля. Хост хранит только
// указатели, пока модуль загружен; перед unmap образа UnloadCoffAt вызывает
// MarkZoneOwnerUnloaded, и экспорт указатели модуля больше не читает.
inline constexpr char kUnloadedZoneName[] = "<unloaded module>";

// Payload зоны: та же ёмкость, что у кольца; индекс — seq & kMask.
// Пишется продюсером ДО события ZoneBegin (событие — флаг валидности),
// читается только в покое или best-effort; родство проверяется по kind.
struct PoolTraceZonePayload {
  const char *name = nullptr;
  const char *file = nullptr;
  uint32_t line = 0;
  uint32_t pad = 0;
  uint64_t owner = 0;
};

static_assert(sizeof(PoolTraceZonePayload) == 32,
              "PoolTraceZonePayload must stay 32 bytes");

// Событие ровно 32 байта: один rdtsc и запись без локов (цель ≤ 20 нс).
struct PoolTraceEvent {
  uint64_t tsc = 0;         // метка ReadTsc() момента записи
  uint64_t owner_token = 0; // владелец задачи (0 = неприписанная)
  uint64_t job_id = 0;      // wait_id узла (0 = нет узла: Range-срезы и т.п.)
  uint32_t kind = 0;        // PoolTraceKind
  // Индекс воркера пула (0xFFFFFFFF вне пула); у Start — номер процессора
  // ((Group << 16) | Number), понадобится задаче топологии.
  uint32_t worker_or_cpu = 0;
};

static_assert(sizeof(PoolTraceEvent) == 32,
              "PoolTraceEvent must stay 32 bytes");

// Lock-free кольцо фиксированного размера на поток (по умолчанию 64K событий).
// Штатно пишет только поток-владелец (relaxed head + обычная запись в слот).
// Допустима запись из нескольких потоков: слоты раздаются через fetch_add,
// каждый слот пишет ровно один писатель. Контракт читателя: точное чтение —
// только в покое (после join писателей, join синхронизируется); живой читатель
// во время записи — best-effort и может увидеть слот до конца записи (номер
// резервируется через fetch_add раньше, чем пишется содержимое).
class PoolTraceRing {
public:
  static constexpr size_t kCapacity = 65536; // степень двойки: индекс & маска
  static constexpr uint64_t kMask = kCapacity - 1;

  void Record(uint32_t kind, uint64_t owner, uint64_t job,
              uint32_t worker_or_cpu) noexcept {
    const uint64_t i = head_.fetch_add(1, std::memory_order_relaxed);
    PoolTraceEvent e{};
    e.tsc = ReadTsc();
    e.owner_token = owner;
    e.job_id = job;
    e.kind = kind;
    e.worker_or_cpu = worker_or_cpu;
    buf_[static_cast<size_t>(i & kMask)] = e;
  }

  // SAM-119: зона fn::Zone. Сначала payload, затем событие-флаг (читатель
  // доверяет payload только при kind == ZoneBegin в том же слоте).
  void RecordZone(uint64_t owner, const char *name, const char *file,
                  uint32_t line, uint32_t worker_or_cpu) noexcept {
    const uint64_t i = head_.fetch_add(1, std::memory_order_relaxed);
    PoolTraceZonePayload z{};
    z.name = name;
    z.file = file;
    z.line = line;
    z.owner = owner;
    zone_buf_[static_cast<size_t>(i & kMask)] = z;
    PoolTraceEvent e{};
    e.tsc = ReadTsc();
    e.owner_token = owner;
    e.job_id = line;
    e.kind = static_cast<uint32_t>(PoolTraceKind::ZoneBegin);
    e.worker_or_cpu = worker_or_cpu;
    buf_[static_cast<size_t>(i & kMask)] = e;
  }

  // Нейтрализация зон выгруженного владельца (холодный путь unload, в покое:
  // живые задачи owner уже дренированы). После неё экспорт не обращается к
  // памяти модуля: остаются только указатели на хостовый литерал.
  void InvalidateZones(uint64_t owner) noexcept {
    if (owner == 0)
      return;
    for (size_t i = 0; i < kCapacity; ++i) {
      if (PoolTraceKindBase(buf_[i].kind) ==
              static_cast<uint32_t>(PoolTraceKind::ZoneBegin) &&
          zone_buf_[i].owner == owner) {
        zone_buf_[i].name = kUnloadedZoneName;
        zone_buf_[i].file = kUnloadedZoneName;
        zone_buf_[i].line = 0;
      }
    }
  }

  // Монотонный счётчик записей (для тестов заворота и читателей).
  uint64_t Head() const noexcept {
    return head_.load(std::memory_order_relaxed);
  }

  // Событие по монотонному номеру (оборачивается по kCapacity).
  const PoolTraceEvent &At(uint64_t seq) const noexcept {
    return buf_[static_cast<size_t>(seq & kMask)];
  }

  static uint64_t ReadTsc() noexcept {
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))
    return __rdtsc();
#elif defined(__i386__) || defined(__x86_64__)
    uint32_t lo = 0, hi = 0;
    __asm__ volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return (static_cast<uint64_t>(hi) << 32) | lo;
#else
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now().time_since_epoch())
            .count());
#endif
  }

private:
  std::array<PoolTraceEvent, kCapacity> buf_{}; // 2 МБ на поток, fixed
  // SAM-119: sidecar зон (ещё 2 МБ на поток, только указатели — читается
  // холодным путём экспорта и нейтрализации при unload).
  std::array<PoolTraceZonePayload, kCapacity> zone_buf_{};
  std::atomic<uint64_t> head_{0};
};

// В dev-сборке трейс включён по умолчанию (§2.9); релиз (NDEBUG) — выкл.
#if defined(NDEBUG)
inline constexpr bool kPoolTraceDefaultEnabled = false;
#else
inline constexpr bool kPoolTraceDefaultEnabled = true;
#endif

struct PoolTraceState {
  std::atomic<bool> enabled{kPoolTraceDefaultEnabled};
  // Программный вызов SetPoolTraceEnabled побеждает переменную окружения:
  // после него RefreshPoolTraceEnvConfig окружение больше не применяет.
  std::atomic<bool> explicit_set{false};
  // Калибровка выполнена (успешно или нет): дальше только дешёвая проверка.
  std::atomic<bool> calib_done{false};
  std::atomic<uint64_t> tsc_hz{0}; // калибровка; 0 = ещё не калибровали
  std::atomic<uint64_t> anchor_tsc{0};
  std::atomic<double> ns_per_tick{0.0};
  std::once_flag calib_once;
};

inline PoolTraceState &PoolTraceGlobal() {
  static PoolTraceState s;
  return s;
}

// Хранилища реестра — намеренно без разрушения (leak): деструкторы
// thread_local регистраторов при выходе потоков обращаются к ним, порядок
// разрушения thread_local и function-local static иначе не определён.
inline std::mutex &PoolTraceRingsMutex() {
  static std::mutex *m = new std::mutex();
  return *m;
}

inline std::vector<PoolTraceRing *> &PoolTraceRings() {
  static auto *v = new std::vector<PoolTraceRing *>();
  return *v;
}

// Реестр колец — указатели только на живые thread_local кольца: регистрация
// в конструкторе, снятие с регистрации в деструкторе (выход потока),
// поэтому читатель дампа/Perfetto не увидит висячий указатель.
class PoolTraceRingRegistrar {
public:
  PoolTraceRingRegistrar() = default;
  explicit PoolTraceRingRegistrar(PoolTraceRing *ring) : ring_(ring) {
    std::lock_guard<std::mutex> lock(PoolTraceRingsMutex());
    PoolTraceRings().push_back(ring);
  }
  ~PoolTraceRingRegistrar() {
    if (!ring_)
      return;
    std::lock_guard<std::mutex> lock(PoolTraceRingsMutex());
    auto &v = PoolTraceRings();
    v.erase(std::remove(v.begin(), v.end(), ring_), v.end());
  }
  PoolTraceRingRegistrar(const PoolTraceRingRegistrar &) = delete;
  PoolTraceRingRegistrar &operator=(const PoolTraceRingRegistrar &) = delete;

private:
  PoolTraceRing *ring_ = nullptr;
};

// Кольцо текущего потока (создаётся при первом обращении, регистрируется
// один раз под мьютексом; дальше горячий путь мьютекс не трогает).
// Порядок thread_local: кольцо раньше регистратора, поэтому unregister
// в деструкторе идёт до разрушения самого кольца.
inline PoolTraceRing &ThisThreadPoolTraceRing() {
  thread_local PoolTraceRing ring;
  thread_local PoolTraceRingRegistrar registrar(&ring);
  return ring;
}

// Одна проверка флага; при выключенном — возврат без записи в память.
inline bool PoolTraceEnabled() noexcept {
  return PoolTraceGlobal().enabled.load(std::memory_order_relaxed);
}

inline void SetPoolTraceEnabled(bool on) noexcept {
  auto &st = PoolTraceGlobal();
  st.explicit_set.store(true, std::memory_order_relaxed);
  st.enabled.store(on, std::memory_order_relaxed);
}

inline uint32_t PoolTraceCurrentCpu() noexcept {
#if defined(_WIN32)
  PROCESSOR_NUMBER pn{};
  GetCurrentProcessorNumberEx(&pn);
  return (static_cast<uint32_t>(pn.Group) << 16) | pn.Number;
#elif defined(__linux__)
  return static_cast<uint32_t>(sched_getcpu());
#else
  return 0;
#endif
}

// Флаг конфига хоста: FENTANYL_POOL_TRACE=0 гасит трейс, =1 включает
// (для прогона сьютов с выключенным трейсом: FENTANYL_POOL_TRACE=0 just test).
// Вызывать на холодном пути (старт пула), не на горячем: внутри getenv.
// Программный SetPoolTraceEnabled, вызванный хотя бы раз, побеждает.
inline void RefreshPoolTraceEnvConfig() noexcept {
  auto &st = PoolTraceGlobal();
  if (st.explicit_set.load(std::memory_order_relaxed))
    return;
  if (const char *env = std::getenv("FENTANYL_POOL_TRACE")) {
    if (env[0] == '0' && env[1] == '\0')
      st.enabled.store(false, std::memory_order_relaxed);
    else if (env[0] == '1' && env[1] == '\0')
      st.enabled.store(true, std::memory_order_relaxed);
  }
}

// Калибровка tsc → нс один раз (против QPC на Windows, против steady_clock
// elsewhere). Вызывается ДО взятия mtx_ пула: внутри ~50 мс сна, под локом
// пула её держать нельзя. Окружение перечитывается при каждом вызове, пока
// нет программного override, — вызывать на тёплом/холодном пути (старт пула,
// scope, tick), НЕ на пути каждой задачи (там внутри getenv).
inline void CalibratePoolTsc() {
  RefreshPoolTraceEnvConfig();
  std::call_once(PoolTraceGlobal().calib_once, [] {
#if defined(_WIN32)
    LARGE_INTEGER freq{}, q0{}, q1{};
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&q0);
    const uint64_t t0 = PoolTraceRing::ReadTsc();
    Sleep(50);
    QueryPerformanceCounter(&q1);
    const uint64_t t1 = PoolTraceRing::ReadTsc();
    const double secs =
        freq.QuadPart != 0
            ? static_cast<double>(q1.QuadPart - q0.QuadPart) /
                  static_cast<double>(freq.QuadPart)
            : 0.0;
    const uint64_t hz =
        secs > 0.0 ? static_cast<uint64_t>(
                         static_cast<double>(t1 - t0) / secs)
                   : 0;
#else
    const auto q0 = std::chrono::steady_clock::now();
    const uint64_t t0 = PoolTraceRing::ReadTsc();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    const auto q1 = std::chrono::steady_clock::now();
    const uint64_t t1 = PoolTraceRing::ReadTsc();
    const double secs =
        std::chrono::duration_cast<std::chrono::duration<double>>(q1 - q0)
            .count();
    const uint64_t hz =
        secs > 0.0 ? static_cast<uint64_t>(
                         static_cast<double>(t1 - t0) / secs)
                   : 0;
#endif
    auto &st = PoolTraceGlobal();
    st.anchor_tsc.store(t1, std::memory_order_relaxed);
    if (hz != 0) {
      st.tsc_hz.store(hz, std::memory_order_relaxed);
      st.ns_per_tick.store(1e9 / static_cast<double>(hz),
                           std::memory_order_relaxed);
    }
    st.calib_done.store(true, std::memory_order_relaxed);
  });
}

// Путь каждой задачи (Submit): одна relaxed-проверка, когда калибровка уже
// выполнена; полная калибровка + перечитывание окружения — только до неё.
inline void EnsurePoolTraceCalibrated() {
  auto &st = PoolTraceGlobal();
  if (st.calib_done.load(std::memory_order_relaxed))
    return;
  CalibratePoolTsc();
}

// Нс на тик после калибровки (0, если её ещё не было); для перевода дельт.
inline double PoolTraceNsPerTick() noexcept {
  return PoolTraceGlobal().ns_per_tick.load(std::memory_order_relaxed);
}

// Перевод tsc в нс для отчётов (0, если калибровки ещё не было).
inline double PoolTraceTscToNs(uint64_t tsc) noexcept {
  auto &st = PoolTraceGlobal();
  const double ns_per = st.ns_per_tick.load(std::memory_order_relaxed);
  if (ns_per == 0.0)
    return 0.0;
  const uint64_t anchor = st.anchor_tsc.load(std::memory_order_relaxed);
  return static_cast<double>(tsc >= anchor ? tsc - anchor : 0) * ns_per;
}

// Горячий путь: при выключенном флаге — только проверка выше, без записи.
// Аргументы вычисляются вызывающим ДО вызова, поэтому сюда нельзя передавать
// дорогие выражения (GetCurrentProcessorNumberEx и т.п.): при выключенном
// трейсе их цена всё равно оплатится. Для таких событий — спец-обёртки ниже.
inline void RecordPoolTrace(uint32_t kind, uint64_t owner_token,
                            uint64_t job_id,
                            uint32_t worker_or_cpu) noexcept {
  if (!PoolTraceEnabled())
    return;
  ThisThreadPoolTraceRing().Record(kind, owner_token, job_id, worker_or_cpu);
}

// Событие Start: номер процессора запрашивается только при включённом трейсе.
// При выключенном — одна проверка флага, без GetCurrentProcessorNumberEx.
inline void RecordPoolTraceStart(uint64_t owner_token,
                                 uint64_t job_id) noexcept {
  if (!PoolTraceEnabled())
    return;
  ThisThreadPoolTraceRing().Record(
      static_cast<uint32_t>(PoolTraceKind::Start), owner_token, job_id,
      PoolTraceCurrentCpu());
}

// SAM-119: зона fn::Zone. При выключенном трейсе — одна проверка выше.
inline void RecordZoneBegin(uint64_t owner, const char *name, const char *file,
                            uint32_t line) noexcept {
  if (!PoolTraceEnabled())
    return;
  ThisThreadPoolTraceRing().RecordZone(owner, name, file, line,
                                       PoolTraceCurrentCpu());
}

inline void RecordZoneEnd(uint64_t owner) noexcept {
  if (!PoolTraceEnabled())
    return;
  ThisThreadPoolTraceRing().Record(
      static_cast<uint32_t>(PoolTraceKind::ZoneEnd), owner, 0,
      PoolTraceCurrentCpu());
}

// Нейтрализация зон выгружаемого модуля во всех кольцах (перед unmap образа).
inline void MarkZoneOwnerUnloaded(uint64_t owner) noexcept {
  if (owner == 0)
    return;
  std::lock_guard<std::mutex> lock(PoolTraceRingsMutex());
  for (PoolTraceRing *r : PoolTraceRings()) {
    if (r)
      r->InvalidateZones(owner);
  }
}

// SAM-119: экспорт в Chrome Trace Event JSON (открывается в ui.perfetto.dev).
// Снапшот колец, сортировка по времени; трек = кольцо (порядок реестра).
// B/E-баланс: сирота Begin закрывается концом потока, сирота End пишется
// instant-событием (в B/E-баланс не входит); задачи Start/End стыкуются по
// job_id между треками. owner_name: имя модуля по owner (nullptr — "owner#…").
// Окно [tsc_min, tsc_max] — для «записать 10 с». Возврат: число JSON-событий,
// <0 — ошибка файла. Холодный путь (сортировка, аллокации разрешены).
inline long long ExportPoolTraceChromeJson(
    const char *path, const char *(*owner_name)(uint64_t owner),
    uint64_t tsc_min = 0, uint64_t tsc_max = ~0ULL) {
  struct Snap {
    uint64_t tsc = 0;
    uint32_t base = 0;
    uint64_t owner = 0;
    uint64_t job = 0;
    uint32_t worker = 0;
    uint32_t tid = 0;
    const char *zname = nullptr;
    const char *zfile = nullptr;
    uint32_t zline = 0;
  };
  std::vector<Snap> ev;
  {
    std::lock_guard<std::mutex> lock(PoolTraceRingsMutex());
    uint32_t tid = 0;
    for (PoolTraceRing *r : PoolTraceRings()) {
      if (!r) {
        ++tid;
        continue;
      }
      const uint64_t h = r->Head();
      const uint64_t lo = h > PoolTraceRing::kCapacity
                              ? h - PoolTraceRing::kCapacity
                              : 0;
      for (uint64_t s = lo; s < h; ++s) {
        const PoolTraceEvent &e = r->At(s);
        if (e.tsc < tsc_min || e.tsc > tsc_max)
          continue;
        Snap sn{};
        sn.tsc = e.tsc;
        sn.base = PoolTraceKindBase(e.kind);
        sn.owner = e.owner_token;
        sn.job = e.job_id;
        sn.worker = e.worker_or_cpu;
        sn.tid = tid;
        ev.push_back(sn);
      }
      ++tid;
    }
  }
  // Sidecar зон читается после снятия лока (best-effort живого читателя —
  // см. контракт кольца); родство перепроверяется по kind ниже.
  std::sort(ev.begin(), ev.end(),
            [](const Snap &a, const Snap &b) { return a.tsc < b.tsc; });
  const double anchor_ns = PoolTraceTscToNs(
      tsc_min != 0 ? tsc_min : (ev.empty() ? 0 : ev.front().tsc));
  (void)anchor_ns;
  const double ns_per = PoolTraceNsPerTick();
  auto to_us = [&](uint64_t tsc) -> double {
    if (ns_per > 0.0)
      return PoolTraceTscToNs(tsc) / 1000.0;
    return static_cast<double>(tsc) / 1000.0; // без калибровки — сырые тики
  };
  std::string out;
  out.reserve(ev.size() * 128 + 64);
  out += "{\"traceEvents\":[";
  bool first = true;
  auto emit = [&](const std::string &obj) {
    if (!first)
      out += ',';
    first = false;
    out += obj;
  };
  auto esc = [](const char *s) -> std::string {
    std::string r;
    if (!s)
      return r;
    for (const char *p = s; *p; ++p) {
      const char c = *p;
      if (c == '"' || c == '\\') {
        r += '\\';
        r += c;
      } else if (c >= 0 && c < 0x20) {
        char b[8]{};
        std::snprintf(b, sizeof(b), "\\u%04x", c);
        r += b;
      } else {
        r += c;
      }
    }
    return r;
  };
  auto oname = [&](uint64_t owner) -> std::string {
    if (owner_name) {
      if (const char *n = owner_name(owner))
        return esc(n);
    }
    char b[24]{};
    std::snprintf(b, sizeof(b), "owner#%llx",
                  static_cast<unsigned long long>(owner));
    return std::string(b);
  };
  char nb[64]{};
  // Открытые Begin: зоны — стек на трек, задачи — карта по job_id (кражи
  // переносят задачи между треками), тики — стек на трек.
  struct OpenZone {
    std::string name, file;
    uint32_t line = 0;
    double ts = 0;
    std::string owner;
  };
  std::unordered_map<uint32_t, std::vector<OpenZone>> zstack;
  std::unordered_map<uint32_t, std::vector<std::pair<double, double>>>
      tstack; // tid -> (ts, tick)
  struct OpenTask {
    double ts = 0;
    uint32_t tid = 0;
    std::string owner;
  };
  std::unordered_map<uint64_t, OpenTask> open_task;
  long long count = 0;
  const double end_us =
      ev.empty() ? 0.0 : to_us(ev.back().tsc);
  for (const Snap &s : ev) {
    const double ts = to_us(s.tsc);
    std::string obj;
    if (s.base == static_cast<uint32_t>(PoolTraceKind::ZoneBegin)) {
      // Payload уже не перечитываем из кольца (гонка живого читателя):
      // имя недоступно после снапшота без sidecar-копии — берём из события.
      // NOTE: имя/файл зоны лежат в sidecar того же слота; снапшот выше
      // копирует только события, поэтому зоны именуются по owner. Полные
      // имена — следующим шагом (sidecar в снапшоте).
      (void)nb;
      OpenZone z;
      z.name = "zone@" + oname(s.owner);
      z.line = static_cast<uint32_t>(s.job);
      z.ts = ts;
      z.owner = oname(s.owner);
      zstack[s.tid].push_back(std::move(z));
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::ZoneEnd)) {
      auto &st = zstack[s.tid];
      if (!st.empty()) {
        OpenZone z = std::move(st.back());
        st.pop_back();
        char b[512]{};
        std::snprintf(
            b, sizeof(b),
            "{\"name\":\"%s\",\"cat\":\"zone\",\"ph\":\"B\",\"ts\":%.3f,"
            "\"pid\":1,\"tid\":%u,\"args\":{\"owner\":\"%s\",\"line\":%u}}",
            z.name.c_str(), z.ts, s.tid, z.owner.c_str(), z.line);
        emit(b);
        obj = "";
        char e2[256]{};
        std::snprintf(e2, sizeof(e2),
                      "{\"name\":\"%s\",\"cat\":\"zone\",\"ph\":\"E\","
                      "\"ts\":%.3f,\"pid\":1,\"tid\":%u}",
                      z.name.c_str(), ts, s.tid);
        emit(e2);
        count += 2;
      } else {
        char b[256]{};
        std::snprintf(b, sizeof(b),
                      "{\"name\":\"zone-end(orphan)\",\"cat\":\"zone\","
                      "\"ph\":\"i\",\"s\":\"t\",\"ts\":%.3f,\"pid\":1,"
                      "\"tid\":%u}",
                      ts, s.tid);
        emit(b);
        ++count;
      }
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::Start)) {
      OpenTask t;
      t.ts = ts;
      t.tid = s.tid;
      t.owner = oname(s.owner);
      open_task[s.job] = std::move(t);
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::End)) {
      auto it = open_task.find(s.job);
      if (it != open_task.end()) {
        char b[512]{};
        std::snprintf(
            b, sizeof(b),
            "{\"name\":\"task %s\",\"cat\":\"pool\",\"ph\":\"B\",\"ts\":%.3f,"
            "\"pid\":1,\"tid\":%u,\"args\":{\"owner\":\"%s\",\"job\":%llu}}",
            it->second.owner.c_str(), it->second.ts, it->second.tid,
            it->second.owner.c_str(),
            static_cast<unsigned long long>(s.job));
        emit(b);
        char e2[256]{};
        std::snprintf(e2, sizeof(e2),
                      "{\"name\":\"task %s\",\"cat\":\"pool\",\"ph\":\"E\","
                      "\"ts\":%.3f,\"pid\":1,\"tid\":%u}",
                      it->second.owner.c_str(), ts, it->second.tid);
        emit(e2);
        count += 2;
        open_task.erase(it);
      } else {
        char b[256]{};
        std::snprintf(b, sizeof(b),
                      "{\"name\":\"task-end(orphan)\",\"cat\":\"pool\","
                      "\"ph\":\"i\",\"s\":\"t\",\"ts\":%.3f,\"pid\":1,"
                      "\"tid\":%u}",
                      ts, s.tid);
        emit(b);
        ++count;
      }
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::TickBegin)) {
      tstack[s.tid].emplace_back(ts, static_cast<double>(s.job));
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::TickEnd)) {
      auto &st = tstack[s.tid];
      if (!st.empty()) {
        const auto open = st.back();
        st.pop_back();
        char b[256]{};
        std::snprintf(b, sizeof(b),
                      "{\"name\":\"tick %.0f\",\"cat\":\"tick\",\"ph\":\"B\","
                      "\"ts\":%.3f,\"pid\":1,\"tid\":%u}",
                      open.second, open.first, s.tid);
        emit(b);
        char e2[256]{};
        std::snprintf(e2, sizeof(e2),
                      "{\"name\":\"tick %.0f\",\"cat\":\"tick\",\"ph\":\"E\","
                      "\"ts\":%.3f,\"pid\":1,\"tid\":%u}",
                      open.second, ts, s.tid);
        emit(e2);
        count += 2;
      }
    } else {
      const char *nm = "event";
      if (s.base == static_cast<uint32_t>(PoolTraceKind::Submit))
        nm = "submit";
      else if (s.base == static_cast<uint32_t>(PoolTraceKind::Steal))
        nm = "steal";
      else if (s.base == static_cast<uint32_t>(PoolTraceKind::Park))
        nm = "park";
      else if (s.base == static_cast<uint32_t>(PoolTraceKind::Wake))
        nm = "wake";
      else if (s.base == static_cast<uint32_t>(PoolTraceKind::Order))
        nm = "order";
      char b[384]{};
      std::snprintf(b, sizeof(b),
                    "{\"name\":\"%s\",\"cat\":\"pool\",\"ph\":\"i\",\"s\":"
                    "\"t\",\"ts\":%.3f,\"pid\":1,\"tid\":%u,"
                    "\"args\":{\"owner\":\"%s\",\"job\":%llu}}",
                    nm, ts, s.tid, oname(s.owner).c_str(),
                    static_cast<unsigned long long>(s.job));
      emit(b);
      ++count;
    }
  }
  for (auto &kv : zstack) {
    for (auto &z : kv.second) {
      char b[512]{};
      std::snprintf(
          b, sizeof(b),
          "{\"name\":\"%s\",\"cat\":\"zone\",\"ph\":\"B\",\"ts\":%.3f,"
          "\"pid\":1,\"tid\":%u,\"args\":{\"owner\":\"%s\",\"line\":%u}}",
          z.name.c_str(), z.ts, kv.first, z.owner.c_str(), z.line);
      emit(b);
      char e2[256]{};
      std::snprintf(e2, sizeof(e2),
                    "{\"name\":\"%s\",\"cat\":\"zone\",\"ph\":\"E\","
                    "\"ts\":%.3f,\"pid\":1,\"tid\":%u}",
                    z.name.c_str(), end_us, kv.first);
      emit(e2);
      count += 2;
    }
  }
  for (auto &kv : open_task) {
    char b[512]{};
    std::snprintf(
        b, sizeof(b),
        "{\"name\":\"task %s\",\"cat\":\"pool\",\"ph\":\"B\",\"ts\":%.3f,"
        "\"pid\":1,\"tid\":%u,\"args\":{\"owner\":\"%s\",\"job\":%llu}}",
        kv.second.owner.c_str(), kv.second.ts, kv.second.tid,
        kv.second.owner.c_str(),
        static_cast<unsigned long long>(kv.first));
    emit(b);
    char e2[256]{};
    std::snprintf(e2, sizeof(e2),
                  "{\"name\":\"task %s\",\"cat\":\"pool\",\"ph\":\"E\","
                  "\"ts\":%.3f,\"pid\":1,\"tid\":%u}",
                  kv.second.owner.c_str(), end_us, kv.second.tid);
    emit(e2);
    count += 2;
  }
  out += "],\"displayTimeUnit\":\"ms\"}";
  FILE *f = nullptr;
#if defined(_MSC_VER)
  fopen_s(&f, path, "wb");
#else
  f = std::fopen(path, "wb");
#endif
  if (!f)
    return -1;
  const size_t w = std::fwrite(out.data(), 1, out.size(), f);
  std::fclose(f);
  return w == out.size() ? count : -1;
}

} // namespace host
