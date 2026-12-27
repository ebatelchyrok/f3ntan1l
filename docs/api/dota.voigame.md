# API: `sdk/include/dota/voigame.hpp`

## `dota::voi::BestFixedAction`

```cpp
inline uint32_t BestFixedAction(const float *pay, uint32_t n_act, uint32_t n_hyp, const float *prior, float *out_value) noexcept {
```

- **What:** лучший фиксированный вариант: матожидание строк payoff по prior
- **Low-level:** цикл по вариантам поверх detail_voi::RowEv, вербов нет.
- **Cost:** O(n_act * n_hyp); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n_act * n_hyp); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::voi::PerfectInfoValue`

```cpp
inline PerfectReport PerfectInfoValue(const float *pay, uint32_t n_act, uint32_t n_hyp, const float *prior) noexcept {
```

- **What:** ценность идеальной разведки (EVPI): среднее по гипотезам от
- **Low-level:** два прохода по payoff, вербов нет.
- **Cost:** O(n_act * n_hyp); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n_act * n_hyp); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::voi::ProbeInfoValue`

```cpp
inline float ProbeInfoValue(const float *pay, uint32_t n_act, uint32_t n_hyp, const float *prior, const float *like, uint32_t n_obs) noexcept {
```

- **What:** матожидание лучшего решения после неидеального наблюдения
- **Low-level:** цикл по исходам с posterior в регистрах, вербов нет.
- **Cost:** O(n_obs * n_act * n_hyp); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n_obs * n_act * n_hyp); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::voi::DecideProbe`

```cpp
inline ProbePick DecideProbe(float info_value, float cost, float margin = 0.0f) noexcept {
```

- **What:** сравнить ценность разведки со стоимостью: net = info - cost,
- **Low-level:** два вычитания и сравнение, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::pomdp::Belief::Normalize`

```cpp
void Normalize() noexcept {
```

- **What:** нормировать в сумму 1 (пустая/нулевая масса — равномерное).
- **Low-level:** два прохода по живой части, вербов нет.
- **Cost:** O(n); без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(n); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::pomdp::Belief::Sample`

```cpp
uint32_t Sample(fn::Rng &rng) const noexcept {
```

- **What:** сэмпл скрытого состояния по убеждению (ISMCTS-ветви, I-12).
- **Low-level:** fn::Rng вызывателя + линейный проход, вербов нет.
- **Cost:** O(n); без аллокаций.
- **Thread:** any (генератор принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::pomdp::uint32_t`

```cpp
using RolloutFn = uint32_t (*)(uint32_t s, void *ctx) noexcept;
```

- **What:** политика прокатки автора для шагов после первого (horizon > 1);
- **Low-level:** прямой вызов указателя, вербов нет.
- **Cost:** вызов, без аллокаций и локов.
- **Thread:** owning thread решателя.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — вызов, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::pomdp::BayesUpdate`

```cpp
inline void BayesUpdate(Belief &b, uint32_t a, uint32_t o, const float *trans, const float *obs, uint32_t n_a, uint32_t n_o) noexcept {
```

- **What:** точный байесовский шаг убеждения: b'(s') пропорционально
- **Low-level:** два вложенных прохода по состояниям, вербов нет.
- **Cost:** O(n_s^2); без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(n_s^2); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::pomdp::SolvePOMDP`

```cpp
inline PomdpAnswer SolvePOMDP(const Belief &b, const uint32_t *actions, uint32_t n_act, StepFn step, RolloutFn roll, void *ctx, const PomdpCfg &cfg, float *out_q) noexcept {
```

- **What:** однобзорный POMDP-решатель: Q(a) — средняя награда за sims
- **Low-level:** fn::Rng + вызовы StepFn/RolloutFn, вербов нет.
- **Cost:** O(sims * n_act * horizon) вызовов StepFn; без аллокаций.
- **Thread:** owning thread решателя.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(sims * n_act * horizon) вызовов StepFn; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::game::PureMix`

```cpp
inline Mix2 PureMix(uint32_t i) noexcept {
```

- **What:** чистая смесь: ход i с вероятностью 1 (остальные — 0).
- **Low-level:** выбор ветви, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::game::SolveZeroSum2x2`

```cpp
inline Nash2 SolveZeroSum2x2(const Matrix2 &m) noexcept {
```

- **What:** решить игру 2x2 с нулевой суммой: совпавшие максимин/минимакс —
- **Low-level:** сравнения и арифметика, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::game::RowValue`

```cpp
inline float RowValue(const Matrix2 &m, Mix2 row, Mix2 col) noexcept {
```

- **What:** выигрыш строкового при смесях row/col (проверка значения Нэша).
- **Low-level:** арифметика, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::game::BestResponseRow`

```cpp
inline uint32_t BestResponseRow(const Matrix2 &m, float q) noexcept {
```

- **What:** лучший ответ строки на смесь колонок q (ничья — нулевому ходу).
- **Low-level:** два матожидания и сравнение, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::game::BestResponseCol`

```cpp
inline uint32_t BestResponseCol(const Matrix2 &m, float p) noexcept {
```

- **What:** лучший ответ колонки на смесь строк p (колонка минимизирует
- **Low-level:** два матожидания и сравнение, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::game::BlendMix`

```cpp
inline float BlendMix(float nash_p0, float exploit_p0, float confidence) noexcept {
```

- **What:** смесь безопасного Нэша с эксплуатирующим: доля эксплуатации —
- **Low-level:** арифметика, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::game::LevelKRow`

```cpp
inline Mix2 LevelKRow(const Matrix2 &m, uint32_t k, float q0) noexcept {
```

- **What:** уровни мышления (level-k): старт из предполагаемой смеси врага
- **Low-level:** цикл лучших ответов, вербов нет.
- **Cost:** O(k); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(k); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::opt::float`

```cpp
using ScoreFn2 = float (*)(float x, float y, void *ctx) noexcept;
```

- **What:** целевая функция автора: (x, y) -> оценка (выше — лучше).
- **Low-level:** прямой вызов указателя, вербов нет.
- **Cost:** вызов, без аллокаций и локов.
- **Thread:** owning thread поиска.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — вызов, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::opt::HillClimb2D`

```cpp
inline OptResult HillClimb2D(ScoreFn2 fn, void *ctx, float sx, float sy, Box2 box, const OptCfg &cfg) noexcept {
```

- **What:** жадный подъём в прямоугольнике: шаг по 4-соседям, застой —
- **Low-level:** fn::Rng + вызовы ScoreFn2, вербов нет.
- **Cost:** O(restarts * iters) вызовов функции; без аллокаций.
- **Thread:** owning thread поиска.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(restarts * iters) вызовов функции; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::motion::Hash`

```cpp
inline constexpr uint32_t kModelMotion = Hash();
```

- **What:** provenance-метка прогноза трека (кинематика + намерения).
- **Low-level:** константа dota::Hash("motion.imm"), ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::motion::MotionTrack::Push`

```cpp
void Push(float x, float y, float t) noexcept {
```

- **What:** добавить замер (кольцо: старый вытесняется сдвигом).
- **Low-level:** запись в массив, ни во что не lowers.
- **Cost:** O(hist); без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(hist); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::motion::MotionTrack::Size`

```cpp
uint32_t Size() const noexcept { return n_; }
```

- **What:** число замеров в кольце.
- **Low-level:** чтение счётчика, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::motion::MotionTrack::Last`

```cpp
TrackSample Last() const noexcept {
```

- **What:** последний замер (пусто — нулевой TrackSample).
- **Low-level:** чтение хвоста, ни во что не lowers.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::motion::MotionTrack::Velocity`

```cpp
WorldVec Velocity() const noexcept {
```

- **What:** МНК-наклон скорости по осям (две точки/нулевой разброс времени —
- **Low-level:** арифметика по кольцу, ни во что не lowers.
- **Cost:** O(hist); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(hist); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::motion::MotionTrack::Speed`

```cpp
float Speed() const noexcept {
```

- **What:** модуль плоской скорости (длина МНК-вектора).
- **Low-level:** fn::Sqrt, ни во что не lowers.
- **Cost:** один корень; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один корень; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::motion::MotionTrack::TurnRate`

```cpp
float TurnRate() const noexcept {
```

- **What:** угловая скорость между двумя последними сегментами (|dPsi|/dt;
- **Low-level:** fn::Atan2 + WrapPi, ни во что не lowers.
- **Cost:** без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций.
- **Source:** —
- **Since:** —

## `dota::motion::MotionTrack::Clear`

```cpp
void Clear() noexcept { n_ = 0u; }
```

- **What:** сбросить трек (юнит сменился/нерелевантен).
- **Low-level:** сброс счётчика, ни во что не lowers.
- **Cost:** нет.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** нет.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).