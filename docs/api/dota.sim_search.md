# API: `sdk/include/dota/sim_search.hpp`

## `dota::sim::float`

```cpp
using ScoreFn = float (*)(const World &w, const ScoreCtx &ctx) noexcept;
```

- **What:** What: подключаемая функция оценки ветви (W-08): число, выше — лучше.
- **Low-level:** Low-level: прямой вызов указателя, вербов нет.
- **Cost:** Cost: вызов, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** вызов, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::Outcome::Confidence`

```cpp
constexpr float Confidence() const noexcept {
```

- **What:** What: доверие к оценке (1 минус доля неизвестного, в [0, 1]).
- **Low-level:** Low-level: арифметика с зажимом, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ScoreCard::Evaluate`

```cpp
float Evaluate(const World &w, const ScoreCtx &ctx) const noexcept {
```

- **What:** What: взвешенная сумма слагаемых (пустые fn пропускаются).
- **Low-level:** Low-level: цикл по слагаемым, вербов нет.
- **Cost:** Cost: O(слагаемых), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слагаемых), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ClampEnemyTuning`

```cpp
inline EnemyTuning ClampEnemyTuning(const EnemyTuning &t) noexcept {
```

- **What:** What: санация тюнинга врага (пороги — в [0, 1], attack/flee упорядочены,
- **Low-level:** Low-level: арифметика через detail::Clamp01, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ScoreKill`

```cpp
inline float ScoreKill(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** What: цель мертва (1) или нет (0); плохой индекс — 0.
- **Low-level:** Low-level: чтение строки, вербов нет.
- **Cost:** Cost: O(дельт) поиск, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ScoreHpLeft`

```cpp
inline float ScoreHpLeft(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** What: доля hp своего юнита me в [0, 1]; плохой индекс — 0.
- **Low-level:** Low-level: чтение строки, вербов нет.
- **Cost:** Cost: O(дельт) поиск, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ScoreManaLeft`

```cpp
inline float ScoreManaLeft(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** What: доля маны своего юнита me в [0, 1]; плохой индекс — 0.
- **Low-level:** Low-level: чтение строки, вербов нет.
- **Cost:** Cost: O(дельт) поиск, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ScoreDamage`

```cpp
inline float ScoreDamage(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** What: доля урона по цели от hp до ветви в [0, 1]; плохой индекс или
- **Low-level:** Low-level: чтение строки, вербов нет.
- **Cost:** Cost: O(дельт) поиск, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ScoreRisk`

```cpp
inline float ScoreRisk(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** What: риск своих: 1 минус минимальная доля hp (мёртвый — 0); своих нет — 0.
- **Low-level:** Low-level: проход по своим, вербов нет.
- **Cost:** Cost: O(own_count), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(own_count), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ScoreSurvival`

```cpp
inline float ScoreSurvival(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** What: доля живых своих; своих нет — 1 (потерь нет).
- **Low-level:** Low-level: проход по своим, вербов нет.
- **Cost:** Cost: O(own_count), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(own_count), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ScoreReach`

```cpp
inline float ScoreReach(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** What: близость me к якорю: anchor_range > 0 — 1 минус доля дистанции,
- **Low-level:** Low-level: чтение двух позиций, вербов нет.
- **Cost:** Cost: O(дельт) поиск, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::GoalTargetDead`

```cpp
inline bool GoalTargetDead(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** What: цель мертва (предикат успеха для chance по умолчанию).
- **Low-level:** Low-level: ScoreKill >= 1, вербов нет.
- **Cost:** Cost: O(дельт) поиск, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ApplyEnemyBehavior`

```cpp
inline void ApplyEnemyBehavior(World &w, const uint32_t *own, uint32_t own_count, uint8_t own_team, const EnemyModel &m, uint64_t seed) noexcept {
```

- **What:** What: приказы врага внутри ветви по модели (W-06): детерминированный обход
- **Low-level:** Low-level: MoveTo/Attack (+ хук), вербов в игру нет.
- **Cost:** Cost: O(строки), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ApplyPlan`

```cpp
inline bool ApplyPlan(World &w, const Plan &p) noexcept {
```

- **What:** What: приказы плана внутри ветви (W-07/W-13): Move/Attack/Cast по строкам;
- **Low-level:** Low-level: MoveTo/Attack/Cast, вербов в игру нет.
- **Cost:** Cost: O(шагов), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(шагов), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::ApplyPlanChecked`

```cpp
inline bool ApplyPlanChecked(World &w, const Plan &p, const uint32_t *own, uint32_t own_count) noexcept {
```

- **What:** What: приказы плана только своих юнитов (W-13, граница ветви/игры): шаги
- **Low-level:** Low-level: IsOwn + MoveTo/Attack/Cast, вербов в игру нет.
- **Cost:** Cost: O(шагов x own_count), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(шагов x own_count), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::PlanOwnSteps`

```cpp
inline uint32_t PlanOwnSteps(const Plan &p, const uint32_t *own, uint32_t own_count, PlanStep *out, uint32_t cap) noexcept {
```

- **What:** What: шаги плана только своих юнитов (W-13, конверсия в ордера M-02):
- **Low-level:** Low-level: IsOwn + копии шагов, вербов нет.
- **Cost:** Cost: O(шагов x own_count), без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(шагов x own_count), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::PlanTagHash`

```cpp
inline Hash32 PlanTagHash(const Plan &p) noexcept {
```

- **What:** What: origin-штамп плана для конвейера ордеров M-02 (W-13): свёртка хеша
- **Low-level:** Low-level: PlanHash + свёртка XOR, вербов нет.
- **Cost:** Cost: O(шагов), без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(шагов), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::BuildJointPlans`

```cpp
inline uint32_t BuildJointPlans(const uint32_t *own, uint32_t own_count, const UnitOptions *per_unit, Plan *out, uint32_t cap) noexcept {
```

- **What:** What: совместные планы из вариантов по юнитам (W-07, декомпозиция): смешанная
- **Low-level:** Low-level: ComboPlan по порядку, вербов нет.
- **Cost:** Cost: O(cap x own_count), без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(cap x own_count), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::InitSearch`

```cpp
inline SearchState InitSearch(const World &root, const SearchParams &p, const SearchConfig &cfg) noexcept {
```

- **What:** What: стартует поиск на копии корня (W-09): копирует входы, считает combos
- **Low-level:** Low-level: копии + ComboTotal, вербов нет.
- **Cost:** Cost: копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::SearchTimedOut`

```cpp
inline bool SearchTimedOut(const SearchState &st) noexcept {
```

- **What:** What: истёк ли срок поиска при незавершённом фронте (положительный путь
- **Low-level:** Low-level: чтение часов через HasClock-сторож, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::SearchStep`

```cpp
inline bool SearchStep(SearchState &st, uint32_t budget_nodes) noexcept {
```

- **What:** What: кусок поиска до budget_nodes узлов (W-09/W-10): сначала recheck после
- **Low-level:** Low-level: EvalCombo + отбор вставки, вербов нет.
- **Cost:** Cost: O(budget x (строки + strikes)), без аллокаций и локов.
- **Thread:** Thread: owning thread (Reflex-контекст не блокируется: шаг ограничен). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(budget x (строки + strikes)), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::SearchBest`

```cpp
inline SearchResult SearchBest(const SearchState &st) noexcept { return st.best; }
```

- **What:** What: лучший найденный ответ в любой момент (W-09 anytime): валиден после
- **Low-level:** Low-level: копия результата, вербов нет.
- **Cost:** Cost: копия плана (~100 Б), без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия плана (~100 Б), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::SearchNextTick`

```cpp
inline void SearchNextTick(SearchState &st, const World &fresh) noexcept {
```

- **What:** What: продолжение между тиками (W-10): корень заменяется свежим, таблицы
- **Low-level:** Low-level: копии + сброс счётчиков, вербов нет.
- **Cost:** Cost: копия корня (8 КиБ), без аллокаций и локов.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия корня (8 КиБ), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).