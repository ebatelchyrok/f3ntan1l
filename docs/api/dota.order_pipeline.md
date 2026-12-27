# API: `sdk/include/dota/order_pipeline.hpp`

## `dota::order_pipe::TierOf`

```cpp
constexpr OrderTier TierOf(Enum::OrderPriority p) noexcept {
```

- **What:** арбитражный тир приоритета ордера (M-05).
- **Low-level:** чистый switch по OrderPriority, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(OrderTier t) noexcept {
```

- **What:** человекочитаемый текст тира (статическая строка, никогда null).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::SlotOf`

```cpp
constexpr OrderSlot SlotOf(Enum::UnitOrder o) noexcept {
```

- **What:** слот арбитража по виду ордера (движение/атака/каст/предмет/прочее).
- **Low-level:** чистый switch по UnitOrder, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(OrderSlot s) noexcept {
```

- **What:** человекочитаемый текст слота (статическая строка, никогда null).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(PipeStage s) noexcept {
```

- **What:** человекочитаемый текст стадии (статическая строка, никогда null).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(OrderLife l) noexcept {
```

- **What:** человекочитаемый текст состояния жизни (статическая строка).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::ChainFromEvent`

```cpp
constexpr OrderChain ChainFromEvent(uint64_t event_id) noexcept {
```

- **What:** построить цепочку id от id события рекордера.
- **Low-level:** FNV-микширование константных солей, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::NextChainId`

```cpp
constexpr uint64_t NextChainId(uint64_t base, uint64_t salt) noexcept {
```

- **What:** вывести дочерний id из базового (ветвление цепочки на повторе).
- **Low-level:** FNV-микширование, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::LinkAllowed`

```cpp
inline bool LinkAllowed(uint64_t caps, LinkScope scope, LinkOp op, bool own, bool user_order, bool is_host) noexcept {
```

- **What:** разрешена ли операция звену (M-12/M-13): наблюдение — всегда, даже глобальное не-хосту; защита движка — только хосту; глобальная область не-хосту — только с kCapIntercept (M-13: глобальное звено с правом видит все ордера, отдельный kCapOverride для чужих не нужен); вне глобальной области чужие ордера — с kCapOverride; ордера игрока — с kCapUserOrders.
- **Low-level:** проверка битов caps, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Next::Invoke`

```cpp
LinkFlow Invoke(Ctx &ctx) noexcept;
```

- **What:** передать контекст дальше по цепочке (ровно один раз).
- **Low-level:** инкремент счётчика + диспетч следующего звена или терминала.
- **Cost:** O(1) на звено.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1) на звено.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(LinkAuthError e) noexcept {
```

- **What:** человекочитаемый текст исхода проверки прав (статическая строка).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::AuthorizeOrderLinks`

```cpp
template <class Ctx> LinkAuth<Ctx> AuthorizeOrderLinks(const LinkDecl<Ctx> *decls, uint32_t n, uint64_t granted_caps, bool is_host) noexcept {
```

- **What:** проверка прав звеньев при загрузке (M-12/M-13): каждое звено должно проходить LinkAllowed по выданным хостом caps (свои ордера, не игрок). EngineGuard и Global без хоста/kCapIntercept — NeedHost, а не тихий пропуск.
- **Low-level:** линейный скан, без вербов хоста.
- **Cost:** O(n), без аллокаций.
- **Thread:** любой поток (вызывается один раз при загрузке плагина).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::IsUserOrigin`

```cpp
constexpr bool IsUserOrigin(Hash32 origin) noexcept {
```

- **What:** источник ордера — приказ игрока (M-04: проходит конвейер наравне с остальными, по умолчанию тир Override, правится только звеном с kCapUserOrders).
- **Low-level:** сравнение хэша, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::PluginOrigin`

```cpp
constexpr Hash32 PluginOrigin(uint32_t plugin) noexcept {
```

- **What:** метка ордера плагина по стабильному ID из списка пользователя.
- **Low-level:** FNV-соль + умножение, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::IntentOrigin`

```cpp
constexpr Hash32 IntentOrigin(uint64_t intent_id) noexcept {
```

- **What:** метка ордера намерения/плана по id цепочки (M-02: событие → намерение → ордер; младшие 32 бита смешанного id достаточно уникальны для локальной метки диагностики).
- **Low-level:** FNV-микширование соли, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::PlanOrigin`

```cpp
constexpr Hash32 PlanOrigin(uint64_t plan_id) noexcept {
```

- **What:** метка ордера плана по id плана (см. IntentOrigin).
- **Low-level:** FNV-микширование соли, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::OrderCtx::Advance`

```cpp
void Advance(OrderLife l) noexcept {
```

- **What:** монотонно двинуть жизнь вперёд (назад — no-op, терминал — липкий).
- **Low-level:** сравнение рангов, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::OrderCtx::Fail`

```cpp
void Fail(const char *why, orders::OrderError e) noexcept {
```

- **What:** перевести в Failed с типизированной причиной M-07: строка — для журнала, error — для потребителя (Ticket::Fail(), матчинг без парсинга строк). Терминалы липкие: повторный Fail после Failed/Replaced/Done — no-op, первая причина не затирается. Исход зеркалится в привязанный Ticket через NoteFailed (контракт BindTicket).
- **Low-level:** поля + Ticket::NoteFailed при bound-тикете, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::OrderCtx::Stop`

```cpp
void Stop(const char *why, orders::OrderError e = orders::OrderError::Vetoed) noexcept {
```

- **What:** остановить звеном (M-01 Stop) со статической причиной.
- **Low-level:** Fail с Vetoed (снят до движка), без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::OrderCtx::NoteReplacedBy`

```cpp
void NoteReplacedBy(uint32_t winner, const char *why) noexcept {
```

- **What:** отметить перебитие победителем (M-05): жизнь Replaced, победитель и причина — в контекст; зеркалится в привязанный Ticket (запись в общий журнал конфликтов делает Arbitrate). Терминал липкий: повторное перебитие или Fail после Replaced — no-op, первый победитель сохраняется.
- **Low-level:** поля + Ticket::NoteReplaced при bound-тикете, без вербов.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::OrderCtx::BindTicket`

```cpp
void BindTicket(Ticket *t) noexcept {
```

- **What:** привязать Ticket для зеркалирования исхода (borrow, не владеет).
- **Low-level:** указатель + флаг тикета, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::OrderCtx::RememberVersions`

```cpp
void RememberVersions(uint32_t target_ver, uint32_t unit_ver) noexcept {
```

- **What:** запомнить версии мира на момент решения (M-07).
- **Low-level:** поля, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::OrderCtx::CheckFresh`

```cpp
bool CheckFresh(uint32_t cur_target_ver, uint32_t cur_unit_ver) noexcept {
```

- **What:** оптимистическая проверка M-07: версии сошлись — true; цель/юнит изменились — Failed со Stale (типизировано: error + зеркало в Ticket) и false (каст в труп не уходит в движок).
- **Low-level:** сравнение полей + Fail, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой (между решением и отправкой).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::StageFromText`

```cpp
constexpr PipeStage StageFromText(std::string_view s) noexcept {
```

- **What:** стадия из текста атрибута stage= (имена — Describe(PipeStage)). Грамматику проверил вызывающий (IsOrderLinkStage); последний остаток — commit.
- **Low-level:** сравнение строк, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::PrioFromText`

```cpp
constexpr int16_t PrioFromText(std::string_view s) noexcept {
```

- **What:** приоритет из текста атрибута prio= (грамматику проверил вызывающий: `-?digits` в диапазоне int16, см. IsOrderLinkPrio).
- **Low-level:** целочисленная арифметика, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::ParseOrderLinks`

```cpp
inline OrderLinksParse ParseOrderLinks(std::string_view text, LinkDecl<OrderCtx> *out, uint32_t cap) noexcept {
```

- **What:** разобрать экспорт DotaPluginOrderLinks в массив деклараций для CheckManifestLinks при загрузке (порядок объявления — базовый порядок).
- **Low-level:** один проход по строке, без вербов хоста.
- **Cost:** O(len), без аллокаций.
- **Thread:** любой (вызывается один раз при загрузке плагина).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(len), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Next`

```cpp
template <class Ctx> constexpr Next<Ctx>::Next(PipeRunner<Ctx> *r, uint32_t seq) noexcept : r_(r), seq_(seq) {} template <class Ctx> LinkFlow Next<Ctx>::Invoke(Ctx &ctx) noexcept {
```

- **What:** связать next с бегущей цепочкой (определение конструктора).
- **Low-level:** два поля, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::RunPipe`

```cpp
template <class Ctx> LinkFlow RunPipe(PipeRunner<Ctx> &r, Ctx &ctx) noexcept {
```

- **What:** прогнать контекст через резолвленную цепочку звеньев.
- **Low-level:** диспетч LinkDecl::fn по порядку, без вербов хоста.
- **Cost:** O(число звеньев), без аллокаций.
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — O(число звеньев), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::RunPipeChecked`

```cpp
template <class Ctx> LinkFlow RunPipeChecked(PipeRunner<Ctx> &r, Ctx &ctx, const PipeAuth &auth) noexcept {
```

- **What:** прогнать контекст через цепочку с проверкой прав каждого звена (M-12/M-13): caps берёт из PipeAuth хоста, own/user_order — из контекста. Первое звено без прав останавливает весь ордер (Failed(Denied), Stop) до любого вызова — частично выполненной луковицы не бывает. Единственный раннер продакшена; прямой RunPipe — только для тестов.
- **Low-level:** предскан цепочки + RunPipe, без вербов хоста.
- **Cost:** O(число звеньев), без аллокаций.
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — O(число звеньев), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::RunStageSlice`

```cpp
inline LinkFlow RunStageSlice(const LinkDecl<OrderCtx> *const *chain, uint32_t n, OrderCtx &ctx, const PipeAuth &auth) noexcept {
```

- **What:** прогнать подцепочку одной стадии с проверкой прав (M-12/M-13) — внутреннее для RunOrderPipeline. Пустой слайс — Continue без вызовов.
- **Low-level:** временный PipeRunner поверх указателей вызывающего + RunPipeChecked.
- **Cost:** O(число звеньев слайса), без аллокаций.
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — O(число звеньев слайса), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Describe`

```cpp
constexpr const char *Describe(ResolveError e) noexcept {
```

- **What:** человекочитаемый текст исхода резолва (статическая строка).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::order_pipe::ResolveOrder`

```cpp
template <class Ctx, size_t Max> OrderResolution<Ctx, Max> ResolveOrder(const LinkDecl<Ctx> *decls, uint32_t n, bool check_fn = true) noexcept {
```

- **What:** резолв порядка звеньев M-18 (стадия → приоритет → стабильный ID плагина, затем before:/after: через топосорт; цикл — ошибка Cycle). check_fn=false — разбор манифеста хостом при загрузке: кода плагина ещё нет, fn не проверяется (дубликаты, неизвестные рёбра и циклы — проверяются).
- **Low-level:** сортировка вставками + Kahn на стековом массиве, без вербов.
- **Cost:** O(n^2), n <= Max, без аллокаций.
- **Thread:** любой поток (вызывается один раз при загрузке плагина).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n^2), n <= Max, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::HasBannedPipelineLinkName`

```cpp
constexpr bool HasBannedPipelineLinkName(std::string_view name) noexcept {
```

- **What:** имя звена конвейера запрещено (M-09/Q: хуманайзера нет) — подстроки "humaniz"/"jitter" в любом регистре. Единственный лимит частоты — EngineLimit хоста; случайных задержек, имитации человека и маскировки ввода в конвейере нет, явный тест — CheckNoHumanizeLinks.
- **Low-level:** посимвольный скан, без вербов хоста.
- **Cost:** O(len), без аллокаций.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(len), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::CheckNoHumanizeLinks`

```cpp
template <class Ctx> HumanizeAudit CheckNoHumanizeLinks(const LinkDecl<Ctx> *decls, uint32_t n) noexcept {
```

- **What:** явная проверка отсутствия хуманайзера в конвейере (M-09): ни одно звено из деклараций не несёт "humaniz"/"jitter" в имени (см. HasBannedPipelineLinkName). Пустой набор — ok; null при n > 0 — отказ.
- **Low-level:** линейный скан, без вербов хоста.
- **Cost:** O(n * len), без аллокаций.
- **Thread:** любой (гейт загрузки и тесты).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n * len), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::CheckManifestLinks`

```cpp
template <class Ctx> ManifestLinksVerdict CheckManifestLinks(std::string_view text, uint64_t granted_caps, bool is_host) noexcept {
```

- **What:** полный гейт загрузки звеньев M-18 для трёх загрузчиков хоста (COFF/DLL/manual-map, единый контракт): разбор экспорта (порядок объявления — базовый), права по ВЫДАННЫМ хостом caps (свои ордера — контекст загрузки; DLL/manual-map получают полную таблицу без фильтрации, поэтому их эффективный грант — все известные права, но EngineGuard всё равно только хосту) и резолв порядка без требования fn (код плагина ещё не исполняется: дубликаты, неизвестные рёбра и циклы ловятся здесь). Грамматику уже проверил вызывающий (ValidateManifestOrderLinks). Отказ — BadManifest.
- **Low-level:** ParseOrderLinks + CheckNoHumanizeLinks + AuthorizeOrderLinks + ResolveOrder(false).
- **Cost:** O(n^2), n <= kMaxManifestOrderLinks, без аллокаций.
- **Thread:** любой (вызывается один раз при загрузке плагина).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n^2), n <= kMaxManifestOrderLinks, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::MakeCtx`

```cpp
inline OrderCtx MakeCtx(const OrderSpec &spec, uint32_t plugin, uint64_t tick, OrderChain chain) noexcept {
```

- **What:** собрать контекст из спеки (тир/слот выводятся, жизнь — Intent; нулевой origin — метка плагина PluginOrigin(plugin), чужие метки целы).
- **Low-level:** TierOf/SlotOf + поля, без вербов хоста.
- **Cost:** копия спеки, без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — копия спеки, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::MakeUserCtx`

```cpp
inline OrderCtx MakeUserCtx(OrderSpec spec, uint32_t plugin, uint64_t tick, OrderChain chain) noexcept {
```

- **What:** собрать контекст приказа игрока (M-04): origin=User, тир Override по умолчанию (никем не перебивается). Явно выбранный автором приоритет
- **Low-level:** MakeCtx поверх помеченной спеки, без вербов хоста.
- **Cost:** копия спеки, без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — копия спеки, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::ValidateOrder`

```cpp
inline bool ValidateOrder(OrderCtx &c) noexcept {
```

- **What:** проверка присутствия полей спеки (M-02 validate): тот же fail-closed набор, что у OrderSpec::ToBuilder, но без отправки — отказ типизирован (BadOrder/BadIssuer/...) и зеркалится в Ticket через Fail.
- **Low-level:** таблица дескрипторов, без вербов хоста.
- **Cost:** O(число дескрипторов), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(число дескрипторов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::NormalizeOrder`

```cpp
inline bool NormalizeOrder(OrderCtx &c, const NormProbes &p) noexcept {
```

- **What:** нормализация M-06: NaN-координаты — отказ; clamp к проходимой точке; цель — к актуальному handle; атака союзника — отказ (не уходит в движок).
- **Low-level:** таблица RequiredArgs + пробы, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::IdempotencyKey`

```cpp
inline uint64_t IdempotencyKey(const OrderSpec &s) noexcept {
```

- **What:** ключ идемпотентности M-06 (юнит, вид, цель, параметры, очередь). Позиция движений квантуется к ячейкам kMoveDedupeCell (M-06: порог расстоянием вместо точных точек); направление — всегда целиком (x/y/z по битам): единичные векторы разных осей обязаны давать разные ключи, иначе второй разнонаправленный ордер ложно дедупится.
- **Low-level:** FNV-1a поверх полей спеки, без вербов.
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::DedupeWindow::SeenOrAdd`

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

## `dota::order_pipe::DedupeWindow::SeenOrAddGrace`

```cpp
bool SeenOrAddGrace(uint64_t key, uint64_t tick, uint64_t window_ticks, uint64_t expected_ticks) noexcept {
```

- **What:** проверить ключ с окном ожидаемого подтверждения (M-03): повтор внутри max(window_ticks, expected_ticks) — дроп; просроченный ключ обновляется и пропускается (намерение повторяют сверщики, Y-12).
- **Low-level:** линейный скан кольца, без вербов хоста.
- **Cost:** O(Cap), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(Cap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::DedupeWindow::Clear`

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

## `dota::order_pipe::DedupeWindow::Size`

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

## `dota::order_pipe::DedupeOrder`

```cpp
template <size_t Cap> bool DedupeOrder(OrderCtx &c, DedupeWindow<Cap> &w, uint64_t window_ticks) noexcept {
```

- **What:** дедупликация M-06: одинаковый ключ внутри окна — повтор, ордер уходит в Failed(Denied) и не отправляется; новый ключ запоминается.
- **Low-level:** IdempotencyKey + DedupeWindow, без вербов хоста.
- **Cost:** O(Cap), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(Cap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::DedupeOrder`

```cpp
template <size_t Cap> bool DedupeOrder(OrderCtx &c, DedupeWindow<Cap> &w, uint64_t window_ticks, float tick_dt) noexcept {
```

- **What:** дедупликация с окном ожидаемого подтверждения (M-03): повтор держится, пока не истёк max(window_ticks, expected_ack * фактор просрочки в тиках); просроченный ключ обновляется и пропускается. Без оценки (expected_ack == 0) — как обычная DedupeOrder.
- **Low-level:** IdempotencyKey + DedupeWindow::SeenOrAddGrace, без вербов.
- **Cost:** O(Cap), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(Cap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::CoalesceMoves`

```cpp
inline uint32_t CoalesceMoves(OrderCtx *ctxs, uint32_t n) noexcept {
```

- **What:** коалесценция движений M-06: приказы движения одного юнита за один тик дают один, последний; остальные — Replaced("coalesced"); порядок прочих ордеров сохраняется. Движения разных тиков не смешиваются (поле tick), приказы игрока — с плагинными и чужие тиры между собой — тоже: их рассудит арбитраж (M-04/M-05), коалесценция их не давит. Уплотняет массив на месте, возвращает новую длину.
- **Low-level:** один проход с метками, без вербов хоста.
- **Cost:** O(n^2) при малых n, без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(n^2) при малых n, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Arbitrate`

```cpp
template <size_t Cap> uint32_t Arbitrate(OrderCtx *ctxs, uint32_t n, const uint32_t *plugin_rank, uint32_t n_ranks, const Pin *pins, uint32_t n_pins, fn::RingBuffer<Conflict, Cap> &journal, uint64_t tick) noexcept {
```

- **What:** арбитраж M-05 по (юнит, слот): выше тир побеждает; при равном тире приказ игрока бьёт не-игрок (M-04); затем уже Started; затем парный Pin пользователя (только для своей пары); затем порядок списка плагинов (меньший ранг сильнее, новый плагин — в конце). Other-ордера дерутся только внутри одного вида (Buyback не гасит Glyph). Проигравшие — Replaced с победителем, каждый бой — запись в журнал. Детерминирован: равный вход даёт равный исход (порядок входа — последний тай-брейк).
- **Low-level:** O(n^2) сравнений + RingBuffer журнала, без вербов хоста.
- **Cost:** без аллокаций; журнал — кольцо (старые бои вытесняются).
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — без аллокаций; журнал — кольцо (старые бои вытесняются).
- **Source:** —
- **Since:** —

## `dota::order_pipe::ArbitrateBatch`

```cpp
template <size_t Cap> BatchResult ArbitrateBatch(OrderCtx *ctxs, uint32_t n, const uint32_t *plugin_rank, uint32_t n_ranks, const Pin *pins, uint32_t n_pins, fn::RingBuffer<Conflict, Cap> &journal, uint64_t tick) noexcept {
```

- **What:** батч тика M-02 п.3 + M-06: сначала коалесценция движений за тик, затем арбитраж по (юнит, слот).
- **Low-level:** CoalesceMoves + Arbitrate, без вербов хоста.
- **Cost:** без аллокаций; журнал — кольцо (старые бои вытесняются).
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — без аллокаций; журнал — кольцо (старые бои вытесняются).
- **Source:** —
- **Since:** —

## `dota::order_pipe::RunOrderPipeline`

```cpp
template <size_t Cap> LinkFlow RunOrderPipeline(OrderCtx &ctx, PipeRunner<OrderCtx> &links, const PipeAuth &auth, const NormProbes &probes, DedupeWindow<Cap> *dedupe, uint64_t dedupe_window_ticks, float tick_dt = 1.0f / 30.0f) noexcept {
```

- **What:** единственный путь ордера в игру (M-02 п.2–4): стадии Validate → Normalize → Dedupe → Policy/UserGuard/Arbitrate/Commit. Звенья своей стадии бегут ДО встроенного шага стадии (кастомная логика участвует в стадии, а
- **Low-level:** слайсы RunStageSlice + ValidateOrder + NormalizeOrder + CheckFresh + DedupeOrder.
- **Cost:** O(звенья + окно дедупа), без аллокаций.
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — O(звенья + окно дедупа), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Saga::Run`

```cpp
Result Run() noexcept {
```

- **What:** прогнать шаги; при провале — компенсации завершённых в обратном порядке и Result{false, i, i}. Статусы шагов и узел обновляются.
- **Low-level:** развёртка tuple по индексу, без вербов сверх шагов.
- **Cost:** O(число шагов), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(число шагов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Saga::Node`

```cpp
SagaNode Node() const noexcept {
```

- **What:** узел саги для инспектора (M-08: «один узел»): сколько шагов всего и выполнено, где провал, итог. До первого Run — total с ok=false.
- **Low-level:** поля, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Saga::StatusAt`

```cpp
template <size_t I> OrderLife StatusAt() const noexcept {
```

- **What:** статус шага I после Run (Intent/Done/Failed) — точечный readout узла для инспектора.
- **Low-level:** поле tuple, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Saga::ResetSteps`

```cpp
template <size_t I> void ResetSteps() noexcept {
```

- **What:** сброс статусов шагов в Intent перед прогоном (внутреннее для Run).
- **Low-level:** развёртка tuple, без вербов.
- **Cost:** O(число шагов).
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(число шагов).
- **Source:** —
- **Since:** —

## `dota::order_pipe::Saga::RunAt`

```cpp
template <size_t I> Result RunAt() noexcept {
```

- **What:** рекурсивный прогон шагов начиная с I (внутреннее для Run).
- **Low-level:** развёртка tuple, без вербов сверх шагов.
- **Cost:** O(оставшиеся шаги), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(оставшиеся шаги), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Saga::CompensateDown`

```cpp
template <size_t I> uint32_t CompensateDown() noexcept {
```

- **What:** компенсации шагов [0, I) в обратном порядке (внутреннее для Run).
- **Low-level:** развёртка tuple, без вербов сверх comp.
- **Cost:** O(I), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(I), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::Saga`

```cpp
template <class... Steps> constexpr Saga<Steps...>::Saga(Steps... steps) noexcept : steps_(steps...) {} template <size_t Cap = 16> struct LatencyEstimator {
```

- **What:** собрать сагу из шагов (определение конструктора).
- **Low-level:** tuple, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::LatencyTable::Observe`

```cpp
void Observe(Enum::UnitOrder kind, Duration sample) noexcept {
```

- **What:** положить замер Sent→Acked для вида ордера (см. Observe).
- **Low-level:** скан слотов + Observe, без вербов хоста.
- **Cost:** O(Kinds), без аллокаций.
- **Thread:** любой (владелец синхронизирует сам).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(Kinds), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::LatencyTable::EstimateFor`

```cpp
fn::Estimate<Duration> EstimateFor(Enum::UnitOrder kind, float tick_hz = 30.0f) const noexcept {
```

- **What:** оценка задержки вида ордера (неизвестный вид — доверие 0).
- **Low-level:** скан слотов + LatencyEstimator::Estimate, без вербов.
- **Cost:** O(Kinds + Cap^2), без аллокаций.
- **Thread:** любой.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(Kinds + Cap^2), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::ApplyExpectedAck`

```cpp
template <size_t Cap> void ApplyExpectedAck(OrderCtx &ctx, const LatencyEstimator<Cap> &est, float tick_hz = 30.0f) noexcept {
```

- **What:** поставить ордеру ожидаемое время подтверждения (M-03) из оценки
- **Low-level:** LatencyEstimator::Estimate + поля, без вербов хоста.
- **Cost:** O(Cap^2), без аллокаций.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(Cap^2), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::NoteUserGuard`

```cpp
template <size_t Cap> void NoteUserGuard(OrderCtx &ctx, fn::RingBuffer<UserGuardDecision, Cap> &journal, UserGuardVerdict verdict, const char *note, uint32_t guard_plugin, const char *link_name = nullptr) noexcept {
```

- **What:** зафиксировать решение UserGuard по приказу игрока (M-04): запись в журнал (для панели и инспектора) + зеркало в тикет; Cancelled дополнительно снимает ордер через Stop(Vetoed). Вызывается звеном UserGuard-стадии (право kCapUserOrders уже проверено раннером) после его решения; guard_plugin и link_name — свои из декларации звена, а не автор ордера из ctx.
- **Low-level:** поля + Ticket::NoteFailed при отмене, без вербов хоста.
- **Cost:** O(1) + Push в кольцо, без аллокаций.
- **Thread:** игровой поток, фаза Commit.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток, фаза Commit.
- **Price:** Cheap — O(1) + Push в кольцо, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::order_pipe::UserGuardRepeat::Remember`

```cpp
void Remember(uint64_t pressed_key, uint64_t pressed_tick) noexcept {
```

- **What:** запомнить обработанное нажатие (звать после пропуска/решения).
- **Low-level:** три поля, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::UserGuardRepeat::ShouldBypass`

```cpp
bool ShouldBypass(uint64_t pressed_key, uint64_t now_tick, uint64_t window_ticks) const noexcept {
```

- **What:** та же команда в окне — пропустить мимо UserGuard (true); чужая команда или окно вышло — обычная проверка (false).
- **Low-level:** сравнение ключа и тиков, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::EngineLimitDecl`

```cpp
inline LinkDecl<OrderCtx> EngineLimitDecl( LinkFlow (*fn)(OrderCtx &ctx, Next<OrderCtx> next) noexcept) noexcept {
```

- **What:** каноническая декларация звена лимита движка (M-09): хост кладёт её с собственной fn последним в стадию Commit; не-хосту AuthorizeOrderLinks и RunPipeChecked отказывают (NeedHost/Denied), снять звено нельзя.
- **Low-level:** заполнение полей LinkDecl, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой (вызывается один раз при загрузке хоста).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::order_pipe::EngineLimitWindow::Admit`

```cpp
bool Admit(OrderTier tier, uint64_t tick) noexcept {
```

- **What:** влезет ли ордер тира в текущее окно (да — счётчик растёт).
- **Low-level:** сравнение тиков и счётчика, без вербов хоста.
- **Cost:** ноль.
- **Thread:** игровой.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).