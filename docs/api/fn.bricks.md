# API: `sdk/include/fn/bricks.hpp`

## `fn::Describe`

```cpp
constexpr const char *Describe(BrickStatus s) noexcept {
```

- **What:** человекочитаемый текст статуса (статика, никогда null).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок, constexpr.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок, constexpr.
- **Source:** —
- **Since:** —

## `fn::IsTerminal`

```cpp
constexpr bool IsTerminal(BrickStatus s) noexcept {
```

- **What:** терминален ли статус (дальше не поменяется без сброса).
- **Low-level:** сравнение с Success/Failure/Cancelled, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `fn::Node::Name`

```cpp
uint64_t Name() const noexcept { return name_; }
```

- **What:** имя-хэш узла (ключ в трассах и инспекторе).
- **Low-level:** чтение поля, без вербов.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `fn::Node::Status`

```cpp
BrickStatus Status() const noexcept { return status_; }
```

- **What:** текущий статус узла.
- **Low-level:** чтение поля, без вербов.
- **Cost:** нет.
- **Thread:** owning thread (пишет только он).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `fn::Node::IsTerminal`

```cpp
bool IsTerminal() const noexcept { return ::fn::IsTerminal(status_); }
```

- **What:** терминален ли узел (Success/Failure/Cancelled).
- **Low-level:** fn::IsTerminal над полем, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `fn::Node::SetStatus`

```cpp
void SetStatus(BrickStatus s, uint64_t input, uint64_t output, float time_sec, uint64_t reason) noexcept {
```

- **What:** смена статуса + запись в кольцо трассы.
- **Low-level:** запись полей и кольцевого слота, без вербов.
- **Cost:** O(1), без аллокаций и блокировок.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `fn::Node::Complete`

```cpp
void Complete(uint64_t output, float time_sec, uint64_t reason = 0) noexcept {
```

- **What:** терминальный успех (пишет трассу с выходом).
- **Low-level:** SetStatus(Success), без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Node::Fail`

```cpp
void Fail(uint64_t reason, float time_sec) noexcept {
```

- **What:** терминальный провал (пишет трассу с причиной).
- **Low-level:** SetStatus(Failure), без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Node::Cancel`

```cpp
void Cancel(uint64_t reason, float time_sec) noexcept {
```

- **What:** структурная отмена (R-12): узел снят владельцем.
- **Low-level:** SetStatus(Cancelled), без вербов.
- **Cost:** O(1).
- **Thread:** owning thread (или отменяющий владелец).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Node::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return count_; }
```

- **What:** число записей в кольце (не больше kTraceCap).
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `fn::Node::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return total_; }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `fn::Node::TraceAt`

```cpp
const NodeTrace &TraceAt(uint8_t i) const noexcept {
```

- **What:** i-я запись от старой к новой (i < TraceSize; инспектор U).
- **Low-level:** индекс в кольцо, без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `fn::Node::Done`

```cpp
NodeDone Done(uint32_t timeout_ticks = 150) noexcept;
```

- **What:** ожидание терминала (`co_await node.Done()` из dota::Task). Узел обязан пережить ожидание (borrow: чтение статуса без владения).
- **Low-level:** GameTick-перепроверка IsTerminal, см. NodeDone.
- **Cost:** ноль до постановки; диспетч на тик пока Running/Idle.
- **Thread:** постановка — игровой тик внутри Task.
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task.
- **Price:** ноль до постановки; диспетч на тик пока Running/Idle.
- **Source:** —
- **Since:** —

## `fn::NodeDone::Op::Start`

```cpp
void Start() noexcept {
```

- **What:** быстрый путь (узел уже терминален), иначе встать на GameTick.
- **Low-level:** чтение статуса; GameTick().Enqueue на ожидание.
- **Cost:** O(1) + диспетч на тик пока не терминален.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) + диспетч на тик пока не терминален.
- **Source:** —
- **Since:** —

## `fn::NodeDone::Op::Dispatch`

```cpp
static void Dispatch(void *ctx) noexcept {
```

- **What:** GameTick-диспетч: терминал, кап бюджета или перепроверка.
- **Low-level:** чтение статуса + счётчик; re-enqueue пока pending.
- **Cost:** O(1) на диспетч.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) на диспетч.
- **Source:** —
- **Since:** —

## `fn::NodeDone::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) &&noexcept {
```

- **What:** связать ожидание с получателем (rvalue-сендер).
- **Low-level:** построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `fn::NodeDone::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** связать ожидание с получателем (константный доступ).
- **Low-level:** построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `fn::Done`

```cpp
inline NodeDone Node::Done(uint32_t timeout_ticks) noexcept {
```

- **What:** реализация Node::Done (объявлен выше, узел уже полон).
- **Low-level:** поля сендера, без вербов.
- **Cost:** ноль.
- **Thread:** owning thread узла.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).