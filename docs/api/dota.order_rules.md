# API: `sdk/include/dota/order_rules.hpp`

## `dota::rules::Describe`

```cpp
constexpr const char *Describe(RuleAction a) noexcept {
```

- **What:** What: человекочитаемое имя действия (каноническое имя JSON-схемы).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::rules::Describe`

```cpp
constexpr const char *Describe(RuleCond c) noexcept {
```

- **What:** What: человекочитаемое имя условия (каноническое имя JSON-схемы).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::rules::ParseAction`

```cpp
constexpr fn::Option<RuleAction> ParseAction(std::string_view s) noexcept {
```

- **What:** What: разобрать имя действия JSON-схемы (пусто при опечатке).
- **Low-level:** Low-level: сравнения строк, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::rules::ParseCond`

```cpp
constexpr fn::Option<RuleCond> ParseCond(std::string_view s) noexcept {
```

- **What:** What: разобрать имя условия JSON-схемы (пусто при опечатке).
- **Low-level:** Low-level: сравнения строк, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::rules::BuiltinRules`

```cpp
inline uint32_t BuiltinRules(PolicyRule *out, uint32_t cap) noexcept {
```

- **What:** What: заполнить массив встроенными правилами каталога (порядок —
- **Low-level:** Low-level: dota::Hash имён + статические причины, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой (обычно загрузка плагина). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::rules::ApplyPolicyRules`

```cpp
template <size_t Cap> PolicyVerdict ApplyPolicyRules(order_pipe::OrderCtx &ctx, const PolicyRule *rules, uint32_t n, const RuleProbes &probes, fn::RingBuffer<PolicyHit, Cap> &journal) noexcept {
```

- **What:** What: стадия политик ордера (O-12/O-14): прогнать правила в порядке массива
- **Low-level:** Low-level: MatchBuiltin/match/fix + Fail/SyncSpec + ToBuilder, без вербов.
- **Cost:** Cost: O(n) + пробы; без аллокаций (журнал — кольцо, старые бои вытесняются).
- **Thread:** Thread: игровой поток, стадия Policy. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(n) + пробы; без аллокаций (журнал — кольцо, старые бои вытесняются).
- **Source:** —
- **Since:** build 11300839

## `dota::rules::PolicyLinkStep`

```cpp
template <size_t Cap> order_pipe::LinkFlow PolicyLinkStep(order_pipe::OrderCtx &ctx, order_pipe::Next<order_pipe::OrderCtx> next, const PolicyRule *rules, uint32_t n, const RuleProbes &probes, fn::RingBuffer<PolicyHit, Cap> &journal) noexce
```

- **What:** What: мост стадии Policy для звена плагина (M-02): прогнать правила через
- **Low-level:** ApplyPolicyRules и отобразить вердикт в LinkFlow для RunOrderPipeline. Low-level: ApplyPolicyRules + next.Invoke, без вербов хоста.
- **Cost:** Cost: O(n) + пробы; без аллокаций.
- **Thread:** Thread: игровой поток, стадия Policy. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(n) + пробы; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::rules::Describe`

```cpp
constexpr const char *Describe(RuleJsonError e) noexcept {
```

- **What:** What: человекочитаемый текст ошибки разбора (статическая строка).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::rules::EmitRulesJson`

```cpp
template <size_t N> bool EmitRulesJson(const PolicyRule *rules, uint32_t n, fn::StrBuf<N> &sb) noexcept {
```

- **What:** What: издать правила в JSON (схема O-12: id числом FNV-1a, cond/action —
- **Low-level:** Low-level: StrBuf + EscapeJson, без вербов хоста.
- **Cost:** Cost: O(n + байты), без аллокаций.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n + байты), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::rules::ParseRulesJson`

```cpp
template <size_t Nodes, size_t Chars> fn::Result<uint32_t, RuleJsonError> ParseRulesJson(std::string_view text, fn::json::Doc<Nodes, Chars> &doc, PolicyRule *out, uint32_t cap, std::span<char> strs) noexcept {
```

- **What:** What: разобрать JSON правил в массив вызывающего (данные, не код: cond —
- **Low-level:** Low-level: fn::json::Doc вызывающего + виды полей, без вербов хоста.
- **Cost:** Cost: O(байты + правила); без аллокаций (переполнение арены — BadJson,
- **Thread:** Thread: owning thread (обычно загрузка, не тик). Thread level: Any Phase: owning thread (обычно загрузка, не тик).
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread (обычно загрузка, не тик).
- **Price:** O(байты + правила); без аллокаций (переполнение арены — BadJson,
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).