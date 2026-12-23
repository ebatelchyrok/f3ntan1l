# API: `sdk/include/fn/match.hpp`

## `fn::Match`

```cpp
template <typename T, typename OnSome, typename OnNone> constexpr auto Match(const Option<T> &opt, OnSome &&on_some, OnNone &&on_none) -> std::common_type_t<std::invoke_result_t<OnSome, const T &>, std::invoke_result_t<OnNone>> {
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

## `fn::Match`

```cpp
template <typename T, typename OnSome, typename OnNone> constexpr auto Match(Option<T> &&opt, OnSome &&on_some, OnNone &&on_none) -> std::common_type_t<std::invoke_result_t<OnSome, T &&>, std::invoke_result_t<OnNone>> {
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

## `fn::Match`

```cpp
template <typename T, typename E, typename OnOk, typename OnErr> constexpr auto Match(const Result<T, E> &res, OnOk &&on_ok, OnErr &&on_err) -> std::common_type_t<std::invoke_result_t<OnOk, const T &>, std::invoke_result_t<OnErr, const E &>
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

## `fn::Match`

```cpp
template <typename E, typename OnOk, typename OnErr> constexpr auto Match(const Result<void, E> &res, OnOk &&on_ok, OnErr &&on_err) -> std::common_type_t<std::invoke_result_t<OnOk>, std::invoke_result_t<OnErr, const E &>> {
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