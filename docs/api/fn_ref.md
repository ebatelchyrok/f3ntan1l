# API: `sdk/include/fn/fn_ref.hpp`

## `fn::FnRef`

```cpp
template <typename R, typename... Args> FnRef(R (*)(Args...)) -> FnRef<R(Args...)>;
```

- **What:** What: deduction guide for plain function pointers.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations, no locks.
- **Thread:** Thread: any thread, any tick phase.
