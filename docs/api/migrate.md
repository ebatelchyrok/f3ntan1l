# API: `sdk/include/fn/migrate.hpp`

## `fn::Migrator::Apply`

```cpp
static void Apply(const From& from, State& to) noexcept { to = from; }
```

- **What:** What: migrates one stored hop into the live state (same-layout default).
- **Low-level:** Low-level: plain field assignment; specializations replace From and body.
- **Cost:** Cost: one state copy, no allocations, no locks.
- **Thread:** Thread: any thread; runs on the reload path before the first tick.
