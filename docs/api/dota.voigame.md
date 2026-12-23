# API: `sdk/include/dota/voigame.hpp`

## `dota::voi::BestFixedAction`

```cpp
inline uint32_t BestFixedAction(const float *pay, uint32_t n_act, uint32_t n_hyp, const float *prior, float *out_value) noexcept {
```

- **What:** What: лучший фиксированный вариант: матожидание строк payoff по prior What: (больше капа — берутся первые kMaxAct/kMaxHyp).
- **Low-level:** Low-level: цикл по вариантам поверх detail_voi::RowEv, вербов нет.
- **Cost:** Cost: O(n_act * n_hyp); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n_act * n_hyp); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::voi::PerfectInfoValue`

```cpp
inline PerfectReport PerfectInfoValue(const float *pay, uint32_t n_act, uint32_t n_hyp, const float *prior) noexcept {
```

- **What:** What: ценность идеальной разведки (EVPI): среднее по гипотезам от What: максимума по вариантам минус лучший фиксированный вариант. What: Пустые размерности — нулевой отчёт; value зажата снизу нулём; What: больше капа — берутся первые kMaxAct/kMaxHyp.
- **Low-level:** Low-level: два прохода по payoff, вербов нет.
- **Cost:** Cost: O(n_act * n_hyp); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n_act * n_hyp); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::voi::ProbeInfoValue`

```cpp
inline float ProbeInfoValue(const float *pay, uint32_t n_act, uint32_t n_hyp, const float *prior, const float *like, uint32_t n_obs) noexcept {
```

- **What:** What: матожидание лучшего решения после неидеального наблюдения What: (возврат, не выигрыш: выигрыш зонда = возврат минус BestFixed): What: сумма по исходам P(o) * max_a E[U | o]; like[o * n_hyp + h] = P(o|h). What: Пустые размерности и null-входы — 0; больше капа — первые What: kMaxAct/kMaxHyp/kMaxObs (stride матриц — исходные n_hyp).
- **Low-level:** Low-level: цикл по исходам с posterior в регистрах, вербов нет.
- **Cost:** Cost: O(n_obs * n_act * n_hyp); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n_obs * n_act * n_hyp); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::voi::DecideProbe`

```cpp
inline ProbePick DecideProbe(float info_value, float cost, float margin = 0.0f) noexcept {
```

- **What:** What: сравнить ценность разведки со стоимостью: net = info - cost, What: scout — net строго больше margin (равенство — действовать).
- **Low-level:** Low-level: два вычитания и сравнение, вербов нет.
- **Cost:** What: сравнить ценность разведки со стоимостью: net = info - cost, Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::pomdp::Belief::Normalize`

```cpp
void Normalize() noexcept {
```

- **What:** What: нормировать в сумму 1 (пустая/нулевая масса — равномерное).
- **Low-level:** Low-level: два прохода по живой части, вербов нет.
- **Cost:** Cost: O(n); без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(n); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::pomdp::Belief::Sample`

```cpp
uint32_t Sample(fn::Rng &rng) const noexcept {
```

- **What:** What: сэмпл скрытого состояния по убеждению (ISMCTS-ветви, I-12).
- **Low-level:** Low-level: fn::Rng вызывателя + линейный проход, вербов нет.
- **Cost:** Cost: O(n); без аллокаций.
- **Thread:** Thread: any (генератор принадлежит вызывающему). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::pomdp::uint32_t`

```cpp
using RolloutFn = uint32_t (*)(uint32_t s, void *ctx) noexcept;
```

- **What:** What: политика прокатки автора для шагов после первого (horizon > 1); What: null — держать кандидатный ход весь горизонт.
- **Low-level:** Low-level: прямой вызов указателя, вербов нет.
- **Cost:** Cost: вызов, без аллокаций и локов.
- **Thread:** Thread: owning thread решателя. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** вызов, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::pomdp::BayesUpdate`

```cpp
inline void BayesUpdate(Belief &b, uint32_t a, uint32_t o, const float *trans, const float *obs, uint32_t n_a, uint32_t n_o) noexcept {
```

- **What:** What: точный байесовский шаг убеждения: b'(s') пропорционально What: obs(s',a,o) * сумму_s trans(s,a,s') * b(s); trans — What: [(s * n_a + a) * n_s + s'], obs — [(s' * n_a + a) * n_o + o]. What: Нулевая масса наблюдения — убеждение без изменений; индексы What: вне диапазона — без изменений.
- **Low-level:** Low-level: два вложенных прохода по состояниям, вербов нет.
- **Cost:** Cost: O(n_s^2); без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(n_s^2); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::pomdp::SolvePOMDP`

```cpp
inline PomdpAnswer SolvePOMDP(const Belief &b, const uint32_t *actions, uint32_t n_act, StepFn step, RolloutFn roll, void *ctx, const PomdpCfg &cfg, float *out_q) noexcept {
```

- **What:** What: однобзорный POMDP-решатель: Q(a) — средняя награда за sims What: сценариев (начальное состояние — из убеждения, дальше — StepFn + What: прокатка horizon шагов); побеждает максимум, равенство — первому. What: Сценарии общие между вариантами (тот же sim — те же стартовое What: состояние и шумы переходов/наблюдений для всех действий: общие What: случайные числа), поэтому итог детерминирован сидом. Прокатка — What: state-feedback: наблюдения шагов h >= 1 отбрасываются, RolloutFn What: видит истинное s (clairvoyant верхняя оценка при horizon > 1). What: Больше капа — первые kMaxPomdpAct вариантов; sims/horizon 0 — 1. What: out_q — средние Q по вариантам (null — не писать).
- **Low-level:** Low-level: fn::Rng + вызовы StepFn/RolloutFn, вербов нет.
- **Cost:** Cost: O(sims * n_act * horizon) вызовов StepFn; без аллокаций.
- **Thread:** Thread: owning thread решателя. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(sims * n_act * horizon) вызовов StepFn; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::game::PureMix`

```cpp
inline Mix2 PureMix(uint32_t i) noexcept {
```

- **What:** What: чистая смесь: ход i с вероятностью 1 (остальные — 0).
- **Low-level:** Low-level: выбор ветви, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::game::SolveZeroSum2x2`

```cpp
inline Nash2 SolveZeroSum2x2(const Matrix2 &m) noexcept {
```

- **What:** What: решить игру 2x2 с нулевой суммой: совпавшие максимин/минимакс — What: седло (ничья — первым индексам), иначе смесь безразличия p и q. What: D == 0 или смесь вне [0, 1] — fallback на максимин (седло есть).
- **Low-level:** Low-level: сравнения и арифметика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::game::RowValue`

```cpp
inline float RowValue(const Matrix2 &m, Mix2 row, Mix2 col) noexcept {
```

- **What:** What: выигрыш строкового при смесях row/col (проверка значения Нэша).
- **Low-level:** Low-level: арифметика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::game::BestResponseRow`

```cpp
inline uint32_t BestResponseRow(const Matrix2 &m, float q) noexcept {
```

- **What:** What: лучший ответ строки на смесь колонок q (ничья — нулевому ходу).
- **Low-level:** Low-level: два матожидания и сравнение, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::game::BestResponseCol`

```cpp
inline uint32_t BestResponseCol(const Matrix2 &m, float p) noexcept {
```

- **What:** What: лучший ответ колонки на смесь строк p (колонка минимизирует What: выигрыш строки; ничья — нулевому ходу).
- **Low-level:** Low-level: два матожидания и сравнение, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::game::BlendMix`

```cpp
inline float BlendMix(float nash_p0, float exploit_p0, float confidence) noexcept {
```

- **What:** What: смесь безопасного Нэша с эксплуатирующим: доля эксплуатации — What: уверенность в модели врага (0 — чистый Нэш, 1 — чистый лучший What: ответ); confidence жмётся в [0, 1].
- **Low-level:** Low-level: арифметика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::game::LevelKRow`

```cpp
inline Mix2 LevelKRow(const Matrix2 &m, uint32_t k, float q0) noexcept {
```

- **What:** What: уровни мышления (level-k): старт из предполагаемой смеси врага What: q0, дальше — чередующиеся лучшие ответы (нечётный k — смесь What: строки, чётный — смесь колонки); k == 0 — эхо предположения. What: ВНИМАНИЕ: чётный k — это смесь колонки оппонента, а не стратегия What: строки; как стратегию строки вызывайте только с нечётным k.
- **Low-level:** Low-level: цикл лучших ответов, вербов нет.
- **Cost:** Cost: O(k); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(k); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::opt::float`

```cpp
using ScoreFn2 = float (*)(float x, float y, void *ctx) noexcept;
```

- **What:** What: целевая функция автора: (x, y) -> оценка (выше — лучше).
- **Low-level:** Low-level: прямой вызов указателя, вербов нет.
- **Cost:** Cost: вызов, без аллокаций и локов.
- **Thread:** Thread: owning thread поиска. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** вызов, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::opt::HillClimb2D`

```cpp
inline OptResult HillClimb2D(ScoreFn2 fn, void *ctx, float sx, float sy, Box2 box, const OptCfg &cfg) noexcept {
```

- **What:** What: жадный подъём в прямоугольнике: шаг по 4-соседям, застой — What: усадка шага; рестарты из сидированного Rng (первый — заданный What: старт); старт и все пробы жмутся в Box2. Детерминирован сидом.
- **Low-level:** Low-level: fn::Rng + вызовы ScoreFn2, вербов нет.
- **Cost:** Cost: O(restarts * iters) вызовов функции; без аллокаций.
- **Thread:** Thread: owning thread поиска. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(restarts * iters) вызовов функции; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::motion::MotionTrack::Push`

```cpp
void Push(float x, float y, float t) noexcept {
```

- **What:** What: добавить замер (кольцо: старый вытесняется сдвигом).
- **Low-level:** Low-level: запись в массив, ни во что не lowers.
- **Cost:** Cost: O(hist); без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(hist); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::motion::MotionTrack::Size`

```cpp
uint32_t Size() const noexcept { return n_; }
```

- **What:** What: число замеров в кольце.
- **Low-level:** Low-level: чтение счётчика, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::motion::MotionTrack::Last`

```cpp
TrackSample Last() const noexcept {
```

- **What:** What: последний замер (пусто — нулевой TrackSample).
- **Low-level:** Low-level: чтение хвоста, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::motion::MotionTrack::Velocity`

```cpp
WorldVec Velocity() const noexcept {
```

- **What:** What: МНК-наклон скорости по осям (две точки/нулевой разброс времени — What: нулевая скорость, не NaN).
- **Low-level:** Low-level: арифметика по кольцу, ни во что не lowers.
- **Cost:** Cost: O(hist); без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(hist); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::motion::MotionTrack::Speed`

```cpp
float Speed() const noexcept {
```

- **What:** What: модуль плоской скорости (длина МНК-вектора).
- **Low-level:** Low-level: fn::Sqrt, ни во что не lowers.
- **Cost:** Cost: один корень; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один корень; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::motion::MotionTrack::TurnRate`

```cpp
float TurnRate() const noexcept {
```

- **What:** What: угловая скорость между двумя последними сегментами (|dPsi|/dt; What: меньше трёх замеров или неположительный dt — 0).
- **Low-level:** Low-level: fn::Atan2 + WrapPi, ни во что не lowers.
- **Cost:** Cost: без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::motion::MotionTrack::Clear`

```cpp
void Clear() noexcept { n_ = 0u; }
```

- **What:** What: сбросить трек (юнит сменился/нерелевантен).
- **Low-level:** Low-level: сброс счётчика, ни во что не lowers.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).