#pragma once

// SAM-57: Jobs ABI v2 — POD-типы группы Jobs (CoreApiTable, capability kCapJobs).
//
// COFF-контракт: только POD, без исключений/RTTI/STL, без thread_local.
// Через границу COFF ходят только opaque handle (uint64_t) + thunk модуля
// (fn_ptr + ctx); C++-объекты границу не пересекают.
//
// Решение открытого вопроса Р5 дизайна (§6.1): новые вербы растут в
// CoreApiTable append-only (см. комментарий у Jobs-группы в bridge_def.hpp),
// отдельного JobsApiTable* нет: одна точка входа плагина, пофункционная
// capability-фильтрация уже есть, версионирование — одним kCurrentApiVersion.

#include <cstddef>
#include <cstdint>

namespace dota {

// Полосы приоритета пула (§6.7 М4). Значение — поле task_desc и свойство
// сендера; хост обслуживает Critical первой, Background — только при пустых
// остальных (первая жертва отмены).
enum class Lane : uint8_t {
  Critical = 0,
  Default = 1,
  Background = 2,
  // SAM-163 (plan_v3 R-02): не полоса, а просьба наследовать полосу создателя
  // (задача пула, породившая эту) либо Default вне пула. Разрешается хостом в
  // SubmitDesc до постановки; в очередях и учёте значение 0xFF не встречается.
  Inherit = 0xFF
};

// SAM-163 (plan_v3 R-02): одна шкала приоритетов задач и слоёв ИИ:
// Reflex > Tactic > Strategy > Background. Не путать с приоритетами ордеров
// (раздел M: Override > Reflex > Combo > ... — другая сущность).
// Транспорт — три полосы Lane (D1): Reflex едет Critical, Tactic и Strategy —
// Default (различаются сроком: у Tactic дедлайн есть, у Strategy нет —
// внутри полосы EDF ставит Tactic раньше), Background — Background.
// Явный срок задаёт только вызывающий через WithDeadline/WithPriority:
// Reflex — текущий тик N, Tactic — N+1 (N = GameRules_GetTick),
// Strategy/Background — без срока (deadline_tick 0).
enum class TaskPriority : uint8_t { Reflex = 0, Tactic = 1, Strategy = 2, Background = 3 };

// Значение поля JobsTaskDesc::lane «наследовать от создателя». Сырой
// zero-init по-прежнему означает Critical(0) (legacy); SDK-билдеры
// (dota::jobs::TaskDesc::Single/Inline) ставят Inherit по умолчанию.
inline constexpr uint8_t kInheritLane = 0xFF;

using JobHandle = uint64_t;   // 0 = пустой handle (no-op для Jobs_Join2)
using SnapHandle = uint64_t;  // 0 = пустой handle
using ScopeId = uint64_t;     // 0 = нет scope

inline constexpr JobHandle kInvalidJob = 0;
inline constexpr SnapHandle kInvalidSnap = 0;
inline constexpr ScopeId kInvalidScope = 0;

// Снимок состояния пула для Jobs_PoolInfo.
struct JobsPoolInfo {
  uint32_t worker_count = 0;   // N воркеров пула (4–10, игровой поток не входит)
  uint32_t worker_index = 0;   // индекс текущего воркера; kNoWorker вне пула
  uint32_t queued_total = 0;   // задач в очередях (все полосы + деки)
  uint32_t active_total = 0;   // задач исполняется прямо сейчас
  uint8_t is_worker_thread = 0;
  uint8_t is_main_thread = 0;
  uint8_t reserved[2]{};
};

inline constexpr uint32_t kNoWorker = 0xFFFFFFFFu;

// SAM-158: снимок счётчиков пула для верба Jobs_PoolStats (профиль/оверлей).
// Только POD, без исключений/RTTI/STL, COFF-контракт как у JobsPoolInfo.
// steals/parks/wakes — монотонные счётчики с запуска пула; deque_depth_max —
// максимум приближённой глубины дек воркеров на момент снимка (0 в покое).
struct JobsPoolStats {
  uint64_t steals = 0;          // успешные кражи (TrySteal/HelpOnce вернули узел)
  uint64_t parks = 0;           // входы воркеров в сон (эпизоды простоя)
  uint64_t wakes = 0;           // пробуждения воркеров
  uint32_t deque_depth_max = 0; // max SizeApprox по декам (приблизительно)
  uint32_t worker_count = 0;    // живых воркеров на момент снимка
};

static_assert(sizeof(JobsPoolStats) == 32, "JobsPoolStats must stay 32 bytes");

// SAM-121: причина последнего отказа Jobs_Spawn/Jobs_LaneSubmit на потоке
// вызывающего (верб Jobs_LastRejectReason). Без верба (старый хост) SDK
// возвращает None. Числовой контракт с host::SchedReject (job_scheduler.hpp).
enum class RejectReason : uint8_t { None = 0, Busy = 1, Expired = 2, NoPool = 3, BadDesc = 4 };

// Описание задачи для Jobs_Spawn / Jobs_LaneSubmit. Фиксированный размер:
// состояние модуля — либо inline (state[0..state_size), копируется хостом в
// узел и передаётся в fn), либо внешнее (ctx, памятью владеет модуль).
// state_size > 64 хост отклоняет (возвращает kInvalidJob).
struct JobsTaskDesc {
  void (*fn)(void* ctx) = nullptr;
  void* ctx = nullptr;
  // Модульный флаг отмены (nullable): хост опрашивает как atomic<uint32_t>,
  // ненулевое значение = requested stop. Проверяется на границах задач и в
  // Jobs_YieldNow; исполняющийся verb-вызов отмена не прерывает.
  const volatile uint32_t* stop_flag = nullptr;
  uint64_t owner_token = 0;   // owner-scope модуля (unload/reload, учёт)
  uint32_t deadline_tick = 0; // 0 = без дедлайна (тик хоста GameRules_GetTick)
  // Дефолт — Default(1): zero-init через {} не даёт Critical. Сырой memset(0)
  // по-прежнему означает Critical(0) — низкоуровневый код задаёт полосу явно.
  // 0xFF (dota::Lane::Inherit / kInheritLane) — наследовать полосу создателя
  // (SAM-163); SDK-билдеры ставят его по умолчанию, хост резолвит до очереди.
  uint8_t lane = 1;           // dota::Lane как uint8_t (Critical=0 …)
  uint8_t state_size = 0;     // 0..64
  uint8_t reserved[2]{};
  uint8_t state[64]{};
};

static_assert(sizeof(JobsTaskDesc) == 104, "JobsTaskDesc must stay 104 bytes");

} // namespace dota
