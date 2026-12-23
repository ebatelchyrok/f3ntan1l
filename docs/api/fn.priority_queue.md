# API: `sdk/include/fn/priority_queue.hpp`

## `fn::PriorityQueue::SiftUp`

```cpp
void SiftUp(size_t i) {
```

- **What:** What: restore heap order upwards.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::PriorityQueue::SiftDown`

```cpp
void SiftDown(size_t i) {
```

- **What:** What: restore heap order downwards.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::PriorityQueue::Size`

```cpp
size_t Size() const noexcept { return h_.size(); }
```

- **What:** What: number of stored elements.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::PriorityQueue::Clear`

```cpp
void Clear() { while (h_.size()) h_.Pop(); }
```

- **What:** What: remove all elements.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::PriorityQueue::Push`

```cpp
void Push(T v) {
```

- **What:** What: insert an element.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::PriorityQueue::Top`

```cpp
const T& Top() const noexcept {
```

- **What:** What: greatest element (queue must be non-empty).
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::PriorityQueue::Pop`

```cpp
Option<T> Pop() {
```

- **What:** What: remove and return the greatest element.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).