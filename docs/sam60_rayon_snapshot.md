# SAM-60: rayon-слой и снапшоты — как пользоваться и что замерять

Статус: SDK-сторона без новых хост-вербов (`bridge_def.hpp` не тронут).
Точки подключения будущих `Jobs_Join2/SnapshotAcquire/SnapshotRelease/
ScopeEnter/PoolInfo` помечены комментариями в коде.

## Файлы

| Файл | Слой | Что внутри |
|---|---|---|
| `sdk/include/dota/snapshot.hpp` | core | `SnapshotView`, `World::Snapshot()`, `SnapshotScheduler`, `SnapshotCost`/`MeasureSnapshotCost`, `SpatialGrid` (ячейка 256) |
| `sdk/include/dota/phase.hpp` | core/opt-in | `TickPhase`, `PhaseBeacon`, `PhaseScheduler<P>`, `PhaseGate` |
| `sdk/include/dota/par_query.hpp` | core/opt-in | `ParQuery<T>`, `MappedQuery`, `SnapRow`/`FillSnapRows`, `par_sort_sender` и др. |
| `sdk/include/fn/speculate.hpp` | opt-in | `fn::exec::speculate`, `first_above`/`first_satisfying` |
| `sdk/include/fn/parallel.hpp` | core | `par_sort/par_partition/par_minmax/par_count_if`, `reduce_unordered_f32` |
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
  волны на пуле, первый уверенный выигрывает, остальным `request_stop`.

## Точная стоимость снапшота (байты, не оценки)

`MeasureSnapshotCost` считает только присутствующие колонки:

```
bytes_columns = rows * (8*has_handles + 12*has_pos + 4*has_hp + 4*has_maxhp
                        + 4*has_mana + 1*has_team + 4*has_flags)
bytes_grid    = cells * 4 + rows * 4
```

Эталон из Suite39 (все колонки кроме max_hp, 200 строк, 32 ячейки):
`columns = 200*33 = 6600 Б`, `grid = 928 Б`, `total = 7528 Б`.
Тайминги в мкс — гейт CI/live (методика: `Clock_GetRealTime` вокруг
`World::Snapshot()` + `SpatialGrid::Build` на полном миде; бюджет тика —
порог в тесте, а не константа в SDK). Локально не мерялось: машина слабая,
сборка и замеры — в GitHub Actions после открытия PR.

## Гейты (что проверяет Suite39, что осталось)

- Детерминизм: `reduce` на батчах 1/2/3/7/16/64 бит-в-бит равен
  последовательному; `par_sort` равен `fn::StableSort` поэлементно
  (включая стабильность); `par_find` — минимальный индекс. Проверено.
- Фазы: маяк Think → `SubmitPhased` откладывает, `MockPopOrders == 0`;
  маяк Orders → выдача; `Schedule(Phase<Orders>())` после 3 тиков Think
  всё ещё pending без ордеров, после перехода в Orders — emit ровно один.
  Проверено на моке.
- Бенчмарк par-скоринга на 4 воркерах — гейт CI/live: число воркеров
  задаёт хост (`PoolInfo` верба нет), локально — min_batch-sweep выше.
- Живая проверка владельца: реальный мид (сотни сущностей, тысячи
  проджектайлов) — числа снапшота+грида в тик, поведение фаз под живой
  игрой, пул из 6–7 воркеров вместо мок-пула.

## Честные отличия от целевого дизайна

- Новых Jobs-вербов нет: `join` — на `Jobs_ParallelFor(2)`, снапшот берётся
  из `World_GetSoAView` (поле `tick` — из `GameRules_GetTick`), scope —
  `fn::Scope` + owner-токен плагина. Вербы `Join2/SnapshotAcquire/LaneSubmit`
  — будущий апгрейд без смены поверхности.
- `SpatialGrid::Build` — один линейный проход (37 Б/строка читается один
  раз); пул-билд при больших мирах — точка `ForIndex`, не обязательство.
- `speculate` — волновая (не вытесняющая): отмена действует между волнами
  и внутри длинных оценок через токен; волны по умолчанию — одна.
- `ParQuery::collect()` материализуется последовательно (индексно,
  без реаллокаций); параллельны скоринг (`reduce`) и исполнение вне
  игрового потока (`collect_sender`).
