# API: `sdk/include/fn/stats.hpp`

## `fn::stats::Normal::Pdf`

```cpp
constexpr float Pdf(float x) const noexcept {
```

- **What:** What: плотность нормального закона (вырожденный — 0).
- **Low-level:** Low-level: fn::Exp от квадрата отклонения, без <cmath>.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Normal::Cdf`

```cpp
constexpr float Cdf(float x) const noexcept {
```

- **What:** What: P(X <= x) через erf (вырожденный — ступенька в mean).
- **Low-level:** Low-level: detail_stats::Erf от нормированного отклонения.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Bernoulli::Pmf`

```cpp
constexpr float Pmf(bool k) const noexcept {
```

- **What:** What: P(X == k) для k в {0, 1}.
- **Low-level:** Low-level: выбор ветви по k, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Categorical::Build`

```cpp
static bool Build(std::span<const float> weights, std::span<float> prob, std::span<uint32_t> alias) noexcept {
```

- **What:** What: сборка alias-таблиц Воуза (false: n == 0, n > 32, разные размеры,
- **Low-level:** Low-level: малые/большие стопки на стеке [32], один проход, без кучи.
- **Cost:** Cost: без аллокаций; O(n) времени, ~160 байт стека.
- **Thread:** Thread: any (таблицы принадлежат вызывающему).
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; O(n) времени, ~160 байт стека.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Categorical::Sample`

```cpp
static uint32_t Sample(Rng &rng, std::span<const float> prob, std::span<const uint32_t> alias) noexcept {
```

- **What:** What: класс за O(1): столбец от RangeN, бросок внутри столбца.
- **Low-level:** Low-level: Rng::RangeN + Rng::NextFloat01 + выбор, без кучи.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор и таблицы принадлежат вызывающему).
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Beta::Var`

```cpp
constexpr float Var() const noexcept {
```

- **What:** What: дисперсия ab/((a+b)^2*(a+b+1)) (неположительные дают 0).
- **Low-level:** Low-level: сложение/умножение/деление с защитой, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Beta::Sample`

```cpp
float Sample(Rng &rng) const noexcept;
```

- **What:** What: сэмпл x/(x+y) из двух гамма-величин.
- **Low-level:** Low-level: GammaSample дважды (см. ниже), без кучи.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему).
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Beta::Update`

```cpp
constexpr void Update(bool success) noexcept {
```

- **What:** What: байесовское обновление: успех растит alpha, провал — beta.
- **Low-level:** Low-level: инкремент счётчика, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Gamma::Var`

```cpp
constexpr float Var() const noexcept {
```

- **What:** What: дисперсия shape/rate^2 (неположительные параметры дают 0).
- **Low-level:** Low-level: деление с защитой знаменателя, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Gamma::Sample`

```cpp
float Sample(Rng &rng) const noexcept;
```

- **What:** What: сэмпл (добор через Gamma(shape+1)*U^(1/shape) при shape < 1).
- **Low-level:** Low-level: нормальные пробы + fn::Log/fn::Exp, без кучи.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему).
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Poisson::Pmf`

```cpp
constexpr float Pmf(uint32_t k) const noexcept {
```

- **What:** What: P(X == k) = lambda^k e^-lambda / k! (k > 170 даёт 0: переполнение).
- **Low-level:** Low-level: цикл умножения/деления, без факториала и <cmath>.
- **Cost:** Cost: без аллокаций; O(k).
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; O(k).
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Poisson::Cdf`

```cpp
constexpr float Cdf(uint32_t k) const noexcept {
```

- **What:** What: P(X <= k) суммой Pmf (k > 170 обрезается на 170).
- **Low-level:** Low-level: накопление Pmf(0..k), без кучи.
- **Cost:** Cost: без аллокаций; O(k).
- **Thread:** Thread: any (вызывающий ограничивает k разумным).
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; O(k).
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Exponential::Pdf`

```cpp
constexpr float Pdf(float x) const noexcept {
```

- **What:** What: плотность rate*e^{-rate*x} (x < 0 даёт 0, rate <= 0 даёт 0).
- **Low-level:** Low-level: fn::Exp, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Exponential::Cdf`

```cpp
constexpr float Cdf(float x) const noexcept {
```

- **What:** What: P(X <= x) = 1 - e^{-rate*x} (x < 0 даёт 0).
- **Low-level:** Low-level: fn::Exp, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Sample`

```cpp
inline float Beta::Sample(Rng &rng) const noexcept {
```

- **What:** What: сэмпл x/(x+y) из двух гамма-величин (см. Beta выше).
- **Low-level:** Low-level: два Gamma::Sample + деление, без кучи.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Sample`

```cpp
inline float Gamma::Sample(Rng &rng) const noexcept {
```

- **What:** What: сэмпл гамма-величины (см. Gamma выше).
- **Low-level:** Low-level: Марсалья–Цан при shape >= 1, добор при shape < 1, без кучи.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::OnlineStats::Push`

```cpp
constexpr void Push(float x) noexcept {
```

- **What:** What: учёт одного наблюдения (среднее/дисперсия по Уэлфорду).
- **Low-level:** Low-level: константное число операций над double, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (владелец синхронизирует сам); constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::OnlineStats::Count`

```cpp
constexpr uint64_t Count() const noexcept { return n_; }
```

- **What:** What: число учтённых наблюдений.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::OnlineStats::Mean`

```cpp
constexpr Option<float> Mean() const noexcept {
```

- **What:** What: среднее (пусто -> None).
- **Low-level:** Low-level: чтение аккумулятора, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::OnlineStats::Var`

```cpp
constexpr Option<float> Var() const noexcept {
```

- **What:** What: выборочная дисперсия (n-1; n < 2 -> None).
- **Low-level:** Low-level: деление аккумулятора, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::OnlineStats::Min`

```cpp
constexpr Option<float> Min() const noexcept {
```

- **What:** What: минимум ряда (пусто -> None).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::OnlineStats::Max`

```cpp
constexpr Option<float> Max() const noexcept {
```

- **What:** What: максимум ряда (пусто -> None).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::P2Quantile::Estimate`

```cpp
constexpr Option<float> Estimate() const noexcept {
```

- **What:** What: текущая оценка квантили q (пусто -> None).
- **Low-level:** Low-level: центральный маркер (или середина добра), ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::P2Quantile::Count`

```cpp
constexpr uint32_t Count() const noexcept { return count_; }
```

- **What:** What: число учтённых наблюдений.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Histogram::Push`

```cpp
constexpr void Push(float x) noexcept {
```

- **What:** What: учёт наблюдения (вне [lo, hi) — в крайнюю корзину).
- **Low-level:** Low-level: нормировка + зажим индекса, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any (владелец синхронизирует сам); constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Histogram::Count`

```cpp
constexpr uint32_t Count(size_t i) const noexcept {
```

- **What:** What: счётчик корзины i (i >= NBins даёт 0).
- **Low-level:** Low-level: чтение массива, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Histogram::Total`

```cpp
constexpr uint32_t Total() const noexcept { return total_; }
```

- **What:** What: всего учтённых наблюдений.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Histogram::Frac`

```cpp
constexpr float Frac(size_t i) const noexcept {
```

- **What:** What: доля корзины i (пусто даёт 0).
- **Low-level:** Low-level: деление на итог с защитой, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::WilsonInterval`

```cpp
constexpr Interval WilsonInterval(uint32_t k, uint32_t n, float z = 1.96f) noexcept {
```

- **What:** What: интервал Уилсона для доли k/n (z = 1.96 ~ 95%; n == 0 даёт [0, 1]).
- **Low-level:** Low-level: корень из p(1-p)/n, fn::Sqrt, границы зажаты в [0, 1].
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::Laplace`

```cpp
constexpr float Laplace(uint32_t k, uint32_t n, uint32_t classes = 2) noexcept {
```

- **What:** What: сглаженная Лапласом доля (k+1)/(n+classes), classes >= 1.
- **Low-level:** Low-level: сложение и деление с защитой знаменателя.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::BetaBinomial::Mean`

```cpp
constexpr float Mean() const noexcept { return prior.Mean(); }
```

- **What:** What: апостериорное среднее alpha/(alpha+beta).
- **Low-level:** Low-level: делегирует Beta::Mean, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::stats::BetaBinomial::Wilson`

```cpp
constexpr Interval Wilson() const noexcept {
```

- **What:** What: интервал Уилсона по наблюдаемым успехам/испытаниям (~95%;
- **Low-level:** Low-level: WilsonInterval по точным счётчикам, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*