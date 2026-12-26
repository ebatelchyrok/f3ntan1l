# API: `sdk/include/dota/forms.hpp`

## `dota::Changed::Any`

```cpp
static bool Any(uint32_t since_tick, std::span<const uint32_t> cell_ticks, size_t rows) noexcept {
```

- **What:** true, когда хотя бы одна строка колонки изменилась после since_tick.
- **Low-level:** 
- **Cost:** O(rows), без аллокаций.
- **Thread:** любой; таблица и число строк — от вызывающего.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(rows), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::Changed::Rows`

```cpp
static size_t Rows(uint32_t since_tick, std::span<const uint32_t> cell_ticks, size_t rows, std::span<uint32_t> out) noexcept {
```

- **What:** строки колонки, изменившиеся после since_tick, по возрастанию.
- **Low-level:** 
- **Cost:** O(rows), пишет не больше out.size() индексов.
- **Thread:** любой; таблица и число строк — от вызывающего.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(rows), пишет не больше out.size() индексов.
- **Source:** —
- **Since:** —

## `dota::Added::Rows`

```cpp
static size_t Rows(const SoAEntityView &prev, const SoAEntityView &cur, std::span<uint32_t> out) noexcept {
```

- **What:** строки cur, чьих handle нет в prev (появились/сдвинулись внутрь).
- **Low-level:** 
- **Cost:** O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
- **Thread:** любой; виды должны пережить вызов.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
- **Source:** —
- **Since:** —

## `dota::Removed::Rows`

```cpp
static size_t Rows(const SoAEntityView &prev, const SoAEntityView &cur, std::span<uint32_t> out) noexcept {
```

- **What:** строки prev, чьих handle нет в cur (индексы относятся к prev).
- **Low-level:** 
- **Cost:** O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
- **Thread:** любой; виды должны пережить вызов.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
- **Source:** —
- **Since:** —

## `dota::forms::Effect::Poll`

```cpp
bool Poll() {
```

- **What:** выполнить тело, если зависимости грязные (первый Poll — всегда).
- **Low-level:** 
- **Cost:** O(зависимостей) когда чисто; цена тела на грязи; без аллокаций.
- **Thread:** owning thread; тело бежит инлайн на вызывающем.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(зависимостей) когда чисто; цена тела на грязи; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::Effect::Runs`

```cpp
size_t Runs() const noexcept { return runs_; }
```

- **What:** сколько раз тело реально выполнялось.
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::Effect::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::Effect::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::Elm::State`

```cpp
using UpdateFn = State (*)(const State &, const Msg &, Cmd *, size_t, size_t *) noexcept;
```

- **What:** чистая функция обновления (заполняет до cap команд, n — сколько).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** любая (ветвь мира или игровой поток); побочных эффектов нет.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::Elm::Dispatch`

```cpp
bool Dispatch(const Msg &msg) {
```

- **What:** применить сообщение: новое состояние + команды этого шага.
- **Low-level:** 
- **Cost:** цена Update + O(cmds) копий; без аллокаций.
- **Thread:** ветвь мира или игровой поток (команды исполняются позже). Update обязано вернуть n <= kMaxCmds; превышение упирается в FN_ASSERT (с clamp как страховкой) и видно в трассу через счётчик команд ниже.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — цена Update + O(cmds) копий; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::Elm::Execute`

```cpp
template <typename Exec> size_t Execute(Exec &&exec) {
```

- **What:** исполнить команды последнего шага на игровом потоке и сбросить их.
- **Low-level:** 
- **Cost:** O(cmds) копий + O(cmds) вызовов exec; без аллокаций.
- **Thread:** игровой поток (только здесь команды касаются мира).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — O(cmds) копий + O(cmds) вызовов exec; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::Elm::Get`

```cpp
const State &Get() const noexcept { return state_; }
```

- **What:** текущее состояние (читать после Dispatch для табличных тестов).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::Elm::Cmds`

```cpp
std::span<const Cmd> Cmds() const noexcept {
```

- **What:** команды последнего шага (до Execute).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::Elm::Seq`

```cpp
uint32_t Seq() const noexcept { return seq_; }
```

- **What:** порядковый номер последнего шага (детерминизм на записи).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::Elm::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::Elm::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::Send`

```cpp
bool Send(const Key &key, const Msg &msg) {
```

- **What:** положить сообщение актору key (первое сообщение создаёт слот).
- **Low-level:** 
- **Cost:** O(kSlots) сравнений + O(1) push; без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(kSlots) сравнений + O(1) push; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::Release`

```cpp
bool Release(const Key &key) noexcept {
```

- **What:** освободить слот key вместе с непрочитанной почтой.
- **Low-level:** 
- **Cost:** O(kSlots); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(kSlots); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::Pump`

```cpp
size_t Pump(size_t max_messages) {
```

- **What:** обработать до max_messages сообщений, строго по одному.
- **Low-level:** 
- **Cost:** O(сообщений * kSlots); без аллокаций и блокировок.
- **Thread:** owning thread; обработчик бежит инлайн на вызывающем.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(сообщений * kSlots); без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::Pending`

```cpp
size_t Pending() const noexcept {
```

- **What:** непрочитанные сообщения во всех слотах.
- **Low-level:** 
- **Cost:** O(kSlots).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kSlots).
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::Handled`

```cpp
size_t Handled() const noexcept { return handled_; }
```

- **What:** сколько сообщений реально обработано.
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::Dropped`

```cpp
size_t Dropped() const noexcept { return dropped_; }
```

- **What:** сколько Send отброшено (ящик полон или нет слотов).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::Busy`

```cpp
bool Busy() const noexcept { return busy_; }
```

- **What:** идёт ли обработка прямо сейчас (реентрантность запрещена).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::ActorTable::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::AddNode`

```cpp
size_t AddNode(EvalFn eval, const size_t *inputs, size_t n_inputs) {
```

- **What:** вычислимый узел над более ранними индексами (DAG по построению).
- **Low-level:** 
- **Cost:** O(входов); без аллокаций.
- **Thread:** owning thread (построение до первого Run).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(входов); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::SetSource`

```cpp
bool SetSource(size_t idx, T v) {
```

- **What:** новое значение источника (грязнит зависимых к следующему Run).
- **Low-level:** 
- **Cost:** O(1); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::Run`

```cpp
size_t Run() {
```

- **What:** пересчитать грязные узлы по уровням (независимые — пачкой уровня).
- **Low-level:** 
- **Cost:** O(узлов * входов) + цена eval грязных; без аллокаций.
- **Thread:** owning thread (уровни независимы — хост может распараллелить).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлов * входов) + цена eval грязных; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::Value`

```cpp
const T &Value(size_t idx) const noexcept {
```

- **What:** текущее значение узла (источника или вычисленного).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::LevelOf`

```cpp
uint8_t LevelOf(size_t idx) const noexcept {
```

- **What:** уровень узла в DAG (источники — 0; один уровень — параллельно).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::NodesAtLevel`

```cpp
size_t NodesAtLevel(uint8_t level, std::span<size_t> out) const noexcept {
```

- **What:** индексы вычислимых узлов уровня level (пачка для хостовой параллелизации; источники пропускаются — у них нет eval).
- **Low-level:** 
- **Cost:** O(узлов), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::MaxLevel`

```cpp
uint8_t MaxLevel() const noexcept { return max_level_; }
```

- **What:** максимальный уровень графа (число пачек минус один).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::Size`

```cpp
size_t Size() const noexcept { return n_; }
```

- **What:** число узлов в графе.
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::Recomputed`

```cpp
size_t Recomputed() const noexcept { return recomputed_; }
```

- **What:** сколько пересчётов выполнено за жизнь графа.
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::forms::DataGraph::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** 
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).