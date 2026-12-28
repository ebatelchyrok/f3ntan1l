#pragma once

// SAM-239 (plan_v3 I-09, I-10, I-11, I-18, I-19; Y-10): utility-выбор и
// планировщики GOAP/HTN поверх явных таблиц автора (I-25: без ML).
//
// Utility: признаки варианта прогоняются через кусочно-линейные кривые
// (Curve), взвешируются (Scorer), нормируются min-max в [0, 1], выбираются
// аргмаксимумом с Require-порогом и гистерезисом (как decide::Choose, I-10).
// Итог несёт объяснение (I-27): победитель, второй, margin, повкладовое
// разложение и DeficitVsWinner («почему не X»).
//
// GOAP: состояние — биты uint32_t (до 32 фактов из ключей доски I-03);
// действие — предусловие (маска/значение) + эффект (маска/значение) + cost.
// PlanGoap — A* с эвристикой «число невыполненных целей × min_cost» и
// бюджетом max_expansions (anytime I-19: при исчерпании — ближайший к цели
// план с complete=false, а не пустота). ValidateGoap/NeedsGoapReplan —
// первое нарушенное предусловие; починка — повторный PlanGoap (I-11).
//
// HTN: состояние — факты + мана (ресурсы I-11: мана числом, слоты и
// готовности — битами фактов); примитивы — те же pre/eff + min_mana /
// mana_cost; методы — предусловие + упорядоченные подзадачи + флаг
// unordered (частичный порядок: подзадачи независимы — ни общих записей,
// ни чтений чужой записи, ни общей маны, — исполнитель вправе менять их
// порядок). DecomposeHtn — DFS с бэктрекингом строго по порядку объявления
// (детерминирован), бюджет max_expansions; parallelizable — истина, только
// когда все применённые unordered-методы попарно независимы.
// ValidateHtn/NeedsHtnReplan — как у GOAP.
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только plain
// data и фиксированные массивы, без исключений/RTTI/STL-контейнеров,
// без статики, всё noexcept. Макросов нет (AGENTS.md §5). Все сущности —
// с 4-полевым doc-блоком (гейт tools/api_docs.py).
//
// shortcut: временные окна действий («Impale до спада Voodoo», I-11) не
// моделируются явно — время входит в cost числом; отдельная темпоральная
// проверка — апгрейд, когда понадобится.
// shortcut: починка плана — полная перепланировка, а не замена одного шага
// (I-11): одношаговая починка — апгрейд поверх Validate* (fail_at уже есть).

#include "fn/crt.hpp"
#include "fn/option.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace dota::utility {

// What: кап точек одной кривой (механика — именованная константа, AGENTS.md §2).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxCurvePts = 4u;
// What: кап слагаемых взвешенной смеси (аналог think::kMaxMix для признаков).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxUtilTerms = 4u;
// What: кап вариантов одного выбора.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxUtilOptions = 16u;
// What: кап действий GOAP-домена.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxGoapActions = 16u;
// What: кап шагов GOAP-плана (длинный оптимальный путь возвращается
// What: префиксом с complete=false — см. PlanGoap).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxGoapPlan = 8u;
// What: кап состояний фронта A* (и разумный дефолт бюджета).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxGoapFrontier = 256u;
// What: кап примитивов HTN-домена.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxHtnPrims = 16u;
// What: кап методов HTN-домена.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxHtnMethods = 8u;
// What: кап подзадач одного HTN-метода.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxHtnSub = 4u;
// What: кап шагов HTN-плана.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxHtnPlan = 16u;
// What: кап вложенности разложения HTN (защита от рекурсивных методов).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxHtnDepth = 8u;
// What: причина пустого выбора: вариантов не было вообще.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint64_t kReasonEmpty = 1u;
// What: причина пустого выбора: все варианты отрезаны Require.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint64_t kReasonBlocked = 2u;

// Внутреннее (гейт api_docs пропускает namespace detail).
namespace detail {
// Число установленных битов (детерминированный popcount без <bit>).
inline uint32_t PopCount(uint32_t v) noexcept {
  uint32_t n = 0;
  while (v != 0u) {
    n += v & 1u;
    v >>= 1;
  }
  return n;
}
// Число целевых фактов, не выполненных в состоянии.
inline uint32_t Unsatisfied(uint32_t state, uint32_t goal_mask,
                            uint32_t goal_val) noexcept {
  return PopCount((state ^ goal_val) & goal_mask);
}
// Выполнено ли предусловие (маска/значение) в состоянии.
inline bool Holds(uint32_t state, uint32_t mask, uint32_t val) noexcept {
  return (state & mask) == (val & mask);
}
// Применить эффект (маска/значение) к состоянию.
inline uint32_t ApplyEff(uint32_t state, uint32_t mask,
                         uint32_t val) noexcept {
  return (state & ~mask) | (val & mask);
}
} // namespace detail

// Точка кривой полезности: значение y в признаке x (I-18, I-26: пишет автор).
// What: точка кусочно-линейной кривой.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct CurvePoint {
  float x = 0.0f;
  float y = 0.0f;
};

// Кусочно-линейная кривая полезности (I-18): отображение признака в [0, 1]
// (или в шкалу автора) с зажимом концов; пустая кривая даёт вклад 0.
// What: кривая автора с детерминированной оценкой.
// Low-level: plain data + линейные сегменты, вербов нет.
// Cost: Eval — O(точек), без аллокаций.
// Thread: any.
struct Curve {
  CurvePoint pts[kMaxCurvePts]{};
  uint32_t n = 0;
  // What: добавить точку (ложь — кривая полна либо x идёт назад:
  // What: точки обязаны идти неубывающим x, иначе ложь).
  // Low-level: запись в массив, вербов нет.
  // Cost: O(1), без аллокаций.
  // Thread: owning thread (обычно инициализация плагина).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций.
  // Source: —
  // Since: —
  bool Push(float x, float y) noexcept {
    if (n >= kMaxCurvePts)
      return false;
    if (n > 0 && x < pts[n - 1].x)
      return false;
    pts[n] = CurvePoint{x, y};
    ++n;
    return true;
  }
  // What: число точек кривой.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Size() const noexcept {
    return n < kMaxCurvePts ? n : kMaxCurvePts;
  }
  // What: значение кривой в x: зажим концами, между точками — линейная
  // What: интерполяция; пустая кривая — 0 (нейтральный вклад).
  // Low-level: линейный проход + арифметика, вербов нет.
  // Cost: O(точек), без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(точек), без аллокаций.
  // Source: —
  // Since: —
  float Eval(float x) const noexcept {
    const uint32_t c = Size();
    if (c == 0)
      return 0.0f;
    if (x <= pts[0].x)
      return pts[0].y;
    if (x >= pts[c - 1].x)
      return pts[c - 1].y;
    for (uint32_t i = 0; i + 1 < c; ++i) {
      if (x <= pts[i + 1].x) {
        const float dx = pts[i + 1].x - pts[i].x;
        if (dx <= 0.0f)
          return pts[i + 1].y;
        const float t = (x - pts[i].x) / dx;
        return pts[i].y + t * (pts[i + 1].y - pts[i].y);
      }
    }
    return pts[c - 1].y;
  }
};

// Слагаемое взвешенной смеси: вес × кривая(признак) (I-18, веса пишет автор).
// What: вес и кривая одного признака.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct TermSpec {
  float weight = 0.0f;
  Curve curve{};
};

// Взвешенная смесь кривых по признакам варианта (I-18: аналог think::Mix,
// но вход — вектор признаков, а не скаляр).
// What: смесь автора с детерминированной оценкой.
// Low-level: plain data + прямые вызовы Curve::Eval, вербов нет.
// Cost: ноль; без аллокаций.
// Thread: any.
struct Scorer {
  TermSpec terms[kMaxUtilTerms]{};
  uint32_t nterms = 0;
  // What: добавить слагаемое (ложь — смесь полна).
  // Low-level: запись в массив, вербов нет.
  // Cost: O(1), без аллокаций.
  // Thread: owning thread (обычно инициализация плагина).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций.
  // Source: —
  // Since: —
  bool Push(float weight, const Curve &curve) noexcept {
    if (nterms >= kMaxUtilTerms)
      return false;
    terms[nterms] = TermSpec{weight, curve};
    ++nterms;
    return true;
  }
  // What: число слагаемых смеси.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Size() const noexcept {
    return nterms < kMaxUtilTerms ? nterms : kMaxUtilTerms;
  }
  // What: вклад t-го слагаемого на признаке feat (weight × curve(feat)).
  // Low-level: Curve::Eval + умножение, вербов нет.
  // Cost: O(точек кривой), без аллокаций.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(точек кривой), без аллокаций.
  // Source: —
  // Since: —
  float TermValue(uint32_t t, float feat) const noexcept {
    if (t >= Size())
      return 0.0f;
    return terms[t].weight * terms[t].curve.Eval(feat);
  }
  // What: сырая полезность: сумма первых min(nterms, n) вкладов; недостающие
  // What: слагаемые считаются нулевыми (признаков меньше, чем весов — вклад 0).
  // Low-level: цикл по слагаемым, вербов нет.
  // Cost: O(слагаемых × точек), без аллокаций.
  // Thread: owning thread тика.
  // Unit: —
  // Thread level: Any
  // Phase: owning thread тика.
  // Price: Cheap — O(слагаемых × точек), без аллокаций.
  // Source: —
  // Since: —
  float Score(const float *feats, uint32_t n) const noexcept {
    if (feats == nullptr)
      return 0.0f;
    float sum = 0.0f;
    const uint32_t c = Size() < n ? Size() : n;
    for (uint32_t t = 0; t < c; ++t)
      sum += TermValue(t, feats[t]);
    return sum;
  }
};

// Признаки одного варианта (позиция t — t-е слагаемое Scorer).
// What: вектор признаков варианта (id автора + до kMaxUtilTerms чисел).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct UtilOption {
  uint64_t action = 0;
  float feats[kMaxUtilTerms]{};
};

// Оценённый вариант: сырая и нормированная полезность + повкладовое
// разложение сырого значения (основа объяснения I-27).
// What: вариант с оценкой и разложением по слагаемым.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct UtilScored {
  uint64_t action = 0;
  float raw = 0.0f;
  float norm = 0.0f;
  float parts[kMaxUtilTerms]{};
};

// What: оценить варианты общей смесью: raw и parts заполняются, norm
// What: сбрасывается в 0 (сначала ScoreOptions, затем NormalizeMinMax);
// What: вариантов — не более kMaxUtilOptions (лишние отбрасываются).
// Low-level: Scorer::Score по массиву автора, вербов нет.
// Cost: O(вариантов × слагаемых × точек), без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — O(вариантов × слагаемых × точек), без аллокаций.
// Source: —
// Since: —
inline void ScoreOptions(const Scorer &s, const UtilOption *opts,
                         UtilScored *out, uint32_t n) noexcept {
  if (opts == nullptr || out == nullptr)
    return;
  FN_ASSERT(n <= kMaxUtilOptions, "ScoreOptions: n above kMaxUtilOptions");
  if (n > kMaxUtilOptions)
    n = kMaxUtilOptions;
  const uint32_t c = s.Size();
  for (uint32_t i = 0; i < n; ++i) {
    out[i].action = opts[i].action;
    out[i].norm = 0.0f;
    float sum = 0.0f;
    for (uint32_t t = 0; t < kMaxUtilTerms; ++t) {
      const float p =
          (t < c) ? s.TermValue(t, opts[i].feats[t]) : 0.0f;
      out[i].parts[t] = p;
      sum += p;
    }
    out[i].raw = sum;
  }
}

// What: min-max нормализация raw в norm ([0, 1]); все равные — всем 1.0;
// What: пустой диапазон не роняет выбор (все одинаково лучшие).
// Low-level: два линейных прохода по массиву автора, вербов нет.
// Cost: O(вариантов), без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — O(вариантов), без аллокаций.
// Source: —
// Since: —
inline void NormalizeMinMax(UtilScored *first,
                            UtilScored *last) noexcept {
  if (first == nullptr || first == last)
    return;
  float lo = first[0].raw;
  float hi = first[0].raw;
  for (UtilScored *it = first + 1; it != last; ++it) {
    if (it->raw < lo)
      lo = it->raw;
    if (it->raw > hi)
      hi = it->raw;
  }
  const float range = hi - lo;
  if (!(range > 0.0f)) {
    for (UtilScored *it = first; it != last; ++it)
      it->norm = 1.0f;
    return;
  }
  for (UtilScored *it = first; it != last; ++it)
    it->norm = (it->raw - lo) / range;
}

// Настройка выбора: порог-Require по нормированной полезности, текущий
// вариант и гистерезис (устойчивость I-10, как decide::ChooseCfg).
// What: порог, текущий вариант и зазор удержания.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct UtilChooseCfg {
  float min_score = 0.0f;
  uint64_t current = 0;
  float hysteresis = 0.0f;
};

// Итог выбора с объяснением (I-27): победитель, второй, margin и
// повкладовое разложение победы (parts — все слоты смеси, за пределами
// слагаемых автора — нули; число слагаемых знает владелец Scorer).
// What: выбранный вариант вместе с причиной и разложением.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct UtilPick {
  bool has = false;
  uint64_t action = 0;
  float score = 0.0f;
  uint64_t reason = 0;
  uint64_t runner_up = 0;
  float runner_score = 0.0f;
  float margin = 0.0f;
  float parts[kMaxUtilTerms]{};
};

// What: выбор варианта (I-09/I-10): максимум norm не ниже min_score;
// What: равенство — первому; гистерезис держит текущий по его живому norm
// What: из этого же массива (нет в массиве либо ниже порога — удержать
// What: нечего, побеждает лучший); пусто — причина Empty/Blocked; диапазон —
// What: не более kMaxUtilOptions. margin знаковый (удержание гистерезисом
// What: даёт отрицательный margin — победитель хуже лучшего), без соперника —
// What: runner повторяет победителя и margin 0.
// Low-level: линейные проходы по массиву автора, вербов нет.
// Cost: O(вариантов), без аллокаций.
// Thread: стадия решения своего тика.
// Unit: —
// Thread level: Any
// Phase: стадия решения своего тика.
// Price: Cheap — O(вариантов), без аллокаций.
// Source: —
// Since: —
inline UtilPick ChooseUtil(const UtilScored *first, const UtilScored *last,
                           UtilChooseCfg cfg) noexcept {
  UtilPick pick{};
  if (first == nullptr || first == last) {
    pick.reason = kReasonEmpty;
    return pick;
  }
  const UtilScored *best = nullptr;
  const UtilScored *second = nullptr;
  uint32_t count = 0;
  for (const UtilScored *it = first; it != last; ++it) {
    ++count;
    if (it->norm < cfg.min_score)
      continue;
    if (best == nullptr || it->norm > best->norm) {
      second = best;
      best = it;
    } else if (second == nullptr || it->norm > second->norm) {
      second = it;
    }
  }
  FN_ASSERT(count <= kMaxUtilOptions, "ChooseUtil: range above kMaxUtilOptions");
  if (best == nullptr) {
    pick.reason = kReasonBlocked;
    return pick;
  }
  const UtilScored *cur = nullptr;
  for (const UtilScored *it = first; it != last; ++it) {
    if (it->action == cfg.current && it->norm >= cfg.min_score) {
      if (cur == nullptr || it->norm > cur->norm)
        cur = it;
    }
  }
  const UtilScored *win = best;
  if (cur != nullptr && cur != best &&
      best->norm < cur->norm + cfg.hysteresis)
    win = cur;
  pick.has = true;
  pick.action = win->action;
  pick.score = win->norm;
  for (uint32_t t = 0; t < kMaxUtilTerms; ++t)
    pick.parts[t] = win->parts[t];
  if (win == best) {
    if (second != nullptr) {
      pick.runner_up = second->action;
      pick.runner_score = second->norm;
    } else {
      pick.runner_up = win->action;
      pick.runner_score = win->norm;
    }
  } else {
    pick.runner_up = best->action;
    pick.runner_score = best->norm;
  }
  pick.margin = pick.score - pick.runner_score;
  return pick;
}

// What: «почему не X» (I-27): сколько вариант недобрал до победителя
// What: (максимум norm минус norm варианта); пусто — варианта нет в массиве.
// Low-level: два линейных прохода по массиву автора, вербов нет.
// Cost: O(вариантов), без аллокаций.
// Thread: любая.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(вариантов), без аллокаций.
// Source: —
// Since: —
inline fn::Option<float> DeficitVsWinner(const UtilScored *first,
                                        const UtilScored *last,
                                        uint64_t action) noexcept {
  if (first == nullptr || first == last)
    return fn::Option<float>{};
  float top = first[0].norm;
  for (const UtilScored *it = first + 1; it != last; ++it) {
    if (it->norm > top)
      top = it->norm;
  }
  for (const UtilScored *it = first; it != last; ++it) {
    if (it->action == action)
      return fn::Option<float>{top - it->norm};
  }
  return fn::Option<float>{};
}

// Настройка GOAP-поиска: бюджет раскрытий (anytime I-19) и нижняя граница
// стоимости действия для допустимости эвристики (AGENTS.md §2: механика —
// структурой, не литералами в коде).
// What: бюджет поиска и граница стоимости.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct GoapCfg {
  uint32_t max_expansions = kMaxGoapFrontier;
  float min_cost = 1.0f;
};

// GOAP-действие STRIPS (I-11): предусловие и эффект — пары маска/значение
// над битами фактов; cost — цена шага (время/мана/риск — числом автора).
// What: действие с условиями и эффектами.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct GoapAction {
  uint64_t id = 0;
  uint32_t pre_mask = 0;
  uint32_t pre_val = 0;
  uint32_t eff_mask = 0;
  uint32_t eff_val = 0;
  float cost = 1.0f;
};

// Домен GOAP: упорядоченный набор действий (порядок объявления — порядок
// раскрытия; при равных f побеждает раньше вставленный — детерминизм).
// What: таблица действий планировщика.
// Low-level: фиксированный массив, вербов нет.
// Cost: Add/Find — O(действий), без аллокаций.
// Thread: owning thread (обычно инициализация плагина).
struct GoapDomain {
  GoapAction acts[kMaxGoapActions]{};
  uint32_t n = 0;
  // What: добавить действие (ложь — домен полон, id нулевой, cost
  // What: отрицательный либо id уже занят: шаги плана резолвятся по id).
  // Low-level: линейный поиск + запись, вербов нет.
  // Cost: O(действий), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(действий), без аллокаций.
  // Source: —
  // Since: —
  bool Add(const GoapAction &a) noexcept {
    if (n >= kMaxGoapActions || a.id == 0 || !(a.cost >= 0.0f))
      return false;
    for (uint32_t i = 0; i < n; ++i) {
      if (acts[i].id == a.id)
        return false;
    }
    acts[n] = a;
    ++n;
    return true;
  }
  // What: число действий в домене.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Size() const noexcept {
    return n < kMaxGoapActions ? n : kMaxGoapActions;
  }
  // What: действие по id (nullptr — нет такого).
  // Low-level: линейный поиск, вербов нет.
  // Cost: O(действий).
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(действий).
  // Source: —
  // Since: —
  const GoapAction *Find(uint64_t id) const noexcept {
    const uint32_t c = Size();
    for (uint32_t i = 0; i < c; ++i) {
      if (acts[i].id == id)
        return &acts[i];
    }
    return nullptr;
  }
};

// GOAP-план: шаги (id действий), цена, цель (для самопроверки Validate) и
// флаг полноты: complete=false — anytime-префикс, а не достижение цели.
// What: план с признаком полноты и потраченным бюджетом.
// Low-level: plain data (+массив шагов вызывателя-планировщика), вербов нет.
// Cost: нет.
// Thread: any.
struct GoapPlan {
  uint64_t steps[kMaxGoapPlan]{};
  uint32_t nsteps = 0;
  float cost = 0.0f;
  uint32_t goal_mask = 0;
  uint32_t goal_val = 0;
  bool complete = false;
  uint32_t expansions = 0;
};

// What: A*-поиск цепочки действий (I-11): эвристика — число невыполненных
// What: целевых фактов × min_cost задаёт порядок раскрытия (строго по
// What: порядку объявления, равенство f — раньше вставленному узлу, поэтому
// What: повтор от тех же входов даёт тот же план); целью выбирается
// What: дешёвейшая из найденных при бюджете — минимум цены среди всех
// What: сгенерированных целей, а не первая снятая (оптимум, когда бюджет
// What: покрыл пространство; иначе — лучшая найденная в допуске). Бюджет
// What: max_expansions: 0 — только проверка цели; исчерпание без снятой
// What: цели — ближайший к цели префикс с complete=false (anytime), даже
// What: если префикс уже достигает цели; путь длиннее
// What: kMaxGoapPlan — его первые шаги как префикс той же формы (цена —
// What: полного пути, Validate проходит с начала). Цель в init — пустой
// What: полный план.
// Low-level: массивы на стеке вызывателя (узлы/фронт/посещённые),
// Low-level: только арифметика, вербов нет.
// Cost: O(expansions × действий × фронта), без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — O(expansions × действий × фронта), без аллокаций.
// Source: —
// Since: —
inline GoapPlan PlanGoap(uint32_t init, uint32_t goal_mask, uint32_t goal_val,
                         const GoapDomain &dom, GoapCfg cfg) noexcept {
  GoapPlan plan{};
  plan.goal_mask = goal_mask;
  plan.goal_val = goal_val & goal_mask;
  if (detail::Unsatisfied(init, goal_mask, goal_val) == 0) {
    plan.complete = true;
    return plan;
  }
  const float h_scale = cfg.min_cost >= 0.0f ? cfg.min_cost : 0.0f;
  const uint32_t na = dom.Size();
  // Узлы стабильны (индексы не ездят), фронт — индексы узлов; минимум —
  // линейным проходом, равенство — первому (детерминизм).
  uint32_t node_state[kMaxGoapFrontier]{};
  float node_g[kMaxGoapFrontier]{};
  int32_t node_parent[kMaxGoapFrontier]{};
  uint32_t node_act[kMaxGoapFrontier]{};
  uint32_t nnodes = 0;
  uint32_t frontier[kMaxGoapFrontier]{};
  uint32_t nfront = 0;
  // Посещённые состояния с лучшей известной ценой (повтор с меньшей ценой
  // не отбрасывается — эвристика-счётчик может переоценивать, поэтому оптимум
  // выбирается минимумом по всем найденным целям, а не первым снятием).
  uint32_t seen[kMaxGoapFrontier]{};
  float seen_g[kMaxGoapFrontier]{};
  uint32_t nseen = 0;
  node_state[0] = init;
  node_g[0] = 0.0f;
  node_parent[0] = -1;
  node_act[0] = 0;
  nnodes = 1;
  frontier[0] = 0;
  nfront = 1;
  seen[0] = init;
  seen_g[0] = 0.0f;
  nseen = 1;
  int32_t goal_node = -1;
  float goal_g = 0.0f;
  int32_t best_node = 0;
  uint32_t best_unsat =
      detail::Unsatisfied(init, goal_mask, goal_val);
  uint32_t expansions = 0;
  // f(ni) раскрыта вручную: лямбд в заголовке нет (проще для COFF-аудита).
  while (nfront > 0 && expansions < cfg.max_expansions &&
         nnodes < kMaxGoapFrontier) {
    uint32_t bi = 0;
    float bf = node_g[frontier[0]] +
               static_cast<float>(detail::Unsatisfied(
                   node_state[frontier[0]], goal_mask, goal_val)) *
                   h_scale;
    for (uint32_t i = 1; i < nfront; ++i) {
      const uint32_t cand = frontier[i];
      const float f =
          node_g[cand] +
          static_cast<float>(
              detail::Unsatisfied(node_state[cand], goal_mask, goal_val)) *
              h_scale;
      if (f < bf || (f == bf && cand < frontier[bi])) {
        bf = f;
        bi = i;
      }
    }
    const uint32_t ni = frontier[bi];
    --nfront;
    frontier[bi] = frontier[nfront];
    ++expansions;
    const uint32_t cur_unsat =
        detail::Unsatisfied(node_state[ni], goal_mask, goal_val);
    if (cur_unsat < best_unsat ||
        (cur_unsat == best_unsat && node_g[ni] < node_g[best_node])) {
      best_unsat = cur_unsat;
      best_node = static_cast<int32_t>(ni);
    }
    if (cur_unsat == 0) {
      // Цель найдена: не раскрывать дальше, но поиск не останавливать —
      // в допуске может лежать более дешёвая цель (h-счётчик переоценивает,
      // когда шаг закрывает несколько фактов сразу).
      if (goal_node < 0 || node_g[ni] < goal_g) {
        goal_node = static_cast<int32_t>(ni);
        goal_g = node_g[ni];
      }
      continue;
    }
    for (uint32_t a = 0; a < na && nnodes < kMaxGoapFrontier; ++a) {
      const GoapAction &act = dom.acts[a];
      if (!detail::Holds(node_state[ni], act.pre_mask, act.pre_val))
        continue;
      const uint32_t next =
          detail::ApplyEff(node_state[ni], act.eff_mask, act.eff_val);
      if (next == node_state[ni])
        continue;
      const float next_g = node_g[ni] + act.cost;
      int32_t known = -1;
      for (uint32_t s = 0; s < nseen; ++s) {
        if (seen[s] == next) {
          known = static_cast<int32_t>(s);
          break;
        }
      }
      if (known >= 0) {
        if (!(next_g < seen_g[known]))
          continue;
        seen_g[known] = next_g;
      } else {
        seen[nseen] = next;
        seen_g[nseen] = next_g;
        ++nseen;
      }
      node_state[nnodes] = next;
      node_g[nnodes] = next_g;
      node_parent[nnodes] = static_cast<int32_t>(ni);
      node_act[nnodes] = a;
      if (nfront < kMaxGoapFrontier)
        frontier[nfront++] = nnodes;
      // Ближайший к цели тоже отслеживается при генерации: цель может
      // появиться во фронте раньше, чем бюджет позволит её снять (anytime).
      const uint32_t gen_unsat =
          detail::Unsatisfied(next, goal_mask, goal_val);
      if (gen_unsat < best_unsat ||
          (gen_unsat == best_unsat && next_g < node_g[best_node])) {
        best_unsat = gen_unsat;
        best_node = static_cast<int32_t>(nnodes);
      }
      ++nnodes;
    }
  }
  plan.expansions = expansions;
  // Дешёвейшая из найденных целей: сгенерированная, но не снятая цель может
  // быть дешевле первой снятой (h-счётчик переоценивает), путь по родителям
  // при этом валиден — возвращается она. Полнота — по факту снятия цели:
  // сгенерированная при исчерпанном бюджете цель уходит как anytime-префикс
  // (complete=false), хотя путь уже достигает цели.
  int32_t target = best_node;
  if (goal_node >= 0 &&
      (best_unsat != 0 || node_g[best_node] >= goal_g))
    target = goal_node;
  plan.complete = (goal_node >= 0);
  // Восстановить цепочку целиком (в обратном порядке), отдать первые шаги:
  // префикс валиден с начала (суффикс рвал бы предусловия на шаге 0).
  uint64_t rev_full[kMaxGoapFrontier]{};
  uint32_t full_depth = 0;
  int32_t walk = target;
  float total = node_g[target];
  while (walk > 0 && full_depth < kMaxGoapFrontier) {
    rev_full[full_depth++] = dom.acts[node_act[walk]].id;
    walk = node_parent[walk];
  }
  if (full_depth > kMaxGoapPlan && plan.complete) {
    // Полный путь не влез в кап — отдать префикс как anytime-префикс.
    plan.complete = false;
  }
  const uint32_t depth =
      full_depth < kMaxGoapPlan ? full_depth : kMaxGoapPlan;
  for (uint32_t i = 0; i < depth; ++i)
    plan.steps[i] = rev_full[full_depth - 1 - i];
  plan.nsteps = depth;
  plan.cost = total;
  return plan;
}

// Итог проверки плана: ok — все предусловия держатся и (для полного плана)
// цель достигается; иначе fail_at — индекс первого битого шага (== nsteps —
// бита сама цель полного плана либо неизвестный id).
// What: где план ломается о мир (I-11, I-22: надзор за планом).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct GoapCheck {
  bool ok = false;
  uint32_t fail_at = 0;
};

// What: прогнать план по состоянию: шаги резолвятся по id, предусловия
// What: проверяются, эффекты применяются; у полного плана проверяется и
// What: цель (частичный anytime-план цель держать не обязан).
// Low-level: GoapDomain::Find + битовые операции, вербов нет.
// Cost: O(шагов × действий), без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — O(шагов × действий), без аллокаций.
// Source: —
// Since: —
inline GoapCheck ValidateGoap(const GoapPlan &plan, uint32_t state,
                              const GoapDomain &dom) noexcept {
  GoapCheck rep{};
  uint32_t cur = state;
  for (uint32_t i = 0; i < plan.nsteps; ++i) {
    const GoapAction *a = dom.Find(plan.steps[i]);
    if (a == nullptr) {
      rep.fail_at = i;
      return rep;
    }
    if (!detail::Holds(cur, a->pre_mask, a->pre_val)) {
      rep.fail_at = i;
      return rep;
    }
    cur = detail::ApplyEff(cur, a->eff_mask, a->eff_val);
  }
  if (plan.complete &&
      detail::Unsatisfied(cur, plan.goal_mask, plan.goal_val) != 0) {
    rep.fail_at = plan.nsteps;
    return rep;
  }
  rep.ok = true;
  rep.fail_at = plan.nsteps;
  return rep;
}

// What: нужен ли реплан (I-11, I-22): истина, когда первое предусловие
// What: (или цель полного плана) уже не держится в текущем состоянии.
// Low-level: ValidateGoap, вербов нет.
// Cost: как ValidateGoap, без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — как ValidateGoap, без аллокаций.
// Source: —
// Since: —
inline bool NeedsGoapReplan(const GoapPlan &plan, uint32_t state,
                            const GoapDomain &dom) noexcept {
  return !ValidateGoap(plan, state, dom).ok;
}

// HTN-состояние (I-11): факты — биты (слоты, готовности, позиции как слоты),
// мана — числом (перезарядки — битами готовности в facts).
// What: факты и мана для разложения HTN.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct HtnState {
  uint32_t facts = 0;
  float mana = 0.0f;
};

// HTN-примитив: задача, закрываемая одним действием (pre/eff как в GOAP +
// требования/траты маны как ресурса I-11).
// What: примитивная задача с условиями, эффектом и ценой маны.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct HtnPrim {
  uint64_t task = 0;
  uint32_t pre_mask = 0;
  uint32_t pre_val = 0;
  uint32_t eff_mask = 0;
  uint32_t eff_val = 0;
  float min_mana = 0.0f;
  float mana_cost = 0.0f;
  float cost = 1.0f;
};

// HTN-метод: разложение составной задачи в упорядоченные подзадачи при
// выполненном предусловии; unordered=true — подзадачи независимы
// (частичный порядок: исполнитель вправе менять их порядок).
// What: способ разложения составной задачи.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct HtnMethod {
  uint64_t for_task = 0;
  uint32_t pre_mask = 0;
  uint32_t pre_val = 0;
  float min_mana = 0.0f;
  uint64_t subtasks[kMaxHtnSub]{};
  uint32_t nsub = 0;
  bool unordered = false;
};

// Настройка HTN-разложения: бюджет проб (anytime), кап плана и кап
// вложенности (защита от рекурсивных методов).
// What: бюджет, кап плана и глубина разложения.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct HtnCfg {
  uint32_t max_expansions = kMaxGoapFrontier;
  uint32_t max_plan = kMaxHtnPlan;
  uint32_t max_depth = kMaxHtnDepth;
};

// HTN-домен: примитивы и методы в порядке объявления (он же — порядок
// перебора альтернатив, поэтому разложение детерминировано).
// What: таблица примитивов и методов.
// Low-level: фиксированные массивы, вербов нет.
// Cost: Add — O(таблицы), FindPrim — O(примитивов), без аллокаций.
// Thread: owning thread (обычно инициализация плагина).
struct HtnDomain {
  HtnPrim prims[kMaxHtnPrims]{};
  uint32_t nprims = 0;
  HtnMethod methods[kMaxHtnMethods]{};
  uint32_t nmethods = 0;
  // What: добавить примитив (ложь — таблица полна, задача нулевая, мана или
  // What: цена отрицательные; одна задача у нескольких примитивов — можно:
  // What: берётся первый применимый по порядку).
  // Low-level: запись в массив, вербов нет.
  // Cost: O(1), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций.
  // Source: —
  // Since: —
  bool AddPrim(const HtnPrim &p) noexcept {
    if (nprims >= kMaxHtnPrims || p.task == 0)
      return false;
    if (!(p.min_mana >= 0.0f) || !(p.mana_cost >= 0.0f) ||
        !(p.cost >= 0.0f))
      return false;
    prims[nprims] = p;
    ++nprims;
    return true;
  }
  // What: добавить метод (ложь — таблица полна, задача нулевая, подзадач
  // What: нет или больше капа, мана отрицательна; одна задача у нескольких
  // What: методов — можно: перебираются по порядку).
  // Low-level: запись в массив, вербов нет.
  // Cost: O(1), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций.
  // Source: —
  // Since: —
  bool AddMethod(const HtnMethod &m) noexcept {
    if (nmethods >= kMaxHtnMethods || m.for_task == 0 || m.nsub == 0 ||
        m.nsub > kMaxHtnSub)
      return false;
    if (!(m.min_mana >= 0.0f))
      return false;
    methods[nmethods] = m;
    ++nmethods;
    return true;
  }
  // What: число примитивов в домене.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t SizePrims() const noexcept {
    return nprims < kMaxHtnPrims ? nprims : kMaxHtnPrims;
  }
  // What: число методов в домене.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: нет.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t SizeMethods() const noexcept {
    return nmethods < kMaxHtnMethods ? nmethods : kMaxHtnMethods;
  }
  // What: первый применимый примитив задачи в состоянии (предусловие +
  // What: мана); nullptr — такого нет. Порядок объявления решает ничьи.
  // Low-level: линейный поиск, вербов нет.
  // Cost: O(примитивов).
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(примитивов).
  // Source: —
  // Since: —
  const HtnPrim *FindPrim(uint64_t task, HtnState st) const noexcept {
    const uint32_t c = SizePrims();
    for (uint32_t i = 0; i < c; ++i) {
      if (prims[i].task != task)
        continue;
      if (!detail::Holds(st.facts, prims[i].pre_mask, prims[i].pre_val))
        continue;
      if (!(st.mana >= prims[i].min_mana))
        continue;
      return &prims[i];
    }
    return nullptr;
  }
};

// HTN-план: примитивы (id задач по порядку исполнения), цена, остаток маны
// и полнота: complete=false — применимый префикс, а не достижение цели.
// parallelizable — все применённые unordered-методы попарно независимы: без
// общих записей, чтений чужой записи и общей маны (частичный порядок I-11),
// иначе ложь.
// What: разложение цели с признаком полноты и параллелизуемости.
// Low-level: plain data, вербов нет.
// Cost: нет.
// Thread: any.
struct HtnPlan {
  uint64_t steps[kMaxHtnPlan]{};
  uint32_t nsteps = 0;
  float cost = 0.0f;
  float mana_left = 0.0f;
  bool complete = false;
  bool parallelizable = false;
  uint32_t expansions = 0;
};

namespace detail {
// Курсор поиска HTN: план-аккумулятор, состояние, учёт бюджета/глубины,
// кадры unordered-методов для parallelizable и лучший (длиннейший)
// применимый префикс как anytime-ответ.
struct HtnCursor {
  const HtnDomain *dom = nullptr;
  HtnCfg cfg{};
  HtnState st{};
  uint64_t steps[kMaxHtnPlan]{};
  uint32_t nsteps = 0;
  float cost = 0.0f;
  bool parallel = true;
  bool any_unordered = false;
  uint32_t expansions = 0;
  bool exhausted = false;
  uint32_t best_nsteps = 0;
  uint64_t best_steps[kMaxHtnPlan]{};
  float best_cost = 0.0f;
  float best_mana = 0.0f;
  // Кадры открытых unordered-методов (стек глубины): текущая подзадача,
  // накопленные записи/чтения фактов и касания маны по подзадачам — для
  // проверки независимости (write-write, write-read, общая мана).
  uint32_t frame_cur[kMaxHtnDepth]{};
  uint32_t frame_eff[kMaxHtnDepth][kMaxHtnSub]{};
  uint32_t frame_pre[kMaxHtnDepth][kMaxHtnSub]{};
  bool frame_mana[kMaxHtnDepth][kMaxHtnSub]{};
  uint32_t nframes = 0;
  void NoteStep() noexcept {
    if (nsteps > best_nsteps) {
      best_nsteps = nsteps;
      for (uint32_t i = 0; i < nsteps && i < kMaxHtnPlan; ++i)
        best_steps[i] = steps[i];
      best_cost = cost;
      best_mana = st.mana;
    }
  }
  void NoteTouch(uint32_t pre_mask, uint32_t eff_mask,
                 bool mana) noexcept {
    for (uint32_t f = 0; f < nframes; ++f) {
      const uint32_t s = frame_cur[f];
      frame_eff[f][s] |= eff_mask;
      frame_pre[f][s] |= pre_mask;
      frame_mana[f][s] = frame_mana[f][s] || mana;
    }
  }
};
// Прямое объявление рекурсии разложения (глубина ≤ max_depth ≤ кап).
inline bool DecomposeTask(uint64_t task, HtnCursor &c, uint32_t depth) noexcept;
inline bool DecomposeTask(uint64_t task, HtnCursor &c, uint32_t depth) noexcept {
  if (c.exhausted)
    return false;
  if (depth > c.cfg.max_depth || depth >= kMaxHtnDepth)
    return false;
  const uint32_t nm = c.dom->SizeMethods();
  for (uint32_t m = 0; m < nm; ++m) {
    const HtnMethod &meth = c.dom->methods[m];
    if (meth.for_task != task)
      continue;
    if (c.expansions >= c.cfg.max_expansions) {
      c.exhausted = true;
      return false;
    }
    ++c.expansions;
    if (!Holds(c.st.facts, meth.pre_mask, meth.pre_val))
      continue;
    if (!(c.st.mana >= meth.min_mana))
      continue;
    // Снимок для отката при неудаче метода (включая кадры внешних
    // unordered-методов: иначе записи проваленной попытки останутся в слоте
    // родителя и испортят parallelizable удачного плана).
    const HtnState saved_st = c.st;
    const uint32_t saved_n = c.nsteps;
    const float saved_cost = c.cost;
    const bool saved_par = c.parallel;
    const bool saved_any = c.any_unordered;
    const uint32_t saved_frames = c.nframes;
    uint32_t saved_cur[kMaxHtnDepth]{};
    uint32_t saved_eff[kMaxHtnDepth][kMaxHtnSub]{};
    uint32_t saved_pre[kMaxHtnDepth][kMaxHtnSub]{};
    bool saved_mana[kMaxHtnDepth][kMaxHtnSub]{};
    for (uint32_t f = 0; f < saved_frames && f < kMaxHtnDepth; ++f) {
      saved_cur[f] = c.frame_cur[f];
      for (uint32_t s = 0; s < kMaxHtnSub; ++s) {
        saved_eff[f][s] = c.frame_eff[f][s];
        saved_pre[f][s] = c.frame_pre[f][s];
        saved_mana[f][s] = c.frame_mana[f][s];
      }
    }
    // Предусловие и мана метода — чтение текущей подзадачи родителя.
    c.NoteTouch(meth.pre_mask, 0, meth.min_mana > 0.0f);
    bool opened = false;
    if (meth.unordered && c.nframes < kMaxHtnDepth) {
      c.frame_cur[c.nframes] = 0;
      for (uint32_t s = 0; s < kMaxHtnSub; ++s) {
        c.frame_eff[c.nframes][s] = 0;
        c.frame_pre[c.nframes][s] = 0;
        c.frame_mana[c.nframes][s] = false;
      }
      ++c.nframes;
      opened = true;
      c.any_unordered = true;
    }
    bool ok = true;
    for (uint32_t s = 0; s < meth.nsub && ok; ++s) {
      if (opened)
        c.frame_cur[c.nframes - 1] = s;
      ok = DecomposeTask(meth.subtasks[s], c, depth + 1);
    }
    if (ok) {
      if (opened) {
        --c.nframes;
        const uint32_t f = c.nframes;
        bool disjoint = true;
        for (uint32_t a = 0; a < meth.nsub && disjoint; ++a) {
          for (uint32_t b = a + 1; b < meth.nsub; ++b) {
            if ((c.frame_eff[f][a] & c.frame_eff[f][b]) != 0 ||
                (c.frame_eff[f][a] & c.frame_pre[f][b]) != 0 ||
                (c.frame_eff[f][b] & c.frame_pre[f][a]) != 0 ||
                (c.frame_mana[f][a] && c.frame_mana[f][b])) {
              disjoint = false;
              break;
            }
          }
        }
        // Кадр выше тоже видит чтения/записи/ману как касание текущей
        // подзадачи.
        uint32_t total_eff = 0;
        uint32_t total_pre = meth.pre_mask;
        bool total_mana = meth.min_mana > 0.0f;
        for (uint32_t a = 0; a < meth.nsub; ++a) {
          total_eff |= c.frame_eff[f][a];
          total_pre |= c.frame_pre[f][a];
          total_mana = total_mana || c.frame_mana[f][a];
        }
        c.NoteTouch(total_pre, total_eff, total_mana);
        if (!disjoint)
          c.parallel = false;
      }
      return true;
    }
    // Откат: состояние, план, флаг параллелизуемости и кадры внешних методов.
    c.st = saved_st;
    c.nsteps = saved_n;
    c.cost = saved_cost;
    c.parallel = saved_par;
    c.any_unordered = saved_any;
    c.nframes = saved_frames;
    for (uint32_t f = 0; f < saved_frames && f < kMaxHtnDepth; ++f) {
      c.frame_cur[f] = saved_cur[f];
      for (uint32_t s = 0; s < kMaxHtnSub; ++s) {
        c.frame_eff[f][s] = saved_eff[f][s];
        c.frame_pre[f][s] = saved_pre[f][s];
        c.frame_mana[f][s] = saved_mana[f][s];
      }
    }
    if (c.exhausted)
      return false;
  }
  // Примитив: первый применимый по порядку (детерминизм).
  if (c.expansions >= c.cfg.max_expansions) {
    c.exhausted = true;
    return false;
  }
  ++c.expansions;
  const HtnPrim *p = c.dom->FindPrim(task, c.st);
  if (p == nullptr)
    return false;
  if (c.nsteps >= c.cfg.max_plan || c.nsteps >= kMaxHtnPlan) {
    c.exhausted = true;
    return false;
  }
  c.st.facts = ApplyEff(c.st.facts, p->eff_mask, p->eff_val);
  c.st.mana -= p->mana_cost;
  if (c.st.mana < 0.0f)
    c.st.mana = 0.0f;
  c.cost += p->cost;
  c.steps[c.nsteps++] = p->task;
  c.NoteTouch(p->pre_mask, p->eff_mask,
              p->min_mana > 0.0f || p->mana_cost > 0.0f);
  c.NoteStep();
  return true;
}
} // namespace detail

// Итог проверки HTN-плана: ok — все примитивы применимы по порядку;
// иначе fail_at — индекс первого битого шага.
// What: где HTN-план ломается о мир.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct HtnCheck {
  bool ok = false;
  uint32_t fail_at = 0;
};

// What: разложить цель в последовательность примитивов (I-11): методы —
// What: строго по порядку объявления (первый удавшийся побеждает, поэтому
// What: повтор детерминирован); примитив — первый применимый; превышение
// What: max_depth режет ветвь, исчерпание max_expansions — anytime-префикс
// What: (длиннейший применимый) с complete=false; parallelizable — истина,
// What: только если применялись unordered-методы и все они попарно
// What: независимы (без общих записей, чтений чужой записи и общей маны;
// What: частичный порядок — свойство плана, а не обещание исполнителя).
// Low-level: рекурсия глубины ≤ max_depth на стеке вызывателя, вербов нет.
// Cost: O(expansions × (методов + примитивов)), без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — O(expansions × (методов + примитивов)), без аллокаций.
// Source: —
// Since: —
inline HtnPlan DecomposeHtn(uint64_t goal, HtnState init,
                            const HtnDomain &dom, HtnCfg cfg) noexcept {
  HtnPlan plan{};
  plan.mana_left = init.mana;
  detail::HtnCursor c{};
  c.dom = &dom;
  c.cfg = cfg;
  if (c.cfg.max_plan > kMaxHtnPlan)
    c.cfg.max_plan = kMaxHtnPlan;
  if (c.cfg.max_depth > kMaxHtnDepth)
    c.cfg.max_depth = kMaxHtnDepth;
  c.st = init;
  const bool ok = detail::DecomposeTask(goal, c, 0);
  plan.complete = ok && !c.exhausted;
  plan.parallelizable = c.any_unordered && c.parallel;
  plan.expansions = c.expansions;
  if (plan.complete) {
    for (uint32_t i = 0; i < c.nsteps && i < kMaxHtnPlan; ++i)
      plan.steps[i] = c.steps[i];
    plan.nsteps = c.nsteps < kMaxHtnPlan ? c.nsteps : kMaxHtnPlan;
    plan.cost = c.cost;
    plan.mana_left = c.st.mana;
  } else {
    // Anytime-префикс: длиннейшая применимая последовательность.
    for (uint32_t i = 0; i < c.best_nsteps && i < kMaxHtnPlan; ++i)
      plan.steps[i] = c.best_steps[i];
    plan.nsteps =
        c.best_nsteps < kMaxHtnPlan ? c.best_nsteps : kMaxHtnPlan;
    plan.cost = c.best_cost;
    plan.mana_left = c.best_mana;
  }
  return plan;
}

// What: прогнать HTN-план по состоянию: каждый примитив резолвится как
// What: первый применимый для своей задачи в текущем состоянии (то же
// What: правило, что в поиске, поэтому повтор из того же состояния
// What: воспроизводим); предусловие и мана проверяются, эффекты и траты
// What: применяются (цель HTN достигается самим разложением, хранить её
// What: в плане не нужно).
// Low-level: HtnDomain::FindPrim + битовые операции, вербов нет.
// Cost: O(шагов × примитивов), без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — O(шагов × примитивов), без аллокаций.
// Source: —
// Since: —
inline HtnCheck ValidateHtn(const HtnPlan &plan, HtnState state,
                            const HtnDomain &dom) noexcept {
  HtnCheck rep{};
  HtnState cur = state;
  for (uint32_t i = 0; i < plan.nsteps; ++i) {
    const HtnPrim *p = dom.FindPrim(plan.steps[i], cur);
    if (p == nullptr) {
      rep.fail_at = i;
      return rep;
    }
    cur.facts = detail::ApplyEff(cur.facts, p->eff_mask, p->eff_val);
    cur.mana -= p->mana_cost;
    if (cur.mana < 0.0f)
      cur.mana = 0.0f;
  }
  rep.ok = true;
  rep.fail_at = plan.nsteps;
  return rep;
}

// What: нужен ли реплан HTN (I-11, I-22): истина, когда очередной примитив
// What: уже неприменим в текущем состоянии (условие снято, маны нет).
// Low-level: ValidateHtn, вербов нет.
// Cost: как ValidateHtn, без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — как ValidateHtn, без аллокаций.
// Source: —
// Since: —
inline bool NeedsHtnReplan(const HtnPlan &plan, HtnState state,
                            const HtnDomain &dom) noexcept {
  return !ValidateHtn(plan, state, dom).ok;
}

} // namespace dota::utility

static_assert(std::is_trivially_copyable_v<dota::utility::Curve>,
              "utility::Curve must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::utility::Scorer>,
              "utility::Scorer must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::utility::GoapPlan>,
              "utility::GoapPlan must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::utility::HtnPlan>,
              "utility::HtnPlan must stay trivially copyable (AGENTS.md p.4)");