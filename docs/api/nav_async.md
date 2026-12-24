# API: `sdk/include/dota/nav_async.hpp`

## `dota::nav::SolveSender`

```cpp
template <size_t Cap> auto SolveSender(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, SolveScratch sc, Path<Cap> &out) noexcept {
```

- **What:** What: walk route as a worker-bound sender (O-16 always-async-on-worker).
- **Low-level:** Low-level: Schedule(WorkerPool()) + Then(Solve into caller-owned out),
- **Cost:** sender value is the cost itself, a failed route surfaces as the wire Cost: one pool hop + one sync solve; no allocation.
- **Thread:** Thread: submit on any thread; the solve runs on a pool worker. Snapshot

## `dota::nav::SolveWithEdgesSender`

```cpp
template <size_t Cap> auto SolveWithEdgesSender(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, Mobility m, SolveScratch sc, Path<Cap> &out, fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) noexcept {
```

- **What:** What: walk + ability-edges route as a worker-bound sender (O-16).
- **Low-level:** Low-level: Schedule(WorkerPool()) + Then(SolveWithEdges into caller-owned
- **Cost:** cost itself (Then unwraps the Result); a failed route is the wire error. Cost: one pool hop + (1 + ready edges) sync solves; no allocation.
- **Thread:** Thread: submit on any thread; the solve runs on a pool worker. Snapshot

## `dota::nav::SolveHierarchicalSender`

```cpp
template <size_t Cap> auto SolveHierarchicalSender(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, uint32_t stride, SolveScratch sc, Path<Cap> &out) noexcept {
```

- **What:** What: hierarchical route as a worker-bound sender (O-16 HPA*-lite).
- **Low-level:** Low-level: Schedule(WorkerPool()) + Then(SolveHierarchical into
- **Cost:** value is the cost itself (Then unwraps the Result); a failed route is Cost: one pool hop + coarse solve + one fine solve per leg; no allocation.
- **Thread:** Thread: submit on any thread; the solve runs on a pool worker. Snapshot

## `dota::nav::SolveAsync`

```cpp
template <size_t Cap> dota::Task<Path<Cap>> SolveAsync(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, SolveScratch sc) {
```

- **What:** What: walk route as an inline Task<Path> coroutine (O-16 Task vocabulary).
- **Low-level:** Low-level: sync Solve, co_returned; no verbs, no awaits, no allocation lives only in the Sender family below — step this Task on a pool worker
- **Cost:** Cost: one sync solve when stepped; snapshot/scratch ride in the frame
- **Thread:** beyond the coroutine frame. Never hops threads by itself: co_await over Thread: stepping thread (inline, no hop). Empty path (n == 0) means

## `dota::nav::SolveWithEdgesAsync`

```cpp
template <size_t Cap> dota::Task<Path<Cap>> SolveWithEdgesAsync(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, Mobility m, SolveScratch sc, fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) {
```

- **What:** What: walk + ability-edges route as an inline Task<Path> coroutine (O-16).
- **Low-level:** Low-level: sync SolveWithEdges, co_returned; no verbs, no awaits. Inline
- **Cost:** Cost: (1 + ready edges) sync solves when stepped.
- **Thread:** Thread: stepping thread (inline, no hop). Empty path (n == 0) means

## `dota::nav::SolveHierarchicalAsync`

```cpp
template <size_t Cap> dota::Task<Path<Cap>> SolveHierarchicalAsync(NavSnapshot s, CellPos from, CellPos goal, SolveOpts o, uint32_t stride, SolveScratch sc) {
```

- **What:** What: hierarchical route as an inline Task<Path> coroutine (O-16 HPA*).
- **Low-level:** Low-level: sync SolveHierarchical, co_returned; no verbs, no awaits.
- **Cost:** Cost: coarse solve + one fine solve per leg when stepped.
- **Thread:** Thread: stepping thread (inline, no hop). Empty path (n == 0) means

## `dota::nav::EtaAsync`

```cpp
template <size_t Cap> dota::Task<fn::Estimate<Duration>> EtaAsync(const Path<Cap> &path, Speed speed, float danger) {
```

- **What:** What: route ETA as a Task<Estimate> coroutine (O-17 Estimate vocabulary).
- **Low-level:** Low-level: sync EtaForRoute, co_returned; O(1), no verbs, no awaits.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any.
