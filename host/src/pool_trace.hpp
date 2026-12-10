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

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <mutex>
#include <thread>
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
};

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
// Пишет только поток-владелец (relaxed head + обычная запись в слот);
// читатель после join потоков видит всё без гонок (join синхронизируется).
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
  std::atomic<uint64_t> tsc_hz{0}; // калибровка; 0 = ещё не калибровали
  std::atomic<uint64_t> anchor_tsc{0};
  std::atomic<double> ns_per_tick{0.0};
  std::once_flag calib_once;
};

inline PoolTraceState &PoolTraceGlobal() {
  static PoolTraceState s;
  return s;
}

inline std::mutex &PoolTraceRingsMutex() {
  static std::mutex m;
  return m;
}

inline std::vector<PoolTraceRing *> &PoolTraceRings() {
  static std::vector<PoolTraceRing *> v;
  return v;
}

// Кольцо текущего потока (создаётся при первом обращении, регистрируется
// один раз под мьютексом — горячий путь мьютекс не трогает).
inline PoolTraceRing &ThisThreadPoolTraceRing() {
  thread_local PoolTraceRing ring;
  thread_local bool registered = ([&ring] {
    std::lock_guard<std::mutex> lock(PoolTraceRingsMutex());
    PoolTraceRings().push_back(&ring);
    return true;
  })();
  (void)registered;
  return ring;
}

// Одна проверка флага; при выключенном — возврат без записи в память.
inline bool PoolTraceEnabled() noexcept {
  return PoolTraceGlobal().enabled.load(std::memory_order_relaxed);
}

inline void SetPoolTraceEnabled(bool on) noexcept {
  PoolTraceGlobal().enabled.store(on, std::memory_order_relaxed);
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

// Калибровка tsc → нс один раз (против QPC на Windows, против steady_clock
// elsewhere). Вызывает старт пула; повторные вызовы — no-op (call_once).
inline void CalibratePoolTsc() {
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
    // Флаг конфига хоста: FENTANYL_POOL_TRACE=0 гасит трейс (для прогона
    // сьютов с выключенным трейсом: FENTANYL_POOL_TRACE=0 just test).
    // Программный SetPoolTraceEnabled, вызванный позже, побеждает.
    if (const char *env = std::getenv("FENTANYL_POOL_TRACE")) {
      if (env[0] == '0' && env[1] == '\0')
        st.enabled.store(false, std::memory_order_relaxed);
    }
  });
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
inline void RecordPoolTrace(uint32_t kind, uint64_t owner_token,
                            uint64_t job_id,
                            uint32_t worker_or_cpu) noexcept {
  if (!PoolTraceEnabled())
    return;
  ThisThreadPoolTraceRing().Record(kind, owner_token, job_id, worker_or_cpu);
}

} // namespace host
