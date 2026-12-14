# API: `sdk/include/dota/unsafe.hpp`

## `dota::unsafe::FaultName`

```cpp
constexpr std::string_view FaultName(FaultKind k) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::Addr::As`

```cpp
template <typename P> P As() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::Module`

```cpp
constexpr ModuleId Module(std::string_view lower_case_name) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ModuleView::Base`

```cpp
Addr Base() const noexcept { return Addr{info.base}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ModuleView::Size`

```cpp
uint32_t Size() const noexcept { return info.size; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ModuleView::Contains`

```cpp
bool Contains(Addr a) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ModuleView::SectionCount`

```cpp
uint32_t SectionCount() const noexcept { return info.section_count; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ModuleView::Section`

```cpp
::fn::Option<std::pair<Addr, uint32_t>> Section(std::string_view name) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ModuleInfo`

```cpp
template <ReasonTag R> ::fn::Option<ModuleView> ModuleInfo(R, ModuleId module) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ResolveRel32`

```cpp
template <ReasonTag R> detail::Res<Addr> ResolveRel32(R reason, Addr at) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::Detour::Install`

```cpp
template <ReasonTag Why> [[nodiscard]] static detail::Res<Detour> Install(Why, Addr target, Fn hook) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::Detour::Original`

```cpp
Fn Original() const noexcept { return orig_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::Detour::Call`

```cpp
R Call(Args... a) const { return orig_(std::forward<Args>(a)...); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::Detour::Remove`

```cpp
void Remove() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::VmtHook::Install`

```cpp
template <ReasonTag Why> [[nodiscard]] static detail::Res<VmtHook> Install(Why, Addr object, uint32_t slot, Fn hook) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::VmtHook::Original`

```cpp
Fn Original() const noexcept { return orig_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::VmtHook::Call`

```cpp
R Call(void *self, Args... a) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::VmtHook::Remove`

```cpp
void Remove() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ledger::Count`

```cpp
inline size_t Count() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::unsafe::ledger::At`

```cpp
inline ::fn::Option<LedgerEntry> At(size_t index) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
