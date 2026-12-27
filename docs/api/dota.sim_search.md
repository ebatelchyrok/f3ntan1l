# API: `sdk/include/dota/sim_search.hpp`

## `dota::sim::float`

```cpp
using ScoreFn = float (*)(const World &w, const ScoreCtx &ctx) noexcept;
```

- **What:** подключаемая функция оценки ветви (W-08): число, выше — лучше.
- **Low-level:** прямой вызов указателя, вербов нет.
- **Cost:** вызов, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — вызов, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::Outcome::Confidence`

```cpp
constexpr float Confidence() const noexcept {
```

- **What:** доверие к оценке (1 минус доля неизвестного, в [0, 1]).
- **Low-level:** арифметика с зажимом, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ScoreCard::Evaluate`

```cpp
float Evaluate(const World &w, const ScoreCtx &ctx) const noexcept {
```

- **What:** взвешенная сумма слагаемых (пустые fn пропускаются).
- **Low-level:** цикл по слагаемым, вербов нет.
- **Cost:** O(слагаемых), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(слагаемых), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ClampEnemyTuning`

```cpp
inline EnemyTuning ClampEnemyTuning(const EnemyTuning &t) noexcept {
```

- **What:** санация тюнинга врага (пороги — в [0, 1], attack/flee упорядочены, иначе одна ветвь Sampled недостижима; дистанция — неотрицательна).
- **Low-level:** арифметика через detail::Clamp01, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ScoreKill`

```cpp
inline float ScoreKill(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** цель мертва (1) или нет (0); плохой индекс — 0.
- **Low-level:** чтение строки, вербов нет.
- **Cost:** O(дельт) поиск, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ScoreHpLeft`

```cpp
inline float ScoreHpLeft(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** доля hp своего юнита me в [0, 1]; плохой индекс — 0.
- **Low-level:** чтение строки, вербов нет.
- **Cost:** O(дельт) поиск, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ScoreManaLeft`

```cpp
inline float ScoreManaLeft(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** доля маны своего юнита me в [0, 1]; плохой индекс — 0.
- **Low-level:** чтение строки, вербов нет.
- **Cost:** O(дельт) поиск, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ScoreDamage`

```cpp
inline float ScoreDamage(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** доля урона по цели от hp до ветви в [0, 1]; плохой индекс или неположительный базовый hp — 0.
- **Low-level:** чтение строки, вербов нет.
- **Cost:** O(дельт) поиск, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ScoreRisk`

```cpp
inline float ScoreRisk(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** риск своих: 1 минус минимальная доля hp (мёртвый — 0); своих нет — 0.
- **Low-level:** проход по своим, вербов нет.
- **Cost:** O(own_count), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(own_count), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ScoreSurvival`

```cpp
inline float ScoreSurvival(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** доля живых своих; своих нет — 1 (потерь нет).
- **Low-level:** проход по своим, вербов нет.
- **Cost:** O(own_count), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(own_count), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ScoreReach`

```cpp
inline float ScoreReach(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** близость me к якорю: anchor_range > 0 — 1 минус доля дистанции, иначе 1 в радиусе прибытия (<= 1), иначе 0; плохой me — 0.
- **Low-level:** чтение двух позиций, вербов нет.
- **Cost:** O(дельт) поиск, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::GoalTargetDead`

```cpp
inline bool GoalTargetDead(const World &w, const ScoreCtx &ctx) noexcept {
```

- **What:** цель мертва (предикат успеха для chance по умолчанию).
- **Low-level:** ScoreKill >= 1, вербов нет.
- **Cost:** O(дельт) поиск, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ApplyEnemyBehavior`

```cpp
inline void ApplyEnemyBehavior(World &w, const uint32_t *own, uint32_t own_count, uint8_t own_team, const EnemyModel &m, uint64_t seed) noexcept {
```

- **What:** приказы врага внутри ветви по модели (W-06): детерминированный обход по индексам; Passive — ничего; Likely — бегство ниже flee_hp_frac, иначе атака ближайшего своего; Worst — атака самого слабого своего; Sampled — случайная политика из сида; Profile/Custom — хук автора (null — Passive). Союзники (team == own_team, не свои) не трогаются; юниты прочих команд — противник. Тюнинг санируется через ClampEnemyTuning.
- **Low-level:** MoveTo/Attack (+ хук), вербов в игру нет.
- **Cost:** O(строки), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ApplyPlan`

```cpp
inline bool ApplyPlan(World &w, const Plan &p) noexcept {
```

- **What:** приказы плана внутри ветви (W-07/W-13): Move/Attack/Cast по строкам; ложь шага не прерывает остальные; итог — все ли шаги принялись. Своих и чужих не различает (сухой прогон ветви); в игру уходит только отфильтрованное через PlanOwnSteps (см. ApplyPlanChecked).
- **Low-level:** MoveTo/Attack/Cast, вербов в игру нет.
- **Cost:** O(шагов), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(шагов), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::ApplyPlanChecked`

```cpp
inline bool ApplyPlanChecked(World &w, const Plan &p, const uint32_t *own, uint32_t own_count) noexcept {
```

- **What:** приказы плана только своих юнитов (W-13, граница ветви/игры): шаги чужих строк пропускаются (не применяются), итог — false при пропуске или лжи любого шага. Единственный путь применения плана к живой игре — отфильтровать через PlanOwnSteps и отправить ордерами.
- **Low-level:** IsOwn + MoveTo/Attack/Cast, вербов в игру нет.
- **Cost:** O(шагов x own_count), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(шагов x own_count), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::PlanOwnSteps`

```cpp
inline uint32_t PlanOwnSteps(const Plan &p, const uint32_t *own, uint32_t own_count, PlanStep *out, uint32_t cap) noexcept {
```

- **What:** шаги плана только своих юнитов (W-13, конверсия в ордера M-02): пишет шаги с unit из own по порядку, чужие отбрасывает; итог — число записанных шагов. Плагин маппит строки в живые Handle через ветвь и
- **Low-level:** IsOwn + копии шагов, вербов нет.
- **Cost:** O(шагов x own_count), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(шагов x own_count), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::PlanTagHash`

```cpp
inline Hash32 PlanTagHash(const Plan &p) noexcept {
```

- **What:** origin-штамп плана для конвейера ордеров M-02 (W-13): свёртка хеша плана в 32 бита; плагин кладёт её в OrderOpts.tag_hash при orders::Submit, ноль не возвращается (0 — «без origin»).
- **Low-level:** PlanHash + свёртка XOR, вербов нет.
- **Cost:** O(шагов), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(шагов), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::BuildJointPlans`

```cpp
inline uint32_t BuildJointPlans(const uint32_t *own, uint32_t own_count, const UnitOptions *per_unit, Plan *out, uint32_t cap) noexcept {
```

- **What:** совместные планы из вариантов по юнитам (W-07, декомпозиция): смешанная система счисления (юнит 0 — младший разряд), юниты без вариантов — hold; останавливается на cap; итог — число записанных планов.
- **Low-level:** ComboPlan по порядку, вербов нет.
- **Cost:** O(cap x own_count), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(cap x own_count), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::InitSearch`

```cpp
inline SearchState InitSearch(const World &root, const SearchParams &p, const SearchConfig &cfg) noexcept {
```

- **What:** стартует поиск на копии корня (W-09): копирует входы, считает combos (перечисление капается только табличным kMaxCandidates, не бюджетом), пустой ctx.own наследует своих из SearchParams, взводит deadline_at по часам (нет часов — только max_nodes).
- **Low-level:** копии + ComboTotal, вербов нет.
- **Cost:** копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::SearchTimedOut`

```cpp
inline bool SearchTimedOut(const SearchState &st) noexcept {
```

- **What:** истёк ли срок поиска при незавершённом фронте (положительный путь покрыт детерминированно через прошедший deadline_at, живой expiry тестами не гоняется).
- **Low-level:** чтение часов через HasClock-сторож, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::SearchStep`

```cpp
inline bool SearchStep(SearchState &st, uint32_t budget_nodes) noexcept {
```

- **What:** кусок поиска до budget_nodes узлов (W-09/W-10): сначала recheck после NextTick, затем coarse-скан с дедупликацией повторов плана (только движковые политики врага при runs == 1), затем refine лучших на refine_fidelity; комбинация из runs прогонов атомарна (не хватает бюджета или запаса max_nodes — шаг её пропускает без частичного прогресса и overshoot); итог — true, если остался фронт работ. Истёкший срок — ложь (Best забирать, продолжать — через NextTick с новым сроком).
- **Low-level:** EvalCombo + отбор вставки, вербов нет.
- **Cost:** O(budget x (строки + strikes)), без аллокаций и локов.
- **Thread:** owning thread (Reflex-контекст не блокируется: шаг ограничен).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(budget x (строки + strikes)), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::SearchBest`

```cpp
inline SearchResult SearchBest(const SearchState &st) noexcept { return st.best; }
```

- **What:** лучший найденный ответ в любой момент (W-09 anytime): валиден после первого узла (до refine — coarse, refined == false; при refine_top == 0 coarse идёт на refine-точности и refined == true сразу).
- **Low-level:** копия результата, вербов нет.
- **Cost:** копия плана (~100 Б), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия плана (~100 Б), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::SearchNextTick`

```cpp
inline void SearchNextTick(SearchState &st, const World &fresh) noexcept {
```

- **What:** продолжение между тиками (W-10): корень заменяется свежим, таблицы прошлой эпохи сбрасываются, скан продолжается с места остановки (scan_origin — round-robin: тик с малым бюджетом не топчется на префиксе), инкумбент переоценивается первым (Best снова валиден после одного узла), срок обновляется.
- **Low-level:** копии + сброс счётчиков, вербов нет.
- **Cost:** копия корня (8 КиБ), без аллокаций и локов.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия корня (8 КиБ), без аллокаций и локов.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).