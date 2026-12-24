# API: `sdk/include/fn/bt.hpp`

## `fn::bt::BrickStatus`

```cpp
using LeafFn = BrickStatus (*)(void *ctx, float now_sec, float dt_sec) noexcept;
```

- **What:** What: действие листа (вызывается из Tick вызывающего).
- **Low-level:** Low-level: указатель плагина, без вербов хоста.
- **Cost:** вызов плагина, без аллокаций.
- **Thread:** поток Tick (Game или Worker — где тикает вызывающий).
- **Unit:** —
- **Thread level:** Any
- **Phase:** поток Tick (Game или Worker — где тикает вызывающий).
- **Price:** Costly — вызов плагина, без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::TypeKey`

```cpp
template <typename Tag, typename T> constexpr Key<T> TypeKey() noexcept {
```

- **What:** What: ключ из типа-тэга (ид без строк: TypeId<Tag>()).
- **Low-level:** Low-level: TypeId, без вербов.
- **Cost:** нет.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::bt::Board::Get`

```cpp
template <typename T> fn::Option<T> Get(Key<T> key) const noexcept {
```

- **What:** What: прочитать слот (пусто — ключа нет).
- **Low-level:** Low-level: линейный скан id, без вербов.
- **Cost:** O(слоты), без аллокаций.
- **Thread:** owning thread доски.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(слоты), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Board::Set`

```cpp
template <typename T> bool Set(Key<T> key, T value) noexcept {
```

- **What:** What: записать слот (false — нет места; старое значение затирается).
- **Low-level:** Low-level: скан + Push/перезапись, без вербов.
- **Cost:** O(слоты), без аллокаций.
- **Thread:** owning thread доски.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(слоты), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Board::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: сбросить все слоты (дерево начинает с чистой доски).
- **Low-level:** Low-level: Clear трёх векторов, без вербов.
- **Cost:** O(слоты).
- **Thread:** owning thread доски.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(слоты).
- **Source:** —
- **Since:** —

## `fn::bt::Board::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** What: число занятых слотов (диагностика переполнения доской).
- **Low-level:** Low-level: сумма Size, без вербов.
- **Cost:** нет.
- **Thread:** owning thread доски.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::bt::ComputeSpecId`

```cpp
inline uint64_t ComputeSpecId(const NodeDesc *nodes, uint16_t n) noexcept {
```

- **What:** What: FNV-свёртка спеки (привязка снимка к статике; смена спеки = сброс).
- **Low-level:** Low-level: HashCombine над полями дескрипторов, без вербов.
- **Cost:** O(узлы), без аллокаций.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Validate`

```cpp
bool Validate() const noexcept {
```

- **What:** What: структурная проверка спеки (диапазоны, арности, счётчики,
- **Low-level:** Low-level: сканы массива + итеративный DFS, без вербов.
- **Cost:** O(узлы^2), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлы^2), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::SpecId`

```cpp
uint64_t SpecId() const noexcept { return spec_id_; }
```

- **What:** What: FNV-свёртка спеки (привязка снимков и дампов).
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Trace`

```cpp
fn::Node &Trace() noexcept { return node_; }
```

- **What:** What: трасса узла (общий формат Y-23; fn::AsTask(trace) ждёт дерево).
- **Low-level:** Low-level: доступ к Node, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Trace`

```cpp
const fn::Node &Trace() const noexcept { return node_; }
```

- **What:** What: трасса узла (константный доступ для инспектора).
- **Low-level:** Low-level: доступ к Node, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::BoardRef`

```cpp
Board &BoardRef() noexcept { return board_; }
```

- **What:** What: общая доска дерева (ключи плагина, значения перетиков).
- **Low-level:** Low-level: доступ к Board, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::BoardRef`

```cpp
const Board &BoardRef() const noexcept { return board_; }
```

- **What:** What: общая доска дерева (константный доступ).
- **Low-level:** Low-level: доступ к Board, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::NodeStatus`

```cpp
BrickStatus NodeStatus(uint16_t i) const noexcept {
```

- **What:** What: последний статус узла (живые статусы для инспектора U).
- **Low-level:** Low-level: чтение массива, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Reset`

```cpp
void Reset(uint16_t root) noexcept {
```

- **What:** What: сбросить поддерево в Idle (прерывание Running-ветви).
- **Low-level:** Low-level: рекурсия по детям, без вербов.
- **Cost:** O(поддерево), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поддерево), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Tick`

```cpp
BrickStatus Tick(uint16_t root, void *ctx, float now_sec, float dt_sec) noexcept {
```

- **What:** What: тикнуть дерево от корня (рекурсия по глубине, не по числу узлов).
- **Low-level:** Low-level: обход с хуками плагина, статусы в массивы, без вербов хоста.
- **Cost:** O(посещённые узлы) — обычно активная ветвь, без аллокаций.
- **Thread:** поток вызывающего (Game или Worker); своих потоков нет.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(посещённые узлы) — обычно активная ветвь, без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Save`

```cpp
bool Save(uint8_t *buf, size_t cap, size_t &out_n, uint16_t root = 0) const noexcept {
```

- **What:** What: сохранить рантайм в буфер вызывающего (перезагрузка K).
- **Low-level:** Low-level: ser::WriteMessage поверх reflect-агрегата, без вербов.
- **Cost:** O(узлы + слоты), два прохода; без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(узлы + слоты), два прохода; без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Restore`

```cpp
bool Restore(const uint8_t *buf, size_t n, uint16_t root, float now_sec) noexcept {
```

- **What:** What: восстановить рантайм (чужой/битый снимок — false, живой конфиг
- **Low-level:** Low-level: ser::ParseMessage + полная проверка до мутации, без вербов.
- **Cost:** O(узлы + слоты), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлы + слоты), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::WriteDot`

```cpp
template <size_t N> void WriteDot(fn::StrBuf<N> &sb) const noexcept {
```

- **What:** What: выгрузить схему в Graphviz dot (документация, Y: "одной командой").
- **Low-level:** Low-level: Append в StrBuf вызывающего, ид — десятичные, без вербов.
- **Cost:** O(узлы), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::WriteJson`

```cpp
template <typename Buf> void WriteJson(fn::JsonWriter<Buf> &w) const noexcept {
```

- **What:** What: выгрузить схему, рантайм и доску в JSON (инспектор U).
- **Low-level:** Low-level: JsonWriter вызывающего, без вербов.
- **Cost:** O(узлы + слоты + трасса), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлы + слоты + трасса), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Usable`

```cpp
private: bool Usable() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::bt::Tree::Note`

```cpp
void Note(uint16_t i, BrickStatus s, float now_sec, uint64_t reason) noexcept {
```

- **What:** What: записать смену статуса узла (Running — только корень/аборты).
- **Low-level:** Low-level: сравнение + SetStatus, без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::bt::Tree::ResetSubtree`

```cpp
void ResetSubtree(uint16_t i, float now_sec, uint64_t reason, uint16_t depth = 0) noexcept {
```

- **What:** What: сбросить поддерево (аборт Running-ветви условием).
- **Low-level:** Low-level: рекурсия по детям + запись Cancelled, без вербов.
- **Cost:** O(поддерево).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поддерево).
- **Source:** —
- **Since:** —

## `fn::bt::Tree::TickNode`

```cpp
BrickStatus TickNode(uint16_t i, void *ctx, float now_sec, float dt_sec, uint16_t depth = 0) noexcept {
```

- **What:** What: тикнуть узел (диспетч по Kind, рекурсия по глубине).
- **Low-level:** Low-level: switch + хуки плагина, без вербов хоста.
- **Cost:** O(поддерево), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поддерево), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::TickSequence`

```cpp
BrickStatus TickSequence(uint16_t i, void *ctx, float now_sec, float dt_sec, bool select, uint16_t depth = 0) noexcept {
```

- **What:** What: Sequence/Selector (память или реактивный с прерыванием).
- **Low-level:** Low-level: цикл по детям, сброс вытесненных, без вербов хоста.
- **Cost:** O(дети + сбросы), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дети + сбросы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::AbortRunning`

```cpp
void AbortRunning(uint16_t i, float now_sec) noexcept {
```

- **What:** What: сбросить всех Running-детей (решение Parallel принято).
- **Low-level:** Low-level: цикл + ResetSubtree, без вербов.
- **Cost:** O(дети), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дети), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::AbortSiblings`

```cpp
void AbortSiblings(uint16_t i, int16_t except, float now_sec) noexcept {
```

- **What:** What: сбросить Running-братьев (условие опередило работающую ветвь).
- **Low-level:** Low-level: цикл + ResetSubtree, без вербов.
- **Cost:** O(братья), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(братья), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::TickParallel`

```cpp
BrickStatus TickParallel(uint16_t i, void *ctx, float now_sec, float dt_sec, uint16_t depth = 0) noexcept {
```

- **What:** What: Parallel (всех детей каждый тик; успех при succ>=need; Idle или
- **Low-level:** Low-level: цикл по детям, сброс остальных по решению, без вербов.
- **Cost:** O(дети + сбросы), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дети + сбросы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::TickRepeat`

```cpp
BrickStatus TickRepeat(uint16_t i, void *ctx, float now_sec, float dt_sec, uint16_t depth = 0) noexcept {
```

- **What:** What: Repeat (ребёнок param раз подряд; провал ребёнка, его Idle или
- **Low-level:** Low-level: счётчик в cursor_, сброс по терминалу, без вербов.
- **Cost:** O(1) + тик ребёнка.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) + тик ребёнка.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::TickRetry`

```cpp
BrickStatus TickRetry(uint16_t i, void *ctx, float now_sec, float dt_sec, uint16_t depth = 0) noexcept {
```

- **What:** What: Retry (повторы при провале; param попыток сверх первой).
- **Low-level:** Low-level: счётчик в cursor_, сброс ребёнка, без вербов.
- **Cost:** O(1) + тик ребёнка.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) + тик ребёнка.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::TickTimeout`

```cpp
BrickStatus TickTimeout(uint16_t i, void *ctx, float now_sec, float dt_sec, uint16_t depth = 0) noexcept {
```

- **What:** What: Timeout (провал ребёнка по истечении budget_sec, со сбросом).
- **Low-level:** Low-level: старт в stamp_, сброс по сроку, без вербов.
- **Cost:** O(1) + тик ребёнка.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) + тик ребёнка.
- **Source:** —
- **Since:** —

## `fn::bt::Tree::TickCooldown`

```cpp
BrickStatus TickCooldown(uint16_t i, void *ctx, float now_sec, float dt_sec, uint16_t depth = 0) noexcept {
```

- **What:** What: Cooldown (не чаще раза в budget_sec; в окне — Failure со сбросом
- **Low-level:** Low-level: метка в stamp_, ребёнок не тикает в окне, без вербов.
- **Cost:** O(1) (+ тик ребёнка вне окна).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) (+ тик ребёнка вне окна).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).