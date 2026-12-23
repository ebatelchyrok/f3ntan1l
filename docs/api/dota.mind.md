# API: `sdk/include/dota/mind.hpp`

## `dota::mind::When`

```cpp
constexpr RuleCond When(uint64_t fact, bool want = true) noexcept {
```

- **What:** What: построить условие (факт должен быть/не быть истинным).
- **Low-level:** Low-level: агрегат, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::DeclareFact`

```cpp
bool DeclareFact(uint64_t hash) noexcept { return DeclareImpl(hash, {}); }
```

- **What:** What: объявить факт по хэшу (имя неизвестно — подсказок по нему нет).
- **Low-level:** Low-level: линейный поиск + слот, без вербов.
- **Cost:** Cost: O(фактов); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(фактов); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::FindFact`

```cpp
fn::Option<uint8_t> FindFact(std::string_view name) const noexcept {
```

- **What:** What: найти факт по имени (пусто — не объявлен).
- **Low-level:** Low-level: линейный проход с NameEq, без вербов.
- **Cost:** Cost: O(фактов).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(фактов).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::FindFact`

```cpp
fn::Option<uint8_t> FindFact(uint64_t hash) const noexcept {
```

- **What:** What: найти факт по хэшу (пусто — не объявлен).
- **Low-level:** Low-level: линейный проход, без вербов.
- **Cost:** Cost: O(фактов).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(фактов).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::SetFact`

```cpp
bool SetFact(std::string_view name, bool value) noexcept {
```

- **What:** What: выставить факт (первая установка и смена — грязные правила).
- **Low-level:** Low-level: поиск + пометка подписчиков, без вербов.
- **Cost:** Cost: O(фактов + правил * условий); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(фактов + правил * условий); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::SetFact`

```cpp
bool SetFact(uint64_t hash, bool value) noexcept {
```

- **What:** What: выставить факт по хэшу (false — не объявлен).
- **Low-level:** Low-level: поиск + пометка подписчиков, без вербов.
- **Cost:** Cost: O(фактов + правил * условий); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(фактов + правил * условий); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::RemoveFact`

```cpp
bool RemoveFact(std::string_view name) noexcept {
```

- **What:** What: отозвать факт (условия на него — ложь; подписчики грязные).
- **Low-level:** Low-level: сброс флага + пометка подписчиков, без вербов.
- **Cost:** Cost: O(правил * условий); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил * условий); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::RemoveFact`

```cpp
bool RemoveFact(uint64_t hash) noexcept {
```

- **What:** What: отозвать факт по хэшу (false — не объявлен).
- **Low-level:** Low-level: сброс флага + пометка подписчиков, без вербов.
- **Cost:** Cost: O(правил * условий); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил * условий); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::Poll`

```cpp
template <typename Fire> size_t Poll(Fire &&fire) {
```

- **What:** What: оценить грязные правила и выстрелить фронтом false→true
- **Low-level:** Low-level: переоценка подписок + арбитраж проходом, без вербов.
- **Cost:** Cost: O(грязных * условий + правил^2); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(грязных * условий + правил^2); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::IsTrue`

```cpp
bool IsTrue(uint64_t id) const noexcept {
```

- **What:** What: правило сейчас истинно (для стадии политики M по триггеру).
- **Low-level:** Low-level: поиск + чтение флага, без вербов.
- **Cost:** Cost: O(правил).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::HasRule`

```cpp
bool HasRule(uint64_t id) const noexcept { return FindSlot(id) != nullptr; }
```

- **What:** What: есть ли правило с id.
- **Low-level:** Low-level: линейный поиск, без вербов.
- **Cost:** Cost: O(правил).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::Evals`

```cpp
uint32_t Evals(uint64_t id) const noexcept {
```

- **What:** What: сколько раз правило переоценивалось (инкрементальность, QA).
- **Low-level:** Low-level: поиск + чтение счётчика, без вербов.
- **Cost:** Cost: O(правил).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::TriggerOf`

```cpp
uint64_t TriggerOf(uint64_t id) const noexcept {
```

- **What:** What: триггер on правила (0 — любое событие/без триггера).
- **Low-level:** Low-level: поиск + чтение хэша, без вербов.
- **Cost:** Cost: O(правил).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::InsistMs`

```cpp
uint32_t InsistMs(uint64_t id) const noexcept {
```

- **What:** What: окно настойчивости правила, мс (исполняет стадия политики M).
- **Low-level:** Low-level: поиск + чтение поля, без вербов.
- **Cost:** Cost: O(правил).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::ExplainOf`

```cpp
std::string_view ExplainOf(uint64_t id) const noexcept {
```

- **What:** What: объяснение правила для инспектора («почему сработало», Y-23).
- **Low-level:** Low-level: поиск + срез имени, без вербов.
- **Cost:** Cost: O(правил).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::FactCount`

```cpp
uint8_t FactCount() const noexcept { return nfacts_; }
```

- **What:** What: число объявленных фактов.
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::RuleCount`

```cpp
uint8_t RuleCount() const noexcept { return nrules_; }
```

- **What:** What: число правил.
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::FactNameAt`

```cpp
std::string_view FactNameAt(uint8_t i) const noexcept {
```

- **What:** What: имя i-го факта (таблица для подсказок загрузчика JSON).
- **Low-level:** Low-level: срез слота, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: сбросить факты, правила и грязь (узел и имя сохраняются).
- **Low-level:** Low-level: счётчики в ноль, без вербов.
- **Cost:** Cost: O(слотов).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слотов).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::TraceSize`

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

## `dota::mind::RuleSet::TraceTotal`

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

## `dota::mind::RuleSet::Trace`

```cpp
const fn::Node &Trace() const noexcept { return node_; }
```

- **What:** What: трасса узла (общий формат Y-23; общий инспектор styles::StyleNodeOf
- **Low-level:** Low-level: доступ к Node, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::DeclareImpl`

```cpp
bool DeclareImpl(uint64_t hash, std::string_view name) noexcept {
```

- **What:** What: объявить слот факта (общее тело двух DeclareFact).
- **Low-level:** Low-level: поиск дубликата + слот, без вербов.
- **Cost:** Cost: O(фактов); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(фактов); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::SetFactAt`

```cpp
bool SetFactAt(uint8_t f, bool value) noexcept {
```

- **What:** What: выставить слот факта по индексу (общее тело двух SetFact).
- **Low-level:** Low-level: смена + пометка подписчиков, без вербов.
- **Cost:** Cost: O(правил * условий); без аллокаций.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил * условий); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::MarkSubsDirty`

```cpp
void MarkSubsDirty(uint8_t f) noexcept {
```

- **What:** What: пометить правила, читающие факт f.
- **Low-level:** Low-level: проход по условиям, без вербов.
- **Cost:** Cost: O(правил * условий).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил * условий).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::WinsGroup`

```cpp
bool WinsGroup(uint8_t i) const noexcept {
```

- **What:** What: правило — победитель своей exclusive-группы.
- **Low-level:** Low-level: проход по группе (выше приоритет, ничья — меньший индекс),
- **Cost:** Cost: O(правил).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::RuleSet::FindSlot`

```cpp
const RuleSlot *FindSlot(uint64_t id) const noexcept {
```

- **What:** What: слот правила по id (null — нет).
- **Low-level:** Low-level: линейный поиск, без вербов.
- **Cost:** Cost: O(правил).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Describe`

```cpp
constexpr const char *Describe(RulesJsonErr e) noexcept {
```

- **What:** What: человекочитаемый текст кода ошибки загрузки.
- **Low-level:** Low-level: чистый switch, без вербов.
- **Cost:** Cost: нет, constexpr.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет, constexpr.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::LoadRulesJson`

```cpp
template <typename Rules, size_t kErrCap> bool LoadRulesJson(std::string_view text, Rules &rules, std::span<const std::string_view> known_triggers, fn::StrBuf<kErrCap> &err) {
```

- **What:** What: разобрать JSON-правила в набор (false — текст ошибки в err).
- **Low-level:** Low-level: fn::json::Doc на стеке + резолв имён, без вербов.
- **Cost:** Cost: O(текст + правил * условий * фактов); арена Doc<64,1024> на стеке.
- **Thread:** Thread: owning thread (обычно OnLoad/конфиг). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(текст + правил * условий * фактов); арена Doc<64,1024> на стеке.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::IntentOrigin`

```cpp
constexpr Hash32 IntentOrigin(uint64_t id) noexcept {
```

- **What:** What: origin-хэш намерения для Ticket::Origin (Y-12: ордер виден арбитру M
- **Low-level:** Low-level: FNV-1a соли + свёртка id, без вербов.
- **Cost:** Cost: нет, constexpr.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет, constexpr.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Intentions::SetWant`

```cpp
bool SetWant(uint64_t id, uint64_t want) noexcept {
```

- **What:** What: сменить желаемое (новая эпоха; false — нет такого).
- **Low-level:** Low-level: поиск + поле, без вербов.
- **Cost:** Cost: O(намерений).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Intentions::Drop`

```cpp
bool Drop(uint64_t id) noexcept {
```

- **What:** What: снять намерение (false — нет такого).
- **Low-level:** Low-level: swap-remove, без вербов.
- **Cost:** Cost: O(намерений).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Intentions::MarkStale`

```cpp
bool MarkStale(uint64_t id) noexcept {
```

- **What:** What: разрешить один повтор при том же want (ордер перебили или NoAck:
- **Low-level:** Low-level: поиск + флаг, без вербов.
- **Cost:** Cost: O(намерений).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Intentions::Reconcile`

```cpp
template <typename Read, typename Emit> size_t Reconcile(Read &&read, Emit &&emit) {
```

- **What:** What: сверить доску с миром: нарушенное — ордером через emit(id, want,
- **Low-level:** Low-level: порядок на стеке + по одному read/emit, без вербов.
- **Cost:** Cost: O(намерений^2 + read + emit); без аллокаций.
- **Thread:** Thread: игровой тик, фаза действий. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик, фаза действий.
- **Price:** O(намерений^2 + read + emit); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Intentions::Count`

```cpp
uint8_t Count() const noexcept { return n_; }
```

- **What:** What: число заявленных намерений (видимость доски для арбитра M).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Intentions::At`

```cpp
const Intent *At(uint8_t i) const noexcept {
```

- **What:** What: i-е намерение доски (null вне диапазона).
- **Low-level:** Low-level: границы + указатель, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Intentions::Seq`

```cpp
uint32_t Seq() const noexcept { return seq_; }
```

- **What:** What: порядковый номер последнего ордера сверщика (монотонный).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Intentions::TraceSize`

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

## `dota::mind::Intentions::TraceTotal`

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

## `dota::mind::Solver::Solve`

```cpp
template <typename Hard, typename Score> fn::Estimate<int32_t> Solve(Hard &&hard, Score &&score, uint32_t budget) {
```

- **What:** What: искать не больше budget оценок от курсора; вернуть лучшее
- **Low-level:** Low-level: лексикографический одометр + hard/score, без вербов.
- **Cost:** Cost: O(budget * (hard + score)); без аллокаций.
- **Thread:** Thread: owning thread (hard/score — чистые, без ордеров и вербов). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(budget * (hard + score)); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::HasSolution`

```cpp
bool HasSolution() const noexcept { return has_; }
```

- **What:** What: есть ли допустимое назначение.
- **Low-level:** Low-level: чтение флага, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::BestScore`

```cpp
int32_t BestScore() const noexcept { return best_score_; }
```

- **What:** What: лучший счёт (0 без решения).
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::Best`

```cpp
uint8_t Best(uint8_t i) const noexcept {
```

- **What:** What: значение i-й переменной лучшего назначения (0 вне диапазона).
- **Low-level:** Low-level: границы + чтение, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::BestInto`

```cpp
size_t BestInto(std::span<uint8_t> out) const noexcept {
```

- **What:** What: скопировать лучшее назначение (возврат — сколько записано).
- **Low-level:** Low-level: копия префикса, без вербов.
- **Cost:** Cost: O(out.size()).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(out.size()).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::VarCount`

```cpp
uint8_t VarCount() const noexcept { return nvars_; }
```

- **What:** What: число переменных.
- **Low-level:** Low-level: чтение поля, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::EvalsUsed`

```cpp
uint32_t EvalsUsed() const noexcept { return evals_; }
```

- **What:** What: всего выполнено оценок (сквозь вызовы Solve).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::Coverage`

```cpp
float Coverage() const noexcept {
```

- **What:** What: доля просмотренного пространства (1 — полный перебор).
- **Low-level:** Low-level: отношение счётчиков, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::Done`

```cpp
bool Done() const noexcept { return done_; }
```

- **What:** What: пространство исчерпано (дальнейший Solve — холостой).
- **Low-level:** Low-level: чтение флага, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Solver::TraceSize`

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

## `dota::mind::Solver::TraceTotal`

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

## `dota::mind::Journal::RecordOutput`

```cpp
void RecordOutput(std::string_view tag, const CNPC &actor, WorldPos pos, uint16_t priority, uint64_t chain, uint8_t ticket_state = 0) noexcept {
```

- **What:** What: записать выход (ордер + состояние его Ticket) в цепочке chain.
- **Low-level:** Low-level: FlightRecorder::RecordOrder + кольцо, без новых вербов.
- **Cost:** Cost: O(1) + верб Recorder_Log; без аллокаций.
- **Thread:** Thread: игровой тик (сразу после отправки ордера). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик (сразу после отправки ордера).
- **Price:** O(1) + верб Recorder_Log; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Journal::Size`

```cpp
size_t Size() const noexcept { return count_; }
```

- **What:** What: число записей в кольце (не больше kCap).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Journal::Seq`

```cpp
uint32_t Seq() const noexcept { return seq_; }
```

- **What:** What: монотонный порядок (seq последней записи; пусто — 0).
- **Low-level:** Low-level: чтение счётчика, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Journal::CopyTo`

```cpp
size_t CopyTo(std::span<JournalRecord> out) const noexcept {
```

- **What:** What: скопировать кольцо хронологически (старая → новая; возврат —
- **Low-level:** Low-level: проход по кольцу в буфер вызывающего, без вербов.
- **Cost:** Cost: O(out.size()).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(out.size()).
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Journal::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: очистить кольцо (счётчик seq сохраняется — порядок сквозной).
- **Low-level:** Low-level: счётчик в ноль, без вербов.
- **Cost:** Cost: нет.
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** build 11300839

## `dota::mind::Journal::TraceSize`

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

## `dota::mind::Journal::TraceTotal`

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

## `dota::mind::Journal::Push`

```cpp
void Push(JournalKind kind, uint32_t tag, uint64_t chain, uint16_t priority, uint8_t ticket) noexcept {
```

- **What:** What: положить запись в кольцо (старая вытесняется).
- **Low-level:** Low-level: слот по head_, без вербов.
- **Cost:** Cost: O(1).
- **Thread:** Thread: owning thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).