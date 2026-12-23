# API: `sdk/include/fn/fn_ref.hpp`

## `fn::FnRef`

```cpp
template <typename R, typename... Args> FnRef(R (*)(Args...)) -> FnRef<R(Args...)>;
```

- **What:** What: deduction guide for plain function pointers.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::UniqueFunction::GetVTable`

```cpp
template <typename D> static const VTable* GetVTable() noexcept {
```

- **What:** What: shared vtable for one stored callable type.
- **Low-level:** Low-level: function-local static, no host verbs.
- **Cost:** Cost: no allocations, no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::UniqueFunction::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: drop the target when one is held.
- **Low-level:** Low-level: vtable destroy plus one policy Free, no host verbs.
- **Cost:** Cost: O(1) plus one T destructor, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) plus one T destructor, no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).