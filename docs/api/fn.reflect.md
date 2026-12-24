# API: `sdk/include/fn/reflect.hpp`

## `fn::reflect::Tie`

```cpp
template <class T> constexpr auto Tie(const T& obj) {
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

## `fn::reflect::ForEachField`

```cpp
template <class T, class F> constexpr void ForEachField(const T& obj, F&& f) {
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

## `fn::reflect::SettingCheck`

```cpp
template <class T, class C> constexpr bool SettingCheck(const Setting<T, C> &s) noexcept {
```

- **What:** What: проверить значение Setting предикатом Check (читающий путь).
- **Low-level:** Low-level: вызов Check над .value, ни во что не lowers.
- **Cost:** предикат (обычно пара сравнений).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — предикат (обычно пара сравнений).
- **Source:** —
- **Since:** —

## `fn::reflect::SettingLo`

```cpp
template <class S> requires HasRangeV<typename S::Predicate> constexpr auto SettingLo() noexcept {
```

- **What:** What: нижняя граница Setting (только Range).
- **Low-level:** Low-level: константа предиката.
- **Cost:** compile time.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time.
- **Source:** —
- **Since:** —

## `fn::reflect::SettingHi`

```cpp
template <class S> requires HasRangeV<typename S::Predicate> constexpr auto SettingHi() noexcept {
```

- **What:** What: верхняя граница Setting (только Range).
- **Low-level:** Low-level: константа предиката.
- **Cost:** compile time.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time.
- **Source:** —
- **Since:** —

## `fn::reflect::AnnotationText`

```cpp
template <FixedString S> constexpr std::string_view AnnotationText(const Doc<S> &) noexcept {
```

- **What:** What: текстовая аннотация поля (Doc/Since/Group), пусто для остальных.
- **Low-level:** Low-level: чтение kText, ни во что не lowers.
- **Cost:** compile time.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time.
- **Source:** —
- **Since:** —

## `fn::reflect::AnnotationText`

```cpp
template <FixedString S> constexpr std::string_view AnnotationText(const Since<S> &) noexcept {
```

- **What:** What: текстовая аннотация поля Since (см. AnnotationText для Doc).
- **Low-level:** Low-level: чтение kText, ни во что не lowers.
- **Cost:** compile time.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time.
- **Source:** —
- **Since:** —

## `fn::reflect::AnnotationText`

```cpp
template <FixedString S> constexpr std::string_view AnnotationText(const Group<S> &) noexcept {
```

- **What:** What: текстовая аннотация поля Group (см. AnnotationText для Doc).
- **Low-level:** Low-level: чтение kText, ни во что не lowers.
- **Cost:** compile time.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time.
- **Source:** —
- **Since:** —

## `fn::reflect::AnnotationText`

```cpp
constexpr std::string_view AnnotationText(const Hidden &) noexcept {
```

- **What:** What: аннотация Hidden — текста нет (см. AnnotationText для Doc).
- **Low-level:** Low-level: пустой view, ни во что не lowers.
- **Cost:** compile time.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time.
- **Source:** —
- **Since:** —

## `fn::reflect::AnnotationText`

```cpp
template <class A> constexpr std::string_view AnnotationText(const A &) noexcept {
```

- **What:** What: поле без текстовой аннотации — пусто (см. AnnotationText для Doc).
- **Low-level:** Low-level: пустой view, ни во что не lowers.
- **Cost:** compile time.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time.
- **Source:** —
- **Since:** —

## `fn::reflect::FieldKindOf`

```cpp
template <class T> constexpr FieldKind FieldKindOf() noexcept {
```

- **What:** What: kind of a field type for format dispatch (json/kv/ser).
- **Low-level:** Low-level: compile-time trait fold, ни во что не lowers.
- **Cost:** compile time only.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only.
- **Source:** —
- **Since:** —

## `fn::reflect::ForEachDeep`

```cpp
template <class T, class F> constexpr void ForEachDeep(T& obj, F&& f, int depth = 0) {
```

- **What:** What: visit every field, recursing into Setting/Option/containers/aggs.
- **Low-level:** Low-level: ForEachField + index loops, ни во что не lowers.
- **Cost:** O(fields x depth); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(fields x depth); без аллокаций.
- **Source:** —
- **Since:** —

## `fn::reflect::ForEachDeep`

```cpp
template <class T, class F> constexpr void ForEachDeep(const T& obj, F&& f, int depth = 0) {
```

- **What:** What: const deep visit (read-only traversal of nested fields).
- **Low-level:** Low-level: ForEachField + index loops, ни во что не lowers.
- **Cost:** O(fields x depth); без аллокаций.
- **Thread:** any while the object is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(fields x depth); без аллокаций.
- **Source:** —
- **Since:** —

## `fn::reflect::EnumToString`

```cpp
template <class E> constexpr std::string_view EnumToString(E e) noexcept {
```

- **What:** What: enum name by value (empty when out of range or unmapped).
- **Low-level:** Low-level: bounds check + table lookup, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::reflect::EnumIsValid`

```cpp
template <class E> constexpr bool EnumIsValid(E e) noexcept {
```

- **What:** What: whether the enum value is inside the mapped range.
- **Low-level:** Low-level: integer compare, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::reflect::EnumParse`

```cpp
template <class E> constexpr ::fn::Option<E> EnumParse(std::string_view s) noexcept {
```

- **What:** What: parse an enum name back to value (empty Option when unknown).
- **Low-level:** Low-level: linear scan over kValues, ни во что не lowers.
- **Cost:** O(count x len); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(count x len); без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).