# API: `sdk/include/dota/order_pipeline.hpp`

## `dota::order_pipe::TierOf`

```cpp
constexpr OrderTier TierOf(Enum::OrderPriority p) noexcept {
```

- **What:** What: арбитражный тир приоритета ордера (M-05).
- **Low-level:** Low-level: чистый switch по OrderPriority, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(OrderTier t) noexcept {
```

- **What:** What: человекочитаемый текст тира (статическая строка, никогда null).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::SlotOf`

```cpp
constexpr OrderSlot SlotOf(Enum::UnitOrder o) noexcept {
```

- **What:** What: слот арбитража по виду ордера (движение/атака/каст/предмет/прочее).
- **Low-level:** Low-level: чистый switch по UnitOrder, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(OrderSlot s) noexcept {
```

- **What:** What: человекочитаемый текст слота (статическая строка, никогда null).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(PipeStage s) noexcept {
```

- **What:** What: человекочитаемый текст стадии (статическая строка, никогда null).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(OrderLife l) noexcept {
```

- **What:** What: человекочитаемый текст состояния жизни (статическая строка).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::ChainFromEvent`

```cpp
constexpr OrderChain ChainFromEvent(uint64_t event_id) noexcept {
```

- **What:** What: построить цепочку id от id события рекордера.
- **Low-level:** Low-level: FNV-микширование константных солей, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::NextChainId`

```cpp
constexpr uint64_t NextChainId(uint64_t base, uint64_t salt) noexcept {
```

- **What:** What: вывести дочерний id из базового (ветвление цепочки на повторе).
- **Low-level:** Low-level: FNV-микширование, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::LinkAllowed`

```cpp
inline bool LinkAllowed(uint64_t caps, LinkScope scope, LinkOp op, bool own, bool user_order, bool is_host) noexcept {
```

- **What:** What: разрешена ли операция звену (M-12/M-13): наблюдение — всегда, даже
- **Low-level:** Low-level: проверка битов caps, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Next::Invoke`

```cpp
LinkFlow Invoke(Ctx &ctx) noexcept;
```

- **What:** What: передать контекст дальше по цепочке (ровно один раз).
- **Low-level:** Low-level: инкремент счётчика + диспетч следующего звена или терминала.
- **Cost:** Cost: O(1) на звено.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1) на звено.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(LinkAuthError e) noexcept {
```

- **What:** What: человекочитаемый текст исхода проверки прав (статическая строка).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::AuthorizeOrderLinks`

```cpp
template <class Ctx> LinkAuth<Ctx> AuthorizeOrderLinks(const LinkDecl<Ctx> *decls, uint32_t n, uint64_t granted_caps, bool is_host) noexcept {
```

- **What:** What: проверка прав звеньев при загрузке (M-12/M-13): каждое звено должно
- **Low-level:** проходить LinkAllowed по выданным хостом caps (свои ордера, не игрок). Low-level: линейный скан, без вербов хоста.
- **Cost:** Cost: O(n), без аллокаций.
- **Thread:** Thread: любой поток (вызывается один раз при загрузке плагина). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::IsUserOrigin`

```cpp
constexpr bool IsUserOrigin(Hash32 origin) noexcept {
```

- **What:** What: источник ордера — приказ игрока (M-04: проходит конвейер наравне с
- **Low-level:** Low-level: сравнение хэша, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::PluginOrigin`

```cpp
constexpr Hash32 PluginOrigin(uint32_t plugin) noexcept {
```

- **What:** What: метка ордера плагина по стабильному ID из списка пользователя.
- **Low-level:** Low-level: FNV-соль + умножение, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::IntentOrigin`

```cpp
constexpr Hash32 IntentOrigin(uint64_t intent_id) noexcept {
```

- **What:** What: метка ордера намерения/плана по id цепочки (M-02: событие →
- **Low-level:** Low-level: FNV-микширование соли, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::PlanOrigin`

```cpp
constexpr Hash32 PlanOrigin(uint64_t plan_id) noexcept {
```

- **What:** What: метка ордера плана по id плана (см. IntentOrigin).
- **Low-level:** Low-level: FNV-микширование соли, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::OrderCtx::Advance`

```cpp
void Advance(OrderLife l) noexcept {
```

- **What:** What: монотонно двинуть жизнь вперёд (назад — no-op, терминал — липкий).
- **Low-level:** Low-level: сравнение рангов, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::OrderCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** What: перевести в Failed с типизированной причиной M-07: строка — для
- **Low-level:** Low-level: поля + Ticket::NoteFailed при bound-тикете, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::OrderCtx::Stop`

```cpp
void Stop(const char *why, orders::OrderError e = orders::OrderError::Vetoed) noexcept {
```

- **What:** What: остановить звеном (M-01 Stop) со статической причиной.
- **Low-level:** Low-level: Fail с Vetoed (снят до движка), без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::OrderCtx::NoteReplacedBy`

```cpp
void NoteReplacedBy(uint32_t winner, const char *why) noexcept {
```

- **What:** What: отметить перебитие победителем (M-05): жизнь Replaced, победитель
- **Low-level:** Low-level: поля + Ticket::NoteReplaced при bound-тикете, без вербов.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::OrderCtx::BindTicket`

```cpp
void BindTicket(Ticket *t) noexcept {
```

- **What:** What: привязать Ticket для зеркалирования исхода (borrow, не владеет).
- **Low-level:** Low-level: указатель + флаг тикета, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::OrderCtx::RememberVersions`

```cpp
void RememberVersions(uint32_t target_ver, uint32_t unit_ver) noexcept {
```

- **What:** What: запомнить версии мира на момент решения (M-07).
- **Low-level:** Low-level: поля, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::OrderCtx::CheckFresh`

```cpp
bool CheckFresh(uint32_t cur_target_ver, uint32_t cur_unit_ver) noexcept {
```

- **What:** What: оптимистическая проверка M-07: версии сошлись — true; цель/юнит
- **Low-level:** Low-level: сравнение полей + Fail, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой (между решением и отправкой). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::StageFromText`

```cpp
constexpr PipeStage StageFromText(std::string_view s) noexcept {
```

- **What:** What: стадия из текста атрибута stage= (имена — Describe(PipeStage)).
- **Low-level:** Low-level: сравнение строк, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::PrioFromText`

```cpp
constexpr int16_t PrioFromText(std::string_view s) noexcept {
```

- **What:** What: приоритет из текста атрибута prio= (грамматику проверил вызывающий:
- **Low-level:** Low-level: целочисленная арифметика, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::ParseOrderLinks`

```cpp
inline OrderLinksParse ParseOrderLinks(std::string_view text, LinkDecl<OrderCtx> *out, uint32_t cap) noexcept {
```

- **What:** What: разобрать экспорт DotaPluginOrderLinks в массив деклараций для
- **Low-level:** Low-level: один проход по строке, без вербов хоста.
- **Cost:** Cost: O(len), без аллокаций.
- **Thread:** Thread: любой (вызывается один раз при загрузке плагина). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(len), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Next`

```cpp
template <class Ctx> constexpr Next<Ctx>::Next(PipeRunner<Ctx> *r, uint32_t seq) noexcept : r_(r), seq_(seq) {} template <class Ctx> LinkFlow Next<Ctx>::Invoke(Ctx &ctx) noexcept {
```

- **What:** What: связать next с бегущей цепочкой (определение конструктора).
- **Low-level:** Low-level: два поля, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::RunPipe`

```cpp
template <class Ctx> LinkFlow RunPipe(PipeRunner<Ctx> &r, Ctx &ctx) noexcept {
```

- **What:** What: прогнать контекст через резолвленную цепочку звеньев.
- **Low-level:** Low-level: диспетч LinkDecl::fn по порядку, без вербов хоста.
- **Cost:** Cost: O(число звеньев), без аллокаций.
- **Thread:** Thread: игровой поток, фаза Commit. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** O(число звеньев), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::RunPipeChecked`

```cpp
template <class Ctx> LinkFlow RunPipeChecked(PipeRunner<Ctx> &r, Ctx &ctx, const PipeAuth &auth) noexcept {
```

- **What:** What: прогнать контекст через цепочку с проверкой прав каждого звена
- **Low-level:** Low-level: предскан цепочки + RunPipe, без вербов хоста.
- **Cost:** Cost: O(число звеньев), без аллокаций.
- **Thread:** Thread: игровой поток, фаза Commit. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** O(число звеньев), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::RunStageSlice`

```cpp
inline LinkFlow RunStageSlice(const LinkDecl<OrderCtx> *const *chain, uint32_t n, OrderCtx &ctx, const PipeAuth &auth) noexcept {
```

- **What:** What: прогнать подцепочку одной стадии с проверкой прав (M-12/M-13) —
- **Low-level:** Low-level: временный PipeRunner поверх указателей вызывающего + RunPipeChecked.
- **Cost:** Cost: O(число звеньев слайса), без аллокаций.
- **Thread:** Thread: игровой поток, фаза Commit. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** O(число звеньев слайса), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(ResolveError e) noexcept {
```

- **What:** What: человекочитаемый текст исхода резолва (статическая строка).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::ResolveOrder`

```cpp
template <class Ctx, size_t Max> OrderResolution<Ctx, Max> ResolveOrder(const LinkDecl<Ctx> *decls, uint32_t n, bool check_fn = true) noexcept {
```

- **What:** What: резолв порядка звеньев M-18 (стадия → приоритет → стабильный ID
- **Low-level:** Low-level: сортировка вставками + Kahn на стековом массиве, без вербов.
- **Cost:** Cost: O(n^2), n <= Max, без аллокаций.
- **Thread:** Thread: любой поток (вызывается один раз при загрузке плагина). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n^2), n <= Max, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::HasBannedPipelineLinkName`

```cpp
constexpr bool HasBannedPipelineLinkName(std::string_view name) noexcept {
```

- **What:** What: имя звена конвейера запрещено (M-09/Q: хуманайзера нет) —
- **Low-level:** Low-level: посимвольный скан, без вербов хоста.
- **Cost:** Cost: O(len), без аллокаций.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(len), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::CheckNoHumanizeLinks`

```cpp
template <class Ctx> HumanizeAudit CheckNoHumanizeLinks(const LinkDecl<Ctx> *decls, uint32_t n) noexcept {
```

- **What:** What: явная проверка отсутствия хуманайзера в конвейере (M-09): ни одно
- **Low-level:** Low-level: линейный скан, без вербов хоста.
- **Cost:** Cost: O(n * len), без аллокаций.
- **Thread:** Thread: любой (гейт загрузки и тесты). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n * len), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::CheckManifestLinks`

```cpp
template <class Ctx> ManifestLinksVerdict CheckManifestLinks(std::string_view text, uint64_t granted_caps, bool is_host) noexcept {
```

- **What:** What: полный гейт загрузки звеньев M-18 для трёх загрузчиков хоста
- **Low-level:** Low-level: ParseOrderLinks + CheckNoHumanizeLinks + AuthorizeOrderLinks +
- **Cost:** Cost: O(n^2), n <= kMaxManifestOrderLinks, без аллокаций.
- **Thread:** Thread: любой (вызывается один раз при загрузке плагина). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n^2), n <= kMaxManifestOrderLinks, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::MakeCtx`

```cpp
inline OrderCtx MakeCtx(const OrderSpec &spec, uint32_t plugin, uint64_t tick, OrderChain chain) noexcept {
```

- **What:** What: собрать контекст из спеки (тир/слот выводятся, жизнь — Intent;
- **Low-level:** Low-level: TierOf/SlotOf + поля, без вербов хоста.
- **Cost:** Cost: копия спеки, без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** копия спеки, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::MakeUserCtx`

```cpp
inline OrderCtx MakeUserCtx(OrderSpec spec, uint32_t plugin, uint64_t tick, OrderChain chain) noexcept {
```

- **What:** What: собрать контекст приказа игрока (M-04): origin=User, тир Override
- **Low-level:** Low-level: MakeCtx поверх помеченной спеки, без вербов хоста.
- **Cost:** Cost: копия спеки, без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** копия спеки, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::ValidateOrder`

```cpp
inline bool ValidateOrder(OrderCtx &c) noexcept {
```

- **What:** What: проверка присутствия полей спеки (M-02 validate): тот же
- **Low-level:** Low-level: таблица дескрипторов, без вербов хоста.
- **Cost:** Cost: O(число дескрипторов), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(число дескрипторов), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::NormalizeOrder`

```cpp
inline bool NormalizeOrder(OrderCtx &c, const NormProbes &p) noexcept {
```

- **What:** What: нормализация M-06: NaN-координаты — отказ; clamp к проходимой точке;
- **Low-level:** Low-level: таблица RequiredArgs + пробы, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::IdempotencyKey`

```cpp
inline uint64_t IdempotencyKey(const OrderSpec &s) noexcept {
```

- **What:** What: ключ идемпотентности M-06 (юнит, вид, цель, параметры, очередь).
- **Low-level:** Low-level: FNV-1a поверх полей спеки, без вербов.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::DedupeWindow::SeenOrAdd`

```cpp
bool SeenOrAdd(uint64_t key, uint64_t tick, uint64_t window_ticks) noexcept {
```

- **What:** What: проверить ключ и запомнить (true — уже был в окне, дропнуть).
- **Low-level:** Low-level: линейный скан кольца, без вербов хоста.
- **Cost:** Cost: O(Cap), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(Cap), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::DedupeWindow::SeenOrAddGrace`

```cpp
bool SeenOrAddGrace(uint64_t key, uint64_t tick, uint64_t window_ticks, uint64_t expected_ticks) noexcept {
```

- **What:** What: проверить ключ с окном ожидаемого подтверждения (M-03): повтор
- **Low-level:** Low-level: линейный скан кольца, без вербов хоста.
- **Cost:** Cost: O(Cap), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(Cap), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::DedupeWindow::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: сбросить окно (граница матча/записи).
- **Low-level:** Low-level: счётчик, без вербов хоста.
- **Cost:** Cost: O(1).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::DedupeWindow::Size`

```cpp
uint32_t Size() const noexcept { return n_; }
```

- **What:** What: число запомненных ключей.
- **Low-level:** Low-level: поле, без вербов хоста.
- **Cost:** Cost: O(1).
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::DedupeOrder`

```cpp
template <size_t Cap> bool DedupeOrder(OrderCtx &c, DedupeWindow<Cap> &w, uint64_t window_ticks) noexcept {
```

- **What:** What: дедупликация M-06: одинаковый ключ внутри окна — повтор, ордер
- **Low-level:** Low-level: IdempotencyKey + DedupeWindow, без вербов хоста.
- **Cost:** Cost: O(Cap), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(Cap), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::DedupeOrder`

```cpp
template <size_t Cap> bool DedupeOrder(OrderCtx &c, DedupeWindow<Cap> &w, uint64_t window_ticks, float tick_dt) noexcept {
```

- **What:** What: дедупликация с окном ожидаемого подтверждения (M-03): повтор
- **Low-level:** Low-level: IdempotencyKey + DedupeWindow::SeenOrAddGrace, без вербов.
- **Cost:** Cost: O(Cap), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(Cap), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::CoalesceMoves`

```cpp
inline uint32_t CoalesceMoves(OrderCtx *ctxs, uint32_t n) noexcept {
```

- **What:** What: коалесценция движений M-06: приказы движения одного юнита за один
- **Low-level:** Low-level: один проход с метками, без вербов хоста.
- **Cost:** Cost: O(n^2) при малых n, без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(n^2) при малых n, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Arbitrate`

```cpp
template <size_t Cap> uint32_t Arbitrate(OrderCtx *ctxs, uint32_t n, const uint32_t *plugin_rank, uint32_t n_ranks, const Pin *pins, uint32_t n_pins, fn::RingBuffer<Conflict, Cap> &journal, uint64_t tick) noexcept {
```

- **What:** What: арбитраж M-05 по (юнит, слот): выше тир побеждает; при равном тире
- **Low-level:** Low-level: O(n^2) сравнений + RingBuffer журнала, без вербов хоста.
- **Cost:** Cost: без аллокаций; журнал — кольцо (старые бои вытесняются).
- **Thread:** Thread: игровой поток, фаза Commit. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** без аллокаций; журнал — кольцо (старые бои вытесняются).
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::ArbitrateBatch`

```cpp
template <size_t Cap> BatchResult ArbitrateBatch(OrderCtx *ctxs, uint32_t n, const uint32_t *plugin_rank, uint32_t n_ranks, const Pin *pins, uint32_t n_pins, fn::RingBuffer<Conflict, Cap> &journal, uint64_t tick) noexcept {
```

- **What:** What: батч тика M-02 п.3 + M-06: сначала коалесценция движений за тик,
- **Low-level:** Low-level: CoalesceMoves + Arbitrate, без вербов хоста.
- **Cost:** Cost: без аллокаций; журнал — кольцо (старые бои вытесняются).
- **Thread:** Thread: игровой поток, фаза Commit. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** без аллокаций; журнал — кольцо (старые бои вытесняются).
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::RunOrderPipeline`

```cpp
template <size_t Cap> LinkFlow RunOrderPipeline(OrderCtx &ctx, PipeRunner<OrderCtx> &links, const PipeAuth &auth, const NormProbes &probes, DedupeWindow<Cap> *dedupe, uint64_t dedupe_window_ticks, float tick_dt = 1.0f / 30.0f) noexcept {
```

- **What:** What: единственный путь ордера в игру (M-02 п.2–4): стадии Validate →
- **Low-level:** Low-level: слайсы RunStageSlice + ValidateOrder + NormalizeOrder +
- **Cost:** Cost: O(звенья + окно дедупа), без аллокаций.
- **Thread:** Thread: игровой поток, фаза Commit. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** O(звенья + окно дедупа), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Saga::Run`

```cpp
Result Run() noexcept {
```

- **What:** What: прогнать шаги; при провале — компенсации завершённых в обратном
- **Low-level:** Low-level: развёртка tuple по индексу, без вербов сверх шагов.
- **Cost:** Cost: O(число шагов), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(число шагов), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Saga::Node`

```cpp
SagaNode Node() const noexcept {
```

- **What:** What: узел саги для инспектора (M-08: «один узел»): сколько шагов всего
- **Low-level:** Low-level: поля, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Saga::StatusAt`

```cpp
template <size_t I> OrderLife StatusAt() const noexcept {
```

- **What:** What: статус шага I после Run (Intent/Done/Failed) — точечный readout
- **Low-level:** Low-level: поле tuple, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Saga::ResetSteps`

```cpp
template <size_t I> void ResetSteps() noexcept {
```

- **What:** What: сброс статусов шагов в Intent перед прогоном (внутреннее для Run).
- **Low-level:** Low-level: развёртка tuple, без вербов.
- **Cost:** Cost: O(число шагов).
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(число шагов).
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Saga::RunAt`

```cpp
template <size_t I> Result RunAt() noexcept {
```

- **What:** What: рекурсивный прогон шагов начиная с I (внутреннее для Run).
- **Low-level:** Low-level: развёртка tuple, без вербов сверх шагов.
- **Cost:** Cost: O(оставшиеся шаги), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(оставшиеся шаги), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Saga::CompensateDown`

```cpp
template <size_t I> uint32_t CompensateDown() noexcept {
```

- **What:** What: компенсации шагов [0, I) в обратном порядке (внутреннее для Run).
- **Low-level:** Low-level: развёртка tuple, без вербов сверх comp.
- **Cost:** Cost: O(I), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(I), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::Saga`

```cpp
template <class... Steps> constexpr Saga<Steps...>::Saga(Steps... steps) noexcept : steps_(steps...) {} template <size_t Cap = 16> struct LatencyEstimator {
```

- **What:** What: собрать сагу из шагов (определение конструктора).
- **Low-level:** Low-level: tuple, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::LatencyTable::Observe`

```cpp
void Observe(Enum::UnitOrder kind, Duration sample) noexcept {
```

- **What:** What: положить замер Sent→Acked для вида ордера (см. Observe).
- **Low-level:** Low-level: скан слотов + Observe, без вербов хоста.
- **Cost:** Cost: O(Kinds), без аллокаций.
- **Thread:** Thread: любой (владелец синхронизирует сам). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Kinds), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::LatencyTable::EstimateFor`

```cpp
fn::Estimate<Duration> EstimateFor(Enum::UnitOrder kind, float tick_hz = 30.0f) const noexcept {
```

- **What:** What: оценка задержки вида ордера (неизвестный вид — доверие 0).
- **Low-level:** Low-level: скан слотов + LatencyEstimator::Estimate, без вербов.
- **Cost:** Cost: O(Kinds + Cap^2), без аллокаций.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Kinds + Cap^2), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::ApplyExpectedAck`

```cpp
template <size_t Cap> void ApplyExpectedAck(OrderCtx &ctx, const LatencyEstimator<Cap> &est, float tick_hz = 30.0f) noexcept {
```

- **What:** What: поставить ордеру ожидаемое время подтверждения (M-03) из оценки
- **Low-level:** Low-level: LatencyEstimator::Estimate + поля, без вербов хоста.
- **Cost:** Cost: O(Cap^2), без аллокаций.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(Cap^2), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::NoteUserGuard`

```cpp
template <size_t Cap> void NoteUserGuard(OrderCtx &ctx, fn::RingBuffer<UserGuardDecision, Cap> &journal, UserGuardVerdict verdict, const char *note, uint32_t guard_plugin, const char *link_name = nullptr) noexcept {
```

- **What:** What: зафиксировать решение UserGuard по приказу игрока (M-04): запись в
- **Low-level:** Low-level: поля + Ticket::NoteFailed при отмене, без вербов хоста.
- **Cost:** Cost: O(1) + Push в кольцо, без аллокаций.
- **Thread:** Thread: игровой поток, фаза Commit. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** O(1) + Push в кольцо, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::UserGuardRepeat::Remember`

```cpp
void Remember(uint64_t pressed_key, uint64_t pressed_tick) noexcept {
```

- **What:** What: запомнить обработанное нажатие (звать после пропуска/решения).
- **Low-level:** Low-level: три поля, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::UserGuardRepeat::ShouldBypass`

```cpp
bool ShouldBypass(uint64_t pressed_key, uint64_t now_tick, uint64_t window_ticks) const noexcept {
```

- **What:** What: та же команда в окне — пропустить мимо UserGuard (true); чужая
- **Low-level:** Low-level: сравнение ключа и тиков, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::EngineLimitDecl`

```cpp
inline LinkDecl<OrderCtx> EngineLimitDecl( LinkFlow (*fn)(OrderCtx &ctx, Next<OrderCtx> next) noexcept) noexcept {
```

- **What:** What: каноническая декларация звена лимита движка (M-09): хост кладёт её с
- **Low-level:** Low-level: заполнение полей LinkDecl, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой (вызывается один раз при загрузке хоста). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::order_pipe::EngineLimitWindow::Admit`

```cpp
bool Admit(OrderTier tier, uint64_t tick) noexcept {
```

- **What:** What: влезет ли ордер тира в текущее окно (да — счётчик растёт).
- **Low-level:** Low-level: сравнение тиков и счётчика, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: игровой. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).