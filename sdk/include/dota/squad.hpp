#pragma once

// SAM-242 (plan_v3 I-17 сценарии, I-22 надзор, I-24 несколько юнитов).
//
// Три маленькие header-only формы поверх существующих кирпичей, без новых
// ABI-вербов (kCurrentApiVersion не тронута) и без вербов хоста:
//
// AssignTargets (I-24): жадное назначение целей своим юнитам. Юниты идут в
// порядке приоритета (больше — раньше, как тиры арбитража M-05 в
// order_pipeline.hpp: Override > Combo > Action), каждый забирает лучшую
// свободную цель. Две свои единицы никогда не получают одну цель, поэтому
// конфликты ордеров за один слот M-05 не возникают. Оценки считает вызыватель
// (дистанция, burst, угроза — см. targeting::ScoreCandidate, play::Fight);
// сюда входит готовая матрица score (больше — лучше).
//
// Scenario (I-17): именованная последовательность шагов с условиями
// входа/выхода. Условия вычисляет вызыватель из мира и передаёт готовыми
// bool (Start(enter), Tick(done, abort)): аборт важнее шага, прошлое
// последнего шага — Done. Имя — Hash64 (dota::Hash64Str), шаги — Hash64 id.
//
// PlanWatch (I-22): надзор за исполнением. Expect ставит ожидание (цель +
// дедлайн-тик), Observe сверяет факт каждого тика: цель потеряна или дедлайн
// прошёл — Diverged. Политика Replan решает, что считать перепланированием:
// Never (только флаг), OnDiverge (каждый переход Ok→Diverged), Repair (первое
// расхождение чинится re-arm на окно, второе подряд — ждёт ручного Replan),
// Periodic (плюс плановые перепланирования каждые period тиков). Откат уже
// выполненных шагов — компенсация order_pipe::Saga, сторож только сообщает
// момент и считает перепланирования.
//
// CRT-free: фиксированные массивы, без исключений/RTTI/STL-контейнеров,
// без пользовательских макросов, всё noexcept. Все сущности ниже — с
// 4-полевым doc-блоком (гейт tools/api_docs.py).

#include "dota/types.hpp"

#include <cstddef>
#include <cstdint>

namespace dota::squad {

// What: максимум своих юнитов в одном назначении (I-24).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxSquadUnits = 8u;

// What: максимум целей-кандидатов в одном назначении (I-24).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxSquadTargets = 16u;

// What: максимум шагов одного сценария (I-17).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxScenarioSteps = 8u;

// What: свой юнит в назначении: handle и приоритет выбора (I-24, порядок M).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Member {
  Handle unit{};
  int32_t priority = 0;
};

// What: цель-кандидат в назначении (I-24).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Candidate {
  Handle target{};
};

// What: итог назначения: picked[i] — индекс цели i-го юнита (-1 — нет
// What: свободной цели), count — число назначенных.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Assignment {
  int32_t picked[kMaxSquadUnits];
  uint32_t count = 0;
};

// What: нет цели для юнита (слот Assignment::picked без назначения).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr int32_t kNoTarget = -1;

// What: жадное назначение целей по приоритету M (I-24): юниты идут от
// What: большего priority к меньшему (ничья — меньший индекс раньше), каждый
// What: забирает свободную цель с максимальным score (ничья — меньший индекс
// What: цели); занятые цели пропускаются, лишним юнитам — kNoTarget.
// Low-level: сортировка вставками + линейный проход по матрице, вербов нет.
// Cost: O(U^2 + U*T) времени, O(U) стека; без аллокаций.
// Thread: owning thread тика (обычно фаза решения).
// Unit: —
// Thread level: Any
// Phase: owning thread тика (обычно фаза решения).
// Price: Cheap — O(U^2 + U*T) времени, O(U) стека; без аллокаций.
// Source: —
// Since: —
template <size_t U, size_t T>
Assignment AssignTargets(const Member (&units)[U], const Candidate (&)[T],
                         const float (&score)[U][T]) noexcept {
  static_assert(U > 0 && U <= kMaxSquadUnits,
                "squad::AssignTargets: needs 1..kMaxSquadUnits units");
  static_assert(T > 0 && T <= kMaxSquadTargets,
                "squad::AssignTargets: needs 1..kMaxSquadTargets targets");
  Assignment out{};
  for (size_t i = 0; i < kMaxSquadUnits; ++i)
    out.picked[i] = kNoTarget;
  size_t order[kMaxSquadUnits]{};
  for (size_t i = 0; i < U; ++i)
    order[i] = i;
  for (size_t i = 1; i < U; ++i) {
    const size_t k = order[i];
    size_t j = i;
    while (j > 0 && units[k].priority > units[order[j - 1]].priority) {
      order[j] = order[j - 1];
      --j;
    }
    order[j] = k;
  }
  bool taken[kMaxSquadTargets]{};
  for (size_t t = 0; t < U; ++t) {
    const size_t u = order[t];
    int32_t best = kNoTarget;
    for (size_t c = 0; c < T; ++c) {
      if (taken[c])
        continue;
      if (best < 0 || score[u][c] > score[u][static_cast<size_t>(best)])
        best = static_cast<int32_t>(c);
    }
    if (best >= 0) {
      taken[static_cast<size_t>(best)] = true;
      out.picked[u] = best;
      ++out.count;
    }
  }
  return out;
}

// What: состояние сценария (I-17): Idle (не стартовал/сброшен), Running,
// What: Done (все шаги пройдены), Aborted (условие аборта).
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class RunState : uint8_t {
  Idle = 0,
  Running = 1,
  Done = 2,
  Aborted = 3,
};

// What: человекочитаемый текст состояния сценария (статическая строка).
// Low-level: чистый switch, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль; без аллокаций и локов.
// Source: —
// Since: —
inline const char *Describe(RunState s) noexcept {
  switch (s) {
  case RunState::Idle:
    return "idle";
  case RunState::Running:
    return "running";
  case RunState::Done:
    return "done";
  case RunState::Aborted:
    return "aborted";
  }
  return "unknown run state";
}

// What: именованная последовательность шагов с условиями входа/выхода
// What: (I-17): имя — Hash64, шаги — Hash64 id; условия вычисляет вызыватель
// What: и передаёт готовыми bool. Аборт важнее завершения шага.
// Low-level: фиксированный массив + счётчики, вербов нет.
// Cost: AddStep/Start/Tick — O(1); без аллокаций.
// Thread: owning thread тика (обычно фаза решения).
template <size_t S = kMaxScenarioSteps> class Scenario {
  static_assert(S > 0 && S <= 64,
                "squad::Scenario: needs 1..64 steps (fixed array, no allocs)");

public:
  // What: сценарий с именем-хэшем (стартовое состояние Idle, шагов нет).
  // Low-level: поля, вербов нет.
  // Cost: ноль-выполнение массива; без аллокаций.
  // Thread: owning thread.
  explicit Scenario(Hash64 name = 0) noexcept : name_(name) {}

  // What: добавить шаг по Hash64 id (false — переполнение или id == 0).
  // Low-level: запись в массив, вербов нет.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread (до Start).
  bool AddStep(Hash64 id) noexcept {
    if (id == 0 || n_ >= S)
      return false;
    steps_[n_++] = id;
    return true;
  }

  // What: стартовать при выполненном условии входа (иначе — Idle, false).
  // What: Пустой сценарий стартует и сразу Done (делать нечего).
  // Low-level: флаги, вербов нет.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  bool Start(bool enter) noexcept {
    if (state_ == RunState::Running)
      return true;
    if (!enter)
      return false;
    at_ = 0;
    state_ = (n_ == 0) ? RunState::Done : RunState::Running;
    return true;
  }

  // What: тик выполнения: abort — сразу Aborted (важнее шага); step_done —
  // What: следующий шаг (после последнего — Done). Вне Running — no-op.
  // Low-level: флаги, вербов нет.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  void Tick(bool step_done, bool abort) noexcept {
    if (state_ != RunState::Running)
      return;
    if (abort) {
      state_ = RunState::Aborted;
      return;
    }
    if (!step_done)
      return;
    ++at_;
    if (at_ >= n_)
      state_ = RunState::Done;
  }

  // What: сбросить в Idle (шаги и имя сохраняются, курсор в ноль).
  // Low-level: флаги, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Reset() noexcept {
    at_ = 0;
    state_ = RunState::Idle;
  }

  // What: текущее состояние сценария.
  // Low-level: чтение поля, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  RunState State() const noexcept { return state_; }

  // What: индекс текущего шага (после Done — n_, после Aborted — шаг аборта).
  // Low-level: чтение поля, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  size_t At() const noexcept { return at_; }

  // What: число шагов сценария.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  size_t StepCount() const noexcept { return n_; }

  // What: id текущего шага (0 — шагов нет или сценарий завершён).
  // Low-level: индекс в массив, вербов нет.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  Hash64 Step() const noexcept {
    if (at_ >= n_)
      return 0;
    return steps_[at_];
  }

  // What: имя сценария (Hash64 из конструктора).
  // Low-level: чтение поля, вербов нет.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Hash64 Name() const noexcept { return name_; }

private:
  Hash64 steps_[S]{};
  size_t n_ = 0;
  size_t at_ = 0;
  RunState state_ = RunState::Idle;
  Hash64 name_ = 0;
};

// What: политика перепланирования при надзоре (I-22).
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class Replan : uint8_t {
  Never = 0,
  OnDiverge = 1,
  Repair = 2,
  Periodic = 3,
};

// What: человекочитаемый текст политики перепланирования (статическая строка).
// Low-level: чистый switch, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль; без аллокаций и локов.
// Source: —
// Since: —
inline const char *Describe(Replan p) noexcept {
  switch (p) {
  case Replan::Never:
    return "never";
  case Replan::OnDiverge:
    return "on-diverge";
  case Replan::Repair:
    return "repair";
  case Replan::Periodic:
    return "periodic";
  }
  return "unknown replan policy";
}

// What: вердикт одного тика надзора (I-22): Ok (по плану) или Diverged.
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class WatchStatus : uint8_t {
  Ok = 0,
  Diverged = 1,
};

// What: надзор за исполнением плана (I-22): ожидание (цель + дедлайн-тик)
// What: против факта каждого тика; расхождение — Diverged и, по политике,
// What: перепланирование. Откат выполненных шагов — компенсация
// What: order_pipe::Saga, сторож только сообщает момент.
// Low-level: поля + счётчики, вербов нет.
// Cost: Expect/Replan/Observe — O(1); без аллокаций.
// Thread: owning thread тика (обычно фаза решения).
class PlanWatch {
public:
  // What: политика по умолчанию (каждое расхождение — перепланирование).
  // Low-level: константа, ни во что не lowers.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  static constexpr Replan kDefaultPolicy = Replan::OnDiverge;

  // What: поставить ожидание: цель и дедлайн-тик (сторож взведён, Ok).
  // Low-level: поля, вербов нет.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  void Expect(Handle target, uint32_t deadline_tick) noexcept {
    target_ = target;
    deadline_ = deadline_tick;
    status_ = WatchStatus::Ok;
    armed_ = true;
    repair_used_ = false;
  }

  // What: политика перепланирования (period — окно Repair и период Periodic,
  // What: в тиках; для Never/OnDiverge игнорируется).
  // Low-level: поля, вербов нет.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread (до/между тиками).
  // Unit: —
  // Thread level: Any
  // Phase: owning thread (до/между тиками).
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  void SetPolicy(Replan policy, uint32_t period_ticks = 0) noexcept {
    policy_ = policy;
    period_ = period_ticks;
    last_replan_ = 0;
    periodic_armed_ = false;
  }

  // What: сверить факт с ожиданием: цель потеряна (!target_ok) или дедлайн
  // What: прошёл — переход Ok→Diverged. OnDiverge считает каждое расхождение,
  // What: Repair чинит первое (re-arm на окно, +1), второе подряд ждёт
  // What: ручного Replan; Periodic считает плановые срабатывания каждые
  // What: period тиков поверх надзора. Возврат — статус после тика.
  // Low-level: сравнения + счётчики, вербов нет.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  WatchStatus Observe(uint32_t now_tick, bool target_ok) noexcept {
    if (!armed_)
      return status_;
    if (policy_ == Replan::Periodic) {
      if (!periodic_armed_) {
        last_replan_ = now_tick;
        periodic_armed_ = true;
      } else if (period_ > 0 && now_tick >= last_replan_ &&
                 now_tick - last_replan_ >= period_) {
        last_replan_ = now_tick;
        ++replans_;
      }
    }
    if (status_ == WatchStatus::Diverged)
      return status_;
    const bool diverged = !target_ok || !target_.IsValid() || now_tick > deadline_;
    if (!diverged)
      return status_;
    status_ = WatchStatus::Diverged;
    if (policy_ == Replan::OnDiverge) {
      ++replans_;
    } else if (policy_ == Replan::Repair && !repair_used_) {
      repair_used_ = true;
      ++replans_;
      deadline_ = now_tick + period_;
      status_ = WatchStatus::Ok;
    }
    return status_;
  }

  // What: перепланирование выполнено вызывателем: новое ожидание, сторож
  // What: снова Ok, починка Repair сброшена.
  // Low-level: поля, вербов нет.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  void ReplanNow(Handle target, uint32_t deadline_tick) noexcept {
    target_ = target;
    deadline_ = deadline_tick;
    status_ = WatchStatus::Ok;
    repair_used_ = false;
  }

  // What: разоружение: Observe становится no-op до следующего Expect.
  // Low-level: флаг, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Disarm() noexcept { armed_ = false; }

  // What: статус после последнего Observe (до первого — Ok невзведённого).
  // Low-level: чтение поля, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  WatchStatus Status() const noexcept { return status_; }

  // What: расходится ли план с фактом прямо сейчас.
  // Low-level: чтение поля, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool Diverged() const noexcept { return status_ == WatchStatus::Diverged; }

  // What: число насчитанных перепланирований (починки Repair включены).
  // Low-level: чтение счётчика, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  uint32_t Replans() const noexcept { return replans_; }

  // What: ожидаемая цель (handle из Expect/ReplanNow).
  // Low-level: чтение поля, вербов нет.
  // Cost: ноль.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Handle Target() const noexcept { return target_; }

private:
  Handle target_{};
  uint32_t deadline_ = 0;
  uint32_t replans_ = 0;
  uint32_t period_ = 0;
  uint32_t last_replan_ = 0;
  Replan policy_ = kDefaultPolicy;
  WatchStatus status_ = WatchStatus::Ok;
  bool armed_ = false;
  bool repair_used_ = false;
  bool periodic_armed_ = false;
};

} // namespace dota::squad
