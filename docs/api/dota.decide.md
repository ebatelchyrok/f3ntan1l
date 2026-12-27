# API: `sdk/include/dota/decide.hpp`

## `dota::decide::Board::Publish`

```cpp
template <typename F> void Publish(const typename F::Value &v, Pub p) noexcept {
```

- **What:** записать факт типа F (необъявленный тип не соберётся).
- **Low-level:** запись слота, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** только стадия восприятия/решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** только стадия восприятия/решения своего тика.
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::decide::Board::Get`

```cpp
template <typename F> fn::Option<typename F::Value> Get(float now) const noexcept {
```

- **What:** живое значение факта (пусто, если не писали или протух).
- **Low-level:** чтение слота + DecayConf, вербов нет.
- **Cost:** O(1), копия значения в Option.
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1), копия значения в Option.
- **Source:** —
- **Since:** —

## `dota::decide::Board::Confidence`

```cpp
template <typename F> float Confidence(float now) const noexcept {
```

- **What:** текущая уверенность факта с учётом устаревания (0 — нет/протух).
- **Low-level:** чтение слота + DecayConf, вербов нет.
- **Cost:** O(1).
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::Board::Expired`

```cpp
template <typename F> bool Expired(float now) const noexcept {
```

- **What:** протух ли факт (не писали либо уверенность не выше kMinConf).
- **Low-level:** чтение слота + DecayConf, вербов нет.
- **Cost:** O(1).
- **Thread:** любая стадия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::Board::SourceOf`

```cpp
template <typename F> Source SourceOf() const noexcept {
```

- **What:** кем записан факт (источник последней публикации; валиден
- **Low-level:** чтение слота, вербов нет.
- **Cost:** O(1).
- **Thread:** любая стадия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::Board::UpdatedAt`

```cpp
template <typename F> float UpdatedAt() const noexcept {
```

- **What:** время последней публикации факта (валидно только для живого
- **Low-level:** чтение слота, вербов нет.
- **Cost:** O(1).
- **Thread:** любая стадия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::Board::FactCount`

```cpp
size_t FactCount() const noexcept { return sizeof...(Fs); }
```

- **What:** число фактов доски (порядок объявления — порядок обхода).
- **Low-level:** sizeof...(Fs), вербов нет.
- **Cost:** нет (константа сборки).
- **Thread:** любая.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет (константа сборки).
- **Source:** —
- **Since:** —

## `dota::decide::Board::MetaAt`

```cpp
FactMeta MetaAt(size_t i, float now) const noexcept {
```

- **What:** метаданные i-го факта (порядок объявления; детерминировано;
- **Low-level:** чтение слота, вербов нет.
- **Cost:** O(N) по числу фактов.
- **Thread:** любая стадия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(N) по числу фактов.
- **Source:** —
- **Since:** —

## `dota::decide::Board::MetaOf`

```cpp
private: template <typename F> FactMeta MetaOf(float now) const noexcept {
```

- **What:** метаданные одного факта по типу (для перечисления MetaAt).
- **Low-level:** чтение слота + DecayConf, вербов нет.
- **Cost:** O(1).
- **Thread:** любая стадия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::Board::MetaAtImpl`

```cpp
template <size_t... Is> FactMeta MetaAtImpl(size_t i, float now, std::index_sequence<Is...>) const noexcept {
```

- **What:** развернуть пакет фактов и взять i-й (первое совпадение индекса).
- **Low-level:** fold по пакету, вербов нет.
- **Cost:** O(N) по числу фактов.
- **Thread:** любая стадия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** O(N) по числу фактов.
- **Source:** —
- **Since:** —

## `dota::decide::Choose`

```cpp
inline Pick Choose(const Scored *first, const Scored *last, ChooseCfg cfg) noexcept {
```

- **What:** выбор варианта (I-09): максимум оценки не ниже min_score;
- **Low-level:** два линейных прохода по массиву автора, вербов нет.
- **Cost:** O(N) без аллокаций.
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** Cheap — O(N) без аллокаций.
- **Source:** —
- **Since:** —

## `dota::decide::OrderBuf::Push`

```cpp
bool Push(const Order &o) noexcept {
```

- **What:** добавить заявку (false — очередь полна).
- **Low-level:** запись в массив, вербов нет.
- **Cost:** O(1).
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::OrderBuf::Size`

```cpp
size_t Size() const noexcept { return n_; }
```

- **What:** число заявок в очереди.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** любая стадия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любая стадия своего тика.
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::decide::OrderBuf::At`

```cpp
const Order &At(size_t i) const noexcept {
```

- **What:** i-я заявка (порядок предложений решения).
- **Low-level:** индекс в массив, вербов нет.
- **Cost:** O(1).
- **Thread:** стадия ордеров своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия ордеров своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::OrderBuf::Clear`

```cpp
void Clear() noexcept { n_ = 0; }
```

- **What:** очистить очередь (после Flush или отмены плана).
- **Low-level:** сброс счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::decide::PerceiveCtx::Publish`

```cpp
template <typename F> void Publish(const typename F::Value &v, float conf, float ttl, Source s = Source::Perceive) noexcept {
```

- **What:** опубликовать факт (источник по умолчанию — восприятие).
- **Low-level:** Board::Publish, вербов нет.
- **Cost:** O(1).
- **Thread:** стадия восприятия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия восприятия своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::PerceiveCtx::Now`

```cpp
float Now() const noexcept { return now_; }
```

- **What:** время тика, для которого собираются факты.
- **Low-level:** чтение поля, вербов нет.
- **Cost:** нет.
- **Thread:** стадия восприятия своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия восприятия своего тика.
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::decide::DecideCtx::Get`

```cpp
template <typename F> fn::Option<typename F::Value> Get() const noexcept {
```

- **What:** живое значение факта (пусто — нет или протух).
- **Low-level:** Board::Get, вербов нет.
- **Cost:** O(1).
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::DecideCtx::Confidence`

```cpp
template <typename F> float Confidence() const noexcept {
```

- **What:** уверенность факта с учётом устаревания.
- **Low-level:** Board::Confidence, вербов нет.
- **Cost:** O(1).
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::DecideCtx::SourceOf`

```cpp
template <typename F> Source SourceOf() const noexcept {
```

- **What:** кем записан факт (запрос по источнику — поверх MetaAt доски).
- **Low-level:** Board::SourceOf, вербов нет.
- **Cost:** O(1).
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::DecideCtx::UpdatedAt`

```cpp
template <typename F> float UpdatedAt() const noexcept {
```

- **What:** время последней публикации факта.
- **Low-level:** Board::UpdatedAt, вербов нет.
- **Cost:** O(1).
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::DecideCtx::Now`

```cpp
float Now() const noexcept { return now_; }
```

- **What:** время тика, для которого принимается решение.
- **Low-level:** чтение поля, вербов нет.
- **Cost:** нет.
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::decide::DecideCtx::Propose`

```cpp
bool Propose(const Order &o) noexcept { return out_->Push(o); }
```

- **What:** предложить приказ (единственный выход стадии решения).
- **Low-level:** OrderBuf::Push, вербов хоста нет.
- **Cost:** O(1).
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::decide::Flush`

```cpp
template <typename Emit> void Flush(OrderBuf &buf, Emit emit) noexcept {
```

- **What:** слить очередь заявок в вербы через колбэк вызывателя (единственная
- **Low-level:** вызовы emit по порядку + Clear; сами вербы — в emit.
- **Cost:** O(N) вызовов emit, без аллокаций.
- **Thread:** стадия ордеров игрового тика (эмиттер обязан быть noexcept).
- **Unit:** —
- **Thread level:** Game
- **Phase:** стадия ордеров игрового тика (эмиттер обязан быть noexcept).
- **Price:** Costly — O(N) вызовов emit, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::decide::ObserveFoes`

```cpp
template <typename B> void ObserveFoes(PerceiveCtx<B> &ctx, CHero me, Distance max_dist, float ttl_secs = 2.0f) noexcept {
```

- **What:** восприятие (I-04): видимые враги -> факты; невидимые протухают
- **Low-level:** Entities::Heroes + DistanceTo/HealthPct/Pos (схема, не RVA).
- **Cost:** O(H) по числу героев, без аллокаций.
- **Thread:** стадия восприятия игрового тика (чтение мира).
- **Unit:** —
- **Thread level:** Game
- **Phase:** стадия восприятия игрового тика (чтение мира).
- **Price:** Cheap — O(H) по числу героев, без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).