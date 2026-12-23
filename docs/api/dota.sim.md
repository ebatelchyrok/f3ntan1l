# API: `sdk/include/dota/sim.hpp`

## `dota::sim::Unit::FromFrozen`

```cpp
static Unit FromFrozen(Handle id, const FrozenRow &row) noexcept {
```

- **What:** What: явное преобразование замороженной строки снимка в строку ветви
- **Low-level:** Low-level: копия полей FrozenRow + CurrentEpoch не читает (эпоху ставит
- **Cost:** Cost: одна копия строки, без аллокаций и локов.
- **Thread:** Thread: любой (FrozenRow — свои байты, без контекста). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия строки, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Config`

```cpp
SimConfig Config() const noexcept { return cfg_; }
```

- **What:** What: конфиг ветви (точность/шаг/горизонт/сид).
- **Low-level:** Low-level: копия поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::SetConfig`

```cpp
void SetConfig(SimConfig cfg) noexcept {
```

- **What:** What: меняет конфиг ветви (точность на выбор задачей, W-04); сид
- **Low-level:** Low-level: копия поля + Rng::Seed + версия++, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: owning thread (корень — пока нет живых форков). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::FidelityLevel`

```cpp
Fidelity FidelityLevel() const noexcept { return cfg_.fidelity; }
```

- **What:** What: уровень точности ветви.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::SetFidelity`

```cpp
void SetFidelity(Fidelity f) noexcept {
```

- **What:** What: меняет точность на ходу (поиск начинает грубо, уточняет лучших).
- **Low-level:** Low-level: запись поля + версия++, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: owning thread (корень — пока нет живых форков). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** What: число логических строк (корень: count_; ветвь: база + свои новые).
- **Low-level:** Low-level: чтение счётчиков, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Epoch`

```cpp
uint32_t Epoch() const noexcept { return epoch_; }
```

- **What:** What: эпоха закрепления (тик захвата; 0 — часов хоста не было).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::HasClock`

```cpp
bool HasClock() const noexcept { return epoch_ != 0u; }
```

- **What:** What: были ли у хоста часы тика (ложь — эпоха неизвестна, как
- **Low-level:** Low-level: сравнение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Time`

```cpp
Duration Time() const noexcept { return Duration{time_}; }
```

- **What:** What: время ветви (секунды симуляции от захвата).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Tick`

```cpp
uint32_t Tick() const noexcept {
```

- **What:** What: тик ветви (30 Гц от времени; W-05: шаг равен тику игры;
- **Low-level:** Low-level: деление времени на tick_dt, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Version`

```cpp
uint32_t Version() const noexcept { return version_; }
```

- **What:** What: версия мутаций (dev-сторож borrow-правила: чтение ветви сверяет
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Get`

```cpp
const Unit &Get(uint32_t i) const noexcept {
```

- **What:** What: строкa по логическому индексу (ветвь: своя дельта, иначе строка
- **Low-level:** Low-level: скан журнала дельт + ссылка на поле, вербов нет.
- **Cost:** Cost: O(дельт) сравнений, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) сравнений, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::AddUnit`

```cpp
fn::Option<uint32_t> AddUnit(const Unit &u) noexcept {
```

- **What:** What: добавляет строку (сущность ветви: вард, иллюзия, снаряд как юнит);
- **Low-level:** Low-level: копия Unit в хвост + версия++, вербов нет.
- **Cost:** Cost: одна копия строки, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия строки, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::AddUnit`

```cpp
template <typename T> fn::Option<uint32_t> AddUnit(const T &) noexcept {
```

- **What:** What: ловушка неявного смешения видов (Live/Now/Snap/Sim вместо строки):
- **Low-level:** Low-level: только компиляция; рантайм-кода нет.
- **Cost:** Cost: только компиляция; рантайм-кода нет.
- **Thread:** Thread: любая (отвергается везде). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::MoveTo`

```cpp
bool MoveTo(uint32_t i, Vec3 pos) noexcept {
```

- **What:** What: приказ движения внутри ветви (цель — точка; интеграция в Advance;
- **Low-level:** Low-level: копия точки в строку + версия++, вербов нет.
- **Cost:** Cost: O(дельт) поиск + копия, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск + копия, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Attack`

```cpp
bool Attack(uint32_t i, uint32_t target) noexcept {
```

- **What:** What: приказ атаки внутри ветви (цель — логический индекс; вне радиуса
- **Low-level:** Low-level: запись цели в строку + версия++, вербов нет.
- **Cost:** Cost: O(дельт) поиск + копия, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск + копия, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Cast`

```cpp
CastVerdict Cast(uint32_t i, uint32_t slot, uint32_t target) noexcept {
```

- **What:** What: способность ветви по слоту (W-03): проверки в порядке BadSlot
- **Low-level:** Low-level: чтение спеки + запись сроков + очередь Strike, вербов нет.
- **Cost:** Cost: O(дельт) поиски, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиски, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Mutable`

```cpp
Unit *Mutable(uint32_t i) noexcept {
```

- **What:** What: изменяемая строка для механик кодом (W-17): материализует дельту;
- **Low-level:** Low-level: EditRow (копия строки при промахе) + версия++, вербов нет.
- **Cost:** Cost: O(дельт) сравнений, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) сравнений, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::CastCustom`

```cpp
void CastCustom(uint32_t caster, uint32_t target, void (*mechanic)(World &, uint32_t, uint32_t) noexcept) noexcept {
```

- **What:** What: механика кодом без правки хоста (W-17): явная noexcept-функция
- **Low-level:** Low-level: прямой вызов указателя, вербов нет.
- **Cost:** Cost: вызов + версия++, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** вызов + версия++, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Advance`

```cpp
void Advance(Duration dt) noexcept {
```

- **What:** What: шаг времени ветви (W-05: тик 30 Гц; Coarse — один прыжок с серией
- **Low-level:** Low-level: интегрирование строк + очередь Strike, вербов нет.
- **Cost:** Cost: O(подшаги x строки + strikes), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(подшаги x строки + strikes), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Step`

```cpp
void Step() noexcept { Advance(cfg_.step); }
```

- **What:** What: один шаг модели (cfg.step, по умолчанию тик 30 Гц).
- **Low-level:** Low-level: Advance(cfg.step), вербов нет.
- **Cost:** Cost: как Advance на один тик, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** как Advance на один тик, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Fork`

```cpp
World Fork() const & noexcept {
```

- **What:** What: дешёвый форк (W-01): ребёнок заимствует родителя (таблица ссылок),
- **Low-level:** Low-level: шапка + Rng::Fork + только живые strikes (журнал строк не
- **Cost:** Cost: сотни байт, без аллокаций и локов.
- **Thread:** Thread: owning thread (родитель после этого заморожен — borrow-правило). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** сотни байт, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::DirtyRows`

```cpp
uint32_t DirtyRows() const noexcept { return parent_ == nullptr ? 0u : dirty_; }
```

- **What:** What: изменённых строк в журнале (0 у свежего форка; мера «размера
- **Low-level:** Low-level: чтение счётчика, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::ForkCostBytes`

```cpp
size_t ForkCostBytes() const noexcept {
```

- **What:** What: байты стоимости форка (шапка + изменённые строки + strikes
- **Low-level:** Low-level: арифметика счётчиков, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::HasUnknown`

```cpp
bool HasUnknown() const noexcept { return unknown_ != 0u; }
```

- **What:** What: ветвь содержит неизвестную механику (W-03/W-17: оценка должна
- **Low-level:** Low-level: чтение счётчика, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::UnknownCount`

```cpp
uint32_t UnknownCount() const noexcept { return unknown_; }
```

- **What:** What: число применений неизвестных механик в ветви.
- **Low-level:** Low-level: чтение счётчика, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::PendingCount`

```cpp
uint32_t PendingCount() const noexcept { return pending_count_; }
```

- **What:** What: strikes в полёте (Normal/Fine — точки каста и снаряды ждут своего
- **Low-level:** Low-level: чтение счётчика, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::DroppedStrikes`

```cpp
uint32_t DroppedStrikes() const noexcept { return dropped_strikes_; }
```

- **What:** What: сброшенных strikes при переполнении очереди (счётчик профайлера
- **Low-level:** Low-level: чтение счётчика, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::Hash`

```cpp
uint64_t Hash() const noexcept {
```

- **What:** What: детерминированный отпечаток состояния (время, все семантические
- **Low-level:** Low-level: FNV-1a 64 по семантическим полям (без паддинга), вербов нет.
- **Cost:** Cost: O(строки + strikes), без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(строки + strikes), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::BumpVersion`

```cpp
void BumpVersion() noexcept { ++version_; }
```

- **What:** What: счётчик мутаций (сторож borrow-правила для живых форков).
- **Low-level:** Low-level: инкремент поля, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::EditRow`

```cpp
Unit *EditRow(uint32_t i) noexcept {
```

- **What:** What: локальная строка для записи (COW: первая запись копирует строку
- **Low-level:** Low-level: скан журнала + копия строки при промахе, вербов нет.
- **Cost:** Cost: O(дельт) сравнений, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) сравнений, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::SpeedNow`

```cpp
float SpeedNow(const Unit &u) const noexcept {
```

- **What:** What: скорость с учётом замедления (стан обрабатывается вызывающим:
- **Low-level:** Low-level: чтение сроков, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::ArmorMult`

```cpp
static float ArmorMult(float armor) noexcept {
```

- **What:** What: множитель брони (формула Доты через именованный тюнинг).
- **Low-level:** Low-level: арифметика, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::ResistClamp`

```cpp
static float ResistClamp(float r) noexcept {
```

- **What:** What: зажим сопротивления магии в [0, 1] (1 — полный иммунитет).
- **Low-level:** Low-level: арифметика, вербов нет.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::ScheduleStrike`

```cpp
void ScheduleStrike(uint32_t caster, uint32_t target, float damage, DamageKind kind, float radius, float delay) noexcept {
```

- **What:** What: кладёт Strike в очередь (переполнение сбрасывает самый старый,
- **Low-level:** Low-level: сдвиг очереди при переполнении, вербов нет.
- **Cost:** Cost: O(strikes), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(strikes), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::DealDamage`

```cpp
void DealDamage(uint32_t target, float amount, DamageKind kind) noexcept {
```

- **What:** What: наносит урон одной строке (щит, броня/сопротивление, смерть).
- **Low-level:** Low-level: чтение/запись строки через EditRow, вербов нет.
- **Cost:** Cost: O(дельт) поиск, без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::DealSplash`

```cpp
void DealSplash(uint32_t caster, uint32_t primary, float amount, DamageKind kind, float radius, Vec3 center) noexcept {
```

- **What:** What: сплэш круга (W-03 области): первичная цель + все живые враждебные
- **Low-level:** Low-level: проход по строкам через DealDamage, вербов нет.
- **Cost:** Cost: O(строки), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::IntegrateMotion`

```cpp
void IntegrateMotion(float h) noexcept {
```

- **What:** What: движение и сближение за подшаг (прямая; недолёт — дальше, перелёт —
- **Low-level:** Low-level: интегрирование позиций строк, вербов нет.
- **Cost:** Cost: O(строки), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::TriggerAttacksCoarse`

```cpp
void TriggerAttacksCoarse(float t0, float h) noexcept {
```

- **What:** What: серия автоатак Coarse за прыжок [t0, t0 + h]: готовый и доставший
- **Low-level:** Low-level: счётчик ударов + DealDamage, вербов нет.
- **Cost:** Cost: O(строки x удары), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(строки x удары), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::TriggerAttacks`

```cpp
void TriggerAttacks() noexcept {
```

- **What:** What: триггеры автоатак Normal/Fine (в радиусе, откат готов: Strike
- **Low-level:** Low-level: очередь Strike + сроки готовности, вербов нет.
- **Cost:** Cost: O(строки), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::ProcessStrikes`

```cpp
void ProcessStrikes() noexcept {
```

- **What:** What: созревшие strikes (at <= time): урон/сплэш через DealSplash.
- **Low-level:** Low-level: проход очереди со swap-remove, вербов нет.
- **Cost:** Cost: O(strikes), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(strikes), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::World::ApplyRegen`

```cpp
void ApplyRegen(float h) noexcept {
```

- **What:** What: реген живых за подшаг (зажим в максимум).
- **Low-level:** Low-level: арифметика по строкам, вербов нет.
- **Cost:** Cost: O(строки), без аллокаций и локов.
- **Thread:** Thread: owning thread ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::sim::Capture`

```cpp
inline World World::Capture(SimConfig cfg) noexcept {
```

- **What:** What: тело World::Capture (определение вне класса — однострочные ctor
- **Low-level:** Low-level: World_GetSoAView + GameRules_GetTick, вербов мира больше нет.
- **Cost:** Cost: один скан SoA-колонок, без аллокаций и локов.
- **Thread:** Thread: игровой поток в фазе чтения тика (колонки — снимок этого тика). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика (колонки — снимок этого тика).
- **Price:** один скан SoA-колонок, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).