# API: `sdk/include/fn/bricks.hpp`

## `fn::Describe`

```cpp
constexpr const char *Describe(BrickStatus s) noexcept {
```

- **What:** What: человекочитаемый текст статуса (статика, никогда null).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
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

- **What:** What: терминален ли статус (дальше не поменяется без сброса).
- **Low-level:** Low-level: сравнение с Success/Failure/Cancelled, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::Node::Name`

```cpp
uint64_t Name() const noexcept { return name_; }
```

- **What:** What: имя-хэш узла (ключ в трассах и инспекторе).
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::Node::Status`

```cpp
BrickStatus Status() const noexcept { return status_; }
```

- **What:** What: текущий статус узла.
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** нет.
- **Thread:** owning thread (пишет только он).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::Node::IsTerminal`

```cpp
bool IsTerminal() const noexcept { return ::fn::IsTerminal(status_); }
```

- **What:** What: терминален ли узел (Success/Failure/Cancelled).
- **Low-level:** Low-level: fn::IsTerminal над полем, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::Node::SetStatus`

```cpp
void SetStatus(BrickStatus s, uint64_t input, uint64_t output, float time_sec, uint64_t reason) noexcept {
```

- **What:** What: смена статуса + запись в кольцо трассы.
- **Low-level:** Low-level: запись полей и кольцевого слота, без вербов.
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

- **What:** What: терминальный успех (пишет трассу с выходом).
- **Low-level:** Low-level: SetStatus(Success), без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::Node::Fail`

```cpp
void Fail(uint64_t reason, float time_sec) noexcept {
```

- **What:** What: терминальный провал (пишет трассу с причиной).
- **Low-level:** Low-level: SetStatus(Failure), без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::Node::Cancel`

```cpp
void Cancel(uint64_t reason, float time_sec) noexcept {
```

- **What:** What: структурная отмена (R-12): узел снят владельцем.
- **Low-level:** Low-level: SetStatus(Cancelled), без вербов.
- **Cost:** O(1).
- **Thread:** owning thread (или отменяющий владелец).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::Node::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return count_; }
```

- **What:** What: число записей в кольце (не больше kTraceCap).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::Node::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return total_; }
```

- **What:** What: всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::Node::TraceAt`

```cpp
const NodeTrace &TraceAt(uint8_t i) const noexcept {
```

- **What:** What: i-я запись от старой к новой (i < TraceSize; инспектор U).
- **Low-level:** Low-level: индекс в кольцо, без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::Node::Done`

```cpp
NodeDone Done(uint32_t timeout_ticks = 150) noexcept;
```

- **What:** What: ожидание терминала (`co_await node.Done()` из dota::Task).
- **Low-level:** Low-level: GameTick-перепроверка IsTerminal, см. NodeDone.
- **Cost:** ноль до постановки; диспетч на тик пока Running/Idle.
- **Thread:** постановка — игровой тик внутри Task.
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task.
- **Price:** Cheap — ноль до постановки; диспетч на тик пока Running/Idle.
- **Source:** —
- **Since:** —

## `fn::NodeDone::Op::Start`

```cpp
void Start() noexcept {
```

- **What:** What: быстрый путь (узел уже терминален), иначе встать на GameTick.
- **Low-level:** Low-level: чтение статуса; GameTick().Enqueue на ожидание.
- **Cost:** O(1) + диспетч на тик пока не терминален.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** Cheap — O(1) + диспетч на тик пока не терминален.
- **Source:** —
- **Since:** —

## `fn::NodeDone::Op::Dispatch`

```cpp
static void Dispatch(void *ctx) noexcept {
```

- **What:** What: GameTick-диспетч: терминал, кап бюджета или перепроверка.
- **Low-level:** Low-level: чтение статуса + счётчик; re-enqueue пока pending.
- **Cost:** O(1) на диспетч.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** Cheap — O(1) на диспетч.
- **Source:** —
- **Since:** —

## `fn::NodeDone::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) &&noexcept {
```

- **What:** What: связать ожидание с получателем (rvalue-сендер).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `fn::NodeDone::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** What: связать ожидание с получателем (константный доступ).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `fn::Done`

```cpp
inline NodeDone Node::Done(uint32_t timeout_ticks) noexcept {
```

- **What:** What: реализация Node::Done (объявлен выше, узел уже полон).
- **Low-level:** Low-level: поля сендера, без вербов.
- **Cost:** ноль.
- **Thread:** owning thread узла.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).