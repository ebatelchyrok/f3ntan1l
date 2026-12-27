# API: `sdk/include/dota/utility.hpp`

## `dota::utility::Curve::Push`

```cpp
bool Push(float x, float y) noexcept {
```

- **What:** добавить точку (ложь — кривая полна либо x идёт назад:
- **Low-level:** запись в массив, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread (обычно инициализация плагина).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::Curve::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** число точек кривой.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::utility::Curve::Eval`

```cpp
float Eval(float x) const noexcept {
```

- **What:** значение кривой в x: зажим концами, между точками — линейная
- **Low-level:** линейный проход + арифметика, вербов нет.
- **Cost:** O(точек), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(точек), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::Scorer::Push`

```cpp
bool Push(float weight, const Curve &curve) noexcept {
```

- **What:** добавить слагаемое (ложь — смесь полна).
- **Low-level:** запись в массив, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread (обычно инициализация плагина).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::Scorer::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** число слагаемых смеси.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::utility::Scorer::TermValue`

```cpp
float TermValue(uint32_t t, float feat) const noexcept {
```

- **What:** вклад t-го слагаемого на признаке feat (weight × curve(feat)).
- **Low-level:** Curve::Eval + умножение, вербов нет.
- **Cost:** O(точек кривой), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(точек кривой), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::Scorer::Score`

```cpp
float Score(const float *feats, uint32_t n) const noexcept {
```

- **What:** сырая полезность: сумма первых min(nterms, n) вкладов; недостающие
- **Low-level:** цикл по слагаемым, вербов нет.
- **Cost:** O(слагаемых × точек), без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(слагаемых × точек), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::ScoreOptions`

```cpp
inline void ScoreOptions(const Scorer &s, const UtilOption *opts, UtilScored *out, uint32_t n) noexcept {
```

- **What:** оценить варианты общей смесью: raw и parts заполняются, norm
- **Low-level:** Scorer::Score по массиву автора, вербов нет.
- **Cost:** O(вариантов × слагаемых × точек), без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(вариантов × слагаемых × точек), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::NormalizeMinMax`

```cpp
inline void NormalizeMinMax(UtilScored *first, UtilScored *last) noexcept {
```

- **What:** min-max нормализация raw в norm ([0, 1]); все равные — всем 1.0;
- **Low-level:** два линейных прохода по массиву автора, вербов нет.
- **Cost:** O(вариантов), без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(вариантов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::ChooseUtil`

```cpp
inline UtilPick ChooseUtil(const UtilScored *first, const UtilScored *last, UtilChooseCfg cfg) noexcept {
```

- **What:** выбор варианта (I-09/I-10): максимум norm не ниже min_score;
- **Low-level:** линейные проходы по массиву автора, вербов нет.
- **Cost:** O(вариантов), без аллокаций.
- **Thread:** стадия решения своего тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** стадия решения своего тика.
- **Price:** Cheap — O(вариантов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::DeficitVsWinner`

```cpp
inline fn::Option<float> DeficitVsWinner(const UtilScored *first, const UtilScored *last, uint64_t action) noexcept {
```

- **What:** «почему не X» (I-27): сколько вариант недобрал до победителя
- **Low-level:** два линейных прохода по массиву автора, вербов нет.
- **Cost:** O(вариантов), без аллокаций.
- **Thread:** любая.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(вариантов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::GoapDomain::Add`

```cpp
bool Add(const GoapAction &a) noexcept {
```

- **What:** добавить действие (ложь — домен полон, id нулевой, cost
- **Low-level:** линейный поиск + запись, вербов нет.
- **Cost:** O(действий), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(действий), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::GoapDomain::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** число действий в домене.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::utility::GoapDomain::Find`

```cpp
const GoapAction *Find(uint64_t id) const noexcept {
```

- **What:** действие по id (nullptr — нет такого).
- **Low-level:** линейный поиск, вербов нет.
- **Cost:** O(действий).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(действий).
- **Source:** —
- **Since:** —

## `dota::utility::PlanGoap`

```cpp
inline GoapPlan PlanGoap(uint32_t init, uint32_t goal_mask, uint32_t goal_val, const GoapDomain &dom, GoapCfg cfg) noexcept {
```

- **What:** A*-поиск цепочки действий (I-11): эвристика — число невыполненных
- **Low-level:** массивы на стеке вызывателя (узлы/фронт/посещённые),
- **Cost:** O(expansions × действий × фронта), без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(expansions × действий × фронта), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::ValidateGoap`

```cpp
inline GoapCheck ValidateGoap(const GoapPlan &plan, uint32_t state, const GoapDomain &dom) noexcept {
```

- **What:** прогнать план по состоянию: шаги резолвятся по id, предусловия
- **Low-level:** GoapDomain::Find + битовые операции, вербов нет.
- **Cost:** O(шагов × действий), без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(шагов × действий), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::NeedsGoapReplan`

```cpp
inline bool NeedsGoapReplan(const GoapPlan &plan, uint32_t state, const GoapDomain &dom) noexcept {
```

- **What:** нужен ли реплан (I-11, I-22): истина, когда первое предусловие
- **Low-level:** ValidateGoap, вербов нет.
- **Cost:** как ValidateGoap, без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — как ValidateGoap, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::HtnDomain::AddPrim`

```cpp
bool AddPrim(const HtnPrim &p) noexcept {
```

- **What:** добавить примитив (ложь — таблица полна, задача нулевая, мана или
- **Low-level:** запись в массив, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::HtnDomain::AddMethod`

```cpp
bool AddMethod(const HtnMethod &m) noexcept {
```

- **What:** добавить метод (ложь — таблица полна, задача нулевая, подзадач
- **Low-level:** запись в массив, вербов нет.
- **Cost:** O(1), без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::HtnDomain::SizePrims`

```cpp
uint32_t SizePrims() const noexcept {
```

- **What:** число примитивов в домене.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::utility::HtnDomain::SizeMethods`

```cpp
uint32_t SizeMethods() const noexcept {
```

- **What:** число методов в домене.
- **Low-level:** чтение счётчика, вербов нет.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::utility::HtnDomain::FindPrim`

```cpp
const HtnPrim *FindPrim(uint64_t task, HtnState st) const noexcept {
```

- **What:** первый применимый примитив задачи в состоянии (предусловие +
- **Low-level:** линейный поиск, вербов нет.
- **Cost:** O(примитивов).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(примитивов).
- **Source:** —
- **Since:** —

## `dota::utility::DecomposeHtn`

```cpp
inline HtnPlan DecomposeHtn(uint64_t goal, HtnState init, const HtnDomain &dom, HtnCfg cfg) noexcept {
```

- **What:** разложить цель в последовательность примитивов (I-11): методы —
- **Low-level:** рекурсия глубины ≤ max_depth на стеке вызывателя, вербов нет.
- **Cost:** O(expansions × (методов + примитивов)), без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(expansions × (методов + примитивов)), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::ValidateHtn`

```cpp
inline HtnCheck ValidateHtn(const HtnPlan &plan, HtnState state, const HtnDomain &dom) noexcept {
```

- **What:** прогнать HTN-план по состоянию: каждый примитив резолвится как
- **Low-level:** HtnDomain::FindPrim + битовые операции, вербов нет.
- **Cost:** O(шагов × примитивов), без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — O(шагов × примитивов), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::utility::NeedsHtnReplan`

```cpp
inline bool NeedsHtnReplan(const HtnPlan &plan, HtnState state, const HtnDomain &dom) noexcept {
```

- **What:** нужен ли реплан HTN (I-11, I-22): истина, когда очередной примитив
- **Low-level:** ValidateHtn, вербов нет.
- **Cost:** как ValidateHtn, без аллокаций.
- **Thread:** owning thread тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** owning thread тика.
- **Price:** Cheap — как ValidateHtn, без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).