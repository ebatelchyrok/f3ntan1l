# API: `sdk/include/dota/config.hpp`

## `dota::config::Toggle::Set`

```cpp
void Set(bool v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Toggle::PullFromWidget`

```cpp
void PullFromWidget() noexcept { value = Get(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Toggle::Snapshot`

```cpp
bool Snapshot() const noexcept { return Get(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Toggle::Restore`

```cpp
void Restore(bool v) noexcept { Set(v); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Slider::ToFloat`

```cpp
static float ToFloat(const U &v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Slider::FromFloat`

```cpp
static U FromFloat(float f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Slider::Get`

```cpp
U Get() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Slider::Set`

```cpp
void Set(U v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Slider::PullFromWidget`

```cpp
void PullFromWidget() noexcept { value = Get(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Slider::Snapshot`

```cpp
Snap Snapshot() const noexcept { return {Get(), min_, max_}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Slider::Restore`

```cpp
void Restore(Snap s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Key::IsActive`

```cpp
bool IsActive() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Key::Snapshot`

```cpp
State Snapshot() const noexcept { return {vk, mode}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Key::Restore`

```cpp
void Restore(State s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Choice::Get`

```cpp
E Get() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Choice::Set`

```cpp
void Set(E v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Choice::PullFromWidget`

```cpp
void PullFromWidget() noexcept { value = Get(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Choice::Snapshot`

```cpp
E Snapshot() const noexcept { return Get(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Choice::Restore`

```cpp
void Restore(E v) noexcept { Set(v); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::PriorityList::Order`

```cpp
std::span<const Id> Order() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::PriorityList::Size`

```cpp
size_t Size() const noexcept { return count_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::PriorityList::PullFromWidget`

```cpp
void PullFromWidget() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::PriorityList::PushToWidget`

```cpp
void PushToWidget() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::PriorityList::Snapshot`

```cpp
Snap Snapshot() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::PriorityList::Restore`

```cpp
void Restore(Snap s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::ToHandle`

```cpp
template <typename F> Handle ToHandle(const F &f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::EmitLog`

```cpp
inline void EmitLog(uint8_t level, const char *prefix, std::string_view name, const char *suffix) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Hash`

```cpp
inline constexpr Hash32 kConfigBlobSalt = Hash();
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Writer::Put`

```cpp
void Put(const void *p, size_t len) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Writer::Put32`

```cpp
void Put32(uint32_t v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::Writer::PutHeader`

```cpp
void PutHeader(uint32_t count) noexcept;
```

- **What:** writes the blob header ParseBlob expects (magic, version, count).
- **Low-level:** three Put32 calls (kBlobMagic, kBlobVersion, count).
- **Cost:** 12 bytes, no allocations, no locks.
- **Thread:** any thread; single-threaded blob assembly (dry run, then fill).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 12 bytes, no allocations, no locks.
- **Source:** —
- **Since:** —

## `dota::config::Writer::PutRecord`

```cpp
void PutRecord(std::string_view name, uint32_t tag, const void *data, size_t size) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::PutHeader`

```cpp
inline void Writer::PutHeader(uint32_t count) noexcept {
```

- **What:** writes the blob header ParseBlob expects (magic, version, count).
- **Low-level:** three Put32 calls (kBlobMagic, kBlobVersion, count).
- **Cost:** 12 bytes, no allocations, no locks.
- **Thread:** any thread; single-threaded blob assembly (dry run, then fill).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 12 bytes, no allocations, no locks.
- **Source:** —
- **Since:** —

## `dota::config::Read32`

```cpp
inline bool Read32(const uint8_t *&p, const uint8_t *end, uint32_t &v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::ParseBlob`

```cpp
inline size_t ParseBlob(const void *blob, size_t size, Record *out, size_t cap) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::FindRecord`

```cpp
inline const Record *FindRecord(const Record *recs, size_t n, std::string_view name) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::FindRecordAliased`

```cpp
template <typename T> inline const Record *FindRecordAliased(const T &obj, const Record *recs, size_t n, std::string_view full, std::string_view leaf, size_t prefix) noexcept {
```

- **What:** запись блоба по текущему имени, иначе по старому имени из маркера RenamedFrom (переименование без смены версии, K-14); иначе null.
- **Low-level:** два линейных поиска по записям, без вербов хоста.
- **Cost:** O(записи + поля родителя); нет аллокаций, нет блокировок.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(записи + поля родителя); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::config::SnapshotOf`

```cpp
template <typename F> auto SnapshotOf(const F &f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::StashOne`

```cpp
inline void StashOne(Writer &w, std::string_view path, uint32_t tag, const void *data, size_t size) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::StashFields`

```cpp
template <typename T> void StashFields(const T &obj, Writer &w, char *path, size_t prefix, const char *origin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::RestoreLeaf`

```cpp
template <typename F> bool RestoreLeaf(F &field, const Record *r, std::string_view full, const char *origin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::RestoreFields`

```cpp
template <typename T> void RestoreFields(T &obj, const Record *recs, size_t n, char *path, size_t prefix, const char *origin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::LogDropped`

```cpp
template <typename T> void LogDropped(const T &obj, const Record *recs, size_t n, const char *origin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::StashInstance`

```cpp
template <typename T> bool StashInstance(const T &obj, std::string_view plugin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::RestoreInstance`

```cpp
template <typename T> bool RestoreInstance(T &obj, std::string_view plugin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::BlobKey`

```cpp
inline Hash32 BlobKey(std::string_view plugin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::SavePersisted`

```cpp
template <typename Cfg> bool SavePersisted(const Cfg &cfg, std::string_view plugin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::LoadPersisted`

```cpp
template <typename Cfg> bool LoadPersisted(Cfg &cfg, std::string_view plugin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::SaveIfCfg`

```cpp
template <typename T> bool SaveIfCfg(const T &obj, std::string_view plugin) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::FieldLabel`

```cpp
template <typename Cfg> std::string_view FieldLabel(Cfg &cfg, std::string_view fname) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::BuildField`

```cpp
inline void BuildField(uint64_t group, std::string_view label, Toggle &f) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::BuildField`

```cpp
template <typename U> void BuildField(uint64_t group, std::string_view label, Slider<U> &f) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::BuildField`

```cpp
inline void BuildField(uint64_t group, std::string_view label, Key &f) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::BuildField`

```cpp
template <typename E> void BuildField(uint64_t group, std::string_view label, Choice<E> &f) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::BuildField`

```cpp
template <typename Id, size_t N> void BuildField(uint64_t group, std::string_view label, PriorityList<Id, N> &f) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::BuildFields`

```cpp
template <typename Cfg> void BuildFields(Cfg &cfg, uint64_t tab, uint64_t group) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::BuildMenu`

```cpp
template <typename Cfg> uint64_t BuildMenu(Cfg &cfg, std::string_view plugin) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::config::WirePluginConfig`

```cpp
template <typename T> void WirePluginConfig(T &inst, std::string_view plugin) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).