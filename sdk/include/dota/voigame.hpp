#pragma once

// SAM-245 [plan_v3 I-08, I-13, I-14, I-16, I-23; В6-11]: решения в
// неопределённости и прогноз движения. Только честная математика поверх
// легальных входов вызывателя (I-25: без ML); скрытое состояние сервера
// не читается, где данных нет — равномерный prior и нулевое доверие.
//
// Пять маленьких частей одним заголовком без новых ABI-вербов
// (kCurrentApiVersion не тронута), header-only, CRT-free: фиксированные
// массивы, без исключений и RTTI, без STL-контейнеров с дефолтным
// аллокатором, без пользовательских макросов, всё noexcept. Состояние —
// POD в экземпляре (HotState-совместимо: тривиально копируемые типы
// без vtable и указателей). Детерминизм: вся случайность — из явного
// fn::Rng вызывателя; тот же сид даёт те же ответы бит-в-бит.
//
// - dota::voi (I-08): ценность информации. BestFixed — лучший вариант
//   без разведки; PerfectInfoValue — выигрыш всезнания; ProbeInfoValue —
//   матожидание после неидеального наблюдения (матрица правдоподобия;
//   выигрыш зонда = возврат минус BestFixed); DecideProbe —
//   «разведать или действовать» по сравнению ценности со стоимостью.
// - dota::pomdp (I-13): малые дискретные POMDP поверх убеждений В6-10.
//   Belief — распределение по скрытым состояниям; BayesUpdate — точный
//   байесовский шаг по явным матрицам переходов/наблюдений; SolvePOMDP —
//   однобзорный lookahead с прокаткой: общие сценарии между вариантами
//   (I-15: один и тот же набор сидов на все действия — общие случайные
//   числа), первый ход — кандидат, дальше — политика прокатки автора
//   (null — держать ход; не-null видит истинное состояние: верхняя
//   clairvoyant-оценка при horizon > 1, наблюдения в прокатку не входят).
// - dota::game (I-14): матричные игры 2x2 с нулевой суммой. SolveZeroSum2x2 —
//   седло либо смешанный Нэш в замкнутой форме; BestResponse* — лучший
//   ответ на фиксированную смесь оппонента; BlendMix — смешивание
//   безопасного Нэша с эксплуатирующим по уверенности в модели врага;
//   LevelKRow — итерации лучших ответов (уровни мышления).
// - dota::opt (I-16): локальный поиск позиции в прямоугольнике: HillClimb2D
//   жадно идёт по 4-соседям с усадкой шага, рестарты — из сидированного
//   Rng; целевая функция — колбэк автора (урон, угроза, досягаемость).
// - dota::motion (I-23): кинематика + намерения. MotionTrack — кольцо
//   последних samples, скорость — МНК-наклон по осям, разворот —
//   угловая скорость между двумя последними сегментами; IMM-лайт из трёх
//   режимов (Stop/Straight/Turn): веса из скорости/разворота смешиваются
//   с prior намерений автора (I-07: Gank — ждать разворот), позиция —
//   смесь «стоять» и линейной экстраполяции, доверие — со скидкой
//   за разворот (как predict::WithTurn).
//
// shortcut: POMDP — один шаг вглубь без дерева (receding horizon: решатель
// зовётся каждый тик поверх свежего Belief, дерево POMCP/DESPOT — апгрейд,
// когда понадобится глубина >1 с ветвлением наблюдений).
// shortcut: игры — только 2x2 в замкнутой форме (дуэли «уклониться влево
// или вправо»); CFR — офлайн-данные пакета, не код (план так и требует).
// shortcut: оптимизация — только Box (прямоугольник); круги запрета и
// гладкие градиенты — вне модели, целевая функция их уже учитывает.
// shortcut: трек — плоская 2D-кинематика без навмеша (путь — в
// predict::AlongPath); разворот не гнёт траекторию, а режет доверие.

#include "dota/spaces.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "fn/estimate.hpp"
#include "fn/hash.hpp"
#include "fn/math.hpp"
#include "fn/rand.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace dota::voi {

namespace detail_voi {

// What: зажать долю в [0, 1] (NaN даёт 0: сравнение ложно).
// Low-level: два сравнения, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float Clamp01(float v) noexcept {
  if (!(v >= 0.0f))
    return 0.0f;
  if (v > 1.0f)
    return 1.0f;
  return v;
}

// What: взвешенная сумма строки матрицы выигрышей по prior.
// Low-level: цикл по гипотезам, ни во что не lowers.
// Cost: O(n_hyp); без аллокаций.
// Thread: any.
inline float RowEv(const float *pay, uint32_t n_hyp, const float *prior,
                   uint32_t row, uint32_t stride) noexcept {
  float ev = 0.0f;
  for (uint32_t h = 0; h < n_hyp; ++h)
    ev += pay[row * stride + h] * prior[h];
  return ev;
}

} // namespace detail_voi

// What: максимум гипотез/вариантов/наблюдений в отчётах VOI.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxHyp = 8u;
// What: максимум вариантов действий в отчётах VOI.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxAct = 8u;
// What: максимум исходов зонда в отчётах VOI.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxObs = 8u;

// What: лучший фиксированный вариант: матожидание строк payoff по prior
// What: (больше капа — берутся первые kMaxAct/kMaxHyp).
// Low-level: цикл по вариантам поверх detail_voi::RowEv, вербов нет.
// Cost: O(n_act * n_hyp); без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n_act * n_hyp); без аллокаций.
// Source: —
// Since: —
inline uint32_t BestFixedAction(const float *pay, uint32_t n_act,
                                uint32_t n_hyp, const float *prior,
                                float *out_value) noexcept {
  uint32_t best = 0u;
  float best_ev = 0.0f;
  bool has = false;
  const uint32_t na = n_act < kMaxAct ? n_act : kMaxAct;
  const uint32_t nh = n_hyp < kMaxHyp ? n_hyp : kMaxHyp;
  if (na == 0u || nh == 0u || pay == nullptr || prior == nullptr) {
    if (out_value != nullptr)
      *out_value = 0.0f;
    return 0u;
  }
  for (uint32_t a = 0; a < na; ++a) {
    // shortcut: stride исходный n_hyp — кап режет только счёт, не шаг.
    const float ev = detail_voi::RowEv(pay, nh, prior, a, n_hyp);
    if (!has || ev > best_ev) {
      has = true;
      best = a;
      best_ev = ev;
    }
  }
  if (out_value != nullptr)
    *out_value = has ? best_ev : 0.0f;
  return best;
}

// What: отчёт о ценности всезнания: лучший вариант и матожидание без
// What: разведки, матожидание с ней, их разница (value >= 0).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct PerfectReport {
  uint32_t action_now = 0u;
  float ev_now = 0.0f;
  float ev_perfect = 0.0f;
  float value = 0.0f;
};

// What: ценность идеальной разведки (EVPI): среднее по гипотезам от
// What: максимума по вариантам минус лучший фиксированный вариант.
// What: Пустые размерности — нулевой отчёт; value зажата снизу нулём;
// What: больше капа — берутся первые kMaxAct/kMaxHyp.
// Low-level: два прохода по payoff, вербов нет.
// Cost: O(n_act * n_hyp); без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n_act * n_hyp); без аллокаций.
// Source: —
// Since: —
inline PerfectReport PerfectInfoValue(const float *pay, uint32_t n_act,
                                      uint32_t n_hyp,
                                      const float *prior) noexcept {
  PerfectReport r{};
  const uint32_t na = n_act < kMaxAct ? n_act : kMaxAct;
  const uint32_t nh = n_hyp < kMaxHyp ? n_hyp : kMaxHyp;
  if (na == 0u || nh == 0u || pay == nullptr || prior == nullptr)
    return r;
  r.action_now = BestFixedAction(pay, n_act, n_hyp, prior, &r.ev_now);
  float perfect = 0.0f;
  for (uint32_t h = 0; h < nh; ++h) {
    float m = pay[h];
    for (uint32_t a = 1; a < na; ++a) {
      // shortcut: stride исходный n_hyp — кап режет только счёт, не шаг.
      const float v = pay[a * n_hyp + h];
      if (v > m)
        m = v;
    }
    perfect += prior[h] * m;
  }
  r.ev_perfect = perfect;
  const float v = perfect - r.ev_now;
  r.value = v > 0.0f ? v : 0.0f;
  return r;
}

// What: матожидание лучшего решения после неидеального наблюдения
// What: (возврат, не выигрыш: выигрыш зонда = возврат минус BestFixed):
// What: сумма по исходам P(o) * max_a E[U | o]; like[o * n_hyp + h] = P(o|h).
// What: Пустые размерности и null-входы — 0; больше капа — первые
// What: kMaxAct/kMaxHyp/kMaxObs (stride матриц — исходные n_hyp).
// Low-level: цикл по исходам с posterior в регистрах, вербов нет.
// Cost: O(n_obs * n_act * n_hyp); без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n_obs * n_act * n_hyp); без аллокаций.
// Source: —
// Since: —
inline float ProbeInfoValue(const float *pay, uint32_t n_act, uint32_t n_hyp,
                            const float *prior, const float *like,
                            uint32_t n_obs) noexcept {
  const uint32_t na = n_act < kMaxAct ? n_act : kMaxAct;
  const uint32_t nh = n_hyp < kMaxHyp ? n_hyp : kMaxHyp;
  const uint32_t no = n_obs < kMaxObs ? n_obs : kMaxObs;
  if (na == 0u || nh == 0u || no == 0u || pay == nullptr ||
      prior == nullptr || like == nullptr)
    return 0.0f;
  float total = 0.0f;
  for (uint32_t o = 0; o < no; ++o) {
    float p_o = 0.0f;
    for (uint32_t h = 0; h < nh; ++h)
      // shortcut: stride исходный n_hyp — кап режет только счёт, не шаг.
      p_o += prior[h] * like[o * n_hyp + h];
    if (!(p_o > 0.0f))
      continue;
    float best = 0.0f;
    bool has = false;
    for (uint32_t a = 0; a < na; ++a) {
      float ev = 0.0f;
      for (uint32_t h = 0; h < nh; ++h)
        ev += prior[h] * like[o * n_hyp + h] * pay[a * n_hyp + h];
      ev /= p_o;
      if (!has || ev > best) {
        has = true;
        best = ev;
      }
    }
    if (has)
      total += p_o * best;
  }
  return total;
}

// What: решение «разведать или действовать»: зонд берётся, если его
// What: чистая ценность (info_value - cost) строго выше margin.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct ProbePick {
  bool scout = false;
  float net = 0.0f;
};

// What: сравнить ценность разведки со стоимостью: net = info - cost,
// What: scout — net строго больше margin (равенство — действовать).
// Low-level: два вычитания и сравнение, вербов нет.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline ProbePick DecideProbe(float info_value, float cost,
                             float margin = 0.0f) noexcept {
  ProbePick p{};
  p.net = info_value - cost;
  p.scout = p.net > margin;
  return p;
}

} // namespace dota::voi

static_assert(std::is_trivially_copyable_v<dota::voi::PerfectReport>,
              "voi::PerfectReport must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::voi::ProbePick>,
              "voi::ProbePick must stay trivially copyable (AGENTS.md p.4)");

namespace dota::pomdp {

namespace detail_pomdp {

// What: зажать долю в [0, 1] (NaN даёт 0: сравнение ложно).
// Low-level: два сравнения, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float Clamp01(float v) noexcept {
  if (!(v >= 0.0f))
    return 0.0f;
  if (v > 1.0f)
    return 1.0f;
  return v;
}

// What: поток сценария: те же (seed, sim) дают тот же поток для любого
// What: варианта (I-15: общие случайные числа — разница видна раньше).
// Low-level: конструктор fn::Rng поверх splitmix-наполнения, вербов нет.
// Cost: наполнение состояния; без аллокаций.
// Thread: any (генератор локальный).
inline fn::Rng SimRng(uint64_t seed, uint32_t sim, uint32_t salt) noexcept {
  return fn::Rng(seed + static_cast<uint64_t>(sim) * 131u +
                 static_cast<uint64_t>(salt));
}

} // namespace detail_pomdp

// What: максимум скрытых состояний дискретного POMDP.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxState = 8u;
// What: максимум вариантов действий POMDP-решателя за один вызов.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxPomdpAct = 8u;

// What: убеждение — распределение по скрытым состояниям (сумма 1;
// What: n — число живых состояний, хвост массива игнорируется).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: owning thread тика.
struct Belief {
  float p[kMaxState]{};
  uint32_t n = 0u;

  // What: нормировать в сумму 1 (пустая/нулевая масса — равномерное).
  // Low-level: два прохода по живой части, вербов нет.
  // Cost: O(n); без аллокаций.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: Cheap — O(n); без аллокаций.
  // Source: —
  // Since: —
  void Normalize() noexcept {
    const uint32_t m = n < kMaxState ? n : kMaxState;
    float total = 0.0f;
    for (uint32_t i = 0; i < m; ++i)
      total += p[i];
    if (!(total > 0.0f)) {
      const float u = m > 0u ? 1.0f / static_cast<float>(m) : 0.0f;
      for (uint32_t i = 0; i < m; ++i)
        p[i] = u;
      return;
    }
    for (uint32_t i = 0; i < m; ++i)
      p[i] = detail_pomdp::Clamp01(p[i] / total);
  }

  // What: сэмпл скрытого состояния по убеждению (ISMCTS-ветви, I-12).
  // Low-level: fn::Rng вызывателя + линейный проход, вербов нет.
  // Cost: O(n); без аллокаций.
  // Thread: any (генератор принадлежит вызывающему).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n); без аллокаций.
  // Source: —
  // Since: —
  uint32_t Sample(fn::Rng &rng) const noexcept {
    const uint32_t m = n < kMaxState ? n : kMaxState;
    if (m == 0u)
      return 0u;
    const float r = rng.NextFloat01();
    float acc = 0.0f;
    for (uint32_t i = 0; i < m; ++i) {
      acc += p[i];
      if (r < acc)
        return i;
    }
    return m - 1u;
  }

  // shortcut: хвост за n игнорируется и здесь: равны только n и живая часть.
  constexpr bool operator==(const Belief &o) const noexcept {
    if (n != o.n)
      return false;
    const uint32_t m = n < kMaxState ? n : kMaxState;
    for (uint32_t i = 0; i < m; ++i) {
      if (p[i] != o.p[i])
        return false;
    }
    return true;
  }
};

// What: шаг симуляции автора: (состояние, действие) -> (состояние,
// What: наблюдение, награда); шум — только из rng (детерминизм по сиду).
// Low-level: прямой вызов указателя, вербов нет.
// Cost: вызов, без аллокаций и локов.
// Thread: owning thread решателя.
using StepFn = void (*)(uint32_t s, uint32_t a, fn::Rng &rng, void *ctx,
                         uint32_t *out_s, uint32_t *out_o,
                         float *out_r) noexcept;

// What: политика прокатки автора для шагов после первого (horizon > 1);
// What: null — держать кандидатный ход весь горизонт.
// Low-level: прямой вызов указателя, вербов нет.
// Cost: вызов, без аллокаций и локов.
// Thread: owning thread решателя.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — вызов, без аллокаций и локов.
// Source: —
// Since: —
using RolloutFn = uint32_t (*)(uint32_t s, void *ctx) noexcept;

// What: настройка POMDP-решателя: число сценариев, глубина прокатки, сид
// What: (тот же сид — те же Q бит-в-бит).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct PomdpCfg {
  uint32_t sims = 64u;
  uint32_t horizon = 1u;
  uint64_t seed = 1u;
};

// What: итог решателя: лучший вариант и его средняя награда; пусто —
// What: вариантов не было (has=false, вызыватель решает сам).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct PomdpAnswer {
  bool has = false;
  uint32_t action = 0u;
  float q = 0.0f;
};

// What: точный байесовский шаг убеждения: b'(s') пропорционально
// What: obs(s',a,o) * сумму_s trans(s,a,s') * b(s); trans —
// What: [(s * n_a + a) * n_s + s'], obs — [(s' * n_a + a) * n_o + o].
// What: Нулевая масса наблюдения — убеждение без изменений; индексы
// What: вне диапазона — без изменений.
// Low-level: два вложенных прохода по состояниям, вербов нет.
// Cost: O(n_s^2); без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — O(n_s^2); без аллокаций.
// Source: —
// Since: —
inline void BayesUpdate(Belief &b, uint32_t a, uint32_t o, const float *trans,
                        const float *obs, uint32_t n_a,
                        uint32_t n_o) noexcept {
  const uint32_t m = b.n < kMaxState ? b.n : kMaxState;
  if (m == 0u || trans == nullptr || obs == nullptr)
    return;
  if (a >= n_a || o >= n_o)
    return;
  float next[kMaxState]{};
  float total = 0.0f;
  for (uint32_t sp = 0; sp < m; ++sp) {
    float acc = 0.0f;
    for (uint32_t s = 0; s < m; ++s)
      acc += b.p[s] * trans[(s * n_a + a) * m + sp];
    next[sp] = acc * obs[(sp * n_a + a) * n_o + o];
    total += next[sp];
  }
  if (!(total > 0.0f))
    return;
  for (uint32_t sp = 0; sp < m; ++sp)
    b.p[sp] = detail_pomdp::Clamp01(next[sp] / total);
}

// What: однобзорный POMDP-решатель: Q(a) — средняя награда за sims
// What: сценариев (начальное состояние — из убеждения, дальше — StepFn +
// What: прокатка horizon шагов); побеждает максимум, равенство — первому.
// What: Сценарии общие между вариантами (тот же sim — те же стартовое
// What: состояние и шумы переходов/наблюдений для всех действий: общие
// What: случайные числа), поэтому итог детерминирован сидом. Прокатка —
// What: state-feedback: наблюдения шагов h >= 1 отбрасываются, RolloutFn
// What: видит истинное s (clairvoyant верхняя оценка при horizon > 1).
// What: Больше капа — первые kMaxPomdpAct вариантов; sims/horizon 0 — 1.
// What: out_q — средние Q по вариантам (null — не писать).
// Low-level: fn::Rng + вызовы StepFn/RolloutFn, вербов нет.
// Cost: O(sims * n_act * horizon) вызовов StepFn; без аллокаций.
// Thread: owning thread решателя.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(sims * n_act * horizon) вызовов StepFn; без аллокаций.
// Source: —
// Since: —
inline PomdpAnswer SolvePOMDP(const Belief &b, const uint32_t *actions,
                              uint32_t n_act, StepFn step, RolloutFn roll,
                              void *ctx, const PomdpCfg &cfg,
                              float *out_q) noexcept {
  PomdpAnswer ans{};
  const uint32_t na = n_act < kMaxPomdpAct ? n_act : kMaxPomdpAct;
  if (na == 0u || actions == nullptr || step == nullptr)
    return ans;
  const uint32_t sims = cfg.sims > 0u ? cfg.sims : 1u;
  const uint32_t hor = cfg.horizon > 0u ? cfg.horizon : 1u;
  for (uint32_t a = 0; a < na; ++a) {
    float sum = 0.0f;
    for (uint32_t i = 0; i < sims; ++i) {
      fn::Rng rs = detail_pomdp::SimRng(cfg.seed, i, 1u);
      // shortcut: ra без примеси a — один и тот же шум на все действия (CRN).
      fn::Rng ra = detail_pomdp::SimRng(rs.NextU64(), 0u, 2u);
      uint32_t s = b.Sample(rs);
      uint32_t cur_a = actions[a];
      float ret = 0.0f;
      for (uint32_t h = 0; h < hor; ++h) {
        uint32_t ns = s;
        uint32_t no = 0u;
        float nr = 0.0f;
        step(s, cur_a, ra, ctx, &ns, &no, &nr);
        ret += nr;
        s = ns;
        if (roll != nullptr && h + 1u < hor)
          cur_a = roll(s, ctx);
      }
      sum += ret;
    }
    const float q = sum / static_cast<float>(sims);
    if (out_q != nullptr)
      out_q[a] = q;
    if (!ans.has || q > ans.q) {
      ans.has = true;
      ans.action = actions[a];
      ans.q = q;
    }
  }
  return ans;
}

} // namespace dota::pomdp

static_assert(std::is_trivially_copyable_v<dota::pomdp::Belief>,
              "pomdp::Belief must stay trivially copyable (AGENTS.md p.4)");

namespace dota::game {

namespace detail_game {

// What: зажать долю в [0, 1] (NaN даёт 0: сравнение ложно).
// Low-level: два сравнения, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float Clamp01(float v) noexcept {
  if (!(v >= 0.0f))
    return 0.0f;
  if (v > 1.0f)
    return 1.0f;
  return v;
}

// What: матожидание строки r против смеси колонок q = P(col 0).
// Low-level: арифметика, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float RowEu(const float u[2][2], uint32_t r, float q) noexcept {
  return q * u[r][0] + (1.0f - q) * u[r][1];
}

// What: матожидание колонки c против смеси строк p = P(row 0) (выигрыш
// What: строкового игрока; колоночный минимизирует его же).
// Low-level: арифметика, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float ColEu(const float u[2][2], uint32_t c, float p) noexcept {
  return p * u[0][c] + (1.0f - p) * u[1][c];
}

} // namespace detail_game

// What: матрица выигрышей строкового игрока 2x2 (нулевая сумма: выигрыш
// What: одного — проигрыш другого; строки/колонки — ходы автора/врага).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct Matrix2 {
  float u[2][2]{};
};

// What: смешанная стратегия 2x2: вероятность нулевого хода (p0 = 1 —
// What: чистый нулевой ход, p0 = 0 — чистый первый).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct Mix2 {
  float p0 = 0.5f;

  constexpr bool operator==(const Mix2 &) const noexcept = default;
};

// What: чистая смесь: ход i с вероятностью 1 (остальные — 0).
// Low-level: выбор ветви, ни во что не lowers.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline Mix2 PureMix(uint32_t i) noexcept {
  return Mix2{i == 0u ? 1.0f : 0.0f};
}

// What: равновесие Нэша 2x2: седло (pure=true) либо полностью смешанное
// What: в замкнутой форме; вырожденная матрица — седло по максимину.
// Low-level: сравнения и арифметика, вербов нет.
// Cost: нет.
// Thread: any.
struct Nash2 {
  Mix2 row{};
  Mix2 col{};
  float value = 0.0f;
  bool pure = true;
};

// What: решить игру 2x2 с нулевой суммой: совпавшие максимин/минимакс —
// What: седло (ничья — первым индексам), иначе смесь безразличия p и q.
// What: D == 0 или смесь вне [0, 1] — fallback на максимин (седло есть).
// Low-level: сравнения и арифметика, вербов нет.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline Nash2 SolveZeroSum2x2(const Matrix2 &m) noexcept {
  const float r0 = m.u[0][0] < m.u[0][1] ? m.u[0][0] : m.u[0][1];
  const float r1 = m.u[1][0] < m.u[1][1] ? m.u[1][0] : m.u[1][1];
  const float c0 = m.u[0][0] > m.u[1][0] ? m.u[0][0] : m.u[1][0];
  const float c1 = m.u[0][1] > m.u[1][1] ? m.u[0][1] : m.u[1][1];
  const uint32_t ar = r0 >= r1 ? 0u : 1u;
  const uint32_t ac = c0 <= c1 ? 0u : 1u;
  const float maximin = ar == 0u ? r0 : r1;
  const float minimax = ac == 0u ? c0 : c1;
  Nash2 n{};
  if (maximin == minimax) {
    n.row = PureMix(ar);
    n.col = PureMix(ac);
    n.value = maximin;
    n.pure = true;
    return n;
  }
  const float d = m.u[0][0] - m.u[0][1] - m.u[1][0] + m.u[1][1];
  if (d == 0.0f) {
    n.row = PureMix(ar);
    n.col = PureMix(ac);
    n.value = maximin;
    n.pure = true;
    return n;
  }
  const float p = (m.u[1][1] - m.u[1][0]) / d;
  const float q = (m.u[1][1] - m.u[0][1]) / d;
  if (p >= 0.0f && p <= 1.0f && q >= 0.0f && q <= 1.0f) {
    n.row = Mix2{p};
    n.col = Mix2{q};
    n.value = (m.u[0][0] * m.u[1][1] - m.u[0][1] * m.u[1][0]) / d;
    n.pure = false;
    return n;
  }
  n.row = PureMix(ar);
  n.col = PureMix(ac);
  n.value = maximin;
  n.pure = true;
  return n;
}

// What: выигрыш строкового при смесях row/col (проверка значения Нэша).
// Low-level: арифметика, вербов нет.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline float RowValue(const Matrix2 &m, Mix2 row, Mix2 col) noexcept {
  const float p = detail_game::Clamp01(row.p0);
  const float q = detail_game::Clamp01(col.p0);
  return p * detail_game::RowEu(m.u, 0u, q) +
         (1.0f - p) * detail_game::RowEu(m.u, 1u, q);
}

// What: лучший ответ строки на смесь колонок q (ничья — нулевому ходу).
// Low-level: два матожидания и сравнение, вербов нет.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline uint32_t BestResponseRow(const Matrix2 &m, float q) noexcept {
  const float qc = detail_game::Clamp01(q);
  const float e0 = detail_game::RowEu(m.u, 0u, qc);
  const float e1 = detail_game::RowEu(m.u, 1u, qc);
  return e0 >= e1 ? 0u : 1u;
}

// What: лучший ответ колонки на смесь строк p (колонка минимизирует
// What: выигрыш строки; ничья — нулевому ходу).
// Low-level: два матожидания и сравнение, вербов нет.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline uint32_t BestResponseCol(const Matrix2 &m, float p) noexcept {
  const float pc = detail_game::Clamp01(p);
  const float e0 = detail_game::ColEu(m.u, 0u, pc);
  const float e1 = detail_game::ColEu(m.u, 1u, pc);
  return e0 <= e1 ? 0u : 1u;
}

// What: смесь безопасного Нэша с эксплуатирующим: доля эксплуатации —
// What: уверенность в модели врага (0 — чистый Нэш, 1 — чистый лучший
// What: ответ); confidence жмётся в [0, 1].
// Low-level: арифметика, вербов нет.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline float BlendMix(float nash_p0, float exploit_p0,
                      float confidence) noexcept {
  const float c = detail_game::Clamp01(confidence);
  return c * exploit_p0 + (1.0f - c) * nash_p0;
}

// What: уровни мышления (level-k): старт из предполагаемой смеси врага
// What: q0, дальше — чередующиеся лучшие ответы (нечётный k — смесь
// What: строки, чётный — смесь колонки); k == 0 — эхо предположения.
// What: ВНИМАНИЕ: чётный k — это смесь колонки оппонента, а не стратегия
// What: строки; как стратегию строки вызывайте только с нечётным k.
// Low-level: цикл лучших ответов, вербов нет.
// Cost: O(k); без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(k); без аллокаций.
// Source: —
// Since: —
inline Mix2 LevelKRow(const Matrix2 &m, uint32_t k, float q0) noexcept {
  float cur = detail_game::Clamp01(q0);
  bool is_row = false;
  for (uint32_t i = 0; i < k; ++i) {
    if (!is_row) {
      cur = BestResponseRow(m, cur) == 0u ? 1.0f : 0.0f;
      is_row = true;
    } else {
      cur = BestResponseCol(m, cur) == 0u ? 1.0f : 0.0f;
      is_row = false;
    }
  }
  return Mix2{cur};
}

} // namespace dota::game

static_assert(std::is_trivially_copyable_v<dota::game::Mix2>,
              "game::Mix2 must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::game::Matrix2>,
              "game::Matrix2 must stay trivially copyable (AGENTS.md p.4)");

namespace dota::opt {

namespace detail_opt {

// What: зажать значение в отрезок (границы наоборот — вернуть lo).
// Low-level: два сравнения, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float Clamp(float v, float lo, float hi) noexcept {
  if (!(hi >= lo))
    return lo;
  if (v < lo)
    return lo;
  if (v > hi)
    return hi;
  return v;
}

} // namespace detail_opt

// What: прямоугольник поиска (позиция обязана остаться внутри).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct Box2 {
  float lo_x = 0.0f;
  float hi_x = 0.0f;
  float lo_y = 0.0f;
  float hi_y = 0.0f;
};

// What: целевая функция автора: (x, y) -> оценка (выше — лучше).
// Low-level: прямой вызов указателя, вербов нет.
// Cost: вызов, без аллокаций и локов.
// Thread: owning thread поиска.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — вызов, без аллокаций и локов.
// Source: —
// Since: —
using ScoreFn2 = float (*)(float x, float y, void *ctx) noexcept;

// What: настройка локального поиска: лимит оценок, стартовый шаг,
// What: множитель усадки, число рестартов и сид (сид — только для
// What: стартовых точек рестартов; первый старт — заданный).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct OptCfg {
  uint32_t iters = 200u;
  float step0 = 400.0f;
  float shrink = 0.5f;
  uint32_t restarts = 1u;
  uint64_t seed = 1u;
};

// What: итог поиска: лучшая точка, её оценка и число вызовов функции.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct OptResult {
  float x = 0.0f;
  float y = 0.0f;
  float value = 0.0f;
  uint32_t evals = 0u;
};

// What: жадный подъём в прямоугольнике: шаг по 4-соседям, застой —
// What: усадка шага; рестарты из сидированного Rng (первый — заданный
// What: старт); старт и все пробы жмутся в Box2. Детерминирован сидом.
// Low-level: fn::Rng + вызовы ScoreFn2, вербов нет.
// Cost: O(restarts * iters) вызовов функции; без аллокаций.
// Thread: owning thread поиска.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(restarts * iters) вызовов функции; без аллокаций.
// Source: —
// Since: —
inline OptResult HillClimb2D(ScoreFn2 fn, void *ctx, float sx, float sy,
                             Box2 box, const OptCfg &cfg) noexcept {
  OptResult best{};
  best.x = detail_opt::Clamp(sx, box.lo_x, box.hi_x);
  best.y = detail_opt::Clamp(sy, box.lo_y, box.hi_y);
  if (fn == nullptr)
    return best;
  const uint32_t restarts = cfg.restarts > 0u ? cfg.restarts : 1u;
  const uint32_t iters = cfg.iters;
  const float shrink =
      (cfg.shrink > 0.0f && cfg.shrink < 1.0f) ? cfg.shrink : 0.5f;
  const float step0 = cfg.step0 > 0.0f ? cfg.step0 : 400.0f;
  bool first = true;
  for (uint32_t r = 0; r < restarts; ++r) {
    float cx = best.x;
    float cy = best.y;
    if (r > 0u) {
      fn::Rng rng(cfg.seed + static_cast<uint64_t>(r));
      cx = rng.NextFloat(box.lo_x, box.hi_x);
      cy = rng.NextFloat(box.lo_y, box.hi_y);
      if (!(box.hi_x >= box.lo_x))
        cx = box.lo_x;
      if (!(box.hi_y >= box.lo_y))
        cy = box.lo_y;
    }
    float cv = fn(cx, cy, ctx);
    uint32_t spent = 1u;
    if (first || cv > best.value) {
      first = false;
      best.x = cx;
      best.y = cy;
      best.value = cv;
    }
    float step = step0;
    for (uint32_t i = 0; i < iters; ++i) {
      const float cand[4][2] = {
          {cx + step, cy}, {cx - step, cy}, {cx, cy + step}, {cx, cy - step}};
      bool moved = false;
      for (uint32_t k = 0; k < 4u; ++k) {
        const float px = detail_opt::Clamp(cand[k][0], box.lo_x, box.hi_x);
        const float py = detail_opt::Clamp(cand[k][1], box.lo_y, box.hi_y);
        const float pv = fn(px, py, ctx);
        ++spent;
        if (pv > cv) {
          cx = px;
          cy = py;
          cv = pv;
          moved = true;
        }
      }
      if (cv > best.value) {
        best.x = cx;
        best.y = cy;
        best.value = cv;
      }
      if (!moved)
        step *= shrink;
    }
    best.evals += spent;
  }
  return best;
}

} // namespace dota::opt

static_assert(std::is_trivially_copyable_v<dota::opt::OptResult>,
              "opt::OptResult must stay trivially copyable (AGENTS.md p.4)");

namespace dota::motion {

namespace detail_motion {

// What: зажать долю в [0, 1] (NaN даёт 0: сравнение ложно).
// Low-level: два сравнения, ни во что не lowers.
// Cost: регистры; без аллокаций.
// Thread: any.
constexpr float Clamp01(float v) noexcept {
  if (!(v >= 0.0f))
    return 0.0f;
  if (v > 1.0f)
    return 1.0f;
  return v;
}

} // namespace detail_motion

// What: provenance-метка прогноза трека (кинематика + намерения).
// Low-level: константа dota::Hash("motion.imm"), ни во что не lowers.
// Cost: нет.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: нет.
// Source: —
// Since: —
inline constexpr uint32_t kModelMotion = Hash("motion.imm");
// What: длина кольца истории трека (МНК-наклон по всем точкам).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMotionHist = 8u;
// What: число режимов IMM-лайт: Stop, Straight, Turn.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kModeCount = 3u;

// What: режим движения IMM-лайт (индекс в массиве весов).
// Low-level: байт-перечисление, ни во что не lowers.
// Cost: нет.
// Thread: any.
enum class MoveMode : uint8_t {
  Stop = 0,
  Straight = 1,
  Turn = 2,
};

// What: настройка трека: порог скорости стояния, угловая скорость
// What: уверенного разворота, горизонт затухания доверия, скидки
// What: доверия стоянию и развороту (прямолинейное — без скидки).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct MotionCfg {
  float stop_speed = 75.0f;
  float turn_rate = 1.2f;
  float forget_after = 6.0f;
  float stop_conf_scale = 0.9f;
  float turn_conf_scale = 0.5f;
};

// What: один замер трека: плоская позиция и время мира (возрастающее).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct TrackSample {
  float x = 0.0f;
  float y = 0.0f;
  float t = 0.0f;

  constexpr bool operator==(const TrackSample &) const noexcept = default;
};

// What: веса режимов IMM-лайт (сумма 1, порядок MoveMode).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct ModeWeights {
  float w[kModeCount]{};

  // What: вес режима (порядок MoveMode).
  // Low-level: чтение массива, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  constexpr float operator[](MoveMode m) const noexcept {
    return w[static_cast<size_t>(m)];
  }
};

// What: кинематический трек юнита: кольцо замеров, МНК-скорость по осям,
// What: разворот по двум последним сегментам, прогноз смесью «стоять»
// What: и линейной экстраполяции со скидкой за разворот. Тривиально
// What: копируем (HotState-совместим), вербов хоста нет.
// Low-level: только память экземпляра (входы даёт вызыватель).
// Cost: Push O(hist) сдвиг; остальное O(hist); без аллокаций.
// Thread: owning thread тика.
struct MotionTrack {
  // What: добавить замер (кольцо: старый вытесняется сдвигом).
  // Low-level: запись в массив, ни во что не lowers.
  // Cost: O(hist); без аллокаций.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: Cheap — O(hist); без аллокаций.
  // Source: —
  // Since: —
  void Push(float x, float y, float t) noexcept {
    if (n_ < kMotionHist) {
      buf_[n_] = TrackSample{x, y, t};
      ++n_;
      return;
    }
    for (uint32_t i = 1; i < kMotionHist; ++i)
      buf_[i - 1u] = buf_[i];
    buf_[kMotionHist - 1u] = TrackSample{x, y, t};
  }

  // What: число замеров в кольце.
  // Low-level: чтение счётчика, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Size() const noexcept { return n_; }

  // What: последний замер (пусто — нулевой TrackSample).
  // Low-level: чтение хвоста, ни во что не lowers.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  TrackSample Last() const noexcept {
    if (n_ == 0u)
      return TrackSample{};
    return buf_[n_ - 1u];
  }

  // What: МНК-наклон скорости по осям (две точки/нулевой разброс времени —
  // What: нулевая скорость, не NaN).
  // Low-level: арифметика по кольцу, ни во что не lowers.
  // Cost: O(hist); без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(hist); без аллокаций.
  // Source: —
  // Since: —
  WorldVec Velocity() const noexcept {
    if (n_ < 2u)
      return WorldVec{};
    float mt = 0.0f;
    float mx = 0.0f;
    float my = 0.0f;
    for (uint32_t i = 0; i < n_; ++i) {
      mt += buf_[i].t;
      mx += buf_[i].x;
      my += buf_[i].y;
    }
    const float n = static_cast<float>(n_);
    mt /= n;
    mx /= n;
    my /= n;
    float denom = 0.0f;
    float nx = 0.0f;
    float ny = 0.0f;
    for (uint32_t i = 0; i < n_; ++i) {
      const float dt = buf_[i].t - mt;
      denom += dt * dt;
      nx += dt * (buf_[i].x - mx);
      ny += dt * (buf_[i].y - my);
    }
    if (!(denom > 0.0f))
      return WorldVec{};
    return WorldVec{nx / denom, ny / denom, 0.0f};
  }

  // What: модуль плоской скорости (длина МНК-вектора).
  // Low-level: fn::Sqrt, ни во что не lowers.
  // Cost: один корень; без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — один корень; без аллокаций.
  // Source: —
  // Since: —
  float Speed() const noexcept {
    const WorldVec v = Velocity();
    return fn::Sqrt(v.x * v.x + v.y * v.y);
  }

  // What: угловая скорость между двумя последними сегментами (|dPsi|/dt;
  // What: меньше трёх замеров или неположительный dt — 0).
  // Low-level: fn::Atan2 + WrapPi, ни во что не lowers.
  // Cost: без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций.
  // Source: —
  // Since: —
  float TurnRate() const noexcept {
    if (n_ < 3u)
      return 0.0f;
    const TrackSample c = buf_[n_ - 1u];
    const TrackSample b = buf_[n_ - 2u];
    const TrackSample a = buf_[n_ - 3u];
    const float dt = c.t - b.t;
    if (!(dt > 0.0f))
      return 0.0f;
    // shortcut: вырожденный сегмент — курса нет, разворота тоже (Atan2(0,0)=0
    // shortcut: иначе дал бы ложный скачок после остановки).
    if ((b.x == a.x && b.y == a.y) || (c.x == b.x && c.y == b.y))
      return 0.0f;
    const float h1 = fn::Atan2(b.y - a.y, b.x - a.x);
    const float h2 = fn::Atan2(c.y - b.y, c.x - b.x);
    float d = fn::WrapPi(h2 - h1);
    d = d >= 0.0f ? d : -d;
    return d / dt;
  }

  // What: веса режимов Stop/Straight/Turn: стояние — по недобору скорости,
  // What: разворот — по превышению угловой (только на ходу), остаток —
  // What: прямолинейное; prior намерений автора (null — без него) —
  // What: множитель с перенормировкой.
  // Low-level: арифметика поверх Velocity/TurnRate, вербов нет.
  // Cost: O(hist); без аллокаций.
  // Thread: any.
  ModeWeights Modes(const MotionCfg &cfg = MotionCfg{},
                    const float *mode_prior = nullptr) const noexcept {
    const float speed = Speed();
    const float turn = TurnRate();
    const float stop_band = cfg.stop_speed > 0.0f ? cfg.stop_speed : 1.0f;
    float rs = 1.0f - speed / stop_band;
    rs = detail_motion::Clamp01(rs);
    float rt = 0.0f;
    if (speed >= stop_band && cfg.turn_rate > 0.0f)
      rt = detail_motion::Clamp01((turn - 0.5f * cfg.turn_rate) /
                                  cfg.turn_rate);
    const float rmax = rs > rt ? rs : rt;
    float rg = 1.0f - rmax;
    rg = rg > 0.0f ? rg : 0.0f;
    float w[kModeCount] = {rs, rg, rt};
    if (mode_prior != nullptr) {
      for (uint32_t i = 0; i < kModeCount; ++i)
        w[i] *= mode_prior[i] >= 0.0f ? mode_prior[i] : 0.0f;
    }
    float total = w[0] + w[1] + w[2];
    ModeWeights out{};
    if (!(total > 0.0f)) {
      w[0] = rs;
      w[1] = rg;
      w[2] = rt;
      total = rs + rg + rt;
      if (!(total > 0.0f))
        return out;
    }
    for (uint32_t i = 0; i < kModeCount; ++i)
      out.w[i] = w[i] / total;
    return out;
  }

  // What: режим с максимальным весом (ничья — меньший MoveMode: стояние
  // What: бьёт прямолинейное, слабые улики — не разворот).
  // Low-level: линейный проход по трём весам, вербов нет.
  // Cost: нет.
  // Thread: any.
  MoveMode BestMode(const MotionCfg &cfg = MotionCfg{},
                    const float *mode_prior = nullptr) const noexcept {
    const ModeWeights w = Modes(cfg, mode_prior);
    uint32_t best = 0u;
    for (uint32_t i = 1; i < kModeCount; ++i) {
      if (w.w[i] > w.w[best])
        best = i;
    }
    return static_cast<MoveMode>(best);
  }

  // What: прогноз позиции: смесь «стоять» и линейной экстраполяции по весу
  // What: Stop; доверие падает с горизонтом и режется скидками режимов.
  // What: Прошлое (at <= last.t) — последняя точка с доверием 1.
  // Low-level: арифметика поверх Velocity/Modes, вербов нет.
  // Cost: O(hist); без аллокаций.
  // Thread: any.
  fn::Estimate<WorldPos> Predict(
      float at, const MotionCfg &cfg = MotionCfg{},
      const float *mode_prior = nullptr) const noexcept {
    if (n_ == 0u)
      return fn::Estimate<WorldPos>{WorldPos{}, 0.0f, kModelMotion};
    const TrackSample last = buf_[n_ - 1u];
    const WorldPos anchor{last.x, last.y, 0.0f};
    float dt = at - last.t;
    if (!(dt > 0.0f))
      return fn::Estimate<WorldPos>{anchor, 1.0f, kModelMotion};
    const WorldVec v = Velocity();
    const WorldPos lin{last.x + v.x * dt, last.y + v.y * dt, 0.0f};
    const ModeWeights w = Modes(cfg, mode_prior);
    const float ws = detail_motion::Clamp01(w[MoveMode::Stop]);
    const WorldPos pos{ws * last.x + (1.0f - ws) * lin.x,
                       ws * last.y + (1.0f - ws) * lin.y, 0.0f};
    const float base = cfg.forget_after > 0.0f
                           ? detail_motion::Clamp01(1.0f - dt /
                                                             cfg.forget_after)
                           : 1.0f;
    const float conf =
        base * (w[MoveMode::Stop] * cfg.stop_conf_scale +
                w[MoveMode::Straight] +
                w[MoveMode::Turn] * cfg.turn_conf_scale);
    return fn::Estimate<WorldPos>{pos, detail_motion::Clamp01(conf),
                                  kModelMotion};
  }

  // What: сбросить трек (юнит сменился/нерелевантен).
  // Low-level: сброс счётчика, ни во что не lowers.
  // Cost: нет.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: нет.
  // Source: —
  // Since: —
  void Clear() noexcept { n_ = 0u; }

  constexpr bool operator==(const MotionTrack &) const noexcept = default;

private:
  TrackSample buf_[kMotionHist]{};
  uint32_t n_ = 0u;
};

} // namespace dota::motion

static_assert(std::is_trivially_copyable_v<dota::motion::MotionTrack>,
              "motion::MotionTrack must stay trivially copyable (AGENTS.md p.4)");
