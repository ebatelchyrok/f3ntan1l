# API: `sdk/include/dota/value_kinds.hpp`

## `dota::CurrentEpoch`

```cpp
inline uint32_t CurrentEpoch() noexcept {
```

- **What:** What: текущая эпоха кольца версий (тик хоста). 0 — часов хоста нет
- **Low-level:** Low-level: GameRules_GetTick через detail::g_Api, вербов не меняет.
- **Cost:** Cost: один вызов верба, без аллокаций и локов.
- **Thread:** Thread: любой; вызывающий должен держать эпоху закреплённой (см. Snap). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один вызов верба, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::HasTickClock`

```cpp
inline bool HasTickClock() noexcept {
```

- **What:** What: есть ли у хоста часы тика (можно ли закрепить эпоху пином).
- **Low-level:** Low-level: проверка таблицы вербов, без вызова.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: любой. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::HasRow`

```cpp
constexpr bool HasRow() const noexcept { return has_row; }
```

- **What:** What: есть ли замороженная строка (сущность была в колонках при захвате).
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::Id`

```cpp
constexpr Handle Id() const noexcept { return id; }
```

- **What:** What: идентификатор замороженной строки (сериал включён).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::Pos`

```cpp
constexpr Vec3 Pos() const noexcept { return pos; }
```

- **What:** What: замороженная позиция тика N (нули, если строки нет).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::Hp`

```cpp
constexpr float Hp() const noexcept { return hp; }
```

- **What:** What: замороженное здоровье тика N (0, если строки нет).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::MaxHp`

```cpp
constexpr float MaxHp() const noexcept { return max_hp; }
```

- **What:** What: замороженный максимум здоровья тика N (0, если строки нет).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::Mana`

```cpp
constexpr float Mana() const noexcept { return mana; }
```

- **What:** What: замороженная мана тика N (0, если строки нет).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::Team`

```cpp
constexpr uint8_t Team() const noexcept { return team; }
```

- **What:** What: замороженная команда тика N (сырой байт колонки, 0 — нет строки).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::Flags`

```cpp
constexpr uint32_t Flags() const noexcept { return flags; }
```

- **What:** What: замороженные флаги тика N (0, если строки нет).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::Alive`

```cpp
constexpr bool Alive() const noexcept {
```

- **What:** What: был ли жив на момент захвата (бит kFlagAlive замороженных флагов).
- **Low-level:** Low-level: битовая проверка поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FrozenRow::IsHero`

```cpp
constexpr bool IsHero() const noexcept {
```

- **What:** What: был ли героем на момент захвата (бит kFlagHero).
- **Low-level:** Low-level: битовая проверка поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FreezeRow`

```cpp
inline FrozenRow FreezeRow(Handle id) noexcept {
```

- **What:** What: копирует строку колонок SoA для ручки в момент вызова (заморозка).
- **Low-level:** Low-level: World_GetSoAView + линейный скан окна по полному Handle
- **Cost:** Cost: один скан окна в холодном пути, без аллокаций и локов.
- **Thread:** Thread: игровой поток в фазе чтения тика; с воркера — только пока жив Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика; с воркера — только пока жив
- **Price:** один скан окна в холодном пути, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::FreezeRowAt`

```cpp
inline FrozenRow FreezeRowAt(const SoAEntityView &v, size_t row, Handle id) noexcept {
```

- **What:** What: copies one SoA row by index (the fused query path already knows the
- **Low-level:** Low-level: lane copies from the same view the pass ran over, no verbs.
- **Cost:** Cost: O(1); no allocation.
- **Thread:** Thread: any thread holding the view (game thread for live views, any live Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1); no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireSnapIn`

```cpp
template <typename Ctx> constexpr void RequireSnapIn() noexcept {
```

- **What:** What: запрет чтения Snap<T> вне Game/Worker/Draw (снимок закреплённой эпохи).
- **Low-level:** Low-level: только компиляция; рантайм-кода нет.
- **Cost:** Cost: только компиляция; рантайм-кода нет.
- **Thread:** Thread: любая; вычисляется константно. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** build 11300839

## `dota::Snap::Epoch`

```cpp
constexpr uint32_t Epoch() const noexcept { return epoch_; }
```

- **What:** What: эпоха закрепления (тик кольца В0-2).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Snap::IsPinned`

```cpp
constexpr bool IsPinned() const noexcept { return pinned_; }
```

- **What:** What: привязан ли снимок к часам хоста (ложь — эпоха неизвестна).
- **Low-level:** Low-level: чтение флага, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Snap::Frozen`

```cpp
const FrozenRow &Frozen() const noexcept { return frozen_; }
```

- **What:** What: замороженные поля тика N (Publish следующих тиков их не меняет).
- **Low-level:** Low-level: ссылка на поле, вербов не вызывает.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Snap::Value`

```cpp
const T &Value(const ctx::GameCtx &) const noexcept { return val_; }
```

- **What:** What: пин идентификатора из GameCtx (геттеры через T читают живой мир,
- **Low-level:** Low-level: ссылка на поле, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Snap::Value`

```cpp
template <typename Ctx> const T &Value(const Ctx &) const noexcept {
```

- **What:** What: запрет пина вне GameCtx (см. RequireSnapIn): воркер/кадр читают
- **Low-level:** Low-level: только компиляция; рантайм-кода нет.
- **Cost:** Cost: только компиляция; рантайм-кода нет.
- **Thread:** Thread: любая (отвергается везде, кроме GameCtx). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** build 11300839

## `dota::Snap::Live`

```cpp
::dota::Live<T> Live() const noexcept { return ::dota::Live<T>(val_); }
```

- **What:** What: понижает снимок до хранимой ручки; успешно всегда.
- **Low-level:** Low-level: конструктор Live из Id вида, без обращения к хосту.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any (вид открывается позже через live.Now(g)). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Snap::PinSnapRow`

```cpp
template <typename U> friend Snap<U> PinSnapRow(const U &, FrozenRow, uint32_t, bool) noexcept;
```

- **What:** What: pins with an already-frozen row (see the PinSnapRow factory below).
- **Low-level:** What: pins with an already-frozen row (see the PinSnapRow factory below). Low-level: Snap ctor with the given row, epoch and pin flag.
- **Cost:** Cost: one copy; no allocation.
- **Thread:** Thread: any thread holding the view. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one copy; no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::CaptureSnap`

```cpp
template <typename T> Snap<T> CaptureSnap(const T &v) noexcept {
```

- **What:** What: закрепляет копию вида за текущей эпохой хоста и морозит поля.
- **Low-level:** Low-level: CurrentEpoch() + конструктор Snap (копия T + FreezeRow).
- **Cost:** Cost: копия T + скан окна колонок, без аллокаций и локов.
- **Thread:** Thread: game thread в фазе чтения тика. Thread level: Game Phase: game thread в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread в фазе чтения тика.
- **Price:** копия T + скан окна колонок, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::PinSnapRow`

```cpp
template <typename T> Snap<T> PinSnapRow(const T &v, FrozenRow row, uint32_t epoch, bool pinned) noexcept {
```

- **What:** What: pins a value with an already-frozen row (the row comes from the same
- **Low-level:** Low-level: Snap ctor with the given row, epoch and pin flag.
- **Cost:** Cost: one copy; no allocation.
- **Thread:** Thread: any thread holding the view. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one copy; no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::Ghost::FromSeen`

```cpp
static Ghost FromSeen(const Live<T> &h, const T &v, float confidence, uint32_t tick) noexcept {
```

- **What:** What: строит призрак из живой ручки и последнего виденного значения.
- **Low-level:** Low-level: копии ручки и значения + FreezeRow(Id()) в момент вызова.
- **Cost:** Cost: две копии + скан окна колонок, без аллокаций и локов.
- **Thread:** Thread: game thread (вызывает хост при уходе сущности в туман). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** две копии + скан окна колонок, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Ghost::Last`

```cpp
const T &Last() const noexcept { return last_; }
```

- **What:** What: пин последнего известного значения (везде, без контекста).
- **Low-level:** Low-level: ссылка на поле, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Ghost::Frozen`

```cpp
const FrozenRow &Frozen() const noexcept { return frozen_; }
```

- **What:** What: замороженные поля последнего наблюдения (туман их не меняет).
- **Low-level:** Low-level: ссылка на поле, вербов не вызывает.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Ghost::Confidence`

```cpp
float Confidence() const noexcept { return confidence_; }
```

- **What:** What: уверенность в значении, шкала fn::Estimate [0,1].
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Ghost::SeenTick`

```cpp
uint32_t SeenTick() const noexcept { return seen_tick_; }
```

- **What:** What: тик последнего наблюдения (эпоха кольца).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Ghost::Since`

```cpp
uint32_t Since(uint32_t now_tick) const noexcept {
```

- **What:** What: тиков с момента наблюдения (насыщение: тик из будущего — 0).
- **Low-level:** Low-level: вычитание тиков, вербов не вызывает.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Ghost::Estimate`

```cpp
fn::Estimate<T> Estimate() const noexcept {
```

- **What:** What: значение как оценка с уверенностью (предсказание для I/решений).
- **Low-level:** Low-level: сборка fn::Estimate из полей, вербов не вызывает.
- **Cost:** Cost: одна копия T, без аллокаций и локов.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия T, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Ghost::Now`

```cpp
fn::Option<::dota::Now<T>> Now(const ctx::GameCtx &g) const noexcept {
```

- **What:** What: пробует открыть живой вид (сущность вышла из тумана); пусто, если
- **Low-level:** Low-level: Live::Now(g) по хранимой ручке (сериальная проверка хоста).
- **Cost:** Cost: как Live::Now; без аллокаций и локов.
- **Thread:** Thread: игровой поток в фазе чтения тика. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** как Live::Now; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Sim::Frozen`

```cpp
const FrozenRow &Frozen(const Branch &b) const noexcept {
```

- **What:** What: замороженные поля на входе в ветвь (только с токеном своей ветви).
- **Low-level:** Low-level: сверка токена + ссылка на поле, вербов не вызывает.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: worker pool, внутри ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Sim::Frozen`

```cpp
template <typename Ctx> const FrozenRow &Frozen(const Ctx &) const noexcept {
```

- **What:** What: запрет чтения полей ветви как обычного контекста (см. ниже).
- **Low-level:** Low-level: только компиляция; рантайм-кода нет (см. RequireTickLocal
- **Cost:** Cost: только компиляция; рантайм-кода нет.
- **Thread:** Thread: любая (отвергается везде, включая WorkerCtx: контекст — не ветвь). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** build 11300839

## `dota::Sim::Value`

```cpp
const T &Value(const Branch &b) const noexcept {
```

- **What:** What: значение внутри ветви (только с токеном своей живой ветви).
- **Low-level:** Low-level: сверка токена + ссылка на поле, вербов не вызывает.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: worker pool, внутри ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Sim::Value`

```cpp
T &Value(const Branch &b) noexcept {
```

- **What:** What: изменяемое значение внутри ветви (симулированные приказы ветви).
- **Low-level:** Low-level: сверка токена + ссылка на поле, вербов не вызывает.
- **Cost:** Cost: ноль; без аллокаций и локов.
- **Thread:** Thread: worker pool, внутри ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль; без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::Sim::Value`

```cpp
template <typename Ctx> const T &Value(const Ctx &) const noexcept {
```

- **What:** What: запрет чтения ветви как обычного контекста (см. ниже).
- **Low-level:** Low-level: только компиляция; рантайм-кода нет (см. RequireTickLocal
- **Cost:** Cost: только компиляция; рантайм-кода нет.
- **Thread:** Thread: любая (отвергается везде, включая WorkerCtx: нужен Branch). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** build 11300839

## `dota::Of`

```cpp
template <typename T> fn::Option<Sim<T>> Branch::Of(const Live<T> &live) const noexcept {
```

- **What:** What: вводит ручку в ветвь (сущности нет в ветви — пусто).
- **Low-level:** Low-level: копия Handle-обёртки + заморозка строки колонок на входе в
- **Cost:** Cost: копия T + скан окна колонок, без аллокаций и локов.
- **Thread:** Thread: worker pool, внутри ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия T + скан окна колонок, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::OfFrozen`

```cpp
template <typename T> fn::Option<Sim<T>> Branch::OfFrozen(const Live<T> &live, FrozenRow row) const noexcept {
```

- **What:** What: вводит ручку в ветвь с уже замороженной строкой (см. Branch::OfFrozen:
- **Low-level:** Low-level: копия T + готовая строка; стор-типы подтягиваются из живого
- **Cost:** Cost: копия T, без аллокаций и локов.
- **Thread:** Thread: worker pool, внутри ветви. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия T, без аллокаций и локов.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireSimLocal`

```cpp
template <typename T> constexpr void RequireSimLocal() noexcept {
```

- **What:** What: запрет хранения Sim<T> в долгоживущем состоянии (поле структуры,
- **Low-level:** Low-level: ContainsSim (прямой Sim, Option<Sim>, Sim в поле агрегата на
- **Cost:** Cost: только компиляция; рантайм-кода нет.
- **Thread:** Thread: любая; вычисляется константно. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).