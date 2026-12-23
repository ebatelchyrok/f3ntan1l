# API: `sdk/include/dota/utility.hpp`

## `dota::utility::Curve::Push`

```cpp
bool Push(float x, float y) noexcept {
```

- **What:** What: добавить точку (ложь — кривая полна либо x идёт назад: What: точки обязаны идти неубывающим x, иначе ложь).
- **Low-level:** Low-level: запись в массив, вербов нет.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: owning thread (обычно инициализация плагина). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::Curve::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** What: число точек кривой.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::Curve::Eval`

```cpp
float Eval(float x) const noexcept {
```

- **What:** What: значение кривой в x: зажим концами, между точками — линейная What: интерполяция; пустая кривая — 0 (нейтральный вклад).
- **Low-level:** Low-level: линейный проход + арифметика, вербов нет.
- **Cost:** Cost: O(точек), без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(точек), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::Scorer::Push`

```cpp
bool Push(float weight, const Curve &curve) noexcept {
```

- **What:** What: добавить слагаемое (ложь — смесь полна).
- **Low-level:** Low-level: запись в массив, вербов нет.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: owning thread (обычно инициализация плагина). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::Scorer::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** What: число слагаемых смеси.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::Scorer::TermValue`

```cpp
float TermValue(uint32_t t, float feat) const noexcept {
```

- **What:** What: вклад t-го слагаемого на признаке feat (weight × curve(feat)).
- **Low-level:** Low-level: Curve::Eval + умножение, вербов нет.
- **Cost:** Cost: O(точек кривой), без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(точек кривой), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::Scorer::Score`

```cpp
float Score(const float *feats, uint32_t n) const noexcept {
```

- **What:** What: сырая полезность: сумма первых min(nterms, n) вкладов; недостающие What: слагаемые считаются нулевыми (признаков меньше, чем весов — вклад 0).
- **Low-level:** Low-level: цикл по слагаемым, вербов нет.
- **Cost:** Cost: O(слагаемых × точек), без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(слагаемых × точек), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::ScoreOptions`

```cpp
inline void ScoreOptions(const Scorer &s, const UtilOption *opts, UtilScored *out, uint32_t n) noexcept {
```

- **What:** What: оценить варианты общей смесью: raw и parts заполняются, norm What: сбрасывается в 0 (сначала ScoreOptions, затем NormalizeMinMax); What: вариантов — не более kMaxUtilOptions (лишние отбрасываются).
- **Low-level:** Low-level: Scorer::Score по массиву автора, вербов нет.
- **Cost:** Cost: O(вариантов × слагаемых × точек), без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(вариантов × слагаемых × точек), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::NormalizeMinMax`

```cpp
inline void NormalizeMinMax(UtilScored *first, UtilScored *last) noexcept {
```

- **What:** What: min-max нормализация raw в norm ([0, 1]); все равные — всем 1.0; What: пустой диапазон не роняет выбор (все одинаково лучшие).
- **Low-level:** Low-level: два линейных прохода по массиву автора, вербов нет.
- **Cost:** Cost: O(вариантов), без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(вариантов), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::ChooseUtil`

```cpp
inline UtilPick ChooseUtil(const UtilScored *first, const UtilScored *last, UtilChooseCfg cfg) noexcept {
```

- **What:** What: выбор варианта (I-09/I-10): максимум norm не ниже min_score; What: равенство — первому; гистерезис держит текущий по его живому norm What: из этого же массива (нет в массиве либо ниже порога — удержать What: нечего, побеждает лучший); пусто — причина Empty/Blocked; диапазон — What: не более kMaxUtilOptions. margin знаковый (удержание гистерезисом What: даёт отрицательный margin — победитель хуже лучшего), без соперника — What: runner повторяет победителя и margin 0.
- **Low-level:** Low-level: линейные проходы по массиву автора, вербов нет.
- **Cost:** Cost: O(вариантов), без аллокаций.
- **Thread:** Thread: стадия решения своего тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** O(вариантов), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::DeficitVsWinner`

```cpp
inline fn::Option<float> DeficitVsWinner(const UtilScored *first, const UtilScored *last, uint64_t action) noexcept {
```

- **What:** What: «почему не X» (I-27): сколько вариант недобрал до победителя What: (максимум norm минус norm варианта); пусто — варианта нет в массиве.
- **Low-level:** Low-level: два линейных прохода по массиву автора, вербов нет.
- **Cost:** Cost: O(вариантов), без аллокаций.
- **Thread:** Thread: любая. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(вариантов), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::GoapDomain::Add`

```cpp
bool Add(const GoapAction &a) noexcept {
```

- **What:** What: добавить действие (ложь — домен полон, id нулевой, cost What: отрицательный либо id уже занят: шаги плана резолвятся по id).
- **Low-level:** Low-level: линейный поиск + запись, вербов нет.
- **Cost:** What: добавить действие (ложь — домен полон, id нулевой, cost Cost: O(действий), без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(действий), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::GoapDomain::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** What: число действий в домене.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::GoapDomain::Find`

```cpp
const GoapAction *Find(uint64_t id) const noexcept {
```

- **What:** What: действие по id (nullptr — нет такого).
- **Low-level:** Low-level: линейный поиск, вербов нет.
- **Cost:** Cost: O(действий).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(действий).
- **Source:** —
- **Since:** build 11300839

## `dota::utility::PlanGoap`

```cpp
inline GoapPlan PlanGoap(uint32_t init, uint32_t goal_mask, uint32_t goal_val, const GoapDomain &dom, GoapCfg cfg) noexcept {
```

- **What:** What: A*-поиск цепочки действий (I-11): эвристика — число невыполненных What: целевых фактов × min_cost задаёт порядок раскрытия (строго по What: порядку объявления, равенство f — раньше вставленному узлу, поэтому What: повтор от тех же входов даёт тот же план); целью выбирается What: дешёвейшая из найденных при бюджете — минимум цены среди всех What: сгенерированных целей, а не первая снятая (оптимум, когда бюджет What: покрыл пространство; иначе — лучшая найденная в допуске). Бюджет What: max_expansions: 0 — только проверка цели; исчерпание без снятой What: цели — ближайший к цели префикс с complete=false (anytime), даже What: если префикс уже достигает цели; путь длиннее What: kMaxGoapPlan — его первые шаги как префикс той же формы (цена — What: полного пути, Validate проходит с начала). Цель в init — пустой What: полный план.
- **Low-level:** Low-level: массивы на стеке вызывателя (узлы/фронт/посещённые), Low-level: только арифметика, вербов нет.
- **Cost:** What: целевых фактов × min_cost задаёт порядок раскрытия (строго по Cost: O(expansions × действий × фронта), без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(expansions × действий × фронта), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::ValidateGoap`

```cpp
inline GoapCheck ValidateGoap(const GoapPlan &plan, uint32_t state, const GoapDomain &dom) noexcept {
```

- **What:** What: прогнать план по состоянию: шаги резолвятся по id, предусловия What: проверяются, эффекты применяются; у полного плана проверяется и What: цель (частичный anytime-план цель держать не обязан).
- **Low-level:** Low-level: GoapDomain::Find + битовые операции, вербов нет.
- **Cost:** Cost: O(шагов × действий), без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(шагов × действий), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::NeedsGoapReplan`

```cpp
inline bool NeedsGoapReplan(const GoapPlan &plan, uint32_t state, const GoapDomain &dom) noexcept {
```

- **What:** What: нужен ли реплан (I-11, I-22): истина, когда первое предусловие What: (или цель полного плана) уже не держится в текущем состоянии.
- **Low-level:** Low-level: ValidateGoap, вербов нет.
- **Cost:** Cost: как ValidateGoap, без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** как ValidateGoap, без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::HtnDomain::AddPrim`

```cpp
bool AddPrim(const HtnPrim &p) noexcept {
```

- **What:** What: добавить примитив (ложь — таблица полна, задача нулевая, мана или What: цена отрицательные; одна задача у нескольких примитивов — можно: What: берётся первый применимый по порядку).
- **Low-level:** Low-level: запись в массив, вербов нет.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::HtnDomain::AddMethod`

```cpp
bool AddMethod(const HtnMethod &m) noexcept {
```

- **What:** What: добавить метод (ложь — таблица полна, задача нулевая, подзадач What: нет или больше капа, мана отрицательна; одна задача у нескольких What: методов — можно: перебираются по порядку).
- **Low-level:** Low-level: запись в массив, вербов нет.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::HtnDomain::SizePrims`

```cpp
uint32_t SizePrims() const noexcept {
```

- **What:** What: число примитивов в домене.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::HtnDomain::SizeMethods`

```cpp
uint32_t SizeMethods() const noexcept {
```

- **What:** What: число методов в домене.
- **Low-level:** Low-level: чтение счётчика, вербов нет.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::HtnDomain::FindPrim`

```cpp
const HtnPrim *FindPrim(uint64_t task, HtnState st) const noexcept {
```

- **What:** What: первый применимый примитив задачи в состоянии (предусловие + What: мана); nullptr — такого нет. Порядок объявления решает ничьи.
- **Low-level:** Low-level: линейный поиск, вербов нет.
- **Cost:** Cost: O(примитивов).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(примитивов).
- **Source:** —
- **Since:** build 11300839

## `dota::utility::DecomposeHtn`

```cpp
inline HtnPlan DecomposeHtn(uint64_t goal, HtnState init, const HtnDomain &dom, HtnCfg cfg) noexcept {
```

- **What:** What: разложить цель в последовательность примитивов (I-11): методы — What: строго по порядку объявления (первый удавшийся побеждает, поэтому What: повтор детерминирован); примитив — первый применимый; превышение What: max_depth режет ветвь, исчерпание max_expansions — anytime-префикс What: (длиннейший применимый) с complete=false; parallelizable — истина, What: только если применялись unordered-методы и все они попарно What: независимы (без общих записей, чтений чужой записи и общей маны; What: частичный порядок — свойство плана, а не обещание исполнителя).
- **Low-level:** Low-level: рекурсия глубины ≤ max_depth на стеке вызывателя, вербов нет.
- **Cost:** Cost: O(expansions × (методов + примитивов)), без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(expansions × (методов + примитивов)), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::ValidateHtn`

```cpp
inline HtnCheck ValidateHtn(const HtnPlan &plan, HtnState state, const HtnDomain &dom) noexcept {
```

- **What:** What: прогнать HTN-план по состоянию: каждый примитив резолвится как What: первый применимый для своей задачи в текущем состоянии (то же What: правило, что в поиске, поэтому повтор из того же состояния What: воспроизводим); предусловие и мана проверяются, эффекты и траты What: применяются (цель HTN достигается самим разложением, хранить её What: в плане не нужно).
- **Low-level:** Low-level: HtnDomain::FindPrim + битовые операции, вербов нет.
- **Cost:** Cost: O(шагов × примитивов), без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** O(шагов × примитивов), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::utility::NeedsHtnReplan`

```cpp
inline bool NeedsHtnReplan(const HtnPlan &plan, HtnState state, const HtnDomain &dom) noexcept {
```

- **What:** What: нужен ли реплан HTN (I-11, I-22): истина, когда очередной примитив What: уже неприменим в текущем состоянии (условие снято, маны нет).
- **Low-level:** Low-level: ValidateHtn, вербов нет.
- **Cost:** Cost: как ValidateHtn, без аллокаций.
- **Thread:** Thread: owning thread тика. Thread level: Any Phase: owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** как ValidateHtn, без аллокаций.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).