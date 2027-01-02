#pragma once

// fn::stats — распределения и онлайн-статистика (SAM-185, план v3 F-13).
//
// Опора научных методов из разделов I и W: явный fn::Rng, fork("branch") для
// независимых веток мира, сохранение состояния в replay. Всё constexpr +
// noexcept, без <random>/<cmath>: нормальное через Бокса–Мюллера на
// fn::Cos/fn::Log, гамма/Пуассон/экспонента на fn::Exp/fn::Log.
// У Beta/Gamma только Sample/Mean/Var (+Update у Beta): Pdf/Cdf им нужен
// lgamma — не тянем («где это имеет смысл»). Категориальное — метод алиасов
// с таблицами до kMaxClasses классов (стек, без кучи).

#include "fn/math.hpp"
#include "fn/option.hpp"
#include "fn/rand.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>

namespace fn::stats {

namespace detail_stats {
// Ошибка erf по Абрамовицу–Стигану 7.1.26, |err| <= 1.5e-7.
constexpr float Erf(float x) noexcept {
  if (!(x == x))
    return detail_math::QuietNaN();
  if (x == std::bit_cast<float>(0x7F800000u))
    return 1.0f;
  if (x == std::bit_cast<float>(0xFF800000u))
    return -1.0f;
  const float ax = x < 0.0f ? -x : x;
  const float t = 1.0f / (1.0f + 0.3275911f * ax);
  const float y =
      1.0f -
      (((((1.061405429f * t - 1.453152027f) * t) + 1.421413741f) * t -
        0.284496736f) *
           t +
       0.254829592f) *
          t * Exp(-ax * ax);
  return x < 0.0f ? -y : y;
}
} // namespace detail_stats

// Равномерное [lo, hi): сэмпл, плотность и функция распределения.
struct Uniform {
  float lo = 0.0f;
  float hi = 1.0f;

  constexpr Uniform() noexcept = default;
  constexpr Uniform(float lo_, float hi_) noexcept : lo(lo_), hi(hi_) {}

  // What: выборка из [lo, hi).
  // Low-level: Rng::NextFloat, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему).
  float Sample(Rng &rng) const noexcept { return rng.NextFloat(lo, hi); }
  // What: плотность (0 вне [lo, hi), вырожденный интервал даёт 0).
  // Low-level: одна ветвь + деление, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Pdf(float x) const noexcept {
    if (!(hi > lo))
      return 0.0f;
    return (x >= lo && x < hi) ? 1.0f / (hi - lo) : 0.0f;
  }
  // What: P(X <= x): 0/линейный рост/1 (вырожденный интервал — ступенька).
  // Low-level: ветви + деление, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Cdf(float x) const noexcept {
    if (!(hi > lo))
      return x < lo ? 0.0f : 1.0f;
    if (x <= lo)
      return 0.0f;
    if (x >= hi)
      return 1.0f;
    return (x - lo) / (hi - lo);
  }
};

// Нормальное N(mean, sigma): сэмпл Бокса–Мюллера, Pdf, Cdf через erf.
// Вырожденное (sigma <= 0): Sample даёт mean, Cdf — ступенька, Pdf — 0.
struct Normal {
  float mean = 0.0f;
  float sigma = 1.0f;

  constexpr Normal() noexcept = default;
  constexpr Normal(float mean_, float sigma_) noexcept
      : mean(mean_), sigma(sigma_) {}

  // What: выборка (Бокс–Мюллер: два равномерных на одну нормальную).
  // Low-level: fn::Log/fn::Cos/fn::Sqrt над Rng::NextFloat01.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему).
  float Sample(Rng &rng) const noexcept {
    if (!(sigma > 0.0f))
      return mean;
    const float u1 = 1.0f - rng.NextFloat01(); // (0, 1]
    const float u2 = rng.NextFloat01();        // [0, 1)
    const float z =
        Sqrt(-2.0f * Log(u1)) * Cos(kTau * u2);
    return mean + sigma * z;
  }
  // What: плотность нормального закона (вырожденный — 0).
  // Low-level: fn::Exp от квадрата отклонения, без <cmath>.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Pdf(float x) const noexcept {
    if (!(sigma > 0.0f))
      return 0.0f;
    const float z = (x - mean) / sigma;
    return Exp(-0.5f * z * z) / (sigma * 2.50662827463f);
  }
  // What: P(X <= x) через erf (вырожденный — ступенька в mean).
  // Low-level: detail_stats::Erf от нормированного отклонения.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Cdf(float x) const noexcept {
    if (!(sigma > 0.0f))
      return x < mean ? 0.0f : 1.0f;
    return 0.5f *
           (1.0f + detail_stats::Erf((x - mean) / (sigma * 1.41421356237f)));
  }
};

// Бернулли(p): успех с вероятностью p.
struct Bernoulli {
  float p = 0.5f;

  constexpr Bernoulli() noexcept = default;
  constexpr explicit Bernoulli(float p_) noexcept : p(p_) {}

  // What: успех с вероятностью p (p вне [0,1] зажимается краями).
  // Low-level: сравнение Rng::NextFloat01 с p, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему).
  bool Sample(Rng &rng) const noexcept {
    if (!(p > 0.0f))
      return false;
    if (!(p < 1.0f))
      return true;
    return rng.NextFloat01() < p;
  }
  // What: P(X == k) для k в {0, 1}.
  // Low-level: выбор ветви по k, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Pmf(bool k) const noexcept {
    const float c = p < 0.0f ? 0.0f : (p > 1.0f ? 1.0f : p);
    return k ? c : 1.0f - c;
  }
};

// Категориальное (метод алиасов Уокера–Воуза): частая выборка за O(1).
// Таблицы живут в вызывающем (до kMaxClasses классов), сборка — Vose.
struct Categorical {
  static constexpr size_t kMaxClasses = 32;

  // What: сборка alias-таблиц Воуза (false: n == 0, n > 32, разные размеры,
  // отрицательный вес или нулевая сумма; prob/alias при false не трогает).
  // Low-level: малые/большие стопки на стеке [32], один проход, без кучи.
  // Cost: без аллокаций; O(n) времени, ~160 байт стека.
  // Thread: any (таблицы принадлежат вызывающему).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; O(n) времени, ~160 байт стека.
  // Source: —
  // Since: —
  static bool Build(std::span<const float> weights, std::span<float> prob,
                    std::span<uint32_t> alias) noexcept {
    const size_t n = weights.size();
    if (n == 0 || n > kMaxClasses || prob.size() < n || alias.size() < n)
      return false;
    float sum = 0.0f;
    for (size_t i = 0; i < n; ++i) {
      if (!(weights[i] >= 0.0f))
        return false;
      sum += weights[i];
    }
    if (!(sum > 0.0f))
      return false;
    float scaled[kMaxClasses]{};
    for (size_t i = 0; i < n; ++i)
      scaled[i] = weights[i] * static_cast<float>(n) / sum;
    uint32_t small[kMaxClasses]{};
    uint32_t large[kMaxClasses]{};
    size_t ns = 0, nl = 0;
    for (size_t i = 0; i < n; ++i) {
      if (scaled[i] < 1.0f)
        small[ns++] = static_cast<uint32_t>(i);
      else
        large[nl++] = static_cast<uint32_t>(i);
    }
    for (size_t i = 0; i < n; ++i)
      alias[i] = static_cast<uint32_t>(i); // нетронутые столбцы: prob решит
    while (ns > 0 && nl > 0) {
      const uint32_t s = small[--ns];
      const uint32_t l = large[--nl];
      prob[s] = scaled[s];
      alias[s] = l;
      scaled[l] = scaled[l] + scaled[s] - 1.0f;
      if (scaled[l] < 1.0f)
        small[ns++] = l;
      else
        large[nl++] = l;
    }
    while (ns > 0) {
      prob[small[--ns]] = 1.0f;
    }
    while (nl > 0) {
      prob[large[--nl]] = 1.0f;
    }
    return true;
  }
  // What: класс за O(1): столбец от RangeN, бросок внутри столбца.
  // Low-level: Rng::RangeN + Rng::NextFloat01 + выбор, без кучи.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор и таблицы принадлежат вызывающему).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  static uint32_t Sample(Rng &rng, std::span<const float> prob,
                         std::span<const uint32_t> alias) noexcept {
    const size_t n = prob.size() < alias.size() ? prob.size() : alias.size();
    if (n == 0)
      return 0;
    const size_t i = rng.RangeN(n);
    return rng.NextFloat01() < prob[i] ? static_cast<uint32_t>(i) : alias[i];
  }
};

// Бета(a, b) на [0, 1]: сэмпл через две гаммы; среднее/дисперсия/обновление.
struct Beta {
  float alpha = 1.0f;
  float beta = 1.0f;

  constexpr Beta() noexcept = default;
  constexpr Beta(float a_, float b_) noexcept : alpha(a_), beta(b_) {}

  // What: среднее a/(a+b) (неположительные параметры дают 0.5).
  // Low-level: деление с защитой знаменателя, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  constexpr float Mean() const noexcept {
    if (!(alpha > 0.0f) || !(beta > 0.0f))
      return 0.5f;
    return alpha / (alpha + beta);
  }
  // What: дисперсия ab/((a+b)^2*(a+b+1)) (неположительные дают 0).
  // Low-level: сложение/умножение/деление с защитой, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Var() const noexcept {
    if (!(alpha > 0.0f) || !(beta > 0.0f))
      return 0.0f;
    const float s = alpha + beta;
    return alpha * beta / (s * s * (s + 1.0f));
  }
  // What: сэмпл x/(x+y) из двух гамма-величин.
  // Low-level: GammaSample дважды (см. ниже), без кучи.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  float Sample(Rng &rng) const noexcept;
  // What: байесовское обновление: успех растит alpha, провал — beta.
  // Low-level: инкремент счётчика, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr void Update(bool success) noexcept {
    if (success)
      alpha += 1.0f;
    else
      beta += 1.0f;
  }
};

// Гамма(shape, rate): сэмпл Марсальи–Цана (shape >= 1) с добором при < 1.
struct Gamma {
  float shape = 1.0f;
  float rate = 1.0f;

  constexpr Gamma() noexcept = default;
  constexpr Gamma(float shape_, float rate_) noexcept
      : shape(shape_), rate(rate_) {}

  // What: среднее shape/rate (неположительные параметры дают 0).
  // Low-level: деление с защитой знаменателя, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  constexpr float Mean() const noexcept {
    if (!(shape > 0.0f) || !(rate > 0.0f))
      return 0.0f;
    return shape / rate;
  }
  // What: дисперсия shape/rate^2 (неположительные параметры дают 0).
  // Low-level: деление с защитой знаменателя, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Var() const noexcept {
    if (!(shape > 0.0f) || !(rate > 0.0f))
      return 0.0f;
    return shape / (rate * rate);
  }
  // What: сэмпл (добор через Gamma(shape+1)*U^(1/shape) при shape < 1).
  // Low-level: нормальные пробы + fn::Log/fn::Exp, без кучи.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  float Sample(Rng &rng) const noexcept;
};

// Пуассон(lambda): счётчик событий (Кнут при lambda < 30, иначе нормальная
// аппроксимация с округлением — документировано приближение).
struct Poisson {
  float lambda = 1.0f;

  constexpr Poisson() noexcept = default;
  constexpr explicit Poisson(float lambda_) noexcept : lambda(lambda_) {}

  // What: сэмпл числа событий (lambda <= 0 всегда даёт 0).
  // Low-level: цикл Кнута на fn::Exp(-lambda); при lambda >= 30 —
  // округлённый Normal(lambda, sqrt(lambda)).
  // Cost: без аллокаций; O(lambda) при малых, O(1) при больших.
  // Thread: any (генератор принадлежит вызывающему).
  float Sample(Rng &rng) const noexcept {
    if (!(lambda > 0.0f))
      return 0.0f;
    if (lambda >= 30.0f) {
      const float z = Normal{lambda, Sqrt(lambda)}.Sample(rng);
      const float r = z + 0.5f;
      if (r <= 0.0f)
        return 0.0f;
      if (r >= 2000000000.0f)
        return r; // за пределами int: возвращаем как есть
      return static_cast<float>(static_cast<int>(r)); // floor(r), r >= 0
    }
    const float l = Exp(-lambda);
    float p = 1.0f;
    uint32_t k = 0;
    do {
      ++k;
      p *= 1.0f - rng.NextFloat01(); // (0, 1]
    } while (p > l && k < 1000000u);
    return static_cast<float>(k - 1u);
  }
  // What: P(X == k) = lambda^k e^-lambda / k! (k > 170 даёт 0: переполнение).
  // Low-level: цикл умножения/деления, без факториала и <cmath>.
  // Cost: без аллокаций; O(k).
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; O(k).
  // Source: —
  // Since: —
  constexpr float Pmf(uint32_t k) const noexcept {
    if (!(lambda > 0.0f))
      return k == 0 ? 1.0f : 0.0f;
    if (k > 170u)
      return 0.0f;
    float p = Exp(-lambda);
    for (uint32_t i = 1; i <= k; ++i)
      p *= lambda / static_cast<float>(i);
    return p;
  }
  // What: P(X <= k) суммой Pmf (k > 170 обрезается на 170).
  // Low-level: накопление Pmf(0..k), без кучи.
  // Cost: без аллокаций; O(k).
  // Thread: any (вызывающий ограничивает k разумным).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; O(k).
  // Source: —
  // Since: —
  constexpr float Cdf(uint32_t k) const noexcept {
    if (!(lambda > 0.0f))
      return 1.0f;
    const uint32_t top = k > 170u ? 170u : k;
    float acc = 0.0f;
    float p = Exp(-lambda);
    acc += p; // i == 0
    for (uint32_t i = 1; i <= top; ++i) {
      p *= lambda / static_cast<float>(i);
      acc += p;
    }
    return acc > 1.0f ? 1.0f : acc;
  }
};

// Экспоненциальное(rate): время до события (инверсия через -ln(U)/rate).
struct Exponential {
  float rate = 1.0f;

  constexpr Exponential() noexcept = default;
  constexpr explicit Exponential(float rate_) noexcept : rate(rate_) {}

  // What: сэмпл -ln(U)/rate (rate <= 0 даёт 0).
  // Low-level: fn::Log от (0, 1], ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any (генератор принадлежит вызывающему).
  float Sample(Rng &rng) const noexcept {
    if (!(rate > 0.0f))
      return 0.0f;
    return -Log(1.0f - rng.NextFloat01()) / rate;
  }
  // What: плотность rate*e^{-rate*x} (x < 0 даёт 0, rate <= 0 даёт 0).
  // Low-level: fn::Exp, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Pdf(float x) const noexcept {
    if (!(rate > 0.0f) || x < 0.0f)
      return 0.0f;
    return rate * Exp(-rate * x);
  }
  // What: P(X <= x) = 1 - e^{-rate*x} (x < 0 даёт 0).
  // Low-level: fn::Exp, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Cdf(float x) const noexcept {
    if (!(rate > 0.0f) || x <= 0.0f)
      return 0.0f;
    return 1.0f - Exp(-rate * x);
  }
};

// What: сэмпл x/(x+y) из двух гамма-величин (см. Beta выше).
// Low-level: два Gamma::Sample + деление, без кучи.
// Cost: без аллокаций; регистры.
// Thread: any (генератор принадлежит вызывающему).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
inline float Beta::Sample(Rng &rng) const noexcept {
  if (!(alpha > 0.0f) || !(beta > 0.0f))
    return 0.5f;
  const float x = Gamma{alpha, 1.0f}.Sample(rng);
  const float y = Gamma{beta, 1.0f}.Sample(rng);
  const float s = x + y;
  return s > 0.0f ? x / s : 0.5f;
}

// What: сэмпл гамма-величины (см. Gamma выше).
// Low-level: Марсалья–Цан при shape >= 1, добор при shape < 1, без кучи.
// Cost: без аллокаций; регистры.
// Thread: any (генератор принадлежит вызывающему).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
inline float Gamma::Sample(Rng &rng) const noexcept {
  if (!(shape > 0.0f) || !(rate > 0.0f))
    return 0.0f;
  if (shape < 1.0f) {
    // Добор: Gamma(a) = Gamma(a+1) * U^(1/a).
    const float g = Gamma{shape + 1.0f, 1.0f}.Sample(rng);
    const float u = 1.0f - rng.NextFloat01(); // (0, 1]
    return g * Exp(Log(u) / shape) / rate;
  }
  // Марсалья–Цан для shape >= 1: нормальные пробы + один точный тест.
  const float d = shape - 1.0f / 3.0f;
  const float c = 1.0f / Sqrt(9.0f * d);
  for (;;) {
    const float x = Normal{}.Sample(rng);
    float v = 1.0f + c * x;
    if (!(v > 0.0f))
      continue; // rejection: v обязано быть положительным
    v = v * v * v;
    const float u = 1.0f - rng.NextFloat01(); // (0, 1]
    const float xs = x * x;
    if (Log(u) < 0.5f * xs + d - d * v + d * Log(v))
      return d * v / rate;
  }
}

// Онлайн среднее/дисперсия/минимум/максимум по Уэлфорду: один проход,
// без хранения выборки. Пустые ряды дают None (fn::Option), а не нули.
struct OnlineStats {
  uint64_t n_ = 0;
  double mean_ = 0.0;
  double m2_ = 0.0;
  float min_ = std::bit_cast<float>(0x7F800000u);  // +inf: первый Push заменит
  float max_ = std::bit_cast<float>(0xFF800000u); // -inf: первый Push заменит

  constexpr OnlineStats() noexcept = default;

  // What: учёт одного наблюдения (среднее/дисперсия по Уэлфорду).
  // Low-level: константное число операций над double, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any (владелец синхронизирует сам); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr void Push(float x) noexcept {
    ++n_;
    const double d = static_cast<double>(x) - mean_;
    mean_ += d / static_cast<double>(n_);
    m2_ += d * (static_cast<double>(x) - mean_);
    if (x < min_)
      min_ = x;
    if (x > max_)
      max_ = x;
  }
  // What: число учтённых наблюдений.
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr uint64_t Count() const noexcept { return n_; }
  // What: среднее (пусто -> None).
  // Low-level: чтение аккумулятора, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Option<float> Mean() const noexcept {
    if (n_ == 0)
      return Option<float>{};
    return Option<float>{static_cast<float>(mean_)};
  }
  // What: выборочная дисперсия (n-1; n < 2 -> None).
  // Low-level: деление аккумулятора, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Option<float> Var() const noexcept {
    if (n_ < 2)
      return Option<float>{};
    return Option<float>{
        static_cast<float>(m2_ / static_cast<double>(n_ - 1u))};
  }
  // What: минимум ряда (пусто -> None).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Option<float> Min() const noexcept {
    if (n_ == 0)
      return Option<float>{};
    return Option<float>{min_};
  }
  // What: максимум ряда (пусто -> None).
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Option<float> Max() const noexcept {
    if (n_ == 0)
      return Option<float>{};
    return Option<float>{max_};
  }
};

// Квантиль потоком по P² (Джейн–Чакраварти): пять маркеров, O(1) памяти.
// До пяти наблюдений — середина в порядке вставки (приближение); пусто — None.
struct P2Quantile {
  float q_ = 0.5f;
  float m_[5]{};
  float pos_[5]{};
  float want_[5]{};
  uint32_t count_ = 0;

  constexpr P2Quantile() noexcept = default;
  constexpr explicit P2Quantile(float q) noexcept
      : q_(q < 0.0f ? 0.0f : (q > 1.0f ? 1.0f : q)) {}

  // What: учёт одного наблюдения (маркеры P² после первых пяти).
  // Low-level: вставки + параболическая/линейная подгонка трёх маркеров.
  // Cost: без аллокаций; регистры.
  // Thread: any (владелец синхронизирует сам); constant-evaluated.
  constexpr void Push(float x) noexcept {
    if (count_ < 5) {
      m_[count_] = x;
      ++count_;
      if (count_ == 5) {
        for (uint32_t i = 1; i < 5; ++i) { // сортировка вставками
          const float key = m_[i];
          uint32_t j = i;
          while (j > 0 && key < m_[j - 1]) {
            m_[j] = m_[j - 1];
            --j;
          }
          m_[j] = key;
        }
        pos_[0] = 1.0f;
        pos_[1] = 2.0f;
        pos_[2] = 3.0f;
        pos_[3] = 4.0f;
        pos_[4] = 5.0f;
        want_[0] = 1.0f;
        want_[1] = 1.0f + 2.0f * q_;
        want_[2] = 1.0f + 4.0f * q_;
        want_[3] = 3.0f + 2.0f * q_;
        want_[4] = 5.0f;
      }
      return;
    }
    ++count_;
    int k = 3;
    if (x < m_[0]) {
      m_[0] = x;
      k = 0;
    } else if (x < m_[1]) {
      k = 0;
    } else if (x < m_[2]) {
      k = 1;
    } else if (x < m_[3]) {
      k = 2;
    } else if (!(x < m_[4])) {
      m_[4] = x;
    }
    for (int i = k + 1; i < 5; ++i)
      pos_[i] += 1.0f;
    want_[1] += q_ / 2.0f;
    want_[2] += q_;
    want_[3] += (1.0f + q_) / 2.0f;
    want_[4] += 1.0f;
    for (int i = 1; i <= 3; ++i) {
      const float d = want_[i] - pos_[i];
      const float di = d >= 0.0f ? 1.0f : -1.0f;
      if ((d >= 1.0f && pos_[i + 1] - pos_[i] > 1.0f) ||
          (d <= -1.0f && pos_[i] - pos_[i - 1] > 1.0f)) {
        const float a = pos_[i] - pos_[i - 1];
        const float b = pos_[i + 1] - pos_[i];
        const float c = pos_[i + 1] - pos_[i - 1];
        const float parab =
            m_[i] + di / c *
                        ((pos_[i] - pos_[i - 1] + di) * (m_[i + 1] - m_[i]) /
                             b +
                         (pos_[i + 1] - pos_[i] - di) * (m_[i] - m_[i - 1]) /
                             a);
        if (parab > m_[i - 1] && parab < m_[i + 1])
          m_[i] = parab;
        else
          m_[i] = m_[i] + di * (m_[i + (di > 0.0f ? 1 : -1)] - m_[i]) /
                              (pos_[i + (di > 0.0f ? 1 : -1)] - pos_[i]);
        pos_[i] += di;
      }
    }
  }
  // What: текущая оценка квантили q (пусто -> None).
  // Low-level: центральный маркер (или середина добра), ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Option<float> Estimate() const noexcept {
    if (count_ == 0)
      return Option<float>{};
    if (count_ < 5)
      return Option<float>{m_[(count_ - 1u) / 2u]};
    return Option<float>{m_[2]};
  }
  // What: число учтённых наблюдений.
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr uint32_t Count() const noexcept { return count_; }
};

// Гистограмма с фиксированными корзинами [lo, hi): выход за края падает
// в крайние корзины (документированный зажим, не потеря).
template <size_t NBins>
struct Histogram {
  static_assert(NBins > 0, "fn::stats::Histogram needs NBins > 0");
  float lo_ = 0.0f;
  float hi_ = 1.0f;
  uint32_t bins_[NBins]{};
  uint32_t total_ = 0;

  constexpr Histogram() noexcept = default;
  constexpr Histogram(float lo, float hi) noexcept : lo_(lo), hi_(hi) {}

  // What: смена диапазона (счётчики сбрасываются).
  // Low-level: запись границ + обнуление массива, ни во что не lowers.
  // Cost: без аллокаций; O(NBins).
  // Thread: any (владелец синхронизирует сам); constant-evaluated.
  constexpr void Reset(float lo, float hi) noexcept {
    lo_ = lo;
    hi_ = hi;
    total_ = 0;
    for (size_t i = 0; i < NBins; ++i)
      bins_[i] = 0;
  }
  // What: учёт наблюдения (вне [lo, hi) — в крайнюю корзину).
  // Low-level: нормировка + зажим индекса, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any (владелец синхронизирует сам); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr void Push(float x) noexcept {
    if (!(hi_ > lo_))
      return;
    const float t = (x - lo_) / (hi_ - lo_);
    size_t i = t <= 0.0f ? 0
               : t >= 1.0f
                   ? NBins - 1
                   : static_cast<size_t>(t * static_cast<float>(NBins));
    if (i >= NBins)
      i = NBins - 1;
    ++bins_[i];
    ++total_;
  }
  // What: счётчик корзины i (i >= NBins даёт 0).
  // Low-level: чтение массива, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr uint32_t Count(size_t i) const noexcept {
    return i < NBins ? bins_[i] : 0;
  }
  // What: всего учтённых наблюдений.
  // Low-level: чтение поля, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr uint32_t Total() const noexcept { return total_; }
  // What: доля корзины i (пусто даёт 0).
  // Low-level: деление на итог с защитой, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Frac(size_t i) const noexcept {
    if (total_ == 0 || i >= NBins)
      return 0.0f;
    return static_cast<float>(bins_[i]) / static_cast<float>(total_);
  }
};

// Доверительный интервал доли [lo, hi].
struct Interval {
  float lo = 0.0f;
  float hi = 1.0f;
};

// What: интервал Уилсона для доли k/n (z = 1.96 ~ 95%; n == 0 даёт [0, 1]).
// Low-level: корень из p(1-p)/n, fn::Sqrt, границы зажаты в [0, 1].
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr Interval WilsonInterval(uint32_t k, uint32_t n,
                                  float z = 1.96f) noexcept {
  if (n == 0)
    return Interval{0.0f, 1.0f};
  if (!(z > 0.0f))
    z = 1.96f;
  float p = static_cast<float>(k) / static_cast<float>(n);
  p = p < 0.0f ? 0.0f : (p > 1.0f ? 1.0f : p);
  const float nn = static_cast<float>(n);
  const float den = 1.0f + z * z / nn;
  const float c = p + z * z / (2.0f * nn);
  const float d =
      z * Sqrt(p * (1.0f - p) / nn + z * z / (4.0f * nn * nn));
  float lo = (c - d) / den;
  float hi = (c + d) / den;
  lo = lo < 0.0f ? 0.0f : (lo > 1.0f ? 1.0f : lo);
  hi = hi < 0.0f ? 0.0f : (hi > 1.0f ? 1.0f : hi);
  return Interval{lo, hi};
}

// What: сглаженная Лапласом доля (k+1)/(n+classes), classes >= 1.
// Low-level: сложение и деление с защитой знаменателя.
// Cost: без аллокаций; регистры.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
constexpr float Laplace(uint32_t k, uint32_t n, uint32_t classes = 2) noexcept {
  const float d = static_cast<float>(n) + static_cast<float>(classes);
  if (!(d > 0.0f))
    return 0.5f;
  return (static_cast<float>(k) + 1.0f) / d;
}

// Бета-биномиальное обновление («вероятность, что враг в лесу, по последним
// наблюдениям»): априорное Beta + счётчики успехов/провалов.
struct BetaBinomial {
  Beta prior{1.0f, 1.0f};
  uint32_t hits_ = 0;  // наблюдаемые успехи (для Wilson, без априора)
  uint32_t total_ = 0; // наблюдаемые испытания

  constexpr BetaBinomial() noexcept = default;
  constexpr BetaBinomial(float a, float b) noexcept : prior(a, b) {}

  // What: учёт наблюдения (успех растит alpha, провал — beta; счётчики
  // Wilson растут только от наблюдений, априор в них не входит).
  // Low-level: делегирует Beta::Update + два инкремента.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  constexpr void Update(bool success) noexcept {
    prior.Update(success);
    hits_ += success ? 1u : 0u;
    ++total_;
  }
  // What: апостериорное среднее alpha/(alpha+beta).
  // Low-level: делегирует Beta::Mean, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr float Mean() const noexcept { return prior.Mean(); }
  // What: интервал Уилсона по наблюдаемым успехам/испытаниям (~95%;
  // без наблюдений даёт [0, 1]).
  // Low-level: WilsonInterval по точным счётчикам, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Interval Wilson() const noexcept {
    return WilsonInterval(hits_, total_);
  }
};

// Экспоненциальное сглаживание одним числом: первый Push задаёт старт,
// дальше value += alpha * (x - value). alpha зажимается в [0, 1].
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
struct Ema {
  float alpha = 0.1f;
  float value = 0.0f;
  uint64_t count = 0;

  constexpr Ema() noexcept = default;
  // What: construct with smoothing factor alpha.
  // Low-level: clamp alpha to [0, 1], no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr explicit Ema(float alpha_) noexcept
      : alpha(alpha_ < 0.0f ? 0.0f : (alpha_ > 1.0f ? 1.0f : alpha_)) {}

  // What: bag one sample and return the updated average.
  // Low-level: first sample starts value, later lerp by alpha.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any (owner synchronizes); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr float Push(float x) noexcept {
    if (count == 0)
      value = x;
    else
      value += alpha * (x - value);
    ++count;
    return value;
  }
  // What: current smoothed value (0 before the first sample).
  // Low-level: field read, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr float Value() const noexcept { return value; }
  // What: number of samples seen; 0 means Value() is unset.
  // Low-level: field read, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr uint64_t Count() const noexcept { return count; }
  // What: forget history; next Push starts fresh.
  // Low-level: zero counters, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any (owner synchronizes); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr void Reset() noexcept {
    value = 0.0f;
    count = 0;
  }
};

// Скользящее окно последних N значений: среднее/дисперсия/мин/макс без кучи.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <size_t N>
struct WindowStats {
  static_assert(N > 0, "WindowStats needs a positive window");
  float buf[N]{};
  size_t head = 0;
  size_t size = 0;
  double sum = 0.0;
  double sum_sq = 0.0;

  constexpr WindowStats() noexcept = default;

  // What: push a sample, evicting the oldest once the window is full.
  // Low-level: ring write plus sum/sum_sq maintenance.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any (owner synchronizes); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr void Push(float x) noexcept {
    if (size == N) {
      const double old = static_cast<double>(buf[head]);
      sum -= old;
      sum_sq -= old * old;
    } else {
      ++size;
    }
    buf[head] = x;
    const double v = static_cast<double>(x);
    sum += v;
    sum_sq += v * v;
    head = (head + 1) % N;
  }
  // What: number of samples currently in the window.
  // Low-level: field read, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr size_t Count() const noexcept { return size; }
  // What: mean of the window (None when empty).
  // Low-level: sum / size, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr Option<float> Mean() const noexcept {
    if (size == 0)
      return Option<float>{};
    return Option<float>{static_cast<float>(sum / static_cast<double>(size))};
  }
  // What: sample variance of the window (None for fewer than two samples).
  // Low-level: (sum_sq - sum^2/n)/(n-1), clamped at zero.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr Option<float> Var() const noexcept {
    if (size < 2)
      return Option<float>{};
    const double n = static_cast<double>(size);
    double v = (sum_sq - sum * sum / n) / (n - 1.0);
    if (v < 0.0)
      v = 0.0;
    return Option<float>{static_cast<float>(v)};
  }
  // What: minimum sample in the window (None when empty).
  // Low-level: linear scan of at most N buffers, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr Option<float> Min() const noexcept {
    if (size == 0)
      return Option<float>{};
    float mn = buf[0];
    for (size_t i = 1; i < size; ++i)
      if (buf[i] < mn)
        mn = buf[i];
    return Option<float>{mn};
  }
  // What: maximum sample in the window (None when empty).
  // Low-level: linear scan of at most N buffers, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr Option<float> Max() const noexcept {
    if (size == 0)
      return Option<float>{};
    float mx = buf[0];
    for (size_t i = 1; i < size; ++i)
      if (buf[i] > mx)
        mx = buf[i];
    return Option<float>{mx};
  }
  // What: drop all samples.
  // Low-level: zero counters, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any (owner synchronizes); constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr void Reset() noexcept {
    head = 0;
    size = 0;
    sum = 0.0;
    sum_sq = 0.0;
  }
};

// Исход распределения урона: значение и его вероятность (доля суммы = 1).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
struct DamageOutcome {
  float damage = 0.0f;
  float probability = 0.0f;
};

// Дискретное распределение урона (крит/блок/уклонение, §7.5): до 16 исходов,
// вероятности нормализуются в FromOutcomes; пустое распределение — None/0.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
class DamageDistribution {
 public:
  static constexpr size_t kMaxOutcomes = 16;

  // What: build a normalized distribution from explicit outcomes.
  // Low-level: copy up to 16 finite non-zero probabilities and divide by sum.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static constexpr DamageDistribution
  FromOutcomes(std::span<const DamageOutcome> outcomes) noexcept {
    DamageDistribution d;
    double total = 0.0;
    const size_t n =
        outcomes.size() < kMaxOutcomes ? outcomes.size() : kMaxOutcomes;
    for (size_t i = 0; i < n; ++i) {
      const float p = outcomes[i].probability;
      const float v = outcomes[i].damage;
      if (!(p > 0.0f) || !(p == p) || !(v == v))
        continue;
      d.out_[d.n_] = {v, p};
      total += static_cast<double>(p);
      ++d.n_;
    }
    if (d.n_ == 0 || !(total > 0.0))
      return DamageDistribution{};
    for (size_t i = 0; i < d.n_; ++i)
      d.out_[i].probability =
          static_cast<float>(static_cast<double>(d.out_[i].probability) / total);
    return d;
  }

  // What: model one hit with crit, flat block and evasion modifiers.
  // Low-level: four outcomes (evade, normal, crit, each after flat block).
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static constexpr DamageDistribution
  Roll(float base, float crit_chance, float crit_multiplier = 2.0f,
       float block = 0.0f, float evasion_chance = 0.0f) noexcept {
    DamageOutcome outs[4]{};
    size_t n = 0;
    const auto clamp01 = [](float x) noexcept {
      return !(x == x) ? 0.0f : (x < 0.0f ? 0.0f : (x > 1.0f ? 1.0f : x));
    };
    const float pc = clamp01(crit_chance);
    const float pe = clamp01(evasion_chance);
    const float mult = crit_multiplier >= 1.0f ? crit_multiplier : 1.0f;
    const float blk = block > 0.0f ? block : 0.0f;
    const float b = base > 0.0f ? base : 0.0f;
    const float hit = 1.0f - pe;
    const auto after_block = [blk](float v) noexcept {
      return v > blk ? v - blk : 0.0f;
    };
    if (pe > 0.0f)
      outs[n++] = {0.0f, pe};
    if (hit * (1.0f - pc) > 0.0f)
      outs[n++] = {after_block(b), hit * (1.0f - pc)};
    if (hit * pc > 0.0f)
      outs[n++] = {after_block(b * mult), hit * pc};
    return FromOutcomes(std::span<const DamageOutcome>(outs, n));
  }

  // What: number of stored outcomes.
  // Low-level: field read, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr size_t Size() const noexcept { return n_; }
  // What: true when no valid outcome was stored.
  // Low-level: field read, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr bool Empty() const noexcept { return n_ == 0; }
  // What: read one stored outcome by index.
  // Low-level: field read, no allocation.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr DamageOutcome Outcome(size_t i) const noexcept {
    return i < n_ ? out_[i] : DamageOutcome{};
  }
  // What: expected damage of the distribution (None when empty).
  // Low-level: weighted sum over at most 16 outcomes.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr Option<float> Mean() const noexcept {
    if (n_ == 0)
      return Option<float>{};
    double m = 0.0;
    for (size_t i = 0; i < n_; ++i)
      m += static_cast<double>(out_[i].damage) *
           static_cast<double>(out_[i].probability);
    return Option<float>{static_cast<float>(m)};
  }
  // What: value at cumulative probability q in [0, 1] (None when empty).
  // Low-level: insertion-sort local copy by damage + cumulative walk.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr Option<float> Quantile(float q) const noexcept {
    if (n_ == 0)
      return Option<float>{};
    if (!(q == q))
      return Option<float>{};
    q = q < 0.0f ? 0.0f : (q > 1.0f ? 1.0f : q);
    float vals[kMaxOutcomes]{};
    float probs[kMaxOutcomes]{};
    for (size_t i = 0; i < n_; ++i) {
      vals[i] = out_[i].damage;
      probs[i] = out_[i].probability;
    }
    for (size_t i = 1; i < n_; ++i) {
      const float v = vals[i];
      const float p = probs[i];
      size_t j = i;
      while (j > 0 && vals[j - 1] > v) {
        vals[j] = vals[j - 1];
        probs[j] = probs[j - 1];
        --j;
      }
      vals[j] = v;
      probs[j] = p;
    }
    double cum = 0.0;
    for (size_t i = 0; i < n_; ++i) {
      cum += static_cast<double>(probs[i]);
      if (cum + 1e-6 >= static_cast<double>(q))
        return Option<float>{vals[i]};
    }
    return Option<float>{vals[n_ - 1]};
  }
  // What: probability that one roll kills a target with the given health.
  // Low-level: sum of probabilities with damage >= health.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  constexpr float ChanceToKill(float health) const noexcept {
    if (n_ == 0)
      return 0.0f;
    double p = 0.0;
    for (size_t i = 0; i < n_; ++i)
      if (out_[i].damage >= health)
        p += static_cast<double>(out_[i].probability);
    return static_cast<float>(p > 1.0 ? 1.0 : p);
  }

 private:
  DamageOutcome out_[kMaxOutcomes]{};
  size_t n_ = 0;
};

// What: probability mass of exactly k successes in n Bernoulli(p) trials.
// Low-level: q^n seed + multiplicative binomial recurrence in double.
// Cost: O(k); no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(k); no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float BinomialPmf(uint32_t n, uint32_t k, float p) noexcept {
  if (k > n || !(p == p))
    return 0.0f;
  if (p <= 0.0f)
    return k == 0 ? 1.0f : 0.0f;
  if (p >= 1.0f)
    return k == n ? 1.0f : 0.0f;
  const float q = 1.0f - p;
  const float qn = Exp(static_cast<float>(n) * Log(q));
  double term = static_cast<double>(qn);
  const double ratio = static_cast<double>(p) / static_cast<double>(q);
  for (uint32_t i = 0; i < k; ++i)
    term *= static_cast<double>(n - i) / static_cast<double>(i + 1) * ratio;
  if (term < 0.0)
    term = 0.0;
  return static_cast<float>(term);
}

// What: probability of at least k successes in n Bernoulli(p) trials.
// Low-level: shorter tail sum (0..k-1 or k..n) by recurrence, symmetric split.
// Cost: O(min(k, n-k)); no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(min(k, n-k)); no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float BinomialAtLeast(uint32_t n, uint32_t k, float p) noexcept {
  if (!(p == p))
    return 0.0f;
  if (k == 0)
    return 1.0f;
  if (k > n)
    return 0.0f;
  if (p <= 0.0f)
    return 0.0f;
  if (p >= 1.0f)
    return 1.0f;
  const double ratio = static_cast<double>(p) / static_cast<double>(1.0f - p);
  if (k <= n / 2) {
    double term = static_cast<double>(
        Exp(static_cast<float>(n) * Log(1.0f - p)));
    double lower = term;
    for (uint32_t i = 0; i + 1 < k; ++i) {
      term *= static_cast<double>(n - i) / static_cast<double>(i + 1) * ratio;
      lower += term;
    }
    double res = 1.0 - lower;
    res = res < 0.0 ? 0.0 : (res > 1.0 ? 1.0 : res);
    return static_cast<float>(res);
  }
  const double inv_ratio =
      static_cast<double>(1.0f - p) / static_cast<double>(p);
  double term = static_cast<double>(Exp(static_cast<float>(n) * Log(p)));
  double upper = term;
  for (uint32_t i = n; i > k; --i) {
    term *= static_cast<double>(i) / static_cast<double>(n - i + 1) *
            inv_ratio;
    upper += term;
  }
  if (upper > 1.0)
    upper = 1.0;
  return static_cast<float>(upper);
}

namespace detail_stats_checks {
static_assert(Uniform{0.0f, 10.0f}.Pdf(5.0f) == 0.1f);
static_assert(Uniform{0.0f, 10.0f}.Cdf(5.0f) == 0.5f);
static_assert(Uniform{0.0f, 10.0f}.Cdf(10.0f) == 1.0f);
static_assert(Normal{}.Pdf(0.0f) > 0.3989f && Normal{}.Pdf(0.0f) < 0.3990f);
static_assert(Normal{}.Cdf(0.0f) > 0.4999f && Normal{}.Cdf(0.0f) < 0.5001f);
static_assert(Bernoulli{0.7f}.Pmf(true) == 0.7f);
static_assert(Bernoulli{0.7f}.Pmf(false) == 0.3f);
static_assert(Gamma{2.0f, 1.0f}.Var() == 2.0f);
static_assert(Gamma{2.0f, 2.0f}.Var() == 0.5f);
static_assert(Beta{2.0f, 5.0f}.Var() > 0.0255f &&
              Beta{2.0f, 5.0f}.Var() < 0.0256f); // 10/392 ~= 0.02551
static_assert(Beta{1.0f, 1.0f}.Var() > 0.0833f &&
              Beta{1.0f, 1.0f}.Var() < 0.0834f); // 1/12 ~= 0.08333
static_assert(Exponential{2.0f}.Pdf(0.0f) == 2.0f);
static_assert(Exponential{2.0f}.Cdf(0.0f) == 0.0f);
static_assert(Poisson{1.0f}.Pmf(0) > 0.3678f && Poisson{1.0f}.Pmf(0) < 0.3679f);
static_assert(Laplace(60u, 100u) > 0.598f && Laplace(60u, 100u) < 0.599f);
constexpr Interval kW = WilsonInterval(60u, 100u);
static_assert(kW.lo > 0.50f && kW.lo < 0.51f);
static_assert(kW.hi > 0.69f && kW.hi < 0.70f);
constexpr bool OnlineStatsSmoke() {
  // Через сырые аккумуляторы: fn::Option не constexpr на MSVC (C2131),
  // пусто -> None покрыто рантаймом Suite 185.
  OnlineStats s;
  if (s.Count() != 0)
    return false; // пусто -> Count 0, а не ноль
  const float xs[] = {2.0f, 4.0f, 4.0f, 4.0f, 5.0f, 5.0f, 7.0f, 9.0f};
  for (float x : xs)
    s.Push(x);
  if (s.Count() != 8)
    return false;
  if (!(s.mean_ > 4.999) || !(s.mean_ < 5.001))
    return false; // классика: среднее 5 с запасом на округление double
  const double var = s.m2_ / static_cast<double>(s.Count() - 1u);
  if (!(var > 4.5) || !(var < 4.6))
    return false; // выборочная дисперсия 32/7 ~= 4.571
  if (s.min_ != 2.0f || s.max_ != 9.0f)
    return false;
  return true;
}
static_assert(OnlineStatsSmoke(), "fn::stats::OnlineStats smoke");
constexpr bool P2Smoke() {
  // Через центральный маркер: fn::Option не constexpr на MSVC (C2131),
  // Estimate() при Count >= 5 возвращает m_[2], пусто -> None покрыто рантаймом.
  P2Quantile qe;
  if (qe.Count() != 0)
    return false;
  P2Quantile q(0.5f);
  for (uint32_t i = 1; i <= 100; ++i)
    q.Push(static_cast<float>(i));
  if (q.Count() != 100)
    return false;
  return q.m_[2] > 47.5f && q.m_[2] < 53.5f; // медиана 50.5 +- 3
}
static_assert(P2Smoke(), "fn::stats::P2Quantile smoke");
constexpr bool HistogramSmoke() {
  Histogram<4> h(0.0f, 4.0f);
  h.Push(0.5f);
  h.Push(1.5f);
  h.Push(9.0f); // зажим в крайнюю корзину
  if (h.Total() != 3 || h.Count(0) != 1 || h.Count(1) != 1 || h.Count(3) != 1)
    return false;
  return h.Frac(0) > 0.33f && h.Frac(0) < 0.34f;
}
static_assert(HistogramSmoke(), "fn::stats::Histogram smoke");
} // namespace detail_stats_checks

} // namespace fn::stats
