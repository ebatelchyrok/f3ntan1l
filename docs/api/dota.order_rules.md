# API: `sdk/include/dota/order_rules.hpp`

## `dota::rules::Describe`

```cpp
constexpr const char *Describe(RuleAction a) noexcept {
```

- **What:** человекочитаемое имя действия (каноническое имя JSON-схемы).
- **Low-level:** 
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::rules::Describe`

```cpp
constexpr const char *Describe(RuleCond c) noexcept {
```

- **What:** человекочитаемое имя условия (каноническое имя JSON-схемы).
- **Low-level:** 
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::rules::ParseAction`

```cpp
constexpr fn::Option<RuleAction> ParseAction(std::string_view s) noexcept {
```

- **What:** разобрать имя действия JSON-схемы (пусто при опечатке).
- **Low-level:** 
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::rules::ParseCond`

```cpp
constexpr fn::Option<RuleCond> ParseCond(std::string_view s) noexcept {
```

- **What:** разобрать имя условия JSON-схемы (пусто при опечатке).
- **Low-level:** 
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::rules::BuiltinRules`

```cpp
inline uint32_t BuiltinRules(PolicyRule *out, uint32_t cap) noexcept {
```

- **What:** заполнить массив встроенными правилами каталога (порядок — канонический; вызывающий конкатенирует их с правилами плагинов в порядке списка плагинов). Пишет не больше cap, возвращает число записанных.
- **Low-level:** 
- **Cost:** O(1), без аллокаций.
- **Thread:** любой (обычно загрузка плагина).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::rules::ApplyPolicyRules`

```cpp
template <size_t Cap> PolicyVerdict ApplyPolicyRules(order_pipe::OrderCtx &ctx, const PolicyRule *rules, uint32_t n, const RuleProbes &probes, fn::RingBuffer<PolicyHit, Cap> &journal) noexcept {
```

- **What:** стадия политик ордера (O-12/O-14): прогнать правила в порядке массива (вызывающий держит порядок списка плагинов), записать каждое срабатывание в
- **Low-level:** 
- **Cost:** O(n) + пробы; без аллокаций (журнал — кольцо, старые бои вытесняются).
- **Thread:** игровой поток, стадия Policy.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(n) + пробы; без аллокаций (журнал — кольцо, старые бои вытесняются).
- **Source:** —
- **Since:** —

## `dota::rules::PolicyLinkStep`

```cpp
template <size_t Cap> order_pipe::LinkFlow PolicyLinkStep(order_pipe::OrderCtx &ctx, order_pipe::Next<order_pipe::OrderCtx> next, const PolicyRule *rules, uint32_t n, const RuleProbes &probes, fn::RingBuffer<PolicyHit, Cap> &journal) noexce
```

- **What:** мост стадии Policy для звена плагина (M-02): прогнать правила через ApplyPolicyRules и отобразить вердикт в LinkFlow для RunOrderPipeline. Звено стадии Policy вызывает его со своими статическими правилами,
- **Low-level:** 
- **Cost:** O(n) + пробы; без аллокаций.
- **Thread:** игровой поток, стадия Policy.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(n) + пробы; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::rules::Describe`

```cpp
constexpr const char *Describe(RuleJsonError e) noexcept {
```

- **What:** человекочитаемый текст ошибки разбора (статическая строка).
- **Low-level:** 
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::rules::EmitRulesJson`

```cpp
template <size_t N> bool EmitRulesJson(const PolicyRule *rules, uint32_t n, fn::StrBuf<N> &sb) noexcept {
```

- **What:** издать правила в JSON (схема O-12: id числом FNV-1a, cond/action — канонические имена, reason/version/source/enabled — как есть). Ложь при переполнении буфера (Truncated, дописано частично), а также когда правило
- **Low-level:** 
- **Cost:** O(n + байты), без аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n + байты), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::rules::ParseRulesJson`

```cpp
template <size_t Nodes, size_t Chars> fn::Result<uint32_t, RuleJsonError> ParseRulesJson(std::string_view text, fn::json::Doc<Nodes, Chars> &doc, PolicyRule *out, uint32_t cap, std::span<char> strs) noexcept {
```

- **What:** разобрать JSON правил в массив вызывающего (данные, не код: cond — только известные имена, "custom" — ошибка CustomNotData; неизвестные поля — пропуск, как везде в fn::json). reason копируется C-строкой в strs вызывающего (арена строк Doc не NUL-терминирована): strs обязан жить, пока живут правила; размер — не меньше Chars документа (тогда переполнение
- **Low-level:** 
- **Cost:** O(байты + правила); без аллокаций (переполнение арены — BadJson, тесно в out/strs — TooMany).
- **Thread:** owning thread (обычно загрузка, не тик).
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread (обычно загрузка, не тик).
- **Price:** Cheap — O(байты + правила); без аллокаций (переполнение арены — BadJson, тесно в out/strs — TooMany).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).