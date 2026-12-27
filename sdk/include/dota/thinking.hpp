#pragma once

// SAM-235 [plan v3 I-09, I-10, I-18, I-19, I-20; В6-7]: anytime-мышление.
// I-19: Thinking — задача размышления с лучшим ответом в любой момент:
// кандидаты оцениваются инкрементально (Step), Best валиден после первого
// узла; прерывание/продолжение — пауза между Step, итог детерминирован
// (максимум, равенство — первому). Приоритет — тег Layer (Strategy/Background,
// I-02: фон никогда не блокирует стратегию, планирование — у вызывателя).
// I-18: Evaluator — подключаемая функция автора float(action, x, ctx) +
// Mix (взвешенная смесь до 4 оценщиков, аналог ScoreCard для скаляров).
// I-09: риск — CautiousScore (mean - λ·(mean - worst)) + ChooseCautious
// с жёстким Require по worst; пусто — Pick с причиной (как decide::Choose).
// I-10: CheckRobust — детерминированная (seed) проверка устойчивости
// победителя к шуму входов ±eps; stable + margin для гейта значимости.
// I-20: ChooseMethod — чистая детерминированная функция выбора метода
// по оставшемуся времени и зазору (зазор большой или времени нет — Fast;
// зазор мал и время есть — Deep).
//
// Zero-Hardcode, Dual-Backend, COFF-чистота (AGENTS.md §2-3): только plain
// data и fn::Rng, без исключений/RTTI/STL-контейнеров, без статики, всё
// noexcept. Макросов нет (AGENTS.md §5). Все сущности ниже — с 4-полевым
// doc-блоком (гейт tools/api_docs.py).
//
// shortcut: устойчивость шумит по входному признаку x, а не по скору:
// победитель держится, только если margin переживает eps; коррелированный
// шум и зашумление структуры кандидатов (а не значений) — вне модели.
// shortcut: Thinking — один шаг receding horizon (оценка здесь и сейчас),
// переноса статистики между тиками как в MCTS нет: новый тик — Reset +
// свежие базы; инкумбент прошлого тика вызыватель кладёт первым Push.

#include "fn/rand.hpp"

#include <cstdint>
#include <type_traits>

namespace dota::think {

// What: приоритет задачи размышления (I-02): стратегия считается в тике,
// What: фон — на свободных воркерах и никогда не блокирует стратегию.
// Low-level: тег, ни во что не lowers (планирование — у вызывателя).
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class Layer : uint8_t { Strategy = 0, Background = 1 };

// What: метод размышления, выбранный мета-рассуждением (I-20).
// Low-level: тег, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
enum class Method : uint8_t { Fast = 0, Balanced = 1, Deep = 2 };

// What: максимум кандидатов одной задачи размышления.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxThink = 32u;

// What: максимум слагаемых смеси оценщиков.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxMix = 4u;

// What: максимум проб проверки устойчивости (ограничение времени).
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint32_t kMaxProbes = 64u;

// What: причина пустого риск-выбора: кандидатов не было вообще.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint64_t kReasonEmpty = 1u;

// What: причина пустого риск-выбора: все кандидаты отрезаны Require.
// Low-level: константа, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline constexpr uint64_t kReasonBlocked = 2u;

// What: пороги мета-выбора (I-20, AGENTS.md §2: механика — только через
// What: именованную структуру, не литералы в коде).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct MetaCfg {
  float fast_ms = 10.0f;
  float deep_ms = 100.0f;
  float clear_gap = 0.25f;
};

// What: выбор метода по оставшемуся времени и зазору (I-20): срочно или
// What: времени не больше fast_ms — Fast; зазор не меньше clear_gap (уже
// What: ясно) — Fast; времени не меньше deep_ms и зазор мал — Deep;
// What: иначе — Balanced. Чистая детерминированная функция.
// Low-level: сравнения float, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
inline Method ChooseMethod(float time_left_ms, float gap, bool urgent,
                           MetaCfg cfg = MetaCfg{}) noexcept {
  if (urgent)
    return Method::Fast;
  if (!(time_left_ms > cfg.fast_ms))
    return Method::Fast;
  if (gap >= cfg.clear_gap)
    return Method::Fast;
  if (time_left_ms >= cfg.deep_ms)
    return Method::Deep;
  return Method::Balanced;
}

// What: подключаемая оценка кандидата автором (I-18): число, выше — лучше;
// What: x — входной признак (шум устойчивости применяется к нему).
// Low-level: прямой вызов указателя, вербов нет.
// Cost: вызов, без аллокаций и локов.
// Thread: owning thread задачи.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — вызов, без аллокаций и локов.
// Source: —
// Since: —
using EvalFn = float (*)(uint64_t action, float x, void *ctx) noexcept;

// What: один оценщик: функция автора + её контекст.
// What: Пустой (fn == nullptr) оценивает в 0. Тривиально копируем.
// Low-level: plain data + прямой вызов, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Evaluator {
  EvalFn fn = nullptr;
  void *ctx = nullptr;
  // What: оценить кандидата (пустой — 0).
  // Low-level: прямой вызов fn, вербов нет.
  // Cost: вызов, без аллокаций и локов.
  // Thread: owning thread задачи.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — вызов, без аллокаций и локов.
  // Source: —
  // Since: —
  float Evaluate(uint64_t action, float x) const noexcept {
    return fn != nullptr ? fn(action, x, ctx) : 0.0f;
  }
};

// What: слагаемое смеси оценщиков (I-18): функция, её контекст и вес.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct MixTerm {
  EvalFn fn = nullptr;
  void *ctx = nullptr;
  float weight = 0.0f;
};

// What: взвешенная смесь подключаемых оценщиков (I-18, аналог ScoreCard
// What: для скалярных кандидатов): сумма fn(action, x)·weight, пустые fn
// What: пропускаются. Тривиально копируема, без vtable.
// Low-level: plain data + прямые вызовы, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Mix {
  MixTerm terms[kMaxMix]{};
  // What: добавить слагаемое (false — смесь полна).
  // Low-level: запись в массив, вербов нет.
  // Cost: O(1), без аллокаций и локов.
  // Thread: owning thread задачи.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций и локов.
  // Source: —
  // Since: —
  bool Push(EvalFn fn, void *ctx, float weight) noexcept {
    if (count_ >= kMaxMix)
      return false;
    if (fn == nullptr)
      return false;
    terms[count_] = MixTerm{fn, ctx, weight};
    ++count_;
    return true;
  }
  // What: число слагаемых в смеси.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: нет.
  // Thread: любая.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Size() const noexcept {
    return count_ < kMaxMix ? count_ : kMaxMix;
  }
  // What: взвешенная сумма слагаемых (пустые fn пропущены при Push).
  // Low-level: цикл по слагаемым, вербов нет.
  // Cost: O(слагаемых), без аллокаций и локов.
  // Thread: owning thread задачи.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(слагаемых), без аллокаций и локов.
  // Source: —
  // Since: —
  float Evaluate(uint64_t action, float x) const noexcept {
    float sum = 0.0f;
    const uint32_t n = Size();
    for (uint32_t k = 0; k < n; ++k)
      sum += terms[k].fn(action, x, terms[k].ctx) * terms[k].weight;
    return sum;
  }

private:
  uint32_t count_ = 0u;
};

// What: кандидат задачи размышления: id автора и входной признак.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct ThinkItem {
  uint64_t action = 0u;
  float base = 0.0f;
};

// What: лучший ответ в текущий момент (I-19): валиден после первого узла.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct Best {
  bool has = false;
  uint64_t action = 0u;
  float value = 0.0f;
  float gap = 0.0f;
  float confidence = 0.0f;
};

// What: задача размышления (I-19): фиксированная таблица кандидатов,
// What: инкрементальная оценка через Step; Best — лучший в любой момент.
// What: Тривиально копируема, без vtable; живёт в поле плагина.
// Low-level: plain data + прямые вызовы оценщика, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: owning thread (шаги — по одному за раз, без воркеров).
struct Thinking {
  ThinkItem items[kMaxThink]{};
  Layer layer = Layer::Strategy;

  // What: добавить кандидата (false — таблица полна).
  // Low-level: запись в массив, вербов нет.
  // Cost: O(1), без аллокаций и локов.
  // Thread: owning thread задачи.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций и локов.
  // Source: —
  // Since: —
  bool Push(uint64_t action, float base) noexcept {
    if (count_ >= kMaxThink)
      return false;
    items[count_] = ThinkItem{action, base};
    ++count_;
    return true;
  }
  // What: число кандидатов в таблице.
  // Low-level: чтение счётчика, вербов нет.
  // Cost: нет.
  // Thread: любая.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Size() const noexcept {
    return count_ < kMaxThink ? count_ : kMaxThink;
  }
  // What: оценить до budget неоценённых кандидатов (I-19): каждый узел —
  // What: один вызов оценщика; best/second обновляются строгим максимумом
  // What: (равенство — первому), поэтому порядок и размер шагов на итог
  // What: не влияют. Итог — true, если остался фронт работ.
  // Low-level: Evaluator::Evaluate + сравнения, вербов нет.
  // Cost: O(budget) вызовов оценщика, без аллокаций и локов.
  // Thread: owning thread задачи.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(budget) вызовов оценщика, без аллокаций и локов.
  // Source: —
  // Since: —
  bool Step(Evaluator ev, uint32_t budget) noexcept {
    uint32_t left = budget;
    const uint32_t n = Size();
    while (left > 0u && cursor_ < n) {
      const ThinkItem &it = items[cursor_];
      const float value = ev.Evaluate(it.action, it.base);
      if (!has_) {
        has_ = true;
        best_action_ = it.action;
        best_value_ = value;
      } else if (value > best_value_) {
        second_value_ = best_value_;
        best_action_ = it.action;
        best_value_ = value;
      } else if (done_ == 1u) {
        second_value_ = value;
      } else if (value > second_value_) {
        second_value_ = value;
      }
      ++done_;
      ++cursor_;
      --left;
    }
    return cursor_ < n;
  }
  // What: лучший ответ прямо сейчас (I-19): валиден после первого узла,
  // What: gap — отрыв от второго, confidence — относительный отрыв
  // What: gap / (|best| + 1e-6) с зажимом в [0, 1].
  // Low-level: чтение полей + арифметика, вербов нет.
  // Cost: копия Best (~24 Б), без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — копия Best (~24 Б), без аллокаций и локов.
  // Source: —
  // Since: —
  Best Current() const noexcept {
    Best b{};
    b.has = has_;
    b.action = best_action_;
    b.value = best_value_;
    if (has_ && done_ >= 2u) {
      b.gap = best_value_ - second_value_;
      const float denom =
          (best_value_ < 0.0f ? -best_value_ : best_value_) + 1.0e-6f;
      const float rel = b.gap / denom;
      b.confidence = rel <= 0.0f ? 0.0f : (rel < 1.0f ? rel : 1.0f);
    }
    return b;
  }
  // What: сбросить оценки, оставив кандидатов (новый тик — свежие базы
  // What: поверх тех же Push; инкумбент прошлого тика вызыватель кладёт
  // What: первым Push до Step).
  // Low-level: сброс счётчиков, вербов нет.
  // Cost: нет.
  // Thread: owning thread задачи.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  void Reset() noexcept {
    cursor_ = 0u;
    done_ = 0u;
    has_ = false;
    best_action_ = 0u;
    best_value_ = 0.0f;
    second_value_ = 0.0f;
  }
  // What: очистить таблицу кандидатов и оценки целиком.
  // Low-level: сброс счётчиков, вербов нет.
  // Cost: нет.
  // Thread: owning thread задачи.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  void Clear() noexcept {
    count_ = 0u;
    Reset();
  }

private:
  uint32_t count_ = 0u;
  uint32_t cursor_ = 0u;
  uint32_t done_ = 0u;
  bool has_ = false;
  uint64_t best_action_ = 0u;
  float best_value_ = 0.0f;
  float second_value_ = 0.0f;
};

// What: осторожная оценка варианта (I-09: MeanVariance с λ): среднее минус
// What: штраф за разброс (mean - worst); λ < 0 считается за 0.
// Low-level: арифметика, вербов нет.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль; без аллокаций и локов.
// Source: —
// Since: —
inline float CautiousScore(float mean, float worst, float lambda) noexcept {
  const float l = lambda >= 0.0f ? lambda : 0.0f;
  return mean - l * (mean - worst);
}

// What: настройка риск-выбора (I-09): порог-Require по среднему и по
// What: худшему исходу, вес штрафа за разброс.
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct RiskCfg {
  float min_mean = 0.0f;
  float min_worst = 0.0f;
  float lambda = 1.0f;
};

// What: вариант риск-выбора: среднее и худший исход (один масштаб).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct RiskItem {
  uint64_t action = 0u;
  float mean = 0.0f;
  float worst = 0.0f;
};

// What: итог риск-выбора: вариант и его осторожная оценка либо пусто
// What: с причиной (как decide::Pick: слой решает, что делать дальше).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct RiskPick {
  bool has = false;
  uint64_t action = 0u;
  float score = 0.0f;
  uint64_t reason = 0u;
};

// What: выбор с учётом риска (I-09): отсев ниже min_mean/min_worst
// What: (Require — нарушитель не выбирается никогда), максимум осторожной
// What: оценки, равенство — первому; пусто — причина Empty/Blocked.
// Low-level: два линейных прохода по массиву автора, вербов нет.
// Cost: O(N) без аллокаций и локов.
// Thread: стадия решения своего тика.
// Unit: —
// Thread level: Any
// Phase: стадия решения своего тика.
// Price: Cheap — O(N) без аллокаций и локов.
// Source: —
// Since: —
inline RiskPick ChooseCautious(const RiskItem *first, const RiskItem *last,
                               RiskCfg cfg) noexcept {
  if (first == nullptr || first == last)
    return RiskPick{false, 0u, 0.0f, kReasonEmpty};
  bool found = false;
  RiskPick best{false, 0u, 0.0f, 0u};
  for (const RiskItem *it = first; it != last; ++it) {
    if (it->mean < cfg.min_mean || it->worst < cfg.min_worst)
      continue;
    const float s = CautiousScore(it->mean, it->worst, cfg.lambda);
    if (!found || s > best.score) {
      found = true;
      best.has = true;
      best.action = it->action;
      best.score = s;
      best.reason = 0u;
    }
  }
  if (!found)
    return RiskPick{false, 0u, 0.0f, kReasonBlocked};
  return best;
}

// What: итог проверки устойчивости (I-10): stable — победитель держится
// What: при шуме входов, margin — зазор best-second без шума, winner —
// What: действие победителя (0 — оценивать было нечего).
// Low-level: plain data, ни во что не lowers.
// Cost: ноль; без аллокаций и локов.
// Thread: any.
struct RobustReport {
  bool stable = false;
  float margin = 0.0f;
  uint64_t winner = 0u;
};

// What: проверка устойчивости решения к шуму входов (I-10): probes прогонов
// What: с равномерным шумом ±eps поверх base каждого кандидата (сид
// What: детерминирован: seed + номер пробы); stable — победитель без шума
// What: побеждает во всех пробах. Пустая задача — stable=false.
// Low-level: fn::Rng + Evaluator::Evaluate, вербов нет.
// Cost: O(probes x кандидатов) вызовов оценщика, без аллокаций и локов.
// Thread: owning thread задачи.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(probes x кандидатов) вызовов оценщика, без аллокаций и локов.
// Source: —
// Since: —
inline RobustReport CheckRobust(const Thinking &t, Evaluator ev, float eps,
                               uint64_t seed, uint32_t probes) noexcept {
  const Best cur = t.Current();
  RobustReport rep{};
  rep.margin = cur.gap;
  if (!cur.has)
    return rep;
  rep.winner = cur.action;
  if (probes > kMaxProbes)
    probes = kMaxProbes;
  const uint32_t n = t.Size();
  const float e = eps >= 0.0f ? eps : 0.0f;
  for (uint32_t p = 0; p < probes; ++p) {
    fn::Rng rng(seed + static_cast<uint64_t>(p));
    bool has = false;
    uint64_t win = 0u;
    float win_v = 0.0f;
    for (uint32_t i = 0; i < n; ++i) {
      const float noisy = t.items[i].base + rng.NextFloat(-e, e);
      const float v = ev.Evaluate(t.items[i].action, noisy);
      if (!has || v > win_v) {
        has = true;
        win = t.items[i].action;
        win_v = v;
      }
    }
    if (!has || win != cur.action)
      return rep;
  }
  rep.stable = true;
  return rep;
}

} // namespace dota::think

static_assert(std::is_trivially_copyable_v<dota::think::Evaluator>,
              "think::Evaluator must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::think::Mix>,
              "think::Mix must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::think::Thinking>,
              "think::Thinking must stay trivially copyable (AGENTS.md p.4)");
static_assert(std::is_trivially_copyable_v<dota::think::RiskCfg>,
              "think::RiskCfg must stay trivially copyable (AGENTS.md p.4)");
