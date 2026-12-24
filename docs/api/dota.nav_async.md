# API: `sdk/include/dota/nav_async.hpp`

## `dota::nav::SolveSender`

```cpp
template <size_t Cap> auto SolveSender(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, SolveScratch sc, Path<Cap> &out) noexcept {
```

- **What:** What: walk route as a worker-bound sender (O-16 always-async-on-worker).
- **Low-level:** Low-level: Schedule(WorkerPool()) + Then(Solve into caller-owned out),
- **Cost:** one pool hop + one sync solve; no allocation.
- **Thread:** submit on any thread; the solve runs on a pool worker. Snapshot and scratch travel by value (spans only); the caller keeps the backing cells, scratch storage and out path alive until completion.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one pool hop + one sync solve; no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::SolveWithEdgesSender`

```cpp
template <size_t Cap> auto SolveWithEdgesSender(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, Mobility m, SolveScratch sc, Path<Cap> &out, fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) noexcept {
```

- **What:** What: walk + ability-edges route as a worker-bound sender (O-16).
- **Low-level:** Low-level: Schedule(WorkerPool()) + Then(SolveWithEdges into caller-owned
- **Cost:** one pool hop + (1 + ready edges) sync solves; no allocation.
- **Thread:** submit on any thread; the solve runs on a pool worker. Snapshot and scratch travel by value (spans only); the caller keeps the backing cells, scratch storage and out path alive until completion.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one pool hop + (1 + ready edges) sync solves; no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::SolveHierarchicalSender`

```cpp
template <size_t Cap> auto SolveHierarchicalSender(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, uint32_t stride, SolveScratch sc, Path<Cap> &out) noexcept {
```

- **What:** What: hierarchical route as a worker-bound sender (O-16 HPA*-lite).
- **Low-level:** Low-level: Schedule(WorkerPool()) + Then(SolveHierarchical into
- **Cost:** one pool hop + coarse solve + one fine solve per leg; no allocation.
- **Thread:** submit on any thread; the solve runs on a pool worker. Snapshot and scratch travel by value (spans only); the caller keeps the backing cells, scratch storage and out path alive until completion.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one pool hop + coarse solve + one fine solve per leg; no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::SolveAsync`

```cpp
template <size_t Cap> dota::Task<Path<Cap>> SolveAsync(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, SolveScratch sc) {
```

- **What:** What: walk route as an inline Task<Path> coroutine (O-16 Task vocabulary).
- **Low-level:** Low-level: sync Solve, co_returned; no verbs, no awaits, no allocation
- **Cost:** one sync solve when stepped; snapshot/scratch ride in the frame by value (spans only).
- **Thread:** stepping thread (inline, no hop). Empty path (n == 0) means no route.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Free — one sync solve when stepped; snapshot/scratch ride in the frame by value (spans only).
- **Source:** —
- **Since:** —

## `dota::nav::SolveWithEdgesAsync`

```cpp
template <size_t Cap> dota::Task<Path<Cap>> SolveWithEdgesAsync(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, Mobility m, SolveScratch sc, fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) {
```

- **What:** What: walk + ability-edges route as an inline Task<Path> coroutine (O-16).
- **Low-level:** Low-level: sync SolveWithEdges, co_returned; no verbs, no awaits. Inline
- **Cost:** (1 + ready edges) sync solves when stepped.
- **Thread:** stepping thread (inline, no hop). Empty path (n == 0) means no route.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — (1 + ready edges) sync solves when stepped.
- **Source:** —
- **Since:** —

## `dota::nav::SolveHierarchicalAsync`

```cpp
template <size_t Cap> dota::Task<Path<Cap>> SolveHierarchicalAsync(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, uint32_t stride, SolveScratch sc) {
```

- **What:** What: hierarchical route as an inline Task<Path> coroutine (O-16 HPA*).
- **Low-level:** Low-level: sync SolveHierarchical, co_returned; no verbs, no awaits.
- **Cost:** coarse solve + one fine solve per leg when stepped.
- **Thread:** stepping thread (inline, no hop). Empty path (n == 0) means no route.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — coarse solve + one fine solve per leg when stepped.
- **Source:** —
- **Since:** —

## `dota::nav::EtaAsync`

```cpp
template <size_t Cap> dota::Task<fn::Estimate<Duration>> EtaAsync(const Path<Cap> &path, Speed speed, float danger) {
```

- **What:** What: route ETA as a Task<Estimate> coroutine (O-17 Estimate vocabulary).
- **Low-level:** Low-level: sync EtaForRoute, co_returned; O(1), no verbs, no awaits.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).