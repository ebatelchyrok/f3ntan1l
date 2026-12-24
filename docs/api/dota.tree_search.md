# API: `sdk/include/dota/tree_search.hpp`

## `dota::tree::InitMcts`

```cpp
inline Mcts InitMcts(const sim::World &root, const sim::SearchParams &p, const sim::SearchConfig &cfg, const TreeCfg &tcfg) noexcept {
```

- **What:** What: стартует MCTS на копии корня (I-12): руки — первые комбинации
- **Low-level:** Low-level: копии + ComboTotal/ComboPlan, вербов нет.
- **Cost:** Cost: копия корня (8 КиБ) + O(ветви), без аллокаций и локов.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия корня (8 КиБ) + O(ветви), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::tree::MctsStep`

```cpp
inline bool MctsStep(Mcts &st, uint32_t budget_nodes) noexcept {
```

- **What:** What: порция прокруток MCTS (I-12/I-19): выбор руки по UCT (невиданные —
- **Low-level:** Low-level: Fork/ApplyPlan/ApplyEnemyBehavior/Advance + ScoreCard, вербов нет.
- **Cost:** Cost: O(budget x (строки + strikes)) на промахах кэша, без аллокаций и локов.
- **Thread:** Thread: owning thread (Reflex-контекст не блокируется: шаг ограничен). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(budget x (строки + strikes)) на промахах кэша, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::tree::MctsBest`

```cpp
inline TreeBest MctsBest(const Mcts &st) noexcept {
```

- **What:** What: лучший ответ MCTS в любой момент (I-19 anytime): валиден после первой
- **Low-level:** Low-level: копия результата, вербов нет.
- **Cost:** Cost: копия плана (~100 Б), без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия плана (~100 Б), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::tree::MctsNextTick`

```cpp
inline void MctsNextTick(Mcts &st, const sim::World &fresh) noexcept {
```

- **What:** What: продолжение между тиками (I-21): корень заменяется свежим, кэш
- **Low-level:** Low-level: копия корня (8 КиБ) + сброс счётчиков тика, вербов нет.
- **Cost:** Cost: копия корня, без аллокаций и локов.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия корня, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::tree::InitMinimax`

```cpp
inline Minimax InitMinimax(const sim::World &root, const sim::SearchParams &p, const sim::SearchConfig &cfg, const TreeCfg &tcfg) noexcept {
```

- **What:** What: стартует minimax на копии корня (I-12): копии входов, комбинации
- **Low-level:** Low-level: копии + ComboTotal, вербов нет.
- **Cost:** Cost: копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия корня (8 КиБ) + O(own_count), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::tree::MinimaxStep`

```cpp
inline bool MinimaxStep(Minimax &st, uint32_t budget_nodes) noexcept {
```

- **What:** What: кусок minimax до budget_nodes промахов листьев (I-12/I-19): промах —
- **Low-level:** Low-level: TreeMaxNode (форки + ApplyPlan/ApplyEnemyBehavior/Advance),
- **Cost:** Cost: O(промахов ≤ budget x (строки + strikes)) + рекурсия глубины ≤ 4,
- **Thread:** Thread: owning thread (Reflex-контекст не блокируется: шаг ограничен). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(промахов ≤ budget x (строки + strikes)) + рекурсия глубины ≤ 4,
- **Source:** —
- **Since:** build 11300839

## `dota::tree::MinimaxBest`

```cpp
inline TreeBest MinimaxBest(const Minimax &st) noexcept {
```

- **What:** What: лучший ответ minimax в любой момент (I-19 anytime): валиден после
- **Low-level:** Low-level: копия результата, вербов нет.
- **Cost:** Cost: копия плана (~100 Б), без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия плана (~100 Б), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::tree::MinimaxNextTick`

```cpp
inline void MinimaxNextTick(Minimax &st, const sim::World &fresh) noexcept {
```

- **What:** What: продолжение между тиками (I-21): корень заменяется свежим, таблица
- **Low-level:** Low-level: копия корня (8 КиБ) + сброс счётчиков тика, вербов нет.
- **Cost:** Cost: копия корня, без аллокаций и локов.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия корня, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).