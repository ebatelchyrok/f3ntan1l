# API: `sdk/include/dota/ticket.hpp`

## `dota::Describe`

```cpp
constexpr const char *Describe(TicketState s) noexcept {
```

- **What:** What: human-readable text for the ticket state (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** no allocations, no locks, constexpr.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations, no locks, constexpr.
- **Source:** —
- **Since:** —

## `dota::OrderSpec::ToBuilder`

```cpp
fn::Result<orders::detail_orders::Order, orders::OrderError> ToBuilder() const noexcept {
```

- **What:** What: проверка спеки и сборка orders::detail_orders::Order для отправки.
- **Low-level:** Low-level: та же таблица RequiredArgs, что у orders::SubmitWithTag.
- **Cost:** сканы дескрипторов, без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — сканы дескрипторов, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::TicketStage::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** What: связать ожидание с получателем (план/домен — по типу значения).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `dota::TicketStage::Connect`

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

## `dota::Ticket::Priority`

```cpp
Ticket &Priority(Enum::OrderPriority p) noexcept {
```

- **What:** What: приоритет отправки (действует только до отправки).
- **Low-level:** Low-level: поле спеки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Queue`

```cpp
Ticket &Queue(bool q = true) noexcept {
```

- **What:** What: поставить в очередь игры (shift-очередь) вместо замены ордера.
- **Low-level:** Low-level: поле спеки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Key`

```cpp
Ticket &Key(Hash32 key) noexcept {
```

- **What:** What: ключ идемпотентности (дедуплика повторов, M-02).
- **Low-level:** Low-level: поле спеки → tag_hash транспорта, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Origin`

```cpp
Ticket &Origin(Hash32 origin) noexcept {
```

- **What:** What: источник ордера (M-04: User/Plugin/Intent/Plan/Host как хэш).
- **Low-level:** Low-level: поле спеки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Channel`

```cpp
Ticket &Channel(Duration d) noexcept {
```

- **What:** What: ожидаемая длина ченнелинга (подсказка планировщику).
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::ExpectAck`

```cpp
Ticket &ExpectAck(Duration d) noexcept {
```

- **What:** What: ожидаемое время подтверждения (M-03): сколько ждать Acked после
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::ExpectedAck`

```cpp
Duration ExpectedAck() const noexcept { return expected_ack_; }
```

- **What:** What: ожидаемое время подтверждения (см. ExpectAck): ноль — оценка ещё
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Overdue`

```cpp
bool Overdue(Duration elapsed_since_sent) const noexcept {
```

- **What:** What: истёк ли срок ожидания подтверждения (M-03): время с отправки
- **Low-level:** Low-level: сравнение float, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::SyncSpec`

```cpp
void SyncSpec(const OrderSpec &s) noexcept {
```

- **What:** What: принять нормализованную спеку из конвейера (SAM-204 M-06):
- **Low-level:** Low-level: копия спеки, без вербов.
- **Cost:** копия спеки; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — копия спеки; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ticket::NotePipePassed`

```cpp
void NotePipePassed() noexcept { pipe_passed_ = true; }
```

- **What:** What: отметить успешный прогон конвейера (ставит RunOrderPipeline).
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteBound`

```cpp
void NoteBound() noexcept { bound_ = true; }
```

- **What:** What: отметить привязку к OrderCtx (ставит BindTicket конвейера).
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteObserveOnly`

```cpp
void NoteObserveOnly() noexcept { observe_only_ = true; }
```

- **What:** What: отметить режим наблюдения M-20 (ставит RunObserved после полного
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::IsObserveOnly`

```cpp
bool IsObserveOnly() const noexcept { return observe_only_; }
```

- **What:** What: стоит ли режим наблюдения (тикет в журнале, отправки не будет).
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::IsPipePassed`

```cpp
bool IsPipePassed() const noexcept { return pipe_passed_; }
```

- **What:** What: прошёл ли тикет конвейер (защёлка NotePipePassed).
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteLimitWait`

```cpp
void NoteLimitWait() noexcept {
```

- **What:** What: звено EngineLimit отложило ордер до следующего окна (M-09): флаг
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::WaitingOnEngineLimit`

```cpp
bool WaitingOnEngineLimit() const noexcept {
```

- **What:** What: ждёт ли ордер окна EngineLimit прямо сейчас (видно в профайлере).
- **Low-level:** Low-level: флаг + состояние, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::EnsureSent`

```cpp
void EnsureSent() noexcept {
```

- **What:** What: отправить намерение, если ещё Queued (идемпотентно).
- **Low-level:** Low-level: OrderSpec::ToBuilder + Orders_SubmitTagged, без вербов сверх.
- **Cost:** одна отправка; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — одна отправка; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ticket::State`

```cpp
TicketState State() const noexcept { return state_; }
```

- **What:** What: текущее состояние тикета.
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Is`

```cpp
bool Is(TicketState s) const noexcept { return state_ == s; }
```

- **What:** What: находится ли тикет ровно в этом состоянии.
- **Low-level:** Low-level: сравнение поля, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Ok`

```cpp
bool Ok() const noexcept { return state_ == TicketState::Done; }
```

- **What:** What: завершён ли приказ (Done).
- **Low-level:** Low-level: сравнение поля, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Reason`

```cpp
const char *Reason() const noexcept {
```

- **What:** What: причина отказа/замены (статический текст, никогда null).
- **Low-level:** Low-level: поле/Describe, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Spec`

```cpp
const OrderSpec &Spec() const noexcept { return spec_; }
```

- **What:** What: спека приказа (для тестов эквивалентности слоёв).
- **Low-level:** Low-level: ссылка на поле, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::ChannelHint`

```cpp
Duration ChannelHint() const noexcept { return channel_; }
```

- **What:** What: ожидаемая длина ченнелинга (см. Channel).
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteAcked`

```cpp
void NoteAcked() noexcept {
```

- **What:** What: отметить приём движком (монотонно вперёд).
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteStarted`

```cpp
void NoteStarted() noexcept {
```

- **What:** What: отметить начало каста/анимации (монотонно вперёд).
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteDone`

```cpp
void NoteDone() noexcept {
```

- **What:** What: отметить завершение приказа (монотонно вперёд).
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteFailed`

```cpp
void NoteFailed(orders::OrderError e) noexcept {
```

- **What:** What: отметить отклонение с причиной.
- **Low-level:** Low-level: поля, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteNoAck`

```cpp
void NoteNoAck() noexcept {
```

- **What:** What: отметить просрочку подтверждения (M-03): Sent без Acked за
- **Low-level:** Low-level: поля, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::NoteReplaced`

```cpp
void NoteReplaced() noexcept {
```

- **What:** What: отметить перебитие приказом с большим приоритетом.
- **Low-level:** Low-level: поля, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::Acked`

```cpp
TicketStage Acked() noexcept { return TicketStage{this, TicketState::Acked}; }
```

- **What:** What: ждать приёма движком.
- **Low-level:** Low-level: TicketStage-сендер, без вербов сверх GameTick.
- **Cost:** ноль до постановки; диспетч на тик до готовности.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** Cheap — ноль до постановки; диспетч на тик до готовности.
- **Source:** —
- **Since:** —

## `dota::Ticket::Started`

```cpp
TicketStage Started() noexcept { return TicketStage{this, TicketState::Started}; }
```

- **What:** What: ждать начала каста/анимации.
- **Low-level:** Low-level: TicketStage-сендер, без вербов сверх GameTick.
- **Cost:** ноль до постановки; диспетч на тик до готовности.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** Cheap — ноль до постановки; диспетч на тик до готовности.
- **Source:** —
- **Since:** —

## `dota::Ticket::Done`

```cpp
TicketStage Done() noexcept { return TicketStage{this, TicketState::Done}; }
```

- **What:** What: ждать завершения приказа.
- **Low-level:** Low-level: TicketStage-сендер, без вербов сверх GameTick.
- **Cost:** ноль до постановки; диспетч на тик до готовности.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** Cheap — ноль до постановки; диспетч на тик до готовности.
- **Source:** —
- **Since:** —

## `dota::Ticket::Until`

```cpp
TicketStage Until(TicketState want) noexcept { return TicketStage{this, want}; }
```

- **What:** What: ждать не ниже указанного состояния прогресса.
- **Low-level:** Low-level: TicketStage-сендер, без вербов сверх GameTick.
- **Cost:** ноль до постановки; диспетч на тик до готовности.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** Cheap — ноль до постановки; диспетч на тик до готовности.
- **Source:** —
- **Since:** —

## `dota::Ticket::Connect`

```cpp
template <typename Rcvr> TicketStage::Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** What: связать тикет как сендер (co_await t == Until(Done)).
- **Low-level:** Low-level: построение Op поверх TicketStage, без вербов. Только rvalue:
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `dota::Ticket::Fail`

```cpp
orders::OrderError Fail() const noexcept { return fail_; }
```

- **What:** What: код отказа тикета (OrderError при Failed, иначе NoBridge).
- **Low-level:** Low-level: поле, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Ticket::IsDisarmed`

```cpp
bool IsDisarmed() const noexcept { return disarmed_; }
```

- **What:** What: разоружён ли тикет move-ом (ожидания по нему — Err(Internal)).
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Start`

```cpp
template <typename Rcvr> void TicketStage::Op<Rcvr>::Start() noexcept {
```

- **What:** What: отправить тикет при нужде и встать на GameTick (реализация Op).
- **Low-level:** Low-level: Ticket::EnsureSent + GameTick().Enqueue, без вербов сверх.
- **Cost:** O(1) + отправка при первом старте.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) + отправка при первом старте.
- **Source:** —
- **Since:** —

## `dota::Dispatch`

```cpp
template <typename Rcvr> void TicketStage::Op<Rcvr>::Dispatch(void *ctx) noexcept {
```

- **What:** What: GameTick-диспетч ожидания стадии (реализация Op).
- **Low-level:** Low-level: чтение TicketState; Acked на первом диспетче после Sent при
- **Cost:** O(1) на диспетч.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** Cheap — O(1) на диспетч.
- **Source:** —
- **Since:** —

## `dota::CastDraft::Target`

```cpp
public: CastDraft &Target(const CNPC &target) noexcept {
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

## `dota::CastDraft::Target`

```cpp
CastDraft &Target(WorldPos pos) noexcept {
```

- **What:** What: точка назначения (только для видов с точкой).
- **Low-level:** Low-level: поле спеки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::CastDraft::Queue`

```cpp
CastDraft &Queue(bool q = true) noexcept {
```

- **What:** What: поставить в очередь игры вместо замены ордера.
- **Low-level:** Low-level: поле спеки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::CastDraft::Priority`

```cpp
CastDraft &Priority(Enum::OrderPriority p) noexcept {
```

- **What:** What: приоритет отправки.
- **Low-level:** Low-level: поле спеки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::CastDraft::Key`

```cpp
CastDraft &Key(Hash32 key) noexcept {
```

- **What:** What: ключ идемпотентности (дедуплика повторов).
- **Low-level:** Low-level: поле спеки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::CastDraft::Origin`

```cpp
CastDraft &Origin(Hash32 origin) noexcept {
```

- **What:** What: источник ордера (M-04 как хэш; локальная метка, см. Ticket::Origin).
- **Low-level:** Low-level: поле спеки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::CastDraft::Build`

```cpp
fn::Result<OrderSpec, orders::OrderError> Build() const noexcept {
```

- **What:** What: собрать спеку (проверка обязательных полей → Result).
- **Low-level:** Low-level: присутствие цели/точки по виду K, без вербов.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::CastDraft::Submit`

```cpp
Ticket Submit() const noexcept;
```

- **What:** What: отправить черновик (немедленно, без ленивого тикета).
- **Low-level:** Low-level: dota::Send поверх спеки.
- **Cost:** одна отправка; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — одна отправка; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::OrderRoot::TargetOfItem`

```cpp
template <typename I> requires detail_ticket::ItemClass<I> CastDraft<traits::TargetOfItem(I::kId)> Use() const noexcept {
```

- **What:** What: черновик применения предмета I (вид цели — из трейтов).
- **Low-level:** Low-level: предмет из инвентаря кастера по I::kId, вид из TargetOfItem.
- **Cost:** один верб поиска предмета; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — один верб поиска предмета; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::OrderRoot::MoveTo`

```cpp
Ticket MoveTo(WorldPos pos) const noexcept;
```

- **What:** What: приказ движения (простой ордер: спека + тикет, без тип-состояния).
- **Low-level:** Low-level: OrderSpec{MoveToPosition} + Ticket, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::OrderRoot::Attack`

```cpp
Ticket Attack(const CNPC &target) const noexcept;
```

- **What:** What: приказ атаки цели (простой ордер: спека + тикет).
- **Low-level:** Low-level: OrderSpec{AttackTarget} + Ticket, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::OrderRoot::Stop`

```cpp
Ticket Stop() const noexcept;
```

- **What:** What: приказ остановки (простой ордер: спека + тикет).
- **Low-level:** Low-level: OrderSpec{Stop} + Ticket, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::OrderRoot::Hold`

```cpp
Ticket Hold() const noexcept;
```

- **What:** What: приказ удержания позиции (простой ордер: спека + тикет).
- **Low-level:** Low-level: OrderSpec{HoldPosition} + Ticket, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Order`

```cpp
inline OrderRoot Order(const CNPC &issuer) noexcept { return OrderRoot{issuer}; }
```

- **What:** What: корень билдера приказов от юнита (второй слой).
- **Low-level:** Low-level: OrderRoot{issuer}, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Order`

```cpp
template <typename T> inline OrderRoot Order(const Live<T> &unit) noexcept {
```

- **What:** What: корень билдера приказов от ручки Live (второй слой).
- **Low-level:** Low-level: CNPC по Handle ручки, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::Send`

```cpp
inline Ticket Send(const OrderSpec &spec) noexcept {
```

- **What:** What: немедленная отправка спеки (третий слой, данные).
- **Low-level:** Low-level: ToBuilder + Orders_SubmitTagged; Failed-тикет без отправки.
- **Cost:** одна отправка; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — одна отправка; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::MoveTo`

```cpp
inline Ticket OrderRoot::MoveTo(WorldPos pos) const noexcept {
```

- **What:** What: приказ движения (реализация корня билдера).
- **Low-level:** Low-level: OrderSpec{MoveToPosition} + Ticket, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Attack`

```cpp
inline Ticket OrderRoot::Attack(const CNPC &target) const noexcept {
```

- **What:** What: приказ атаки цели (реализация корня билдера).
- **Low-level:** Low-level: OrderSpec{AttackTarget} + Ticket, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Stop`

```cpp
inline Ticket OrderRoot::Stop() const noexcept {
```

- **What:** What: приказ остановки (реализация корня билдера).
- **Low-level:** Low-level: OrderSpec{Stop} + Ticket, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Hold`

```cpp
inline Ticket OrderRoot::Hold() const noexcept {
```

- **What:** What: приказ удержания позиции (реализация корня билдера).
- **Low-level:** Low-level: OrderSpec{HoldPosition} + Ticket, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Submit`

```cpp
template <Target K> inline Ticket CastDraft<K>::Submit() const noexcept {
```

- **What:** What: отправить черновик (реализация; см. объявление в классе).
- **Low-level:** Low-level: Build + dota::Send поверх спеки.
- **Cost:** одна отправка; без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — одна отправка; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::MoveTo`

```cpp
template <typename T> template <typename P> inline Ticket Live<T>::MoveTo(const P &pos) const noexcept {
```

- **What:** What: глагол движения (реализация; см. объявление в Live).
- **Low-level:** Low-level: OrderRoot::MoveTo поверх спеки, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Attack`

```cpp
template <typename T> template <typename U> inline Ticket Live<T>::Attack(const U &target) const noexcept {
```

- **What:** What: глагол атаки (реализация; см. объявление в Live).
- **Low-level:** Low-level: OrderRoot::Attack поверх спеки, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Stop`

```cpp
template <typename T> inline Ticket Live<T>::Stop() const noexcept {
```

- **What:** What: глагол остановки (реализация; см. объявление в Live).
- **Low-level:** Low-level: OrderRoot::Stop поверх спеки, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Hold`

```cpp
template <typename T> inline Ticket Live<T>::Hold() const noexcept {
```

- **What:** What: глагол удержания (реализация; см. объявление в Live).
- **Low-level:** Low-level: OrderRoot::Hold поверх спеки, без вербов сверх отправки.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Cast`

```cpp
template <typename T> template <typename A> inline Ticket Live<T>::Cast() const noexcept {
```

- **What:** What: глагол каста без цели (реализация; вид проверен при компиляции).
- **Low-level:** Low-level: CastDraft<A> + Ticket, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Cast`

```cpp
template <typename T> template <typename A, typename U> inline Ticket Live<T>::Cast(const U &target) const noexcept {
```

- **What:** What: глагол каста в цель (реализация; вид проверен при компиляции).
- **Low-level:** Low-level: CastDraft<A> + Ticket, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Use`

```cpp
template <typename T> template <typename I> inline Ticket Live<T>::Use() const noexcept {
```

- **What:** What: глагол применения предмета без цели (реализация).
- **Low-level:** Low-level: CastDraft<I> + Ticket, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Use`

```cpp
template <typename T> template <typename I, typename U> inline Ticket Live<T>::Use(const U &target) const noexcept {
```

- **What:** What: глагол применения предмета в цель (реализация).
- **Low-level:** Low-level: CastDraft<I> + Ticket, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).