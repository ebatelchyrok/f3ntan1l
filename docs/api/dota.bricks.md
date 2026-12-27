# API: `sdk/include/dota/bricks.hpp`

## `fn::AsTask`

```cpp
inline dota::Task<BrickStatus> AsTask(Node &node, uint32_t timeout_ticks = 150) {
```

- **What:** задача поверх узла; отмена обёртки отменяет узел.
- **Low-level:** co_await NodeDone + Defer-гард, без вербов сверх GameTick.
- **Cost:** один кадр + диспетч на тик пока узел не терминален.
- **Thread:** создание — любое; Step — игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** создание — любое; Step — игровой тик.
- **Price:** один кадр + диспетч на тик пока узел не терминален.
- **Source:** —
- **Since:** —

## `fn::AsSignal`

```cpp
template <typename T> bool AsSignal(const dota::Task<T> &task, Signal<T> &out) {
```

- **What:** скопировать результат завершённой задачи в сигнал.
- **Low-level:** чтение Option + Signal::Set, без вербов.
- **Cost:** одна копия T при наличии значения; без аллокаций.
- **Thread:** owning thread сигнала.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — одна копия T при наличии значения; без аллокаций.
- **Source:** —
- **Since:** —

## `fn::AsNode`

```cpp
inline Node AsNode(uint64_t name, BrickStatus status, uint64_t reason = 0, float time_sec = 0.0f) {
```

- **What:** построить узел из имени и статуса.
- **Low-level:** Node + SetStatus, без вербов.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::AsNode`

```cpp
inline Node AsNode(uint64_t name, const Signal<BrickStatus> &sig, float time_sec = 0.0f) {
```

- **What:** построить узел из имени и сигнала BrickStatus.
- **Low-level:** Node + SetStatus, без вербов.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::AsNode`

```cpp
template <typename T> Node AsNode(uint64_t name, const dota::Task<T> &task, float time_sec = 0.0f) {
```

- **What:** построить узел из имени и живости задачи.
- **Low-level:** чтение IsRunning/IsDone/Result, без вербов.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::MessageSink::Push`

```cpp
bool Push(const T &msg) noexcept( std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** доставить запись (false — ящик полон, запись отброшена).
- **Low-level:** Mailbox::TryPush, без вербов.
- **Cost:** O(1), одна копия T, без аллокаций.
- **Thread:** owning thread ящика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), одна копия T, без аллокаций.
- **Source:** —
- **Since:** —

## `fn::MessageSink::Size`

```cpp
size_t Size() const noexcept { return box != nullptr ? box->Size() : 0; }
```

- **What:** число недоставленных (непрочитанных) записей.
- **Low-level:** Mailbox::Size, без вербов.
- **Cost:** нет.
- **Thread:** owning thread ящика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `fn::AsMessageSink`

```cpp
template <typename T, size_t N> MessageSink<T, N> AsMessageSink(dota::svc::Mailbox<T, N> &box) noexcept {
```

- **What:** построить сток поверх ящика.
- **Low-level:** указатель, без вербов.
- **Cost:** нет.
- **Thread:** owning thread ящика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::ToBrickStatus`

```cpp
constexpr fn::BrickStatus ToBrickStatus(TicketState s) noexcept {
```

- **What:** единый статус кирпичей из состояния тикета (Queued/Sent/Acked/ Started в полёте → Running; Done → Success; Failed → Failure; Replaced (перебит приоритетом, M) → Cancelled).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок, constexpr.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок, constexpr.
- **Source:** —
- **Since:** —

## `dota::svc::MailboxReceive::Op::Start`

```cpp
void Start() noexcept {
```

- **What:** быстрый путь (сообщение уже в ящике), иначе встать на GameTick.
- **Low-level:** TryPop; GameTick().Enqueue на ожидание.
- **Cost:** O(1) + диспетч на тик пока пусто.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) + диспетч на тик пока пусто.
- **Source:** —
- **Since:** —

## `dota::svc::MailboxReceive::Op::Dispatch`

```cpp
static void Dispatch(void *ctx) noexcept {
```

- **What:** GameTick-диспетч: сообщение, кап бюджета или перепроверка.
- **Low-level:** TryPop + счётчик; re-enqueue пока pending.
- **Cost:** O(1) на диспетч.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) на диспетч.
- **Source:** —
- **Since:** —

## `dota::svc::MailboxReceive::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) &&noexcept {
```

- **What:** связать приём с получателем (rvalue-сендер).
- **Low-level:** построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `dota::svc::MailboxReceive::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** связать приём с получателем (константный доступ).
- **Low-level:** построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `dota::svc::Receive`

```cpp
template <typename T, size_t N> MailboxReceive<T, N> Mailbox<T, N>::Receive(uint32_t timeout_ticks) noexcept {
```

- **What:** определение Mailbox::Receive (объявлена в services.hpp).
- **Low-level:** поля сендера, без вербов.
- **Cost:** ноль.
- **Thread:** owning thread ящика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).