# API: `sdk/include/fn/compat.hpp`

## `fn::compat::Unreachable`

```cpp
[[noreturn]] inline void Unreachable() noexcept {
```

- **What:** What: конец недостижимой ветви без CRT (вместо std::abort/terminate).
- **Low-level:** Low-level: __assume (MSVC) или __builtin_unreachable (Clang/GCC).
- **Cost:** ноль в рантайме; подсказка оптимизатору.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль в рантайме; подсказка оптимизатору.
- **Source:** —
- **Since:** —

## `fn::compat::Assume`

```cpp
inline void Assume(bool cond) noexcept {
```

- **What:** What: предположение для оптимизатора (cond истинно, нарушение — UB).
- **Low-level:** Low-level: [[assume]] / __assume там, где есть, иначе проверка с
- **Cost:** ноль; подсказка оптимизатору.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; подсказка оптимизатору.
- **Source:** —
- **Since:** —

## `fn::compat::ToUnderlying`

```cpp
template <typename E> constexpr auto ToUnderlying(E e) noexcept {
```

- **What:** What: значение scoped enum голым целочисленным типом.
- **Low-level:** Low-level: std::to_underlying там, где есть, иначе static_cast.
- **Cost:** ноль; чистое чтение.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; чистое чтение.
- **Source:** —
- **Since:** —

## `fn::compat::BitCast`

```cpp
template <typename To, typename From> constexpr To BitCast(const From& src) noexcept {
```

- **What:** What: побитовая копия значения в другой тривиально копируемый тип.
- **Low-level:** Low-level: std::bit_cast там, где есть, иначе memcpy.
- **Cost:** копия sizeof(To) байт, без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия sizeof(To) байт, без аллокаций.
- **Source:** —
- **Since:** —

## `fn::compat::InConsteval`

```cpp
constexpr bool InConsteval() noexcept {
```

- **What:** What: true в константном вычислении, false в рантайме.
- **Low-level:** Low-level: `if consteval` там, где есть; запасной путь без него —
- **Cost:** ноль.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `fn::compat::SelfValue::Get`

```cpp
template <typename Self> constexpr int Get(this Self&& self) noexcept {
```

- **What:** What: значение с явным this-получателем (deducing this).
- **Low-level:** Low-level: чтение поля через forwarding-получатель.
- **Cost:** ноль.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `fn::compat::SelfValue::Get`

```cpp
constexpr int Get() const noexcept { return v; }
```

- **What:** What: значение обычной константной перегрузкой (фолбэк без deducing this).
- **Low-level:** Low-level: чтение поля, та же семантика, что у явного this выше.
- **Cost:** ноль.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).