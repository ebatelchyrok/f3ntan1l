# API: `sdk/include/fn/flat_map.hpp`

## `fn::FlatMap::Bump`

```cpp
void Bump() noexcept { ++mut_; }
```

- **What:** What: bump the mutation generation after a mutating op.
- **Low-level:** Low-level: counter increment, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only.

## `fn::FlatMap::HashKey`

```cpp
static uint64_t HashKey(const K& k) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Rehash`

```cpp
void Rehash(uint32_t new_cap) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::ProbeForInsert`

```cpp
uint32_t ProbeForInsert(const K& key, bool& out_found) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::InitSlot`

```cpp
template <typename... VArgs> V& InitSlot(uint32_t target, const K& key, VArgs&&... args) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::BasicIterator::SkipEmpty`

```cpp
void SkipEmpty() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::BasicIterator::Check`

```cpp
void Check() const noexcept {
```

- **What:** What: trap on use after the map was mutated.
- **Low-level:** Low-level: generation compare, no host verbs.
- **Cost:** Cost: one branch, no locks.
- **Thread:** Thread: owning thread only.

## `fn::FlatMap::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::InsertOrAssign`

```cpp
V& InsertOrAssign(const K& key, V val) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::GetOrInsert`

```cpp
V& GetOrInsert(const K& key, V default_val) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::begin`

```cpp
Iterator begin() noexcept { return Iterator(buckets_, cap_, 0, this); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::end`

```cpp
Iterator end() noexcept { return Iterator(buckets_, cap_, cap_, this); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::begin`

```cpp
ConstIterator begin() const noexcept { return ConstIterator(buckets_, cap_, 0, this); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::end`

```cpp
ConstIterator end() const noexcept { return ConstIterator(buckets_, cap_, cap_, this); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::cbegin`

```cpp
ConstIterator cbegin() const noexcept { return ConstIterator(buckets_, cap_, 0, this); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::cend`

```cpp
ConstIterator cend() const noexcept { return ConstIterator(buckets_, cap_, cap_, this); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::ForEach`

```cpp
template <typename FnT> const FlatMap& ForEach(FnT&& fn) const noexcept( std::is_invocable_v<FnT, const K&, const V&> ? std::is_nothrow_invocable_v<FnT, const K&, const V&> : std::is_nothrow_invocable_v<FnT, ConstEntry>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Find`

```cpp
V* Find(const K& key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Find`

```cpp
const V* Find(const K& key) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Contains`

```cpp
bool Contains(const K& key) const noexcept { return Find(key) != nullptr; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Remove`

```cpp
bool Remove(const K& key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::GetOr`

```cpp
V GetOr(const K& key, V fallback) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Reserve`

```cpp
void Reserve(uint32_t min_cap) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::EraseIf`

```cpp
template <typename Pred> uint32_t EraseIf(Pred&& pred) noexcept( std::is_nothrow_invocable_v<Pred, const K&, V&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Size`

```cpp
uint32_t Size() const noexcept { return count_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Len`

```cpp
uint32_t Len() const noexcept { return count_; }
```

- **What:** What: live entry count, fn spelling.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::FlatMap::At`

```cpp
Option<V*> At(const K& key) noexcept {
```

- **What:** What: checked value access, empty Option when the key is missing.
- **Low-level:** Low-level: open-addressing probe, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only.

## `fn::FlatMap::At`

```cpp
Option<const V*> At(const K& key) const noexcept {
```

- **What:** What: checked const value access, empty Option when the key is missing.
- **Low-level:** Low-level: open-addressing probe, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: any thread while the map is not mutated.

## `fn::FlatMap::Mutation`

```cpp
uint32_t Mutation() const noexcept { return mut_; }
```

- **What:** What: mutation generation, bumps on every mutating op.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::FlatMap::Empty`

```cpp
bool Empty() const noexcept { return count_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FlatMap::Capacity`

```cpp
uint32_t Capacity() const noexcept { return cap_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
