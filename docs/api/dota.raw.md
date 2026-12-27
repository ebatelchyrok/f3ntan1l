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
- **Since:** —

## `dota::raw::Reason::view`

```cpp
static constexpr std::string_view text = S.view();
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
- **Since:** —

## `dota::raw::Available`

```cpp
inline bool Available() noexcept {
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

## `dota::raw::Read`

```cpp
template <ReasonTag R> detail::Res<void> Read(R, Addr from, void *out, size_t n) noexcept {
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

## `dota::raw::Peek`

```cpp
template <typename T, ReasonTag R> requires std::is_trivially_copyable_v<T> detail::Res<T> Peek(R reason, Addr from) noexcept {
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

## `dota::raw::Write`

```cpp
template <ReasonTag R> detail::Res<void> Write(R, Addr to, const void *in, size_t n) noexcept {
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

## `dota::raw::Poke`

```cpp
template <typename T, ReasonTag R> requires std::is_trivially_copyable_v<T> detail::Res<void> Poke(R reason, Addr to, const T &value) noexcept {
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

## `dota::raw::RawOf`

```cpp
inline ::fn::Option<Addr> RawOf(::dota::Handle h) noexcept {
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

## `dota::raw::HandleOf`

```cpp
inline ::fn::Option<::dota::Handle> HandleOf(Addr a) noexcept {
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

## `dota::raw::CallAt`

```cpp
template <typename Sig, ReasonTag Why, typename... A> auto CallAt(Why w, Addr fn, A &&...a) noexcept {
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

## `dota::raw::VCall`

```cpp
template <typename Sig, ReasonTag Why, typename... A> auto VCall(Why w, Addr object, uint32_t slot, A &&...a) noexcept {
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

## `dota::raw::VSlot`

```cpp
template <ReasonTag R> detail::Res<Addr> VSlot(R reason, Addr object, uint32_t slot) noexcept {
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
- **Since:** —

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
- **Since:** —

## `dota::raw::ModuleView::Size`

```cpp
uint32_t Size() const noexcept { return info.size; }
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

## `dota::raw::ModuleView::Contains`

```cpp
bool Contains(Addr a) const noexcept {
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

## `dota::raw::ModuleView::SectionCount`

```cpp
uint32_t SectionCount() const noexcept { return info.section_count; }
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

## `dota::raw::ModuleView::Section`

```cpp
::fn::Option<std::pair<Addr, uint32_t>> Section(std::string_view name) const noexcept {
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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::raw::Detour::Remove`

```cpp
void Remove() noexcept {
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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::raw::VmtHook::Remove`

```cpp
void Remove() noexcept {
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

## `dota::raw::Field`

```cpp
template <schema::FieldId Id, ReasonTag R, typename T = typename schema::FieldTrait<Id>::ValueType> requires std::is_trivially_copyable_v<T> fn::Option<T> Field(R, dota::Handle h, dota::Hash32 mod) noexcept {
```

- **What:** сырое поле схемы по типизированному id — то же, что хост и так наблюдает. Поле — compile-time FNV-enum dota::schema::FieldId (никаких строк и сырых Hash32 в месте вызова); тип значения — FieldTrait<Id>::ValueType.
- **Low-level:** Schema_ReadField внутри Unsafe_Guard-thunk (+ Handle/WorldPos wire-конверсия, как у low::GetField); причина — в реестре хоста.
- **Cost:** один верб Guard + одно чтение поля, без аллокаций.
- **Thread:** игровой поток (фаза тика), как любое чтение полей сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток (фаза тика), как любое чтение полей сущностей.
- **Price:** Cheap — один верб Guard + одно чтение поля, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::raw::Step`

```cpp
template <ReasonTag R, typename Task> bool Step(R, Task &task) noexcept(noexcept(task.Step())) {
```

- **What:** ручной шаг задачи — продвинуть фрейм до следующего ожидания.
- **Low-level:** task.Step() внутри Unsafe_Guard-thunk (SEH-остров хоста + причина в реестре, verb=Call); без верба Guard — отказ, не прямой вызов.
- **Cost:** один верб Guard сверх стоимости самого шага.
- **Thread:** любой, где законен task.Step().
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один верб Guard сверх стоимости самого шага.
- **Source:** —
- **Since:** —

## `dota::raw::Cancel`

```cpp
template <ReasonTag R, typename Task> bool Cancel(R, Task &task) noexcept(noexcept(task.Cancel())) {
```

- **What:** ручная отмена задачи с размоткой Defer-цепочки.
- **Low-level:** task.Cancel() внутри Unsafe_Guard-thunk (SEH-остров хоста + причина в реестре, verb=Call); без верба Guard — отказ, не прямой вызов.
- **Cost:** один верб Guard сверх стоимости самой отмены.
- **Thread:** любой, где законен task.Cancel().
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один верб Guard сверх стоимости самой отмены.
- **Source:** —
- **Since:** —

## `dota::raw::Table`

```cpp
template <ReasonTag R> const dota::detail::CoreApiTable *Table(R) noexcept {
```

- **What:** прямой доступ к X-таблице вербов — единственный легальный путь вызывать вербы напрямую из плагина (план v3 §A-23).
- **Low-level:** указатель таблицы через Unsafe_Guard-thunk (причина в реестре, verb=Call); вызовы через таблицу — обычные вербы со своими причинами.
- **Cost:** один верб Guard на вызов (таблицу обычно получают один раз и кэшируют).
- **Thread:** как у вызываемого верба.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — один верб Guard на вызов (таблицу обычно получают один раз и кэшируют).
- **Source:** —
- **Since:** —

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
- **Since:** —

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
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).