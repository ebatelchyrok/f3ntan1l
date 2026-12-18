# API: `sdk/include/dota/raw.hpp`

## `dota::raw::FaultName`

```cpp
constexpr std::string_view FaultName(FaultKind k) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::Addr::As`

```cpp
template <typename P> P As() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::Module`

```cpp
constexpr ModuleId Module(std::string_view lower_case_name) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::ModuleView::Base`

```cpp
Addr Base() const noexcept { return Addr{info.base}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::ModuleView::Size`

```cpp
uint32_t Size() const noexcept { return info.size; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::ModuleView::Contains`

```cpp
bool Contains(Addr a) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::ModuleView::SectionCount`

```cpp
uint32_t SectionCount() const noexcept { return info.section_count; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::ModuleView::Section`

```cpp
::fn::Option<std::pair<Addr, uint32_t>> Section(std::string_view name) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::ModuleInfo`

```cpp
template <ReasonTag R> ::fn::Option<ModuleView> ModuleInfo(R, ModuleId module) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::ResolveRel32`

```cpp
template <ReasonTag R> detail::Res<Addr> ResolveRel32(R reason, Addr at) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::Detour::Install`

```cpp
template <ReasonTag Why> [[nodiscard]] static detail::Res<Detour> Install(Why, Addr target, Fn hook) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::Detour::Original`

```cpp
Fn Original() const noexcept { return orig_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::Detour::Call`

```cpp
R Call(Args... a) const { return orig_(std::forward<Args>(a)...); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::Detour::Remove`

```cpp
void Remove() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::VmtHook::Install`

```cpp
template <ReasonTag Why> [[nodiscard]] static detail::Res<VmtHook> Install(Why, Addr object, uint32_t slot, Fn hook) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::VmtHook::Original`

```cpp
Fn Original() const noexcept { return orig_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::VmtHook::Call`

```cpp
R Call(void *self, Args... a) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::VmtHook::Remove`

```cpp
void Remove() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::Field`

```cpp
template <schema::FieldId Id, ReasonTag R, typename T = typename schema::FieldTrait<Id>::ValueType> requires std::is_trivially_copyable_v<T> fn::Option<T> Field(R, dota::Handle h, dota::Hash32 mod) noexcept {
```

- **What:** What: сырое поле схемы по типизированному id — то же, что хост и так наблюдает.
- **Low-level:** Low-level: Schema_ReadField внутри Unsafe_Guard-thunk (+ Handle/WorldPos wire-конверсия); причина — в реестре хоста.
- **Cost:** Cost: один верб Guard + одно чтение поля, без аллокаций.
- **Thread:** Thread: игровой поток (фаза тика), как любое чтение полей сущностей.

## `dota::raw::Step`

```cpp
template <ReasonTag R, typename Task> bool Step(R, Task &task) noexcept(noexcept(task.Step())) {
```

- **What:** What: ручной шаг задачи — продвинуть фрейм до следующего ожидания.
- **Low-level:** Low-level: task.Step() внутри Unsafe_Guard-thunk; без верба Guard — отказ, не прямой вызов.
- **Cost:** Cost: один верб Guard сверх стоимости самого шага.
- **Thread:** Thread: любой, где законен task.Step().

## `dota::raw::Cancel`

```cpp
template <ReasonTag R, typename Task> bool Cancel(R, Task &task) noexcept(noexcept(task.Cancel())) {
```

- **What:** What: ручная отмена задачи с размоткой Defer-цепочки.
- **Low-level:** Low-level: task.Cancel() внутри Unsafe_Guard-thunk; без верба Guard — отказ, не прямой вызов.
- **Cost:** Cost: один верб Guard сверх стоимости самой отмены.
- **Thread:** Thread: любой, где законен task.Cancel().

## `dota::raw::Table`

```cpp
template <ReasonTag R> const dota::detail::CoreApiTable *Table(R) noexcept {
```

- **What:** What: прямой доступ к X-таблице вербов — единственный легальный путь
- **Low-level:** Low-level: указатель таблицы через Unsafe_Guard-thunk (причина в реестре).
- **Cost:** Cost: один верб Guard на вызов (таблицу обычно кэшируют).
- **Thread:** Thread: как у вызываемого верба.

## `dota::raw::ledger::Count`

```cpp
inline size_t Count() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::raw::ledger::At`

```cpp
inline ::fn::Option<LedgerEntry> At(size_t index) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
