// pool_governor.hpp — governor числа активных воркеров (SAM-117, §2.4).
//
// Только хост: COFF-таргетам сюда нельзя (см. ниже). Плагинный ABI не меняется:
// решение governor — внутреннее состояние HostJobSystem, наружу торчат только
// тестовые Fentanyl*-экспорты dllmain (не DOTA_SDK_API_TABLE).
//
// Чистая функция GovernorDecide: метрики окна -> active_workers (1..N) с
// гистерезисом (мёртвая зона между порогами снижения и роста). Решение
// принимается раз в window_ticks тиков (считает вызывающий), шаг — не больше
// 1 за решение: колебаний на стабильной нагрузке нет по построению.
// Очередь Critical governor не трогает: Decide возвращает только число, выбор
// задач из очередей не меняется (Critical разбирается первым, как раньше).
#pragma once

// COFF/host separation: COFF plugin targets must never see this.
#ifdef DOTA_BUILD_COFF
#error "pool_governor.hpp is host-only (DOTA_HOST_BUILD)."
#endif

#include <cstdint>
#include <cstdlib> // std::getenv для флагов окружения

namespace host {

// Окно метрик за window_ticks тиков (суммы; вызывающий сбрасывает после
// решения). Все значения — наносекунды, монотонные (SteadyNs / tsc→нс).
struct GovernorWindow {
  uint64_t tick_ns_sum = 0; // сумма длительностей тика (хук BeginTick → хук)
  uint64_t cont_ns_sum = 0; // сумма времени DrainMainTickJobs (continuations)
  uint64_t busy_ns_sum = 0; // сумма времени задач воркеров (rdtsc → нс)
  uint32_t ticks = 0;       // тиков в окне
};

// Пороги с гистерезисом. Снижение — при avg_tick > budget*over ИЛИ доля
// continuations > cont_over; рост — только при avg_tick < budget*under И доля
// continuations < cont_ok И загрузке пула выше util_min. Между over и under —
// мёртвая зона: дребезг на границе решения не меняет.
struct GovernorConfig {
  uint64_t tick_budget_ns = 16666666ULL;
  uint32_t over_num = 9; // снижение: avg_tick > budget * 9/10
  uint32_t over_den = 10;
  uint32_t cont_over_num = 1; // снижение: cont > tick * 1/4
  uint32_t cont_over_den = 4;
  uint32_t under_num = 7; // рост: avg_tick < budget * 7/10
  uint32_t under_den = 10;
  uint32_t cont_ok_num = 1; // рост: cont < tick * 1/8
  uint32_t cont_ok_den = 8;
  uint32_t util_min_num = 1; // рост: busy > tick_sum * active * 1/2
  uint32_t util_min_den = 2; // загрузка относительно АКТИВНЫХ воркеров
  uint32_t window_ticks = 16; // решение раз в N тиков
};

// Переменные окружения флагов (дефолт — выключены, решение SAM-104).
// governor.enabled=false, governor.frame_windows=false.
inline constexpr char kGovernorEnabledEnv[] = "FENTANYL_GOVERNOR_ENABLED";
inline constexpr char kGovernorFrameWindowsEnv[] =
    "FENTANYL_GOVERNOR_FRAME_WINDOWS";

// Флаг включён только явным "=1": отсутствие переменной — выключено.
// Читается на холодном пути старта пула; программного SetGovernor не
// перетирает (применяется, только если переменная задана).
inline bool ReadGovernorFlagEnv(const char *name) noexcept {
#if defined(_WIN32) || defined(__linux__)
  if (const char *v = std::getenv(name))
    return v[0] == '1' && v[1] == '\0';
#endif
  return false;
}

// Длительность экспериментального окна кадра для Background после тика.
// Отдельной переменной окружения нет: дефолт + тестовый сеттер.
inline constexpr uint64_t kGovFrameWindowNsDefault = 4000000ULL; // 4 мс

inline uint32_t GovernorDecide(const GovernorWindow &w, const GovernorConfig &c,
                               uint32_t current_active,
                               uint32_t worker_count) noexcept {
  if (worker_count == 0)
    return current_active; // пул не стартовал: регулировать нечего
  uint32_t cur = current_active;
  if (cur < 1)
    cur = 1;
  if (cur > worker_count)
    cur = worker_count;
  if (w.ticks == 0)
    return cur;
  // Суммы окна 16 тиков ~1e8–1e9 нс: произведения ниже далеки от 2^64.
  const uint64_t avg_tick = w.tick_ns_sum / w.ticks;
  const uint64_t budget =
      c.tick_budget_ns != 0 ? c.tick_budget_ns : 16666666ULL;
  const bool tick_over =
      c.over_den != 0 && avg_tick * c.over_den > budget * c.over_num;
  const bool cont_over = c.cont_over_den != 0 &&
                         w.cont_ns_sum * c.cont_over_den >
                             w.tick_ns_sum * c.cont_over_num;
  if ((tick_over || cont_over) && cur > 1)
    return cur - 1; // давление игры: снимаем одного (Background — первым в
                    // исполнении: лишние воркеры паркуются целиком, см. пул)
  if (!tick_over && !cont_over) {
    const bool headroom =
        c.under_den != 0 && avg_tick * c.under_den < budget * c.under_num;
    const bool cont_ok = c.cont_ok_den == 0 ||
                         w.cont_ns_sum * c.cont_ok_den <
                             w.tick_ns_sum * c.cont_ok_num;
    const bool busy =
        c.util_min_den != 0 &&
        w.busy_ns_sum * c.util_min_den >
            w.tick_ns_sum * static_cast<uint64_t>(cur) * c.util_min_num;
    if (headroom && cont_ok && busy && cur < worker_count)
      return cur + 1; // запас и пул занят: возвращаем одного
  }
  return cur; // мёртвая зона и границы: решение не меняется
}

// Окно кадра открыто, пока now < конца окна (ставится в BeginTick).
inline bool FrameWindowOpen(uint64_t now_ns,
                            uint64_t window_end_ns) noexcept {
  return now_ns < window_end_ns;
}

} // namespace host
