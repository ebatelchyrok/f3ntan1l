# API: `sdk/include/dota/mind.hpp`

## `dota::mind::NearestName`

```cpp
inline std::string_view NearestName(std::string_view want, std::span<const std::string_view> table) noexcept {
```

- **What:** ближайший кандидат из таблицы (подсказка при опечатке, O-12): пусто, когда таблица пуста; иначе лучший по EditDistance (ничья — первый).
- **Low-level:** проход по таблице с EditDistance, без вербов.
- **Cost:** O(таблица * 48 * 48), без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(таблица * 48 * 48), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::When`

```cpp
constexpr RuleCond When(uint64_t fact, bool want = true) noexcept {
```

- **What:** построить условие (факт должен быть/не быть истинным).
- **Low-level:** агрегат, без вербов.
- **Cost:** нет.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::DeclareFact`

```cpp
bool DeclareFact(uint64_t hash) noexcept { return DeclareImpl(hash, {}); }
```

- **What:** объявить факт по хэшу (имя неизвестно — подсказок по нему нет).
- **Low-level:** линейный поиск + слот, без вербов.
- **Cost:** O(фактов); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(фактов); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::FindFact`

```cpp
fn::Option<uint8_t> FindFact(std::string_view name) const noexcept {
```

- **What:** найти факт по имени (пусто — не объявлен).
- **Low-level:** линейный проход с NameEq, без вербов.
- **Cost:** O(фактов).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(фактов).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::FindFact`

```cpp
fn::Option<uint8_t> FindFact(uint64_t hash) const noexcept {
```

- **What:** найти факт по хэшу (пусто — не объявлен).
- **Low-level:** линейный проход, без вербов.
- **Cost:** O(фактов).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(фактов).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::SetFact`

```cpp
bool SetFact(std::string_view name, bool value) noexcept {
```

- **What:** выставить факт (первая установка и смена — грязные правила).
- **Low-level:** поиск + пометка подписчиков, без вербов.
- **Cost:** O(фактов + правил * условий); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(фактов + правил * условий); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::SetFact`

```cpp
bool SetFact(uint64_t hash, bool value) noexcept {
```

- **What:** выставить факт по хэшу (false — не объявлен).
- **Low-level:** поиск + пометка подписчиков, без вербов.
- **Cost:** O(фактов + правил * условий); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(фактов + правил * условий); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::RemoveFact`

```cpp
bool RemoveFact(std::string_view name) noexcept {
```

- **What:** отозвать факт (условия на него — ложь; подписчики грязные).
- **Low-level:** сброс флага + пометка подписчиков, без вербов.
- **Cost:** O(правил * условий); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(правил * условий); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::RemoveFact`

```cpp
bool RemoveFact(uint64_t hash) noexcept {
```

- **What:** отозвать факт по хэшу (false — не объявлен).
- **Low-level:** сброс флага + пометка подписчиков, без вербов.
- **Cost:** O(правил * условий); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(правил * условий); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::Poll`

```cpp
template <typename Fire> size_t Poll(Fire &&fire) {
```

- **What:** оценить грязные правила и выстрелить фронтом false→true (порядок — приоритет; exclusive — только победитель). fire(rule_id, priority); SetFact из fire виден следующему Poll (реентрантность — занято, возврат 0, как в Elm::Execute).
- **Low-level:** переоценка подписок + арбитраж проходом, без вербов.
- **Cost:** O(грязных * условий + правил^2); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(грязных * условий + правил^2); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::IsTrue`

```cpp
bool IsTrue(uint64_t id) const noexcept {
```

- **What:** правило сейчас истинно (для стадии политики M по триггеру).
- **Low-level:** поиск + чтение флага, без вербов.
- **Cost:** O(правил).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::HasRule`

```cpp
bool HasRule(uint64_t id) const noexcept { return FindSlot(id) != nullptr; }
```

- **What:** есть ли правило с id.
- **Low-level:** линейный поиск, без вербов.
- **Cost:** O(правил).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::Evals`

```cpp
uint32_t Evals(uint64_t id) const noexcept {
```

- **What:** сколько раз правило переоценивалось (инкрементальность, QA).
- **Low-level:** поиск + чтение счётчика, без вербов.
- **Cost:** O(правил).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::TriggerOf`

```cpp
uint64_t TriggerOf(uint64_t id) const noexcept {
```

- **What:** триггер on правила (0 — любое событие/без триггера).
- **Low-level:** поиск + чтение хэша, без вербов.
- **Cost:** O(правил).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::InsistMs`

```cpp
uint32_t InsistMs(uint64_t id) const noexcept {
```

- **What:** окно настойчивости правила, мс (исполняет стадия политики M).
- **Low-level:** поиск + чтение поля, без вербов.
- **Cost:** O(правил).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::ExplainOf`

```cpp
std::string_view ExplainOf(uint64_t id) const noexcept {
```

- **What:** объяснение правила для инспектора («почему сработало», Y-23).
- **Low-level:** поиск + срез имени, без вербов.
- **Cost:** O(правил).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::FactCount`

```cpp
uint8_t FactCount() const noexcept { return nfacts_; }
```

- **What:** число объявленных фактов.
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::RuleCount`

```cpp
uint8_t RuleCount() const noexcept { return nrules_; }
```

- **What:** число правил.
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::FactNameAt`

```cpp
std::string_view FactNameAt(uint8_t i) const noexcept {
```

- **What:** имя i-го факта (таблица для подсказок загрузчика JSON).
- **Low-level:** срез слота, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::Clear`

```cpp
void Clear() noexcept {
```

- **What:** сбросить факты, правила и грязь (узел и имя сохраняются).
- **Low-level:** счётчики в ноль, без вербов.
- **Cost:** O(слотов).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слотов).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** чтение счётчика узла, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** чтение счётчика узла, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::Trace`

```cpp
const fn::Node &Trace() const noexcept { return node_; }
```

- **What:** трасса узла (общий формат Y-23; общий инспектор styles::StyleNodeOf читает её без знания рантайма правил).
- **Low-level:** доступ к Node, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::DeclareImpl`

```cpp
bool DeclareImpl(uint64_t hash, std::string_view name) noexcept {
```

- **What:** объявить слот факта (общее тело двух DeclareFact).
- **Low-level:** поиск дубликата + слот, без вербов.
- **Cost:** O(фактов); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(фактов); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::SetFactAt`

```cpp
bool SetFactAt(uint8_t f, bool value) noexcept {
```

- **What:** выставить слот факта по индексу (общее тело двух SetFact).
- **Low-level:** смена + пометка подписчиков, без вербов.
- **Cost:** O(правил * условий); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(правил * условий); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::MarkSubsDirty`

```cpp
void MarkSubsDirty(uint8_t f) noexcept {
```

- **What:** пометить правила, читающие факт f.
- **Low-level:** проход по условиям, без вербов.
- **Cost:** O(правил * условий).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил * условий).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::WinsGroup`

```cpp
bool WinsGroup(uint8_t i) const noexcept {
```

- **What:** правило — победитель своей exclusive-группы.
- **Low-level:** проход по группе (выше приоритет, ничья — меньший индекс), без вербов.
- **Cost:** O(правил).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** —

## `dota::mind::RuleSet::FindSlot`

```cpp
const RuleSlot *FindSlot(uint64_t id) const noexcept {
```

- **What:** слот правила по id (null — нет).
- **Low-level:** линейный поиск, без вербов.
- **Cost:** O(правил).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(правил).
- **Source:** —
- **Since:** —

## `dota::mind::Describe`

```cpp
constexpr const char *Describe(RulesJsonErr e) noexcept {
```

- **What:** человекочитаемый текст кода ошибки загрузки.
- **Low-level:** чистый switch, без вербов.
- **Cost:** нет, constexpr.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет, constexpr.
- **Source:** —
- **Since:** —

## `dota::mind::LoadRulesJson`

```cpp
template <typename Rules, size_t kErrCap> bool LoadRulesJson(std::string_view text, Rules &rules, std::span<const std::string_view> known_triggers, fn::StrBuf<kErrCap> &err) {
```

- **What:** разобрать JSON-правила в набор (false — текст ошибки в err).
- **Low-level:** fn::json::Doc на стеке + резолв имён, без вербов.
- **Cost:** O(текст + правил * условий * фактов); арена Doc<64,1024> на стеке.
- **Thread:** owning thread (обычно OnLoad/конфиг).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(текст + правил * условий * фактов); арена Doc<64,1024> на стеке.
- **Source:** —
- **Since:** —

## `dota::mind::IntentOrigin`

```cpp
constexpr Hash32 IntentOrigin(uint64_t id) noexcept {
```

- **What:** origin-хэш намерения для Ticket::Origin (Y-12: ордер виден арбитру M как Intent(id), а не как анонимный приказ плагина).
- **Low-level:** FNV-1a соли + свёртка id, без вербов.
- **Cost:** нет, constexpr.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет, constexpr.
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::SetWant`

```cpp
bool SetWant(uint64_t id, uint64_t want) noexcept {
```

- **What:** сменить желаемое (новая эпоха; false — нет такого).
- **Low-level:** поиск + поле, без вербов.
- **Cost:** O(намерений).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений).
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::Drop`

```cpp
bool Drop(uint64_t id) noexcept {
```

- **What:** снять намерение (false — нет такого).
- **Low-level:** swap-remove, без вербов.
- **Cost:** O(намерений).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений).
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::MarkStale`

```cpp
bool MarkStale(uint64_t id) noexcept {
```

- **What:** разрешить один повтор при том же want (ордер перебили или NoAck: мир нарушен, но дедуп держит тишину; M-02 сам повторяет только неподтверждённые Ticket, перебитые — за сверщиком).
- **Low-level:** поиск + флаг, без вербов.
- **Cost:** O(намерений).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(намерений).
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::Reconcile`

```cpp
template <typename Read, typename Emit> size_t Reconcile(Read &&read, Emit &&emit) {
```

- **What:** сверить доску с миром: нарушенное — ордером через emit(id, want, seq) (порядок — приоритет; emit false — без пометки, повтор на тике). Совпавший с want сбрасывает пометку (нарушение заново — новый ордер). Реентрантность — занято, возврат 0.
- **Low-level:** порядок на стеке + по одному read/emit, без вербов.
- **Cost:** O(намерений^2 + read + emit); без аллокаций.
- **Thread:** игровой тик, фаза действий.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик, фаза действий.
- **Price:** Cheap — O(намерений^2 + read + emit); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::Count`

```cpp
uint8_t Count() const noexcept { return n_; }
```

- **What:** число заявленных намерений (видимость доски для арбитра M).
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::At`

```cpp
const Intent *At(uint8_t i) const noexcept {
```

- **What:** i-е намерение доски (null вне диапазона).
- **Low-level:** границы + указатель, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::Seq`

```cpp
uint32_t Seq() const noexcept { return seq_; }
```

- **What:** порядковый номер последнего ордера сверщика (монотонный).
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** чтение счётчика узла, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Intentions::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** чтение счётчика узла, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::Solve`

```cpp
template <typename Hard, typename Score> fn::Estimate<int32_t> Solve(Hard &&hard, Score &&score, uint32_t budget) {
```

- **What:** искать не больше budget оценок от курсора; вернуть лучшее найденное (нет допустимого — INT32_MIN с уверенностью 0).
- **Low-level:** лексикографический одометр + hard/score, без вербов.
- **Cost:** O(budget * (hard + score)); без аллокаций.
- **Thread:** owning thread (hard/score — чистые, без ордеров и вербов).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(budget * (hard + score)); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::HasSolution`

```cpp
bool HasSolution() const noexcept { return has_; }
```

- **What:** есть ли допустимое назначение.
- **Low-level:** чтение флага, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::BestScore`

```cpp
int32_t BestScore() const noexcept { return best_score_; }
```

- **What:** лучший счёт (0 без решения).
- **Low-level:** чтение поля, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::Best`

```cpp
uint8_t Best(uint8_t i) const noexcept {
```

- **What:** значение i-й переменной лучшего назначения (0 вне диапазона).
- **Low-level:** границы + чтение, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::BestInto`

```cpp
size_t BestInto(std::span<uint8_t> out) const noexcept {
```

- **What:** скопировать лучшее назначение (возврат — сколько записано).
- **Low-level:** копия префикса, без вербов.
- **Cost:** O(out.size()).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(out.size()).
- **Source:** —
- **Since:** —

## `dota::mind::Solver::VarCount`

```cpp
uint8_t VarCount() const noexcept { return nvars_; }
```

- **What:** число переменных.
- **Low-level:** чтение поля, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::EvalsUsed`

```cpp
uint32_t EvalsUsed() const noexcept { return evals_; }
```

- **What:** всего выполнено оценок (сквозь вызовы Solve).
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::Coverage`

```cpp
float Coverage() const noexcept {
```

- **What:** доля просмотренного пространства (1 — полный перебор).
- **Low-level:** отношение счётчиков, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::Done`

```cpp
bool Done() const noexcept { return done_; }
```

- **What:** пространство исчерпано (дальнейший Solve — холостой).
- **Low-level:** чтение флага, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** чтение счётчика узла, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Solver::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** чтение счётчика узла, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Journal::RecordOutput`

```cpp
void RecordOutput(std::string_view tag, const CNPC &actor, WorldPos pos, uint16_t priority, uint64_t chain, uint8_t ticket_state = 0) noexcept {
```

- **What:** записать выход (ордер + состояние его Ticket) в цепочке chain.
- **Low-level:** FlightRecorder::RecordOrder + кольцо, без новых вербов.
- **Cost:** O(1) + верб Recorder_Log; без аллокаций.
- **Thread:** игровой тик (сразу после отправки ордера).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик (сразу после отправки ордера).
- **Price:** Cheap — O(1) + верб Recorder_Log; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mind::Journal::Size`

```cpp
size_t Size() const noexcept { return count_; }
```

- **What:** число записей в кольце (не больше kCap).
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Journal::Seq`

```cpp
uint32_t Seq() const noexcept { return seq_; }
```

- **What:** монотонный порядок (seq последней записи; пусто — 0).
- **Low-level:** чтение счётчика, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Journal::CopyTo`

```cpp
size_t CopyTo(std::span<JournalRecord> out) const noexcept {
```

- **What:** скопировать кольцо хронологически (старая → новая; возврат — сколько записано; основа бэктеста Y-18).
- **Low-level:** проход по кольцу в буфер вызывающего, без вербов.
- **Cost:** O(out.size()).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(out.size()).
- **Source:** —
- **Since:** —

## `dota::mind::Journal::Clear`

```cpp
void Clear() noexcept {
```

- **What:** очистить кольцо (счётчик seq сохраняется — порядок сквозной).
- **Low-level:** счётчик в ноль, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Journal::TraceSize`

```cpp
uint8_t TraceSize() const noexcept { return node_.TraceSize(); }
```

- **What:** число записей в кольце трассы узла (не больше kTraceCap).
- **Low-level:** чтение счётчика узла, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Journal::TraceTotal`

```cpp
uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }
```

- **What:** всего записей за жизнь узла (кольцо хранит последние).
- **Low-level:** чтение счётчика узла, без вербов.
- **Cost:** нет.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет.
- **Source:** —
- **Since:** —

## `dota::mind::Journal::Push`

```cpp
void Push(JournalKind kind, uint32_t tag, uint64_t chain, uint16_t priority, uint8_t ticket) noexcept {
```

- **What:** положить запись в кольцо (старая вытесняется).
- **Low-level:** слот по head_, без вербов.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).