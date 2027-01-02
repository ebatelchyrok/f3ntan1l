# API: `sdk/include/fn/stats.hpp`

## `fn::stats::Uniform::Pdf`

```cpp
constexpr float Pdf(float x) const noexcept {
```

- **What:** плотность (0 вне [lo, hi), вырожденный интервал даёт 0).
- **Low-level:** одна ветвь + деление, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Uniform::Cdf`

```cpp
constexpr float Cdf(float x) const noexcept {
```

- **What:** P(X <= x): 0/линейный рост/1 (вырожденный интервал — ступенька).
- **Low-level:** ветви + деление, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Normal::Pdf`

```cpp
constexpr float Pdf(float x) const noexcept {
```

- **What:** плотность нормального закона (вырожденный — 0).
- **Low-level:** fn::Exp от квадрата отклонения, без <cmath>.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Normal::Cdf`

```cpp
constexpr float Cdf(float x) const noexcept {
```

- **What:** P(X <= x) через erf (вырожденный — ступенька в mean).
- **Low-level:** detail_stats::Erf от нормированного отклонения.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Bernoulli::Pmf`

```cpp
constexpr float Pmf(bool k) const noexcept {
```

- **What:** P(X == k) для k в {0, 1}.
- **Low-level:** выбор ветви по k, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Categorical::Build`

```cpp
static bool Build(std::span<const float> weights, std::span<float> prob, std::span<uint32_t> alias) noexcept {
```

- **What:** сборка alias-таблиц Воуза (false: n == 0, n > 32, разные размеры, отрицательный вес или нулевая сумма; prob/alias при false не трогает).
- **Low-level:** малые/большие стопки на стеке [32], один проход, без кучи.
- **Cost:** без аллокаций; O(n) времени, ~160 байт стека.
- **Thread:** any (таблицы принадлежат вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; O(n) времени, ~160 байт стека.
- **Source:** —
- **Since:** —

## `fn::stats::Categorical::Sample`

```cpp
static uint32_t Sample(Rng &rng, std::span<const float> prob, std::span<const uint32_t> alias) noexcept {
```

- **What:** класс за O(1): столбец от RangeN, бросок внутри столбца.
- **Low-level:** Rng::RangeN + Rng::NextFloat01 + выбор, без кучи.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор и таблицы принадлежат вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Beta::Var`

```cpp
constexpr float Var() const noexcept {
```

- **What:** дисперсия ab/((a+b)^2*(a+b+1)) (неположительные дают 0).
- **Low-level:** сложение/умножение/деление с защитой, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Beta::Sample`

```cpp
float Sample(Rng &rng) const noexcept;
```

- **What:** сэмпл x/(x+y) из двух гамма-величин.
- **Low-level:** GammaSample дважды (см. ниже), без кучи.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Beta::Update`

```cpp
constexpr void Update(bool success) noexcept {
```

- **What:** байесовское обновление: успех растит alpha, провал — beta.
- **Low-level:** инкремент счётчика, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Gamma::Var`

```cpp
constexpr float Var() const noexcept {
```

- **What:** дисперсия shape/rate^2 (неположительные параметры дают 0).
- **Low-level:** деление с защитой знаменателя, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Gamma::Sample`

```cpp
float Sample(Rng &rng) const noexcept;
```

- **What:** сэмпл (добор через Gamma(shape+1)*U^(1/shape) при shape < 1).
- **Low-level:** нормальные пробы + fn::Log/fn::Exp, без кучи.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Poisson::Pmf`

```cpp
constexpr float Pmf(uint32_t k) const noexcept {
```

- **What:** P(X == k) = lambda^k e^-lambda / k! (k > 170 даёт 0: переполнение).
- **Low-level:** цикл умножения/деления, без факториала и <cmath>.
- **Cost:** без аллокаций; O(k).
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; O(k).
- **Source:** —
- **Since:** —

## `fn::stats::Poisson::Cdf`

```cpp
constexpr float Cdf(uint32_t k) const noexcept {
```

- **What:** P(X <= k) суммой Pmf (k > 170 обрезается на 170).
- **Low-level:** накопление Pmf(0..k), без кучи.
- **Cost:** без аллокаций; O(k).
- **Thread:** any (вызывающий ограничивает k разумным).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; O(k).
- **Source:** —
- **Since:** —

## `fn::stats::Exponential::Pdf`

```cpp
constexpr float Pdf(float x) const noexcept {
```

- **What:** плотность rate*e^{-rate*x} (x < 0 даёт 0, rate <= 0 даёт 0).
- **Low-level:** fn::Exp, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Exponential::Cdf`

```cpp
constexpr float Cdf(float x) const noexcept {
```

- **What:** P(X <= x) = 1 - e^{-rate*x} (x < 0 даёт 0).
- **Low-level:** fn::Exp, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Sample`

```cpp
inline float Beta::Sample(Rng &rng) const noexcept {
```

- **What:** сэмпл x/(x+y) из двух гамма-величин (см. Beta выше).
- **Low-level:** два Gamma::Sample + деление, без кучи.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Sample`

```cpp
inline float Gamma::Sample(Rng &rng) const noexcept {
```

- **What:** сэмпл гамма-величины (см. Gamma выше).
- **Low-level:** Марсалья–Цан при shape >= 1, добор при shape < 1, без кучи.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::OnlineStats::Push`

```cpp
constexpr void Push(float x) noexcept {
```

- **What:** учёт одного наблюдения (среднее/дисперсия по Уэлфорду).
- **Low-level:** константное число операций над double, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (владелец синхронизирует сам); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::OnlineStats::Count`

```cpp
constexpr uint64_t Count() const noexcept { return n_; }
```

- **What:** число учтённых наблюдений.
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::OnlineStats::Mean`

```cpp
constexpr Option<float> Mean() const noexcept {
```

- **What:** среднее (пусто -> None).
- **Low-level:** чтение аккумулятора, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::OnlineStats::Var`

```cpp
constexpr Option<float> Var() const noexcept {
```

- **What:** выборочная дисперсия (n-1; n < 2 -> None).
- **Low-level:** деление аккумулятора, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::OnlineStats::Min`

```cpp
constexpr Option<float> Min() const noexcept {
```

- **What:** минимум ряда (пусто -> None).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::OnlineStats::Max`

```cpp
constexpr Option<float> Max() const noexcept {
```

- **What:** максимум ряда (пусто -> None).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::P2Quantile::Estimate`

```cpp
constexpr Option<float> Estimate() const noexcept {
```

- **What:** текущая оценка квантили q (пусто -> None).
- **Low-level:** центральный маркер (или середина добра), ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::P2Quantile::Count`

```cpp
constexpr uint32_t Count() const noexcept { return count_; }
```

- **What:** число учтённых наблюдений.
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Histogram::Push`

```cpp
constexpr void Push(float x) noexcept {
```

- **What:** учёт наблюдения (вне [lo, hi) — в крайнюю корзину).
- **Low-level:** нормировка + зажим индекса, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any (владелец синхронизирует сам); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Histogram::Count`

```cpp
constexpr uint32_t Count(size_t i) const noexcept {
```

- **What:** счётчик корзины i (i >= NBins даёт 0).
- **Low-level:** чтение массива, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Histogram::Total`

```cpp
constexpr uint32_t Total() const noexcept { return total_; }
```

- **What:** всего учтённых наблюдений.
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Histogram::Frac`

```cpp
constexpr float Frac(size_t i) const noexcept {
```

- **What:** доля корзины i (пусто даёт 0).
- **Low-level:** деление на итог с защитой, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::WilsonInterval`

```cpp
constexpr Interval WilsonInterval(uint32_t k, uint32_t n, float z = 1.96f) noexcept {
```

- **What:** интервал Уилсона для доли k/n (z = 1.96 ~ 95%; n == 0 даёт [0, 1]).
- **Low-level:** корень из p(1-p)/n, fn::Sqrt, границы зажаты в [0, 1].
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Laplace`

```cpp
constexpr float Laplace(uint32_t k, uint32_t n, uint32_t classes = 2) noexcept {
```

- **What:** сглаженная Лапласом доля (k+1)/(n+classes), classes >= 1.
- **Low-level:** сложение и деление с защитой знаменателя.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::BetaBinomial::Mean`

```cpp
constexpr float Mean() const noexcept { return prior.Mean(); }
```

- **What:** апостериорное среднее alpha/(alpha+beta).
- **Low-level:** делегирует Beta::Mean, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::BetaBinomial::Wilson`

```cpp
constexpr Interval Wilson() const noexcept {
```

- **What:** интервал Уилсона по наблюдаемым успехам/испытаниям (~95%; без наблюдений даёт [0, 1]).
- **Low-level:** WilsonInterval по точным счётчикам, ни во что не lowers.
- **Cost:** без аллокаций; регистры.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; регистры.
- **Source:** —
- **Since:** —

## `fn::stats::Ema::Value`

```cpp
constexpr float Value() const noexcept { return value; }
```

- **What:** current smoothed value (0 before the first sample).
- **Low-level:** field read, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::Ema::Count`

```cpp
constexpr uint64_t Count() const noexcept { return count; }
```

- **What:** number of samples seen; 0 means Value() is unset.
- **Low-level:** field read, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::Ema::Reset`

```cpp
constexpr void Reset() noexcept {
```

- **What:** forget history; next Push starts fresh.
- **Low-level:** zero counters, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any (owner synchronizes); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::WindowStats::Push`

```cpp
constexpr void Push(float x) noexcept {
```

- **What:** push a sample, evicting the oldest once the window is full.
- **Low-level:** ring write plus sum/sum_sq maintenance.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any (owner synchronizes); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::WindowStats::Count`

```cpp
constexpr size_t Count() const noexcept { return size; }
```

- **What:** number of samples currently in the window.
- **Low-level:** field read, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::WindowStats::Mean`

```cpp
constexpr Option<float> Mean() const noexcept {
```

- **What:** mean of the window (None when empty).
- **Low-level:** sum / size, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::WindowStats::Var`

```cpp
constexpr Option<float> Var() const noexcept {
```

- **What:** sample variance of the window (None for fewer than two samples).
- **Low-level:** (sum_sq - sum^2/n)/(n-1), clamped at zero.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::WindowStats::Min`

```cpp
constexpr Option<float> Min() const noexcept {
```

- **What:** minimum sample in the window (None when empty).
- **Low-level:** linear scan of at most N buffers, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::WindowStats::Max`

```cpp
constexpr Option<float> Max() const noexcept {
```

- **What:** maximum sample in the window (None when empty).
- **Low-level:** linear scan of at most N buffers, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::WindowStats::Reset`

```cpp
constexpr void Reset() noexcept {
```

- **What:** drop all samples.
- **Low-level:** zero counters, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any (owner synchronizes); constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::DamageDistribution::FromOutcomes`

```cpp
static constexpr DamageDistribution FromOutcomes(std::span<const DamageOutcome> outcomes) noexcept {
```

- **What:** build a normalized distribution from explicit outcomes.
- **Low-level:** copy up to 16 finite non-zero probabilities and divide by sum.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::DamageDistribution::Roll`

```cpp
static constexpr DamageDistribution Roll(float base, float crit_chance, float crit_multiplier = 2.0f, float block = 0.0f, float evasion_chance = 0.0f) noexcept {
```

- **What:** model one hit with crit, flat block and evasion modifiers.
- **Low-level:** four outcomes (evade, normal, crit, each after flat block).
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::DamageDistribution::Size`

```cpp
constexpr size_t Size() const noexcept { return n_; }
```

- **What:** number of stored outcomes.
- **Low-level:** field read, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::DamageDistribution::Empty`

```cpp
constexpr bool Empty() const noexcept { return n_ == 0; }
```

- **What:** true when no valid outcome was stored.
- **Low-level:** field read, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::DamageDistribution::Outcome`

```cpp
constexpr DamageOutcome Outcome(size_t i) const noexcept {
```

- **What:** read one stored outcome by index.
- **Low-level:** field read, no allocation.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::DamageDistribution::Mean`

```cpp
constexpr Option<float> Mean() const noexcept {
```

- **What:** expected damage of the distribution (None when empty).
- **Low-level:** weighted sum over at most 16 outcomes.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::DamageDistribution::Quantile`

```cpp
constexpr Option<float> Quantile(float q) const noexcept {
```

- **What:** value at cumulative probability q in [0, 1] (None when empty).
- **Low-level:** insertion-sort local copy by damage + cumulative walk.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::DamageDistribution::ChanceToKill`

```cpp
constexpr float ChanceToKill(float health) const noexcept {
```

- **What:** probability that one roll kills a target with the given health.
- **Low-level:** sum of probabilities with damage >= health.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::BinomialPmf`

```cpp
constexpr float BinomialPmf(uint32_t n, uint32_t k, float p) noexcept {
```

- **What:** probability mass of exactly k successes in n Bernoulli(p) trials.
- **Low-level:** q^n seed + multiplicative binomial recurrence in double.
- **Cost:** O(k); no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(k); no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::stats::BinomialAtLeast`

```cpp
constexpr float BinomialAtLeast(uint32_t n, uint32_t k, float p) noexcept {
```

- **What:** probability of at least k successes in n Bernoulli(p) trials.
- **Low-level:** shorter tail sum (0..k-1 or k..n) by recurrence, symmetric split.
- **Cost:** O(min(k, n-k)); no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(min(k, n-k)); no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).