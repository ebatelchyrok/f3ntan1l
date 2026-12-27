# API: `sdk/include/dota/middleware.hpp`

## `dota::middle::EventCtx::Drop`

```cpp
void Drop(const char *why) noexcept {
```

- **What:** снять событие с цепочки со статической причиной (фильтр/debounce).
- **Low-level:** два флага, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::EventCtx::Alive`

```cpp
bool Alive() const noexcept { return !dropped; }
```

- **What:** живо ли событие (не снято фильтром, debounce или склейкой).
- **Low-level:** чтение флага, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::EventCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** отказ цепочки по правам (M-12/M-13): звено без прав останавливает событие до вызова — та же форма, что OrderCtx::Fail (Denied, Stop). Код отказа — для ордеров, здесь только причина в note через Drop.
- **Low-level:** два флага, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::DebounceWindow::SeenOrAdd`

```cpp
bool SeenOrAdd(uint64_t key, uint64_t tick, uint64_t window_ticks) noexcept {
```

- **What:** проверить ключ и запомнить (true — уже был в окне, дропнуть).
- **Low-level:** линейный скан кольца, без вербов хоста.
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

- **What:** сбросить окно (граница матча/записи).
- **Low-level:** счётчик, без вербов хоста.
- **Cost:** O(1).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::middle::DebounceWindow::Size`

```cpp
uint32_t Size() const noexcept { return n_; }
```

- **What:** число запомненных ключей.
- **Low-level:** поле, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::middle::uint64_t`

```cpp
template <typename E, uint64_t (*KeyOf)(const E &), auto *Win, uint64_t WindowTicks> order_pipe::LinkFlow DebounceLink(EventCtx<E> &c, order_pipe::Next<EventCtx<E>> n) noexcept {
```

- **What:** звено-debounce M-10 на общей форме B3-4: ключ события уже был в окне — снять (Stop), иначе запомнить и дальше по цепочке. Окно держит вызывающий (звенья без захватов): Win — указатель на окно вызывающего с внешним связыванием (глобальный объект), WindowTicks — ширина окна в тиках.
- **Low-level:** KeyOf + SeenOrAdd + Next, без вербов хоста.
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

- **What:** склейка M-10: свернуть все живые события тика первого живого в первое через merge(acc, next), остальные пометить "coalesced", массив уплотнить на месте, вернуть число живых. Пример: десять ev::Damage одного тика в одно событие с суммой урона (M-10: подписчики не меняются). Это пакетная стадия, а не звено: работает над срезом тика целиком между прогонами цепочки, поэтому звеньевой обёртки на форме B3-4 у неё нет (звено видит один контекст, а не массив). Поединичный debounce — DebounceLink выше.
- **Low-level:** два прохода, без вербов хоста.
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

- **What:** человекочитаемый текст исхода перехвата (статическая строка).
- **Low-level:** чистый switch, без вербов хоста.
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

- **What:** человекочитаемый текст исхода проверки прав (статическая строка).
- **Low-level:** чистый switch, без вербов хоста.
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

- **What:** проверка прав перехватчика M-11: есть kCapIntercept — Ok, иначе NeedCapIntercept (типизированный отказ для QA и журнала).
- **Low-level:** проверка бита, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::DispatchVerb`

```cpp
template <typename Args, typename Ret, typename Orig> Ret DispatchVerb(VerbCall<Args, Ret> &c, InterceptError auth, Orig &&orig, const Ret &blocked) noexcept(noexcept(orig(*c.args))) {
```

- **What:** применить исход pre-перехвата M-11: Ignore/Changed — вызвать оригинал (Changed — с уже пропатченными pre аргументами); Replace — вернуть replacement без вызова (нет replacement — вернуть blocked); Block — вернуть blocked без вызова. Без прав (auth != Ok) — всегда оригинал: fail-closed, доступен только Observe.
- **Low-level:** switch + вызов оригинала, без вербов хоста сверх оригинала.
- **Cost:** ноль сверх оригинала.
- **Thread:** поток глагола (как у оригинала).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль сверх оригинала.
- **Source:** —
- **Since:** —

## `dota::middle::RunIntercepted`

```cpp
template <typename Args, typename Ret, typename Pre, typename Orig, typename Post> Ret RunIntercepted(VerbCall<Args, Ret> &c, InterceptError auth, const Ret &blocked, Pre &&pre, Orig &&orig, Post &&post) noexcept(noexcept(pre(c)) && noexcep
```

- **What:** связка pre/post по образцу DHooks M-11: pre решает (ставит verdict, правит аргументы), DispatchVerb исполняет решение, post наблюдает пару (вызов, результат). Все три вызываемых — noexcept (в SDK нет исключений).
- **Low-level:** снимок Args + три вызова подряд, без вербов хоста сверх orig.
- **Cost:** ноль сверх pre/orig/post + одна копия Args на denied-пути.
- **Thread:** поток глагола (как у оригинала).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль сверх pre/orig/post + одна копия Args на denied-пути.
- **Source:** —
- **Since:** —

## `dota::middle::SvcCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** отказ цепочки по правам (M-12/M-13): звено без прав останавливает вызов до попытки — та же форма, что OrderCtx::Fail (Denied, Stop). Код отказа — для ордеров, здесь только причина в note и итог ok=false.
- **Low-level:** флаг + указатель, без вербов хоста.
- **Cost:** ноль.
- **Thread:** вызывающий поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::SvcGuardLink`

```cpp
inline order_pipe::LinkFlow SvcGuardLink(SvcCtx &c, order_pipe::Next<SvcCtx> n) noexcept {
```

- **What:** звено M-14: отказ разомкнутого breaker без вызова, иначе попытки с backoff в бюджете timeout (вся учётность внутри GuardedCall).
- **Low-level:** GuardedCall поверх проб вызывающего, без своих вербов.
- **Cost:** ноль попыток при разомкнутом breaker, иначе <= max_attempts.
- **Thread:** вызывающий поток (попытки синхронны).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль попыток при разомкнутом breaker, иначе <= max_attempts.
- **Source:** —
- **Since:** —

## `dota::middle::CfgCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** отказ цепочки по правам (M-12/M-13): звено без прав останавливает чтение до вызова — та же форма, что OrderCtx::Fail (Denied, Stop). Код отказа — для ордеров, здесь только причина в note.
- **Low-level:** указатель, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::CfgLink`

```cpp
inline order_pipe::LinkFlow CfgLink(CfgCtx &c, order_pipe::Next<CfgCtx> n) noexcept {
```

- **What:** звено M-16: версия старее текущей — пометить миграцией (данные переносит вызывающий по RenamedFrom-таблице, звено лишь фиксирует факт и двигает версию); значение вне [lo, hi] — клампнуть. Действие пишется в audit вызывающего (кольцо — у вызывающего, звено состояния не держит).
- **Low-level:** сравнения + запись, без вербов хоста.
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

- **What:** пометить нажатие потреблённым (дальше — только чтение).
- **Low-level:** флаги, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::InputCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** отказ цепочки по правам (M-12/M-13): звено без прав останавливает нажатие до вызова — та же форма, что OrderCtx::Fail (Denied, Stop). Код отказа — для ордеров, здесь только причина в note.
- **Low-level:** указатель, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::InputConsumeLink`

```cpp
template <uint32_t Vk, uint32_t Owner> order_pipe::LinkFlow InputConsumeLink(InputCtx &c, order_pipe::Next<InputCtx> n) noexcept {
```

- **What:** звено M-17: своё нажатие свободно — потребить (первый в цепочке побеждает, порядок — ResolveOrder при загрузке); чужое/занятое — пропустить нетронутым (конфликт виден в consumed/owner для настройки).
- **Low-level:** сравнение кода + флаг, без вербов хоста.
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

- **What:** отказ цепочки по правам (M-12/M-13): звено без прав снимает кадр до вызова — та же форма, что OrderCtx::Fail (Denied, Stop). Код отказа — для ордеров, здесь скрытие + причина в note.
- **Low-level:** флаг + указатель, без вербов хоста.
- **Cost:** ноль.
- **Thread:** отрисовка.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::middle::DrawPolicyLink`

```cpp
template <uint8_t HiddenLayer> order_pipe::LinkFlow DrawPolicyLink(DrawCtx &c, order_pipe::Next<DrawCtx> n) noexcept {
```

- **What:** звено M-15: скрытый слой в режиме стримера или нулевая прозрачность — снять (Stop), иначе дальше. Плагин рисует как обычно, решение — здесь.
- **Low-level:** два сравнения, без вербов хоста.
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

- **What:** записать прошедший конвейер ордер (M-20: в журнал, не в игру).
- **Low-level:** копия ключа + Push в кольцо, без вербов хоста.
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

- **What:** число записей в журнале.
- **Low-level:** счётчик кольца, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ObserveJournal::At`

```cpp
const ObserveEntry &At(size_t i) const { return entries_[i]; }
```

- **What:** запись по индексу (0 — старейшая).
- **Low-level:** индекс кольца, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::middle::RunObserved`

```cpp
template <size_t JournalCap, size_t DedupCap> order_pipe::LinkFlow RunObserved(order_pipe::OrderCtx &ctx, order_pipe::PipeRunner<order_pipe::OrderCtx> &links, const order_pipe::PipeAuth &auth, const order_pipe::NormProbes &probes, order_pip
```

- **What:** прогон M-20: полный RunOrderPipeline (все стадии, звенья, права, свежесть, дедуп), затем — только при успехе — запись в журнал и подавление
- **Low-level:** RunOrderPipeline + Push + флаг тикета, без вербов хоста.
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

- **What:** построить реестр из резолвленного порядка M-18 (порядок вызова — порядок цепочки). Вызывать один раз при загрузке; повторный вызов перестраивает (для перезагрузки): счётчики, окна и журнал причин сбрасываются. Больше MaxLinks или nullptr внутри — false fail-closed (не тихий срез), причём проверка идёт до записи: отказ не трогает построенный реестр.
- **Low-level:** копия среза, без вербов хоста.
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

- **What:** учесть время звена (меряет вызывающий вокруг Next::Invoke).
- **Low-level:** сложение, без вербов хоста.
- **Cost:** O(1).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::NoteFlow`

```cpp
void NoteFlow(uint32_t idx, order_pipe::LinkFlow flow, const char *why, uint64_t tick) noexcept {
```

- **What:** учесть исход звена и записать причину в журнал M-21 (Stop/Replace с tick попадают и в оконные счётчики). Неверный индекс — игнор fail-closed (реестр не врёт про чужие звенья).
- **Low-level:** счётчики + Push в кольцо, без вербов хоста.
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

- **What:** число звеньев в реестре (порядок — At(0..Size)).
- **Low-level:** поле, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::At`

```cpp
const ChainLinkStat &At(uint32_t i) const noexcept {
```

- **What:** срез звена по позиции в порядке запуска.
- **Low-level:** индекс массива, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::StopsInWindow`

```cpp
uint32_t StopsInWindow(uint64_t now_tick, uint64_t window_ticks) const noexcept {
```

- **What:** число Stop за окно [now - window, now] тиков (инспектор M-21).
- **Low-level:** скан слотов окна, без вербов хоста.
- **Cost:** O(TickWin).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(TickWin).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::ReplacesInWindow`

```cpp
uint32_t ReplacesInWindow(uint64_t now_tick, uint64_t window_ticks) const noexcept {
```

- **What:** число Replace за окно [now - window, now] тиков (инспектор M-21).
- **Low-level:** скан слотов окна, без вербов хоста.
- **Cost:** O(TickWin).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(TickWin).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::ReasonCount`

```cpp
size_t ReasonCount() const noexcept { return reasons_.Size(); }
```

- **What:** число записей в журнале причин.
- **Low-level:** счётчик кольца, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::middle::ChainRegistry::ReasonAt`

```cpp
const ChainReason &ReasonAt(size_t i) const { return reasons_[i]; }
```

- **What:** запись журнала причин по индексу (0 — старейшая).
- **Low-level:** индекс кольца, без вербов хоста.
- **Cost:** O(1).
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).