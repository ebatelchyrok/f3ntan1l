# API: `sdk/include/fn/fixed_string.hpp`

## `fn::FixedString::size`

```cpp
static constexpr size_t size() noexcept { return N; }
```

- **What:** What: length without the terminator.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::FixedString::empty`

```cpp
static constexpr bool empty() noexcept { return N == 0; }
```

- **What:** What: true for zero length.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::FixedString::data`

```cpp
constexpr const char* data() const noexcept { return value; }
```

- **What:** What: character pointer.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::FixedString::c_str`

```cpp
constexpr const char* c_str() const noexcept { return value; }
```

- **What:** What: NUL-terminated character pointer.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::FixedString::View`

```cpp
constexpr std::string_view View() const noexcept { return {value, N}; }
```

- **What:** What: string_view over the characters.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::FixedString::Fnv32`

```cpp
constexpr uint32_t Fnv32() const noexcept { return Fnv1a32(View()); }
```

- **What:** What: 32-bit FNV-1a of the string.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::FixedString::Fnv64`

```cpp
constexpr uint64_t Fnv64() const noexcept { return Fnv1a64(View()); }
```

- **What:** What: 64-bit FNV-1a of the string.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::FixedString`

```cpp
template <size_t N> FixedString(const char (&)[N]) -> FixedString<N - 1>;
```

- **What:** What: deduction guide: N is the literal length without the terminator.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).