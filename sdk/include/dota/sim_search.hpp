#pragma once

// SAM-233 [plan v3 W-06…W-10, W-13; В6-3]: поведение чужих юнитов в ветке,
// совместные планы нескольких юнитов, оценка позиции и поиск с anytime-режимом.
//
// W-06: модель врага задаётся EnemyModel: Passive (держат приказы), Likely
// (простые правила: бегство при низком hp, иначе атака ближайшего своего),
// Worst (давят самого слабого своего), Sampled (несколько случайных политик,
// исход усредняется), Profile/Custom (правила автора через EnemyFn-хук).
// W-07: Plan — совместный приказ своих юнитов (шаг несёт юнит); BuildJointPlans
// перечисляет декартово произведение вариантов по юнитам с cap.
// W-08: оценка — подключаемый ScoreFn поверх ScoreCtx, композиция через
// ScoreCard (взвешенная сумма); встроенные ScoreKill/HpLeft/ManaLeft/Damage/
// Risk/Survival/Reach; итог — Outcome (mean/worst/chance/unknown_share).
// W-09: поиск — грубый проход Coarse по всем комбинациям + уточнение лучших
// refine_top на refine_fidelity (W-04); таблица транспозиций по хешу плана
// (повторные планы не пересчитываются, движковые политики при runs == 1);
// бюджет — max_nodes узлов и deadline_sec (часы, если есть), комбинация из
// runs прогонов атомарна (узел = прогон); anytime — SearchBest валиден после
// первого узла. W-10: SearchStep продолжается с курсора, SearchNextTick
// пересаживает поиск на свежий корень с round-robin старта (scan_origin —
// место остановки прошлого тика, инкумбент переоценивается первым).
// W-13: поиск вербов в игру не вызывает (ни одного Order_*): Plan применяется
// только к ветви через ApplyPlan/ApplyPlanChecked, в игру уходит только через
// PlanOwnSteps + PlanTagHash (origin-штамп в OrderOpts.tag_hash) и
// orders::Submit плагина: чужие шаги отфильтровываются, сухого прогона
// звеньев M-02 в ветви нет.
//
// shortcut: у Likely/Worst нет кастов и предметов (BKB/блинк врага — вне модели
// World: нет предметов и маны врага как механики отхода); Worst — жадное
// давление, а не полный минимакс; Sampled-политики — фиксированный набор
// {атака, бегство, стоять}; союзники (team == own_team, не свои) ведут себя
// как Passive (их приказы ветвь не трогает), юниты прочих команд считаются
// противником — намерения Y-12 и бронь слотов M-05 вне модели; многошаговые
// цепочки — receding horizon (поиск на тик + NextTick), глубина дерева всегда
// один совместный шаг + horizon; счёта за золото/опыт/визию/объекты нет
// (в World нет этих строк — появятся с моделью, ScoreFn уже сейчас
// подключаемый).
//
// shortcut: SearchState ~17 КБ (корень World + таблицы): держать в арене ветви
// (BranchHeap), статике или поле плагина, не на глубоком стеке.
// shortcut: дедуплика — только движковые политики (Passive/Likely/Worst) при
// одном прогоне на ветвь (runs == 1): у Sampled/Profile/Custom сиды/хуки
// различаются и ветви честно разные.
// shortcut: deadline_sec работает только при bound-часах (fn::HasClock),
// иначе лимит — один max_nodes; часы в headless-тестах даёт
// InitControlledRuntimes, положительный путь покрыт детерминированно через
// прошедший deadline_at (без сна и гонок), живой expiry тестами не гоняется.
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только Handle,
// типизированные enum-ID, Duration, fn::Rng; пороги — через EnemyTuning, без
// исключений/RTTI/STL-контейнеров, без статики, всё noexcept. Макросов нет
// (AGENTS.md §5). Все функции ниже — с 4-полевым doc-блоком (гейт
// tools/api_docs.py); хелперы — в namespace detail (гейт их не требует).

#include "dota/sim.hpp"
#include "fn/rand.hpp"
#include "fn/time.hpp"

#include <cstdint>
#include <type_traits>

namespace dota::sim {

// What: лимиты таблиц поиска (план, свои юниты, варианты, кандидаты).
// Low-level: константы, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxPlanSteps = 4u;

// What: максимум своих юнитов в совместном плане (W-07).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxOwnUnits = 4u;

// What: максимум вариантов приказа на одного своего юнита.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxOptionsPerUnit = 8u;

// What: максимум перечисляемых совместных планов (cap W-07).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxCandidates = 256u;

// What: максимум слагаемых в ScoreCard (W-08).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxScoreTerms = 8u;

// What: максимум уточняемых ветвей refine-прохода (W-04/W-09).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kRefineTopMax = 32u;

// What: модель поведения чужих юнитов в ветке (W-06).
// Low-level: plain enum, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class EnemyPolicy : uint8_t {
  Passive = 0,
  Likely = 1,
  Worst = 2,
  Sampled = 3,
  Profile = 4,
  Custom = 5
};

// What: настраиваемые пороги поведения врага (AGENTS.md §2: механика — только
// через именованную структуру, не литералы в коде).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct EnemyTuning {
  float flee_hp_frac = 0.35f;
  float flee_distance = 500.0f;
  float sample_attack_p = 0.5f;
  float sample_flee_p = 0.8f;
};

// What: тюнинг врага по умолчанию (бегство ниже 0.35 hp, политики сэмпла
// 0.5/0.8).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr EnemyTuning kDefaultEnemyTuning{};

// What: подключаемое правило автора для одного чужого юнита (W-06
// Profile/Custom): меняет его приказы внутри ветви через MoveTo/Attack/Cast,
// читает через Get; вызывается по порядку индексов — детерминировано.
// Low-level: прямой вызов указателя, вербов нет.
// Cost: вызов + приказы правила, без аллокаций и локов.
// Thread: owning thread ветви.
using EnemyFn = void (*)(World &w, uint32_t enemy, void *ctx) noexcept;

// What: модель врага целиком: политика, прогоны Sampled, тюнинг, хук автора.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct EnemyModel {
  EnemyPolicy policy = EnemyPolicy::Likely;
  uint32_t samples = 4u;
  EnemyTuning tuning{};
  EnemyFn hook = nullptr;
  void *hook_ctx = nullptr;
};

// What: шаг совместного плана своего юнита (W-07): юнит — индекс строки ветви,
// цель — индекс строки (Attack/Cast) или точка (Move), slot — слот способности.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class PlanStepKind : uint8_t { Move = 0, Attack = 1, Cast = 2 };

// What: один приказ плана (см. Plan).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct PlanStep {
  uint32_t unit = 0u;
  PlanStepKind kind = PlanStepKind::Move;
  uint32_t target = kNoIndex;
  Vec3 pos{};
  uint32_t slot = 0u;
};

// What: совместный план своих юнитов (W-07/W-13): применяется только к ветви,
// в игру уходит ордерами через конвейер M-02. Тривиально копируем.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Plan {
  PlanStep steps[kMaxPlanSteps]{};
  uint32_t count = 0u;
};

// What: варианты приказа одного своего юнита (вход BuildJointPlans).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct UnitOptions {
  PlanStep options[kMaxOptionsPerUnit]{};
  uint32_t count = 0u;
};

// What: контекст оценки (W-08): цель, свой юнит, hp цели до ветви, свои юниты
// для Risk/Survival, якорь позиции для Reach.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct ScoreCtx {
  uint32_t target = kNoIndex;
  uint32_t me = 0u;
  float target_hp_before = 1.0f;
  Vec3 anchor{};
  float anchor_range = 0.0f;
  uint32_t own[kMaxOwnUnits]{};
  uint32_t own_count = 0u;
};

// What: подключаемая функция оценки ветви (W-08): число, выше — лучше.
// Low-level: прямой вызов указателя, вербов нет.
// Cost: вызов, без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — вызов, без аллокаций и локов.
// Source: —
// Since: —
using ScoreFn = float (*)(const World &w, const ScoreCtx &ctx) noexcept;

// What: цель как предикат для доли успеха chance (по умолчанию — фраг цели).
// Low-level: прямой вызов указателя, вербов нет.
// Cost: вызов, без аллокаций и локов.
// Thread: owning thread ветви.
using GoalFn = bool (*)(const World &w, const ScoreCtx &ctx) noexcept;

// What: итог оценки ветви (W-08): среднее, худшее, доля успеха, доля
// «неизвестного», число прогонов. Confidence = 1 - unknown_share.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Outcome {
  float mean = 0.0f;
  float worst = 0.0f;
  float chance = 0.0f;
  float unknown_share = 0.0f;
  uint32_t samples = 0u;
  // What: доверие к оценке (1 минус доля неизвестного, в [0, 1]).
  // Low-level: арифметика с зажимом, вербов нет.
  // Cost: ноль; без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — ноль; без аллокаций и локов.
  // Source: —
  // Since: —
  constexpr float Confidence() const noexcept {
    const float c = 1.0f - unknown_share;
    if (!(c >= 0.0f))
      return 0.0f;
    return c < 1.0f ? c : 1.0f;
  }
};

// What: лучший найденный ответ (W-09 anytime): план, его итог, счётчик узлов,
// хеш ветви-победителя, refined — уточнён ли на refine_fidelity.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct SearchResult {
  Plan plan{};
  bool has_plan = false;
  Outcome outcome{};
  uint64_t nodes = 0u;
  uint64_t best_hash = 0u;
  bool refined = false;
};

// What: слагаемое взвешенной суммы оценки (W-08).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct ScoreTerm {
  ScoreFn fn = nullptr;
  float weight = 0.0f;
};

// What: карточка оценки — взвешенная сумма подключаемых функций (W-08).
// Тривиально копируема, без vtable.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct ScoreCard {
  ScoreTerm terms[kMaxScoreTerms]{};
  uint32_t count = 0u;
  // What: взвешенная сумма слагаемых (пустые fn пропускаются).
  // Low-level: цикл по слагаемым, вербов нет.
  // Cost: O(слагаемых), без аллокаций и локов.
  // Thread: owning thread ветви.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(слагаемых), без аллокаций и локов.
  // Source: —
  // Since: —
  float Evaluate(const World &w, const ScoreCtx &ctx) const noexcept {
    float sum = 0.0f;
    const uint32_t n = count < kMaxScoreTerms ? count : kMaxScoreTerms;
    for (uint32_t k = 0; k < n; ++k) {
      if (terms[k].fn != nullptr)
        sum += terms[k].fn(w, ctx) * terms[k].weight;
    }
    return sum;
  }
};

// What: конфигурация поиска (W-09): горизонт, бюджеты, сид, срок, точность
// уточнения, модель врага, оценка, цель.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct SearchConfig {
  Duration horizon = Duration{2.0f};
  uint32_t max_nodes = kMaxCandidates;
  uint32_t refine_top = 16u;
  uint64_t seed = 1u;
  double deadline_sec = 0.0;
  Fidelity refine_fidelity = Fidelity::Normal;
  EnemyModel enemy{};
  ScoreCard scores{};
  ScoreCtx ctx{};
  GoalFn goal = nullptr;
};

// What: входы перечисления (W-07): свои юниты (индексы строк), их команда,
// варианты приказов по юнитам. Указатели живут только на время InitSearch
// (состояние хранит копии). Пустой cfg.ctx.own InitSearch заполняет отсюда
// (единый источник своих — SearchParams).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct SearchParams {
  const uint32_t *own = nullptr;
  uint32_t own_count = 0u;
  uint8_t own_team = 0u;
  const UnitOptions *options = nullptr;
};

// What: состояние поиска между тиками (W-10): корень-копия, конфиг, копии
// входов, курсор перечисления от scan_origin (round-robin старт эпохи),
// coarse-таблица, очередь refine, таблица транспозиций, лучший ответ,
// счётчик узлов. Тривиально копируемо.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: owning thread (шаги — по одному за раз, без воркеров).
struct SearchState {
  World root{};
  SearchConfig cfg{};
  uint32_t own[kMaxOwnUnits]{};
  uint32_t own_count = 0u;
  uint8_t own_team = 0u;
  UnitOptions options[kMaxOwnUnits]{};
  uint32_t combos = 0u;
  uint32_t cursor = 0u;
  uint32_t scan_origin = 0u;
  float coarse[kMaxCandidates]{};
  uint64_t seen_key[kMaxCandidates]{};
  Outcome seen_out[kMaxCandidates]{};
  uint64_t seen_hash[kMaxCandidates]{};
  uint32_t seen_count = 0u;
  uint32_t refine_idx[kRefineTopMax]{};
  uint32_t refine_total = 0u;
  uint32_t refine_done = 0u;
  bool refining = false;
  SearchResult best{};
  Plan recheck{};
  bool has_recheck = false;
  uint64_t nodes = 0u;
  double deadline_at = 0.0;
  bool started = false;
};

namespace detail {

// What: свой ли индекс (защита врага от приказов своим).
// Low-level: скан до 4 элементов, вербов нет.
// Cost: O(own_count), без аллокаций и локов.
// Thread: any.
inline bool IsOwn(const uint32_t *own, uint32_t own_count, uint32_t i) noexcept {
  for (uint32_t k = 0; k < own_count; ++k) {
    if (own[k] == i)
      return true;
  }
  return false;
}

// What: ближайший живой свой юнит к строке from (kNoIndex — своих рядом нет).
// Low-level: скан строк + квадраты дистанций, вербов нет.
// Cost: O(own_count), без аллокаций и локов.
// Thread: owning thread ветви.
inline uint32_t NearestOwn(const World &w, const uint32_t *own, uint32_t own_count,
                           uint32_t from) noexcept {
  if (from >= w.Size())
    return kNoIndex;
  const Vec3 p = w.Get(from).pos;
  uint32_t best = kNoIndex;
  float best2 = 0.0f;
  for (uint32_t k = 0; k < own_count; ++k) {
    const uint32_t i = own[k];
    if (i >= w.Size() || !w.Get(i).alive)
      continue;
    const Vec3 q = w.Get(i).pos;
    const float dx = q.x - p.x;
    const float dy = q.y - p.y;
    const float d2 = dx * dx + dy * dy;
    if (best == kNoIndex || d2 < best2) {
      best = i;
      best2 = d2;
    }
  }
  return best;
}

// What: бегство от угрозы на дистанцию tuning (детерминированное направление).
// Low-level: MoveTo, вербов больше нет.
// Cost: O(дельт), без аллокаций и локов.
// Thread: owning thread ветви.
inline void FleeFrom(World &w, uint32_t e, uint32_t threat, float dist) noexcept {
  if (e >= w.Size() || threat >= w.Size())
    return;
  const Vec3 p = w.Get(e).pos;
  const Vec3 t = w.Get(threat).pos;
  float dx = p.x - t.x;
  float dy = p.y - t.y;
  float len2 = dx * dx + dy * dy;
  if (len2 <= 1.0f) {
    dx = 1.0f;
    dy = 0.0f;
    len2 = 1.0f;
  }
  const float len = ::fn::Sqrt(len2);
  const Vec3 goal{p.x + dx / len * dist, p.y + dy / len * dist, 0.0f};
  w.MoveTo(e, goal);
}

// What: зажим доли в [0, 1].
// Low-level: арифметика, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline float Clamp01(float v) noexcept {
  if (!(v >= 0.0f))
    return 0.0f;
  return v < 1.0f ? v : 1.0f;
}

// What: прогонов на ветвь (Sampled: enemy.samples с клампом 64, иначе 1).
// Low-level: чтение конфига, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline uint32_t RunCount(const SearchConfig &cfg) noexcept {
  if (cfg.enemy.policy == EnemyPolicy::Sampled && cfg.enemy.samples > 1u)
    return cfg.enemy.samples < 64u ? cfg.enemy.samples : 64u;
  return 1u;
}

// What: сид прогона из (seed, combo, sample): детерминирован, разные ветви —
// разные потоки.
// Low-level: FNV-1a микс через kFnv1a64Prime, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline uint64_t MixSeed(uint64_t seed, uint32_t combo, uint32_t sample) noexcept {
  uint64_t s = seed + ::fn::kFnv1a64Offset;
  s ^= static_cast<uint64_t>(combo) + 1u;
  s *= ::fn::kFnv1a64Prime;
  s ^= static_cast<uint64_t>(sample) + 1u;
  s *= ::fn::kFnv1a64Prime;
  return s;
}

// What: хеш содержимого плана (ключ таблицы транспозиций).
// Low-level: FNV-1a по семантическим полям (без паддинга), вербов нет.
// Cost: O(шагов), без аллокаций и локов.
// Thread: any.
inline uint64_t PlanHash(const Plan &p) noexcept {
  uint64_t h = ::fn::kFnv1a64Offset;
  h = Mix(h, p.count);
  const uint32_t n = p.count < kMaxPlanSteps ? p.count : kMaxPlanSteps;
  for (uint32_t k = 0; k < n; ++k) {
    const PlanStep &s = p.steps[k];
    h = Mix(h, s.unit);
    h = Mix(h, static_cast<uint8_t>(s.kind));
    h = Mix(h, s.target);
    h = Mix(h, s.pos.x);
    h = Mix(h, s.pos.y);
    h = Mix(h, s.slot);
  }
  return h;
}

// What: один шаг плана внутри ветви (Move/Attack/Cast по строкам).
// Low-level: MoveTo/Attack/Cast, вербов в игру нет.
// Cost: ноль; без аллокаций и локов.
// Thread: owning thread ветви.
inline bool ApplyStep(World &w, const PlanStep &s) noexcept {
  switch (s.kind) {
    case PlanStepKind::Move:
      return w.MoveTo(s.unit, s.pos);
    case PlanStepKind::Attack:
      return w.Attack(s.unit, s.target);
    case PlanStepKind::Cast:
      return w.Cast(s.unit, s.slot, s.target) == CastVerdict::Ok;
    default:
      return false;
  }
}

// What: план комбинации j: смешанная система счисления по вариантам юнитов
// (юнит 0 — младший разряд; юниты без вариантов — hold, шага нет).
// Low-level: арифметика + копии шагов, вербов нет.
// Cost: O(own_count), без аллокаций и локов.
// Thread: any.
inline void ComboPlan(const uint32_t *own, const UnitOptions *per_unit, uint32_t own_count,
                      uint32_t combo, Plan &out) noexcept {
  out.count = 0u;
  if (own == nullptr || per_unit == nullptr || own_count == 0u || own_count > kMaxOwnUnits)
    return;
  uint32_t tmp = combo;
  for (uint32_t u = 0; u < own_count; ++u) {
    uint32_t c = per_unit[u].count;
    if (c > kMaxOptionsPerUnit)
      c = kMaxOptionsPerUnit;
    if (c == 0u)
      continue;
    const uint32_t d = tmp % c;
    tmp /= c;
    if (out.count >= kMaxPlanSteps)
      return;
    PlanStep s = per_unit[u].options[d];
    s.unit = own[u];
    out.steps[out.count++] = s;
  }
}

// What: число комбинаций (произведение с насыщением на cap; hold-юнит —
// множитель 1).
// Low-level: арифметика, вербов нет.
// Cost: O(own_count), без аллокаций и локов.
// Thread: any.
inline uint32_t ComboTotal(const UnitOptions *per_unit, uint32_t own_count,
                           uint32_t cap) noexcept {
  if (per_unit == nullptr || own_count == 0u || own_count > kMaxOwnUnits || cap == 0u)
    return 0u;
  uint64_t total = 1u;
  for (uint32_t u = 0; u < own_count; ++u) {
    uint64_t c = per_unit[u].count;
    if (c > kMaxOptionsPerUnit)
      c = kMaxOptionsPerUnit;
    if (c == 0u)
      c = 1u;
    total *= c;
    if (total >= cap)
      return cap;
  }
  return static_cast<uint32_t>(total);
}

} // namespace detail

// Пустая forward-declaration для tools/api_docs.py: его парсер не снимает
// mid-file namespace на голом } (приём из dota/context.hpp: struct GameOrders),
// эта строка с ; роняет глубину и выводит detail из стека. Рантайма нет.
struct SimSearchDetailSync;

// What: санация тюнинга врага (пороги — в [0, 1], attack/flee упорядочены,
// иначе одна ветвь Sampled недостижима; дистанция — неотрицательна).
// Low-level: арифметика через detail::Clamp01, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль; без аллокаций и локов.
// Source: —
// Since: —
inline EnemyTuning ClampEnemyTuning(const EnemyTuning &t) noexcept {
  EnemyTuning o = t;
  o.flee_hp_frac = detail::Clamp01(o.flee_hp_frac);
  o.sample_attack_p = detail::Clamp01(o.sample_attack_p);
  o.sample_flee_p = detail::Clamp01(o.sample_flee_p);
  if (o.sample_flee_p < o.sample_attack_p) {
    const float tmp = o.sample_attack_p;
    o.sample_attack_p = o.sample_flee_p;
    o.sample_flee_p = tmp;
  }
  if (!(o.flee_distance >= 0.0f))
    o.flee_distance = 0.0f;
  return o;
}

// What: цель мертва (1) или нет (0); плохой индекс — 0.
// Low-level: чтение строки, вербов нет.
// Cost: O(дельт) поиск, без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(дельт) поиск, без аллокаций и локов.
// Source: —
// Since: —
inline float ScoreKill(const World &w, const ScoreCtx &ctx) noexcept {
  if (ctx.target >= w.Size())
    return 0.0f;
  return w.Get(ctx.target).alive ? 0.0f : 1.0f;
}

// What: доля hp своего юнита me в [0, 1]; плохой индекс — 0.
// Low-level: чтение строки, вербов нет.
// Cost: O(дельт) поиск, без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(дельт) поиск, без аллокаций и локов.
// Source: —
// Since: —
inline float ScoreHpLeft(const World &w, const ScoreCtx &ctx) noexcept {
  if (ctx.me >= w.Size())
    return 0.0f;
  const Unit &u = w.Get(ctx.me);
  if (u.max_hp <= 0.0f)
    return 0.0f;
  return detail::Clamp01(u.hp / u.max_hp);
}

// What: доля маны своего юнита me в [0, 1]; плохой индекс — 0.
// Low-level: чтение строки, вербов нет.
// Cost: O(дельт) поиск, без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(дельт) поиск, без аллокаций и локов.
// Source: —
// Since: —
inline float ScoreManaLeft(const World &w, const ScoreCtx &ctx) noexcept {
  if (ctx.me >= w.Size())
    return 0.0f;
  const Unit &u = w.Get(ctx.me);
  if (u.max_mana <= 0.0f)
    return 0.0f;
  return detail::Clamp01(u.mana / u.max_mana);
}

// What: доля урона по цели от hp до ветви в [0, 1]; плохой индекс или
// неположительный базовый hp — 0.
// Low-level: чтение строки, вербов нет.
// Cost: O(дельт) поиск, без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(дельт) поиск, без аллокаций и локов.
// Source: —
// Since: —
inline float ScoreDamage(const World &w, const ScoreCtx &ctx) noexcept {
  if (ctx.target >= w.Size() || ctx.target_hp_before <= 0.0f)
    return 0.0f;
  const Unit &u = w.Get(ctx.target);
  return detail::Clamp01((ctx.target_hp_before - u.hp) / ctx.target_hp_before);
}

// What: риск своих: 1 минус минимальная доля hp (мёртвый — 0); своих нет — 0.
// Low-level: проход по своим, вербов нет.
// Cost: O(own_count), без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(own_count), без аллокаций и локов.
// Source: —
// Since: —
inline float ScoreRisk(const World &w, const ScoreCtx &ctx) noexcept {
  const uint32_t n = ctx.own_count < kMaxOwnUnits ? ctx.own_count : kMaxOwnUnits;
  if (n == 0u)
    return 0.0f;
  float min_frac = 1.0f;
  for (uint32_t k = 0; k < n; ++k) {
    const uint32_t i = ctx.own[k];
    if (i >= w.Size() || !w.Get(i).alive) {
      min_frac = 0.0f;
      break;
    }
    const Unit &u = w.Get(i);
    const float f = u.max_hp > 0.0f ? u.hp / u.max_hp : 1.0f;
    if (f < min_frac)
      min_frac = f;
  }
  return detail::Clamp01(1.0f - min_frac);
}

// What: доля живых своих; своих нет — 1 (потерь нет).
// Low-level: проход по своим, вербов нет.
// Cost: O(own_count), без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(own_count), без аллокаций и локов.
// Source: —
// Since: —
inline float ScoreSurvival(const World &w, const ScoreCtx &ctx) noexcept {
  const uint32_t n = ctx.own_count < kMaxOwnUnits ? ctx.own_count : kMaxOwnUnits;
  if (n == 0u)
    return 1.0f;
  uint32_t alive = 0u;
  for (uint32_t k = 0; k < n; ++k) {
    const uint32_t i = ctx.own[k];
    if (i < w.Size() && w.Get(i).alive)
      ++alive;
  }
  return static_cast<float>(alive) / static_cast<float>(n);
}

// What: близость me к якорю: anchor_range > 0 — 1 минус доля дистанции,
// иначе 1 в радиусе прибытия (<= 1), иначе 0; плохой me — 0.
// Low-level: чтение двух позиций, вербов нет.
// Cost: O(дельт) поиск, без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(дельт) поиск, без аллокаций и локов.
// Source: —
// Since: —
inline float ScoreReach(const World &w, const ScoreCtx &ctx) noexcept {
  if (ctx.me >= w.Size())
    return 0.0f;
  const Vec3 p = w.Get(ctx.me).pos;
  const float dx = p.x - ctx.anchor.x;
  const float dy = p.y - ctx.anchor.y;
  const float d2 = dx * dx + dy * dy;
  if (ctx.anchor_range <= 0.0f)
    return d2 <= 1.0f ? 1.0f : 0.0f;
  const float d = ::fn::Sqrt(d2);
  return detail::Clamp01(1.0f - d / ctx.anchor_range);
}

// What: цель мертва (предикат успеха для chance по умолчанию).
// Low-level: ScoreKill >= 1, вербов нет.
// Cost: O(дельт) поиск, без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(дельт) поиск, без аллокаций и локов.
// Source: —
// Since: —
inline bool GoalTargetDead(const World &w, const ScoreCtx &ctx) noexcept {
  return ScoreKill(w, ctx) >= 1.0f;
}

// What: приказы врага внутри ветви по модели (W-06): детерминированный обход
// по индексам; Passive — ничего; Likely — бегство ниже flee_hp_frac, иначе
// атака ближайшего своего; Worst — атака самого слабого своего; Sampled —
// случайная политика из сида; Profile/Custom — хук автора (null — Passive).
// Союзники (team == own_team, не свои) не трогаются; юниты прочих команд —
// противник. Тюнинг санируется через ClampEnemyTuning.
// Low-level: MoveTo/Attack (+ хук), вербов в игру нет.
// Cost: O(строки), без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(строки), без аллокаций и локов.
// Source: —
// Since: —
inline void ApplyEnemyBehavior(World &w, const uint32_t *own, uint32_t own_count, uint8_t own_team,
                               const EnemyModel &m, uint64_t seed) noexcept {
  if (own_count > 0u && own == nullptr)
    return;
  if (own_count > kMaxOwnUnits)
    own_count = kMaxOwnUnits;
  const EnemyTuning tun = ClampEnemyTuning(m.tuning);
  const uint32_t n = w.Size();
  if (m.policy == EnemyPolicy::Passive)
    return;
  if (m.policy == EnemyPolicy::Profile || m.policy == EnemyPolicy::Custom) {
    if (m.hook == nullptr)
      return;
    for (uint32_t e = 0u; e < n; ++e) {
      if (detail::IsOwn(own, own_count, e))
        continue;
      const Unit &u = w.Get(e);
      if (!u.alive || u.team == own_team)
        continue;
      m.hook(w, e, m.hook_ctx);
    }
    return;
  }
  if (m.policy == EnemyPolicy::Sampled) {
    fn::Rng rng(seed);
    for (uint32_t e = 0u; e < n; ++e) {
      if (detail::IsOwn(own, own_count, e))
        continue;
      const Unit &u = w.Get(e);
      if (!u.alive || u.team == own_team)
        continue;
      const uint32_t nearest = detail::NearestOwn(w, own, own_count, e);
      if (nearest == kNoIndex)
        continue;
      const float r = rng.NextFloat01();
      if (r < tun.sample_attack_p)
        w.Attack(e, nearest);
      else if (r < tun.sample_flee_p)
        detail::FleeFrom(w, e, nearest, tun.flee_distance);
    }
    return;
  }
  for (uint32_t e = 0u; e < n; ++e) {
    if (detail::IsOwn(own, own_count, e))
      continue;
    const Unit &u = w.Get(e);
    if (!u.alive || u.team == own_team)
      continue;
    if (m.policy == EnemyPolicy::Likely) {
      const uint32_t nearest = detail::NearestOwn(w, own, own_count, e);
      if (nearest == kNoIndex)
        continue;
      const float frac = u.max_hp > 0.0f ? u.hp / u.max_hp : 1.0f;
      if (frac < tun.flee_hp_frac)
        detail::FleeFrom(w, e, nearest, tun.flee_distance);
      else
        w.Attack(e, nearest);
    } else { // EnemyPolicy::Worst: жадное давление на самого слабого своего.
      uint32_t weak = kNoIndex;
      float weak_frac = 1.0f;
      for (uint32_t k = 0; k < own_count; ++k) {
        const uint32_t i = own[k];
        if (i >= n || !w.Get(i).alive)
          continue;
        const Unit &o = w.Get(i);
        const float f = o.max_hp > 0.0f ? o.hp / o.max_hp : 1.0f;
        if (weak == kNoIndex || f < weak_frac) {
          weak = i;
          weak_frac = f;
        }
      }
      if (weak != kNoIndex)
        w.Attack(e, weak);
    }
  }
}

// What: приказы плана внутри ветви (W-07/W-13): Move/Attack/Cast по строкам;
// ложь шага не прерывает остальные; итог — все ли шаги принялись. Своих и
// чужих не различает (сухой прогон ветви); в игру уходит только отфильтрованное
// через PlanOwnSteps (см. ApplyPlanChecked).
// Low-level: MoveTo/Attack/Cast, вербов в игру нет.
// Cost: O(шагов), без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(шагов), без аллокаций и локов.
// Source: —
// Since: —
inline bool ApplyPlan(World &w, const Plan &p) noexcept {
  bool ok = true;
  const uint32_t n = p.count < kMaxPlanSteps ? p.count : kMaxPlanSteps;
  for (uint32_t k = 0; k < n; ++k)
    ok = detail::ApplyStep(w, p.steps[k]) && ok;
  return ok;
}

// What: приказы плана только своих юнитов (W-13, граница ветви/игры): шаги
// чужих строк пропускаются (не применяются), итог — false при пропуске или
// лжи любого шага. Единственный путь применения плана к живой игре —
// отфильтровать через PlanOwnSteps и отправить ордерами.
// Low-level: IsOwn + MoveTo/Attack/Cast, вербов в игру нет.
// Cost: O(шагов x own_count), без аллокаций и локов.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(шагов x own_count), без аллокаций и локов.
// Source: —
// Since: —
inline bool ApplyPlanChecked(World &w, const Plan &p, const uint32_t *own,
                             uint32_t own_count) noexcept {
  if (own_count > 0u && own == nullptr)
    return false;
  if (own_count > kMaxOwnUnits)
    own_count = kMaxOwnUnits;
  bool ok = true;
  const uint32_t n = p.count < kMaxPlanSteps ? p.count : kMaxPlanSteps;
  for (uint32_t k = 0; k < n; ++k) {
    if (!detail::IsOwn(own, own_count, p.steps[k].unit)) {
      ok = false;
      continue;
    }
    ok = detail::ApplyStep(w, p.steps[k]) && ok;
  }
  return ok;
}

// What: шаги плана только своих юнитов (W-13, конверсия в ордера M-02):
// пишет шаги с unit из own по порядку, чужие отбрасывает; итог — число
// записанных шагов. Плагин маппит строки в живые Handle через ветвь и
// отправляет каждый шаг через orders::Submit с OrderOpts.tag_hash от
// PlanTagHash (origin = Plan).
// Low-level: IsOwn + копии шагов, вербов нет.
// Cost: O(шагов x own_count), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(шагов x own_count), без аллокаций и локов.
// Source: —
// Since: —
inline uint32_t PlanOwnSteps(const Plan &p, const uint32_t *own, uint32_t own_count,
                             PlanStep *out, uint32_t cap) noexcept {
  if (out == nullptr || cap == 0u)
    return 0u;
  if (cap > kMaxPlanSteps)
    cap = kMaxPlanSteps;
  if (own_count > 0u && own == nullptr)
    return 0u;
  if (own_count > kMaxOwnUnits)
    own_count = kMaxOwnUnits;
  uint32_t n = 0u;
  const uint32_t total = p.count < kMaxPlanSteps ? p.count : kMaxPlanSteps;
  for (uint32_t k = 0; k < total && n < cap; ++k) {
    if (detail::IsOwn(own, own_count, p.steps[k].unit))
      out[n++] = p.steps[k];
  }
  return n;
}

// What: origin-штамп плана для конвейера ордеров M-02 (W-13): свёртка хеша
// плана в 32 бита; плагин кладёт её в OrderOpts.tag_hash при orders::Submit,
// ноль не возвращается (0 — «без origin»).
// Low-level: PlanHash + свёртка XOR, вербов нет.
// Cost: O(шагов), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(шагов), без аллокаций и локов.
// Source: —
// Since: —
inline Hash32 PlanTagHash(const Plan &p) noexcept {
  const uint64_t h = detail::PlanHash(p);
  const uint32_t folded = static_cast<uint32_t>(h) ^ static_cast<uint32_t>(h >> 32u);
  return folded != 0u ? folded : 1u;
}

// What: совместные планы из вариантов по юнитам (W-07, декомпозиция): смешанная
// система счисления (юнит 0 — младший разряд), юниты без вариантов — hold;
// останавливается на cap; итог — число записанных планов.
// Low-level: ComboPlan по порядку, вербов нет.
// Cost: O(cap x own_count), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(cap x own_count), без аллокаций и локов.
// Source: —
// Since: —
inline uint32_t BuildJointPlans(const uint32_t *own, uint32_t own_count, const UnitOptions *per_unit,
                                Plan *out, uint32_t cap) noexcept {
  if (own == nullptr || per_unit == nullptr || out == nullptr || own_count == 0u ||
      own_count > kMaxOwnUnits || cap == 0u)
    return 0u;
  if (cap > kMaxCandidates)
    cap = kMaxCandidates;
  const uint32_t total = detail::ComboTotal(per_unit, own_count, cap);
  for (uint32_t j = 0; j < total; ++j)
    detail::ComboPlan(own, per_unit, own_count, j, out[j]);
  return total;
}

// What: стартует поиск на копии корня (W-09): копирует входы, считает combos
// (перечисление капается только табличным kMaxCandidates, не бюджетом),
// пустой ctx.own наследует своих из SearchParams, взводит deadline_at по
// часам (нет часов — только max_nodes).
// Low-level: копии + ComboTotal, вербов нет.
// Cost: копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
// Source: —
// Since: —
inline SearchState InitSearch(const World &root, const SearchParams &p,
                              const SearchConfig &cfg) noexcept {
  SearchState st{};
  st.root = root;
  st.cfg = cfg;
  st.combos = 0u;
  if (p.own_count > 0u && p.own_count <= kMaxOwnUnits && p.own != nullptr) {
    st.own_count = p.own_count;
    st.own_team = p.own_team;
    for (uint32_t u = 0; u < p.own_count; ++u) {
      st.own[u] = p.own[u];
      if (p.options != nullptr) {
        st.options[u] = p.options[u];
        if (st.options[u].count > kMaxOptionsPerUnit)
          st.options[u].count = kMaxOptionsPerUnit;
      }
    }
    if (st.cfg.ctx.own_count == 0u) {
      st.cfg.ctx.own_count = st.own_count;
      for (uint32_t u = 0; u < st.own_count; ++u)
        st.cfg.ctx.own[u] = st.own[u];
    }
    st.combos = detail::ComboTotal(st.options, st.own_count, kMaxCandidates);
  }
  for (uint32_t j = 0; j < kMaxCandidates; ++j) {
    st.coarse[j] = 0.0f;
    st.seen_key[j] = 0u;
    st.seen_out[j] = Outcome{};
    st.seen_hash[j] = 0u;
  }
  for (uint32_t t = 0; t < kRefineTopMax; ++t)
    st.refine_idx[t] = 0u;
  if (cfg.deadline_sec > 0.0 && ::fn::HasClock())
    st.deadline_at = ::fn::NowSeconds() + cfg.deadline_sec;
  st.started = true;
  return st;
}

namespace detail {

// What: прогоны комбинации: форк корня, точность, план своих, поведение врага,
// горизонт, оценка и цель; nodes++ за прогон (узел = прогон, комбинация из
// runs прогонов атомарна для бюджета SearchStep); out_hash — хеш ветви
// лучшего прогона.
// Low-level: Fork/SetFidelity/ApplyPlan/ApplyEnemyBehavior/Advance, вербов нет.
// Cost: O(прогоны x (строки + strikes)), без аллокаций и локов.
// Thread: owning thread ветви.
inline Outcome EvalCombo(SearchState &st, const Plan &plan, uint32_t combo,
                         Fidelity fid, uint64_t &out_hash) noexcept {
  Outcome o{};
  out_hash = 0u;
  const uint32_t runs = RunCount(st.cfg);
  float sum = 0.0f;
  float worst = 0.0f;
  float best_v = 0.0f;
  uint32_t hits = 0u;
  uint32_t unk = 0u;
  for (uint32_t s = 0; s < runs; ++s) {
    World b = st.root.Fork();
    b.SetFidelity(fid);
    ApplyPlan(b, plan);
    ApplyEnemyBehavior(b, st.own, st.own_count, st.own_team, st.cfg.enemy,
                       MixSeed(st.cfg.seed, combo, s));
    b.Advance(st.cfg.horizon);
    const float v = st.cfg.scores.Evaluate(b, st.cfg.ctx);
    sum += v;
    if (s == 0u || v < worst)
      worst = v;
    if (s == 0u || v > best_v) {
      best_v = v;
      out_hash = b.Hash();
    }
    if (st.cfg.goal != nullptr && st.cfg.goal(b, st.cfg.ctx))
      ++hits;
    if (b.HasUnknown())
      ++unk;
    ++st.nodes;
  }
  o.mean = sum / static_cast<float>(runs);
  o.worst = worst;
  o.chance = static_cast<float>(hits) / static_cast<float>(runs);
  o.unknown_share = static_cast<float>(unk) / static_cast<float>(runs);
  o.samples = runs;
  return o;
}

} // namespace detail

// Пустая forward-declaration для tools/api_docs.py: та же синхронизация стека,
// что SimSearchDetailSync выше (второй detail-блок файла). Рантайма нет.
struct SimSearchEvalSync;

// What: истёк ли срок поиска при незавершённом фронте (положительный путь
// покрыт детерминированно через прошедший deadline_at, живой expiry тестами
// не гоняется).
// Low-level: чтение часов через HasClock-сторож, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль; без аллокаций и локов.
// Source: —
// Since: —
inline bool SearchTimedOut(const SearchState &st) noexcept {
  if (!st.started || st.deadline_at <= 0.0 || !::fn::HasClock())
    return false;
  if (::fn::NowSeconds() < st.deadline_at)
    return false;
  return st.has_recheck || st.cursor < st.combos ||
         (st.refining && st.refine_done < st.refine_total);
}

// What: кусок поиска до budget_nodes узлов (W-09/W-10): сначала recheck после
// NextTick, затем coarse-скан с дедупликацией повторов плана (только движковые
// политики врага при runs == 1), затем refine лучших на refine_fidelity;
// комбинация из runs прогонов атомарна (не хватает бюджета или запаса
// max_nodes — шаг её пропускает без частичного прогресса и overshoot);
// итог — true, если остался фронт работ. Истёкший срок — ложь (Best забирать,
// продолжать — через NextTick с новым сроком).
// Low-level: EvalCombo + отбор вставки, вербов нет.
// Cost: O(budget x (строки + strikes)), без аллокаций и локов.
// Thread: owning thread (Reflex-контекст не блокируется: шаг ограничен).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(budget x (строки + strikes)), без аллокаций и локов.
// Source: —
// Since: —
inline bool SearchStep(SearchState &st, uint32_t budget_nodes) noexcept {
  if (!st.started)
    return false;
  if (SearchTimedOut(st))
    return false;
  const uint32_t runs = detail::RunCount(st.cfg);
  const bool dedupe = runs == 1u &&
                      (st.cfg.enemy.policy == EnemyPolicy::Passive ||
                       st.cfg.enemy.policy == EnemyPolicy::Likely ||
                       st.cfg.enemy.policy == EnemyPolicy::Worst);
  const bool fits = st.nodes < st.cfg.max_nodes && st.cfg.max_nodes - st.nodes >= runs;
  uint32_t budget = budget_nodes;
  if (st.has_recheck && runs <= budget && fits) {
    st.has_recheck = false;
    uint64_t h = 0u;
    Outcome o = detail::EvalCombo(st, st.recheck, kNoIndex, st.cfg.refine_fidelity, h);
    st.best.plan = st.recheck;
    st.best.has_plan = true;
    st.best.outcome = o;
    st.best.nodes = st.nodes;
    st.best.best_hash = h;
    st.best.refined = true;
    budget -= runs;
  }
  const Fidelity prescreen =
      st.cfg.refine_top == 0u ? st.cfg.refine_fidelity : Fidelity::Coarse;
  const bool eval_refined = prescreen == st.cfg.refine_fidelity;
  while (budget > 0u && st.cursor < st.combos && st.nodes < st.cfg.max_nodes) {
    if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at)
      break;
    const uint32_t combo =
        st.combos > 0u ? (st.scan_origin + st.cursor) % st.combos : 0u;
    Plan plan{};
    detail::ComboPlan(st.own, st.options, st.own_count, combo, plan);
    Outcome o{};
    uint64_t h = 0u;
    if (dedupe) {
      const uint64_t key = detail::PlanHash(plan);
      uint32_t found = st.seen_count + 1u;
      for (uint32_t k = 0; k < st.seen_count; ++k) {
        if (st.seen_key[k] == key) {
          found = k;
          break;
        }
      }
      if (found <= st.seen_count) {
        o = st.seen_out[found];
        h = st.seen_hash[found];
      } else {
        if (runs > budget || !(st.nodes < st.cfg.max_nodes &&
                               st.cfg.max_nodes - st.nodes >= runs))
          break;
        o = detail::EvalCombo(st, plan, combo, prescreen, h);
        budget -= runs;
        if (st.seen_count < kMaxCandidates) {
          st.seen_key[st.seen_count] = key;
          st.seen_out[st.seen_count] = o;
          st.seen_hash[st.seen_count] = h;
          ++st.seen_count;
        }
      }
    } else {
      if (runs > budget || !(st.nodes < st.cfg.max_nodes &&
                             st.cfg.max_nodes - st.nodes >= runs))
        break;
      o = detail::EvalCombo(st, plan, combo, prescreen, h);
      budget -= runs;
    }
    st.coarse[combo] = o.mean;
    if (!st.best.has_plan ||
        (o.mean > st.best.outcome.mean && (!st.best.refined || eval_refined))) {
      st.best.plan = plan;
      st.best.has_plan = true;
      st.best.outcome = o;
      st.best.nodes = st.nodes;
      st.best.best_hash = h;
      st.best.refined = eval_refined;
    }
    ++st.cursor;
  }
  if (st.cursor >= st.combos && !st.refining) {
    uint32_t take = st.cfg.refine_top;
    if (take > kRefineTopMax)
      take = kRefineTopMax;
    if (take > st.combos)
      take = st.combos;
    uint32_t placed = 0u;
    uint64_t sel_hash[kRefineTopMax]{};
    for (uint32_t j = 0; j < st.combos; ++j) {
      uint64_t hj = 0u;
      if (dedupe) {
        Plan pj{};
        detail::ComboPlan(st.own, st.options, st.own_count, j, pj);
        hj = detail::PlanHash(pj);
        bool dup = false;
        for (uint32_t t = 0; t < placed; ++t) {
          if (sel_hash[t] == hj) {
            dup = true;
            break;
          }
        }
        if (dup)
          continue;
      }
      const float v = st.coarse[j];
      uint32_t at = placed;
      for (uint32_t t = 0; t < placed; ++t) {
        if (v > st.coarse[st.refine_idx[t]]) {
          at = t;
          break;
        }
      }
      if (at < take) {
        const uint32_t last = placed < take ? placed : take - 1u;
        for (uint32_t t = last; t > at; --t) {
          st.refine_idx[t] = st.refine_idx[t - 1u];
          sel_hash[t] = sel_hash[t - 1u];
        }
        st.refine_idx[at] = j;
        sel_hash[at] = hj;
        if (placed < take)
          ++placed;
      }
    }
    st.refine_total = placed;
    st.refine_done = 0u;
    st.refining = true;
  }
  while (runs <= budget && st.refining && st.refine_done < st.refine_total &&
         st.nodes < st.cfg.max_nodes && st.cfg.max_nodes - st.nodes >= runs) {
    if (st.deadline_at > 0.0 && ::fn::HasClock() && ::fn::NowSeconds() >= st.deadline_at)
      break;
    const uint32_t combo = st.refine_idx[st.refine_done];
    Plan plan{};
    detail::ComboPlan(st.own, st.options, st.own_count, combo, plan);
    uint64_t h = 0u;
    Outcome o = detail::EvalCombo(st, plan, combo, st.cfg.refine_fidelity, h);
    budget -= runs;
    st.coarse[combo] = o.mean;
    if (!st.best.refined || o.mean > st.best.outcome.mean) {
      st.best.plan = plan;
      st.best.has_plan = true;
      st.best.outcome = o;
      st.best.nodes = st.nodes;
      st.best.best_hash = h;
      st.best.refined = true;
    }
    ++st.refine_done;
  }
  const bool coarse_left = st.cursor < st.combos;
  const bool refine_left = st.refining && st.refine_done < st.refine_total;
  const bool budget_left = st.nodes < st.cfg.max_nodes;
  return (coarse_left || refine_left) && budget_left && !SearchTimedOut(st);
}

// What: лучший найденный ответ в любой момент (W-09 anytime): валиден после
// первого узла (до refine — coarse, refined == false; при refine_top == 0
// coarse идёт на refine-точности и refined == true сразу).
// Low-level: копия результата, вербов нет.
// Cost: копия плана (~100 Б), без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — копия плана (~100 Б), без аллокаций и локов.
// Source: —
// Since: —
inline SearchResult SearchBest(const SearchState &st) noexcept { return st.best; }

// What: продолжение между тиками (W-10): корень заменяется свежим, таблицы
// прошлой эпохи сбрасываются, скан продолжается с места остановки
// (scan_origin — round-robin: тик с малым бюджетом не топчется на префиксе),
// инкумбент переоценивается первым (Best снова валиден после одного узла),
// срок обновляется.
// Low-level: копии + сброс счётчиков, вербов нет.
// Cost: копия корня (8 КиБ), без аллокаций и локов.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — копия корня (8 КиБ), без аллокаций и локов.
// Source: —
// Since: —
inline void SearchNextTick(SearchState &st, const World &fresh) noexcept {
  if (!st.started)
    return;
  if (st.best.has_plan) {
    st.recheck = st.best.plan;
    st.has_recheck = true;
  }
  st.root = fresh;
  st.scan_origin = st.combos > 0u ? (st.scan_origin + st.cursor) % st.combos : 0u;
  st.cursor = 0u;
  st.seen_count = 0u;
  st.refine_total = 0u;
  st.refine_done = 0u;
  st.refining = false;
  st.best = SearchResult{};
  st.nodes = 0u;
  st.deadline_at = 0.0;
  if (st.cfg.deadline_sec > 0.0 && ::fn::HasClock())
    st.deadline_at = ::fn::NowSeconds() + st.cfg.deadline_sec;
}

} // namespace dota::sim

static_assert(std::is_trivially_copyable_v<dota::sim::PlanStep>,
              "sim_search::PlanStep must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::Plan>,
              "sim_search::Plan must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::ScoreCtx>,
              "sim_search::ScoreCtx must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::SearchConfig>,
              "sim_search::SearchConfig must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::sim::SearchState>,
              "sim_search::SearchState must stay trivially copyable (AGENTS.md p.4)");