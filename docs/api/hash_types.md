# API: `sdk/include/fn/hash_types.hpp`

## `fn::SchemaHash::FromRaw`

```cpp
static constexpr SchemaHash FromRaw(uint32_t v) noexcept {
```

- **What:** What: wrap an engine schema hash obtained from the host or the dumper IR.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase.
