# API: `sdk/include/dota/live.hpp`

## `dota::RequireNowIn`

```cpp
template <typename Ctx> constexpr void RequireNowIn() noexcept {
```

- **What:** What: запрет чтения Now<T> вне GameCtx (вид приобретается только через
- **Low-level:** Low-level: только компиляция; рантайм-кода нет.
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая; вычисляется константно.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::Live::Now`

```cpp
fn::Option<::dota::Now<T>> Now(const ctx::GameCtx &tick) const noexcept {
```

- **What:** What: открывает вид на сущность в текущем тике; пусто, если ручка пустая
- **Low-level:** Low-level: store-хит по полному Handle (присутствие в живом сторе и есть
- **Cost:** один-два скана окна стора в холодном пути, без аллокаций и локов.
- **Thread:** только игровой поток в фазе чтения тика (аргумент tick).
- **Unit:** —
- **Thread level:** Game
- **Phase:** только игровой поток в фазе чтения тика (аргумент tick).
- **Price:** Cheap — один-два скана окна стора в холодном пути, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::Now`

```cpp
template <typename Ctx> fn::Option<::dota::Now<T>> Now(const Ctx &) const noexcept {
```

- **What:** What: запрет открытия вида вне GameCtx (чтение мира — игровой поток).
- **Low-level:** Low-level: только компиляция; рантайм-кода нет (см. RequireTickLocal
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая (отвергается везде, кроме GameCtx).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::Live::Id`

```cpp
constexpr Handle Id() const noexcept { return h_; }
```

- **What:** What: возвращает хранимый Handle (сериал включён: индекс + поколение).
- **Low-level:** Low-level: поле handle, без обращения к хосту.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::MoveTo`

```cpp
template <typename P> Ticket MoveTo(const P &pos) const noexcept;
```

- **What:** What: приказ движения (одна строка поверх OrderDraft, см. ticket.hpp).
- **Low-level:** Low-level: OrderSpec + Send, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::Attack`

```cpp
template <typename U> Ticket Attack(const U &target) const noexcept;
```

- **What:** What: приказ атаки цели (одна строка поверх OrderDraft, см. ticket.hpp).
- **Low-level:** Low-level: OrderSpec + Send, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::Stop`

```cpp
Ticket Stop() const noexcept;
```

- **What:** What: приказ остановки (одна строка поверх OrderDraft, см. ticket.hpp).
- **Low-level:** Low-level: OrderSpec + Send, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::Hold`

```cpp
Ticket Hold() const noexcept;
```

- **What:** What: приказ удержания позиции (одна строка поверх OrderDraft).
- **Low-level:** Low-level: OrderSpec + Send, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::Cast`

```cpp
template <typename A> Ticket Cast() const noexcept;
```

- **What:** What: каст способности типа A без цели (только NoTarget/Toggle/Channel).
- **Low-level:** Low-level: OrderDraft<A> + Ticket, вид цели проверен при компиляции.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::Cast`

```cpp
template <typename A, typename U> Ticket Cast(const U &target) const noexcept;
```

- **What:** What: каст способности типа A в цель (вид цели проверен при компиляции).
- **Low-level:** Low-level: OrderDraft<A> + Ticket, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::Use`

```cpp
template <typename I> Ticket Use() const noexcept;
```

- **What:** What: применение предмета типа I без цели (только NoTarget).
- **Low-level:** Low-level: OrderDraft<I> + Ticket, вид цели проверен при компиляции.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Live::Use`

```cpp
template <typename I, typename U> Ticket Use(const U &target) const noexcept;
```

- **What:** What: применение предмета типа I в цель (вид цели проверен при компиляции).
- **Low-level:** Low-level: OrderDraft<I> + Ticket, без вербов сверх Orders_SubmitTagged.
- **Cost:** один ордер; без аллокаций и локов.
- **Thread:** только игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один ордер; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Now::Value`

```cpp
constexpr T &Value(const ctx::GameCtx &) & noexcept { return val_; }
```

- **What:** What: чтение вида в текущем тике (единственный путь чтения Now).
- **Low-level:** Low-level: ссылка на поле, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** игровой поток в пределах тика, где вид открыт (аргумент — токен GameCtx).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в пределах тика, где вид открыт (аргумент — токен GameCtx).
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Now::Value`

```cpp
constexpr const T &Value(const ctx::GameCtx &) const & noexcept { return val_; }
```

- **What:** What: чтение вида в текущем тике из константного вида (см. выше).
- **Low-level:** Low-level: ссылка на поле, ни во что не lowers.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** игровой поток в пределах тика, где вид открыт (аргумент — токен GameCtx).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в пределах тика, где вид открыт (аргумент — токен GameCtx).
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::Now::Value`

```cpp
template <typename Ctx> T &Value(const Ctx &) & noexcept {
```

- **What:** What: запрет чтения вида вне GameCtx (см. RequireNowIn выше).
- **Low-level:** Low-level: только компиляция; рантайм-кода нет.
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая (отвергается везде, кроме GameCtx).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::Now::Value`

```cpp
template <typename Ctx> const T &Value(const Ctx &) const & noexcept {
```

- **What:** What: запрет чтения константного вида вне GameCtx (см. выше).
- **Low-level:** Low-level: только компиляция; рантайм-кода нет.
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая (отвергается везде, кроме GameCtx).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::Now::Live`

```cpp
::dota::Live<T> Live() const noexcept { return ::dota::Live<T>(val_); }
```

- **What:** What: понижает вид обратно до хранимой ручки; успешно всегда.
- **Low-level:** Low-level: конструктор Live из Id вида, без обращения к хосту.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** игровой поток в пределах тика, где вид открыт.
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой поток в пределах тика, где вид открыт.
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::RequireLiveStorage`

```cpp
template <typename T> constexpr void RequireLiveStorage() noexcept {
```

- **What:** What: запрет хранения протухающих ручек (сырых CHero/CNPC/... и их
- **Low-level:** Low-level: ContainsStaleHandle (прямая ручка, Option<ручка>, ручка в поле
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая; вычисляется константно.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

## `dota::RequireTickLocal`

```cpp
template <typename T> constexpr void RequireTickLocal() noexcept {
```

- **What:** What: запрет хранения Now<T> в долгоживущем состоянии (поле структуры,
- **Low-level:** Low-level: ContainsNowTick (прямой Now, Option<Now>, Now в std::array и в
- **Cost:** только компиляция; рантайм-кода нет.
- **Thread:** любая; вычисляется константно.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — только компиляция; рантайм-кода нет.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).