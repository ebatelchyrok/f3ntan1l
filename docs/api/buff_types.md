# API: `sdk/include/dota/buff_types.hpp`

## `dota::tags_detail::FindStateSource`

```cpp
inline constexpr const StateSourceRow *FindStateSource(BuffId id) noexcept {
```

- **What:** What: reference source row for a buff id, or null when no row names it.
- **Low-level:** Low-level: linear scan of kStateSources; pure header code.
- **Cost:** Cost: no allocation, no verbs, no locks; O(rows) comparisons.
- **Thread:** Thread: any thread, any tick phase.

## `dota::tags_detail::SourceStates`

```cpp
inline constexpr StateSet SourceStates(BuffId id) noexcept {
```

- **What:** What: states the reference row attributes to a buff (empty when unknown).
- **Low-level:** Low-level: FindStateSource; pure header code.
- **Cost:** Cost: no allocation, no verbs, no locks.
- **Thread:** Thread: any thread, any tick phase.
