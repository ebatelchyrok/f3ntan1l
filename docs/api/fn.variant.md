# API: `sdk/include/fn/variant.hpp`

## `fn::Overload`

```cpp
template <typename... Fs> Overload(Fs...) -> Overload<Fs...>;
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

## `fn::Overloaded`

```cpp
template <typename... Fs> Overloaded(Fs...) -> Overloaded<Fs...>;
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

## `fn::Variant::DestroyImpl`

```cpp
template <size_t... Is> void DestroyImpl(std::index_sequence<Is...>) noexcept {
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

## `fn::Variant::CopyConstructImpl`

```cpp
template <size_t... Is> void CopyConstructImpl(const Variant& o, std::index_sequence<Is...>) {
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

## `fn::Variant::MoveConstructImpl`

```cpp
template <size_t... Is> void MoveConstructImpl(Variant& o, std::index_sequence<Is...>) noexcept( (std::is_nothrow_move_constructible_v<Ts> && ...)) {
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

## `fn::Variant::CopyAssignSameImpl`

```cpp
template <size_t... Is> void CopyAssignSameImpl(const Variant& o, std::index_sequence<Is...>) {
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

## `fn::Variant::MoveAssignSameImpl`

```cpp
template <size_t... Is> void MoveAssignSameImpl(Variant& o, std::index_sequence<Is...>) noexcept( ((std::is_move_assignable_v<Ts> ? std::is_nothrow_move_assignable_v<Ts> : std::is_nothrow_move_constructible_v<Ts>) && ...)) {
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

## `fn::Variant::EqualsImpl`

```cpp
template <size_t... Is> bool EqualsImpl(const Variant& o, std::index_sequence<Is...>) const {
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

## `fn::Variant::DispatchVisitor`

```cpp
template <bool IsConst, bool IsRvalue, typename Visitor> auto DispatchVisitor(Visitor& vis) {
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

## `fn::Variant::DispatchVisitorConst`

```cpp
template <typename Visitor> auto DispatchVisitorConst(Visitor& vis) const {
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

## `fn::Variant::Index`

```cpp
constexpr size_t Index() const noexcept { return index_; }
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

## `fn::Match`

```cpp
auto Match(VarT&& v, Fs&&... fns) {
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