# API: `sdk/include/dota/entity_map.hpp`

## `dota::EntityMap::Slot::ValPtr`

```cpp
V* ValPtr() noexcept { return reinterpret_cast<V*>(val_buf); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Slot::ValPtr`

```cpp
const V* ValPtr() const noexcept { return reinterpret_cast<const V*>(val_buf); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::NextPow2`

```cpp
static constexpr uint32_t NextPow2(size_t n) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::InitialCap`

```cpp
static constexpr uint32_t InitialCap() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::HashIndex`

```cpp
static constexpr uint32_t HashIndex(uint32_t idx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::AssignVal`

```cpp
static void AssignVal(V& dst, V&& src) noexcept( std::is_move_assignable_v<V> ? std::is_nothrow_move_assignable_v<V> : std::is_nothrow_move_constructible_v<V>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Rehash`

```cpp
void Rehash(uint32_t new_cap) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::FindSlot`

```cpp
Slot* FindSlot(Handle h) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::ProbeSlot`

```cpp
uint32_t ProbeSlot(Handle h, bool& out_same_index, bool& out_same_handle) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::EmplaceNewSlot`

```cpp
template <typename... VArgs> V& EmplaceNewSlot(uint32_t pos, Handle h, VArgs&&... args) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Reserve`

```cpp
void Reserve(size_t min_entries) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Insert`

```cpp
bool Insert(CEntity ent, V val) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::InsertOrAssign`

```cpp
V& InsertOrAssign(CEntity ent, V val) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Find`

```cpp
V* Find(CEntity ent) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Find`

```cpp
const V* Find(CEntity ent) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Get`

```cpp
fn::Option<V> Get(CEntity ent) const noexcept(std::is_nothrow_copy_constructible_v<V>) requires std::is_copy_constructible_v<V> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Contains`

```cpp
bool Contains(CEntity ent) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Remove`

```cpp
bool Remove(CEntity ent) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Size`

```cpp
uint32_t Size() const noexcept { return count_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Capacity`

```cpp
uint32_t Capacity() const noexcept { return cap_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::Empty`

```cpp
bool Empty() const noexcept { return count_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::ForEach`

```cpp
template <typename FnT> EntityMap& ForEach(FnT&& fn) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::EntityMap::ForEach`

```cpp
template <typename FnT> const EntityMap& ForEach(FnT&& fn) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
