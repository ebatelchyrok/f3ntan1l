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
  Park = 4,   // воркер запарковался на WaitOnAddress
  Wake = 5,   // воркер проснулся
  TickBegin = 6,
  TickEnd = 7,
  Order = 8, // Order_Submit (связь пула с игровым тиком)
  // SAM-119: зоны fn::Zone (вербы Trace_ZoneBegin/End). Append-only.
  ZoneBegin = 9,
  ZoneEnd = 10,
  // SAM-117: решение governor (Decide раз в 16 тиков). job_id = средний тик
  // окна (нс), worker_or_cpu = (from << 16) | to (активных воркеров было/стало).
  Governor = 11,
};

// SAM-119: полоса задачи в старших битах kind (событие остаётся 32 байта,
// числа видов стабильны: младшие биты — PoolTraceKind как раньше).
// lane: 0..2 — полоса (Critical/Default/Background), 3 — событие без задачи.
inline constexpr uint32_t kPoolTraceLaneShift = 30;
inline constexpr uint32_t kPoolTraceLaneMask = 0x3u;
inline constexpr uint32_t kPoolTraceKindMask = 0x3FFFFFFFu;
// Полоса «без задачи» (тики, ордера, парковки, зоны): события не полосы.
inline constexpr uint32_t kPoolTraceNoLane = 3;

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

// Предел копии строки зоны в снапшоте экспорта: указатель пришёл из модуля,
// NUL-терминатор за образом не гарантирован — читаем не дальше капа.
inline constexpr size_t kZoneStrCap = 1024;

inline size_t PoolTraceBoundedLen(const char *s, size_t cap) noexcept {
  if (!s)
    return 0;
  size_t n = 0;
  while (n < cap && s[n] != '\0')
    ++n;
  return n;
}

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

  // kind — уже упакованный (см. PackPoolTraceKind): обёртки RecordPoolTrace*
  // пакуют полосу сами, напрямую сюда передают базовый вид — он читается как
  // lane 0. Читатели всегда маскируют вид через PoolTraceKindBase().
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
    e.kind = PackPoolTraceKind(static_cast<uint32_t>(PoolTraceKind::ZoneBegin),
                               kPoolTraceNoLane);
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

  // Sidecar зоны того же слота. Валиден, только если At(seq) — ZoneBegin
  // того же owner (проверяет экспорт); после MarkZoneOwnerUnloaded — хостовые
  // литералы, чтение безопасно без выгруженного модуля.
  const PoolTraceZonePayload &ZoneAt(uint64_t seq) const noexcept {
    return zone_buf_[static_cast<size_t>(seq & kMask)];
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
// Полоса clamp-ится к 0..2 (мусор — в Default, как ClampLane пула), чтобы
// чужие биты не уехали в старшие биты kind.
inline void RecordPoolTrace(uint32_t kind, uint64_t owner_token,
                            uint64_t job_id, uint32_t worker_or_cpu,
                            uint32_t lane = kPoolTraceNoLane) noexcept {
  if (!PoolTraceEnabled())
    return;
  if (lane != kPoolTraceNoLane && lane > 2)
    lane = 1;
  ThisThreadPoolTraceRing().Record(PackPoolTraceKind(kind, lane), owner_token,
                                   job_id, worker_or_cpu);
}

// Событие Start: номер процессора запрашивается только при включённом трейсе.
// При выключенном — одна проверка флага, без GetCurrentProcessorNumberEx.
inline void RecordPoolTraceStart(uint64_t owner_token, uint64_t job_id,
                                 uint32_t lane = kPoolTraceNoLane) noexcept {
  if (!PoolTraceEnabled())
    return;
  if (lane != kPoolTraceNoLane && lane > 2)
    lane = 1;
  ThisThreadPoolTraceRing().Record(
      PackPoolTraceKind(static_cast<uint32_t>(PoolTraceKind::Start), lane),
      owner_token, job_id, PoolTraceCurrentCpu());
}

// Событие End с полосой задачи (стыковка со Start — по (job, tid) в экспорте).
inline void RecordPoolTraceEnd(uint64_t owner_token, uint64_t job_id,
                               uint32_t lane = kPoolTraceNoLane) noexcept {
  if (!PoolTraceEnabled())
    return;
  if (lane != kPoolTraceNoLane && lane > 2)
    lane = 1;
  ThisThreadPoolTraceRing().Record(
      PackPoolTraceKind(static_cast<uint32_t>(PoolTraceKind::End), lane),
      owner_token, job_id, PoolTraceCurrentCpu());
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
      PackPoolTraceKind(static_cast<uint32_t>(PoolTraceKind::ZoneEnd),
                        kPoolTraceNoLane),
      owner, 0, PoolTraceCurrentCpu());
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

// SAM-147: счётчики пула для оверлея Perf и тестов. Горячий путь — дешёвые
// relaxed-инкременты в точках, где трейс уже пишется (поведение пула не
// меняется); чтение — только холодным путём (оверлей при открытой странице,
// тесты). Нулевая стоимость снапшота, когда окно закрыто: сам Snapshot
// вызывается только из RenderPerfPage.
struct PoolTraceCountersSnapshot {
  uint64_t steals = 0;             // успешные кражи (TrySteal вернул узел)
  uint64_t parks = 0;              // входы в ParkWorker (сон на announce_)
  uint64_t wakes = 0;              // выходы из ParkWorker (возврат WaitOnAddress)
  uint64_t injector_overflows = 0; // отказы admission (резерв очереди не взят:
                                   // дек полон / лимит max_queued, см. SAM-121)
};

struct PoolTraceCounters {
  std::atomic<uint64_t> steals{0};
  std::atomic<uint64_t> parks{0};
  std::atomic<uint64_t> wakes{0};
  std::atomic<uint64_t> injector_overflows{0};

  void RecordSteal() noexcept {
    steals.fetch_add(1, std::memory_order_relaxed);
  }
  void RecordPark() noexcept {
    parks.fetch_add(1, std::memory_order_relaxed);
  }
  void RecordWake() noexcept { wakes.fetch_add(1, std::memory_order_relaxed); }
  void RecordInjectorOverflow() noexcept {
    injector_overflows.fetch_add(1, std::memory_order_relaxed);
  }
  PoolTraceCountersSnapshot Snapshot() const noexcept {
    PoolTraceCountersSnapshot s{};
    s.steals = steals.load(std::memory_order_relaxed);
    s.parks = parks.load(std::memory_order_relaxed);
    s.wakes = wakes.load(std::memory_order_relaxed);
    s.injector_overflows = injector_overflows.load(std::memory_order_relaxed);
    return s;
  }
};

// SAM-147: сырое событие для чистого билдера таймингов (ниже). Прод-вызов
// заполняет из скана колец, тесты — синтетикой с точными tsc.
struct PoolTraceSampleEvent {
  uint64_t tsc = 0;
  uint32_t base = 0; // PoolTraceKind без полосы (см. PoolTraceKindBase)
  uint64_t owner = 0;
  uint64_t job = 0; // ключ стыковки Start/End (wait_id или адрес Range-узла)
};

// SAM-147: тайминги одного owner за окно: задачи, суммарный CPU, p50/p99
// длительностей задач.
struct PoolTraceOwnerTiming {
  uint64_t tasks = 0;
  uint64_t cpu_ns = 0;
  uint64_t p50_ns = 0;
  uint64_t p99_ns = 0;
};

// Nearest-rank процентиль по отсортированному массиву (пустой — 0).
inline uint64_t PoolTracePercentile(const uint64_t *sorted, size_t n,
                                    double q) noexcept {
  if (!sorted || n == 0)
    return 0;
  if (q < 0.0)
    q = 0.0;
  if (q > 1.0)
    q = 1.0;
  size_t rank = static_cast<size_t>(q * static_cast<double>(n) + 0.999999);
  if (rank < 1)
    rank = 1;
  if (rank > n)
    rank = n;
  return sorted[rank - 1];
}

// Чистый билдер таймингов по owner: пары Start/End стыкуются по (owner, job)
// (сирота End отбрасывается, повторный Start перезатирает сироту Begin),
// TickBegin считает тики окна. Детерминирован: тесты кормят синтетикой.
inline void BuildPoolTraceTimings(const PoolTraceSampleEvent *ev, size_t n,
                                  double ns_per_tick,
                                  std::unordered_map<uint64_t, PoolTraceOwnerTiming> &out,
                                  uint64_t *out_ticks) {
  out.clear();
  if (out_ticks)
    *out_ticks = 0;
  if (!ev || n == 0 || ns_per_tick <= 0.0)
    return;
  struct Key {
    uint64_t owner = 0;
    uint64_t job = 0;
    bool operator==(const Key &o) const noexcept {
      return owner == o.owner && job == o.job;
    }
  };
  struct KeyHash {
    size_t operator()(const Key &k) const noexcept {
      return static_cast<size_t>(k.job ^ (k.owner * 0x9E3779B97F4A7C15ULL));
    }
  };
  std::unordered_map<Key, uint64_t, KeyHash> open;
  std::unordered_map<uint64_t, std::vector<uint64_t>> durs;
  uint64_t ticks = 0;
  for (size_t i = 0; i < n; ++i) {
    if (ev[i].base == static_cast<uint32_t>(PoolTraceKind::Start)) {
      open[{ev[i].owner, ev[i].job}] = ev[i].tsc;
    } else if (ev[i].base == static_cast<uint32_t>(PoolTraceKind::End)) {
      auto it = open.find({ev[i].owner, ev[i].job});
      if (it == open.end())
        continue; // сирота End — отбросить
      const uint64_t t0 = it->second;
      open.erase(it);
      if (ev[i].tsc < t0)
        continue;
      const uint64_t dur_ns = static_cast<uint64_t>(
          static_cast<double>(ev[i].tsc - t0) * ns_per_tick);
      durs[ev[i].owner].push_back(dur_ns);
    } else if (ev[i].base == static_cast<uint32_t>(PoolTraceKind::TickBegin)) {
      ++ticks;
    }
  }
  if (out_ticks)
    *out_ticks = ticks;
  for (auto &kv : durs) {
    auto &vec = kv.second;
    std::sort(vec.begin(), vec.end());
    PoolTraceOwnerTiming t{};
    t.tasks = vec.size();
    uint64_t sum = 0;
    for (uint64_t d : vec)
      sum += d;
    t.cpu_ns = sum;
    t.p50_ns = PoolTracePercentile(vec.data(), vec.size(), 0.5);
    t.p99_ns = PoolTracePercentile(vec.data(), vec.size(), 0.99);
    out[kv.first] = t;
  }
}

// SAM-147: строка таблицы оверлея по одному owner (плагину). Тайминги — из
// BuildPoolTraceTimings по окну трейса, остальное — живой учёт хоста.
struct PoolTraceOwnerRow {
  uint64_t owner = 0;
  uint64_t tasks = 0;          // задач в окне трейса
  double cpu_per_tick_ns = 0;  // cpu_ns окна / тики окна
  uint64_t p50_ns = 0;
  uint64_t p99_ns = 0;
  uint32_t queued[3] = {0, 0, 0}; // задачи в очереди по полосам (живой счёт)
  uint64_t admission_rejects = 0; // отказы admission суммарно по полосам
  uint64_t late = 0;       // задач выполнено после дедлайна (SAM-163, R-03)
  uint64_t late_ticks = 0; // суммарное опоздание в тиках (SAM-163, R-03)
  uint64_t deferred = 0; // pending main-tick continuations (пойдут в след. тик)
  uint64_t quota_used = 0;   // байты квоты модуля (0 — owner без модуля)
  uint64_t quota_limit = 0;
  bool over_budget = false; // cpu_per_tick_ns > tick_budget_ns
};

// SAM-147: снапшот страницы Perf. Собирается только при открытой странице
// (RenderPerfPage, кэш 500мс) — при закрытой стоимость нулевая.
struct PoolTraceOwnersSnapshot {
  std::vector<PoolTraceOwnerRow> rows; // по cpu_per_tick desc
  PoolTraceCountersSnapshot counters;
  uint64_t pool_tick = 0;
  uint64_t tick_budget_ns = 0;
  uint64_t arena_used = 0; // глобальная арена хоста (общая для всех строк)
  uint64_t arena_cap = 0;
};

// SAM-119: экспорт в Chrome Trace Event JSON (открывается в ui.perfetto.dev).
// Снапшот колец и sidecar зон, сортировка по времени; трек = кольцо (порядок
// реестра). Длительности — X-событиями (ts начала + dur): файл идёт по
// времени, вложенность и кражи между треками порядок не ломают. Сирота Begin
// закрывается последним событием своего трека, сирота End пишется
// instant-событием; задачи Start/End стыкуются по (job, tid)
// (у Range-узлов job_id — адрес узла, см. RunNode: wait_id у них общий 0;
// один узел срезами идёт сразу на нескольких треках — один job недостаточен).
// Имена треков — метаданными thread_name (ph:"M"): трек с тиками — "game",
// остальные — "worker-N". owner_name: имя модуля по owner (nullptr —
// "owner#…"). Окно [tsc_min, tsc_max] — для «записать 10 с». Возврат: число
// JSON-событий, <0 — ошибка файла. Холодный путь (сортировка, аллокации
// разрешены).
inline long long ExportPoolTraceChromeJson(
    const char *path, const char *(*owner_name)(uint64_t owner),
    uint64_t tsc_min = 0, uint64_t tsc_max = ~0ULL) {
  struct Snap {
    uint64_t tsc = 0;
    uint32_t base = 0;
    uint32_t lane = kPoolTraceNoLane;
    uint64_t owner = 0;
    uint64_t job = 0;
    uint32_t worker = 0;
    uint32_t tid = 0;
    // Копия строк sidecar (под тем же локом, родство — по kind+owner):
    // MarkZoneOwnerUnloaded идёт под тем же локом до unmap, поэтому копия
    // переживает выгрузку модуля; живое чтение — best-effort по контракту.
    std::string zname;
    std::string zfile;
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
        sn.lane = PoolTraceKindLane(e.kind);
        sn.owner = e.owner_token;
        sn.job = e.job_id;
        sn.worker = e.worker_or_cpu;
        sn.tid = tid;
        if (sn.base == static_cast<uint32_t>(PoolTraceKind::ZoneBegin)) {
          const PoolTraceZonePayload &z = r->ZoneAt(s);
          if (z.owner == e.owner_token) {
            // Нуллы — только у гонки живого читателя; экспорт их переживает.
            // Копия ограниченная: строка модуля может быть без NUL — дальше
            // капа не читаем.
            if (z.name)
              sn.zname.assign(z.name, PoolTraceBoundedLen(z.name, kZoneStrCap));
            if (z.file)
              sn.zfile.assign(z.file, PoolTraceBoundedLen(z.file, kZoneStrCap));
            sn.zline = z.line;
          }
        }
        ev.push_back(sn);
      }
      ++tid;
    }
  }
  std::sort(ev.begin(), ev.end(),
            [](const Snap &a, const Snap &b) { return a.tsc < b.tsc; });
  const double ns_per = PoolTraceNsPerTick();
  auto to_us = [&](uint64_t tsc) -> double {
    if (ns_per > 0.0)
      return PoolTraceTscToNs(tsc) / 1000.0;
    return static_cast<double>(tsc) / 1000.0; // без калибровки — сырые тики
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
  // Число с фиксированной точностью без фиксированных буферов в вызывающем:
  // возврат std::string, обрезки длинных имён нет (экранирование выше).
  auto num = [](double v) -> std::string {
    char b[32]{};
    std::snprintf(b, sizeof(b), "%.3f", v);
    return std::string(b);
  };
  auto lane_arg = [](uint32_t lane) -> std::string {
    if (lane == kPoolTraceNoLane)
      return std::string();
    return ",\"lane\":" + std::to_string(lane);
  };
  // Буфер событий: X-пишутся в точке End, затем весь файл сортируется по
  // (ts, tid) — вложенные зоны и кражи между треками дают монотонный порядок
  // на каждом треке.
  struct OutEv {
    double ts = 0;
    uint32_t tid = 0;
    std::string obj;
  };
  std::vector<OutEv> outs;
  outs.reserve(ev.size());
  auto emit = [&](double ts, uint32_t tid, std::string obj) {
    outs.push_back(OutEv{ts, tid, std::move(obj)});
  };
  // Открытые Begin: зоны — стек на трек, задачи — карта по (job, tid)
  // (срезы одного Range-узла делят job, но идут на разных треках; Start/End
  // среза пишет один поток, поэтому End ищется по своему tid), тики — стек
  // на трек.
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
    uint32_t lane = kPoolTraceNoLane;
    std::string owner;
  };
  // Ключ — (job, tid): один job параллельными срезами исполняется сразу на
  // нескольких треках, ключ только по job затирал бы срезы друг другом.
  struct OpenTaskKey {
    uint64_t job = 0;
    uint32_t tid = 0;
    bool operator==(const OpenTaskKey &o) const noexcept {
      return job == o.job && tid == o.tid;
    }
  };
  struct OpenTaskKeyHash {
    size_t operator()(const OpenTaskKey &k) const noexcept {
      return static_cast<size_t>(k.job ^
                                 (static_cast<uint64_t>(k.tid) << 1));
    }
  };
  std::unordered_map<OpenTaskKey, OpenTask, OpenTaskKeyHash> open_task;
  long long count = 0;
  // Конец окна по каждому треку (ev отсортировано по tsc, to_us монотонно —
  // последнее присваивание и есть максимум): сироты Begin закрываются
  // последним событием СВОЕГО трека, а не глобальным концом файла.
  std::unordered_map<uint32_t, double> tid_end;
  for (const Snap &s : ev)
    tid_end[s.tid] = to_us(s.tsc);
  auto track_end = [&](uint32_t tid) -> double {
    auto it = tid_end.find(tid);
    return it != tid_end.end() ? it->second : 0.0;
  };
  // Длительности — X-событиями: ts начала + dur. Вложенность и кражи между
  // треками порядок файла не ломают, B/E-баланс не нужен.
  auto dur = [&](double t0, double t1) -> double {
    return t1 >= t0 ? t1 - t0 : 0.0;
  };
  for (const Snap &s : ev) {
    const double ts = to_us(s.tsc);
    if (s.base == static_cast<uint32_t>(PoolTraceKind::ZoneBegin)) {
      OpenZone z;
      // Имя — из sidecar; пустое (гонка живого читателя) — по owner.
      z.name = s.zname.empty() ? "zone@" + oname(s.owner) : esc(s.zname.c_str());
      if (s.zname.empty())
        z.file = "";
      else
        z.file = esc(s.zfile.c_str());
      z.line = s.zline != 0 ? s.zline : static_cast<uint32_t>(s.job);
      z.ts = ts;
      z.owner = oname(s.owner);
      zstack[s.tid].push_back(std::move(z));
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::ZoneEnd)) {
      auto &st = zstack[s.tid];
      if (!st.empty()) {
        OpenZone z = std::move(st.back());
        st.pop_back();
        emit(z.ts, s.tid,
             "{\"name\":\"" + z.name + "\",\"cat\":\"zone\",\"ph\":\"X\"," +
                 "\"ts\":" + num(z.ts) + ",\"dur\":" + num(dur(z.ts, ts)) +
                 ",\"pid\":1,\"tid\":" + std::to_string(s.tid) +
                 ",\"args\":{\"owner\":\"" + z.owner + "\",\"file\":\"" +
                 z.file + "\",\"line\":" + std::to_string(z.line) + "}}");
        ++count;
      } else {
        emit(ts, s.tid,
             "{\"name\":\"zone-end(orphan)\",\"cat\":\"zone\"," +
                 std::string("\"ph\":\"i\",\"s\":\"t\",\"ts\":") + num(ts) +
                 ",\"pid\":1,\"tid\":" + std::to_string(s.tid) + "}");
        ++count;
      }
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::Start)) {
      OpenTask t;
      t.ts = ts;
      t.tid = s.tid;
      t.lane = s.lane;
      t.owner = oname(s.owner);
      open_task[{s.job, s.tid}] = std::move(t);
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::End)) {
      auto it = open_task.find({s.job, s.tid});
      if (it != open_task.end()) {
        OpenTask t = std::move(it->second);
        open_task.erase(it);
        emit(t.ts, t.tid,
             "{\"name\":\"task " + t.owner + "\",\"cat\":\"pool\"," +
                 "\"ph\":\"X\",\"ts\":" + num(t.ts) +
                 ",\"dur\":" + num(dur(t.ts, ts)) +
                 ",\"pid\":1,\"tid\":" + std::to_string(t.tid) +
                 ",\"args\":{\"owner\":\"" + t.owner +
                 "\",\"job\":" + std::to_string(s.job) + lane_arg(t.lane) +
                 "}}");
        ++count;
      } else {
        emit(ts, s.tid,
             "{\"name\":\"task-end(orphan)\",\"cat\":\"pool\"," +
                 std::string("\"ph\":\"i\",\"s\":\"t\",\"ts\":") + num(ts) +
                 ",\"pid\":1,\"tid\":" + std::to_string(s.tid) + "}");
        ++count;
      }
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::TickBegin)) {
      tstack[s.tid].emplace_back(ts, static_cast<double>(s.job));
    } else if (s.base == static_cast<uint32_t>(PoolTraceKind::TickEnd)) {
      auto &st = tstack[s.tid];
      if (!st.empty()) {
        const auto open = st.back();
        st.pop_back();
        const std::string tick = std::to_string(static_cast<long long>(open.second));
        emit(open.first, s.tid,
             "{\"name\":\"tick " + tick + "\",\"cat\":\"tick\"," +
                 "\"ph\":\"X\",\"ts\":" + num(open.first) +
                 ",\"dur\":" + num(dur(open.first, ts)) +
                 ",\"pid\":1,\"tid\":" + std::to_string(s.tid) + "}");
        ++count;
      } else {
        // Сирота TickEnd без пары — instant, как сироты ZoneEnd/task End:
        // окно могло отрезать TickBegin, факт тика терять нельзя.
        emit(ts, s.tid,
             "{\"name\":\"tick-end(orphan)\",\"cat\":\"tick\"," +
                 std::string("\"ph\":\"i\",\"s\":\"t\",\"ts\":") + num(ts) +
                 ",\"pid\":1,\"tid\":" + std::to_string(s.tid) + "}");
        ++count;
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
      else if (s.base == static_cast<uint32_t>(PoolTraceKind::Governor))
        nm = "governor";
      emit(ts, s.tid,
           std::string("{\"name\":\"") + nm + "\",\"cat\":\"pool\"," +
               "\"ph\":\"i\",\"s\":\"t\",\"ts\":" + num(ts) + ",\"pid\":1," +
               "\"tid\":" + std::to_string(s.tid) +
               ",\"args\":{\"owner\":\"" + oname(s.owner) +
               "\",\"job\":" + std::to_string(s.job) + lane_arg(s.lane) + "}}");
      ++count;
    }
  }
  // Сироты Begin закрываются последним событием своего трека (X с dur до
  // него). Тики без пары — тем же путём: TickEnd пишется только для непустой
  // очереди, висячий TickBegin — штатная ситуация, а не потеря.
  for (auto &kv : zstack) {
    const double te = track_end(kv.first);
    for (auto &z : kv.second) {
      emit(z.ts, kv.first,
           "{\"name\":\"" + z.name + "\",\"cat\":\"zone\",\"ph\":\"X\"," +
               "\"ts\":" + num(z.ts) + ",\"dur\":" + num(dur(z.ts, te)) +
               ",\"pid\":1,\"tid\":" + std::to_string(kv.first) +
               ",\"args\":{\"owner\":\"" + z.owner + "\",\"file\":\"" +
               z.file + "\",\"line\":" + std::to_string(z.line) + "}}");
      ++count;
    }
  }
  for (auto &kv : open_task) {
    const double te = track_end(kv.second.tid);
    emit(kv.second.ts, kv.second.tid,
         "{\"name\":\"task " + kv.second.owner + "\",\"cat\":\"pool\"," +
             "\"ph\":\"X\",\"ts\":" + num(kv.second.ts) +
             ",\"dur\":" + num(dur(kv.second.ts, te)) +
             ",\"pid\":1,\"tid\":" + std::to_string(kv.second.tid) +
             ",\"args\":{\"owner\":\"" + kv.second.owner +
             "\",\"job\":" + std::to_string(kv.first.job) +
             lane_arg(kv.second.lane) + "}}");
    ++count;
  }
  for (auto &kv : tstack) {
    const double te = track_end(kv.first);
    for (auto &open : kv.second) {
      const std::string tick = std::to_string(static_cast<long long>(open.second));
      emit(open.first, kv.first,
           "{\"name\":\"tick " + tick + "\",\"cat\":\"tick\"," +
               "\"ph\":\"X\",\"ts\":" + num(open.first) +
               ",\"dur\":" + num(dur(open.first, te)) +
               ",\"pid\":1,\"tid\":" + std::to_string(kv.first) + "}");
      ++count;
    }
  }
  // Имена треков для Perfetto: трек с тиками — игровой поток, остальные —
  // воркеры (нумерация детерминирована сортировкой tid). Метаданные ph:"M"
  // с ts=0 встают первыми на каждом треке после финальной сортировки.
  {
    std::unordered_set<uint32_t> tick_tids;
    for (const Snap &s : ev) {
      if (s.base == static_cast<uint32_t>(PoolTraceKind::TickBegin) ||
          s.base == static_cast<uint32_t>(PoolTraceKind::TickEnd))
        tick_tids.insert(s.tid);
    }
    std::vector<uint32_t> tids;
    tids.reserve(tid_end.size());
    for (const auto &kv : tid_end)
      tids.push_back(kv.first);
    std::sort(tids.begin(), tids.end());
    uint32_t worker_no = 0;
    for (uint32_t tid : tids) {
      const std::string tname =
          tick_tids.count(tid) != 0 ? "game" : "worker-" + std::to_string(worker_no++);
      emit(0.0, tid,
           "{\"name\":\"thread_name\",\"ph\":\"M\",\"pid\":1,\"tid\":" +
               std::to_string(tid) + ",\"args\":{\"name\":\"" + tname + "\"}}");
      ++count;
    }
  }
  // Файл — строго по (ts, tid): порядок на каждом треке монотонный.
  std::sort(outs.begin(), outs.end(), [](const OutEv &a, const OutEv &b) {
    if (a.ts != b.ts)
      return a.ts < b.ts;
    return a.tid < b.tid;
  });
  std::string out;
  out.reserve(ev.size() * 128 + 64);
  out += "{\"traceEvents\":[";
  for (size_t i = 0; i < outs.size(); ++i) {
    if (i != 0)
      out += ',';
    out += outs[i].obj;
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
