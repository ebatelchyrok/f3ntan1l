# API: `sdk/include/dota/forms.hpp`

## `dota::Changed::Any`

```cpp
static bool Any(uint32_t since_tick, std::span<const uint32_t> cell_ticks, size_t rows) noexcept {
```

- **What:** What: true, когда хотя бы одна строка колонки изменилась после since_tick.
- **Low-level:** Low-level: линейный проход с IsChanged по tick-таблице, без вербов.
- **Cost:** Cost: O(rows), без аллокаций.
- **Thread:** Thread: любой; таблица и число строк — от вызывающего. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(rows), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::Changed::Rows`

```cpp
static size_t Rows(uint32_t since_tick, std::span<const uint32_t> cell_ticks, size_t rows, std::span<uint32_t> out) noexcept {
```

- **What:** What: строки колонки, изменившиеся после since_tick, по возрастанию.
- **Low-level:** Low-level: ChangedRows по tick-таблице, без вербов.
- **Cost:** Cost: O(rows), пишет не больше out.size() индексов.
- **Thread:** Thread: любой; таблица и число строк — от вызывающего. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(rows), пишет не больше out.size() индексов.
- **Source:** —
- **Since:** build 11300839

## `dota::Added::Rows`

```cpp
static size_t Rows(const SoAEntityView &prev, const SoAEntityView &cur, std::span<uint32_t> out) noexcept {
```

- **What:** What: строки cur, чьих handle нет в prev (появились/сдвинулись внутрь).
- **Low-level:** Low-level: CountAdded по handle-идентичности, без вербов.
- **Cost:** Cost: O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
- **Thread:** Thread: любой; виды должны пережить вызов. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
- **Source:** —
- **Since:** build 11300839

## `dota::Removed::Rows`

```cpp
static size_t Rows(const SoAEntityView &prev, const SoAEntityView &cur, std::span<uint32_t> out) noexcept {
```

- **What:** What: строки prev, чьих handle нет в cur (индексы относятся к prev).
- **Low-level:** Low-level: CountRemoved по handle-идентичности, без вербов.
- **Cost:** Cost: O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
- **Thread:** Thread: любой; виды должны пережить вызов. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Effect::Poll`

```cpp
bool Poll() {
```

- **What:** What: выполнить тело, если зависимости грязные (первый Poll — всегда).
- **Low-level:** Low-level: проверка ObserverFrame, затем один вызов тела; запись в Node.
- **Cost:** Cost: O(зависимостей) когда чисто; цена тела на грязи; без аллокаций.
- **Thread:** Thread: owning thread; тело бежит инлайн на вызывающем. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(зависимостей) когда чисто; цена тела на грязи; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Effect::Runs`

```cpp
size_t Runs() const noexcept { return runs_; }
```

- **What:** What: сколько раз тело реально выполнялось.
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Effect::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** What: число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** Low-level: чтение счётчика узла, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Effect::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** What: всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** Low-level: чтение счётчика узла, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Elm::State`

```cpp
using UpdateFn = State (*)(const State &, const Msg &, Cmd *, size_t, size_t *) noexcept;
```

- **What:** What: чистая функция обновления (заполняет до cap команд, n — сколько).
- **Low-level:** Low-level: указатель, без вербов (внутри — только чтение аргументов).
- **Cost:** Cost: нет.
- **Thread:** Thread: любая (ветвь мира или игровой поток); побочных эффектов нет. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Elm::Dispatch`

```cpp
bool Dispatch(const Msg &msg) {
```

- **What:** What: применить сообщение: новое состояние + команды этого шага.
- **Low-level:** Low-level: один вызов Update, копии команд в слот; запись в Node.
- **Cost:** Cost: цена Update + O(cmds) копий; без аллокаций.
- **Thread:** Thread: ветвь мира или игровой поток (команды исполняются позже). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** цена Update + O(cmds) копий; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Elm::Execute`

```cpp
template <typename Exec> size_t Execute(Exec &&exec) {
```

- **What:** What: исполнить команды последнего шага на игровом потоке и сбросить их.
- **Low-level:** Low-level: копия команд в локальный слот, по одному вызову exec,
- **Cost:** Cost: O(cmds) копий + O(cmds) вызовов exec; без аллокаций.
- **Thread:** Thread: игровой поток (только здесь команды касаются мира). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(cmds) копий + O(cmds) вызовов exec; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Elm::Get`

```cpp
const State &Get() const noexcept { return state_; }
```

- **What:** What: текущее состояние (читать после Dispatch для табличных тестов).
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Elm::Cmds`

```cpp
std::span<const Cmd> Cmds() const noexcept {
```

- **What:** What: команды последнего шага (до Execute).
- **Low-level:** Low-level: вид на слот, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Elm::Seq`

```cpp
uint32_t Seq() const noexcept { return seq_; }
```

- **What:** What: порядковый номер последнего шага (детерминизм на записи).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Elm::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** What: число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** Low-level: чтение счётчика узла, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::Elm::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** What: всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** Low-level: чтение счётчика узла, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::Send`

```cpp
bool Send(const Key &key, const Msg &msg) {
```

- **What:** What: положить сообщение актору key (первое сообщение создаёт слот).
- **Low-level:** Low-level: линейный поиск слота + Mailbox::TryPush, без вербов.
- **Cost:** Cost: O(kSlots) сравнений + O(1) push; без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kSlots) сравнений + O(1) push; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::Release`

```cpp
bool Release(const Key &key) noexcept {
```

- **What:** What: освободить слот key вместе с непрочитанной почтой.
- **Low-level:** Low-level: сброс флага и очереди, без вербов.
- **Cost:** Cost: O(kSlots); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kSlots); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::Pump`

```cpp
size_t Pump(size_t max_messages) {
```

- **What:** What: обработать до max_messages сообщений, строго по одному.
- **Low-level:** Low-level: цикл по слотам, по одному TryPop + вызов обработчика; запись
- **Cost:** Cost: O(сообщений * kSlots); без аллокаций и блокировок.
- **Thread:** Thread: owning thread; обработчик бежит инлайн на вызывающем. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(сообщений * kSlots); без аллокаций и блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::Pending`

```cpp
size_t Pending() const noexcept {
```

- **What:** What: непрочитанные сообщения во всех слотах.
- **Low-level:** Low-level: сумма Size, без вербов.
- **Cost:** Cost: O(kSlots).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kSlots).
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::Handled`

```cpp
size_t Handled() const noexcept { return handled_; }
```

- **What:** What: сколько сообщений реально обработано.
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::Dropped`

```cpp
size_t Dropped() const noexcept { return dropped_; }
```

- **What:** What: сколько Send отброшено (ящик полон или нет слотов).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::Busy`

```cpp
bool Busy() const noexcept { return busy_; }
```

- **What:** What: идёт ли обработка прямо сейчас (реентрантность запрещена).
- **Low-level:** Low-level: чтение флага, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** What: число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** Low-level: чтение счётчика узла, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::ActorTable::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** What: всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** Low-level: чтение счётчика узла, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::AddNode`

```cpp
size_t AddNode(EvalFn eval, const size_t *inputs, size_t n_inputs) {
```

- **What:** What: вычислимый узел над более ранними индексами (DAG по построению).
- **Low-level:** Low-level: append + уровень 1 + max(уровни входов), без вербов.
- **Cost:** Cost: O(входов); без аллокаций.
- **Thread:** Thread: owning thread (построение до первого Run). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(входов); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::SetSource`

```cpp
bool SetSource(size_t idx, T v) {
```

- **What:** What: новое значение источника (грязнит зависимых к следующему Run).
- **Low-level:** Low-level: сравнение, копия и бамп версии, без вербов.
- **Cost:** Cost: O(1); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::Run`

```cpp
size_t Run() {
```

- **What:** What: пересчитать грязные узлы по уровням (независимые — пачкой уровня).
- **Low-level:** Low-level: проход по индексам (индексы растут с уровнем), один вызов
- **Cost:** Cost: O(узлов * входов) + цена eval грязных; без аллокаций.
- **Thread:** Thread: owning thread (уровни независимы — хост может распараллелить). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(узлов * входов) + цена eval грязных; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::Value`

```cpp
const T &Value(size_t idx) const noexcept {
```

- **What:** What: текущее значение узла (источника или вычисленного).
- **Low-level:** Low-level: чтение поля, без вербов; чужой индекс (включая kBad после
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::LevelOf`

```cpp
uint8_t LevelOf(size_t idx) const noexcept {
```

- **What:** What: уровень узла в DAG (источники — 0; один уровень — параллельно).
- **Low-level:** Low-level: чтение поля, без вербов; чужой индекс — FN_ASSERT.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::NodesAtLevel`

```cpp
size_t NodesAtLevel(uint8_t level, std::span<size_t> out) const noexcept {
```

- **What:** What: индексы вычислимых узлов уровня level (пачка для хостовой
- **Low-level:** Low-level: линейный проход, пишет не больше out.size().
- **Cost:** Cost: O(узлов), без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(узлов), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::MaxLevel`

```cpp
uint8_t MaxLevel() const noexcept { return max_level_; }
```

- **What:** What: максимальный уровень графа (число пачек минус один).
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::Size`

```cpp
size_t Size() const noexcept { return n_; }
```

- **What:** What: число узлов в графе.
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::Recomputed`

```cpp
size_t Recomputed() const noexcept { return recomputed_; }
```

- **What:** What: сколько пересчётов выполнено за жизнь графа.
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** What: число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** Low-level: чтение счётчика узла, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::forms::DataGraph::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** What: всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** Low-level: чтение счётчика узла, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).