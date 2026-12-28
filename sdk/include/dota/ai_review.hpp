#pragma once

// SAM-243 (plan_v3 I-26…I-29, I-31, I-33…I-35): объяснение решений,
// проверка на записях, разбор после события, ансамбли и пресеты.
//
// Всё поверх уже существующих кирпичей: utility::UtilPick/DeficitVsWinner,
// sim::CalibrationBatch, sim::World/Plan и sim::Outcome. Новых вербов и
// бампа ABI нет, header-only, CRT-free, без исключений/RTTI, без
// STL-контейнеров и пользовательских макросов (AGENTS.md §2-5). Хост
// ничего не подбирает: коэффициенты и пресеты — данные автора (I-26).

#include "dota/sim_accuracy.hpp"
#include "dota/sim_search.hpp"
#include "dota/utility.hpp"
#include "fn/strbuf.hpp"

#include <cstdint>
#include <type_traits>

namespace dota::ai {

// What: максимум факторов в одной причине выбора (слагаемые utility либо
// голоса ансамбля).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxReasonFactors = 8u;

// What: максимум вариантов в объяснении «почему не X».
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxReasonOptions = utility::kMaxUtilOptions;

// What: максимум окон записи в одном журнале решений (равен размеру пачки
// калибровки, чтобы ни одно окно не терялось в отчёте).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxReplayWindows = sim::kMaxCalibrationPoints;

// What: максимум голосующих мозгов в ансамбле.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxEnsembleVoters = 8u;

// What: максимум различных действий, набравших вес в ансамбле.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxEnsembleActions = 8u;

// What: максимум альтернативных ветвей контрфактического разбора.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kMaxReviewAlternatives = 8u;

// What: причина пустого ансамбля (нет голосов).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint64_t kEnsembleEmpty = 1u;

// What: причина ансамбля без ненулевого веса (все голоса обнулены).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint64_t kEnsembleNoWeight = 2u;

// What: приор калибровочной ошибки для голосующего без наблюдений на
// похожих ситуациях (0.5 = монетка, вес не завышается).
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr float kUnknownCalibrationEce = 0.5f;

// Что за выбор объясняет структура.
// What: источник объяснения (utility или ансамбль).
// Low-level: plain enum, ни во что не lowers.
// Cost: нет.
// Thread: any.
enum class ReasonKind : uint8_t { None = 0, Utility = 1, Ensemble = 2 };

// What: вклад одного фактора выбора (I-27): имя слагаемого/голоса автора,
// его вес и реальный вклад в победителя.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct ReasonFactor {
  uint64_t name = 0u;
  float weight = 0.0f;
  float contribution = 0.0f;
};

// What: один рассмотренный вариант в объяснении «почему не X» (I-27):
// действие, оценка, отставание от лучшего и признак победы.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct ReasonOption {
  uint64_t action = 0u;
  float score = 0.0f;
  float deficit = 0.0f;
  bool selected = false;
};

// What: структурированная причина решения (I-27): победитель, второй,
// зазор, все факторы выбора и таблица вариантов «почему не X».
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct DecisionReason {
  bool has = false;
  ReasonKind kind = ReasonKind::None;
  uint64_t action = 0u;
  uint64_t runner_up = 0u;
  float score = 0.0f;
  float runner_score = 0.0f;
  float margin = 0.0f;
  uint64_t why = 0u;
  uint32_t factor_count = 0u;
  ReasonFactor factors[kMaxReasonFactors]{};
  uint32_t option_count = 0u;
  ReasonOption options[kMaxReasonOptions]{};
};

// Что передать как имя фактора, если у автора меток нет.
// What: собрать причину utility-выбора (I-27): все слагаемые Scorer с
// весами и вкладами, победитель/второй/margin и отставание каждого варианта.
// Low-level: чтение UtilPick/UtilScored, linear pass, вербов нет.
// Cost: O(вариантов), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(вариантов), без аллокаций.
// Source: —
// Since: —
inline DecisionReason ExplainUtil(
    const utility::UtilPick &pick, const utility::Scorer &scorer,
    const uint64_t *factor_names, const utility::UtilScored *first,
    const utility::UtilScored *last) noexcept {
  DecisionReason r{};
  r.kind = ReasonKind::Utility;
  r.has = pick.has;
  r.action = pick.action;
  r.runner_up = pick.runner_up;
  r.score = pick.score;
  r.runner_score = pick.runner_score;
  r.margin = pick.margin;
  r.why = pick.reason;
  const uint32_t nf = scorer.Size() < kMaxReasonFactors
                          ? scorer.Size()
                          : kMaxReasonFactors;
  r.factor_count = nf;
  for (uint32_t t = 0u; t < nf; ++t) {
    r.factors[t].name =
        factor_names != nullptr ? factor_names[t] : static_cast<uint64_t>(t + 1u);
    r.factors[t].weight = scorer.terms[t].weight;
    r.factors[t].contribution = pick.parts[t];
  }
  if (first != nullptr && last != nullptr && last > first) {
    float top = first[0].norm;
    for (const utility::UtilScored *it = first + 1; it != last; ++it) {
      if (it->norm > top)
        top = it->norm;
    }
    uint32_t k = 0u;
    for (const utility::UtilScored *it = first;
         it != last && k < kMaxReasonOptions; ++it) {
      r.options[k].action = it->action;
      r.options[k].score = it->norm;
      r.options[k].deficit = top - it->norm;
      r.options[k].selected = it->action == pick.action;
      ++k;
    }
    r.option_count = k;
  }
  return r;
}

// What: однострочная причина для журнала и оверлея (I-27): действие,
// оценка, margin, все факторы и отставания «почему не X». Пишет в буфер
// вызывающего, возвращает длину без NUL; при тесном буфере обрезает и
// всё равно завершает нулём.
// Low-level: fn::StrBuf + Append*, вербов нет.
// Cost: O(факторов + вариантов), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(факторов + вариантов), без аллокаций.
// Source: —
// Since: —
inline uint32_t FormatReason(const DecisionReason &r, char *out,
                             size_t cap) noexcept {
  fn::StrBuf<768> sb;
  sb << "action=" << r.action << " score=" << r.score
     << " margin=" << r.margin;
  if (!r.has)
    sb << " why=" << r.why;
  sb << " factors=" << r.factor_count;
  for (uint32_t i = 0u; i < r.factor_count && i < kMaxReasonFactors; ++i) {
    sb << " f" << i << ":" << r.factors[i].name << "="
       << r.factors[i].contribution << "(w=" << r.factors[i].weight << ")";
  }
  sb << " options=" << r.option_count;
  for (uint32_t i = 0u; i < r.option_count && i < kMaxReasonOptions; ++i) {
    sb << " o" << r.options[i].action << "=" << r.options[i].score
       << "(d=" << r.options[i].deficit << ")";
  }
  const std::string_view sv = sb.View();
  size_t n = sv.size();
  if (out == nullptr || cap == 0u)
    return static_cast<uint32_t>(n);
  if (n >= cap)
    n = cap - 1u;
  for (size_t i = 0u; i < n; ++i)
    out[i] = sv.data()[i];
  out[n] = '\0';
  return static_cast<uint32_t>(n);
}

// ==================== Проверка на записях (I-28) ====================

// What: одно записанное окно решения (I-28): отпечаток ситуации, выбор
// мозга, эталонный ответ (0 — не задан), уверенность, исход, заявка
// «безопасно» и факт смерти.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct ReplayWindow {
  uint64_t situation = 0u;
  uint64_t chosen = 0u;
  uint64_t expected = 0u;
  float confidence = 0.5f;
  bool outcome = false;
  bool safe_claim = false;
  bool died = false;
  bool used = true;
};

// What: журнал окон одной записи/сцен (I-28), фиксированной ёмкости.
// Low-level: plain array, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct ReplayLog {
  ReplayWindow windows[kMaxReplayWindows]{};
  uint32_t count = 0u;
  // What: добавить окно (ложь — журнал полон; старое не затирается).
  // Low-level: запись в хвост, вербов нет.
  // Cost: O(1), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций.
  // Source: —
  // Since: —
  bool Add(const ReplayWindow &w) noexcept {
    if (count >= kMaxReplayWindows)
      return false;
    windows[count++] = w;
    return true;
  }
};

// What: итог прогона записи (I-28): доля использованных окон, точность по
// эталонам, оценка Бриера, ECE-калибровка и смерти там, где мозг обещал
// «безопасно».
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct ReplayReport {
  uint32_t windows = 0u;
  uint32_t used = 0u;
  uint32_t unused = 0u;
  uint32_t expected_known = 0u;
  uint32_t correct = 0u;
  uint32_t safe_deaths = 0u;
  uint32_t calibration_points = 0u;
  float accuracy = 0.0f;
  float brier = 0.0f;
  float ece = 0.0f;
};

// What: посчитать метрики записи (I-28): Бриер по уверенности vs исходу,
// ECE через sim::CalibrationBatch, доля использованных окон, совпадения с
// эталоном и смерти при заявке «безопасно»; неиспользованные окна не
// считаются в метриках, но видны в unused.
// Low-level: цикл по окнам + sim::AddCalibration/CalibrationError, вербов нет.
// Cost: O(окон), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(окон), без аллокаций.
// Source: —
// Since: —
inline ReplayReport EvaluateReplay(const ReplayLog &log) noexcept {
  ReplayReport r{};
  r.windows = log.count < kMaxReplayWindows ? log.count : kMaxReplayWindows;
  sim::CalibrationBatch batch{};
  float brier_sum = 0.0f;
  for (uint32_t i = 0u; i < r.windows; ++i) {
    const ReplayWindow &w = log.windows[i];
    if (!w.used) {
      ++r.unused;
      continue;
    }
    ++r.used;
    const float p = w.confidence >= 0.0f
                        ? (w.confidence <= 1.0f ? w.confidence : 1.0f)
                        : 0.0f;
    const float y = w.outcome ? 1.0f : 0.0f;
    const float d = p - y;
    brier_sum += d * d;
    if (w.expected != 0u) {
      ++r.expected_known;
      if (w.chosen == w.expected)
        ++r.correct;
    }
    if (w.safe_claim && w.died)
      ++r.safe_deaths;
    (void)sim::AddCalibration(batch, p, w.outcome);
  }
  r.brier = r.used > 0u ? brier_sum / static_cast<float>(r.used) : 0.0f;
  r.accuracy = r.expected_known > 0u
                   ? static_cast<float>(r.correct) /
                         static_cast<float>(r.expected_known)
                   : 0.0f;
  r.calibration_points = batch.count;
  r.ece = sim::CalibrationError(batch).ValueOr(0.0f);
  return r;
}

// What: функция мозга для воспроизведения/сравнения записи: по отпечатку
// ситуации и контексту выдаёт выбранное действие.
// Low-level: обычный указатель, ни во что не lowers.
// Cost: вызов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — вызов.
// Source: —
// Since: —
using ReplayDecideFn = uint64_t (*)(uint64_t situation, void *ctx) noexcept;

// What: проверить воспроизводимость записи (I-28): повторный прогон мозга
// по тем же отпечаткам ситуаций даёт те же выборы, что записаны. Пустой
// журнал воспроизводим; битый fn при непустом журнале — нет.
// Low-level: цикл по использованным окнам + вызов fn, вербов нет.
// Cost: O(окон) вызовов мозга, без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(окон) вызовов мозга, без аллокаций.
// Source: —
// Since: —
inline bool ReplayReproducible(const ReplayLog &log, ReplayDecideFn fn,
                               void *ctx,
                               uint32_t *mismatches = nullptr) noexcept {
  uint32_t bad = 0u;
  if (fn == nullptr) {
    for (uint32_t i = 0u; i < log.count && i < kMaxReplayWindows; ++i) {
      if (log.windows[i].used)
        ++bad;
    }
    if (mismatches != nullptr)
      *mismatches = bad;
    return bad == 0u;
  }
  for (uint32_t i = 0u; i < log.count && i < kMaxReplayWindows; ++i) {
    const ReplayWindow &w = log.windows[i];
    if (!w.used)
      continue;
    if (fn(w.situation, ctx) != w.chosen)
      ++bad;
  }
  if (mismatches != nullptr)
    *mismatches = bad;
  return bad == 0u;
}

// What: итог сравнения двух версий мозга на одной записи (I-28 A/B).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct AbReport {
  uint32_t used = 0u;
  uint32_t expected_known = 0u;
  uint32_t a_correct = 0u;
  uint32_t b_correct = 0u;
  uint32_t same = 0u;
  uint32_t a_only = 0u;
  uint32_t b_only = 0u;
  bool b_better = false;
};

// What: сравнить две версии мозга на одних окнах записи (I-28): совпадения
// выборов, победы по эталону (a_only/b_only), итог b_better.
// Low-level: цикл по использованным окнам + два вызова fn, вербов нет.
// Cost: O(окон) вызовов мозга, без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(окон) вызовов мозга, без аллокаций.
// Source: —
// Since: —
inline AbReport CompareAb(const ReplayLog &log, ReplayDecideFn a, void *ca,
                          ReplayDecideFn b, void *cb) noexcept {
  AbReport r{};
  for (uint32_t i = 0u; i < log.count && i < kMaxReplayWindows; ++i) {
    const ReplayWindow &w = log.windows[i];
    if (!w.used)
      continue;
    ++r.used;
    const uint64_t da = a != nullptr ? a(w.situation, ca) : 0u;
    const uint64_t db = b != nullptr ? b(w.situation, cb) : 0u;
    if (da == db)
      ++r.same;
    bool ok_a = false;
    bool ok_b = false;
    if (w.expected != 0u) {
      ++r.expected_known;
      ok_a = da == w.expected;
      ok_b = db == w.expected;
      if (ok_a)
        ++r.a_correct;
      if (ok_b)
        ++r.b_correct;
      if (ok_a && !ok_b)
        ++r.a_only;
      if (ok_b && !ok_a)
        ++r.b_only;
    }
  }
  r.b_better = r.b_correct > r.a_correct;
  return r;
}

// What: состояние режима тени (I-28): новый мозг думает рядом со старым,
// приказы не отдаёт, расхождения считаются и пишутся в этот снимок.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: owning thread тика.
struct ShadowState {
  uint32_t compared = 0u;
  uint32_t divergences = 0u;
  uint64_t last_primary = 0u;
  uint64_t last_shadow = 0u;
  bool last_diverged = false;
};

// What: один такт режима тени (I-28): сравнить выбор старого и нового мозга,
// увеличить счётчики и вернуть факт расхождения; приказов функция не emits
// по построению (только чистые числа).
// Low-level: сравнение двух id, вербов нет.
// Cost: O(1), без аллокаций.
// Thread: owning thread тика.
// Unit: —
// Thread level: Any
// Phase: owning thread тика.
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline bool ShadowStep(ShadowState &st, uint64_t primary,
                       uint64_t shadow) noexcept {
  ++st.compared;
  st.last_primary = primary;
  st.last_shadow = shadow;
  st.last_diverged = primary != shadow;
  if (st.last_diverged)
    ++st.divergences;
  return st.last_diverged;
}

// ==================== Пресеты и настройка (I-26, I-34) ====================

// What: роль мозга для пресета стиля (I-34).
// Low-level: plain enum, ни во что не lowers.
// Cost: нет.
// Thread: any.
enum class Role : uint8_t {
  Carry = 0,
  Mid = 1,
  Offlane = 2,
  Support = 3,
  HardSupport = 4
};

// What: число ролей-пресетов.
// Low-level: константа, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr uint32_t kRoleCount = 5u;

// What: соображение utility-выбора, на которое смотрит пресет.
// Low-level: plain enum, ни во что не lowers.
// Cost: нет.
// Thread: any.
enum class Consideration : uint8_t {
  KillChance = 0,
  Danger = 1,
  Creeps = 2,
  Safety = 3,
  Count = 4
};

// What: имя роли для лога и инспектора (статика, никогда null).
// Low-level: чистый switch, без вербов.
// Cost: нет аллокаций, constexpr.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, constexpr.
// Source: —
// Since: —
constexpr const char *RoleName(Role r) noexcept {
  switch (r) {
  case Role::Carry:
    return "carry";
  case Role::Mid:
    return "mid";
  case Role::Offlane:
    return "offlane";
  case Role::Support:
    return "support";
  case Role::HardSupport:
    return "hard_support";
  }
  return "unknown";
}

// What: параметры автора (I-26): веса соображений, штраф за разброс, порог
// Require и гистерезис. Значения задаёт автор, хост их не меняет.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct Tuning {
  float weight[static_cast<uint32_t>(Consideration::Count)] = {1.0f, 1.0f,
                                                               1.0f, 1.0f};
  float risk_lambda = 1.0f;
  float min_score = 0.0f;
  float hysteresis = 0.0f;
};

// What: именованный пресет роли (I-34): роль + параметры по умолчанию,
// стартовая точка автора.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct StylePreset {
  Role role = Role::Mid;
  Tuning tuning{};
};

// What: готовые пресеты под роли (I-34): керри сильнее смотрит на добивание,
// саппорт — на безопасность; это данные автора, не подбор хоста.
// Low-level: constexpr-таблица, ни во что не lowers.
// Cost: нет.
// Thread: any.
inline constexpr StylePreset kRolePresets[kRoleCount] = {
    {Role::Carry, Tuning{{1.2f, 0.5f, 1.0f, 0.6f}, 1.2f, 0.30f, 0.10f}},
    {Role::Mid, Tuning{{1.0f, 0.8f, 0.7f, 0.7f}, 1.0f, 0.30f, 0.12f}},
    {Role::Offlane, Tuning{{0.8f, 0.9f, 0.6f, 0.9f}, 0.8f, 0.25f, 0.15f}},
    {Role::Support, Tuning{{0.9f, 0.7f, 0.5f, 1.0f}, 0.9f, 0.20f, 0.15f}},
    {Role::HardSupport, Tuning{{0.7f, 0.6f, 0.4f, 1.2f}, 0.7f, 0.20f, 0.20f}},
};

// What: параметры пресета роли (I-34); неизвестная роль — первый пресет.
// Low-level: чтение таблицы kRolePresets, вербов нет.
// Cost: O(1), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline Tuning PresetTuning(Role role) noexcept {
  uint32_t i = static_cast<uint32_t>(role);
  if (i >= kRoleCount)
    i = 0u;
  return kRolePresets[i].tuning;
}

// What: санировать параметры автора (I-26): NaN и отрицательные веса/
// штрафы/гистерезис — 0, min_score зажат в [0, 1].
// Low-level: сравнения и зажимы, вербов нет.
// Cost: O(1), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline Tuning SanitizeTuning(const Tuning &t) noexcept {
  Tuning o = t;
  for (uint32_t i = 0u; i < static_cast<uint32_t>(Consideration::Count); ++i)
    o.weight[i] = t.weight[i] >= 0.0f ? t.weight[i] : 0.0f;
  o.risk_lambda = t.risk_lambda >= 0.0f ? t.risk_lambda : 0.0f;
  o.hysteresis = t.hysteresis >= 0.0f ? t.hysteresis : 0.0f;
  o.min_score = t.min_score >= 0.0f
                    ? (t.min_score <= 1.0f ? t.min_score : 1.0f)
                    : 0.0f;
  return o;
}

// ==================== Ансамбли решателей (I-31) ====================

// What: голосующий мозг ансамбля (I-31): id, базовый вес, калибровочная
// ошибка на похожих ситуациях и число таких наблюдений (0 — приор).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct EnsembleVoter {
  uint64_t id = 0u;
  float base_weight = 1.0f;
  float similar_ece = 0.0f;
  uint32_t similar_samples = 0u;
};

// What: вес голоса (I-31): base_weight × (1 − ECE на похожих ситуациях);
// без наблюдений берётся приор kUnknownCalibrationEce, отрицательные/NaN
// обнуляются.
// Low-level: арифметика с зажимом, вербов нет.
// Cost: O(1), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline float VoterWeight(const EnsembleVoter &v) noexcept {
  const float base = v.base_weight >= 0.0f ? v.base_weight : 0.0f;
  float ece = kUnknownCalibrationEce;
  if (v.similar_samples > 0u) {
    ece = v.similar_ece >= 0.0f
              ? (v.similar_ece <= 1.0f ? v.similar_ece : 1.0f)
              : 0.0f;
  }
  return base * (1.0f - ece);
}

// What: собрать голосующего из пачки калибровки похожих ситуаций (I-31):
// ECE считается sim::CalibrationError, пустая пачка даёт приор.
// Low-level: CalibrationError + заполнение полей, вербов нет.
// Cost: O(точек), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(точек), без аллокаций.
// Source: —
// Since: —
inline EnsembleVoter VoterFromCalibration(
    uint64_t id, float base_weight,
    const sim::CalibrationBatch &similar) noexcept {
  EnsembleVoter v{};
  v.id = id;
  v.base_weight = base_weight;
  v.similar_samples = similar.count;
  v.similar_ece = sim::CalibrationError(similar).ValueOr(
      kUnknownCalibrationEce);
  return v;
}

// What: итог голосования ансамбля (I-31): победитель, второй, перевес,
// суммарные веса по действиям и история голосов.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct EnsembleResult {
  bool has = false;
  uint64_t action = 0u;
  float weight = 0.0f;
  float total_weight = 0.0f;
  uint64_t runner_up = 0u;
  float runner_weight = 0.0f;
  float margin = 0.0f;
  uint64_t reason = 0u;
  uint32_t voters = 0u;
  uint32_t agreed = 0u;
  uint32_t action_count = 0u;
  uint64_t action_ids[kMaxEnsembleActions]{};
  float action_weights[kMaxEnsembleActions]{};
  uint64_t voter_ids[kMaxEnsembleVoters]{};
  uint64_t voter_actions[kMaxEnsembleVoters]{};
  float voter_weights[kMaxEnsembleVoters]{};
};

// What: голосование ансамбля (I-31): вес голоса = VoterWeight × уверенность
// в [0, 1]; максимум суммарного веса, равенство — первому по порядку;
// пусто/нулевые веса — has=false с причиной kEnsembleEmpty/kEnsembleNoWeight.
// Low-level: линейные проходы по массивам автора, вербов нет.
// Cost: O(голосов × действий), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(голосов × действий), без аллокаций.
// Source: —
// Since: —
inline EnsembleResult EnsembleVote(const EnsembleVoter *voters,
                                   const uint64_t *actions,
                                   const float *confidences,
                                   uint32_t n) noexcept {
  EnsembleResult r{};
  if (voters == nullptr || actions == nullptr || n == 0u) {
    r.reason = kEnsembleEmpty;
    return r;
  }
  if (n > kMaxEnsembleVoters)
    n = kMaxEnsembleVoters;
  r.voters = n;
  float total = 0.0f;
  for (uint32_t i = 0u; i < n; ++i) {
    const float w = VoterWeight(voters[i]);
    float c = 1.0f;
    if (confidences != nullptr) {
      c = confidences[i] >= 0.0f
              ? (confidences[i] <= 1.0f ? confidences[i] : 1.0f)
              : 0.0f;
    }
    const float vw = w * c;
    r.voter_ids[i] = voters[i].id;
    r.voter_actions[i] = actions[i];
    r.voter_weights[i] = vw;
    total += vw;
    if (!(vw > 0.0f))
      continue;
    uint32_t k = 0u;
    for (; k < r.action_count; ++k) {
      if (r.action_ids[k] == actions[i]) {
        r.action_weights[k] += vw;
        break;
      }
    }
    if (k == r.action_count && k < kMaxEnsembleActions) {
      r.action_ids[k] = actions[i];
      r.action_weights[k] = vw;
      ++r.action_count;
    }
  }
  r.total_weight = total;
  if (r.action_count == 0u || !(total > 0.0f)) {
    r.reason = total > 0.0f ? kEnsembleEmpty : kEnsembleNoWeight;
    return r;
  }
  uint32_t best = 0u;
  uint32_t second = 0u;
  bool has_second = false;
  for (uint32_t k = 1u; k < r.action_count; ++k) {
    if (r.action_weights[k] > r.action_weights[best]) {
      second = best;
      has_second = true;
      best = k;
    } else if (!has_second || r.action_weights[k] > r.action_weights[second]) {
      second = k;
      has_second = true;
    }
  }
  r.has = true;
  r.action = r.action_ids[best];
  r.weight = r.action_weights[best];
  if (has_second) {
    r.runner_up = r.action_ids[second];
    r.runner_weight = r.action_weights[second];
  } else {
    r.runner_up = r.action;
    r.runner_weight = r.weight;
  }
  r.margin = r.weight - r.runner_weight;
  for (uint32_t i = 0u; i < n; ++i) {
    if (r.voter_actions[i] == r.action && r.voter_weights[i] > 0.0f)
      ++r.agreed;
  }
  return r;
}

// What: собрать причину решения ансамбля (I-31/I-27): голоса и их веса —
// факторы, суммарный вес по действиям — таблица вариантов.
// Low-level: чтение EnsembleResult, linear pass, вербов нет.
// Cost: O(голосов), без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(голосов), без аллокаций.
// Source: —
// Since: —
inline DecisionReason ExplainEnsemble(const EnsembleResult &e) noexcept {
  DecisionReason r{};
  r.kind = ReasonKind::Ensemble;
  r.has = e.has;
  r.action = e.action;
  r.runner_up = e.runner_up;
  r.score = e.weight;
  r.runner_score = e.runner_weight;
  r.margin = e.margin;
  r.why = e.reason;
  const uint32_t nf = e.voters < kMaxReasonFactors ? e.voters
                                                   : kMaxReasonFactors;
  r.factor_count = nf;
  for (uint32_t i = 0u; i < nf; ++i) {
    r.factors[i].name = e.voter_ids[i];
    r.factors[i].weight = e.voter_weights[i];
    r.factors[i].contribution =
        e.voter_actions[i] == e.action ? e.voter_weights[i] : 0.0f;
  }
  const uint32_t no = e.action_count < kMaxReasonOptions
                          ? e.action_count
                          : kMaxReasonOptions;
  r.option_count = no;
  for (uint32_t i = 0u; i < no; ++i) {
    r.options[i].action = e.action_ids[i];
    r.options[i].score = e.action_weights[i];
    r.options[i].deficit = e.weight - e.action_weights[i];
    r.options[i].selected = e.action_ids[i] == e.action;
  }
  return r;
}

// ==================== Разбор после события (I-29) ====================

// What: альтернативная ветка разбора после события (I-29): id автора и
// план действий в ветви мира W.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct BranchAlternative {
  uint64_t id = 0u;
  sim::Plan plan{};
};

// What: оценка одной ветви разбора (I-29).
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct BranchValue {
  uint64_t id = 0u;
  bool has = false;
  sim::Outcome outcome{};
};

// What: короткий отчёт контрфактического разбора (I-29): что было выбрано,
// что дали альтернативы в ветвях W и была ли лучшая из них.
// Low-level: plain data, ни во что не lowers.
// Cost: нет.
// Thread: any.
struct AfterEventReview {
  uint64_t event = 0u;
  uint64_t chosen_id = 0u;
  BranchValue chosen{};
  uint32_t count = 0u;
  BranchValue alternatives[kMaxReviewAlternatives]{};
  bool has_better = false;
  uint64_t best_id = 0u;
  float gain_mean = 0.0f;
  float gain_chance = 0.0f;
};

// What: контрфактический разбор после события (I-29): прогоняет выбранный
// план и альтернативы в форках ветви мира (W) с теми же моделью врага,
// горизонтом и оценкой; возвращает короткий отчёт для автора и подсказки.
// Low-level: Fork/SetFidelity/ApplyPlan/ApplyEnemyBehavior/Advance/
// ScoreCard::Evaluate, вербов нет.
// Cost: O((1 + альтернатив) × прогонов × (строки + strikes)), без аллокаций.
// Thread: owning thread ветви.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O((1 + альтернатив) × прогонов × (строки + strikes)), без аллокаций.
// Source: —
// Since: —
inline AfterEventReview ReviewAfterEvent(
    const sim::World &base, const sim::Plan &chosen, uint64_t chosen_id,
    const BranchAlternative *alts, uint32_t nalts,
    const sim::SearchConfig &cfg, const sim::SearchParams &params,
    uint64_t event = 0u) noexcept {
  AfterEventReview r{};
  r.event = event;
  r.chosen_id = chosen_id;
  r.chosen.id = chosen_id;
  const uint32_t own_count_raw =
      params.own_count > 0u && params.own != nullptr ? params.own_count
                                                     : cfg.ctx.own_count;
  const uint32_t own_count =
      own_count_raw < sim::kMaxOwnUnits ? own_count_raw : sim::kMaxOwnUnits;
  const uint32_t *own = params.own_count > 0u && params.own != nullptr
                            ? params.own
                            : cfg.ctx.own;
  uint32_t runs = 1u;
  if (cfg.enemy.policy == sim::EnemyPolicy::Sampled && cfg.enemy.samples > 1u)
    runs = cfg.enemy.samples < 64u ? cfg.enemy.samples : 64u;
  auto eval = [&](const sim::Plan &plan, BranchValue &out) {
    float sum = 0.0f;
    float worst = 0.0f;
    uint32_t hits = 0u;
    uint32_t unk = 0u;
    for (uint32_t s = 0u; s < runs; ++s) {
      sim::World b = base.Fork();
      b.SetFidelity(cfg.refine_fidelity);
      (void)sim::ApplyPlan(b, plan);
      if (own != nullptr && own_count > 0u) {
        sim::ApplyEnemyBehavior(b, own, own_count, params.own_team, cfg.enemy,
                                cfg.seed + s);
      }
      b.Advance(cfg.horizon);
      const float v = cfg.scores.Evaluate(b, cfg.ctx);
      sum += v;
      if (s == 0u || v < worst)
        worst = v;
      if (cfg.goal != nullptr && cfg.goal(b, cfg.ctx))
        ++hits;
      if (b.HasUnknown())
        ++unk;
    }
    out.has = true;
    out.outcome.mean = runs > 0u ? sum / static_cast<float>(runs) : 0.0f;
    out.outcome.worst = worst;
    out.outcome.chance = runs > 0u ? static_cast<float>(hits) /
                                         static_cast<float>(runs)
                                   : 0.0f;
    out.outcome.unknown_share =
        runs > 0u ? static_cast<float>(unk) / static_cast<float>(runs) : 0.0f;
    out.outcome.samples = runs;
  };
  eval(chosen, r.chosen);
  if (alts != nullptr) {
    const uint32_t n = nalts < kMaxReviewAlternatives ? nalts
                                                      : kMaxReviewAlternatives;
    for (uint32_t i = 0u; i < n; ++i) {
      r.alternatives[i].id = alts[i].id;
      eval(alts[i].plan, r.alternatives[i]);
    }
    r.count = n;
  }
  bool found = false;
  uint32_t best_i = 0u;
  for (uint32_t i = 0u; i < r.count; ++i) {
    if (!r.alternatives[i].has)
      continue;
    if (!found || r.alternatives[i].outcome.mean >
                      r.alternatives[best_i].outcome.mean) {
      found = true;
      best_i = i;
    }
  }
  if (found && r.alternatives[best_i].outcome.mean > r.chosen.outcome.mean) {
    r.has_better = true;
    r.best_id = r.alternatives[best_i].id;
    r.gain_mean = r.alternatives[best_i].outcome.mean - r.chosen.outcome.mean;
    r.gain_chance = r.alternatives[best_i].outcome.chance -
                    r.chosen.outcome.chance;
  }
  return r;
}

static_assert(std::is_trivially_copyable_v<DecisionReason>,
              "ai_review::DecisionReason must stay trivially copyable");
static_assert(std::is_trivially_copyable_v<ReplayWindow>,
              "ai_review::ReplayWindow must stay trivially copyable");
static_assert(std::is_trivially_copyable_v<ReplayLog>,
              "ai_review::ReplayLog must stay trivially copyable");
static_assert(std::is_trivially_copyable_v<EnsembleResult>,
              "ai_review::EnsembleResult must stay trivially copyable");
static_assert(std::is_trivially_copyable_v<AfterEventReview>,
              "ai_review::AfterEventReview must stay trivially copyable");

} // namespace dota::ai
