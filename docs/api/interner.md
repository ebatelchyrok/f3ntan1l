# API: `sdk/include/fn/interner.hpp`

## `fn::Interner::Eq`

```cpp
bool Eq(const Span& s, std::string_view v) const noexcept {
```

- **What:** What: compare an interned span with a view.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase.

## `fn::Interner::Rehash`

```cpp
void Rehash(size_t cap) {
```

- **What:** What: grow and rebuild the id table.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase.

## `fn::Interner::Intern`

```cpp
uint32_t Intern(std::string_view v) {
```

- **What:** What: id for a string, inserting it on first sight.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase.

## `fn::Interner::Find`

```cpp
uint32_t Find(std::string_view v) const noexcept {
```

- **What:** What: id of a string without inserting (0 when absent).
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase.

## `fn::Interner::Name`

```cpp
std::string_view Name(uint32_t id) const noexcept {
```

- **What:** What: string for an id (empty when unknown).
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase.

## `fn::Interner::Size`

```cpp
size_t Size() const noexcept { return spans_.size(); }
```

- **What:** What: number of stored elements.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase.
