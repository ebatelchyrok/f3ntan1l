# API: `sdk/include/dota/value_kinds.hpp`

## `dota::CurrentEpoch`

```cpp
inline uint32_t CurrentEpoch() noexcept {
```

- **What:** текущая эпоха кольца версий (тик хоста). 0 — часов хоста нет (верб недоступен): пина нет, такой тик неотличим от непривязанного.
- **Low-level:** GameRules_GetTick через detail::g_Api, вербов не меняет.
- **Cost:** один вызов верба, без аллокаций и локов.
- **Thread:** любой; вызывающий должен держать эпоху закреплённой (см. Snap).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один вызов верба, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::HasTickClock`

```cpp
inline bool HasTickClock() noexcept {
```

- **What:** есть ли у хоста часы тика (можно ли закрепить эпоху пином).
- **Low-level:** проверка таблицы вербов, без вызова.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::HasRow`

```cpp
constexpr bool HasRow() const noexcept { return has_row; }
```

- **What:** есть ли замороженная строка (сущность была в колонках при захвате).
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::Id`

```cpp
constexpr Handle Id() const noexcept { return id; }
```

- **What:** идентификатор замороженной строки (сериал включён).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::Pos`

```cpp
constexpr Vec3 Pos() const noexcept { return pos; }
```

- **What:** замороженная позиция тика N (нули, если строки нет).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::Hp`

```cpp
constexpr float Hp() const noexcept { return hp; }
```

- **What:** замороженное здоровье тика N (0, если строки нет).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::MaxHp`

```cpp
constexpr float MaxHp() const noexcept { return max_hp; }
```

- **What:** замороженный максимум здоровья тика N (0, если строки нет).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::Mana`

```cpp
constexpr float Mana() const noexcept { return mana; }
```

- **What:** замороженная мана тика N (0, если строки нет).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::Team`

```cpp
constexpr uint8_t Team() const noexcept { return team; }
```

- **What:** замороженная команда тика N (сырой байт колонки, 0 — нет строки).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::Flags`

```cpp
constexpr uint32_t Flags() const noexcept { return flags; }
```

- **What:** замороженные флаги тика N (0, если строки нет).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::Alive`

```cpp
constexpr bool Alive() const noexcept {
```

- **What:** был ли жив на момент захвата (бит kFlagAlive замороженных флагов).
- **Low-level:** битовая проверка поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FrozenRow::IsHero`

```cpp
constexpr bool IsHero() const noexcept {
```

- **What:** был ли героем на момент захвата (бит kFlagHero).
- **Low-level:** битовая проверка поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FreezeRow`

```cpp
inline FrozenRow FreezeRow(Handle id) noexcept {
```

- **What:** копирует строку колонок SoA для ручки в момент вызова (заморозка).
- **Low-level:** World_GetSoAView + линейный скан окна по полному Handle (сериал включён; тот же приём, что LiveStoreLookup::Find); вербов мира нет.
- **Cost:** один скан окна в холодном пути, без аллокаций и локов.
- **Thread:** игровой поток в фазе чтения тика; с воркера — только пока жив снимок (заимствованная память колонок валидна, пока хост её не переписал).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика; с воркера — только пока жив снимок (заимствованная память колонок валидна, пока хост её не переписал).
- **Price:** Cheap — один скан окна в холодном пути, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::FreezeRowAt`

```cpp
inline FrozenRow FreezeRowAt(const SoAEntityView &v, size_t row, Handle id) noexcept {
```

- **What:** copies one SoA row by index (the fused query path already knows the
- **Low-level:** lane copies from the same view the pass ran over, no verbs.
- **Cost:** O(1); no allocation.
- **Thread:** any thread holding the view (game thread for live views, any live snapshot/branch view on a worker).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::RequireSnapIn`

```cpp
template <typename Ctx> constexpr void RequireSnapIn() noexcept {
```

- **What:** запрет чтения Snap<T> вне Game/Worker/Draw (снимок закреплённой эпохи).
- **Low-level:** только компиляция; рантайм-кода нет.
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая; вычисляется константно.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::Branch::Of`

```cpp
template <typename T> fn::Option<Sim<T>> Of(const Live<T> &live) const noexcept;
```

- **What:** вводит ручку в ветвь (сущности нет в ветви — пусто).
- **Low-level:** копия значения + заморозка строки колонок на входе в ветвь; типы-данные из сторов (CTree/CRune/CWard) подтягиваются из живого стора тем же окном, что Live::Now (голый probe(h) несёт только id). Проверка живости внутри ветви — волна 6; сейчас пусто только при мёртвой ручке/ветви.
- **Cost:** копия T + скан окна стора/колонок, без аллокаций и локов.
- **Thread:** worker pool, внутри ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия T + скан окна стора/колонок, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Branch::OfFrozen`

```cpp
template <typename T> fn::Option<Sim<T>> OfFrozen(const Live<T> &live, FrozenRow row) const noexcept;
```

- **What:** вводит ручку в ветвь с уже замороженной строкой (fused путь знает
- **Low-level:** копия значения + готовая строка колонок, без вербов.
- **Cost:** копия T, без аллокаций и локов.
- **Thread:** worker pool, внутри ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия T, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Branch::Token`

```cpp
constexpr const void *Token() const noexcept { return tok_; }
```

- **What:** токен ветви для сверки внутри Sim<T> (только friend-доступ).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Snap::Epoch`

```cpp
constexpr uint32_t Epoch() const noexcept { return epoch_; }
```

- **What:** эпоха закрепления (тик кольца В0-2).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Snap::IsPinned`

```cpp
constexpr bool IsPinned() const noexcept { return pinned_; }
```

- **What:** привязан ли снимок к часам хоста (ложь — эпоха неизвестна).
- **Low-level:** чтение флага, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Snap::Frozen`

```cpp
const FrozenRow &Frozen() const noexcept { return frozen_; }
```

- **What:** замороженные поля тика N (Publish следующих тиков их не меняет).
- **Low-level:** ссылка на поле, вербов не вызывает.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Snap::Value`

```cpp
const T &Value(const ctx::GameCtx &) const noexcept { return val_; }
```

- **What:** пин идентификатора из GameCtx (геттеры через T читают живой мир, как в Now, — легально только на игровом потоке).
- **Low-level:** ссылка на поле, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Snap::Value`

```cpp
template <typename Ctx> const T &Value(const Ctx &) const noexcept {
```

- **What:** запрет пина вне GameCtx (см. RequireSnapIn): воркер/кадр читают снимок только через Frozen() (свои байты тика N, без вербов).
- **Low-level:** только компиляция; рантайм-кода нет.
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая (отвергается везде, кроме GameCtx).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::Snap::Live`

```cpp
::dota::Live<T> Live() const noexcept { return ::dota::Live<T>(val_); }
```

- **What:** понижает снимок до хранимой ручки; успешно всегда.
- **Low-level:** конструктор Live из Id вида, без обращения к хосту.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any (вид открывается позже через live.Now(g)).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Snap::PinSnapRow`

```cpp
template <typename U> friend Snap<U> PinSnapRow(const U &, FrozenRow, uint32_t, bool) noexcept;
```

- **What:** pins with an already-frozen row (see the PinSnapRow factory below).
- **Low-level:** Snap ctor with the given row, epoch and pin flag.
- **Cost:** one copy; no allocation.
- **Thread:** any thread holding the view.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one copy; no allocation.
- **Source:** —
- **Since:** —

## `dota::CaptureSnap`

```cpp
template <typename T> Snap<T> CaptureSnap(const T &v) noexcept {
```

- **What:** закрепляет копию вида за текущей эпохой хоста и морозит поля.
- **Low-level:** CurrentEpoch() + конструктор Snap (копия T + FreezeRow).
- **Cost:** копия T + скан окна колонок, без аллокаций и локов.
- **Thread:** game thread в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread в фазе чтения тика.
- **Price:** Cheap — копия T + скан окна колонок, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::PinSnapRow`

```cpp
template <typename T> Snap<T> PinSnapRow(const T &v, FrozenRow row, uint32_t epoch, bool pinned) noexcept {
```

- **What:** pins a value with an already-frozen row (the row comes from the same
- **Low-level:** Snap ctor with the given row, epoch and pin flag.
- **Cost:** one copy; no allocation.
- **Thread:** any thread holding the view.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one copy; no allocation.
- **Source:** —
- **Since:** —

## `dota::Ghost::FromSeen`

```cpp
static Ghost FromSeen(const Live<T> &h, const T &v, float confidence, uint32_t tick) noexcept {
```

- **What:** строит призрак из живой ручки и последнего виденного значения.
- **Low-level:** копии ручки и значения + FreezeRow(Id()) в момент вызова.
- **Cost:** две копии + скан окна колонок, без аллокаций и локов.
- **Thread:** game thread (вызывает хост при уходе сущности в туман).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — две копии + скан окна колонок, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ghost::Last`

```cpp
const T &Last() const noexcept { return last_; }
```

- **What:** пин последнего известного значения (везде, без контекста).
- **Low-level:** ссылка на поле, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ghost::Frozen`

```cpp
const FrozenRow &Frozen() const noexcept { return frozen_; }
```

- **What:** замороженные поля последнего наблюдения (туман их не меняет).
- **Low-level:** ссылка на поле, вербов не вызывает.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ghost::Confidence`

```cpp
float Confidence() const noexcept { return confidence_; }
```

- **What:** уверенность в значении, шкала fn::Estimate [0,1].
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ghost::SeenTick`

```cpp
uint32_t SeenTick() const noexcept { return seen_tick_; }
```

- **What:** тик последнего наблюдения (эпоха кольца).
- **Low-level:** чтение поля, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ghost::Since`

```cpp
uint32_t Since(uint32_t now_tick) const noexcept {
```

- **What:** тиков с момента наблюдения (насыщение: тик из будущего — 0).
- **Low-level:** вычитание тиков, вербов не вызывает.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ghost::Estimate`

```cpp
fn::Estimate<T> Estimate() const noexcept {
```

- **What:** значение как оценка с уверенностью (предсказание для I/решений).
- **Low-level:** сборка fn::Estimate из полей, вербов не вызывает.
- **Cost:** одна копия T, без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — одна копия T, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Ghost::Now`

```cpp
fn::Option<::dota::Now<T>> Now(const ctx::GameCtx &g) const noexcept {
```

- **What:** пробует открыть живой вид (сущность вышла из тумана); пусто, если не видна сейчас. Явный переход Ghost → Now.
- **Low-level:** Live::Now(g) по хранимой ручке (сериальная проверка хоста).
- **Cost:** как Live::Now; без аллокаций и локов.
- **Thread:** игровой поток в фазе чтения тика.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в фазе чтения тика.
- **Price:** Cheap — как Live::Now; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Sim::Frozen`

```cpp
const FrozenRow &Frozen(const Branch &b) const noexcept {
```

- **What:** замороженные поля на входе в ветвь (только с токеном своей ветви).
- **Low-level:** сверка токена + ссылка на поле, вербов не вызывает.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** worker pool, внутри ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Sim::Frozen`

```cpp
template <typename Ctx> const FrozenRow &Frozen(const Ctx &) const noexcept {
```

- **What:** запрет чтения полей ветви как обычного контекста (см. ниже).
- **Low-level:** только компиляция; рантайм-кода нет (см. RequireTickLocal и docs/value_kinds.md: Sim<T> читается только через Branch).
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая (отвергается везде, включая WorkerCtx: контекст — не ветвь).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::Sim::Value`

```cpp
const T &Value(const Branch &b) const noexcept {
```

- **What:** значение внутри ветви (только с токеном своей живой ветви).
- **Low-level:** сверка токена + ссылка на поле, вербов не вызывает.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** worker pool, внутри ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Sim::Value`

```cpp
T &Value(const Branch &b) noexcept {
```

- **What:** изменяемое значение внутри ветви (симулированные приказы ветви).
- **Low-level:** сверка токена + ссылка на поле, вербов не вызывает.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** worker pool, внутри ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Sim::Value`

```cpp
template <typename Ctx> const T &Value(const Ctx &) const noexcept {
```

- **What:** запрет чтения ветви как обычного контекста (см. ниже).
- **Low-level:** только компиляция; рантайм-кода нет (см. RequireTickLocal и docs/value_kinds.md: Sim<T> читается только через Branch).
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая (отвергается везде, включая WorkerCtx: нужен Branch).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::Of`

```cpp
template <typename T> fn::Option<Sim<T>> Branch::Of(const Live<T> &live) const noexcept {
```

- **What:** вводит ручку в ветвь (сущности нет в ветви — пусто).
- **Low-level:** копия Handle-обёртки + заморозка строки колонок на входе в ветвь, без обращения к хосту.
- **Cost:** копия T + скан окна колонок, без аллокаций и локов.
- **Thread:** worker pool, внутри ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия T + скан окна колонок, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::OfFrozen`

```cpp
template <typename T> fn::Option<Sim<T>> Branch::OfFrozen(const Live<T> &live, FrozenRow row) const noexcept {
```

- **What:** вводит ручку в ветвь с уже замороженной строкой (см. Branch::OfFrozen: один проход fused пути, без рескана окна колонок на каждый элемент).
- **Low-level:** копия T + готовая строка; стор-типы подтягиваются из живого стора тем же окном, что Live::Now.
- **Cost:** копия T, без аллокаций и локов.
- **Thread:** worker pool, внутри ветви.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — копия T, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::RequireSimLocal`

```cpp
template <typename T> constexpr void RequireSimLocal() noexcept {
```

- **What:** запрет хранения Sim<T> в долгоживущем состоянии (поле структуры, состояние плагина): значение живёт только внутри ветви, ветвь — не дольше выдавшего WorkerCtx.
- **Low-level:** ContainsSim (прямой Sim, Option<Sim>, Sim в поле агрегата на любой глубине через brace-зонды; C-массивы-члены, приватные поля и не-агрегаты проверяйте по полям отдельно, как у E17).
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая; вычисляется константно.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).