# API: `sdk/include/dota/middleware.hpp`

## `dota::middle::EventCtx::Drop`

```cpp
void Drop(const char *why) noexcept {
```

- **What:** What: снять событие с цепочки со статической причиной (фильтр/debounce).
- **Low-level:** Low-level: два флага, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::EventCtx::Alive`

```cpp
bool Alive() const noexcept { return !dropped; }
```

- **What:** What: живо ли событие (не снято фильтром, debounce или склейкой).
- **Low-level:** Low-level: чтение флага, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::EventCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** What: отказ цепочки по правам (M-12/M-13): звено без прав останавливает
- **Low-level:** Low-level: два флага, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::DebounceWindow::SeenOrAdd`

```cpp
bool SeenOrAdd(uint64_t key, uint64_t tick, uint64_t window_ticks) noexcept {
```

- **What:** What: проверить ключ и запомнить (true — уже был в окне, дропнуть).
- **Low-level:** Low-level: линейный скан кольца, без вербов хоста.
- **Cost:** O(Cap), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(Cap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::DebounceWindow::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: сбросить окно (граница матча/записи).
- **Low-level:** Low-level: счётчик, без вербов хоста.
- **Cost:** O(1).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::middle::DebounceWindow::Size`

```cpp
uint32_t Size() const noexcept { return n_; }
```

- **What:** What: число запомненных ключей.
- **Low-level:** Low-level: поле, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::middle::uint64_t`

```cpp
template <typename E, uint64_t (*KeyOf)(const E &), auto *Win, uint64_t WindowTicks> order_pipe::LinkFlow DebounceLink(EventCtx<E> &c, order_pipe::Next<EventCtx<E>> n) noexcept {
```

- **What:** What: звено-debounce M-10 на общей форме B3-4: ключ события уже был в окне —
- **Low-level:** Low-level: KeyOf + SeenOrAdd + Next, без вербов хоста.
- **Cost:** O(окно) + KeyOf, без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(окно) + KeyOf, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::CoalesceEvents`

```cpp
template <typename E, typename Merge> uint32_t CoalesceEvents(EventCtx<E> *evts, uint32_t n, Merge &&merge) noexcept( noexcept(std::declval<Merge &>()(std::declval<E &>(), std::declval<const E &>()))) {
```

- **What:** What: склейка M-10: свернуть все живые события тика первого живого в
- **Low-level:** Low-level: два прохода, без вербов хоста.
- **Cost:** O(n) + merge на каждое склеенное, без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(n) + merge на каждое склеенное, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::Describe`

```cpp
constexpr const char *Describe(InterceptVerdict v) noexcept {
```

- **What:** What: человекочитаемый текст исхода перехвата (статическая строка).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** ноль, без блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль, без блокировок.
- **Source:** —
- **Since:** —

## `dota::middle::Describe`

```cpp
constexpr const char *Describe(InterceptError e) noexcept {
```

- **What:** What: человекочитаемый текст исхода проверки прав (статическая строка).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** ноль, без блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль, без блокировок.
- **Source:** —
- **Since:** —

## `dota::middle::CheckInterceptAuth`

```cpp
inline InterceptError CheckInterceptAuth(const InterceptAuth &a) noexcept {
```

- **What:** What: проверка прав перехватчика M-11: есть kCapIntercept — Ok, иначе
- **Low-level:** Low-level: проверка бита, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::DispatchVerb`

```cpp
template <typename Args, typename Ret, typename Orig> Ret DispatchVerb(VerbCall<Args, Ret> &c, InterceptError auth, Orig &&orig, const Ret &blocked) noexcept(noexcept(orig(*c.args))) {
```

- **What:** What: применить исход pre-перехвата M-11: Ignore/Changed — вызвать оригинал
- **Low-level:** Low-level: switch + вызов оригинала, без вербов хоста сверх оригинала.
- **Cost:** ноль сверх оригинала.
- **Thread:** поток глагола (как у оригинала).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль сверх оригинала.
- **Source:** —
- **Since:** —

## `dota::middle::RunIntercepted`

```cpp
template <typename Args, typename Ret, typename Pre, typename Orig, typename Post> Ret RunIntercepted(VerbCall<Args, Ret> &c, InterceptError auth, const Ret &blocked, Pre &&pre, Orig &&orig, Post &&post) noexcept(noexcept(pre(c)) && noexcep
```

- **What:** What: связка pre/post по образцу DHooks M-11: pre решает (ставит verdict,
- **Low-level:** Low-level: снимок Args + три вызова подряд, без вербов хоста сверх orig.
- **Cost:** ноль сверх pre/orig/post + одна копия Args на denied-пути.
- **Thread:** поток глагола (как у оригинала).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль сверх pre/orig/post + одна копия Args на denied-пути.
- **Source:** —
- **Since:** —

## `dota::middle::SvcCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** What: отказ цепочки по правам (M-12/M-13): звено без прав останавливает
- **Low-level:** Low-level: флаг + указатель, без вербов хоста.
- **Cost:** ноль.
- **Thread:** вызывающий поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::SvcGuardLink`

```cpp
inline order_pipe::LinkFlow SvcGuardLink(SvcCtx &c, order_pipe::Next<SvcCtx> n) noexcept {
```

- **What:** What: звено M-14: отказ разомкнутого breaker без вызова, иначе попытки с
- **Low-level:** Low-level: GuardedCall поверх проб вызывающего, без своих вербов.
- **Cost:** ноль попыток при разомкнутом breaker, иначе <= max_attempts.
- **Thread:** вызывающий поток (попытки синхронны).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль попыток при разомкнутом breaker, иначе <= max_attempts.
- **Source:** —
- **Since:** —

## `dota::middle::CfgCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** What: отказ цепочки по правам (M-12/M-13): звено без прав останавливает
- **Low-level:** Low-level: указатель, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::CfgLink`

```cpp
inline order_pipe::LinkFlow CfgLink(CfgCtx &c, order_pipe::Next<CfgCtx> n) noexcept {
```

- **What:** What: звено M-16: версия старее текущей — пометить миграцией (данные
- **Low-level:** Low-level: сравнения + запись, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::InputCtx::Consume`

```cpp
void Consume(uint32_t by, const char *why) noexcept {
```

- **What:** What: пометить нажатие потреблённым (дальше — только чтение).
- **Low-level:** Low-level: флаги, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::InputCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** What: отказ цепочки по правам (M-12/M-13): звено без прав останавливает
- **Low-level:** Low-level: указатель, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::InputConsumeLink`

```cpp
template <uint32_t Vk, uint32_t Owner> order_pipe::LinkFlow InputConsumeLink(InputCtx &c, order_pipe::Next<InputCtx> n) noexcept {
```

- **What:** What: звено M-17: своё нажатие свободно — потребить (первый в цепочке
- **Low-level:** Low-level: сравнение кода + флаг, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::DrawCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** What: отказ цепочки по правам (M-12/M-13): звено без прав снимает кадр
- **Low-level:** Low-level: флаг + указатель, без вербов хоста.
- **Cost:** ноль.
- **Thread:** отрисовка.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::middle::DrawPolicyLink`

```cpp
template <uint8_t HiddenLayer> order_pipe::LinkFlow DrawPolicyLink(DrawCtx &c, order_pipe::Next<DrawCtx> n) noexcept {
```

- **What:** What: звено M-15: скрытый слой в режиме стримера или нулевая прозрачность —
- **Low-level:** Low-level: два сравнения, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** отрисовка.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::ObserveJournal::PushObserved`

```cpp
void PushObserved(const order_pipe::OrderCtx &c) noexcept {
```

- **What:** What: записать прошедший конвейер ордер (M-20: в журнал, не в игру).
- **Low-level:** Low-level: копия ключа + Push в кольцо, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::ObserveJournal::Size`

```cpp
size_t Size() const noexcept { return entries_.Size(); }
```

- **What:** What: число записей в журнале.
- **Low-level:** Low-level: счётчик кольца, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ObserveJournal::At`

```cpp
const ObserveEntry &At(size_t i) const { return entries_[i]; }
```

- **What:** What: запись по индексу (0 — старейшая).
- **Low-level:** Low-level: индекс кольца, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::middle::RunObserved`

```cpp
template <size_t JournalCap, size_t DedupCap> order_pipe::LinkFlow RunObserved(order_pipe::OrderCtx &ctx, order_pipe::PipeRunner<order_pipe::OrderCtx> &links, const order_pipe::PipeAuth &auth, const order_pipe::NormProbes &probes, order_pip
```

- **What:** What: прогон M-20: полный RunOrderPipeline (все стадии, звенья, права,
- **Low-level:** Low-level: RunOrderPipeline + Push + флаг тикета, без вербов хоста.
- **Cost:** O(конвейер) + O(1), без аллокаций.
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — O(конвейер) + O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::Register`

```cpp
bool Register(const order_pipe::LinkDecl<order_pipe::OrderCtx> *const *chain, uint32_t n) noexcept {
```

- **What:** What: построить реестр из резолвленного порядка M-18 (порядок вызова —
- **Low-level:** Low-level: копия среза, без вербов хоста.
- **Cost:** O(n), без аллокаций.
- **Thread:** загрузка плагина.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::NoteTime`

```cpp
void NoteTime(uint32_t idx, uint64_t ns) noexcept {
```

- **What:** What: учесть время звена (меряет вызывающий вокруг Next::Invoke).
- **Low-level:** Low-level: сложение, без вербов хоста.
- **Cost:** O(1).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::NoteFlow`

```cpp
void NoteFlow(uint32_t idx, order_pipe::LinkFlow flow, const char *why, uint64_t tick) noexcept {
```

- **What:** What: учесть исход звена и записать причину в журнал M-21 (Stop/Replace
- **Low-level:** Low-level: счётчики + Push в кольцо, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::Size`

```cpp
uint32_t Size() const noexcept { return n_; }
```

- **What:** What: число звеньев в реестре (порядок — At(0..Size)).
- **Low-level:** Low-level: поле, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::At`

```cpp
const ChainLinkStat &At(uint32_t i) const noexcept {
```

- **What:** What: срез звена по позиции в порядке запуска.
- **Low-level:** Low-level: индекс массива, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::StopsInWindow`

```cpp
uint32_t StopsInWindow(uint64_t now_tick, uint64_t window_ticks) const noexcept {
```

- **What:** What: число Stop за окно [now - window, now] тиков (инспектор M-21).
- **Low-level:** Low-level: скан слотов окна, без вербов хоста.
- **Cost:** O(TickWin).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(TickWin).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::ReplacesInWindow`

```cpp
uint32_t ReplacesInWindow(uint64_t now_tick, uint64_t window_ticks) const noexcept {
```

- **What:** What: число Replace за окно [now - window, now] тиков (инспектор M-21).
- **Low-level:** Low-level: скан слотов окна, без вербов хоста.
- **Cost:** O(TickWin).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(TickWin).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::ReasonCount`

```cpp
size_t ReasonCount() const noexcept { return reasons_.Size(); }
```

- **What:** What: число записей в журнале причин.
- **Low-level:** Low-level: счётчик кольца, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::ReasonAt`

```cpp
const ChainReason &ReasonAt(size_t i) const { return reasons_[i]; }
```

- **What:** What: запись журнала причин по индексу (0 — старейшая).
- **Low-level:** Low-level: индекс кольца, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).