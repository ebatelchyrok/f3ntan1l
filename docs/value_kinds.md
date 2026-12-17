# Пять видов значений мира (SAM-190, план v3 R-06, A-03)

Каждый тип в API относится ровно к одному виду. Виды различаются временем
жизни, местом чтения и стоимостью проверки. Преобразования только явные —
таблица ниже закрыта: чего в ней нет, того нет и в коде (не скомпилируется).

## Виды

| Вид | Что это | Где живёт | Можно хранить | Эпоха |
| --- | --- | --- | --- | --- |
| `Now<T>` | Проверено в этом тике, читает живую игру через `Value(g)` | Стек вызова | Нет, ошибка компиляции (`RequireTickLocal`, `[SAM183-E01]`) | Тик |
| `Live<T>` | Ручка с поколением; после смерти безопасно пустеет | Где угодно | Да | — |
| `Snap<T>` | Пин эпохи кольца (В0-2): копия значения + замороженные поля тика N (`Frozen()`); `Value(g)` — только пин идентификатора на игровом потоке | Задача, пока жива задача | Да (`IsPinned()` — привязка к часам хоста) | `Epoch()` |
| `Sim<T>` | Значение внутри ветви мира (дешёвая ветвь — `dota::sim::World`, SAM-228) | Только внутри ветви | Нет (`RequireSimLocal`, `[SAM190-E15]`) | Ветвь |
| `Ghost<T>` | Последнее известное + предсказание с уверенностью (`fn::Estimate`) | Где угодно | Да | `SeenTick()` |

## Где читается (нарушение — ошибка компиляции)

| Вид | Контексты | Код ошибки |
| --- | --- | --- |
| `Now<T>` | `GameCtx`, через `now.Value(g)` | `[SAM190-E11]` |
| `Live<T>` | `GameCtx` (`live.Now(g)`) | `[SAM190-E12]` |
| `Snap<T>` | `Value` — только `GameCtx`; `Frozen()` — без контекста из `GameCtx`/`WorkerCtx`/`DrawCtx` (Frame = кадр: `OnFrame`/`OnDraw`) | `[SAM190-E13]` |
| `Sim<T>` | Ни один контекст напрямую; только `Value(branch)` | `[SAM190-E14]` |
| `Ghost<T>` | Везде (ограничений нет) | — |

`Now` читается только через `Value(g)`: приобретение вида уже `GameCtx`-only
(`live.Now(g)`), чтение — тоже (`now.Value(g)`), а хранение запрещено типом.
Голых `operator*`/`->` у `Now` нет специально: разыменование без контекста
уносило вид на воркер. Отдельный `FrameCtx` в коде
нет: кадр — это `DrawCtx`.

## Преобразования (все; только явные)

| Из → в | Как | Что может не получиться |
| --- | --- | --- |
| `T` → `Snap` | `CaptureSnap(v)` (единственный путь, ctor закрыт) | Часов хоста нет: `IsPinned() == false`, эпоха неизвестна |
| `Live` → `Now` | `live.Now(g)` | Сущность умерла/исчезла: пустой `fn::Option` |
| `Now` → `T` | `now.Value(g)` | Только в `GameCtx`, иначе `[SAM190-E11]` |
| `Now` → `Live` | `now.Live()` | Всегда успешно |
| `Snap` → `T` (пин) | `snap.Value(g)` | Только в `GameCtx`, иначе `[SAM190-E13]`; геттеры через `T` читают живой мир, как в `Now` |
| `Snap` → `Live` | `snap.Live()` | Всегда успешно |
| `Snap/Ghost/Sim` → поля тика | `snap.Frozen().Hp()`, `ghost.Frozen().Pos()`, `sim.Frozen(b).Hp()` | Строки не было в колонках при захвате: нули (`HasRow() == false`) |
| `Live` → `Sim` | `branch.Of(live)` | Мёртвая ручка/ветвь: пустой `fn::Option` |
| `Ghost` → `Now` | `ghost.Now(g)` | Не видна сейчас: пустой `fn::Option` |
| `Now` → `Ghost` | хост ведёт сам при уходе в туман (`Ghost::FromSeen`) | — |
| `Ghost` → данные | `ghost.Last()`, `ghost.Confidence()`, `ghost.Since(tick)`, `ghost.Estimate()` | — |

Чего нет (и не будет до волны 6): `Snap` → `Now` (снимок
переоткрывается через `snap.Live().Now(g)`), `Now` → `Snap` (снимок
закрепляется эпохой на старте тика через `CaptureSnap`, а не из вида),
`Sim` → наружу (из ветви читаются только `Value(branch)`/`Frozen(branch)`).

## Что именно фиксирует `Snap<T>` ([decision])

`Snap<T>` держит три вещи: копию значения, эпоху и замороженную строку
колонок SoA (`FrozenRow`) на момент захвата.

- Для типов-данных из сторов (`CTree`/`CRune`/`CWard`) копия несёт данные
  целиком: `Value()` сам по себе заморожен.
- Для ручек-сущностей (`CHero`/`CNPC/...`) копия фиксирует идентификатор и
  эпоху, а геттеры через `T` читают живой мир, как в `Now`, — поэтому
  `Value()` отдан только `GameCtx` (на воркере/кадре не скомпилируется,
  иначе верб ушёл бы вне игрового потока). Приёмка «`Snap` не меняется при
  `Publish`» держится на `Frozen()`: поля тика N (`Hp`, `MaxHp`, `Mana`,
  `Pos`, `Team`, ...) переживают и `Publish`, и смерть сущности, а
  расхождение «мир ушёл вперёд» ловится контрастом `snap.Frozen()` vs
  `live.Now(g)`.
- Пин материальный (свои байты), а не заимствование кольца: держать можно
  дольше grace-периода `SnapshotView`, счётчик `SnapshotAcquire` не трогаем —
  заимствованной памяти у снимка нет. `IsPinned() == false` — часов хоста не
  было, эпоха неизвестна.

## Примеры

```cpp
// Game: живая ручка, чтение вида, понижение обратно в ручку.
void Think(dota::GameCtx g, const dota::Live<dota::CHero> &target) {
  if (auto t = target.Now(g)) {
    if (t->Value(g).Hp().ValueOr(0) < 300) { /* ... */ }
    dota::Live<dota::CHero> back = t->Live();
    (void)back;
  }
}

// Worker: замороженные поля тика N без контекста (Value(w) не скомпилируется:
// пин идентификатора читает живой мир — только GameCtx).
void Work(dota::WorkerCtx w, const dota::Snap<dota::CHero> &s) {
  (void)w;
  if (s.Frozen().Hp() < 300.0f) { /* ... */ }
  dota::Live<dota::CHero> id = s.Live();
  (void)id;
}

// Ветвь (заготовка): только через токен ветви.
void SimStep(dota::WorkerCtx &w, const dota::Live<dota::CHero> &target) {
  dota::Branch b(w);
  if (auto st = b.Of(target)) {
    const dota::CHero &h = st->Value(b);  // без b — [SAM190-E14]
    const float hp = st->Frozen(b).Hp();  // Frozen тоже только через b
    (void)h;
    (void)hp;
  }
}

// Туман: последнее известное + уверенность.
void OnFog(dota::Live<dota::CHero> live, const dota::CHero &seen, uint32_t tick) {
  dota::Ghost<dota::CHero> ghost =
      dota::Ghost<dota::CHero>::FromSeen(live, seen, 0.8f, tick);
  if (ghost.Since(tick) < 180u && ghost.Confidence() > 0.7f) {
    const float hp = ghost.Frozen().Hp();  // последнее известное
    (void)hp;
  }
}
```
