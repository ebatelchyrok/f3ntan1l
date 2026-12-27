# API: `sdk/include/dota/sim.hpp`

## `dota::sim::Unit::FromFrozen`

```cpp
static Unit FromFrozen(Handle id, const FrozenRow &row) noexcept {
```

- **What:** явное преобразование замороженной строки снимка в строку ветви (единственный путь Snap -> World: колонки есть, остальное — тюнинг по умолчанию; caller уточняет поля напрямую — они публичные).
- **Low-level:** копия полей FrozenRow + CurrentEpoch не читает (эпоху ставит
- **Cost:** одна копия строки, без аллокаций и локов.
- **Thread:** любой (FrozenRow — свои байты, без контекста).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — одна копия строки, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Config`

```cpp
SimConfig Config() const noexcept { return cfg_; }
```

- **What:** конфиг ветви (точность/шаг/горизонт/сид).
- **Low-level:** копия поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::SetConfig`

```cpp
void SetConfig(SimConfig cfg) noexcept {
```

- **What:** меняет конфиг ветви (точность на выбор задачей, W-04); сид применяется сразу — будущие Fine-броски идут от нового сида.
- **Low-level:** копия поля + Rng::Seed + версия++, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** owning thread (корень — пока нет живых форков).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::FidelityLevel`

```cpp
Fidelity FidelityLevel() const noexcept { return cfg_.fidelity; }
```

- **What:** уровень точности ветви.
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::SetFidelity`

```cpp
void SetFidelity(Fidelity f) noexcept {
```

- **What:** меняет точность на ходу (поиск начинает грубо, уточняет лучших).
- **Low-level:** запись поля + версия++, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** owning thread (корень — пока нет живых форков).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Size`

```cpp
uint32_t Size() const noexcept {
```

- **What:** число логических строк (корень: count_; ветвь: база + свои новые).
- **Low-level:** чтение счётчиков, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Epoch`

```cpp
uint32_t Epoch() const noexcept { return epoch_; }
```

- **What:** эпоха закрепления (тик захвата; 0 — часов хоста не было).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::HasClock`

```cpp
bool HasClock() const noexcept { return epoch_ != 0u; }
```

- **What:** были ли у хоста часы тика (ложь — эпоха неизвестна, как
- **Low-level:** сравнение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Time`

```cpp
Duration Time() const noexcept { return Duration{time_}; }
```

- **What:** время ветви (секунды симуляции от захвата).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Tick`

```cpp
uint32_t Tick() const noexcept {
```

- **What:** тик ветви (30 Гц от времени; W-05: шаг равен тику игры; округление — граница тика при fp-накоплении лежит на ±1e-6).
- **Low-level:** деление времени на tick_dt, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Version`

```cpp
uint32_t Version() const noexcept { return version_; }
```

- **What:** версия мутаций (dev-сторож borrow-правила: чтение ветви сверяет версию родителя с закреплённой на Fork).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Get`

```cpp
const Unit &Get(uint32_t i) const noexcept {
```

- **What:** строкa по логическому индексу (ветвь: своя дельта, иначе строка родителя на момент Fork; корень-мутатор при живых детях — FN_ASSERT).
- **Low-level:** скан журнала дельт + ссылка на поле, вербов нет.
- **Cost:** O(дельт) сравнений, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дельт) сравнений, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::AddUnit`

```cpp
fn::Option<uint32_t> AddUnit(const Unit &u) noexcept {
```

- **What:** добавляет строку (сущность ветви: вард, иллюзия, снаряд как юнит); в ветви — дельтой поверх базы. Пусто, когда таблица полна.
- **Low-level:** копия Unit в хвост + версия++, вербов нет.
- **Cost:** одна копия строки, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — одна копия строки, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::AddUnit`

```cpp
template <typename T> fn::Option<uint32_t> AddUnit(const T &) noexcept {
```

- **What:** ловушка неявного смешения видов (Live/Now/Snap/Sim вместо строки): в World попадают только явные строки Unit (FromFrozen + прямые поля).
- **Low-level:** только компиляция; рантайм-кода нет.
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая (отвергается везде).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::sim::World::MoveTo`

```cpp
bool MoveTo(uint32_t i, Vec3 pos) noexcept {
```

- **What:** приказ движения внутри ветви (цель — точка; интеграция в Advance; сбрасывает приказ атаки, как новый ордер в игре). Ложь — плохой индекс или юнит мёртв (стан не мешает отдать приказ, он мешает идти).
- **Low-level:** копия точки в строку + версия++, вербов нет.
- **Cost:** O(дельт) поиск + копия, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск + копия, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Attack`

```cpp
bool Attack(uint32_t i, uint32_t target) noexcept {
```

- **What:** приказ атаки внутри ветви (цель — логический индекс; вне радиуса юнит сближается сам, как attack-move; сбрасывает приказ движения). Ложь — плохой индекс, мёртвый свой/чужой.
- **Low-level:** запись цели в строку + версия++, вербов нет.
- **Cost:** O(дельт) поиск + копия, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск + копия, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Cast`

```cpp
CastVerdict Cast(uint32_t i, uint32_t slot, uint32_t target) noexcept {
```

- **What:** способность ветви по слоту (W-03): проверки в порядке BadSlot (слот вне диапазона), CasterDead, Stunned, Silenced, BadSlot (пустой слот), TargetDead, OutOfRange, NoMana, OnCooldown; мана списывается, откат ставится, урон летит Strike'ом (Coarse — сразу, иначе — после точки каста; radius — круг-сплэш). Неизвестная механика (known == false) кастуется как описано и помечает ветвь HasUnknown.
- **Low-level:** чтение спеки + запись сроков + очередь Strike, вербов нет.
- **Cost:** O(дельт) поиски, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиски, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Mutable`

```cpp
Unit *Mutable(uint32_t i) noexcept {
```

- **What:** изменяемая строка для механик кодом (W-17): материализует дельту; null — плохой индекс. Обычный код пользуется MoveTo/Attack/Cast.
- **Low-level:** EditRow (копия строки при промахе) + версия++, вербов нет.
- **Cost:** O(дельт) сравнений, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дельт) сравнений, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::CastCustom`

```cpp
void CastCustom(uint32_t caster, uint32_t target, void (*mechanic)(World &, uint32_t, uint32_t) noexcept) noexcept {
```

- **What:** механика кодом без правки хоста (W-17): явная noexcept-функция (World&, caster, target) применяется сразу (стан Хекса, развеивание); строки меняет через Mutable, читает через Get.
- **Low-level:** прямой вызов указателя, вербов нет.
- **Cost:** вызов + версия++, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — вызов + версия++, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Advance`

```cpp
void Advance(Duration dt) noexcept {
```

- **What:** шаг времени ветви (W-05: тик 30 Гц; Coarse — один прыжок с серией ударов (первый сразу + по одному на интервал в горизонте), Normal/Fine — подшаги не крупнее тика; прыжок к событию бесплатен: препятствий нет, движение линейно). Движение, сближение, триггеры атак, точки каста, снаряды, реген, откаты — абсолютными сроками. dt свыше max_advance_sec (30 с) урезается до него: вызывающий видит итог через Time().
- **Low-level:** интегрирование строк + очередь Strike, вербов нет.
- **Cost:** O(подшаги x строки + strikes), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(подшаги x строки + strikes), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Step`

```cpp
void Step() noexcept { Advance(cfg_.step); }
```

- **What:** один шаг модели (cfg.step, по умолчанию тик 30 Гц).
- **Low-level:** Advance(cfg.step), вербов нет.
- **Cost:** как Advance на один тик, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — как Advance на один тик, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Fork`

```cpp
World Fork() const & noexcept {
```

- **What:** дешёвый форк (W-01): ребёнок заимствует родителя (таблица ссылок), строки общие до первой записи; Rng делится через Fork, эпоха и время закрепляются, очередь в полёте и счётчики unknown/dropped наследуются (состояние мира, не превышающее kStrikeCapacity). DirtyRows ребёнка — 0.
- **Low-level:** шапка + Rng::Fork + только живые strikes (журнал строк не
- **Cost:** сотни байт, без аллокаций и локов.
- **Thread:** owning thread (родитель после этого заморожен — borrow-правило).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — сотни байт, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::DirtyRows`

```cpp
uint32_t DirtyRows() const noexcept { return parent_ == nullptr ? 0u : dirty_; }
```

- **What:** изменённых строк в журнале (0 у свежего форка; мера «размера изменений», которым ограничена стоимость форка).
- **Low-level:** чтение счётчика, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::ForkCostBytes`

```cpp
size_t ForkCostBytes() const noexcept {
```

- **What:** байты стоимости форка (шапка + изменённые строки + strikes в полёте): верхняя граница копирования при Fork/первых записях.
- **Low-level:** арифметика счётчиков, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::HasUnknown`

```cpp
bool HasUnknown() const noexcept { return unknown_ != 0u; }
```

- **What:** ветвь содержит неизвестную механику (W-03/W-17: оценка должна снизить уверенность, а не делать вид, что всё точно).
- **Low-level:** чтение счётчика, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::UnknownCount`

```cpp
uint32_t UnknownCount() const noexcept { return unknown_; }
```

- **What:** число применений неизвестных механик в ветви.
- **Low-level:** чтение счётчика, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::PendingCount`

```cpp
uint32_t PendingCount() const noexcept { return pending_count_; }
```

- **What:** strikes в полёте (Normal/Fine — точки каста и снаряды ждут своего времени; Coarse — задержка нулевая, но strike живёт до ближайшего
- **Low-level:** чтение счётчика, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::DroppedStrikes`

```cpp
uint32_t DroppedStrikes() const noexcept { return dropped_strikes_; }
```

- **What:** сброшенных strikes при переполнении очереди (счётчик профайлера
- **Low-level:** чтение счётчика, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::Hash`

```cpp
uint64_t Hash() const noexcept {
```

- **What:** детерминированный отпечаток состояния (время, все семантические поля строк, очередь strikes, unknown, Rng, конфиг): одна и та же ветка + одни и те же вводы — один и тот же хеш (транспозиции поиска W-09, тесты детерминизма). Миры с разным будущим (сало, приказы, слоу, снаряды в полёте) дают разный хеш. Адреса не хешируются.
- **Low-level:** FNV-1a 64 по семантическим полям (без паддинга), вербов нет.
- **Cost:** O(строки + strikes), без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(строки + strikes), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::BumpVersion`

```cpp
void BumpVersion() noexcept { ++version_; }
```

- **What:** счётчик мутаций (сторож borrow-правила для живых форков).
- **Low-level:** инкремент поля, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::EditRow`

```cpp
Unit *EditRow(uint32_t i) noexcept {
```

- **What:** локальная строка для записи (COW: первая запись копирует строку родителя в журнал; null — плохой индекс или мёртвый юнит... нет: null только при плохом индексе; мёртвые строки пишутся (труп — данные)).
- **Low-level:** скан журнала + копия строки при промахе, вербов нет.
- **Cost:** O(дельт) сравнений, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дельт) сравнений, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::SpeedNow`

```cpp
float SpeedNow(const Unit &u) const noexcept {
```

- **What:** скорость с учётом замедления (стан обрабатывается вызывающим: стоящий не идёт и не бьёт).
- **Low-level:** чтение сроков, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::ArmorMult`

```cpp
static float ArmorMult(float armor) noexcept {
```

- **What:** множитель брони (формула Доты через именованный тюнинг).
- **Low-level:** арифметика, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::ResistClamp`

```cpp
static float ResistClamp(float r) noexcept {
```

- **What:** зажим сопротивления магии в [0, 1] (1 — полный иммунитет).
- **Low-level:** арифметика, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::ScheduleStrike`

```cpp
void ScheduleStrike(uint32_t caster, uint32_t target, float damage, DamageKind kind, float radius, float delay) noexcept {
```

- **What:** кладёт Strike в очередь (переполнение сбрасывает самый старый, детерминировано; Coarse обнуляет задержку сам — урон мгновенный).
- **Low-level:** сдвиг очереди при переполнении, вербов нет.
- **Cost:** O(strikes), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(strikes), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::DealDamage`

```cpp
void DealDamage(uint32_t target, float amount, DamageKind kind) noexcept {
```

- **What:** наносит урон одной строке (щит, броня/сопротивление, смерть).
- **Low-level:** чтение/запись строки через EditRow, вербов нет.
- **Cost:** O(дельт) поиск, без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(дельт) поиск, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::DealSplash`

```cpp
void DealSplash(uint32_t caster, uint32_t primary, float amount, DamageKind kind, float radius, Vec3 center) noexcept {
```

- **What:** сплэш круга (W-03 области): первичная цель + все живые враждебные в радиусе от её позиции на момент удара (своя команда не задевается).
- **Low-level:** проход по строкам через DealDamage, вербов нет.
- **Cost:** O(строки), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::IntegrateMotion`

```cpp
void IntegrateMotion(float h) noexcept {
```

- **What:** движение и сближение за подшаг (прямая; недолёт — дальше, перелёт — встать в точку; стан — стоять; attack-move — к живой цели, если вне радиуса; мёртвая цель погоню не держит — идёт приказ движения).
- **Low-level:** интегрирование позиций строк, вербов нет.
- **Cost:** O(строки), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::TriggerAttacksCoarse`

```cpp
void TriggerAttacksCoarse(float t0, float h) noexcept {
```

- **What:** серия автоатак Coarse за прыжок [t0, t0 + h]: готовый и доставший (дальность — по конечным позициям) бьёт сразу, дальше — по одному на интервал; урон — напрямую через DealDamage, мимо очереди (снарядов нет, щит считается честно по ударам). Стан/откат сдвигают первый удар.
- **Low-level:** счётчик ударов + DealDamage, вербов нет.
- **Cost:** O(строки x удары), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(строки x удары), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::TriggerAttacks`

```cpp
void TriggerAttacks() noexcept {
```

- **What:** триггеры автоатак Normal/Fine (в радиусе, откат готов: Strike с точкой удара и полётом снаряда; Coarse идёт через TriggerAttacksCoarse).
- **Low-level:** очередь Strike + сроки готовности, вербов нет.
- **Cost:** O(строки), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::ProcessStrikes`

```cpp
void ProcessStrikes() noexcept {
```

- **What:** созревшие strikes (at <= time): урон/сплэш через DealSplash.
- **Low-level:** проход очереди со swap-remove, вербов нет.
- **Cost:** O(strikes), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(strikes), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::World::ApplyRegen`

```cpp
void ApplyRegen(float h) noexcept {
```

- **What:** реген живых за подшаг (зажим в максимум).
- **Low-level:** арифметика по строкам, вербов нет.
- **Cost:** O(строки), без аллокаций и локов.
- **Thread:** owning thread ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(строки), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::sim::Capture`

```cpp
inline World World::Capture(SimConfig cfg) noexcept {
```

- **What:** тело World::Capture (определение вне класса — однострочные ctor с пустым телом иначе склеиваются с ним в tools/api_docs.py).
- **Low-level:** World_GetSoAView + GameRules_GetTick, вербов мира больше нет.
- **Cost:** один скан SoA-колонок, без аллокаций и локов.
- **Thread:** игровой поток в фазе чтения тика (колонки — снимок этого тика).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика (колонки — снимок этого тика).
- **Price:** Cheap — один скан SoA-колонок, без аллокаций и локов.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).