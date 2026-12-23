# API: `sdk/include/fn/settings.hpp`

## `fn::settings::Setting::Apply`

```cpp
constexpr void Apply(Range<T> r) noexcept {
```

- **What:** What: применить одну аннотацию (часть fold в конструкторе выше).
- **Low-level:** Low-level: чистое присваивание полей, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::Apply`

```cpp
constexpr void Apply(Step<T> s) noexcept {
```

- **What:** What: применить шаг ползунка (часть fold в конструкторе выше).
- **Low-level:** Low-level: чистое присваивание полей, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::Apply`

```cpp
constexpr void Apply(Group g) noexcept { group = g.name; }
```

- **What:** What: применить группу экрана (часть fold в конструкторе выше).
- **Low-level:** Low-level: чистое присваивание полей, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::Apply`

```cpp
constexpr void Apply(Advanced) noexcept { advanced = true; }
```

- **What:** What: скрыть поле в простом режиме (часть fold в конструкторе выше).
- **Low-level:** Low-level: чистое присваивание полей, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::Get`

```cpp
T Get() const noexcept {
```

- **What:** What: живое значение (виджет меню, когда построен, иначе локальное поле).
- **Low-level:** Low-level: один верб Menu_Get* при построенном виджете.
- **Cost:** Cost: нет аллокаций; без виджета — чтение поля.
- **Thread:** Thread: любой поток; виджет — игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** любой поток; виджет — игровой тик.
- **Price:** нет аллокаций; без виджета — чтение поля.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::Set`

```cpp
void Set(T v) noexcept {
```

- **What:** What: записать значение (в поле и, когда построен, в виджет меню).
- **Low-level:** Low-level: один верб Menu_Set* при построенном виджете.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток; виджет — игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** любой поток; виджет — игровой тик.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::PullFromWidget`

```cpp
void PullFromWidget() noexcept { value = ClampRaw(Get()); }
```

- **What:** What: подтянуть локальное поле из виджета (перед Save без чтения Get).
- **Low-level:** Low-level: один верб Menu_Get* при построенном виджете.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток; виджет — игровой тик. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** любой поток; виджет — игровой тик.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::ClampRaw`

```cpp
constexpr T ClampRaw(T v) const noexcept {
```

- **What:** What: привести значение к диапазону и шагу (no-op без Range/Step).
- **Low-level:** Low-level: чистое сравнение + квантование, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::ToFloat`

```cpp
static constexpr float ToFloat(T v) noexcept {
```

- **What:** What: значение во float для виджета-слайдера.
- **Low-level:** Low-level: чистое чтение поля (.Raw для единиц), без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::settings::Setting::FromFloat`

```cpp
static constexpr T FromFloat(float f) noexcept {
```

- **What:** What: float виджета обратно в единицу.
- **Low-level:** Low-level: чистый explicit-конструктор, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).