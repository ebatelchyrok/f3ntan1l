# API: `sdk/include/dota/scopes.hpp`

## `dota::CancelReasonName`

```cpp
constexpr const char *CancelReasonName(CancelReason r) noexcept {
```

- **What:** What: короткое имя причины отмены для логов и Fault.
- **Low-level:** Low-level: чистый switch, без вербов.
- **Cost:** Cost: ноль (compile time).
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::ToFault`

```cpp
constexpr fn::Fault ToFault( Cancelled c, std::source_location loc = std::source_location::current()) noexcept {
```

- **What:** What: сворачивает отмену в Fault для цепочек Result<T, Fault>.
- **Low-level:** Low-level: Fault::Make(Cancelled, имя причины), без вербов.
- **Cost:** Cost: одна маленькая структура.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна маленькая структура.
- **Source:** —
- **Since:** build 11300839

## `dota::IsCancelFault`

```cpp
constexpr bool IsCancelFault(const fn::Fault &f) noexcept {
```

- **What:** What: true, если Fault — доставленная отмена (код Cancelled).
- **Low-level:** Low-level: сравнение кода, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelToken::Reason`

```cpp
CancelReason Reason() const noexcept {
```

- **What:** What: причина последней отмены (User, если отмены не было).
- **Low-level:** Low-level: один relaxed-load причины, без вербов.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelToken::AsStopToken`

```cpp
constexpr fn::StopToken AsStopToken() const noexcept { return stop_; }
```

- **What:** What: флаг как fn::StopToken для Task::SetStopToken и старых точек.
- **Low-level:** Low-level: копия POD-снимка, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelToken::Valid`

```cpp
constexpr bool Valid() const noexcept { return reason_ != nullptr; }
```

- **What:** What: есть ли за токеном живой источник.
- **Low-level:** Low-level: проверка указателя, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelSource::RequestStop`

```cpp
void RequestStop(CancelReason r) noexcept {
```

- **What:** What: запросить отмену с причиной (первая причина побеждает).
- **Low-level:** Low-level: relaxed-store причины + release-store флага, без вербов.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelSource::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: сбросить флаг и причину (перезапуск после Stop).
- **Low-level:** Low-level: два store, без вербов.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой (владелец). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelSource::StopRequested`

```cpp
bool StopRequested() const noexcept { return stop_.stop_requested(); }
```

- **What:** What: запрошена ли отмена.
- **Low-level:** Low-level: acquire-load флага, без вербов.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelSource::Reason`

```cpp
CancelReason Reason() const noexcept {
```

- **What:** What: причина последней отмены (User, если отмены не было).
- **Low-level:** Low-level: relaxed-load, без вербов.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelSource::ReasonPtr`

```cpp
const std::atomic<uint8_t> *ReasonPtr() const noexcept { return &reason_; }
```

- **What:** What: указатель причины для инжекции в кадр Task (SetStopReason):
- **Low-level:** Low-level: адрес поля, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой (читать — любой; источник живёт у владельца). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelSource::Token`

```cpp
CancelToken Token() const noexcept {
```

- **What:** What: снимок для задачи (флаг + причина).
- **Low-level:** Low-level: два указателя, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelSource::AsStopToken`

```cpp
fn::StopToken AsStopToken() const noexcept { return stop_.token(); }
```

- **What:** What: флаг как fn::StopToken для Task::SetStopToken.
- **Low-level:** Low-level: копия POD-снимка, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelPoint`

```cpp
inline fn::Option<Cancelled> CancelPoint( const CancelSource &src) noexcept {
```

- **What:** What: проверка отмены в длинном цикле без co_await (R-14): Some(reason),
- **Low-level:** Low-level: чтение флага и причины источника, без вербов.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::CancelPoint`

```cpp
inline fn::Option<Cancelled> CancelPoint( const CancelToken &tok) noexcept {
```

- **What:** What: то же для уже взятого токена.
- **Low-level:** Low-level: чтение флага и причины токена, без вербов.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::TaskCancelReason`

```cpp
inline CancelReason TaskCancelReason(const Task<void> &t) noexcept {
```

- **What:** What: причина, инжектированная в кадр подвешенной задачи (R-14):
- **Low-level:** Low-level: чтение reason-слота промиса, без вербов.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::ScopeKindName`

```cpp
constexpr const char *ScopeKindName(ScopeKind k) noexcept {
```

- **What:** What: короткое имя области для логов и инспектора.
- **Low-level:** Low-level: чистый switch, без вербов.
- **Cost:** Cost: ноль (compile time).
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::Unadopt`

```cpp
void Unadopt(Scope *kid) noexcept {
```

- **What:** What: отцепить ребёнка из списка (вызывается деструктором ребёнка).
- **Low-level:** Low-level: линейный поиск по ≤8 указателям, без вербов.
- **Cost:** Cost: O(8), без аллокаций и локов.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(8), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::Kind`

```cpp
ScopeKind Kind() const noexcept { return kind_; }
```

- **What:** What: вид области (plugin/match/tick/entity/scenario/branch).
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::IsClosed`

```cpp
bool IsClosed() const noexcept { return closed_; }
```

- **What:** What: закрыта ли область (Close уже вызван).
- **Low-level:** Low-level: чтение флага, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::Reason`

```cpp
CancelReason Reason() const noexcept { return cancel_.Reason(); }
```

- **What:** What: причина закрытия (User, если не закрыта).
- **Low-level:** Low-level: чтение причины источника, без вербов.
- **Cost:** Cost: O(1).
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::Token`

```cpp
CancelToken Token() const noexcept { return cancel_.Token(); }
```

- **What:** What: токен отмены области для задач и CancelPoint.
- **Low-level:** Low-level: два указателя, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::AsStopToken`

```cpp
fn::StopToken AsStopToken() const noexcept {
```

- **What:** What: флаг как fn::StopToken для Task::SetStopToken.
- **Low-level:** Low-level: копия POD-снимка, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::Spawn`

```cpp
template <typename Sender> requires fn::exec::detail::IsSender<std::remove_cvref_t<Sender>> bool Spawn(Sender &&sender) noexcept {
```

- **What:** What: положить сендер в область; после Close/Stop — отказ (false).
- **Low-level:** Low-level: fn::Scope::Spawn, без вербов.
- **Cost:** Cost: O(1), аллокация кадра — из квоты exec.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1), аллокация кадра — из квоты exec.
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::Cancel`

```cpp
void Cancel(CancelReason r) noexcept {
```

- **What:** What: погасить область с причиной и каскадом детей (первая побеждает).
- **Low-level:** Low-level: RequestStop + CancelAll + Close детей, без вербов.
- **Cost:** Cost: O(дети + задачи), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(дети + задачи), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::Close`

```cpp
void Close(CancelReason r) noexcept {
```

- **What:** What: закрыть область (вызывает хост; повторный вызов — no-op).
- **Low-level:** Low-level: Cancel + флаг закрытия, без вербов.
- **Cost:** Cost: O(дети + задачи), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(дети + задачи), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::PendingCount`

```cpp
size_t PendingCount() const noexcept { return senders_.PendingCount(); }
```

- **What:** What: число незавершённых задач области (своих; дети считаются отдельно).
- **Low-level:** Low-level: fn::Scope::PendingCount, без вербов.
- **Cost:** Cost: O(задачи ≤16).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(задачи ≤16).
- **Source:** —
- **Since:** build 11300839

## `dota::Scope::PollReady`

```cpp
bool PollReady() const noexcept { return senders_.PollReady(); }
```

- **What:** What: все свои задачи завершены или погашены.
- **Low-level:** Low-level: PendingCount == 0, без вербов.
- **Cost:** Cost: O(задачи ≤16).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(задачи ≤16).
- **Source:** —
- **Since:** build 11300839

## `dota::Delay`

```cpp
inline WaitDuration Delay(Duration d) noexcept { return WaitDuration{d}; }
```

- **What:** What: подождать длительность на колесе таймеров (R-13 Delay).
- **Low-level:** Low-level: dota::WaitDuration поверх TimerWheel, без опроса.
- **Cost:** Cost: ноль в простое; одно пробуждение GameTick-насоса.
- **Thread:** Thread: только внутри dota::Task (co_await), завершение — игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** только внутри dota::Task (co_await), завершение — игровой тик.
- **Price:** ноль в простое; одно пробуждение GameTick-насоса.
- **Source:** —
- **Since:** build 11300839

## `dota::Ticks`

```cpp
inline WaitTicks Ticks(uint32_t n) noexcept { return WaitTicks{n}; }
```

- **What:** What: подождать N тиков на колесе таймеров.
- **Low-level:** Low-level: dota::WaitTicks поверх TimerWheel, без опроса.
- **Cost:** Cost: ноль в простое; одно пробуждение GameTick-насоса.
- **Thread:** Thread: только внутри dota::Task (co_await), завершение — игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** только внутри dota::Task (co_await), завершение — игровой тик.
- **Price:** ноль в простое; одно пробуждение GameTick-насоса.
- **Source:** —
- **Since:** build 11300839

## `dota::WaitExpr::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** What: связать ожидание с получателем (план/домен — по типу значения).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** Cost: ноль (постановка — в Start).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** build 11300839

## `dota::WaitExpr::Connect`

```cpp
template <typename Rcvr> requires std::is_copy_constructible_v<Pred> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** What: связать ожидание с получателем (копируемый предикат).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** Cost: ноль (постановка — в Start).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** build 11300839

## `dota::WaitExpr`

```cpp
template <typename Pred> WaitExpr(Pred, const uint32_t *, float) -> WaitExpr<std::decay_t<Pred>>;
```

- **What:** What: вывод типа предиката WaitExpr (CTAD) для таймаута в секундах.
- **Low-level:** Low-level: только типы, без вербов.
- **Cost:** Cost: ноль (compile time).
- **Thread:** Thread: любой (compile time). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::WaitExpr`

```cpp
template <typename Pred> WaitExpr(Pred, const uint32_t *, Duration) -> WaitExpr<std::decay_t<Pred>>;
```

- **What:** What: вывод типа предиката WaitExpr (CTAD) для типизированной длительности.
- **Low-level:** Low-level: только типы, без вербов.
- **Cost:** Cost: ноль (compile time).
- **Thread:** Thread: любой (compile time). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Until`

```cpp
template <typename ColTicksFn, typename Pred> WaitExpr<GuardedPredicate<ColTicksFn, Pred>> Until(ColTicksFn col_ticks, ColumnMask mask, Pred pred, float timeout_sec) noexcept( std::is_nothrow_move_constructible_v<ColTicksFn> && std::is_noth
```

- **What:** What: Until по маске колонок (R-13, фабрика поверх GuardUntilColumns):
- **Low-level:** Low-level: GuardedPredicate + WaitExpr, без вербов кроме предиката.
- **Cost:** Cost: пробуждение за тик + предикат только при смене колонок.
- **Thread:** Thread: постановка — игровой тик внутри Task. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task.
- **Price:** пробуждение за тик + предикат только при смене колонок.
- **Source:** —
- **Since:** build 11300839

## `dota::Until`

```cpp
template <typename ColTicksFn, typename Pred> WaitExpr<GuardedPredicate<ColTicksFn, Pred>> Until(ColTicksFn col_ticks, ColumnMask mask, Pred pred, Duration timeout) noexcept( std::is_nothrow_move_constructible_v<ColTicksFn> && std::is_nothr
```

- **What:** What: то же с типизированной длительностью.
- **Low-level:** Low-level: GuardedPredicate + WaitExpr, без вербов кроме предиката.
- **Cost:** Cost: пробуждение за тик + предикат только при смене колонок.
- **Thread:** Thread: постановка — игровой тик внутри Task. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task.
- **Price:** пробуждение за тик + предикат только при смене колонок.
- **Source:** —
- **Since:** build 11300839

## `dota::NextEvent::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** What: связать ожидание с получателем (план/домен — по типу значения).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** Cost: ноль (постановка — в Start).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** build 11300839

## `dota::NextEvent::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** What: связать ожидание с получателем (константный доступ).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** Cost: ноль (постановка — в Start).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** build 11300839

## `dota::WaitAck::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** What: связать ожидание с получателем (план/домен — по типу значения).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** Cost: ноль (постановка — в Start).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** build 11300839

## `dota::WaitAck::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** What: связать ожидание с получателем (константный доступ).
- **Low-level:** Low-level: построение Op, без вербов.
- **Cost:** Cost: ноль (постановка — в Start).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** build 11300839

## `dota::Script::EnsureRunning`

```cpp
void EnsureRunning(Task<void> &&t) noexcept {
```

- **What:** What: запустить, если не идёт (идущую не трогает).
- **Low-level:** Low-level: Adopt при простое, без вербов.
- **Cost:** Cost: O(1) + шаг корутины.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1) + шаг корутины.
- **Source:** —
- **Since:** build 11300839

## `dota::Script::Restart`

```cpp
void Restart(Task<void> &&t) noexcept {
```

- **What:** What: перезапустить с новой корутиной (старая гаснет с Superseded).
- **Low-level:** Low-level: Cancel + Adopt, без вербов.
- **Cost:** Cost: O(1) + шаг корутины.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1) + шаг корутины.
- **Source:** —
- **Since:** build 11300839

## `dota::Script::Stop`

```cpp
void Stop(CancelReason r = CancelReason::User) noexcept {
```

- **What:** What: остановить с причиной из R-14 (Defer в корутине выполняется).
- **Low-level:** Low-level: RequestStop + destroy кадра (деструкторы локалов), без вербов.
- **Cost:** Cost: O(1).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::Script::Pause`

```cpp
void Pause() noexcept { paused_ = true; }
```

- **What:** What: приостановить без потери состояния (видно в инспекторе).
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Script::Resume`

```cpp
void Resume() noexcept { paused_ = false; }
```

- **What:** What: снять приостановку.
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Script::IsPaused`

```cpp
bool IsPaused() const noexcept { return paused_; }
```

- **What:** What: приостановлена ли задача.
- **Low-level:** Low-level: чтение флага, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Script::IsRunning`

```cpp
bool IsRunning() const noexcept { return task_.IsRunning(); }
```

- **What:** What: идёт ли корутина.
- **Low-level:** Low-level: Task::IsRunning, без вербов.
- **Cost:** Cost: O(1).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::Script::Reason`

```cpp
CancelReason Reason() const noexcept { return cancel_.Reason(); }
```

- **What:** What: причина последнего Stop (User, если Stop не вызывался).
- **Low-level:** Low-level: чтение причины источника, без вербов.
- **Cost:** Cost: O(1).
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::Script::Token`

```cpp
CancelToken Token() const noexcept { return cancel_.Token(); }
```

- **What:** What: токен отмены задачи для CancelPoint.
- **Low-level:** Low-level: два указателя, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Script::Tick`

```cpp
void Tick() noexcept {
```

- **What:** What: шаг хоста: двигает корутину, если не на паузе; конец — освободить.
- **Low-level:** Low-level: Task::Step/Cancel, без вербов.
- **Cost:** Cost: O(1) + шаг корутины.
- **Thread:** Thread: игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) + шаг корутины.
- **Source:** —
- **Since:** build 11300839

## `dota::Script::Adopt`

```cpp
void Adopt(Task<void> &&t) noexcept {
```

- **What:** What: принять кадр: сбросить отмену, привязать токен с причиной,
- **Low-level:** Low-level: Reset + SetStopToken/SetStopReason + Step, без вербов.
- **Cost:** Cost: O(1) + шаг корутины.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1) + шаг корутины.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitScripts::Find`

```cpp
Script *Find(Handle key) noexcept {
```

- **What:** What: найти задачу юнита (null — нет).
- **Low-level:** Low-level: линейный поиск по ≤N ключам, без вербов.
- **Cost:** Cost: O(N), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitScripts::EnsureRunning`

```cpp
bool EnsureRunning(Handle key, Task<void> &&t) noexcept {
```

- **What:** What: запустить задачу юнита (идущую не трогает); переполнение — отказ.
- **Low-level:** Low-level: Find или свободный слот + EnsureRunning, без вербов.
- **Cost:** Cost: O(N) + шаг корутины.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N) + шаг корутины.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitScripts::StopUnit`

```cpp
void StopUnit(Handle key, CancelReason r = CancelReason::User) noexcept {
```

- **What:** What: остановить задачу юнита с причиной.
- **Low-level:** Low-level: Script::Stop, без вербов.
- **Cost:** Cost: O(N).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N).
- **Source:** —
- **Since:** build 11300839

## `dota::UnitScripts::StopAll`

```cpp
void StopAll(CancelReason r) noexcept {
```

- **What:** What: остановить все экземпляры с причиной (выгрузка, конец матча).
- **Low-level:** Low-level: Script::Stop по всем занятым слотам, без вербов.
- **Cost:** Cost: O(N).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N).
- **Source:** —
- **Since:** build 11300839

## `dota::UnitScripts::Stop`

```cpp
void Stop(CancelReason r) noexcept { StopAll(r); }
```

- **What:** What: то же для StopFields (единое имя поля-останова).
- **Low-level:** Low-level: StopAll, без вербов.
- **Cost:** Cost: O(N).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N).
- **Source:** —
- **Since:** build 11300839

## `dota::UnitScripts::Sweep`

```cpp
void Sweep() noexcept {
```

- **What:** What: погасить экземпляры исчезнувших сущностей (EntityGone).
- **Low-level:** Low-level: верб Entity_IsAlive по занятым слотам, без аллокаций.
- **Cost:** Cost: один верб за занятый слот.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб за занятый слот.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitScripts::Tick`

```cpp
void Tick() noexcept {
```

- **What:** What: шаг хоста: двигает все идущие экземпляры.
- **Low-level:** Low-level: Script::Tick по занятым слотам, без вербов.
- **Cost:** Cost: O(N) + шаги корутин.
- **Thread:** Thread: игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(N) + шаги корутин.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitScripts::ActiveCount`

```cpp
size_t ActiveCount() const noexcept {
```

- **What:** What: число занятых слотов.
- **Low-level:** Low-level: подсчёт валидных ключей, без вербов.
- **Cost:** Cost: O(N).
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(N).
- **Source:** —
- **Since:** build 11300839

## `dota::Every::Tick`

```cpp
template <typename P> void Tick(P *self) {
```

- **What:** What: шаг хоста: отсчёт тиков, вызов метода по сроку.
- **Low-level:** Low-level: вызов (self->*Method)(), без вербов.
- **Cost:** Cost: O(1) в простое.
- **Thread:** Thread: игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) в простое.
- **Source:** —
- **Since:** build 11300839

## `dota::Every::Stop`

```cpp
void Stop(CancelReason r) noexcept {
```

- **What:** What: остановить с причиной (пауза + запись причины).
- **Low-level:** Low-level: флаг и поле, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Every::Resume`

```cpp
void Resume() noexcept { paused_ = false; }
```

- **What:** What: снять паузу/остановку.
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Every::IsPaused`

```cpp
bool IsPaused() const noexcept { return paused_; }
```

- **What:** What: на паузе ли таймер.
- **Low-level:** Low-level: чтение флага, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Every::Reason`

```cpp
CancelReason Reason() const noexcept { return stop_reason_; }
```

- **What:** What: причина последнего Stop.
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Watch::Tick`

```cpp
template <typename P> void Tick(P *self) {
```

- **What:** What: шаг хоста: фронт условия, однократный вызов действия.
- **Low-level:** Low-level: (self->*Cond)() + (self->*Act)() на фронте, без вербов.
- **Cost:** Cost: O(1) + условие; действие — только на фронте.
- **Thread:** Thread: игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) + условие; действие — только на фронте.
- **Source:** —
- **Since:** build 11300839

## `dota::Watch::Stop`

```cpp
void Stop(CancelReason r) noexcept {
```

- **What:** What: остановить с причиной (пауза + запись причины): StopFields из
- **Low-level:** Low-level: флаг и поле, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой (выгрузка). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Watch::Pause`

```cpp
void Pause() noexcept { paused_ = true; }
```

- **What:** What: приостановить сторож без потери фронта.
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Watch::Resume`

```cpp
void Resume() noexcept { paused_ = false; }
```

- **What:** What: снять приостановку/остановку.
- **Low-level:** Low-level: флаг, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Watch::IsPaused`

```cpp
bool IsPaused() const noexcept { return paused_; }
```

- **What:** What: на паузе ли сторож.
- **Low-level:** Low-level: чтение флага, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::Watch::Reason`

```cpp
CancelReason Reason() const noexcept { return stop_reason_; }
```

- **What:** What: причина последнего Stop.
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::HookSub::Track`

```cpp
void Track(uint64_t sub) noexcept {
```

- **What:** What: взять владение подпиской (предыдущая, если была, отписывается).
- **Low-level:** Low-level: верб Hook_Unsubscribe + запись id, без аллокаций.
- **Cost:** Cost: один верб.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб.
- **Source:** —
- **Since:** build 11300839

## `dota::HookSub::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: отписать и забыть id (идемпотентно; без API просто забывает).
- **Low-level:** Low-level: верб Hook_Unsubscribe, без аллокаций.
- **Cost:** Cost: один верб.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб.
- **Source:** —
- **Since:** build 11300839

## `dota::HookSub::Stop`

```cpp
void Stop(CancelReason) noexcept { Reset(); }
```

- **What:** What: остановить для StopFields (отписка; причине негде храниться —
- **Low-level:** Low-level: Reset, без аллокаций.
- **Cost:** Cost: один верб.
- **Thread:** Thread: игровой (выгрузка). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб.
- **Source:** —
- **Since:** build 11300839

## `dota::HookSub::Id`

```cpp
uint64_t Id() const noexcept { return id; }
```

- **What:** What: текущий id подписки (0 — нет).
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::PerMatch::BeginMatch`

```cpp
void BeginMatch() noexcept { value = T{}; }
```

- **What:** What: сброс в начале матча (вызывает хост).
- **Low-level:** Low-level: присваивание T{}, без вербов.
- **Cost:** Cost: O(sizeof T).
- **Thread:** Thread: игровой (начало матча). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(sizeof T).
- **Source:** —
- **Since:** build 11300839

## `dota::PerMatch::Get`

```cpp
T &Get() noexcept { return value; }
```

- **What:** What: доступ к значению матча.
- **Low-level:** Low-level: ссылка на поле, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::PerMatch::Get`

```cpp
const T &Get() const noexcept { return value; }
```

- **What:** What: доступ к значению матча (константный).
- **Low-level:** Low-level: ссылка на поле, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::PerUnit::Find`

```cpp
T *Find(Handle key) noexcept {
```

- **What:** What: значение юнита (null — нет записи).
- **Low-level:** Low-level: линейный поиск по ≤Cap ключам, без вербов.
- **Cost:** Cost: O(Cap), без аллокаций.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::PerUnit::Ensure`

```cpp
T *Ensure(Handle key) {
```

- **What:** What: значение юнита или запись по умолчанию (null при переполнении).
- **Low-level:** Low-level: Find или свободный слот, без вербов.
- **Cost:** Cost: O(Cap), без аллокаций.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::PerUnit::Remove`

```cpp
void Remove(Handle key) noexcept {
```

- **What:** What: убрать запись юнита.
- **Low-level:** Low-level: инвалидация ключа, без вербов.
- **Cost:** Cost: O(Cap).
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap).
- **Source:** —
- **Since:** build 11300839

## `dota::PerUnit::Sweep`

```cpp
void Sweep() noexcept {
```

- **What:** What: убрать записи исчезнувших сущностей.
- **Low-level:** Low-level: верб Entity_IsAlive по занятым слотам, без аллокаций.
- **Cost:** Cost: один верб за занятый слот.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб за занятый слот.
- **Source:** —
- **Since:** build 11300839

## `dota::PerUnit::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: убрать всё.
- **Low-level:** Low-level: инвалидация всех ключей, без вербов.
- **Cost:** Cost: O(Cap).
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap).
- **Source:** —
- **Since:** build 11300839

## `dota::PerUnit::Size`

```cpp
size_t Size() const noexcept {
```

- **What:** What: число занятых слотов.
- **Low-level:** Low-level: подсчёт валидных ключей, без вербов.
- **Cost:** Cost: O(Cap).
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap).
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).