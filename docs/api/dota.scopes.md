# API: `sdk/include/dota/scopes.hpp`

## `dota::CancelReasonName`

```cpp
constexpr const char *CancelReasonName(CancelReason r) noexcept {
```

- **What:** короткое имя причины отмены для логов и Fault.
- **Low-level:** чистый switch, без вербов.
- **Cost:** ноль (compile time).
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль (compile time).
- **Source:** —
- **Since:** —

## `dota::ToFault`

```cpp
constexpr fn::Fault ToFault( Cancelled c, std::source_location loc = std::source_location::current()) noexcept {
```

- **What:** сворачивает отмену в Fault для цепочек Result<T, Fault>.
- **Low-level:** Fault::Make(Cancelled, имя причины), без вербов.
- **Cost:** одна маленькая структура.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна маленькая структура.
- **Source:** —
- **Since:** —

## `dota::IsCancelFault`

```cpp
constexpr bool IsCancelFault(const fn::Fault &f) noexcept {
```

- **What:** true, если Fault — доставленная отмена (код Cancelled).
- **Low-level:** сравнение кода, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::CancelToken::Reason`

```cpp
CancelReason Reason() const noexcept {
```

- **What:** причина последней отмены (User, если отмены не было).
- **Low-level:** один relaxed-load причины, без вербов.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::CancelToken::AsStopToken`

```cpp
constexpr fn::StopToken AsStopToken() const noexcept { return stop_; }
```

- **What:** флаг как fn::StopToken для Task::SetStopToken и старых точек.
- **Low-level:** копия POD-снимка, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::CancelToken::Valid`

```cpp
constexpr bool Valid() const noexcept { return reason_ != nullptr; }
```

- **What:** есть ли за токеном живой источник.
- **Low-level:** проверка указателя, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::CancelSource::RequestStop`

```cpp
void RequestStop(CancelReason r) noexcept {
```

- **What:** запросить отмену с причиной (первая причина побеждает).
- **Low-level:** relaxed-store причины + release-store флага, без вербов.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::CancelSource::Reset`

```cpp
void Reset() noexcept {
```

- **What:** сбросить флаг и причину (перезапуск после Stop).
- **Low-level:** два store, без вербов.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой (владелец).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::CancelSource::StopRequested`

```cpp
bool StopRequested() const noexcept { return stop_.stop_requested(); }
```

- **What:** запрошена ли отмена.
- **Low-level:** acquire-load флага, без вербов.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::CancelSource::Reason`

```cpp
CancelReason Reason() const noexcept {
```

- **What:** причина последней отмены (User, если отмены не было).
- **Low-level:** relaxed-load, без вербов.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::CancelSource::ReasonPtr`

```cpp
const std::atomic<uint8_t> *ReasonPtr() const noexcept { return &reason_; }
```

- **What:** указатель причины для инжекции в кадр Task (SetStopReason): подвешенная задача несёт ту же причину, что источник.
- **Low-level:** адрес поля, без вербов.
- **Cost:** ноль.
- **Thread:** любой (читать — любой; источник живёт у владельца).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::CancelSource::Token`

```cpp
CancelToken Token() const noexcept {
```

- **What:** снимок для задачи (флаг + причина).
- **Low-level:** два указателя, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::CancelSource::AsStopToken`

```cpp
fn::StopToken AsStopToken() const noexcept { return stop_.token(); }
```

- **What:** флаг как fn::StopToken для Task::SetStopToken.
- **Low-level:** копия POD-снимка, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::CancelPoint`

```cpp
inline fn::Option<Cancelled> CancelPoint( const CancelSource &src) noexcept {
```

- **What:** проверка отмены в длинном цикле без co_await (R-14): Some(reason), если источник остановлен, иначе пусто.
- **Low-level:** чтение флага и причины источника, без вербов.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::CancelPoint`

```cpp
inline fn::Option<Cancelled> CancelPoint( const CancelToken &tok) noexcept {
```

- **What:** то же для уже взятого токена.
- **Low-level:** чтение флага и причины токена, без вербов.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::TaskCancelReason`

```cpp
inline CancelReason TaskCancelReason(const Task<void> &t) noexcept {
```

- **What:** причина, инжектированная в кадр подвешенной задачи (R-14): кадр несёт причину источника, даже если код после co_await уже не выполняется (парк разбирает Defer, см. Task::SetStopReason). Без инжекции (Adopt/Script её делают) — User.
- **Low-level:** чтение reason-слота промиса, без вербов.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::ScopeKindName`

```cpp
constexpr const char *ScopeKindName(ScopeKind k) noexcept {
```

- **What:** короткое имя области для логов и инспектора.
- **Low-level:** чистый switch, без вербов.
- **Cost:** ноль (compile time).
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль (compile time).
- **Source:** —
- **Since:** —

## `dota::Scope::Unadopt`

```cpp
void Unadopt(Scope *kid) noexcept {
```

- **What:** отцепить ребёнка из списка (вызывается деструктором ребёнка).
- **Low-level:** линейный поиск по ≤8 указателям, без вербов.
- **Cost:** O(8), без аллокаций и локов.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(8), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Scope::Kind`

```cpp
ScopeKind Kind() const noexcept { return kind_; }
```

- **What:** вид области (plugin/match/tick/entity/scenario/branch).
- **Low-level:** чтение поля, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Scope::IsClosed`

```cpp
bool IsClosed() const noexcept { return closed_; }
```

- **What:** закрыта ли область (Close уже вызван).
- **Low-level:** чтение флага, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Scope::Reason`

```cpp
CancelReason Reason() const noexcept { return cancel_.Reason(); }
```

- **What:** причина закрытия (User, если не закрыта).
- **Low-level:** чтение причины источника, без вербов.
- **Cost:** O(1).
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::Scope::Token`

```cpp
CancelToken Token() const noexcept { return cancel_.Token(); }
```

- **What:** токен отмены области для задач и CancelPoint.
- **Low-level:** два указателя, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Scope::AsStopToken`

```cpp
fn::StopToken AsStopToken() const noexcept {
```

- **What:** флаг как fn::StopToken для Task::SetStopToken.
- **Low-level:** копия POD-снимка, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Scope::Spawn`

```cpp
template <typename Sender> requires fn::exec::detail::IsSender<std::remove_cvref_t<Sender>> bool Spawn(Sender &&sender) noexcept {
```

- **What:** положить сендер в область; после Close/Stop — отказ (false). Сендеры токена не несут (канал fn::Scope — bool-only Abandoned): причина отмены области читается через Token()/Reason() и доставляется задачам-корутинам инжекцией в кадре (Script::Adopt + TaskCancelReason).
- **Low-level:** fn::Scope::Spawn, без вербов.
- **Cost:** O(1), аллокация кадра — из квоты exec.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1), аллокация кадра — из квоты exec.
- **Source:** —
- **Since:** —

## `dota::Scope::Cancel`

```cpp
void Cancel(CancelReason r) noexcept {
```

- **What:** погасить область с причиной и каскадом детей (первая побеждает).
- **Low-level:** RequestStop + CancelAll + Close детей, без вербов.
- **Cost:** O(дети + задачи), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(дети + задачи), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::Scope::Close`

```cpp
void Close(CancelReason r) noexcept {
```

- **What:** закрыть область (вызывает хост; повторный вызов — no-op).
- **Low-level:** Cancel + флаг закрытия, без вербов.
- **Cost:** O(дети + задачи), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(дети + задачи), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::Scope::PendingCount`

```cpp
size_t PendingCount() const noexcept { return senders_.PendingCount(); }
```

- **What:** число незавершённых задач области (своих; дети считаются отдельно).
- **Low-level:** fn::Scope::PendingCount, без вербов.
- **Cost:** O(задачи ≤16).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(задачи ≤16).
- **Source:** —
- **Since:** —

## `dota::Scope::PollReady`

```cpp
bool PollReady() const noexcept { return senders_.PollReady(); }
```

- **What:** все свои задачи завершены или погашены.
- **Low-level:** PendingCount == 0, без вербов.
- **Cost:** O(задачи ≤16).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(задачи ≤16).
- **Source:** —
- **Since:** —

## `dota::Nursery::NoteFault`

```cpp
void NoteFault(const fn::Fault &f, std::source_location loc) noexcept {
```

- **What:** записать первую ошибку, погасить соседей с Superseded.
- **Low-level:** копия Fault + At + Scope::Cancel, без вербов.
- **Cost:** O(задачи), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(задачи), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::Nursery::TakeFault`

```cpp
fn::Option<fn::Fault> TakeFault() noexcept {
```

- **What:** забрать первую ошибку группы (пусто — ошибок не было); забирает один раз, повторный вызов пуст. Выше по стеку клеить через Because.
- **Low-level:** копия Fault + сброс флага, без вербов.
- **Cost:** O(1).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::Nursery::Cancel`

```cpp
void Cancel(CancelReason r) noexcept { scope_.Cancel(r); }
```

- **What:** погасить группу с причиной (отмена родителя отменяет детей).
- **Low-level:** Scope::Cancel, без вербов.
- **Cost:** O(задачи), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(задачи), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::Nursery::Close`

```cpp
void Close(CancelReason r) noexcept { scope_.Close(r); }
```

- **What:** закрыть группу (повторный вызов — no-op).
- **Low-level:** Scope::Close, без вербов.
- **Cost:** O(задачи), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(задачи), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::Nursery::PollReady`

```cpp
bool PollReady() const noexcept { return scope_.PollReady(); }
```

- **What:** все задачи группы завершены или погашены.
- **Low-level:** Scope::PollReady, без вербов.
- **Cost:** O(задачи ≤16).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(задачи ≤16).
- **Source:** —
- **Since:** —

## `dota::Nursery::PendingCount`

```cpp
size_t PendingCount() const noexcept { return scope_.PendingCount(); }
```

- **What:** число незавершённых задач группы.
- **Low-level:** Scope::PendingCount, без вербов.
- **Cost:** O(задачи ≤16).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(задачи ≤16).
- **Source:** —
- **Since:** —

## `dota::Delay`

```cpp
inline WaitDuration Delay(Duration d) noexcept { return WaitDuration{d}; }
```

- **What:** подождать длительность на колесе таймеров (R-13 Delay).
- **Low-level:** dota::WaitDuration поверх TimerWheel, без опроса.
- **Cost:** ноль в простое; одно пробуждение GameTick-насоса.
- **Thread:** только внутри dota::Task (co_await), завершение — игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** только внутри dota::Task (co_await), завершение — игровой тик.
- **Price:** ноль в простое; одно пробуждение GameTick-насоса.
- **Source:** —
- **Since:** —

## `dota::Ticks`

```cpp
inline WaitTicks Ticks(uint32_t n) noexcept { return WaitTicks{n}; }
```

- **What:** подождать N тиков на колесе таймеров.
- **Low-level:** dota::WaitTicks поверх TimerWheel, без опроса.
- **Cost:** ноль в простое; одно пробуждение GameTick-насоса.
- **Thread:** только внутри dota::Task (co_await), завершение — игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** только внутри dota::Task (co_await), завершение — игровой тик.
- **Price:** ноль в простое; одно пробуждение GameTick-насоса.
- **Source:** —
- **Since:** —

## `dota::WaitExpr::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** связать ожидание с получателем (план/домен — по типу значения).
- **Low-level:** построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `dota::WaitExpr::Connect`

```cpp
template <typename Rcvr> requires std::is_copy_constructible_v<Pred> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** связать ожидание с получателем (копируемый предикат).
- **Low-level:** построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `dota::WaitExpr`

```cpp
template <typename Pred> WaitExpr(Pred, const uint32_t *, float) -> WaitExpr<std::decay_t<Pred>>;
```

- **What:** вывод типа предиката WaitExpr (CTAD) для таймаута в секундах.
- **Low-level:** только типы, без вербов.
- **Cost:** ноль (compile time).
- **Thread:** любой (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль (compile time).
- **Source:** —
- **Since:** —

## `dota::WaitExpr`

```cpp
template <typename Pred> WaitExpr(Pred, const uint32_t *, Duration) -> WaitExpr<std::decay_t<Pred>>;
```

- **What:** вывод типа предиката WaitExpr (CTAD) для типизированной длительности.
- **Low-level:** только типы, без вербов.
- **Cost:** ноль (compile time).
- **Thread:** любой (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль (compile time).
- **Source:** —
- **Since:** —

## `dota::Until`

```cpp
template <typename ColTicksFn, typename Pred> WaitExpr<GuardedPredicate<ColTicksFn, Pred>> Until(ColTicksFn col_ticks, ColumnMask mask, Pred pred, float timeout_sec) noexcept( std::is_nothrow_move_constructible_v<ColTicksFn> && std::is_noth
```

- **What:** Until по маске колонок (R-13, фабрика поверх GuardUntilColumns): предикат вычисляется только при смене подписанных колонок col_ticks — реального выхода UpdateColumnTicks. Будит Op каждый тик (см. трейт выше), лишние вычисления давит ColumnPollGuard. Таймаут — по игровым часам.
- **Low-level:** GuardedPredicate + WaitExpr, без вербов кроме предиката.
- **Cost:** пробуждение за тик + предикат только при смене колонок.
- **Thread:** постановка — игровой тик внутри Task.
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task.
- **Price:** пробуждение за тик + предикат только при смене колонок.
- **Source:** —
- **Since:** —

## `dota::Until`

```cpp
template <typename ColTicksFn, typename Pred> WaitExpr<GuardedPredicate<ColTicksFn, Pred>> Until(ColTicksFn col_ticks, ColumnMask mask, Pred pred, Duration timeout) noexcept( std::is_nothrow_move_constructible_v<ColTicksFn> && std::is_nothr
```

- **What:** то же с типизированной длительностью.
- **Low-level:** GuardedPredicate + WaitExpr, без вербов кроме предиката.
- **Cost:** пробуждение за тик + предикат только при смене колонок.
- **Thread:** постановка — игровой тик внутри Task.
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task.
- **Price:** пробуждение за тик + предикат только при смене колонок.
- **Source:** —
- **Since:** —

## `dota::NextEvent::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** связать ожидание с получателем (план/домен — по типу значения).
- **Low-level:** построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `dota::NextEvent::Connect`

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

## `dota::WaitAck::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** связать ожидание с получателем (план/домен — по типу значения).
- **Low-level:** построение Op, без вербов.
- **Cost:** ноль (постановка — в Start).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль (постановка — в Start).
- **Source:** —
- **Since:** —

## `dota::WaitAck::Connect`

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

## `dota::Script::EnsureRunning`

```cpp
void EnsureRunning(Task<void> &&t) noexcept {
```

- **What:** запустить, если не идёт (идущую не трогает).
- **Low-level:** Adopt при простое, без вербов.
- **Cost:** O(1) + шаг корутины.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1) + шаг корутины.
- **Source:** —
- **Since:** —

## `dota::Script::Restart`

```cpp
void Restart(Task<void> &&t) noexcept {
```

- **What:** перезапустить с новой корутиной (старая гаснет с Superseded).
- **Low-level:** Cancel + Adopt, без вербов.
- **Cost:** O(1) + шаг корутины.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1) + шаг корутины.
- **Source:** —
- **Since:** —

## `dota::Script::Stop`

```cpp
void Stop(CancelReason r = CancelReason::User) noexcept {
```

- **What:** остановить с причиной из R-14 (Defer в корутине выполняется).
- **Low-level:** RequestStop + destroy кадра (деструкторы локалов), без вербов.
- **Cost:** O(1).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::Script::Pause`

```cpp
void Pause() noexcept { paused_ = true; }
```

- **What:** приостановить без потери состояния (видно в инспекторе).
- **Low-level:** флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Script::Resume`

```cpp
void Resume() noexcept { paused_ = false; }
```

- **What:** снять приостановку.
- **Low-level:** флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Script::IsPaused`

```cpp
bool IsPaused() const noexcept { return paused_; }
```

- **What:** приостановлена ли задача.
- **Low-level:** чтение флага, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Script::IsRunning`

```cpp
bool IsRunning() const noexcept { return task_.IsRunning(); }
```

- **What:** идёт ли корутина.
- **Low-level:** Task::IsRunning, без вербов.
- **Cost:** O(1).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::Script::Reason`

```cpp
CancelReason Reason() const noexcept { return cancel_.Reason(); }
```

- **What:** причина последнего Stop (User, если Stop не вызывался).
- **Low-level:** чтение причины источника, без вербов.
- **Cost:** O(1).
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::Script::Token`

```cpp
CancelToken Token() const noexcept { return cancel_.Token(); }
```

- **What:** токен отмены задачи для CancelPoint.
- **Low-level:** два указателя, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Script::Tick`

```cpp
void Tick() noexcept {
```

- **What:** шаг хоста: двигает корутину, если не на паузе; конец — освободить.
- **Low-level:** Task::Step/Cancel, без вербов.
- **Cost:** O(1) + шаг корутины.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) + шаг корутины.
- **Source:** —
- **Since:** —

## `dota::Script::Adopt`

```cpp
void Adopt(Task<void> &&t) noexcept {
```

- **What:** принять кадр: сбросить отмену, привязать токен с причиной, шагнуть один раз. Подвешенная задача несёт причину источника в кадре (TaskCancelReason) и в токене (CancelPoint) — R-14.
- **Low-level:** Reset + SetStopToken/SetStopReason + Step, без вербов.
- **Cost:** O(1) + шаг корутины.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1) + шаг корутины.
- **Source:** —
- **Since:** —

## `dota::UnitScripts::Find`

```cpp
Script *Find(Handle key) noexcept {
```

- **What:** найти задачу юнита (null — нет).
- **Low-level:** линейный поиск по ≤N ключам, без вербов.
- **Cost:** O(N), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(N), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::UnitScripts::EnsureRunning`

```cpp
bool EnsureRunning(Handle key, Task<void> &&t) noexcept {
```

- **What:** запустить задачу юнита (идущую не трогает); переполнение — отказ.
- **Low-level:** Find или свободный слот + EnsureRunning, без вербов.
- **Cost:** O(N) + шаг корутины.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N) + шаг корутины.
- **Source:** —
- **Since:** —

## `dota::UnitScripts::StopUnit`

```cpp
void StopUnit(Handle key, CancelReason r = CancelReason::User) noexcept {
```

- **What:** остановить задачу юнита с причиной.
- **Low-level:** Script::Stop, без вербов.
- **Cost:** O(N).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N).
- **Source:** —
- **Since:** —

## `dota::UnitScripts::StopAll`

```cpp
void StopAll(CancelReason r) noexcept {
```

- **What:** остановить все экземпляры с причиной (выгрузка, конец матча).
- **Low-level:** Script::Stop по всем занятым слотам, без вербов.
- **Cost:** O(N).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N).
- **Source:** —
- **Since:** —

## `dota::UnitScripts::Stop`

```cpp
void Stop(CancelReason r) noexcept { StopAll(r); }
```

- **What:** то же для StopFields (единое имя поля-останова).
- **Low-level:** StopAll, без вербов.
- **Cost:** O(N).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(N).
- **Source:** —
- **Since:** —

## `dota::UnitScripts::Sweep`

```cpp
void Sweep() noexcept {
```

- **What:** погасить экземпляры исчезнувших сущностей (EntityGone).
- **Low-level:** верб Entity_IsAlive по занятым слотам, без аллокаций.
- **Cost:** один верб за занятый слот.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб за занятый слот.
- **Source:** —
- **Since:** —

## `dota::UnitScripts::Tick`

```cpp
void Tick() noexcept {
```

- **What:** шаг хоста: двигает все идущие экземпляры.
- **Low-level:** Script::Tick по занятым слотам, без вербов.
- **Cost:** O(N) + шаги корутин.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(N) + шаги корутин.
- **Source:** —
- **Since:** —

## `dota::UnitScripts::ActiveCount`

```cpp
size_t ActiveCount() const noexcept {
```

- **What:** число занятых слотов.
- **Low-level:** подсчёт валидных ключей, без вербов.
- **Cost:** O(N).
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(N).
- **Source:** —
- **Since:** —

## `dota::Every::Tick`

```cpp
template <typename P> void Tick(P *self) {
```

- **What:** шаг хоста: отсчёт тиков, вызов метода по сроку.
- **Low-level:** вызов (self->*Method)(), без вербов.
- **Cost:** O(1) в простое.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) в простое.
- **Source:** —
- **Since:** —

## `dota::Every::Stop`

```cpp
void Stop(CancelReason r) noexcept {
```

- **What:** остановить с причиной (пауза + запись причины).
- **Low-level:** флаг и поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Every::Resume`

```cpp
void Resume() noexcept { paused_ = false; }
```

- **What:** снять паузу/остановку.
- **Low-level:** флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Every::IsPaused`

```cpp
bool IsPaused() const noexcept { return paused_; }
```

- **What:** на паузе ли таймер.
- **Low-level:** чтение флага, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Every::Reason`

```cpp
CancelReason Reason() const noexcept { return stop_reason_; }
```

- **What:** причина последнего Stop.
- **Low-level:** чтение поля, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Watch::Tick`

```cpp
template <typename P> void Tick(P *self) {
```

- **What:** шаг хоста: фронт условия, однократный вызов действия.
- **Low-level:** (self->*Cond)() + (self->*Act)() на фронте, без вербов.
- **Cost:** O(1) + условие; действие — только на фронте.
- **Thread:** игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик.
- **Price:** O(1) + условие; действие — только на фронте.
- **Source:** —
- **Since:** —

## `dota::Watch::Stop`

```cpp
void Stop(CancelReason r) noexcept {
```

- **What:** остановить с причиной (пауза + запись причины): StopFields из OnUnload гасит сторож, TickFields больше не зовёт действие.
- **Low-level:** флаг и поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой (выгрузка).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Watch::Pause`

```cpp
void Pause() noexcept { paused_ = true; }
```

- **What:** приостановить сторож без потери фронта.
- **Low-level:** флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Watch::Resume`

```cpp
void Resume() noexcept { paused_ = false; }
```

- **What:** снять приостановку/остановку.
- **Low-level:** флаг, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Watch::IsPaused`

```cpp
bool IsPaused() const noexcept { return paused_; }
```

- **What:** на паузе ли сторож.
- **Low-level:** чтение флага, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::Watch::Reason`

```cpp
CancelReason Reason() const noexcept { return stop_reason_; }
```

- **What:** причина последнего Stop.
- **Low-level:** чтение поля, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::HookSub::Track`

```cpp
void Track(uint64_t sub) noexcept {
```

- **What:** взять владение подпиской (предыдущая, если была, отписывается).
- **Low-level:** верб Hook_Unsubscribe + запись id, без аллокаций.
- **Cost:** один верб.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб.
- **Source:** —
- **Since:** —

## `dota::HookSub::Reset`

```cpp
void Reset() noexcept {
```

- **What:** отписать и забыть id (идемпотентно; без API просто забывает).
- **Low-level:** верб Hook_Unsubscribe, без аллокаций.
- **Cost:** один верб.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб.
- **Source:** —
- **Since:** —

## `dota::HookSub::Stop`

```cpp
void Stop(CancelReason) noexcept { Reset(); }
```

- **What:** остановить для StopFields (отписка; причине негде храниться — подписке нечего гасить, только отписаться).
- **Low-level:** Reset, без аллокаций.
- **Cost:** один верб.
- **Thread:** игровой (выгрузка).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб.
- **Source:** —
- **Since:** —

## `dota::HookSub::Id`

```cpp
uint64_t Id() const noexcept { return id; }
```

- **What:** текущий id подписки (0 — нет).
- **Low-level:** чтение поля, без вербов.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::TickFields`

```cpp
template <typename P> void TickFields(P &plugin) {
```

- **What:** шаг хоста по владеющим полям: Tick()/Tick(&plugin) у каждого поля, у которого он есть (Script, UnitScripts, Every, Watch); остальное — пропуск (HookSub шага не имеет — только Stop в StopFields).
- **Low-level:** fn::reflect::Tie + std::apply (имена полей не вычисляются), без вербов.
- **Cost:** O(число полей) + шаги.
- **Thread:** игровой тик. Плагин обязан быть агрегатом без баз (условие fn::reflect), иначе [SAM192-E02] с подсказкой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик. Плагин обязан быть агрегатом без баз (условие fn::reflect), иначе [SAM192-E02] с подсказкой.
- **Price:** O(число полей) + шаги.
- **Source:** —
- **Since:** —

## `dota::StopFields`

```cpp
template <typename P> void StopFields(P &plugin, CancelReason r = CancelReason::Unload) {
```

- **What:** останов хоста по владеющим полям: Stop(reason) у каждого поля, у которого он есть (Script, UnitScripts, Every, Watch, HookSub — отписка); вызывается из OnUnload.
- **Low-level:** fn::reflect::Tie + std::apply (имена полей не вычисляются), без вербов.
- **Cost:** O(число полей).
- **Thread:** игровой (выгрузка).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(число полей).
- **Source:** —
- **Since:** —

## `dota::PerTick::BeginTick`

```cpp
void BeginTick() noexcept { value = T{}; }
```

- **What:** сброс в начале тика (вызывает хост).
- **Low-level:** присваивание T{}, без вербов.
- **Cost:** O(sizeof T).
- **Thread:** игровой (начало тика).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой (начало тика).
- **Price:** O(sizeof T).
- **Source:** —
- **Since:** —

## `dota::PerTick::Get`

```cpp
T &Get() noexcept { return value; }
```

- **What:** доступ к значению тика.
- **Low-level:** ссылка на поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::PerTick::Get`

```cpp
const T &Get() const noexcept { return value; }
```

- **What:** доступ к значению тика (константный).
- **Low-level:** ссылка на поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::PerMatch::BeginMatch`

```cpp
void BeginMatch() noexcept { value = T{}; }
```

- **What:** сброс в начале матча (вызывает хост).
- **Low-level:** присваивание T{}, без вербов.
- **Cost:** O(sizeof T).
- **Thread:** игровой (начало матча).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(sizeof T).
- **Source:** —
- **Since:** —

## `dota::PerMatch::Get`

```cpp
T &Get() noexcept { return value; }
```

- **What:** доступ к значению матча.
- **Low-level:** ссылка на поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::PerMatch::Get`

```cpp
const T &Get() const noexcept { return value; }
```

- **What:** доступ к значению матча (константный).
- **Low-level:** ссылка на поле, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::PerUnit::Find`

```cpp
T *Find(Handle key) noexcept {
```

- **What:** значение юнита (null — нет записи).
- **Low-level:** линейный поиск по ≤Cap ключам, без вербов.
- **Cost:** O(Cap), без аллокаций.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(Cap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::PerUnit::Ensure`

```cpp
T *Ensure(Handle key) {
```

- **What:** значение юнита или запись по умолчанию (null при переполнении).
- **Low-level:** Find или свободный слот, без вербов.
- **Cost:** O(Cap), без аллокаций.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(Cap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::PerUnit::Remove`

```cpp
void Remove(Handle key) noexcept {
```

- **What:** убрать запись юнита.
- **Low-level:** инвалидация ключа, без вербов.
- **Cost:** O(Cap).
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap).
- **Source:** —
- **Since:** —

## `dota::PerUnit::Sweep`

```cpp
void Sweep() noexcept {
```

- **What:** убрать записи исчезнувших сущностей.
- **Low-level:** верб Entity_IsAlive по занятым слотам, без аллокаций.
- **Cost:** один верб за занятый слот.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб за занятый слот.
- **Source:** —
- **Since:** —

## `dota::PerUnit::Clear`

```cpp
void Clear() noexcept {
```

- **What:** убрать всё.
- **Low-level:** инвалидация всех ключей, без вербов.
- **Cost:** O(Cap).
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap).
- **Source:** —
- **Since:** —

## `dota::PerUnit::Size`

```cpp
size_t Size() const noexcept {
```

- **What:** число занятых слотов.
- **Low-level:** подсчёт валидных ключей, без вербов.
- **Cost:** O(Cap).
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).