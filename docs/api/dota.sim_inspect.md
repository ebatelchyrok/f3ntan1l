# API: `sdk/include/dota/sim_inspect.hpp`

## `dota::sim::BranchVerdictName`

```cpp
constexpr std::string_view BranchVerdictName(BranchVerdict v) noexcept {
```

- **What:** имя причины для лога и оверлея отладчика (W-15).
- **Low-level:** таблица литералов, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::InspectSearch`

```cpp
inline BranchTree InspectSearch(const SearchState& st) noexcept {
```

- **What:** срез дерева поиска: варианты, значения, причины выбора (W-15).
- **Low-level:** ComboPlan/PlanHash + сканы таблиц состояния, вербов нет.
- **Cost:** O(комбинаций x (план + refine-набор + dedupe-таблица + дубликаты)), без аллокаций и локов.
- **Thread:** owning thread поиска (SearchState — не shared).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(комбинаций x (план + refine-набор + dedupe-таблица + дубликаты)), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::FindBranch`

```cpp
inline const BranchView* FindBranch(const BranchTree& tree, uint64_t plan_hash) noexcept {
```

- **What:** вид ветви по хешу плана; nullptr — такого варианта в дереве нет.
- **Low-level:** линейный скан видов, вербов нет.
- **Cost:** O(ветвей дерева), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(ветвей дерева), без аллокаций и локов.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).