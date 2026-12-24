# API: `sdk/include/fn/chart.hpp`

## `fn::chart::ComputeSpecId`

```cpp
inline uint64_t ComputeSpecId(const StateDesc *states, uint16_t n_states, const TransDesc *trans, uint16_t n_trans) noexcept {
```

- **What:** What: FNV-свёртка спеки (привязка снимка к статике; смена спеки = сброс).
- **Low-level:** Low-level: HashCombine над полями дескрипторов, без вербов.
- **Cost:** O(n_states + n_trans), без аллокаций.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n_states + n_trans), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Validate`

```cpp
bool Validate() const noexcept {
```

- **What:** What: структурная проверка спеки (корень один, индексы в диапазоне,
- **Low-level:** Low-level: сканы массивов, без вербов.
- **Cost:** O(n_states^2 + n_trans * n_states), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n_states^2 + n_trans * n_states), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Status`

```cpp
BrickStatus Status() const noexcept { return status_; }
```

- **What:** What: агрегатный статус (Running — активен, терминал — залипает).
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::SpecId`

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

## `fn::chart::Chart::Trace`

```cpp
fn::Node &Trace() noexcept { return node_; }
```

- **What:** What: трасса узла (общий формат Y-23; fn::AsTask(trace) ждёт Chart).
- **Low-level:** Low-level: доступ к Node, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Trace`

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

## `fn::chart::Chart::ActiveSize`

```cpp
uint8_t ActiveSize() const noexcept { return n_active_; }
```

- **What:** What: число активных листьев (регионов).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::ActiveType`

```cpp
uint64_t ActiveType(uint8_t i) const noexcept {
```

- **What:** What: i-й активный лист (тип состояния для тестов/инспектора).
- **Low-level:** Low-level: индекс в active_, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::IsActive`

```cpp
bool IsActive(uint64_t type) const noexcept {
```

- **What:** What: активен ли тип (сам или через потомка) — для тестов переходов.
- **Low-level:** Low-level: подъём по parent, без вербов.
- **Cost:** O(глубина * регионы), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина * регионы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Reset`

```cpp
void Reset(void *ctx, float now_sec) noexcept {
```

- **What:** What: вход в начальную конфигурацию (on_exit уходящих, затем on_enter
- **Low-level:** Low-level: подъём on_exit по активным листьям, спуск EnterState от корня,
- **Cost:** O(регионы * глубина + состояния пути), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(регионы * глубина + состояния пути), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Tick`

```cpp
BrickStatus Tick(uint64_t event, void *ctx, float now_sec) noexcept {
```

- **What:** What: продвинуть автомат (событие + таймауты; 0 = только таймауты).
- **Low-level:** Low-level: фаза события (каждый регион — не больше одного перехода),
- **Cost:** O(регионы * (глубина + переходы) + переходы * регионы * глубина), без аллокаций.
- **Thread:** поток вызывающего (Game или Worker); своих потоков нет.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(регионы * (глубина + переходы) + переходы * регионы * глубина), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Save`

```cpp
bool Save(uint8_t *buf, size_t cap, size_t &out_n) const noexcept {
```

- **What:** What: сохранить рантайм в буфер вызывающего (перезагрузка K).
- **Low-level:** Low-level: ser::WriteMessage поверх reflect-агрегата, без вербов.
- **Cost:** O(состояния), два прохода; без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(состояния), два прохода; без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Restore`

```cpp
bool Restore(const uint8_t *buf, size_t n, float now_sec) noexcept {
```

- **What:** What: восстановить рантайм (чужой/битый снимок — false, живой конфиг
- **Low-level:** Low-level: ser::ParseMessage + проверки, без вербов.
- **Cost:** O(состояния), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(состояния), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::WriteDot`

```cpp
template <size_t N> void WriteDot(fn::StrBuf<N> &sb) const noexcept {
```

- **What:** What: выгрузить схему в Graphviz dot (документация, Y: "одной командой").
- **Low-level:** Low-level: Append в StrBuf вызывающего, ид — десятичные, без вербов.
- **Cost:** O(состояния + переходы), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(состояния + переходы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::WriteJson`

```cpp
template <typename Buf> void WriteJson(fn::JsonWriter<Buf> &w) const noexcept {
```

- **What:** What: выгрузить схему и рантайм в JSON (инспектор U).
- **Low-level:** Low-level: JsonWriter вызывающего, без вербов.
- **Cost:** O(состояния + переходы + трасса), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(состояния + переходы + трасса), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Usable`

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

## `fn::chart::Chart::IsStateActive`

```cpp
bool IsStateActive(int16_t s) const noexcept {
```

- **What:** What: активен ли s (сам лист или предок активного листа).
- **Low-level:** Low-level: подъём по parent от каждого листа, без вербов.
- **Cost:** O(регионы * глубина).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(регионы * глубина).
- **Source:** —
- **Since:** —

## `fn::chart::Chart::RegionOf`

```cpp
int16_t RegionOf(int16_t leaf) const noexcept {
```

- **What:** What: регион листа для правила «не больше одного перехода на регион
- **Low-level:** Low-level: подъём по parent, без вербов.
- **Cost:** O(глубина), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::UnderScope`

```cpp
bool UnderScope(int16_t leaf, int16_t scope) const noexcept {
```

- **What:** What: входит ли лист в скоуп выхода (потомок скоупа; скоуп -1 = всё).
- **Low-level:** Low-level: подъём по parent, без вербов.
- **Cost:** O(глубина), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::ScopeTouchesFired`

```cpp
bool ScopeTouchesFired(int16_t scope, const int16_t *fired, uint8_t n_fired) const noexcept {
```

- **What:** What: касается ли скоуп выхода уже двинутых в этом Tick регионов.
- **Low-level:** Low-level: active_ под скоупом x RegionOf, без вербов.
- **Cost:** O(регионы * глубина), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(регионы * глубина), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::MarkScopeFired`

```cpp
void MarkScopeFired(int16_t scope, int16_t *fired, uint8_t &n_fired) const noexcept {
```

- **What:** What: отметить регионы скоупа выхода как двинутые в этом Tick.
- **Low-level:** Low-level: active_ под скоупом x RegionOf, без вербов.
- **Cost:** O(регионы * глубина), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(регионы * глубина), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Lca`

```cpp
int16_t Lca(int16_t a, int16_t b) const noexcept {
```

- **What:** What: наименьший общий предок (для объёма exit/enter; -1 = корень).
- **Low-level:** Low-level: подъём с отметкой глубины, без вербов.
- **Cost:** O(глубина^2), глубины — единицы.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина^2), глубины — единицы.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::FindEventTransForLeaf`

```cpp
void FindEventTransForLeaf(int16_t leaf, uint64_t event, const void *ctx, int16_t &match, int16_t &match_from) const noexcept {
```

- **What:** What: первый переход по событию из одного листа (пузырь к корню).
- **Low-level:** Low-level: скан спеки в её порядке, guard плагина, без вербов хоста.
- **Cost:** O(глубина * переходы), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(глубина * переходы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::FindTimeoutTrans`

```cpp
void FindTimeoutTrans(const void *ctx, float now_sec, int16_t &match, int16_t &match_from) const noexcept {
```

- **What:** What: первый созревший таймаут (from активен, срок вышел).
- **Low-level:** Low-level: скан спеки, без вербов.
- **Cost:** O(переходы * регионы * глубина), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(переходы * регионы * глубина), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Depth`

```cpp
uint16_t Depth(int16_t s) const noexcept {
```

- **What:** What: глубина узла (число подъёмов до корня; корень — 0).
- **Low-level:** Low-level: подъём по parent, без вербов.
- **Cost:** O(глубина), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::ExitScope`

```cpp
void ExitScope(int16_t lca, const int16_t *leaves, uint8_t n_leaves, void *ctx, float now_sec) noexcept {
```

- **What:** What: выход из скоупа от листьев вверх (общий предок параллельных
- **Low-level:** Low-level: подъёмы с дедупом + стабильная сортировка вставками по глубине,
- **Cost:** O(глубина * листья * состояния), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина * листья * состояния), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::TakeTrans`

```cpp
void TakeTrans(int16_t t, int16_t from_state, void *ctx, float now_sec, uint64_t reason) noexcept {
```

- **What:** What: выполнить переход (exit до LCA, enter к цели, история, трасса).
- **Low-level:** Low-level: хуки плагина + записи Node, без вербов хоста.
- **Cost:** O(глубина + состояния), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина + состояния), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::EnterPath`

```cpp
void EnterPath(int16_t to, int16_t lca, void *ctx, float now_sec) noexcept {
```

- **What:** What: войти в цель от LCA вниз (on_enter наружу-внутрь, спуск к листам).
- **Low-level:** Low-level: подъём пути + направленный спуск, хуки плагина, без вербов.
- **Cost:** O(глубина + регионы), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина + регионы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::RepairParallels`

```cpp
void RepairParallels(int16_t to, int16_t lca, void *ctx, float now_sec) noexcept {
```

- **What:** What: до-вход регионов параллелей, потерянных выходом под lca (сам lca —
- **Low-level:** Low-level: подъём цели с проверкой активных листьев, без вербов.
- **Cost:** O(глубина * регионы), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина * регионы), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::EnterState`

```cpp
void EnterState(int16_t s, void *ctx, float now_sec, uint16_t depth = 0) noexcept {
```

- **What:** What: войти в состояние (хук, метка времени, спуск/регионы/история).
- **Low-level:** Low-level: рекурсия по глубине спеки, хуки плагина, без вербов.
- **Cost:** O(поддерево), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поддерево), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::Descend`

```cpp
void Descend(int16_t s, void *ctx, float now_sec, uint16_t depth = 0) noexcept {
```

- **What:** What: спуск от уже активного состояния (initial/регионы/история/лист).
- **Low-level:** Low-level: рекурсия по глубине спеки, хуки плагина, без вербов.
- **Cost:** O(поддерево), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поддерево), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::RememberHistory`

```cpp
void RememberHistory() noexcept {
```

- **What:** What: запомнить прямых детей для history-предков нового конфига.
- **Low-level:** Low-level: подъём каждого листа, без вербов.
- **Cost:** O(регионы * глубина), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(регионы * глубина), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::MaxLeaves`

```cpp
uint16_t MaxLeaves(int16_t s, uint16_t depth) const noexcept {
```

- **What:** What: худшее число активных листьев под s (для Validate против капа).
- **Low-level:** Low-level: рекурсия по initial/детям (параллели суммируются), без вербов.
- **Cost:** O(поддерево), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поддерево), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::EnterCost`

```cpp
uint16_t EnterCost(int16_t to, int16_t lca) const noexcept {
```

- **What:** What: листья, добавляемые входом в to при скоупе выхода lca (lca=-1:
- **Low-level:** Low-level: подъём + рекурсия MaxLeaves, без вербов.
- **Cost:** O(глубина * поддерево), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(глубина * поддерево), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::KeepMax`

```cpp
uint16_t KeepMax(int16_t scope_root, int16_t excl) const noexcept {
```

- **What:** What: листья, уцелевшие вне скоупа выхода lca (lca=-1: уцелевших нет).
- **Low-level:** Low-level: обход с обнулённым поддеревом lca, без вербов.
- **Cost:** O(поддерево), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поддерево), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::ExclLeaves`

```cpp
uint16_t ExclLeaves(int16_t s, int16_t excl, uint16_t depth) const noexcept {
```

- **What:** What: худшее число активных листьев под s без поддерева excl (вклад
- **Low-level:** Low-level: рекурсия по детям (параллели суммируются), без вербов.
- **Cost:** O(поддерево), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поддерево), без аллокаций.
- **Source:** —
- **Since:** —

## `fn::chart::Chart::CheckTerminal`

```cpp
void CheckTerminal(float now_sec) noexcept {
```

- **What:** What: зафиксировать терминал (липкий статус + запись Node).
- **Low-level:** Low-level: проверка флага у единственного листа, без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).