# API: `sdk/include/dota/raw.hpp`

## `dota::raw::FaultName`

```cpp
constexpr std::string_view FaultName(FaultKind k) noexcept {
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
- **Since:** build 11300839

## `dota::raw::Addr::As`

```cpp
template <typename P> P As() const noexcept {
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
- **Since:** build 11300839

## `dota::raw::Module`

```cpp
constexpr ModuleId Module(std::string_view lower_case_name) noexcept {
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
- **Since:** build 11300839

## `dota::raw::ModuleView::Base`

```cpp
Addr Base() const noexcept { return Addr{info.base}; }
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
- **Since:** build 11300839

## `dota::raw::ModuleView::Size`

```cpp
uint32_t Size() const noexcept { return info.size; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::raw::ModuleView::Contains`

```cpp
bool Contains(Addr a) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::raw::ModuleView::SectionCount`

```cpp
uint32_t SectionCount() const noexcept { return info.section_count; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::raw::ModuleView::Section`

```cpp
::fn::Option<std::pair<Addr, uint32_t>> Section(std::string_view name) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::raw::ModuleInfo`

```cpp
template <ReasonTag R> ::fn::Option<ModuleView> ModuleInfo(R, ModuleId module) noexcept {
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
- **Since:** build 11300839

## `dota::raw::ResolveRel32`

```cpp
template <ReasonTag R> detail::Res<Addr> ResolveRel32(R reason, Addr at) noexcept {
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
- **Since:** build 11300839

## `dota::raw::Detour::Install`

```cpp
template <ReasonTag Why> [[nodiscard]] static detail::Res<Detour> Install(Why, Addr target, Fn hook) noexcept {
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
- **Since:** build 11300839

## `dota::raw::Detour::Original`

```cpp
Fn Original() const noexcept { return orig_; }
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
- **Since:** build 11300839

## `dota::raw::Detour::Call`

```cpp
R Call(Args... a) const { return orig_(std::forward<Args>(a)...); }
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
- **Since:** build 11300839

## `dota::raw::Detour::Remove`

```cpp
void Remove() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::raw::VmtHook::Install`

```cpp
template <ReasonTag Why> [[nodiscard]] static detail::Res<VmtHook> Install(Why, Addr object, uint32_t slot, Fn hook) noexcept {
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
- **Since:** build 11300839

## `dota::raw::VmtHook::Original`

```cpp
Fn Original() const noexcept { return orig_; }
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
- **Since:** build 11300839

## `dota::raw::VmtHook::Call`

```cpp
R Call(void *self, Args... a) const {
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
- **Since:** build 11300839

## `dota::raw::VmtHook::Remove`

```cpp
void Remove() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::raw::Field`

```cpp
template <schema::FieldId Id, ReasonTag R, typename T = typename schema::FieldTrait<Id>::ValueType> requires std::is_trivially_copyable_v<T> fn::Option<T> Field(R, dota::Handle h, dota::Hash32 mod) noexcept {
```

- **What:** What: сырое поле схемы по типизированному id — то же, что хост и так наблюдает.
- **Low-level:** Low-level: Schema_ReadField внутри Unsafe_Guard-thunk (+ Handle/WorldPos wire-конверсия, как у low::GetField); причина — в реестре хоста.
- **Cost:** Cost: один верб Guard + одно чтение поля, без аллокаций.
- **Thread:** Thread: игровой поток (фаза тика), как любое чтение полей сущностей.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один верб Guard + одно чтение поля, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::raw::Step`

```cpp
template <ReasonTag R, typename Task> bool Step(R, Task &task) noexcept(noexcept(task.Step())) {
```

- **What:** What: ручной шаг задачи — продвинуть фрейм до следующего ожидания.
- **Low-level:** Low-level: task.Step() внутри Unsafe_Guard-thunk (SEH-остров хоста +
- **Cost:** Cost: один верб Guard сверх стоимости самого шага.
- **Thread:** Thread: любой, где законен task.Step().
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** один верб Guard сверх стоимости самого шага.
- **Source:** —
- **Since:** build 11300839

## `dota::raw::Cancel`

```cpp
template <ReasonTag R, typename Task> bool Cancel(R, Task &task) noexcept(noexcept(task.Cancel())) {
```

- **What:** What: ручная отмена задачи с размоткой Defer-цепочки.
- **Low-level:** Low-level: task.Cancel() внутри Unsafe_Guard-thunk (SEH-остров хоста +
- **Cost:** Cost: один верб Guard сверх стоимости самой отмены.
- **Thread:** Thread: любой, где законен task.Cancel().
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** один верб Guard сверх стоимости самой отмены.
- **Source:** —
- **Since:** build 11300839

## `dota::raw::Table`

```cpp
template <ReasonTag R> const dota::detail::CoreApiTable *Table(R) noexcept {
```

- **What:** What: прямой доступ к X-таблице вербов — единственный легальный путь
- **Low-level:** Low-level: указатель таблицы через Unsafe_Guard-thunk (причина в реестре,
- **Cost:** Cost: один верб Guard на вызов (таблицу обычно получают один раз и кэшируют).
- **Thread:** Thread: как у вызываемого верба.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один верб Guard на вызов (таблицу обычно получают один раз и кэшируют).
- **Source:** —
- **Since:** build 11300839

## `dota::raw::ledger::Count`

```cpp
inline size_t Count() noexcept {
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
- **Since:** build 11300839

## `dota::raw::ledger::At`

```cpp
inline ::fn::Option<LedgerEntry> At(size_t index) noexcept {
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
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*