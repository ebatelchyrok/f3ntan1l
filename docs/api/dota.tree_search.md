# API: `sdk/include/dota/tree_search.hpp`

## `dota::tree::InitMcts`

```cpp
inline Mcts InitMcts(const sim::World &root, const sim::SearchParams &p, const sim::SearchConfig &cfg, const TreeCfg &tcfg) noexcept {
```

- **What:** стартует MCTS на копии корня (I-12): руки — первые комбинации перечисления (кап kMaxTreeBranch), статистика нулевая, кэш пуст, срок — по часам (нет часов — только max_nodes через счётчик evals).
- **Low-level:** копии + ComboTotal/ComboPlan, вербов нет.
- **Cost:** копия корня (8 КиБ) + O(ветви), без аллокаций и локов.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия корня (8 КиБ) + O(ветви), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::tree::MctsStep`

```cpp
inline bool MctsStep(Mcts &st, uint32_t budget_nodes) noexcept {
```

- **What:** порция прокруток MCTS (I-12/I-19): выбор руки по UCT (невиданные — первыми по порядку), сэмпл — детерминированный цикл visits % runs (Perfect — все сэмплы за визит, в статистику идёт минимум); повторная оценка — из кэша (счётчик hits, бюджет визита тратится); Best обновляется строгим максимумом (равенство — первому). Итог — true, пока есть фронт (конвенция sim_search): шаг выполнил хотя бы один визит, остался запас max_nodes/срок, и либо evals вырос, либо в тике остались руки без визитов (статистика тика ещё строится из хитов); насыщенный кэш при покрытых руках — ложь, и чанкованный while завершается.
- **Low-level:** Fork/ApplyPlan/ApplyEnemyBehavior/Advance + ScoreCard, вербов нет.
- **Cost:** O(budget x (строки + strikes)) на промахах кэша, без аллокаций и локов.
- **Thread:** owning thread (Reflex-контекст не блокируется: шаг ограничен).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Free — O(budget x (строки + strikes)) на промахах кэша, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::tree::MctsBest`

```cpp
inline TreeBest MctsBest(const Mcts &st) noexcept {
```

- **What:** лучший ответ MCTS в любой момент (I-19 anytime): валиден после первой прокрутки; evals — число симуляций к этому моменту.
- **Low-level:** копия результата, вербов нет.
- **Cost:** копия плана (~100 Б), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия плана (~100 Б), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::tree::MctsNextTick`

```cpp
inline void MctsNextTick(Mcts &st, const sim::World &fresh) noexcept {
```

- **What:** продолжение между тиками (I-21): корень заменяется свежим, кэш оценок и статистика рук сохраняются как приор (ключи без хеша корня — старые записи доступны, пока их не вытеснило кольцо), сбрасываются только Best и счётчики тика, срок обновляется.
- **Low-level:** копия корня (8 КиБ) + сброс счётчиков тика, вербов нет.
- **Cost:** копия корня, без аллокаций и локов.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия корня, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::tree::InitMinimax`

```cpp
inline Minimax InitMinimax(const sim::World &root, const sim::SearchParams &p, const sim::SearchConfig &cfg, const TreeCfg &tcfg) noexcept {
```

- **What:** стартует minimax на копии корня (I-12): копии входов, комбинации капаются ветвью (первые по порядку), таблица/киллеры/порядок чистые, глубина ограничена kMaxTreeDepth, срок — по часам.
- **Low-level:** копии + ComboTotal, вербов нет.
- **Cost:** копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::tree::MinimaxStep`

```cpp
inline bool MinimaxStep(Minimax &st, uint32_t budget_nodes) noexcept {
```

- **What:** кусок minimax до budget_nodes промахов листьев (I-12/I-19): промах — симуляция, попадание в кэш — бесплатно (ни evals, ни бюджет не тратит, иначе чанкованный while с малым бюджетом топчется на хитах первых комбинаций и не прогрессирует); итеративное углубление 1..max_depth на фиксированной сетке срезов; каждая глубина строит свой argmax с нуля (значения разных глубин несравнимы — горизонт d·срез; старшая начатая глубина заменяет младшую, а не максимизируется с ней); частичная глубина фиксирует готовые комбинации этой глубины, остальные пропускаются; пустая глубина (ни одной готовой комбинации) Best не трогает; итог — true, пока углубление не завершено И остался запас max_nodes/срок (конвенция
- **Low-level:** TreeMaxNode (форки + ApplyPlan/ApplyEnemyBehavior/Advance), вербов нет.
- **Cost:** O(промахов ≤ budget x (строки + strikes)) + рекурсия глубины ≤ 4, без аллокаций; хиты бесплатны — шаг с одними хитами обходит дерево целиком.
- **Thread:** owning thread (Reflex-контекст не блокируется: шаг ограничен).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(промахов ≤ budget x (строки + strikes)) + рекурсия глубины ≤ 4, без аллокаций; хиты бесплатны — шаг с одними хитами обходит дерево целиком.
- **Source:** —
- **Since:** —

## `dota::tree::MinimaxBest`

```cpp
inline TreeBest MinimaxBest(const Minimax &st) noexcept {
```

- **What:** лучший ответ minimax в любой момент (I-19 anytime): валиден после первой оценённой комбинации (глубина 1 уже даёт полный ответ, старшая начатая глубина его заменяет — значения глубин несравнимы); evals — число симуляций к этому моменту.
- **Low-level:** копия результата, вербов нет.
- **Cost:** копия плана (~100 Б), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия плана (~100 Б), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::tree::MinimaxNextTick`

```cpp
inline void MinimaxNextTick(Minimax &st, const sim::World &fresh) noexcept {
```

- **What:** продолжение между тиками (I-21): корень заменяется свежим, таблица транспозиций/кэш листьев, порядок ходов и киллеры сохраняются (ключи без хеша корня — старые записи доступны, пока их не вытеснило кольцо), углубление начинается заново (дешёво — листья берутся из кэша), лучший ответ переоценивается, срок обновляется.
- **Low-level:** копия корня (8 КиБ) + сброс счётчиков тика, вербов нет.
- **Cost:** копия корня, без аллокаций и локов.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия корня, без аллокаций и локов.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).