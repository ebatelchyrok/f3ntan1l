# API: `sdk/include/fn/fault.hpp`

## `fn::FaultName`

```cpp
constexpr std::string_view FaultName(FaultCode c) noexcept {
```

- **What:** What: short name of a FaultCode for logs/overlay.
- **Low-level:** Low-level: none (constexpr switch, no host calls).
- **Cost:** Cost: zero (compile-time).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile-time).
- **Source:** —
- **Since:** build 11300839

## `fn::FaultECode`

```cpp
constexpr std::string_view FaultECode(FaultCode c) noexcept {
```

- **What:** What: presentation code of a FaultCode in the unified error index (R-15).
- **Low-level:** Low-level: none (constexpr switch, no host calls).
- **Cost:** Cost: zero (compile-time).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile-time).
- **Source:** —
- **Since:** build 11300839

## `fn::Fault::Make`

```cpp
static constexpr Fault Make(FaultCode c, const char* m, std::source_location loc = std::source_location::current()) noexcept {
```

- **What:** What: build a Fault at the call site (file/line captured, no macro).
- **Low-level:** Low-level: none (pure value).
- **Cost:** Cost: zero (one small struct).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one small struct).
- **Source:** —
- **Since:** build 11300839

## `fn::Fault::TracePush`

```cpp
constexpr void TracePush(const char* f, uint32_t l) noexcept {
```

- **What:** What: push one async-trace frame (co_await Try() sites, R-16).
- **Low-level:** Low-level: none (fixed array, counts frames past kMaxTrace in dropped).
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Fault::At`

```cpp
constexpr Fault At(std::source_location loc = std::source_location::current()) const noexcept {
```

- **What:** What: same fault annotated with one more trace frame (no mutation).
- **Low-level:** Low-level: none (small copy).
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Fault::Because`

```cpp
constexpr Fault Because(const Fault& inner) const noexcept {
```

- **What:** What: chain a root cause; merges the inner async trace ahead of ours.
- **Low-level:** Low-level: none (fixed arrays, truncated to kMaxTrace).
- **Cost:** Cost: O(kMaxTrace).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kMaxTrace).
- **Source:** —
- **Since:** build 11300839

## `fn::AppendFaultUserLine`

```cpp
template <typename Sink> void AppendFaultUserLine(Sink& out, const Fault& f) {
```

- **What:** What: one-line user report: short text naming the cause + restart hint (R-16).
- **Low-level:** Low-level: none (pure formatting into the caller sink).
- **Cost:** Cost: O(message), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(message), no allocation.
- **Source:** —
- **Since:** build 11300839

## `fn::AppendFaultAuthorReport`

```cpp
template <typename Sink> void AppendFaultAuthorReport(Sink& out, const Fault& f) {
```

- **What:** What: full author report: code, message, creation site, cause, async trace (R-16).
- **Low-level:** Low-level: none (pure formatting into the caller sink).
- **Cost:** Cost: O(message + depth), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(message + depth), no allocation.
- **Source:** —
- **Since:** build 11300839

## `fn::ErrorTraits::EmptyOption`

```cpp
static constexpr Fault EmptyOption() noexcept {
```

- **What:** What: default error for awaiting an empty Option in a Fault coroutine.
- **Low-level:** Low-level: none (pure value, no trace yet — prefer opt.Try()).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::ErrorTraits::OutOfMemory`

```cpp
static constexpr Fault OutOfMemory() noexcept {
```

- **What:** What: default error for a Fault-coroutine frame allocation failure.
- **Low-level:** Low-level: none (pure value).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).