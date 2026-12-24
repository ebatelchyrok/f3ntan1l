# API: `sdk/include/fn/type_hash.hpp`

## `fn::TypeId`

```cpp
template <typename T> constexpr uint64_t TypeId() noexcept {
```

- **What:** What: 64-битный идентификатор типа (имя состояния/узла/события без строк).
- **Low-level:** Low-level: FNV-1a от __FUNCSIG__/__PRETTY_FUNCTION__, чистый constexpr.
- **Cost:** Cost: compile time; runtime — константа, без аллокаций.
- **Thread:** Thread: любой (константа времени компиляции).
