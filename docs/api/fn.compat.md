# API: `sdk/include/fn/compat.hpp`

## `fn::compat::Unreachable`

```cpp
[[noreturn]] inline void Unreachable() noexcept {
```

- **What:** конец недостижимой ветви без CRT (вместо std::abort/terminate).
- **Low-level:** 
- **Cost:** ноль в рантайме; подсказка оптимизатору.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль в рантайме; подсказка оптимизатору.
- **Source:** —
- **Since:** —

## `fn::compat::Assume`

```cpp
inline void Assume(bool cond) noexcept {
```

- **What:** предположение для оптимизатора (cond истинно, нарушение — UB).
- **Low-level:** 
- **Cost:** ноль; подсказка оптимизатору.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; подсказка оптимизатору.
- **Source:** —
- **Since:** —

## `fn::compat::ToUnderlying`

```cpp
template <typename E> constexpr auto ToUnderlying(E e) noexcept {
```

- **What:** значение scoped enum голым целочисленным типом.
- **Low-level:** 
- **Cost:** ноль; чистое чтение.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; чистое чтение.
- **Source:** —
- **Since:** —

## `fn::compat::BitCast`

```cpp
template <typename To, typename From> constexpr To BitCast(const From& src) noexcept {
```

- **What:** побитовая копия значения в другой тривиально копируемый тип.
- **Low-level:** 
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

- **What:** true в константном вычислении, false в рантайме.
- **Low-level:** 
- **Cost:** ноль.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `fn::compat::SelfValue::Get`

```cpp
template <typename Self> constexpr int Get(this Self&& self) noexcept {
```

- **What:** значение с явным this-получателем (deducing this).
- **Low-level:** 
- **Cost:** ноль.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `fn::compat::SelfValue::Get`

```cpp
constexpr int Get() const noexcept { return v; }
```

- **What:** значение обычной константной перегрузкой (фолбэк без deducing this).
- **Low-level:** 
- **Cost:** ноль.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).