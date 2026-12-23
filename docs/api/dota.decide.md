# API: `sdk/include/dota/decide.hpp`

## `dota::decide::Board::Publish`

```cpp
template <typename F> void Publish(const typename F::Value &v, Pub p) noexcept {
```

- **What:** What: записать факт типа F (необъявленный тип не соберётся).
- **Low-level:** Low-level: запись слота, вербов нет.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: только стадия восприятия/решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** только стадия восприятия/решения своего тика.
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::Get`

```cpp
template <typename F> fn::Option<typename F::Value> Get(float now) const noexcept {
```

- **What:** What: живое значение факта (пусто, если не писали или протух).
- **Low-level:** Low-level: чтение слота + DecayConf, вербов нет.
- **Cost:** Cost: O(1), копия значения в Option.
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1), копия значения в Option.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::Confidence`

```cpp
template <typename F> float Confidence(float now) const noexcept {
```

- **What:** What: текущая уверенность факта с учётом устаревания (0 — нет/протух).
- **Low-level:** Low-level: чтение слота + DecayConf, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::Expired`

```cpp
template <typename F> bool Expired(float now) const noexcept {
```

- **What:** What: протух ли факт (не писали либо уверенность не выше kMinConf).
- **Low-level:** Low-level: чтение слота + DecayConf, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: любая стадия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::SourceOf`

```cpp
template <typename F> Source SourceOf() const noexcept {
```

- **What:** What: кем записан факт (источник последней публикации; валиден What: только если факт жив — см. has у MetaAt/MetaOf, иначе мусор).
- **Low-level:** Low-level: чтение слота, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: любая стадия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::UpdatedAt`

```cpp
template <typename F> float UpdatedAt() const noexcept {
```

- **What:** What: время последней публикации факта (валидно только для живого What: факта; фильтр «что изменилось после T» — поверх MetaAt).
- **Low-level:** Low-level: чтение слота, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: любая стадия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::FactCount`

```cpp
size_t FactCount() const noexcept { return sizeof...(Fs); }
```

- **What:** What: число фактов доски (порядок объявления — порядок обхода).
- **Low-level:** Low-level: sizeof...(Fs), вербов нет.
- **Cost:** Cost: нет (константа сборки).
- **Thread:** Thread: любая. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет (константа сборки).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::MetaAt`

```cpp
FactMeta MetaAt(size_t i, float now) const noexcept {
```

- **What:** What: метаданные i-го факта (порядок объявления; детерминировано; What: вне диапазона — has=false с эхом запрошенного индекса).
- **Low-level:** Low-level: чтение слота, вербов нет.
- **Cost:** Cost: O(N) по числу фактов.
- **Thread:** Thread: любая стадия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(N) по числу фактов.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::MetaOf`

```cpp
private: template <typename F> FactMeta MetaOf(float now) const noexcept {
```

- **What:** What: метаданные одного факта по типу (для перечисления MetaAt).
- **Low-level:** Low-level: чтение слота + DecayConf, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: любая стадия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Board::MetaAtImpl`

```cpp
template <size_t... Is> FactMeta MetaAtImpl(size_t i, float now, std::index_sequence<Is...>) const noexcept {
```

- **What:** What: развернуть пакет фактов и взять i-й (первое совпадение индекса).
- **Low-level:** Low-level: fold по пакету, вербов нет.
- **Cost:** Cost: O(N) по числу фактов.
- **Thread:** Thread: любая стадия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(N) по числу фактов.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Choose`

```cpp
inline Pick Choose(const Scored *first, const Scored *last, ChooseCfg cfg) noexcept {
```

- **What:** What: выбор варианта (I-09): максимум оценки не ниже min_score; What: равенство — первому по порядку; гистерезис держит текущий, What: чей живой скор взят из opts этого тика (нет в opts либо ниже What: порога — удержать нечего, побеждает лучший; stale current_score What: из cfg игнорируется, иначе держится уже мёртвый вариант).
- **Low-level:** Low-level: два линейных прохода по массиву автора, вербов нет.
- **Cost:** Cost: O(N) без аллокаций.
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(N) без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::OrderBuf::Push`

```cpp
bool Push(const Order &o) noexcept {
```

- **What:** What: добавить заявку (false — очередь полна).
- **Low-level:** Low-level: запись в массив, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::OrderBuf::Size`

```cpp
size_t Size() const noexcept { return n_; }
```

- **What:** What: число заявок в очереди.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: любая стадия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::OrderBuf::At`

```cpp
const Order &At(size_t i) const noexcept {
```

- **What:** What: i-я заявка (порядок предложений решения).
- **Low-level:** Low-level: индекс в массив, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия ордеров своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия ордеров своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::OrderBuf::Clear`

```cpp
void Clear() noexcept { n_ = 0; }
```

- **What:** What: очистить очередь (после Flush или отмены плана).
- **Low-level:** Low-level: сброс счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::PerceiveCtx::Publish`

```cpp
template <typename F> void Publish(const typename F::Value &v, float conf, float ttl, Source s = Source::Perceive) noexcept {
```

- **What:** What: опубликовать факт (источник по умолчанию — восприятие).
- **Low-level:** Low-level: Board::Publish, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия восприятия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия восприятия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::PerceiveCtx::Now`

```cpp
float Now() const noexcept { return now_; }
```

- **What:** What: время тика, для которого собираются факты.
- **Low-level:** Low-level: чтение поля, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: стадия восприятия своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия восприятия своего тика.
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::DecideCtx::Get`

```cpp
template <typename F> fn::Option<typename F::Value> Get() const noexcept {
```

- **What:** What: живое значение факта (пусто — нет или протух).
- **Low-level:** Low-level: Board::Get, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::DecideCtx::Confidence`

```cpp
template <typename F> float Confidence() const noexcept {
```

- **What:** What: уверенность факта с учётом устаревания.
- **Low-level:** Low-level: Board::Confidence, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::DecideCtx::SourceOf`

```cpp
template <typename F> Source SourceOf() const noexcept {
```

- **What:** What: кем записан факт (запрос по источнику — поверх MetaAt доски).
- **Low-level:** Low-level: Board::SourceOf, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::DecideCtx::UpdatedAt`

```cpp
template <typename F> float UpdatedAt() const noexcept {
```

- **What:** What: время последней публикации факта.
- **Low-level:** Low-level: Board::UpdatedAt, вербов нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::DecideCtx::Now`

```cpp
float Now() const noexcept { return now_; }
```

- **What:** What: время тика, для которого принимается решение.
- **Low-level:** Low-level: чтение поля, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::DecideCtx::Propose`

```cpp
bool Propose(const Order &o) noexcept { return out_->Push(o); }
```

- **What:** What: предложить приказ (единственный выход стадии решения).
- **Low-level:** Low-level: OrderBuf::Push, вербов хоста нет.
- **Cost:** Cost: O(1).
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::decide::Flush`

```cpp
template <typename Emit> void Flush(OrderBuf &buf, Emit emit) noexcept {
```

- **What:** What: слить очередь заявок в вербы через колбэк вызывателя (единственная What: точка выхода в игру; очередь чистится всегда, даже при пустой).
- **Low-level:** Low-level: вызовы emit по порядку + Clear; сами вербы — в emit.
- **Cost:** Cost: O(N) вызовов emit, без аллокаций.
- **Thread:** Thread: стадия ордеров игрового тика (эмиттер обязан быть noexcept). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** стадия ордеров игрового тика (эмиттер обязан быть noexcept).
- **Price:** O(N) вызовов emit, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::decide::ObserveFoes`

```cpp
template <typename B> void ObserveFoes(PerceiveCtx<B> &ctx, CHero me, Distance max_dist, float ttl_secs = 2.0f) noexcept {
```

- **What:** What: восприятие (I-04): видимые враги -> факты; невидимые протухают What: сами по ttl (последнее известное + падающая уверенность = оценка); What: без состоявшегося восприятия (битый me) ничего не публикуется.
- **Low-level:** Low-level: Entities::Heroes + DistanceTo/HealthPct/Pos (схема, не RVA).
- **Cost:** Cost: O(H) по числу героев, без аллокаций.
- **Thread:** Thread: стадия восприятия игрового тика (чтение мира). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** стадия восприятия игрового тика (чтение мира).
- **Price:** O(H) по числу героев, без аллокаций.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).