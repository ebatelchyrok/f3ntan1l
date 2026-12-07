# SAM-60: rayon-слой и снапшоты — как пользоваться и что замерять

Статус: SDK-сторона без новых хост-вербов (`bridge_def.hpp` не тронут).
Точки подключения будущих `Jobs_Join2/SnapshotAcquire/SnapshotRelease/
ScopeEnter/PoolInfo` помечены комментариями в коде.

## Файлы

| Файл | Слой | Что внутри |
|---|---|---|
| `sdk/include/dota/snapshot.hpp` | core | `SnapshotView`, `World::Snapshot()`, `SnapshotAcquire`/`SnapshotRelease`, `AssertSnapshotReadable`, `SnapshotScheduler`, `SnapshotCost`/`MeasureSnapshotCost`, `SpatialGrid` (ячейка 256, `Build`/`BuildPar`, `RowsInRadius`) |
| `sdk/include/dota/phase.hpp` | core/opt-in | `TickPhase`, `PhaseBeacon` (строгий `Unknown`), `PhaseScheduler<P>`, `PhaseGate`, `StaticGatePool` |
| `sdk/include/dota/par_query.hpp` | core/opt-in | `ParQuery<T>`, `ParFromSpan`, `MappedQuery`, `SnapRow`/`FillSnapRows`/`FillSnapRowsPar`/`SnapRowsInRadius`, `par_sort_sender` и др. |
| `sdk/include/fn/speculate.hpp` | opt-in | `fn::exec::speculate`, `speculate_snapshot` (блокирующий; snapshot-bound sender-форма запрещена и удалена), `speculate_sender` (только без снапшота), `first_above`/`first_satisfying` |
| `sdk/include/fn/parallel.hpp` | core | `fn::par::join` (точка `Jobs_Join2`, `Join` — алиас), `par_sort/par_partition/par_minmax/par_count_if`, `reduce_unordered_f32` |
| `sdk/include/fn/task.hpp` | core | `fn::par::scope` поверх `fn::Scope` |

## Три слоя на каждом примере

Query «враги в радиусе, топ по угрозе»:

- low-level: `fn::par::MapReduce(span, init, map_fn, reduce_fn, batch)` напрямую
  над `World_GetSoAView()`; грид — `SpatialGrid::Build/InRadius` вручную.
- core: `World::Heroes().par().filter(...).reduce(...)` — та же механика,
  видно во что разворачивается (двухпроходные батчи `fn::par::ForIndex`).
- high-level: `...collect_sender()` + `continues_on(Phase<Orders>())`.

Ордера только в фазе Orders:

- low-level: `if (my_phase == TickPhase::Orders) g_Api->Order_Submit(...)`.
- core: `PhaseGate::SubmitPhased(ev, my_pending)` + `FlushPhased` в Orders.
- high-level: `sender | continues_on(Phase<Orders>()) | then(emit)` —
  dispatch доходит только при совпадении маяка (иначе bounded deferral
  на 8 тиков, затем честный дроп continuation, не emit).

Спекуляция:

- low-level: `fn::StopSource c[N]` + `fn::par::ForIndex` по вариантам.
- opt-in: `fn::exec::speculate(first_above(0.85f), vA, vB, vC)` —
  волны на пуле, первый уверенный выигрывает; `request_stop` — только
  вручную переданным `StopSource` и только между волнами (внутри волны
  вытеснения нет; вариант без источника отменить некому).
  С игрового потока — только `speculate_sender(...)` без снапшота (варианты
  обязаны владеть своими данными; вид снапшота в sender передавать нельзя —
  перегрузка удалена: хост-пина колонок нет, следующий тик ротирует буферы);
  snapshot — только блокирующий `speculate_snapshot(pol, snap, ...)`
  (вид держит вызывающий, чтение синхронное).

## Точная стоимость снапшота (байты + время на тик)

`MeasureSnapshotCost` считает только присутствующие колонки:

```
bytes_columns = rows * (8*has_handles + 12*has_pos + 4*has_hp + 4*has_maxhp
                        + 4*has_mana + 1*has_team + 4*has_flags)
bytes_grid    = cells * 4 + rows * 4
```

Эталон из Suite41 (все колонки кроме max_hp, 200 строк, 32 ячейки):
`columns = 200*33 = 6600 Б`, `grid = 928 Б`, `total = 7528 Б`.

Тик-кост (время) меряется в том же тесте, а не отложен в CI: `steady_clock`
вокруг `World::Snapshot()` + `SpatialGrid::Measure/Build` на живом виде
мока и вокруг `Measure + Build + BuildPar + SnapRowsInRadius` на эмуляции
полного мида (3000 строк: сотни сущностей + тысячи проджектайлов,
`bytes_columns = 3000*37 = 111000 Б` при всех колонках). Факт — печать мкс
в логе Suite41 (`snapshot+grid tick cost`, `full-mid snapshot+grid`);
гейт — регресс-порог 100 мс на каждую фазу (ловит регрессию алгоритма, не
перф-бюджет тика: бюджет тика задаёт хост, в SDK константы нет).

Методика переноса на живой мид (владелец): те же две точки — вокруг
`World::Snapshot()` и вокруг `SpatialGrid::BuildPar` — на реальном миде
под живой игрой; сверять `bytes_total` с формулой выше и мкс с логом мока.
Ожидаемый порядок: полный мид — единицы миллисекунд (один линейный проход
37 Б/строка + линовка), малые радиусы — k-way merge цепочек, большие —
восходящий скан (см. `SpatialGrid::ForEachRowInRadius`).

## Гейты (что проверяет Suite41)

- Байты: формула выше на 200 строках и на 3000 строках полного мида;
  время: печать мкс + регресс-порог 100 мс на живой и полной сцене.
- Детерминизм: `reduce` на батчах 1/2/3/7/16/64 бит-в-бит равен
  последовательному; отдельно 1 батч (осознанно последовательный эталон,
  путь без пула) против 10 батчей через верб пула (`PoolInfo` нет) —
  бит-в-бит, включая `collect` и `find_index`, плюс явная проверка, что
  верб пула реально диспатчит все N батчей (атомарный учёт посещённых
  батчей через `ForIndex`); `par_sort` равен `fn::StableSort` поэлементно
  (включая стабильность); `par_find` — минимальный индекс. Гейт честности
  в тесте: `Jobs_ParallelFor != nullptr` + `ComputeBatches(...) == N` +
  посещены все батчи, иначе падение (молча-последовательный прогон не
  притворяется проверкой). Честная граница: мок-пул исполняет батчи
  последовательно, тест доказывает batch-independence (инвариантность к
  расписанию), а не конкурентные кражи; кражи/1-vs-10 живых воркеров —
  живая проверка владельца. Проверено.
- Капы: `Push` сверх 64/128 дропает, ставит `Overflowed()` и честно
  возвращает `false`; `.par()` покрывает буферизованный префикс;
  полный набор без капа — `ParFromSpan` (200 элементов в тесте).
  Проверено.
- Снапшот: `SnapshotAcquire`/`SnapshotRelease` двигают счётчик живых
  снапшотов (2 → 1 → 0 в тесте); `Release()` инвалидирует вид;
  чтение с воркера без живого снапшота — `FN_ASSERT`. Проверено.
- Грид: `BuildPar` бит-в-бит равен `Build` (heads/next поэлементно);
  `RowsInRadius`/`InRadius` — строго восходящий порядок строк, попиксельно
  равен brute-force (включая радиус 2000 на весь мир); query поверх грида —
  `SnapRowsInRadius` + `ParQuery<SnapRow>`, `FillSnapRowsPar` == `FillSnapRows`.
  Проверено.
- fork-join: `fn::par::join` (точка `Jobs_Join2`, `Join` — алиас) на
  значениях и на void-лямбдах. Проверено.
- Спекуляция: волны, незапуск лишних волн; отмена — только вручную
  переданным `StopSource` и только между волнами (вариант без источника
  отменить некому — покрыт тестом, включая бегущего проигравшего без
  источника в той же волне); флаги — atomic; sender-форма
  (`speculate_sender` без снапшота) через `SyncOffMain` — то же решение без
  блокировки вызывающего; snapshot — только блокирующий `speculate_snapshot`
  (snapshot-bound sender-форма запрещена и удалена: нет хост-пина).
  Проверено.
- Фазы (строго): маяк Think → `SubmitPhased` откладывает,
  `MockPopOrders == 0`; `Unknown` — тоже не фаза (defer, не emit);
  `Schedule(Phase<Orders>())` после 3 тиков Think всё ещё pending,
  после перехода в Orders — emit ровно один; та же цепочка с par-query
  (`collect_sender() | continues_on(Phase<Orders>()) | then(emit)`):
  скоринг 240 посчитан на пуле, ордер ушёл только в Orders.
  Квота на гарантию не влияет (статический пул обёрток). Проверено на моке.
- Бенчмарк: par-скоринг всех героев снапшота (200 строк, 4 батча через
  верб пула; мок исполняет последовательно) — бит-в-бит равен
  последовательному, печать мкс + регресс-порог 100 мс; гейт честности:
  `Jobs_ParallelFor != nullptr` + `ComputeBatches(200, 50) == 4`, иначе
  падение. Честная граница: это регресс-сторож, а не доказательство укладки
  в бюджет тика на 4 живых воркерах — живой замер на 4 воркерах за
  владельцем. Проверено.
- Остаток за владельцем: живой мид под игрой — числа тик-коста,
  поведение фаз, пул из 6–7 воркеров вместо мок-пула (включая живой замер
  бенчмарка на 4 воркерах и 1-vs-10 воркеров детерминизм с кражами).

## Честные отличия от целевого дизайна

- Новых Jobs-вербов нет: `fn::par::join` — на `Jobs_ParallelFor(2)` (точка
  `Jobs_Join2` помечена в коде), снапшот берётся из `World_GetSoAView`
  (поле `tick` — из `GameRules_GetTick`), acquire/release — SDK-счётчик
  живых снапшотов (точка `Jobs_SnapshotAcquire/Release`), scope —
  `fn::Scope` + owner-токен плагина. Вербы `Join2/SnapshotAcquire/Release/
  ScopeEnter/PoolInfo` — будущий апгрейд без смены поверхности.
- `SpatialGrid::Build` — один линейный проход (37 Б/строка читается один
  раз); `BuildPar` считает ячейки на пуле (`ForIndex`), линовка индексная —
  цепочки бит-в-бит равны. Радиус-запросы возвращают строки по возрастанию
  (k-way merge малых прямоугольников, иначе восходящий скан).
- `speculate` — волновая (не вытесняющая): отмена — только вручную
  переданным `StopSource` и только между волнами; внутри волны длинные
  оценки сворачиваются сами через проверки токена; волны по умолчанию —
  одна; с игрового потока — только `speculate_sender` без снапшота
  (варианты обязаны владеть своими данными); snapshot-bound sender-форма
  запрещена и удалена (= delete: нет хост-пина колонок, следующий тик
  ротирует буферы); snapshot — только блокирующий `speculate_snapshot`
  (вид живёт тик + 1 grace, вызывается синхронно, пока вид держит
  вызывающий).
- `ParQuery::collect()`/`MappedQuery` — двухпроходные параллельные
  (`count` + параллельная запись по смещениям, порядок индексный);
  исполнение вне игрового потока — через `collect_sender` (только для
  владеющих данных; для `SnapRow` запрещён типом — `static_assert`:
  заимствует колонки хоста без пина). Строки снапшота читаются только
  блокирующим `collect()`/`reduce()`, пока вызывающий держит вид.
- Фазы строгие: `Unknown` — не фаза (defer, не emit); фазы не ведутся —
  выставить маяк в `Orders` явно. Deferral не зависит от квоты
  (статический пул обёрток `StaticGatePool`).
